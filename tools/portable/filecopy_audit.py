#!/usr/bin/env python3
"""filecopy_audit.py: a fixed-size copy out of a file that does not look at the file's length (class 76, M-177).

  python3 tools/portable/filecopy_audit.py [FILE.c ...] [--only SUBSTR] [--regional] [--jobs N] [--all] [--json OUT]
                                           [--triage F | --no-triage] [--check] [--no-scan-cache] [--full]
  python3 tools/portable/filecopy_audit.py --selftest

M-177: `fn_1_12A7C4` copied 0x320 bytes (a machine's .fmi image) out of the archive member `fn_8006A998` returned, whatever
`fn_8006A9AC` said; the files are 0x2a0..0x2dd bytes, so the tail was the next file or, for the archive's last one, what follows the
heap block (host addresses: two machines differ, the net game desyncs).

Two shapes, one row per (function, destination, source, size expression):
  F-copy  memcpy / memmove / fn_80008BA8 / a struct copy whose SOURCE is a pointer into an archive member (`fn_8006A998`, or a value
          that carries one: a variable, a parameter, a global, a member, the return or out-parameter of a function) or into a block a
          whole file was loaded into (the destination of a read or a copy whose size is a file length)
  F-read  fn_1_458A0, fn_1_45964, fn_80006D1C, fn_80006DAC, fn_80006B4C, DVDRead*, and every function that only forwards its own
          file, buffer and size to one of them
The size of a row is classified through the function's assignments that can reach the call (the last one of an enclosing block and
those after it):
  len     a file length (`fn_1_45B2C`, `fn_8006A9AC`, `.length` of ARCFileInfo / DVDFileInfo, `.size` of a LoadEntry, a function that
          only returns or stores one), also after alignment arithmetic. No row.
  bounded compared with a file length before the call (`if (length < size) size = length;`). Info.
  const / param / mixed  a literal, sizeof, a parameter of the function, or one of those on some path and a length on another
  data    anything else: a count or size read from a header, a table, a global
Ranks: F-copy const/param/mixed = high, data = med; F-read const/param/mixed = med, data = low; bounded and triaged = info.
Past the end of a file: a DVD read returns the following disc bytes on the port (the same on every machine; retail's DVDReadPrio
panics from length + 32), a read of a preloaded file returns the neighbouring ARAM bytes (no host addresses, but what was loaded
before), a copy out of a RAM archive or a loaded block reaches heap bytes (the M-177 shape). A person judges each row with the real
file sizes (the disc's file table).

The whole tree is scanned (FILE and --only narrow the report): only the files and functions that name a source, a reader or a
carrier are parsed (`--full`: all of them). Not seen: a parser that follows offsets or counts inside a file, a load through the async
queue (`fn_1_451C..`), a copy by a hand-written loop, a pointer handed through more than 2 calls or kept in a member that another
file reads, a name a macro hides from a function's text, a length test in a caller.

Exit 1 with --check while a high or med row is open. Triage file filecopy_triage.json: list of {file, fn, msg, verdict, why};
`msg` is a substring of the row's message."""
import argparse
import ctypes
import json
import re
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import _clang as C  # noqa: E402

K = C.K
HERE = Path(__file__).resolve().parent

MEMBER_SOURCE = "fn_8006A998"
LEN_CALLS = {"fn_1_45B2C", "fn_8006A9AC", "fn_80006DE8"}
LEN_RECORDS = ("ARCFileInfo", "DVDFileInfo", "LoadEntry", "ARCFile", "AvFile")
# name: (destination, size, file)
READS = {n: (1, 2, 0) for n in ("fn_1_458A0", "fn_1_45964", "fn_80006D1C", "fn_80006DAC", "fn_80006B4C",
                                "DVDRead", "DVDReadPrio", "DVDReadAsync", "DVDReadAsyncPrio")}
# name: (destination, source, size)
COPIES = {n: (0, 1, 2) for n in ("memcpy", "memmove", "__memcpy", "fn_80008BA8")}
RELOPS = {"LT", "GT", "LE", "GE"}
DEPTH = 2       # calls a file pointer is followed through, as an argument (a copy helper and its helper)


# --- per file: facts (plain data) --------------------------------------------------------------------------------

_SOURCE = {}


def _text(c):
    """Source text of a cursor, short (the message key). Cut from the file by the cursor's extent: `get_tokens` of an extent
    that a macro stretches costs seconds (33 s for archive.c)."""
    start, end = c.extent.start, c.extent.end
    s = ""
    if start.file is not None and end.file is not None and start.file.name == end.file.name and 0 < end.offset - start.offset < 400:
        name = start.file.name
        data = _SOURCE.get(name)
        if data is None:
            data = _SOURCE[name] = Path(name).read_bytes()
        s = data[start.offset:end.offset].decode("utf-8", "replace")
        s = re.sub(r"\s+", " ", re.sub(r"/\*.*?\*/", " ", s, flags=re.S)).strip()
    return (s or c.spelling or "?")[:80]


def _unary(c):
    """The operator of a unary expression, also inside a macro: '&', '*' or ''."""
    fn = C.ci.conf.lib.clang_getCursorUnaryOperatorKind
    if not _UNARY_SET:
        fn.argtypes, fn.restype = [C.ci.Cursor], ctypes.c_int
        _UNARY_SET.append(True)
    return {5: "&", 6: "*"}.get(fn(c), "")


_UNARY_SET = []


def _kids(c):
    return [k for k in c.get_children() if k.kind.is_expression() or k.kind == K.INIT_LIST_EXPR]


def _bare(c):
    """Skip parentheses, implicit casts and C casts."""
    while c is not None:
        if c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
            kids = _kids(c)
            if len(kids) != 1:
                return c
            c = kids[0]
        else:
            return c
    return c


class _Fn:
    def __init__(self, cursor):
        self.params = {}
        for i, p in enumerate(cursor.get_arguments()):
            self.params[p.hash] = i
        self.n = 0
        self.ids = {}

    def var_id(self, d):
        h = d.hash
        if h not in self.ids:
            self.ids[h] = "%s#%d" % (d.spelling, len(self.ids))
        return self.ids[h]


def _is_local(d):
    return d.kind == K.VAR_DECL and d.semantic_parent is not None and d.semantic_parent.kind == K.FUNCTION_DECL


def _lkey(c, fn):
    """The key of an lvalue: ('p', i) a parameter, ('v', id) a local (also a member or constant element of a local), ('g', name)
    a global, ('m', record, field) a member reached through a pointer or global, None otherwise."""
    c = _bare(c)
    if c is None:
        return None
    if c.kind == K.DECL_REF_EXPR:
        d = c.referenced
        if d is None:
            return None
        if d.kind == K.PARM_DECL:
            return ("p", fn.params[d.hash]) if d.hash in fn.params else None
        if d.kind == K.VAR_DECL:
            return ("v", fn.var_id(d)) if _is_local(d) else ("g", d.spelling)
        return None
    if c.kind == K.MEMBER_REF_EXPR:
        kids = _kids(c)
        base = _lkey(kids[0], fn) if kids else None
        if base and base[0] == "v" and kids[0].type.get_canonical().kind != C.ci.TypeKind.POINTER:
            return ("v", base[1] + "." + c.spelling)
        d = c.referenced
        rec = d.semantic_parent.type.spelling if d is not None and d.semantic_parent is not None else "?"
        return ("m", rec.split(" at ")[0], c.spelling)
    if c.kind == K.ARRAY_SUBSCRIPT_EXPR:
        kids = _kids(c)
        base = _lkey(kids[0], fn) if len(kids) == 2 else None
        idx = _bare(kids[1]) if len(kids) == 2 else None
        if base and base[0] == "v" and idx is not None and idx.kind == K.INTEGER_LITERAL:
            return ("v", base[1] + "[" + _text(idx) + "]")
    return None


def size_of(c, fn):
    """Atoms of a size expression: list of ['c'] | ['len'] | ['p', i] | ['v', id] | ['call', name] | ['d', text]. Constants are
    dropped when anything else is present (alignment arithmetic)."""
    out = _size(c, fn, 0)
    rest = [a for a in out if a[0] != "c"]
    return rest or (out[:1] if out else [["d", _text(c)]])


def _size(c, fn, depth):
    if c is None or depth > 40:
        return [["d", "?"]]
    k = c.kind
    if k in (K.INTEGER_LITERAL, K.CHARACTER_LITERAL, K.CXX_UNARY_EXPR, K.FLOATING_LITERAL):
        return [["c"]]
    if k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR, K.UNARY_OPERATOR, K.BINARY_OPERATOR, K.CONDITIONAL_OPERATOR,
             K.COMPOUND_ASSIGNMENT_OPERATOR, K.StmtExpr):
        kids = _kids(c)
        if k == K.CONDITIONAL_OPERATOR and len(kids) == 3:
            kids = kids[1:]
        if k == K.BINARY_OPERATOR and len(kids) == 2 and _op(c) == "Assign":
            kids = kids[1:]
        if k == K.UNARY_OPERATOR and kids and _unary(c) == "*":
            key = _lkey(kids[0], fn)
            return [["deref", key[1], _text(c)]] if key and key[0] == "p" else [["d", _text(c)]]
        out = []
        for x in kids:
            out += _size(x, fn, depth + 1)
        return out or [["d", _text(c)]]
    if k == K.CALL_EXPR:
        name = c.spelling
        if name in LEN_CALLS:
            return [["len"]]
        return [["call", name]]
    if k == K.DECL_REF_EXPR:
        d = c.referenced
        if d is not None and d.kind == K.ENUM_CONSTANT_DECL:
            return [["c"]]
        key = _lkey(c, fn)
        if key and key[0] in "pv":
            return [list(key)]
        return [["d", _text(c)]]
    if k in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
        key = _lkey(c, fn)
        if k == K.MEMBER_REF_EXPR and key:
            if c.spelling in ("length", "size") and _len_member(c):
                return [["len"]]
        if key and key[0] == "v":
            return [list(key)]
        return [["d", _text(c)]]
    return [["d", _text(c)]]


def _len_member(c):
    d = c.referenced
    if d is None or d.semantic_parent is None:
        return False
    rec = d.semantic_parent.type.spelling
    if any(r in rec for r in LEN_RECORDS):
        return True
    kids = _kids(c)
    base = kids[0].type.spelling if kids else ""
    return any(r in base for r in LEN_RECORDS)


def _op(c):
    try:
        return c.binary_operator.name
    except Exception:  # noqa: BLE001
        return None


def ptr_of(c, fn, depth=0):
    """What a pointer VALUE derives from: list of ['call', name, offset] | ['p', i] | ['v', id] | ['g', name] | ['m', rec, field].
    A value loaded from memory is not a pointer into the file; `&p->x`, `p + k` and an array member are."""
    if c is None or depth > 40:
        return []
    k = c.kind
    if k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
        kids = _kids(c)
        return ptr_of(kids[0], fn, depth + 1) if len(kids) == 1 else []
    if k == K.CALL_EXPR:
        return [["call", c.spelling, c.extent.start.offset]]
    if k == K.BINARY_OPERATOR:
        kids, op = _kids(c), _op(c)
        if len(kids) != 2:
            return []
        if op in ("Assign", "Comma"):
            return ptr_of(kids[1], fn, depth + 1)
        if op in ("Add", "Sub", "And", "Or"):
            out = ptr_of(kids[0], fn, depth + 1)
            return out + (ptr_of(kids[1], fn, depth + 1) if op == "Add" else [])
        return []
    if k == K.CONDITIONAL_OPERATOR:
        kids = _kids(c)
        return ptr_of(kids[1], fn, depth + 1) + ptr_of(kids[2], fn, depth + 1) if len(kids) == 3 else []
    if k == K.UNARY_OPERATOR:
        kids = _kids(c)
        if not kids or _unary(c) != "&":
            return []
        x = _bare(kids[0])
        if x is not None and x.kind in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
            base = _kids(x)
            if base and base[0].type.get_canonical().kind == C.ci.TypeKind.POINTER:
                return ptr_of(base[0], fn, depth + 1)
        return []
    if k in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
        t = c.type.get_canonical().kind
        if t in (C.ci.TypeKind.CONSTANTARRAY, C.ci.TypeKind.INCOMPLETEARRAY):
            if k == K.MEMBER_REF_EXPR:
                base = _kids(c)
                if base and base[0].type.get_canonical().kind == C.ci.TypeKind.POINTER:
                    return ptr_of(base[0], fn, depth + 1)
            return []
        key = _lkey(c, fn)
        return [list(key)] if key else []
    return []


_BLOCKS = {K.COMPOUND_STMT, K.IF_STMT, K.FOR_STMT, K.WHILE_STMT, K.DO_STMT, K.SWITCH_STMT, K.CASE_STMT, K.DEFAULT_STMT,
           K.CONDITIONAL_OPERATOR}


def _walk(c, fn, out, path=()):
    for ch in c.get_children():
        k = ch.kind
        inner_path = path + (ch.extent.start.offset,) if k in _BLOCKS else path
        if k == K.VAR_DECL:
            kids = _kids(ch)
            if kids and ch.type.get_canonical().kind != C.ci.TypeKind.CONSTANTARRAY:
                init = kids[-1]
                out["defs"].append([["v", fn.var_id(ch)], size_of(init, fn), ptr_of(init, fn), ch.extent.end.offset, list(path)])
        elif k == K.BINARY_OPERATOR:
            op, kids = _op(ch), _kids(ch)
            if len(kids) == 2:
                if op == "Assign":
                    lhs = _bare(kids[0])
                    key = _lkey(kids[0], fn)
                    if key:
                        out["defs"].append([list(key), size_of(kids[1], fn), ptr_of(kids[1], fn), ch.extent.end.offset,
                                            list(path)])
                    elif lhs is not None and lhs.kind == K.UNARY_OPERATOR and _unary(lhs) == "*":
                        inner = _kids(lhs)
                        tgt = _lkey(inner[0], fn) if inner else None
                        if tgt and tgt[0] == "p":
                            out["outs"].append([tgt[1], size_of(kids[1], fn), ptr_of(kids[1], fn), ch.extent.end.offset,
                                                list(path)])
                    if ch.type.get_canonical().kind == C.ci.TypeKind.RECORD:
                        r = _bare(kids[1])
                        src = []
                        if r is not None and r.kind == K.UNARY_OPERATOR and _unary(r) == "*":
                            inner = _kids(r)
                            src = ptr_of(inner[0], fn) if inner else []
                        elif r is not None and r.kind in (K.ARRAY_SUBSCRIPT_EXPR, K.MEMBER_REF_EXPR):
                            inner = _kids(r)
                            if inner and inner[0].type.get_canonical().kind == C.ci.TypeKind.POINTER:
                                src = ptr_of(inner[0], fn)
                        if src:
                            out["structs"].append([src, _text(kids[0]), _text(kids[1]), ch.type.get_size(),
                                                   ch.extent.start.offset, ch.location.line, list(path)])
                elif op in RELOPS:
                    out["cmps"].append([size_of(kids[0], fn), size_of(kids[1], fn), ch.extent.start.offset, list(path)])
        elif k == K.RETURN_STMT:
            kids = _kids(ch)
            if kids:
                out["rets"].append([size_of(kids[0], fn), ptr_of(kids[0], fn), ch.extent.start.offset, list(path)])
        elif k == K.CALL_EXPR and ch.spelling:
            args = list(ch.get_arguments())
            rec = []
            for a in args:
                b = _bare(a)
                addr = None
                if b is not None and b.kind == K.UNARY_OPERATOR and _unary(b) == "&":
                    inner = _kids(b)
                    addr = _lkey(inner[0], fn) if inner else None
                rec.append({"s": size_of(a, fn), "p": ptr_of(a, fn), "a": list(addr) if addr else None, "t": _text(a)})
            out["calls"].append([ch.spelling, rec, ch.extent.start.offset, ch.location.line, list(path)])
        _walk(ch, fn, out, inner_path)


_WANT = [None, frozenset()]     # (regex of the names a function body must hold, function names wanted anyway); None: all


def _wanted(c):
    """A function can only matter when it names a source, a reader, a length or a carrier, or is handed a file pointer."""
    rx, names = _WANT
    if rx is None or c.spelling in names:
        return True
    start, end = c.extent.start, c.extent.end
    if start.file is None or end.file is None or start.file.name != end.file.name or end.offset <= start.offset:
        return True
    name = start.file.name
    data = _SOURCE.get(name)
    if data is None:
        data = _SOURCE[name] = Path(name).read_bytes()
    return rx.search(data[start.offset:end.offset].decode("utf-8", "replace")) is not None


def file_scan(tu, path):
    res = []
    for c in tu.cursor.get_children():
        if c.kind != K.FUNCTION_DECL or not c.is_definition() or c.location.file is None:
            continue
        where = c.location.file.name
        r = C.rel(where)
        if r is None or not r.startswith(("src/", "include/")) or (where != path and not r.startswith("include/")):
            continue
        if not _wanted(c):
            continue
        body = [x for x in c.get_children() if x.kind == K.COMPOUND_STMT]
        if not body:
            continue
        fn = _Fn(c)
        out = {"file": r, "fn": c.spelling, "defs": [], "outs": [], "rets": [], "calls": [], "cmps": [], "structs": []}
        _walk(body[0], fn, out)
        out["names"] = [p.spelling for p in c.get_arguments()]
        res.append(out)
    return res


# --- analysis over the facts --------------------------------------------------------------------------------------

def _k(a):
    return tuple(a)


class World:
    def __init__(self, fns):
        self.fns = fns
        self.reads = dict(READS)
        self.forward = set()         # (file, fn) whose reads are judged at the callers
        self.src_ret = {MEMBER_SOURCE}
        self.src_out = set()         # (fn, k): *param k receives a member / file pointer
        self.src_param = {}          # (fn, k): a caller passes one -> the least number of calls it was handed through
        self.src_glob = set()        # ('g', name) / ('m', rec, field)
        self.len_ret = set(LEN_CALLS)
        self.len_out = set()
        self.defs = {}
        self.handed = {}
        for f in fns:
            d = defaultdict(list)
            for key, size, ptr, off, path in f["defs"]:
                d[_k(key)].append((off, size, ptr, tuple(path)))
            self.defs[id(f)] = d

    # -- sizes -----------------------------------------------------------------------------------------------
    def reaching(self, f, key, pos, path):
        """The definitions of `key` that can reach a use at `pos` in the blocks `path`: the last one in an enclosing block and
        those after it (all of them when none comes before: a loop)."""
        defs = self.defs[id(f)].get(key, [])
        before = [d for d in defs if d[0] < pos]
        if not before:
            return defs
        last = max((d[0] for d in before if path[:len(d[3])] == d[3]), default=None)
        return before if last is None else [d for d in before if d[0] >= last]

    def classes(self, f, atoms, pos, seen=(), path=()):
        """{'const', 'len', 'param', 'data'} of a size expression at offset `pos`."""
        out = set()
        for a in atoms:
            tag = a[0]
            if tag == "c":
                out.add("const")
            elif tag == "len":
                out.add("len")
            elif tag == "d":
                out.add("data")
            elif tag == "deref":
                stored = [d for d in f["outs"] if d[0] == a[1] and d[3] < pos]
                key = ("deref", a[1])
                if not stored:
                    out.add("data")
                elif key not in seen:
                    for _index, size, _ptr, off, at in stored:
                        out |= self.classes(f, size, off, seen + (key,), tuple(at))
            elif tag == "call":
                out.add("len" if a[1] in self.len_ret else "data")
            elif tag in ("p", "v"):
                key = _k(a)
                defs = self.reaching(f, key, pos, path)
                sub = set()
                for off, size, _ptr, at in defs:
                    if (key, off) not in seen:
                        sub |= self.classes(f, size, off, seen + ((key, off),), at)
                if tag == "p" and not any(d[0] < pos and path[:len(d[3])] == d[3] for d in defs):
                    sub.add("param")        # the value the caller gave can reach this use
                # a length written into the variable through its address (`fn_1_12ADC8(path, &size)`)
                for name, args, off, _line, _path in f["calls"]:
                    for i, arg in enumerate(args):
                        if arg["a"] and _k(arg["a"]) == key and off < pos and (name, i) in self.len_out:
                            sub.add("len")
                # a variable with no definition is an input of unknown value; one defined from itself only adds nothing
                out |= sub or (set() if defs else {"data"})
        return out if seen else out or {"data"}

    def roots(self, f, atoms, seen=()):
        """The variables and parameters a size expression is computed from."""
        out = set()
        for a in atoms:
            if a[0] in ("p", "v"):
                key = _k(a)
                out.add(key)
                if key not in seen:
                    for _off, size, _ptr, _path in self.defs[id(f)].get(key, []):
                        out |= self.roots(f, size, seen + (key,))
        return out

    def bounded(self, f, atoms, pos):
        roots = self.roots(f, atoms)
        for lhs, rhs, off, path in f["cmps"]:
            if off > pos:
                continue
            for x, y in ((lhs, rhs), (rhs, lhs)):
                if "len" not in self.classes(f, x, off, path=tuple(path)):
                    continue
                if roots and self.roots(f, y) & roots:
                    return True
        return False

    # -- pointers ----------------------------------------------------------------------------------------------
    def tainted(self, f):
        """{variable or parameter of `f` that holds a pointer into a file: calls it was handed through}."""
        t = {("p", k): d for (name, k), d in self.handed.get(f["fn"], ())}
        for name, args, off, _line, path in f["calls"]:
            for i, arg in enumerate(args):
                if arg["a"] and (name, i) in self.src_out:
                    t[_k(arg["a"])] = 0
            # the destination of a read or a copy of a whole file holds that file
            if name in self.reads:
                d, s, _ = self.reads[name]
                if len(args) > max(d, s) and self.classes(f, args[s]["s"], off, path=tuple(path)) == {"len"}:
                    t.update({_k(a): 0 for a in args[d]["p"] if a[0] in "pvgm"})
        changed = True
        while changed:
            changed = False
            for key, _size, ptr, _off, _path in f["defs"]:
                key = _k(key)
                d = self.depth(t, ptr, f)
                if d is not None and d < t.get(key, DEPTH + 1):
                    t[key] = d
                    changed = True
        return t

    def depth(self, t, ptr, f):
        """The calls a file pointer in `ptr` was handed through (None: no file pointer)."""
        best = None
        for a in ptr:
            if a[0] == "call":
                d = 0 if a[1] in self.src_ret else None
            elif _k(a) in t:
                d = t[_k(a)]
            else:
                d = 0 if _k(a) in self.src_glob or (f["file"], _k(a)) in self.src_glob else None
            if d is not None and (best is None or d < best):
                best = d
        return best

    def is_src(self, t, ptr, f):
        return self.depth(t, ptr, f) is not None

    def solve(self):
        for _round in range(12):
            self.handed = defaultdict(list)
            for key, d in self.src_param.items():
                self.handed[key[0]].append((key, d))
            before = (len(self.reads), len(self.src_ret), len(self.src_out), len(self.src_param), len(self.src_glob),
                      len(self.len_ret), len(self.len_out), sum(self.src_param.values()))
            for f in self.fns:
                t = self.tainted(f)
                name = f["fn"]
                for key, d in t.items():
                    if d:
                        continue        # a parameter's pointer is its caller's: it carries no name of its own
                    if key[0] == "g":
                        self.src_glob.add(key)
                    elif key[0] == "m":
                        # a member is a name shared by unrelated records and views: it carries within its file only
                        self.src_glob.add((f["file"], key))
                for size, ptr, off, path in f["rets"]:
                    # only a pointer of the function's own: one its caller handed in would make every caller a holder
                    if self.depth(t, ptr, f) == 0:
                        self.src_ret.add(name)
                    if self.classes(f, size, off, path=tuple(path)) == {"len"} and len(f["rets"]) == 1:
                        self.len_ret.add(name)
                for k, size, ptr, off, _path in f["outs"]:
                    if self.depth(t, ptr, f) == 0:
                        self.src_out.add((name, k))
                    if self.classes(f, size, off, path=tuple(_path)) == {"len"}:
                        self.len_out.add((name, k))
                for callee, args, off, _line, _path in f["calls"]:
                    for i, arg in enumerate(args):
                        d = self.depth(t, arg["p"], f)
                        if d is not None and d < DEPTH and d + 1 < self.src_param.get((callee, i), DEPTH + 1):
                            self.src_param[(callee, i)] = d + 1
                    if callee in self.reads:
                        self._forwarder(f, callee, args, off)
            if before == (len(self.reads), len(self.src_ret), len(self.src_out), len(self.src_param), len(self.src_glob),
                          len(self.len_ret), len(self.len_out), sum(self.src_param.values())):
                break

    def _forwarder(self, f, callee, args, off):
        """`f` passes its own file, buffer and size on: judge its callers instead."""
        d, s, h = self.reads[callee]
        if len(args) <= max(d, s, h):
            return

        def param(atoms):
            ps = [a[1] for a in atoms if a[0] == "p"]
            return ps[0] if len(ps) == 1 and all(a[0] == "p" for a in atoms) else None

        def through(atoms):
            # a size held in a local copy (`len.value = size;`)
            if len(atoms) == 1 and atoms[0][0] == "v":
                defs = self.defs[id(f)].get(_k(atoms[0]), [])
                if len(defs) == 1:
                    return through(defs[0][1])
            return param(atoms)

        ks, kd, kh = through(args[s]["s"]), param(args[d]["p"]), param(args[h]["p"])
        if ks is None or kd is None or kh is None:
            return
        self.forward.add((f["file"], f["fn"]))
        self.reads.setdefault(f["fn"], (kd, ks, kh))

    # -- rows --------------------------------------------------------------------------------------------------
    def rows(self):
        self.handed = defaultdict(list)
        for key, d in self.src_param.items():
            self.handed[key[0]].append((key, d))
        callers = defaultdict(list)
        for f in self.fns:
            for name, args, _off, line, _path in f["calls"]:
                callers[name].append((f, args, line))
        out = {}

        def add(cls, f, msg, atoms, pos, line, path=()):
            kinds = self.classes(f, atoms, pos, path=tuple(path))
            if kinds == {"len"}:
                return
            if self.bounded(f, atoms, pos):
                size, rank = "bounded", "info"
            else:
                if "len" in kinds or len(kinds - {"const"}) > 1:
                    size = "mixed"
                elif "param" in kinds:
                    size = "param"
                elif "data" in kinds:
                    size = "data"
                else:
                    size = "const"
                if cls == "F-copy":
                    rank = "med" if size == "data" else "high"
                else:
                    rank = "low" if size == "data" else "med"
            row = {"cls": cls, "file": f["file"], "fn": f["fn"], "msg": msg, "size": size, "rank": rank, "line": line}
            if size == "param":
                ks = sorted({a[1] for a in self.roots(f, atoms) if a[0] == "p"} | {a[1] for a in atoms if a[0] == "p"})
                row["callers"] = sorted({"%s:%s(%s)" % (g["file"].split("/")[-1], g["fn"], ", ".join(args[k]["t"] for k in ks if k < len(args)))
                                         for g, args, _l in callers.get(f["fn"], [])})[:12]
            key = (cls, f["file"], f["fn"], msg)
            old = out.get(key)
            order = {"high": 3, "med": 2, "low": 1, "info": 0}
            if old is None or order[rank] > order[old["rank"]]:
                out[key] = row

        for f in self.fns:
            if f["fn"] in COPIES:
                continue        # the copy primitive's own body: its callers are the sites
            t = self.tainted(f)
            for name, args, off, line, path in f["calls"]:
                if name in COPIES and len(args) >= 3:
                    d, s, n = COPIES[name]
                    if self.is_src(t, args[s]["p"], f):
                        add("F-copy", f, "`%s` <- %s(`%s`, `%s`)" % (args[d]["t"], name, args[s]["t"], args[n]["t"]),
                            args[n]["s"], off, line, path)
                if name in self.reads and (f["file"], f["fn"]) not in self.forward:
                    d, s, h = self.reads[name]
                    if len(args) > max(d, s, h):
                        add("F-read", f, "`%s` <- %s(`%s`, `%s`)" % (args[d]["t"], name, args[h]["t"], args[s]["t"]),
                            args[s]["s"], off, line, path)
            for src, lhs, rhs, n, off, line, _path in f["structs"]:
                if self.is_src(t, src, f):
                    add("F-copy", f, "`%s` = `%s`" % (lhs, rhs), [["c"]], off, line)
        return sorted(out.values(), key=lambda r: ({"high": 0, "med": 1, "low": 2, "info": 3}[r["rank"]], r["file"], r["fn"], r["msg"]))


def apply_triage(rows, triage):
    used = set()
    for r in rows:
        for i, e in enumerate(triage):
            if e["file"] == r["file"] and e["fn"] == r["fn"] and e.get("msg", "") in r["msg"]:
                used.add(i)
                r["was"], r["rank"], r["why"], r["verdict"] = r["rank"], "info", e["why"], e.get("verdict", "harmless")
                r["triaged"] = True
                break
    return [e for i, e in enumerate(triage) if i not in used]


def _defines(text):
    """The names of the functions a source text defines (a line that starts a definition; good enough to choose files)."""
    return set(re.findall(r"(?m)^[A-Za-z_][^\n;={}()]*?\b([A-Za-z_]\w*)\s*\([^;{}]*\)\s*\{", text))


def run(files, full=False):
    """Rows of the tree. Only what can matter is read: the files that name a source, a read or a length function and, in them,
    the functions that do; then, until nothing is added, those that name a function or a global the analysis found to carry a
    file pointer or a length, and the functions such a pointer is passed to (a round parses the files a NEW name brings).
    `full=True` reads every function of every file (the check of this choice)."""
    text = {f: Path(f).read_text(errors="replace") for f in files}
    defines = {f: _defines(t) for f, t in text.items()}
    mention = set(READS) | LEN_CALLS | {MEMBER_SOURCE}
    define = set()
    new_mention, new_define = set(mention), set()
    facts = {}
    while True:
        rx = re.compile(r"\b(?:%s)\b" % "|".join(sorted(map(re.escape, mention))))
        fresh = re.compile(r"\b(?:%s)\b" % "|".join(sorted(map(re.escape, new_mention)) or ["(?!)"]))
        todo = [f for f in files if full or fresh.search(text[f]) or defines[f] & new_define]
        _WANT[0], _WANT[1] = (None, frozenset()) if full else (rx, frozenset(define))
        print("filecopy_audit: %d of %d files (%d names, %d receivers)" % (len(todo), len(files), len(mention), len(define)),
              file=sys.stderr, flush=True)
        for f, res in zip(todo, C.scan(todo, file_scan, label="files", cache=True,
                                       salt=repr((full, sorted(mention), sorted(define))))):
            facts[f] = res
        fns, seen = [], set()
        for f in files:
            for g in facts.get(f, ()):
                # a header's function, or a unit of another region with the same text, once
                key = json.dumps(g, sort_keys=True)
                if key not in seen:
                    seen.add(key)
                    fns.append(g)
        w = World(sorted(fns, key=lambda f: (f["file"], f["fn"])))
        w.solve()
        found = w.src_ret | {n for n, _ in w.src_out} | w.len_ret | {n for n, _ in w.len_out} | set(w.reads)
        found |= {k[1] for k in w.src_glob if k[0] == "g"}
        handed = {n for n, _ in w.src_param} - set(COPIES)
        new_mention, new_define = found - mention, handed - define
        if full or not (new_mention or new_define):
            return w.rows()
        mention |= new_mention
        define |= new_define


# --- self test ----------------------------------------------------------------------------------------------------

_PRE = """
typedef unsigned int u32;
typedef struct { u32 start; u32 length; } ARCFileInfo;
typedef struct { u32 size; } LoadFile;
extern void *fn_8006A998(ARCFileInfo *i);
extern u32 fn_8006A9AC(ARCFileInfo *i);
extern u32 fn_1_45B2C(LoadFile *f);
extern void fn_80008BA8(void *d, void *s, u32 n);
extern int fn_1_458A0(LoadFile *f, void *d, u32 n, u32 o);
extern void open_(LoadFile *f);
typedef struct { u32 a[4]; } Head;
"""

_CASES = [
    ("M-177 before the fix: a member copied with the size parameter", """
void load(void *dest, u32 size) { ARCFileInfo w; void *r = 0; r = (void *)fn_8006A998(&w); if (r != 0) { fn_80008BA8(dest, r, size); } }
""", [("load", "F-copy", "high", "param")]),
    ("M-177 after the fix: the size is compared with the length", """
void load(void *dest, u32 size) { ARCFileInfo w; void *r = (void *)fn_8006A998(&w); u32 length = fn_8006A9AC(&w);
  if (length < size) size = length; fn_80008BA8(dest, r, size); }
""", [("load", "F-copy", "info", "bounded")]),
    ("a length-sized copy has no row, a constant one through a wrapper and an offset has", """
static void *member(ARCFileInfo *w) { return (char *)fn_8006A998(w) + 4; }
void a(void *dest) { ARCFileInfo w; fn_80008BA8(dest, member(&w), fn_8006A9AC(&w)); }
void b(void *dest) { ARCFileInfo w; void *p = member(&w); fn_80008BA8(dest, p, 0x40); }
""", [("b", "F-copy", "high", "const")]),
    ("an out-parameter and a helper that copies what its caller hands over", """
static void get(ARCFileInfo *w, void **out) { *out = (void *)fn_8006A998(w); }
static void put(void *d, void *s) { fn_80008BA8(d, s, 16); }
void a(void *dest) { ARCFileInfo w; void *p; get(&w, &p); put(dest, p); }
""", [("put", "F-copy", "high", "const")]),
    ("a struct copy out of a member", """
void a(Head *h) { ARCFileInfo w; *h = *(Head *)fn_8006A998(&w); }
""", [("a", "F-copy", "high", "const")]),
    ("a fixed read, a read of the file's length (aligned), a forwarder judged at its caller", """
static void fwd(LoadFile *f, void *d, u32 n) { fn_1_458A0(f, d, n, 0); }
void a(void *d) { LoadFile f; open_(&f); fn_1_458A0(&f, d, 0x800, 0); }
void b(void *d) { LoadFile f; u32 n; open_(&f); n = (fn_1_45B2C(&f) + 31) & ~31; fwd(&f, d, n); }
void c(void *d) { LoadFile f; open_(&f); fwd(&f, d, 0x20); }
""", [("a", "F-read", "med", "const"), ("c", "F-read", "med", "const")]),
    ("a later definition kills an earlier one; a variable rounded from itself stays a length", """
void a(void *d, u32 m) { LoadFile f; u32 n; open_(&f); n = m; n = fn_1_45B2C(&f); n = n + 31; n = n & ~31; fn_1_458A0(&f, d, n, 0); }
""", []),
    ("a definition under a condition does not kill: the read is of a length or a constant", """
void a(void *d, u32 m) { LoadFile f; u32 n; open_(&f); n = fn_1_45B2C(&f); if (m) { n = 0x40; } fn_1_458A0(&f, d, n, 0); }
""", [("a", "F-read", "med", "mixed")]),
    ("the result of the read assigned to the variable that holds its size", """
void a(void *d) { LoadFile f; int n; open_(&f); n = fn_1_45B2C(&f); n = fn_1_458A0(&f, d, n, 0); }
""", []),
    ("a copy of the length stored in an out-parameter", """
void a(void **d, u32 *n) { ARCFileInfo w; void *p = (void *)fn_8006A998(&w); *n = fn_8006A9AC(&w); fn_80008BA8(*d, p, *n); }
""", []),
    ("a function that returns what it is handed is no source for its other callers", """
static void *same(void *p) { return p; }
static void keep(void *p, void **out) { *out = p; }
void a(void) { ARCFileInfo w; void *q; same((void *)fn_8006A998(&w)); keep((void *)fn_8006A998(&w), &q); }
void b(void *dest, void *x) { void *r; keep(x, &r); fn_80008BA8(dest, same(x), 0x40); fn_80008BA8(dest, r, 0x40); }
""", []),
    ("a whole file loaded, then a fixed copy out of it", """
extern void *alloc_(u32 n);
void a(void *dest) { LoadFile f; void *b; u32 n; open_(&f); n = fn_1_45B2C(&f); b = alloc_(n); fn_1_458A0(&f, b, n, 0); fn_80008BA8(dest, b, 0x100); }
""", [("a", "F-copy", "high", "const")]),
]


def selftest():
    fails = 0

    def case(label, ok, detail=""):
        nonlocal fails
        print("%s %s%s" % ("ok  " if ok else "FAIL", label, "" if ok else "\n       " + detail))
        fails += 0 if ok else 1

    index = C.ci.Index.create()
    for label, body, want in _CASES:
        path = str(C.ROOT / "src/__filecopy_selftest.c")
        tu = index.parse(path, args=C.ARGS, unsaved_files=[(path, _PRE + body)])
        _SOURCE[path] = (_PRE + body).encode()
        errors = [d.spelling for d in tu.diagnostics if d.severity >= C.ci.Diagnostic.Error]
        w = World(file_scan(tu, path))
        w.solve()
        got = [(r["fn"], r["cls"], r["rank"], r["size"]) for r in w.rows()]
        case(label, sorted(got) == sorted(want) and not errors, "got %s %s" % (got, errors))
    pin = "818ad51f~1"
    r = subprocess.run(["git", "-C", str(C.ROOT), "show", pin + ":src/rel/main_rel/archive.c"], capture_output=True, text=True)
    if r.returncode:
        print("skip pin %s: the revision is not in this repository" % pin)
    else:
        path = str(C.ROOT / "src/rel/main_rel/archive.c")
        for label, unsaved, want in (("the pre-fix archive.c (%s): fn_1_12A7C4 copies the member with `size`" % pin, [(path, r.stdout)], "high"),
                                     ("the fixed archive.c: the same copy is bounded", [], "info")):
            tu = index.parse(path, args=C.ARGS, unsaved_files=unsaved)
            _SOURCE.pop(path, None)
            if unsaved:
                _SOURCE[path] = r.stdout.encode()
            w = World(file_scan(tu, path))
            w.solve()
            got = [x for x in w.rows() if x["fn"] == "fn_1_12A7C4" and x["cls"] == "F-copy"]
            case(label, len(got) == 1 and got[0]["rank"] == want and "fn_80008BA8(`result`, `size`)" in got[0]["msg"],
                 str(got))
    print("filecopy_audit selftest: %s" % ("FAIL" if fails else "PASS"))
    return 1 if fails else 0


# --- main -----------------------------------------------------------------------------------------------------------

def main():
    argv = sys.argv[1:]
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("files", nargs="*")
    ap.add_argument("--only")
    ap.add_argument("--regional", action="store_true")
    ap.add_argument("--jobs", type=int)
    ap.add_argument("--all", action="store_true", help="also list the low and info rows")
    ap.add_argument("--json")
    ap.add_argument("--triage", default=str(HERE / "filecopy_triage.json"))
    ap.add_argument("--no-triage", action="store_true")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--full", action="store_true", help="parse every file (the check of the file choice)")
    ap.add_argument("--no-scan-cache", action="store_true")
    ap.add_argument("--selftest", action="store_true")
    a = ap.parse_args()
    if a.selftest:
        return selftest()
    files = [str(C.ROOT / f) for f in C.source_files([x for x in argv if x == "--regional"])]
    # the scan is the whole tree (pointers and sizes travel between files); FILE and --only narrow the report
    rows = run(files, a.full)
    triage = [] if a.no_triage or not Path(a.triage).is_file() else json.loads(Path(a.triage).read_text())
    stale = apply_triage(rows, triage)
    if a.files:
        rows = [r for r in rows if any(r["file"].endswith(f) for f in a.files)]
    if a.only:
        rows = [r for r in rows if a.only in r["file"]]
    opened = [r for r in rows if r["rank"] in ("high", "med")]
    for r in rows:
        if r["rank"] in ("low", "info") and not a.all:
            continue
        print("%-4s %s %s:%d %s  %s  size=%s" % (r["rank"], r["cls"], r["file"], r["line"], r["fn"], r["msg"], r["size"]))
        if r.get("callers"):
            print("       callers: " + "; ".join(r["callers"]))
    if stale and not (a.files or a.only) and a.regional:
        for e in stale:
            print("stale triage entry: %s %s %s" % (e["file"], e["fn"], e.get("msg", "")))
    count = defaultdict(int)
    for r in rows:
        count[r["rank"]] += 1
    print("filecopy_audit: %d row(s) (%d high, %d med, %d low, %d info), %d open" % (
        len(rows), count["high"], count["med"], count["low"], count["info"], len(opened)))
    if a.json:
        Path(a.json).write_text(json.dumps(rows, indent=1))
    return 1 if a.check and opened else 0


if __name__ == "__main__":
    sys.exit(main())
