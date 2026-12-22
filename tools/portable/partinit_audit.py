#!/usr/bin/env python3
"""Members of a local record that nothing writes, then stored in persistent memory (M-161, round 18: reserved words of a GXLightObj).

M-161: `fn_1_7BB80` (light.c) copied the caller's local `GXLightObj` into the game's light array (`lights[i] = *obj`). The first three words of a
GXLightObj are reserved and GXInitLight* never writes them, so the copy carried stack garbage into game memory, which online play compares byte
for byte (two machines then differ). The record has no padding (padcopy_audit.py sees padding only): the unwritten bytes are real members that no
statement of the program ever stores. The type is opaque (`u32 data[16]`) and the library fills it through a cast to another struct, so the written
bytes have to be followed across the callee, by offset.

What this audit does (libclang, the port's aarch64 parse like the other audits; `__MWERKS__` branches are not parsed, so a host-only member-wise
arm makes a row disappear):
  1. LOCALS: every automatic variable of record type (or an array of records), and every by-value record parameter, is a ROOT. A pointer
     parameter's pointee is a root too (the callee's view of the caller's local). Every member and array element (a "leaf") has a byte range; a byte or halfword array is split in
     word leaves up to 256 bytes (an opaque `u8 data[0x40]`), a longer scalar array is one coarse leaf (written = any byte of it written).
  2. WRITES, by byte range: a member / element / `*p` / `p->m` / `p[k].m` store (constant indices exact; a variable index covers every element,
     as a loop that fills the table), a whole initialiser (`= {0}`, `= {...}`, `= f()`, any initialiser), a whole assignment, `memset`/`memcpy`/
     `memmove`/`strcpy`/`sprintf`... into the object, and the writes the CALLEE makes through the address it receives (summaries of every function
     of the tree by name, followed through casts of the pointer (`(struct __GXLightObjInt_struct *)lt_obj`), local pointer aliases, `(u8 *)p + K`
     raw offsets and pass-through calls, to a fixpoint). A callee that is not defined in the tree, a function-pointer call, a pointer that moves by a
     variable amount or whose origin is lost may write anything: LENIENT mode treats it as filling the whole object (no row); STRICT mode treats it
     as writing nothing (a row that exists only in strict mode is `low`: the callee is the only evidence).
  3. SINKS (the places where unwritten members become persistent): (a) the record is copied whole into an object that is not automatic
     (`D = L`, `D = *p`, `memcpy(&D, &L, sizeof)`), (b) its address (or the record by value) is passed to a callee whose body copies `*p` / `p[k]`
     into such an object or passes it on to one that does, (c) a function returns it by value and some caller stores the result in such an object.
     The writes the callee makes BEFORE its copy, and the members that the function zeroes AFTER the copy in the destination (`D.data[0] = 0`:
     a host-only arm, the fix of M-161), count as written. Members the code reads (`l.m` as a value) are not reported (a different class: an
     uninitialised read).
  3b. PATHS (class 74, M-176, round 20): a write of a LOCAL root counts for a sink only when it happens on every path to the sink. `fn_1_32A40` of
     game.c sets `status.unk_4..unk_10` in the `if (c)` arm only and copies the whole 0x1C bytes (`fn_1_1566F8` -> `fn_80008BA8`, the game's memcpy
     wrapper, a copier here) in both: a flat reading saw the writes of the other arm and reported nothing. An `if` arm counts as covered when
     it writes the member, or ends in return / goto / break / continue; an `if` without `else` covers nothing; loops, `switch` and `?:` are
     transparent (their writes count), as are parameter roots and callee summaries (flat). Events are ordered by walk order, not by source
     offset: every node of a macro expansion has the offset of the use, so a macro that fills a packet and passes it on (toolkit_b.c BAR) put
     its writes "after" its own sink.
  4. ROWS: for each local and each sink, the leaves inside the copied range that no write before the sink covers. A row is keyed
     `file|function|local:member-set` (`lobj:data[0..2]`); rank: `high` when the destination is a static / global object, a global pointer's pointee
     (a heap pool: `lights[i]`), or reached through a pointer parameter that some caller feeds a static; `med` for a destination of unknown origin;
     `low` otherwise (the strict-only rows, a returned value no caller stores). A triage entry is {file, fn, key, verdict, why} with `key` =
     `local:member-set` (or the full row key) and verdict `harmless` (the evidence in `why`: who reads the member, what retail does, whether the game
     compares those bytes), `fixed` or `held`; `why` is mandatory.

  python3 tools/portable/partinit_audit.py [FILE.c ...] [--only SUBSTR] [--regional] [--jobs N] [--all] [--json OUT] [--triage F | --no-triage]
        [--rev REV] [--text FILE --as REL.c] [--no-scan-cache] [--selftest]
  --all       also the `low` and the triaged rows
  --rev REV   audits the tree of a git revision (a scratch copy and a private scan cache)
  --text FILE --as REL.c   scans FILE's text as if it were src/REL.c (a pre-fix text from `git show REV:path`); the rest of the tree is the live one
  --selftest  inline cases, plus the pre-fix text of light.c (git show 4e6283bd~1:src/rel/main_rel/light.c): high rows for the four callers that
              hand a GXLightObj local to fn_1_7BB80, none for the current file. Exit 1 when a case fails.
  exit status 1 when an untriaged high or med row is shown, 0 otherwise
Not seen: tail padding that retail also has (a `RacerStatus` of six f32 and two u8 copies 0x1C bytes, 2 of them padding: members only here; the host
fix of M-176 zeroes the whole struct anyway), a write or an early exit inside a `switch`, a `goto` that skips a write, a record copied through a loop over words, through a function pointer, or after a pointer to it was stored in memory; a destination that is
a local pointer variable of a function that returns it; a value that flows through a second local (`m = l; store(m)`: the chain stops at the first
copy, `m` is a whole write of itself); writes done by a callee through a global that holds the pointer; the order of a write and a sink inside a
loop (source order decides); bit-fields (their bytes count as one range).
"""
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from collections import defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
if __name__ == "__main__":
    sys.path.insert(0, str(HERE))
    import _usage
    _usage.check_options(sys.argv, __doc__, [__file__, "_clang.py"])


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv and sys.argv.index(name) + 1 < len(sys.argv) else default


def _rev_reexec():
    """--rev REV: extract the revision and run this script again with the copy as the current directory."""
    rev = opt("--rev")
    if not rev or os.environ.get("PARTINIT_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="partinit_rev_")).resolve()
    subprocess.run("git archive %s include src config | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=live)
    (tmp / "build/GFZE01").mkdir(parents=True)
    (tmp / "build/GFZE01/include").symlink_to(live / "build/GFZE01/include")
    args = []
    for i, a in enumerate(sys.argv[1:], 1):
        if a == "--rev" or sys.argv[i - 1] == "--rev":
            continue
        if sys.argv[i - 1] in ("--json", "--triage", "--text"):
            a = str((live / a).resolve())
        args.append(a)
    env = dict(os.environ, PARTINIT_REV_CHILD="1", FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args:
        args += ["--triage", str(HERE / "partinit_triage.json")]
    try:
        r = subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    sys.exit(r.returncode)


if __name__ == "__main__":
    _rev_reexec()

import _clang as C  # noqa: E402
from _clang import K, ci  # noqa: E402

TK = ci.TypeKind
sys.setrecursionlimit(20000)
TRIAGE = HERE / "partinit_triage.json"
ARRAYS = (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY)
BIG = 1 << 30
BLOB_CAP = 256         # a scalar array of more bytes than this is one coarse leaf (touched = written)
LEAF_CAP = 400
EXPAND_CAP = 64        # a variable index expands to this many elements, else the whole array
# fn_80008BA8 / fn_80008BEC are the game's memcpy / memset wrappers (dst, src|value, size): the copy of M-176 goes through them; fn_800791E8 and
# fn_800794F0 are the aligned copy routines fn_80008BA8 dispatches to
MEMCPY = {"memcpy", "memmove", "__builtin_memcpy", "__builtin_memmove", "__builtin___memcpy_chk", "__builtin___memmove_chk", "fn_80008BA8",
          "fn_800791E8", "fn_800794F0"}
MEMSET = {"memset", "__builtin_memset", "__builtin___memset_chk", "fn_80008BEC"}
# library functions that fill their first argument (the pointee, whole): strcpy-like and printf-like writers
FILLERS = {"strcpy", "strncpy", "strcat", "strncat", "sprintf", "snprintf", "vsprintf", "vsnprintf", "bzero", "OSBlockMove", "OSBlockCopy"}


def canon(t):
    return t.get_canonical()


# ------------------------------------------------------------------------------------------------------------ AST helpers

def strip(c):
    """Parentheses, implicit and explicit casts down to the meaningful operand."""
    while c is not None and c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
        kids = [k for k in c.get_children() if k.kind != K.TYPE_REF]
        if not kids:
            break
        c = kids[-1]
    return c


_UNARY = {1: "++", 2: "--", 3: "++", 4: "--", 5: "&", 6: "*", 8: "-", 9: "~", 10: "!"}
_UNARY_FN = []


def unary_op(c):
    """The operator of a unary expression, from libclang's own classification (tokenising an expression that comes out of a big macro costs
    seconds per node: _prolog.c of customize)."""
    import ctypes
    if not _UNARY_FN:
        try:
            f = ci.conf.lib.clang_getCursorUnaryOperatorKind
            f.argtypes, f.restype = [ci.Cursor], ctypes.c_int
            _UNARY_FN.append(f)
        except AttributeError:
            _UNARY_FN.append(None)
    if _UNARY_FN[0] is not None:
        return _UNARY.get(_UNARY_FN[0](c))
    toks = [t.spelling for t in c.get_tokens()]
    for t in (toks[:1] + toks[-1:]):
        if t in ("++", "--", "&", "*", "-", "!", "~"):
            return t
    return None


_SRC = {}


def text_of(c):
    """The source text of an expression (whitespace collapsed, at most 120 characters): the stable spelling of a row key. Read from the file by
    the extent: libclang's token list of an expression that comes out of a big macro has a thousand entries per node."""
    ext = c.extent
    f = ext.start.file
    if f is None:
        return "<expression>"
    data = _SRC.get(f.name)
    if data is None:
        try:
            data = _SRC[f.name] = Path(f.name).read_bytes().decode("latin-1")
        except OSError:
            data = _SRC[f.name] = ""
    res = re.sub(r"\s+", " ", data[ext.start.offset:ext.end.offset]).strip() or "<macro expression>"
    return res if len(res) <= 120 else res[:117] + "..."


def is_static_var(r):
    sc = r.storage_class.name if r.storage_class else "NONE"
    if sc in ("STATIC", "EXTERN"):
        return True
    p = r.semantic_parent
    return not (p is not None and p.kind in (K.FUNCTION_DECL, K.COMPOUND_STMT)) and r.kind == K.VAR_DECL


def var_key(r):
    return "%s@%d" % (r.spelling, r.location.line)


def holds_record(t):
    t = canon(t)
    while t.kind in ARRAYS:
        t = canon(t.element_type)
    return t.kind == TK.RECORD


_EVAL = {}


def _clang_eval(e):
    """clang's own constant evaluator (libclang >= 7): an integer constant expression or None. Tokenising a literal that comes out of a big
    macro costs seconds per node (VI.c), the evaluator does not."""
    import ctypes
    if not _EVAL:
        lib = ci.conf.lib
        try:
            _EVAL["ev"] = lib.clang_Cursor_Evaluate
            _EVAL["ev"].argtypes, _EVAL["ev"].restype = [ci.Cursor], ctypes.c_void_p
            _EVAL["kind"] = lib.clang_EvalResult_getKind
            _EVAL["kind"].argtypes, _EVAL["kind"].restype = [ctypes.c_void_p], ctypes.c_int
            _EVAL["val"] = lib.clang_EvalResult_getAsLongLong
            _EVAL["val"].argtypes, _EVAL["val"].restype = [ctypes.c_void_p], ctypes.c_longlong
            _EVAL["free"] = lib.clang_EvalResult_dispose
            _EVAL["free"].argtypes, _EVAL["free"].restype = [ctypes.c_void_p], None
        except AttributeError:
            _EVAL["ev"] = None
    if _EVAL["ev"] is None:
        return None
    h = _EVAL["ev"](e)
    if not h:
        return None
    try:
        return _EVAL["val"](h) if _EVAL["kind"](h) == 1 else None
    finally:
        _EVAL["free"](h)


def const_eval(e):
    """The integer value of a constant expression (literal, enum, sizeof of a type or an object, + - * << | &) or None."""
    e = strip(e)
    if e is None:
        return None
    k = e.kind
    if canon(e.type).kind in (TK.INT, TK.UINT, TK.LONG, TK.ULONG, TK.LONGLONG, TK.ULONGLONG, TK.SHORT, TK.USHORT, TK.SCHAR, TK.UCHAR, TK.CHAR_S,
                              TK.CHAR_U, TK.ENUM, TK.BOOL):
        v = _clang_eval(e)
        if v is not None or k in (K.INTEGER_LITERAL, K.CXX_UNARY_EXPR, K.BINARY_OPERATOR):
            return v
    if k == K.INTEGER_LITERAL:
        toks = [t.spelling for t in e.get_tokens()]
        if not toks:
            return None
        s = re.sub(r"[uUlL]+$", "", toks[0])
        try:
            return int(s, 0)
        except ValueError:
            try:
                return int(s, 8)
            except ValueError:
                return None
    if k == K.CHARACTER_LITERAL:
        return None
    if k == K.DECL_REF_EXPR and e.referenced is not None and e.referenced.kind == K.ENUM_CONSTANT_DECL:
        return e.referenced.enum_value
    if k == K.UNARY_OPERATOR and unary_op(e) == "-":
        kids = list(e.get_children())
        v = const_eval(kids[0]) if kids else None
        return -v if v is not None else None
    if k == K.CXX_UNARY_EXPR:
        toks = [t.spelling for t in e.get_tokens()]
        if toks[:1] != ["sizeof"]:
            return None
        kids = list(e.get_children())
        if kids and kids[0].kind == K.TYPE_REF:
            return canon(kids[0].type).get_size()
        if kids:
            sz = canon(kids[-1].type).get_size()
            return sz if sz > 0 else None
        return None
    if k == K.BINARY_OPERATOR:
        kids = list(e.get_children())
        if len(kids) != 2:
            return None
        a, b = const_eval(kids[0]), const_eval(kids[1])
        if a is None or b is None:
            return None
        try:
            op = e.binary_operator.name
        except Exception:    # noqa: BLE001
            return None
        return {"Add": a + b, "Sub": a - b, "Mul": a * b, "Shl": a << b if 0 <= b < 40 else None, "Or": a | b, "And": a & b}.get(op)
    return None


# ------------------------------------------------------------------------------------------------------------ leaves

def leaves(t, base, name, out):
    """(start, end, name, coarse) of every member of the type t at byte `base`; a coarse leaf is `touched` when any byte of it is written."""
    t = canon(t)
    if len(out) > LEAF_CAP:
        out.append((base, base + max(t.get_size(), 1), name.rstrip(".") + "[]", True))
        return
    if t.kind == TK.RECORD:
        fs = list(t.get_fields())
        if not fs:
            return
        for f in fs:
            off = base + f.get_field_offsetof() // 8
            if f.is_bitfield():
                bit = base * 8 + f.get_field_offsetof()
                out.append((bit // 8, (bit + max(1, f.get_bitfield_width()) - 1) // 8 + 1, name + (f.spelling or "<bits>"), False))
            else:
                leaves(f.type, off, name + (f.spelling or "<anon>") + ".", out)
    elif t.kind == TK.CONSTANTARRAY:
        et = canon(t.element_type)
        n, es = t.element_count, et.get_size()
        nm = name.rstrip(".")
        if es <= 0:
            out.append((base, base + max(t.get_size(), 1), nm + "[]", True))
        elif et.kind != TK.RECORD and et.kind not in ARRAYS and t.get_size() > BLOB_CAP:
            out.append((base, base + t.get_size(), nm + "[]", True))
        elif et.kind != TK.RECORD and et.kind not in ARRAYS and es < 4 and n > 4:
            # a byte / halfword array (an opaque blob such as `u8 data[0x40]`): one leaf per word, named by its element range
            per = 4 // es
            for i in range(0, n, per):
                out.append((base + i * es, base + min(i + per, n) * es, "%s[%d..%d]" % (nm, i, min(i + per, n) - 1), False))
        else:
            for i in range(n):
                if len(out) > LEAF_CAP:
                    out.append((base + i * es, base + t.get_size(), "%s[%d..]" % (nm, i), True))
                    break
                leaves(et, base + i * es, "%s[%d]." % (nm, i), out)
    else:
        size = t.get_size()
        if size > 0:
            out.append((base, base + size, name.rstrip(".") or "<self>", False))


def fmt_members(names):
    """`data[0]`, `data[1]`, `data[2]`, `k` -> `data[0..2], k`: runs of one array's indices (or index ranges) collapse."""
    runs, order = {}, []
    for n in names:
        m = re.fullmatch(r"(.*)\[(\d+)(?:\.\.(\d+))?\]", n)
        key, rng = (m.group(1), (int(m.group(2)), int(m.group(3) or m.group(2)))) if m else (n, None)
        if key not in runs:
            runs[key] = []
            order.append(key)
        runs[key].append(rng)
    out = []
    for key in order:
        rs = runs[key]
        if rs == [None]:
            out.append(key)
            continue
        merged = []
        for a, b in sorted(r for r in rs if r is not None):
            if merged and a <= merged[-1][1] + 1:
                merged[-1][1] = max(merged[-1][1], b)
            else:
                merged.append([a, b])
        out += ["%s[%d]" % (key, a) if a == b else "%s[%d..%d]" % (key, a, b) for a, b in merged]
    return ", ".join(out)


# ------------------------------------------------------------------------------------------------------------ extraction

class Fn:
    """One function body: the parameter and local roots, the pointer aliases and the events (plain data at the end)."""

    def __init__(self, fd, rel):
        self.fd, self.rel, self.name = fd, rel, fd.spelling
        self.params = {}               # var_key -> index
        self.pinfo = []                # per parameter: dict(name, kind)
        self.locals = {}               # var_key -> dict
        self.alias = {}                # pointer variable key -> set of (root, off|None, exact)
        self.alias_unk = set()         # pointer variables that may also point somewhere else
        self.consumed = set()          # hashes of `&x` nodes that an alias or a call argument accounts for
        self.dclass_memo = {}
        self.events = []
        self.paths = {}                # event number -> ((if offset, arm), ...) it executes under
        self.ifs = {}                  # if id -> (then arm ends the path, else arm ends the path)
        self.dwrites = []
        self.calls = []                # (callee, j, classes) for static_params
        self.callassign = []
        self.ptr_cls = {}              # pointer variable key -> classes of the object it points at (not automatic) or None
        self.ptr_cls_ready = False
        for i, a in enumerate(fd.get_arguments()):
            self.params[var_key(a)] = i
            t = canon(a.type)
            kind = "ptr" if t.kind == TK.POINTER else ("rec" if t.kind == TK.RECORD else "other")
            self.pinfo.append(dict(name=a.spelling, kind=kind))


def root_of_var(fn, r):
    """The root name of a variable cursor: a tracked local record, a by-value record parameter, or None."""
    if r is None:
        return None
    if r.kind == K.PARM_DECL:
        i = fn.params.get(var_key(r))
        return ("P:%d" % i) if i is not None and canon(r.type).kind == TK.RECORD else None
    if r.kind == K.VAR_DECL and not is_static_var(r) and holds_record(r.type):
        return "L:" + var_key(r)
    return None


def lv_ranges(fn, e):
    """[(root, start, end, exact)] the byte ranges an lvalue designates inside the roots, or None when it is no object of a root."""
    e = strip(e)
    if e is None:
        return None
    k = e.kind
    kids = list(e.get_children())
    size = canon(e.type).get_size()
    if k == K.DECL_REF_EXPR:
        root = root_of_var(fn, e.referenced)
        return [(root, 0, size, True)] if root else None
    if k == K.MEMBER_REF_EXPR and kids:
        f = e.referenced
        if f is None or f.kind != K.FIELD_DECL:
            return None
        fo = f.get_field_offsetof()
        if fo < 0:
            return None
        s0 = fo // 8
        e0 = s0 + max(size, 1)
        if f.is_bitfield():
            e0 = (fo + max(1, f.get_bitfield_width()) - 1) // 8 + 1
        base = strip(kids[0])
        if base is None:
            return None
        if canon(base.type).kind == TK.POINTER:
            tg = ptr_targets(fn, base)
            return [(r, (o + s0) if o is not None else 0, (o + e0) if o is not None else BIG, ex and o is not None) for r, o, ex in tg] or None
        rs = lv_ranges(fn, base)
        return [(r, s + s0, s + e0, ex) for r, s, e1, ex in rs] if rs else None
    if k == K.ARRAY_SUBSCRIPT_EXPR and len(kids) >= 2:
        base = strip(kids[0])
        if base is None:
            return None
        idx = const_eval(kids[1])
        bt = canon(base.type)
        if bt.kind in ARRAYS:
            rs = lv_ranges(fn, base)
            if not rs:
                return None
            es = canon(bt.element_type).get_size()
            n = bt.element_count if bt.kind == TK.CONSTANTARRAY else -1
            out = []
            for r, s, e1, ex in rs:
                if idx is not None and es > 0 and (n < 0 or 0 <= idx < n):
                    out.append((r, s + idx * es, s + idx * es + max(size, 1), ex))
                elif es > 0 and 0 < n <= EXPAND_CAP:
                    out += [(r, s + i * es, s + i * es + max(size, 1), False) for i in range(n)]
                else:
                    out.append((r, s, e1, False))
            return out
        tg = ptr_targets(fn, base)
        out = []
        for r, o, ex in tg:
            if o is not None and idx is not None:
                out.append((r, o + idx * max(size, 1), o + idx * max(size, 1) + max(size, 1), ex))
            else:
                out.append((r, 0, BIG, False))
        return out or None
    if k == K.UNARY_OPERATOR and unary_op(e) == "*" and kids:
        tg = ptr_targets(fn, kids[0])
        return [(r, o if o is not None else 0, (o + max(size, 1)) if o is not None else BIG, ex and o is not None) for r, o, ex in tg] or None
    return None


def ptr_targets(fn, e, mark=True):
    """[(root, offset or None, exact)] the roots a pointer-valued expression points into (None offset: moves by a variable amount)."""
    e = strip(e)
    if e is None:
        return []
    k = e.kind
    t = canon(e.type)
    if k == K.DECL_REF_EXPR:
        r = e.referenced
        if r is None or r.kind not in (K.VAR_DECL, K.PARM_DECL):
            return []
        if t.kind in ARRAYS:
            root = root_of_var(fn, r) if r.kind == K.VAR_DECL else None
            return [(root, 0, True)] if root else []
        if t.kind == TK.POINTER:
            key = var_key(r)
            al = fn.alias.get(key, set())
            ex = len(al) == 1 and key not in fn.alias_unk
            return [(rt, off, ex and ok) for rt, off, ok in al]
        return []
    if k == K.UNARY_OPERATOR and unary_op(e) == "&":
        kids = list(e.get_children())
        rs = lv_ranges(fn, kids[0]) if kids else None
        if not rs:
            return []
        if mark:
            fn.consumed.add(e.hash)
        if len(rs) == 1:
            r, s, e1, ex = rs[0]
            return [(r, s, ex)]
        by = {}
        for r, s, e1, ex in rs:
            by[r] = min(by.get(r, s), s)
        return [(r, o, False) for r, o in by.items()]
    if t.kind in ARRAYS and k in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
        rs = lv_ranges(fn, e)
        if not rs:
            return []
        by = {}
        for r, s, e1, ex in rs:
            by[r] = min(by.get(r, s), s)
        return [(r, o, len(rs) == 1 and rs[0][3]) for r, o in by.items()]
    if k == K.BINARY_OPERATOR:
        try:
            op = e.binary_operator.name
        except Exception:    # noqa: BLE001
            return []
        if op in ("Add", "Sub"):
            kids = list(e.get_children())
            ptr = next((x for x in kids if canon(x.type).kind in (TK.POINTER,) + ARRAYS), None)
            other = next((x for x in kids if x is not ptr), None)
            if ptr is None or other is None:
                return []
            pt = canon(e.type)
            pe = pt.get_pointee() if pt.kind == TK.POINTER else None
            es = max(canon(pe).get_size(), 1) if pe is not None else 1
            c = const_eval(other)
            out = []
            for r, o, ex in ptr_targets(fn, ptr, mark):
                if o is not None and c is not None:
                    out.append((r, o + (c if op == "Add" else -c) * es, ex))
                else:
                    out.append((r, None, False))
            return out
        return []
    if k == K.CONDITIONAL_OPERATOR:
        kids = list(e.get_children())
        if len(kids) == 3:
            return [(r, o, False) for r, o, ex in ptr_targets(fn, kids[1], mark) + ptr_targets(fn, kids[2], mark)]
    return []


def build_aliases(fn, nodes):
    """Pointer variables (parameters included) -> the roots they point into, to a fixpoint over their assignments."""
    assigns = []                       # (var key, rhs expression or "move")
    for c in nodes:
        if c.kind == K.VAR_DECL and canon(c.type).kind == TK.POINTER and not is_static_var(c):
            init = [k for k in c.get_children() if k.kind not in (K.TYPE_REF, K.PARM_DECL, K.UNEXPOSED_ATTR)]
            if init:
                assigns.append((var_key(c), init[-1]))
        elif c.kind == K.BINARY_OPERATOR:
            kids = list(c.get_children())
            try:
                op = c.binary_operator.name
            except Exception:    # noqa: BLE001
                continue
            lhs = strip(kids[0]) if len(kids) == 2 else None
            if op == "Assign" and lhs is not None and lhs.kind == K.DECL_REF_EXPR and canon(lhs.type).kind == TK.POINTER \
                    and lhs.referenced is not None and lhs.referenced.kind in (K.VAR_DECL, K.PARM_DECL) and not is_static_var(lhs.referenced):
                assigns.append((var_key(lhs.referenced), kids[1]))
        elif c.kind == K.COMPOUND_ASSIGNMENT_OPERATOR:
            kids = list(c.get_children())
            lhs = strip(kids[0]) if kids else None
            if lhs is not None and lhs.kind == K.DECL_REF_EXPR and canon(lhs.type).kind == TK.POINTER and lhs.referenced is not None:
                assigns.append((var_key(lhs.referenced), "move"))
        elif c.kind == K.UNARY_OPERATOR and unary_op(c) in ("++", "--"):
            kids = list(c.get_children())
            lhs = strip(kids[0]) if kids else None
            if lhs is not None and lhs.kind == K.DECL_REF_EXPR and canon(lhs.type).kind == TK.POINTER and lhs.referenced is not None:
                assigns.append((var_key(lhs.referenced), "move"))
    for a in fn.fd.get_arguments():
        if canon(a.type).kind == TK.POINTER:
            fn.alias[var_key(a)] = {("P:%d" % fn.params[var_key(a)], 0, True)}
    for _ in range(5):
        changed = False
        for key, rhs in assigns:
            cur = fn.alias.setdefault(key, set())
            if rhs == "move":
                new = {(r, None, False) for r, o, ex in cur}
                unk = False
            else:
                tg = ptr_targets(fn, rhs, mark=True)
                new = {(r, o, True) for r, o, ex in tg}
                unk = not tg
            if unk and key not in fn.alias_unk:
                fn.alias_unk.add(key)
                changed = True
            if not new <= cur:
                cur |= new
                changed = True
        if not changed:
            break


# destination classes: where a non-automatic object lives

def _classes_of_ptr_var(fn, r):
    """Classes of the pointee of a local pointer variable: the union over its assignments (each: dest_ptr of the right-hand side)."""
    return fn.ptr_cls.get(var_key(r), {"unk"})


def dest_ptr(fn, e):
    """Classes of the object a pointer-valued expression points at, or None when it is automatic: static / gptr (a global pointer's pointee) /
    p<i> (a pointer parameter) / mem (a pointer loaded from memory) / unk."""
    e = strip(e)
    if e is None:
        return {"unk"}
    k, t = e.kind, canon(e.type)
    if k == K.DECL_REF_EXPR:
        r = e.referenced
        if r is None or r.kind not in (K.VAR_DECL, K.PARM_DECL):
            return {"unk"}
        if t.kind in ARRAYS:
            return {"static"} if (r.kind == K.VAR_DECL and is_static_var(r)) else None
        if r.kind == K.PARM_DECL:
            i = fn.params.get(var_key(r))
            return {"p%d" % i} if i is not None else {"unk"}
        if is_static_var(r):
            return {"gptr"}
        return _classes_of_ptr_var(fn, r)
    if k == K.UNARY_OPERATOR and unary_op(e) == "&":
        kids = list(e.get_children())
        return dest_lv(fn, kids[0]) if kids else {"unk"}
    if k == K.BINARY_OPERATOR:
        kids = list(e.get_children())
        for x in kids:
            if canon(x.type).kind in (TK.POINTER,) + ARRAYS:
                return dest_ptr(fn, x)
        return {"unk"}
    if k == K.CONDITIONAL_OPERATOR:
        kids = list(e.get_children())
        if len(kids) == 3:
            a, b = dest_ptr(fn, kids[1]), dest_ptr(fn, kids[2])
            return (a or set()) | (b or set()) or None
    if t.kind in ARRAYS and k in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
        return dest_lv(fn, e)
    if k in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR, K.UNARY_OPERATOR):
        return {"mem"}
    return {"unk"}


def dest_lv(fn, e):
    """Classes of the object an lvalue lives in, or None when it is automatic (a local, a by-value parameter)."""
    e = strip(e)
    if e is None:
        return {"unk"}
    k = e.kind
    kids = list(e.get_children())
    if k == K.DECL_REF_EXPR:
        r = e.referenced
        if r is None or r.kind not in (K.VAR_DECL, K.PARM_DECL):
            return {"unk"}
        return {"static"} if (r.kind == K.VAR_DECL and is_static_var(r)) else None
    if k == K.MEMBER_REF_EXPR and kids:
        base = strip(kids[0])
        if base is None:
            return {"unk"}
        if canon(base.type).kind == TK.POINTER:
            return dest_ptr(fn, base)
        return dest_lv(fn, base)
    if k == K.ARRAY_SUBSCRIPT_EXPR and len(kids) >= 2:
        base = strip(kids[0])
        if base is not None and canon(base.type).kind in ARRAYS:
            return dest_lv(fn, base)
        return dest_ptr(fn, base)
    if k == K.UNARY_OPERATOR and unary_op(e) == "*" and kids:
        return dest_ptr(fn, kids[0])
    if k == K.COMPOUND_LITERAL_EXPR:
        return None
    return {"unk"}


def dbase(fn, e):
    """(base text, byte offset) of a destination lvalue: member and constant-index steps are folded into the offset, so that `lights[i]` and
    `lights[i].data[0]` share the base `lights[i]` (the stores after a copy are matched against the copy by this pair)."""
    off = 0
    while True:
        e = strip(e)
        if e is None:
            return "?", off
        kids = list(e.get_children())
        if e.kind == K.MEMBER_REF_EXPR and kids:
            f = e.referenced
            fo = f.get_field_offsetof() if f is not None and f.kind == K.FIELD_DECL else -1
            if fo < 0:
                return text_of(e), off
            off += fo // 8
            base = strip(kids[0])
            if canon(base.type).kind == TK.POINTER:
                return text_of(base), off
            e = base
            continue
        if e.kind == K.ARRAY_SUBSCRIPT_EXPR and len(kids) >= 2:
            c = const_eval(kids[1])
            base = strip(kids[0])
            bt = canon(base.type)
            es = canon(e.type).get_size()
            if c is not None and es > 0:
                off += c * es
                if bt.kind in ARRAYS:
                    e = base
                    continue
                return text_of(base), off
            return text_of(e), off
        if e.kind == K.UNARY_OPERATOR and unary_op(e) == "*" and kids:
            return text_of(strip(kids[0])), off
        return text_of(e), off


def derive_ptr_classes(fn, nodes):
    """Classes of the pointee of each local pointer variable (fixpoint over its assignments), for destinations such as `T *d = &g; *d = l`."""
    assigns = []
    for c in nodes:
        if c.kind == K.VAR_DECL and canon(c.type).kind == TK.POINTER and not is_static_var(c):
            init = [k for k in c.get_children() if k.kind not in (K.TYPE_REF, K.PARM_DECL, K.UNEXPOSED_ATTR)]
            assigns.append((var_key(c), init[-1] if init else None))
        elif c.kind == K.BINARY_OPERATOR:
            kids = list(c.get_children())
            try:
                op = c.binary_operator.name
            except Exception:    # noqa: BLE001
                continue
            lhs = strip(kids[0]) if len(kids) == 2 else None
            if op == "Assign" and lhs is not None and lhs.kind == K.DECL_REF_EXPR and canon(lhs.type).kind == TK.POINTER \
                    and lhs.referenced is not None and lhs.referenced.kind == K.VAR_DECL and not is_static_var(lhs.referenced):
                assigns.append((var_key(lhs.referenced), kids[1]))
    fn.ptr_cls = {}
    for _ in range(5):
        changed = False
        for key, rhs in assigns:
            cls = {"unk"} if rhs is None else dest_ptr(fn, rhs)
            if cls is None:         # points at an automatic object: the destination dies with the frame
                cls = set()
            cur = fn.ptr_cls.setdefault(key, set())
            if not cls <= cur:
                cur |= cls
                changed = True
        if not changed:
            break


def dest_info(fn, lhs):
    """The destination descriptor of a copy into `lhs` (None when automatic): classes, base text and offset for the stores that follow."""
    cls = dest_lv(fn, lhs)
    if cls is None or not cls:
        return None
    base, off = dbase(fn, lhs)
    return dict(classes=sorted(cls), base=base, off=off, text=text_of(lhs))


def dest_info_ptr(fn, ptr):
    cls = dest_ptr(fn, ptr)
    if cls is None or not cls:
        return None
    return dict(classes=sorted(cls), base=text_of(strip(ptr)), off=0, text=text_of(ptr))


def ev_off(c):
    return c.extent.start.offset


def analyse_function(fd, rel, facts):
    body = next((k for k in fd.get_children() if k.kind == K.COMPOUND_STMT), None)
    if body is None:
        return
    fn = Fn(fd, rel)
    nodes, stack = [], [body]
    while stack:
        c = stack.pop()
        nodes.append(c)
        stack.extend(reversed(list(c.get_children())))
    for c in nodes:
        if c.kind == K.VAR_DECL and not is_static_var(c) and holds_record(c.type):
            lv = []
            leaves(c.type, 0, "", lv)
            fn.locals["L:" + var_key(c)] = dict(name=c.spelling, T=canon(c.type).spelling.replace("struct ", ""), line=c.location.line,
                                                size=canon(c.type).get_size(), leaves=lv)
    build_aliases(fn, nodes)
    derive_ptr_classes(fn, nodes)
    ev = fn.events

    cur = []                           # the (if id, arm) pairs around the node being walked
    seq = [0]

    def tick():
        seq[0] += 1
        return seq[0]

    def add(*t):
        """Events are ordered by this running number, not by source offset: every node a macro expands to has the offset of the use
        (BAR(...) of toolkit_b.c writes a packet and passes it on at one offset)."""
        n = tick()
        ev.append((t[0], n) + t[2:])
        fn.paths[n] = tuple(cur)

    def ends_path(c):
        """An if arm that cannot fall through: its last statement is a return / goto / break / continue."""
        while c is not None and c.kind == K.COMPOUND_STMT:
            kids = list(c.get_children())
            c = kids[-1] if kids else None
        return c is not None and c.kind in (K.RETURN_STMT, K.GOTO_STMT, K.BREAK_STMT, K.CONTINUE_STMT)

    def walk_if(c, ctx):
        kids = list(c.get_children())
        if len(kids) < 2:
            for x in kids:
                walk(x, "r")
            return
        o = tick()
        fn.ifs[o] = (ends_path(kids[1]), len(kids) > 2 and ends_path(kids[2]))
        walk(kids[0], "r")
        for arm, node in ((0, kids[1]), (1, kids[2] if len(kids) > 2 else None)):
            if node is not None:
                cur.append((o, arm))
                walk(node, "r")
                cur.pop()

    def write_ranges(off, rs, esc=False):
        for r, s, e1, ex in rs:
            add("w", off, r, s, e1)

    def chain_inside(c):
        """Walk what an lvalue chain evaluates besides the object itself: index expressions and pointer bases."""
        c = strip(c)
        if c is None:
            return
        kids = list(c.get_children())
        if c.kind == K.MEMBER_REF_EXPR and kids:
            b = strip(kids[0])
            if b is not None and canon(b.type).kind == TK.POINTER:
                walk(b, "r")
            else:
                chain_inside(b)
        elif c.kind == K.ARRAY_SUBSCRIPT_EXPR and len(kids) >= 2:
            b = strip(kids[0])
            if b is not None and canon(b.type).kind in ARRAYS:
                chain_inside(b)
            else:
                walk(b, "r")
            walk(kids[1], "r")
        elif c.kind == K.UNARY_OPERATOR and kids:
            walk(kids[0], "r")

    def is_chain(c):
        if c is None:
            return False
        if c.kind in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
            return True
        if c.kind == K.DECL_REF_EXPR:
            return c.referenced is not None and c.referenced.kind in (K.VAR_DECL, K.PARM_DECL)
        return c.kind == K.UNARY_OPERATOR and unary_op(c) == "*"

    def sinks_of(src, off, kind, dest, varlen=False):
        rs = lv_ranges(fn, src)
        if not rs or dest is None:
            return
        for r, s, e1, ex in rs:
            if ex and e1 < BIG:
                add("sink", off, r, s, e1, dest, kind, varlen)

    def handle_call(c):
        kids = list(c.get_children())
        ce = strip(kids[0]) if kids else None
        callee = ce.spelling if ce is not None and ce.kind == K.DECL_REF_EXPR and ce.referenced is not None and ce.referenced.kind == K.FUNCTION_DECL else None
        args = kids[1:]
        off = ev_off(c)
        if callee in MEMSET and len(args) >= 3 or callee in MEMCPY and len(args) >= 3:
            n = const_eval(args[2])
            for r, o, ex in ptr_targets(fn, args[0]):
                add("w", off, r, o if o is not None else 0, (o + n) if (o is not None and n is not None) else BIG)
            di = dest_info_ptr(fn, args[0])
            if di is not None:
                fn.dwrites.append((tick(), di["base"], di["off"], n if n is not None else BIG))
            if callee in MEMCPY:
                if di is not None:
                    for r, o, ex in ptr_targets(fn, args[1]):
                        if o is not None and ex:
                            lo, hi = o, (o + n) if n is not None else BIG
                            if hi == BIG:
                                continue
                            add("sink", off, r, lo, hi, di, "memcpy", False)
            for a in args:
                a2 = strip(a)
                if a2 is not None and a2.kind == K.UNARY_OPERATOR and unary_op(a2) == "&":
                    chain_inside(list(a2.get_children())[0])
                else:
                    walk(a, "r")
            return
        # what each argument of this call points at (a non-automatic class list, [] for a local or a value): a callee's sink through its
        # parameter p<k> is a store into THIS list, not into a pointer of unknown origin
        argcls = []
        for a in args:
            at0 = canon(a.type)
            argcls.append(sorted(dest_ptr(fn, a) or ()) if at0.kind in (TK.POINTER,) + ARRAYS else [])
        for j, a in enumerate(args):
            a2 = strip(a)
            at = canon(a.type)
            if at.kind in (TK.POINTER,) + ARRAYS:
                tg = ptr_targets(fn, a)
                cls = argcls[j]
                if cls:
                    fn.calls.append((callee, j, cls))
                fill = callee in FILLERS and j == 0
                for r, o, ex in tg:
                    if fill:
                        add("w", off, r, o if o is not None else 0, BIG)
                    else:
                        add("call", off, callee, j, r, o, False, argcls)
                if a2 is not None and a2.kind == K.UNARY_OPERATOR and unary_op(a2) == "&":
                    chain_inside(list(a2.get_children())[0])
                elif a2 is not None and a2.kind in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) and at.kind in ARRAYS:
                    chain_inside(a2)
                else:
                    walk(a, "r")
            elif at.kind == TK.RECORD and is_chain(a2):
                rs = lv_ranges(fn, a2)
                for r, s, e1, ex in rs or []:
                    add("call", off, callee, j, r, s, True, argcls)
                chain_inside(a2)
            else:
                walk(a, "r")

    def walk(c, ctx="r"):
        if c is None:
            return
        k = c.kind
        if k in (K.UNEXPOSED_EXPR, K.PAREN_EXPR, K.CSTYLE_CAST_EXPR):
            for x in c.get_children():
                if x.kind != K.TYPE_REF:
                    walk(x, ctx)
            return
        if k == K.CXX_UNARY_EXPR:      # sizeof / alignof: nothing is evaluated
            return
        if k == K.IF_STMT:
            walk_if(c, ctx)
            return
        if k == K.CALL_EXPR:
            handle_call(c)
            return
        if k == K.VAR_DECL:
            kids = [x for x in c.get_children() if x.kind not in (K.TYPE_REF, K.PARM_DECL, K.UNEXPOSED_ATTR)]
            if not is_static_var(c) and holds_record(c.type):
                # a record has an initialiser when it has any child; an array's other children are its size expressions
                if (kids if canon(c.type).kind == TK.RECORD else [x for x in kids if x.kind == K.INIT_LIST_EXPR]):
                    add("w", ev_off(c), "L:" + var_key(c), 0, canon(c.type).get_size())
            for x in kids:
                walk(x, "r")
            return
        if k in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR):
            kids = list(c.get_children())
            if len(kids) != 2:
                for x in kids:
                    walk(x, "r")
                return
            try:
                op = c.binary_operator.name
            except Exception:    # noqa: BLE001
                op = "?"
            lhs, rhs = strip(kids[0]), kids[1]
            if op == "Assign" and is_chain(lhs):
                off = ev_off(c)
                rs = lv_ranges(fn, lhs)
                if rs:
                    write_ranges(off, rs)
                lt = canon(lhs.type)
                di = dest_info(fn, lhs)
                if di is not None:
                    fn.dwrites.append((tick(), di["base"], di["off"], max(lt.get_size(), 1)))
                    if lt.kind == TK.RECORD:
                        r2 = strip(rhs)
                        if r2 is not None and r2.kind == K.CALL_EXPR:
                            c2 = list(r2.get_children())
                            ce = strip(c2[0]) if c2 else None
                            if ce is not None and ce.kind == K.DECL_REF_EXPR and ce.referenced is not None and ce.referenced.kind == K.FUNCTION_DECL:
                                fn.callassign.append((ce.spelling, di, rel_line(c)))
                        elif is_chain(r2):
                            sinks_of(r2, off, "copy", di)
                chain_inside(lhs)
                walk(rhs, "r")
                return
            if op in ("Assign",) and not is_chain(lhs):
                walk(kids[0], "r")
                walk(rhs, "r")
                return
            # compound assignment: a read and a write of the lvalue
            if is_chain(lhs):
                walk_lv(lhs, "rw", ev_off(c))
                walk(rhs, "r")
                return
            for x in kids:
                walk(x, "r")
            return
        if k == K.UNARY_OPERATOR:
            op = unary_op(c)
            kids = list(c.get_children())
            if op == "&" and kids:
                if c.hash not in fn.consumed:
                    rs = lv_ranges(fn, kids[0])
                    for r, s, e1, ex in rs or []:
                        add("esc", ev_off(c), r)
                chain_inside(kids[0])
                return
            if op in ("++", "--") and kids and is_chain(strip(kids[0])):
                walk_lv(strip(kids[0]), "rw", ev_off(c))
                return
            if op == "*" and is_chain(c):
                walk_lv(c, ctx, ev_off(c))
                return
        if is_chain(c) and k != K.UNARY_OPERATOR:
            walk_lv(c, ctx, ev_off(c))
            return
        if k == K.RETURN_STMT:
            kids = list(c.get_children())
            if kids:
                r0 = strip(kids[0])
                if r0 is not None and canon(r0.type).kind == TK.RECORD and is_chain(r0):
                    sinks_of(r0, ev_off(c), "return", dict(ret=fn.name, classes=[], base="", off=0, text="return value"))
                walk(kids[0], "r")
            return
        for x in c.get_children():
            if x.kind != K.TYPE_REF:
                walk(x, "r")

    def walk_lv(c, ctx, off):
        """An lvalue chain used as a value (`r`: a member read) or modified (`rw`)."""
        t = canon(c.type)
        rs = lv_ranges(fn, c)
        for r, s, e1, ex in rs or []:
            if t.kind not in ARRAYS and t.kind != TK.RECORD:
                add("r", off, r, s, e1)
            if "w" in ctx:
                add("w", off, r, s, e1)
        chain_inside(c)

    for ch in body.get_children():
        walk(ch, "r")
    # a record-typed by-value parameter or a pointer parameter is a root of its own: record the sizes the join needs
    ptypes = []
    for a in fd.get_arguments():
        t = canon(a.type)
        if t.kind == TK.POINTER:
            pe = canon(t.get_pointee())
            ptypes.append(max(pe.get_size(), 1) if pe.kind != TK.VOID else 1)
        elif t.kind == TK.RECORD:
            ptypes.append(t.get_size())
        else:
            ptypes.append(0)
    facts["funcs"].append(dict(name=fn.name, file=rel, line=fd.location.line, params=fn.pinfo, psize=ptypes, locals=fn.locals, events=ev,
                               paths=fn.paths, ifs=fn.ifs, dwrites=fn.dwrites, calls=fn.calls, callassign=fn.callassign))


def rel_line(c):
    return c.location.line


def extract(tu, path):
    facts = {"funcs": []}
    if C.rel(path) is None:
        return facts
    for k in tu.cursor.get_children():
        loc = k.location
        if loc.file is None or C.rel(loc.file.name) is None:
            continue
        r = C.rel(loc.file.name)
        if k.kind == K.FUNCTION_DECL and k.is_definition() and not r.startswith("build/"):
            analyse_function(k, r, facts)
    return facts


def file_scan(tu, path):
    return extract(tu, path)


def scan_text(path, text):
    _SRC[path] = text           # text_of reads the unsaved text, not the file on disk
    try:
        tu = ci.Index.create().parse(path, args=C.ARGS, unsaved_files=[(path, text)])
        return extract(tu, path)
    finally:
        _SRC.pop(path, None)


# ------------------------------------------------------------------------------------------------------------ the join

def merge(iv):
    out = []
    for s, e in sorted(iv):
        if out and s <= out[-1][1]:
            out[-1] = (out[-1][0], max(out[-1][1], e))
        else:
            out.append((s, e))
    return out


def intersect(a, b):
    """Intersection of two merged interval lists."""
    out, i, j = [], 0, 0
    while i < len(a) and j < len(b):
        lo, hi = max(a[i][0], b[j][0]), min(a[i][1], b[j][1])
        if lo < hi:
            out.append((lo, hi))
        if a[i][1] < b[j][1]:
            i += 1
        else:
            j += 1
    return out


def covered(iv, s, e):
    return any(a <= s and e <= b for a, b in iv)


def touched(iv, s, e):
    return any(a < e and s < b for a, b in iv)


class World:
    def __init__(self, results):
        self.funcs = defaultdict(list)       # name -> [fn records]
        self.all = []
        for r in results:
            for f in r["funcs"]:
                f["by"] = defaultdict(list)
                for e in f["events"]:
                    f["by"][e[2] if e[0] != "call" else e[4]].append(e)
                self.funcs[f["name"]].append(f)
                self.all.append(f)
        self.W = {"strict": {}, "len": {}}
        self.S = {}
        self.static_params = set()
        self.callassign = defaultdict(list)
        for f in self.all:
            for callee, di, line in f["callassign"]:
                self.callassign[callee].append(di)

    # -- coverage of a root before an offset
    def eff(self, f, root, O, mode):
        """Intervals of `root` that are written before offset O. A LOCAL root asked at a sink (O given) counts a write only when it
        happens on EVERY path to the sink (an `if` arm that does not write is not covered by the other arm; an arm that ends in return /
        goto / break / continue is vacuously covered; loops and switches are transparent: their writes count). Parameter roots and
        summaries (O None) keep the flat reading: a callee is trusted to fill what it fills somewhere."""
        items = []
        for e in f["by"].get(root, ()):
            if O is not None and e[1] >= O:
                continue
            k = e[0]
            out = []
            if k == "w":
                out.append((e[3], e[4]))
            elif k == "esc":
                out.append((0, BIG))
            elif k == "call" and not e[6]:
                callee, j, base = e[2], e[3], e[5]
                defs = self.funcs.get(callee) if callee else None
                if base is None:
                    out.append((0, BIG))
                elif not defs or all(j >= len(d["params"]) for d in defs):
                    if mode == "len":
                        out.append((base, BIG))
                else:
                    for s, e1 in self.W[mode].get((callee, j), ()):
                        out.append((s + base, min(e1 + base, BIG)))
            if out:
                items.append((f["paths"].get(e[1], ()), out))
        if O is None or not root.startswith("L:"):
            return merge([iv for _, out in items for iv in out])
        return self.path_cov(f, items, f["paths"].get(O, ()), 0)

    def path_cov(self, f, items, spath, depth):
        """The intervals every path to a sink at `spath` has written, among `items` (path, intervals) that share the first `depth` pairs."""
        out = [iv for p, ivs in items if len(p) == depth for iv in ivs]
        groups = defaultdict(list)
        for p, ivs in items:
            if len(p) > depth:
                groups[p[depth][0]].append((p, ivs))
        for ifid, grp in groups.items():
            if depth < len(spath) and spath[depth][0] == ifid:       # the sink is inside this `if`: only its own arm runs before it
                arm = spath[depth][1]
                out += self.path_cov(f, [x for x in grp if x[0][depth][1] == arm], spath, depth + 1)
                continue
            ends = f["ifs"].get(ifid, (False, False))
            arms = [[(0, BIG)] if ends[a] else self.path_cov(f, [x for x in grp if x[0][depth][1] == a], spath, depth + 1) for a in (0, 1)]
            out += intersect(arms[0], arms[1])
        return merge(out)

    def summaries(self):
        for it in range(8):
            changed = False
            for mode in ("strict", "len"):
                for name, fs in self.funcs.items():
                    for i in range(max(len(f["params"]) for f in fs)):
                        iv = []
                        for f in fs:
                            if i < len(f["params"]) and f["params"][i]["kind"] == "ptr":
                                iv += self.eff(f, "P:%d" % i, None, mode)
                        iv = merge(iv)
                        if iv != self.W[mode].get((name, i), []):
                            self.W[mode][(name, i)] = iv
                            changed = True
            if not changed:
                break

    def build_sinks(self):
        """S[(fn, i)]: sink records of the pointee (or by-value record) of parameter i: dict(s, e, pre{strict,len}, settled, dest, loc, kind)."""
        for f in self.all:
            for i in range(len(f["params"])):
                recs = self.S.setdefault((f["name"], i), [])
                root = "P:%d" % i
                for e in f["by"].get(root, ()):
                    if e[0] == "sink":
                        recs.append(self.record(f, e, root))
        for it in range(5):
            added = False
            for f in self.all:
                for i in range(len(f["params"])):
                    root = "P:%d" % i
                    recs = self.S[(f["name"], i)]
                    have = {(r["loc"], r["s"], r["e"], r["dkey"]) for r in recs}
                    for e in f["by"].get(root, ()):
                        if e[0] != "call" or e[2] is None or e[5] is None:
                            continue
                        for r2 in self.passed(f, e, root):
                            k2 = (r2["loc"], r2["s"], r2["e"], r2["dkey"])
                            if k2 not in have:
                                have.add(k2)
                                recs.append(r2)
                                added = True
            if not added:
                break

    def passed(self, f, ev, root):
        """The sink records of the callee that receives `ev` (a call event of `f` on `root`), in the frame of `root`."""
        _, O, callee, j, _, base, byval, argcls = ev
        out = []
        for r in self.S.get((callee, j), ()):
            dest = r["dest"]
            if not dest.get("ret"):
                # the callee's parameter p<k> is, at this call, the object that argument k points at: a local one dies with the frame (no sink)
                cls = []
                for x in dest["classes"]:
                    if x[0] == "p" and x[1:].isdigit():
                        cls += argcls[int(x[1:])] if int(x[1:]) < len(argcls) else ["unk"]
                    else:
                        cls.append(x)
                if not cls:
                    continue
                dest = dict(dest, classes=sorted(set(cls)))
            pre = {m: merge(self.eff(f, root, O, m) + [(s + base, e1 + base) for s, e1 in r["pre"][m]]) for m in ("strict", "len")}
            out.append(dict(r, s=r["s"] + base, e=r["e"] + base, pre=pre, settled=[(s + base, e1 + base) for s, e1 in r["settled"]], dest=dest,
                            dkey=json.dumps([dest.get("ret"), dest.get("classes"), dest.get("base"), dest.get("off")])))
        return out

    def record(self, f, ev, root):
        _, O, _, s, e, dest, kind, varlen = ev
        settled = []
        if "base" in dest and dest.get("base"):
            for (o2, base, doff, size) in f["dwrites"]:
                if o2 > O and base == dest["base"] and doff >= dest["off"] and doff + size <= dest["off"] + (e - s):
                    settled.append((s + doff - dest["off"], s + doff - dest["off"] + size))
        pre = {m: self.eff(f, root, O, m) for m in ("strict", "len")}
        dkey = json.dumps([dest.get("ret"), dest.get("classes"), dest.get("base"), dest.get("off")])
        return dict(s=s, e=e, pre=pre, settled=merge(settled), dest=dest, dkey=dkey, kind=kind, loc="%s:%d" % (f["file"], f["line"]), fn=f["name"],
                    varlen=varlen)

    def compute_static_params(self):
        for _ in range(12):
            n0 = len(self.static_params)
            for f in self.all:
                for callee, j, cls in f["calls"]:
                    if callee and (callee, j) not in self.static_params and (
                            "static" in cls or "gptr" in cls
                            or any(x.startswith("p") and x[1:].isdigit() and (f["name"], int(x[1:])) in self.static_params for x in cls)):
                        self.static_params.add((callee, j))
            if len(self.static_params) == n0:
                break

    def rank_of(self, f, dest):
        """(rank, text) of a destination descriptor seen from function f."""
        if dest.get("ret"):
            sites = self.callassign.get(dest["ret"], [])
            if not sites:
                return "low", "returned by value; no store of the result into a non-automatic object found"
            best = ("low", "")
            for di in sites:
                rk, tx = self.rank_of(f, di)
                if ("high", "med", "low").index(rk) < ("high", "med", "low").index(best[0]) or not best[1]:
                    best = (rk, "result of %s stored in %s" % (dest["ret"], tx))
            return best
        cls = dest["classes"]
        name = f["name"]
        if "static" in cls or "gptr" in cls:
            return "high", "%s (%s)" % (dest["text"], "static object" if "static" in cls else "pointee of a global pointer")
        for x in cls:
            if x.startswith("p") and x[1:].isdigit():
                if (name, int(x[1:])) in self.static_params:
                    return "high", "%s (through pointer parameter %s that a caller feeds a static)" % (dest["text"], x)
                return "med", "%s (pointer parameter %s, no caller hands a static)" % (dest["text"], x)
        return "med", "%s (destination of unknown origin)" % dest["text"]


RANKS = ("high", "med", "low")


def join(results):
    w = World(results)
    w.summaries()
    w.build_sinks()
    w.compute_static_params()
    rows, dedup = [], {}
    seen = 0
    for f in w.all:
        for root, loc in f["locals"].items():
            for e in f["by"].get(root, ()):
                if e[0] == "sink":
                    cands = [(w.record(f, e, root), None)]
                elif e[0] == "call" and e[2] is not None and e[5] is not None:
                    cands = [(r, e) for r in w.passed(f, e, root)]
                else:
                    continue
                O = e[1]
                for rec, ce in cands:
                    seen += 1
                    s0, e0 = rec["s"], rec["e"]
                    res = {}
                    for mode in ("len", "strict"):
                        cov = merge(w.eff(f, root, O, mode) + rec["pre"][mode] + rec["settled"])
                        reads = [(x[3], x[4]) for x in f["by"].get(root, ()) if x[0] == "r" and x[1] < O]
                        un = []
                        for (ls, le, nm, coarse) in loc["leaves"]:
                            if ls >= e0 or le <= s0:
                                continue
                            if (touched(cov, ls, le) if coarse else covered(cov, ls, le)):
                                continue
                            if touched(reads, ls, le):
                                continue
                            un.append(nm)
                        res[mode] = un
                    if res["len"]:
                        un, only_strict = res["len"], False
                    elif res["strict"]:
                        un, only_strict = res["strict"], True
                    else:
                        continue
                    dest = rec["dest"]
                    rk, dtext = w.rank_of(f, dest)
                    if only_strict:
                        rk = "low"
                    sink_loc = "%s (%s)" % (rec["loc"], rec["fn"]) if rec["fn"] != f["name"] else "%s:%d" % (f["file"], f["line"])
                    ms = fmt_members(un)
                    key = "%s:%s" % (loc["name"], ms)
                    full = "%s|%s|%s" % (f["file"], f["name"], key)
                    site = dict(kind=rec["kind"], dest=dtext, rank=rk, sink_fn=rec["fn"], sink_loc=rec["loc"], strict_only=only_strict)
                    if full in dedup:
                        r = dedup[full]
                        if site not in r["sites"]:
                            r["sites"].append(site)
                        if RANKS.index(rk) < RANKS.index(r["rank"]):
                            r["rank"] = rk
                        continue
                    row = dict(rank=rk, file=f["file"], line=loc["line"], fn=f["name"], local=loc["name"], T=loc["T"], members=ms, key=key,
                               sites=[site], why=None, verdict=None,
                               msg="")
                    dedup[full] = row
                    rows.append(row)
    for r in rows:
        st = r["sites"][0]
        r["msg"] = "members never written: %s; %s of `%s` into %s%s" % (
            r["members"], {"copy": "whole copy", "memcpy": "memcpy", "return": "return by value"}.get(st["kind"], st["kind"]), r["local"], st["dest"],
            (" (in %s, %s)" % (st["sink_fn"], st["sink_loc"])) if st["sink_fn"] != r["fn"] else "")
        if st["strict_only"]:
            r["msg"] += "; only a callee that is not in the tree could have filled them"
        if len(r["sites"]) > 1:
            r["msg"] += "; %d sink(s) in all" % len(r["sites"])
    return rows, dict(sinks=seen, functions=len(w.all), static_params=len(w.static_params))


def apply_triage(rows, entries):
    used = set()
    for r in rows:
        for i, e in enumerate(entries):
            if e["file"] == r["file"] and e["fn"] == r["fn"] and e["key"] in (r["key"], "%s|%s|%s" % (r["file"], r["fn"], r["key"])):
                r["verdict"], r["why"], r["rank_open"] = e["verdict"], e["why"], r["rank"]
                r["rank"] = "triaged"
                used.add(i)
    return [e for i, e in enumerate(entries) if i not in used]


def load_triage(path):
    if not path or not Path(path).exists():
        return []
    out = json.loads(Path(path).read_text())
    for e in out:
        for f in ("file", "fn", "key", "verdict", "why"):
            if not e.get(f):
                sys.exit("%s: an entry without `%s`: %s" % (path, f, e))
        if e["verdict"] not in ("harmless", "fixed", "held"):
            sys.exit("%s: verdict must be harmless / fixed / held: %s" % (path, e))
    return out


def show(rows, stale, stats, all_=False):
    order = {"high": 0, "med": 1, "low": 2, "triaged": 3}
    for r in sorted(rows, key=lambda r: (order[r["rank"]], r["file"], r["line"])):
        if r["rank"] in ("triaged", "low") and not all_:
            continue
        print("[%s] P-partinit %s:%d %s: %s `%s`" % (r["rank"].upper(), r["file"], r["line"], r["fn"], r["T"], r["key"]))
        print("    %s%s" % (r["msg"], ("\n    %s: %s" % (r["verdict"], r["why"])) if r["why"] else ""))
    for e in stale:
        print("stale triage entry (no row): %s %s %s" % (e["file"], e["fn"], e["key"]))
    n = lambda k: sum(1 for r in rows if r["rank"] == k)
    print("%d row(s): %d high, %d med, %d low, %d triaged; %d sink(s) of a local record examined in %d function(s), %d pointer parameter(s) reach a static" % (
        len(rows), n("high"), n("med"), n("low"), n("triaged"), stats["sinks"], stats["functions"], stats["static_params"]))


# -------------------------------------------------------------------------------------------------------------- selftest

PRE = """
typedef unsigned int u32; typedef float f32;
typedef struct LO { u32 data[16]; } LO;
struct LI { u32 reserved[3]; u32 color; f32 a[3]; f32 k[3]; f32 lpos[3]; f32 ldir[3]; };
typedef struct R { int a; int b; int c; } R;
typedef struct N { R in; R arr[2]; } N;
static LO *lights; static int nl; static LO lg; static R gr; static N gn;
void init_pos(LO *lt, f32 x) { struct LI *o = (struct LI *)lt; o->lpos[0] = x; o->lpos[1] = x; o->lpos[2] = x; }
void init_color(LO *lt, u32 c) { struct LI *o = (struct LI *)lt; o->color = c; }
void init_rest(LO *lt) { struct LI *o = (struct LI *)lt; int i; for (i = 0; i < 3; i++) { o->a[i] = 0; o->k[i] = 0; o->ldir[i] = 0; } }
void init_raw(LO *lt) { *(u32 *)((char *)lt + 12) = 1; }
void add_light(LO *obj) { lights[nl] = *obj; }
void add_light_fixed(LO *obj) { lights[nl] = *obj; lights[nl].data[0] = 0; lights[nl].data[1] = 0; lights[nl].data[2] = 0; }
void add_via(LO *obj) { add_light(obj); }
void f_light(void) { LO l; init_pos(&l, 1.0f); init_color(&l, 3); init_rest(&l); add_light(&l); }
void f_light_fixed(void) { LO l; init_pos(&l, 1.0f); init_color(&l, 3); init_rest(&l); add_light_fixed(&l); }
void f_light_via(void) { LO l; init_pos(&l, 1.0f); init_color(&l, 3); init_rest(&l); add_via(&l); }
void f_light_memset(void) { LO l; memset(&l, 0, sizeof(LO)); init_pos(&l, 1.0f); add_light(&l); }
void f_light_zero(void) { LO l = {0}; init_pos(&l, 1.0f); add_light(&l); }
void f_direct(void) { LO l; init_pos(&l, 1.0f); init_color(&l, 3); init_rest(&l); lg = l; }
void f_local_dst(void) { LO l; init_pos(&l, 1.0f); LO m; m = l; (void)m; }
void f_unknown(void) { LO l; ext_fill(&l); add_light(&l); }
void f_read(void) { R r; r.a = 1; r.c = r.b + 1; gr = r; }
void f_member(void) { R r; r.a = 1; r.b = 2; gr = r; }
void f_whole(void) { R r; r.a = 1; r.b = 2; r.c = 3; gr = r; }
void f_loop(void) { N n; int i; n.in.a = 0; n.in.b = 0; n.in.c = 0; for (i = 0; i < 2; i++) { n.arr[i].a = 0; n.arr[i].b = 0; } gn = n; }
void f_nested(void) { N n; n.in.a = 0; n.in.b = 0; n.in.c = 0; n.arr[0].a = 0; n.arr[0].b = 0; n.arr[0].c = 0; gn = n; }
void f_sub(void) { N n; n.in.a = 0; n.in.b = 0; n.in.c = 0; gn.in = n.in; }
void f_memcpy(void) { R r; r.a = 1; memcpy(&gr, &r, sizeof(R)); }
R mk_part(void) { R r; r.a = 1; r.b = 2; return r; }
void f_ret(void) { gr = mk_part(); }
R mk_ok(void) { R r; r.a = 1; r.b = 2; r.c = 3; return r; }
void f_ret_ok(void) { gr = mk_ok(); }
void keep(R r) { gr = r; }
void f_byval(void) { R r; r.a = 1; keep(r); }
void f_after(void) { R r; r.a = 1; r.b = 2; gr = r; r.c = 3; }
static int *gp;
void copy_first(const R *src, R *dst) { *dst = *src; }
void f_copy_local(void) { R r; R r2; r.a = 1; copy_first(&r, &r2); (void)r2; }
void f_copy_static(void) { R r; r.a = 1; copy_first(&r, &gr); }
void f_copy_self(void) { R r; r.a = 1; copy_first(&r, &r); }
typedef struct LB { unsigned char data[0x40]; } LB;
static LB lbg;
void blob_pos(LB *lt) { struct LI *o = (struct LI *)lt; o->lpos[0] = 1; o->lpos[1] = 1; o->lpos[2] = 1; o->color = 3; o->a[0] = 0; o->a[1] = 0; o->a[2] = 0; o->k[0] = 0; o->k[1] = 0; o->k[2] = 0; o->ldir[0] = 0; o->ldir[1] = 0; o->ldir[2] = 0; }
void f_blob(void) { LB l; blob_pos(&l); lbg = l; }
void f_param(R *p) { R r; r.a = 1; r.b = 2; *p = r; }
void f_ptr_alias(void) { R r; R *q = &r; q->a = 1; q->b = 2; q->c = 3; gr = r; }
void f_ptr_alias_part(void) { R r; R *q = &r; q->a = 1; q->b = 2; gr = r; }
void f_esc(void) { R r; gp = &r.c; r.a = 1; r.b = 2; gr = r; }
void f_esc_unused(void) { R r; int *p = &r.c; r.a = 1; r.b = 2; gr = r; }
void f_if_else(int x) { R r; r.a = 1; if (x) { r.b = 2; r.c = 3; } else { r.b = 4; } gr = r; }
void f_if_both(int x) { R r; r.a = 1; if (x) { r.b = 2; r.c = 3; } else { r.b = 4; r.c = 5; } gr = r; }
void f_if_noelse(int x) { R r; r.a = 1; r.b = 2; if (x) r.c = 3; gr = r; }
void f_if_ret(int x) { R r; r.a = 1; r.b = 2; if (x) { r.c = 3; } else { return; } gr = r; }
void f_if_nested(int x, int y) { R r; r.a = 1; r.b = 2; if (x) { if (y) { r.c = 1; } else { r.c = 2; } } else { r.c = 3; } gr = r; }
void f_if_nested_part(int x, int y) { R r; r.a = 1; r.b = 2; if (x) { if (y) { r.c = 1; } } else { r.c = 3; } gr = r; }
void f_sink_in_arm(int x) { R r; r.a = 1; r.b = 2; if (x) { r.c = 3; gr = r; } }
void f_sink_other_arm(int x) { R r; r.a = 1; r.b = 2; if (x) { r.c = 3; } else { gr = r; } }
void f_loop_if(int x) { R r; int i; r.a = 1; r.b = 2; for (i = 0; i < x; i++) { r.c = i; } gr = r; }
void fn_80008BA8(void *dst, void *src, unsigned n);
void f_wrapper(int x) { R r; r.a = 1; if (x) { r.b = 2; r.c = 3; } else { r.b = 4; } fn_80008BA8(&gr, &r, sizeof(R)); }
void store_ptr(int i, void *p) { fn_80008BA8(&gn.arr[i], p, 12); }
void f_wrapper_call(int x) { R r; r.a = 1; if (x) { r.b = 2; r.c = 3; } else { r.b = 4; } store_ptr(x, &r); }
void f_wrapper_call_ok(int x) { R r; r.a = 1; if (x) { r.b = 2; r.c = 3; } else { r.b = 4; r.c = 0; } store_ptr(x, &r); }
"""

# {function: (rank, members) or None}
EXPECT = {
    "f_light": ("high", "l:data[0..2]"),
    "f_light_via": ("high", "l:data[0..2]"),
    "f_light_fixed": None, "f_light_memset": None, "f_light_zero": None,
    "f_direct": ("high", "l:data[0..2]"),
    "f_local_dst": None,
    "f_unknown": ("low", "l:data[0..15]"),
    "f_blob": ("high", "l:data[0..11]"),
    "f_copy_local": None, "f_copy_self": None, "f_copy_static": ("high", "r:b, c"),
    "f_read": None,
    "f_member": ("high", "r:c"),
    "f_whole": None, "f_loop": ("high", "n:arr[0].c, arr[1].c"), "f_nested": ("high", "n:arr[1].a, arr[1].b, arr[1].c"),
    "f_sub": None, "f_memcpy": ("high", "r:b, c"),
    "mk_part": ("high", "r:c"), "f_ret": None, "mk_ok": None, "f_ret_ok": None,
    "f_byval": ("high", "r:b, c"), "f_after": ("high", "r:c"), "f_param": ("med", "r:c"),
    "f_ptr_alias": None, "f_ptr_alias_part": ("high", "r:c"), "f_esc": None, "f_esc_unused": ("high", "r:c"),
    # class 74 (M-176): a member written on one path only; the copy goes through fn_80008BA8 (the game's memcpy wrapper)
    "f_if_else": ("high", "r:c"), "f_if_both": None, "f_if_noelse": ("high", "r:c"), "f_if_ret": None, "f_if_nested": None,
    "f_if_nested_part": ("high", "r:c"), "f_sink_in_arm": None, "f_sink_other_arm": ("high", "r:c"), "f_loop_if": None,
    "f_wrapper": ("high", "r:c"), "f_wrapper_call": ("high", "r:c"), "f_wrapper_call_ok": None,
}


def selftest():
    ok_all, results = True, []

    def case(name, cond, detail=""):
        nonlocal ok_all
        results.append((name, bool(cond), detail))
        ok_all &= bool(cond)

    fake = str(C.ROOT / "src" / "_partinit_selftest.c")
    prelude = "typedef unsigned long size_t; void *memcpy(void *, const void *, size_t); void *memset(void *, int, size_t); void ext_fill(void *);\n"
    rows, _ = join([scan_text(fake, prelude + PRE)])
    by = defaultdict(list)
    for r in rows:
        by[r["fn"]].append(r)
    for fn, want in EXPECT.items():
        got = [(r["rank"], r["key"]) for r in by.get(fn, [])]
        if want is None:
            case("%s: no row" % fn, not got, got)
        else:
            case("%s: %s row `%s`" % (fn, want[0], want[1]), got == [want], got)
    # the pre-fix text of M-161 (git show 4e6283bd~1:src/rel/main_rel/light.c) joined with the live callers
    root = C.ROOT
    try:
        pre = subprocess.run(["git", "show", "4e6283bd~1:src/rel/main_rel/light.c"], capture_output=True, text=True, cwd=root, check=True).stdout
    except (subprocess.CalledProcessError, OSError) as e:
        results.append(("pre-fix light.c cases skipped: git show failed (%s)" % e, True, ""))
    else:
        lf = root / "src/rel/main_rel/light.c"
        callers = [root / "src/rel/main_rel/spline_d.c", root / "src/rel/main_rel/car_test.c", root / "src/dol/gx/GXLight.c"]
        extra = [f for f in callers if f.exists()]
        facts = list(C.scan([str(f) for f in extra], file_scan, label="files", cache=False))
        rp, _ = join(facts + [scan_text(str(lf), pre)])
        hit = [r for r in rp if r["members"].startswith(("data[0..2]", "dummy[0..2]"))]
        case("pre-fix light.c + live callers: a high `data[0..2]` row for each caller that hands a local light to fn_1_7BB80",
             len(hit) >= 2 and all(r["rank"] == "high" for r in hit), [(r["fn"], r["rank"], r["key"]) for r in rp])
        # a tool that knows only padding sees nothing of this: padcopy_audit on the same pre-fix text and callers gives no row for the light copy
        # (GXLightObj has no host-only hole: the garbage is in real members), partinit gives the high rows above
        import padcopy_audit as PA
        pfacts = list(C.scan([str(f) for f in extra], PA.file_scan, label="files", cache=False)) + [PA.scan_text(str(lf), pre)]
        prows, _ = PA.join(pfacts)
        case("padcopy_audit on the same pre-fix text: no row for the light copy (the old tool class cannot see M-161)",
             not [r for r in prows if r["T"] in ("GXLightObj", "LightObj", "_GXLightObj")], [(r["fn"], r["T"]) for r in prows])
        now, _ = join(facts + list(C.scan([str(lf)], file_scan, label="files", cache=False)))
        case("current light.c (host zeroes data[0..2] after the copy): none of those rows", not [r for r in now if r["members"].startswith(("data[0..2]", "dummy[0..2]"))],
             [(r["fn"], r["key"]) for r in now])
    # class 74 (M-176): the pre-fix game.c (git show 0f9133b6:..., fn_1_32A40 sets unk_0 only in its else branch) joined with the live ranking.c
    # (fn_1_1566F8 copies 0x1C bytes through fn_80008BA8): one high row; the current game.c (host memset first) has none
    try:
        pre = subprocess.run(["git", "show", "0f9133b6:src/rel/main_rel/game.c"], capture_output=True, text=True, cwd=root, check=True).stdout
    except (subprocess.CalledProcessError, OSError) as e:
        results.append(("pre-fix game.c case skipped: git show failed (%s)" % e, True, ""))
    else:
        rk = root / "src/rel/main_rel/ranking.c"
        rfacts = list(C.scan([str(rk)], file_scan, label="files", cache=False))
        rp, _ = join(rfacts + [scan_text(str(root / "src/rel/main_rel/game.c"), pre)])
        hit = [r for r in rp if r["fn"] == "fn_1_32A40"]
        case("pre-fix game.c + live ranking.c: a high `status:unk_4, unk_8, unk_C, unk_10` row for fn_1_32A40",
             len(hit) == 1 and hit[0]["rank"] == "high" and hit[0]["key"] == "status:unk_4, unk_8, unk_C, unk_10", [(r["fn"], r["rank"], r["key"]) for r in rp])
        now, _ = join(rfacts + list(C.scan([str(root / "src/rel/main_rel/game.c")], file_scan, label="files", cache=False)))
        case("current game.c (host memset of the whole status): no row for fn_1_32A40", not [r for r in now if r["fn"] == "fn_1_32A40"],
             [(r["fn"], r["key"]) for r in now if r["fn"] == "fn_1_32A40"])
    for name, ok, detail in results:
        print(("ok   " if ok else "FAIL ") + name + ("" if ok else "  (%s)" % (detail,)))
    print("=== %d/%d cases pass" % (sum(ok for _, ok, _ in results), len(results)))
    return ok_all


# ------------------------------------------------------------------------------------------------------------------ main

def main():
    argv = sys.argv[1:]
    if "--selftest" in argv:
        return 0 if selftest() else 1
    import _only
    pos = [a for a in argv if a.endswith(".c") and not a.startswith("--")
           and argv[argv.index(a) - 1] not in ("--only", "--json", "--jobs", "--triage", "--text", "--as")]
    only = _only.value(argv)
    files = [str(C.ROOT / f) for f in C.source_files(_only.read_all(argv))]
    text_file, text_as = opt("--text"), opt("--as")
    results = []
    if text_file:
        if not text_as:
            print("partinit_audit: --text needs --as REL.c (the path under src/ the text stands for)", file=sys.stderr)
            return 2
        target = str(C.ROOT / "src" / text_as)
        files = [f for f in files if f != target]
        results.append(scan_text(target, Path(text_file).read_text(errors="replace")))
    results += list(C.scan(files, file_scan, label="files", cache=True))
    rows, stats = join(results)
    stale = [] if "--no-triage" in argv else apply_triage(rows, load_triage(opt("--triage", str(TRIAGE))))
    want = {C.rel(str((C.ROOT / p).resolve())) or p for p in pos}
    if only:      # a row is filed under the function that owns the local; the function that stores it (light.c) is a place of the row too
        rows = [r for r in rows if _only.keep(only, r["file"], *[st["sink_loc"] for st in r["sites"]])]
    if want:
        rows = [r for r in rows if r["file"] in want]
    show(rows, stale if not only and not want else [], stats, "--all" in argv)
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(rows, indent=1))
    nopen = sum(1 for r in rows if r["rank"] in ("high", "med"))
    return 1 if nopen else 0


if __name__ == "__main__":
    sys.exit(main())
