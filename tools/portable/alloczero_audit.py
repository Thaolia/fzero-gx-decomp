#!/usr/bin/env python3
"""Allocators that hand out memory as the last user left it (M-166, M-170, M-161: stale words in a block the game reads before it writes).

M-166: `fn_1_548AC` (ord_tbl.c) bumps a pool pointer that is rewound every frame: a node came back holding what earlier frames wrote (an old
pointer's high bytes in the padding of an ObjPutNode). M-170: `fn_80009830` (heap.c, the game heap) returns a block with what its last owner left in
it: on the host those words are addresses of the running machine (arena slice 309 of the console / Ryujinx comparison). Retail does not clear and the
game works with it; the online session compares game memory byte for byte between two machines, so stale host words differ. Both were found by a
byte comparison on a device, not by a read of the source: nothing listed the allocators and asked "who reads what it did not write".

What this audit does (libclang, aarch64 host parse like the others, so a host-only `#ifndef __MWERKS__` clear is seen and an MWCC-only branch is not):
  1. ALLOCATORS by shape: a function that returns an address (pointer, `uptr`/`sptr`) and one of whose returns is
       bump  - a value loaded from an lvalue L that the function also advances (`p = pool->cur; pool->cur += n; return p;`, a free-list pop
               `p = head; head = p->next;`, the DOL heap's `cell = hd->free ... hd->free = ...`) or an offset into a base (`return buf + off`);
       slot  - the address of an element of a global array, in a function that also stores to memory (a pool slot taken by index: `low` only);
       wrap  - the result of another allocator (fixpoint through the whole tree: `fn_1_4630` -> `fn_80009830`), possibly plus a header offset;
       lib   - `malloc` / `realloc` / `memalign` / `aligned_alloc` (never clear) and `calloc` (clears), the library roots;
  2. CLEARS on the host: per return path, a `memset` / `__builtin_memset` / `bzero` whose destination is the returned block (same variable, casts and
     `+ k` aside) executed before the return on that path, or a return of an allocator that itself always clears (`calloc`, a cleared wrapper).
     always / some / never; `size` = `param` (an integer parameter) or `fixed`. `--table` lists every allocator with these columns;
  3. for each allocator that is not `always` clear, every CALL SITE whose result goes to a local variable or an lvalue (`p = alloc(..)`,
     `T *p = (T *)alloc(..)`, `g->m = alloc(..)`, `f(alloc(..))`) is followed in source order inside the caller: loads and stores through the block
     (`p->a`, `p[i]`, `*(T *)(p + k)`, member paths and offsets normalised), `memset` / `memcpy` whole writes, and the block handed to a callee.
       high  a load of a path not yet written (nor a prefix / extension of one that was) in the same function: a read before a write;
       med   the block passed on with paths unwritten to a callee in the tree that reads (first, along its own body) a path the caller did not write
             (the callee is classified by the same walk, through the calls it makes, to depth 4);
       low   the allocator itself: it never clears (or only on some paths) and no caller proved a read either way (shown with --all);
     the walk stops (no row) when the block is written whole, escapes (stored, returned, aliased, `&p->m` taken or an array member decaying to its
     address, `p++`) or goes to a callee that fills it or that has no body in the tree. Paths are byte ranges inside the block (`LO:HI:label`), so a view
     of the block through another struct type (`unk_4` here, `arg0` there) is the same bytes; what the allocator itself writes into the object it returns
     (a pool slot is claimed and constructed: `o = &pool[i]; o->a = 1; return o`) counts as written for every caller. `size=param` in --table means the
     amount handed out follows an integer parameter (the advancing store, the wrapped call's arguments, or a getter / setter pair), `fixed` one object.
  A row is keyed `file|allocator|caller` (the file and function of the CALLER; an allocator-level row has caller `*` and the allocator's file). A triage
  entry is {file, fn, key, verdict, why}: file and fn are the caller's, key is the allocator's name (or the full row key), verdict `harmless` (evidence in
  `why`: the callee writes every member first, cite the statements; or retail's asm reads nothing the caller did not write), `fixed` or `held`;
  `why` is mandatory.

  python3 tools/portable/alloczero_audit.py [FILE.c ...] [--only SUBSTR] [--regional] [--jobs N] [--all] [--table] [--json OUT]
        [--triage F | --no-triage] [--rev REV] [--text FILE --as REL.c] [--no-scan-cache] [--selftest]
  --all       also the `low` and the triaged rows
  --table     the allocator table (file, function, kind, host clear, size, callers)
  exit status 1 when an untriaged high or med row is shown, 0 otherwise
  --rev REV   audits the tree of a git revision (a scratch copy and a private scan cache)
  --text FILE --as REL.c   scans FILE's text as if it were src/REL.c (a pre-fix text from `git show REV:path`); the rest of the tree is the live one
  --selftest  inline cases, plus the pre-fix texts of heap.c (git show d320513f~1:src/dol/os/heap.c) and ord_tbl.c (git show fdd1b514~1:...): a row for
              fn_80009830 / fn_1_548AC on each, none on the current files. Exit 1 when a case fails.
Not seen: a block that leaves its function (stored in a global and read by another function: the allocator's `low` row stands for it), an allocator that
returns the block through an out parameter, memory grown in place (fn_80009CD4), a store in one branch counted as a write for the code after the if,
reads inside a loop that run before the loop's own store (source order), a function pointer that allocates, `memcpy` of a block whose members were
written one by one (the whole-block read is related to any written path), a block whose size is smaller than the paths read (not checked).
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
    if not rev or os.environ.get("ALLOCZERO_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="alloczero_rev_")).resolve()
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
    env = dict(os.environ, ALLOCZERO_REV_CHILD="1", FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args:
        args += ["--triage", str(HERE / "alloczero_triage.json")]
    try:
        r = subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    sys.exit(r.returncode)


if __name__ == "__main__":
    _rev_reexec()

import _clang as C  # noqa: E402
import _only  # noqa: E402
from _clang import K, ci  # noqa: E402

TK = ci.TypeKind
sys.setrecursionlimit(20000)
TRIAGE = HERE / "alloczero_triage.json"
ARRAYS = (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY)
MEMSET = {"memset", "__builtin_memset", "__builtin___memset_chk", "bzero", "__builtin_bzero", "memset32", "__memset"}
MEMCPY = {"memcpy", "memmove", "__builtin_memcpy", "__builtin_memmove", "__builtin___memcpy_chk", "__builtin___memmove_chk", "__memcpy"}
LIB_ALLOC = {"malloc", "realloc", "memalign", "aligned_alloc", "valloc"}      # never clear
LIB_CLEAR = {"calloc"}                                                       # always clear
INTS = {TK.INT, TK.UINT, TK.LONG, TK.ULONG, TK.LONGLONG, TK.ULONGLONG, TK.SHORT, TK.USHORT, TK.CHAR_S, TK.UCHAR, TK.SCHAR, TK.CHAR_U}
ADDRISH = {"uptr", "sptr", "uintptr_t", "intptr_t"}
COMPARE = {"<", ">", "<=", ">=", "==", "!=", "Eq", "NE", "LT", "GT", "LE", "GE"}
SIZE_OF_EXPR = tuple(k for k in (getattr(K, "CXX_UNARY_EXPR", None), getattr(K, "UNARY_EXPR", None)) if k is not None)
LOOPS = ("IF_STMT", "WHILE_STMT", "FOR_STMT", "DO_STMT", "SWITCH_STMT")
DEPTH = 4


def canon(t):
    return t.get_canonical()


# ---------------------------------------------------------------------------------------------------------- AST helpers

def strip(c):
    """Parentheses, implicit and explicit casts down to the meaningful operand."""
    while c is not None and c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
        kids = [k for k in c.get_children() if k.kind != K.TYPE_REF]
        if not kids:
            break
        c = kids[-1]
    return c


def kids_of(c):
    return [k for k in c.get_children() if k.kind != K.TYPE_REF]


def unary_op(c):
    """The operator of a unary node, read from the first and last bytes of its source (tokenizing a node costs its whole extent)."""
    head, tail = _edges(c)
    if head is not None:
        h = head.lstrip()
        for op in ("++", "--"):
            if h.startswith(op):
                return op
        if h[:1] in ("&", "*", "-", "!", "~"):
            return h[:1]
        t = tail.rstrip()
        if t.endswith("++") or t.endswith("--"):
            return t[-2:]
        return None
    toks = [t.spelling for t in c.get_tokens()]
    for t in (toks[:1] + toks[-1:]):
        if t in ("++", "--", "&", "*", "-", "!", "~"):
            return t
    return None


BINOPS = {"Add": "+", "Sub": "-", "Mul": "*", "Div": "/", "Rem": "%", "Shl": "<<", "Shr": ">>", "LT": "<", "GT": ">", "LE": "<=", "GE": ">=", "EQ": "==",
          "NE": "!=", "And": "&", "Xor": "^", "Or": "|", "LAnd": "&&", "LOr": "||", "Assign": "=", "Comma": ","}


def binop(c):
    """The operator of a binary or compound-assignment node ("=", "+", "+=", "==" ...)."""
    try:
        n = c.binary_operator.name
    except Exception:    # noqa: BLE001 - an older binding without binary_operator
        return None
    if n.endswith("Assign") and n != "Assign":
        return BINOPS.get(n[:-6], "?") + "="
    return BINOPS.get(n, n)


_SRC = {}


def _src(name):
    data = _SRC.get(name)
    if data is None:
        data = _SRC[name] = Path(name).read_bytes()
    return data


def _edges(c):
    """(first 8, last 8 characters) of the source of a cursor's extent, or (None, None) when it is not in one file."""
    st, en = c.extent.start, c.extent.end
    if st.file is None or en.file is None or st.file.name != en.file.name:
        return None, None
    data = _src(st.file.name)
    return data[st.offset:st.offset + 8].decode("utf-8", "replace"), data[max(st.offset, en.offset - 8):en.offset].decode("utf-8", "replace")


def _slice(c):
    """The source text of a cursor's extent (one file, no tokenizing: text_of is called for every node of a walk), or None."""
    st, en = c.extent.start, c.extent.end
    if st.file is None or en.file is None or st.file.name != en.file.name:
        return None
    return _src(st.file.name)[st.offset:min(en.offset, st.offset + 400)].decode("utf-8", "replace")


_TEXT = {}


def text_of(c):
    """The tokens of an expression, joined so that two words never touch: the stable spelling of a row key."""
    st, en = c.extent.start, c.extent.end
    key = (st.file.name if st.file else None, st.offset, en.offset)
    r = _TEXT.get(key)
    if r is None:
        r = _TEXT[key] = _text_of(c)
    return r


def _text_of(c):
    raw = _slice(c)
    if raw is not None and "/*" not in raw and "//" not in raw:
        res = re.sub(r"\s+", "", re.sub(r"(?<=\w)\s+(?=\w)", "\x00", raw)).replace("\x00", " ")
    else:
        out = []
        for t in c.get_tokens():
            s = t.spelling
            if out and re.match(r"\w", s) and re.match(r"\w", out[-1][-1]):
                out.append(" ")
            out.append(s)
        res = "".join(out)
    res = res or "<macro expression>"
    return res if len(res) <= 120 else res[:117] + "..."


def is_global_var(r):
    if r.storage_class and r.storage_class.name == "STATIC":
        return True
    p = r.semantic_parent
    return not (p is not None and p.kind in (K.FUNCTION_DECL, K.COMPOUND_STMT)) and r.kind == K.VAR_DECL


def var_key(r):
    return (r.spelling, r.location.line, r.location.column)


def addrish(t):
    return canon(t).kind == TK.POINTER or t.spelling in ADDRISH


def is_zero_literal(e):
    e = strip(e)
    return e is not None and e.kind == K.INTEGER_LITERAL and text_of(e) in ("0", "0x0", "0L", "0U", "NULL")


def callee_name(c):
    r = c.referenced
    if r is not None and r.kind == K.FUNCTION_DECL:
        return r.spelling
    return "<indirect>"                          # a call through a function pointer (`p->destroy(p)`): its name is not a function of the tree


def call_of(e):
    """The CALL_EXPR an allocation expression is (casts and `+/- k` aside), else None."""
    e = strip(e)
    while e is not None and e.kind == K.BINARY_OPERATOR and binop(e) in ("+", "-"):
        a, b = kids_of(e)
        e = strip(a if addrish(a.type) or strip(a).kind == K.CALL_EXPR else b)
    return e if e is not None and e.kind == K.CALL_EXPR else None


# ------------------------------------------------------------------------------------------------ block access events
# An EVENT is (offset, seq, kind, a, b, line): kind L(oad path) S(tore path, a=path, b="rec" for a whole-record store) W(hole write) P(artial write,
# unknown range) E(scape: a=callee, b=(arg index, offset text)) X(escape that ends the walk).

class Block:
    """What a walk follows: a local variable (`var`), an lvalue spelled `text`, or a pointer parameter."""

    def __init__(self, var=None, text=None):
        self.var, self.text = var, text

    def is_block(self, e):
        e = strip(e)
        if e is None:
            return False
        if self.var is not None:
            return e.kind == K.DECL_REF_EXPR and e.referenced is not None and var_key(e.referenced) == self.var
        return e.kind in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR, K.UNARY_OPERATOR, K.DECL_REF_EXPR) and text_of(e) == self.text


def base_off(e, blk):
    """"" or "+k" when the pointer expression e is the block (plus an offset), else None."""
    e = strip(e)
    if e is None:
        return None
    if blk.is_block(e):
        return ""
    if e.kind == K.BINARY_OPERATOR and binop(e) in ("+", "-"):
        a, b = kids_of(e)
        op = binop(e)
        r = base_off(a, blk)
        if r is not None:
            return r + op + text_of(b)
        if op == "+":
            r = base_off(b, blk)
            if r is not None:
                return r + "+" + text_of(a)
    return None


def num_off(text):
    """The integer a base offset text ("", "+0x10", "+4-1") stands for, None when it is not a sum of literals."""
    if text == "":
        return 0
    if not re.fullmatch(r"(?:[+-](?:0[xX][0-9a-fA-F]+|\d+)[uUlL]*)+", text):
        return None
    return sum(int(m.group(2), 0) * (-1 if m.group(1) == "-" else 1) for m in re.finditer(r"([+-])(0[xX][0-9a-fA-F]+|\d+)", text))


def mkpath(lo, hi, label):
    """A path is `LO:HI:label`: the byte range of the lvalue inside the block (`?` when an offset is not a constant) and its spelling. Ranges make a
    view of the block through another struct type (`unk_4` here, `arg0` there) the same bytes."""
    return "%s:%s:%s" % ("?" if lo is None else lo, "?" if hi is None else hi, label)


def parts(path):
    lo, hi, label = path.split(":", 2)
    return (None if lo == "?" else int(lo)), (None if hi == "?" else int(hi)), label


def label_of(path):
    return path.split(":", 2)[2]


def lit_index(e):
    e = strip(e)
    if e is not None and e.kind == K.INTEGER_LITERAL:
        try:
            return int(re.sub(r"[uUlL]+$", "", text_of(e)), 0)
        except ValueError:
            return None
    return None


def field_off(e):
    try:
        r = e.referenced
        return r.get_field_offsetof() // 8 if r is not None else None
    except Exception:    # noqa: BLE001 - an incomplete record
        return None


def lvalue_path(e, blk):
    """(path, index expressions) of an lvalue that lies in the block, else None. Labels: `->m`, `->m.n`, `->m[]`, `+0x10*` (a deref at an offset)."""
    e = strip(e)
    if e is None:
        return None
    k = e.kind
    size = canon(e.type).get_size()
    if k == K.MEMBER_REF_EXPR:
        kids = kids_of(e)
        if not kids:
            return None
        base = strip(kids[0])
        f = field_off(e)
        if canon(base.type).kind == TK.POINTER:
            off = base_off(base, blk)
            if off is None:
                return None
            n = num_off(off)
            lo = None if n is None or f is None else n + f
            return mkpath(lo, None if lo is None else lo + max(size, 0), off + "->" + e.spelling), []
        r = lvalue_path(base, blk)
        if r is None:
            return None
        lo0, _, label0 = parts(r[0])
        lo = None if lo0 is None or f is None else lo0 + f
        return mkpath(lo, None if lo is None else lo + max(size, 0), label0 + "." + e.spelling), r[1]
    if k == K.ARRAY_SUBSCRIPT_EXPR:
        kids = kids_of(e)
        if len(kids) < 2:
            return None
        base = strip(kids[0])
        i = lit_index(kids[1])
        if canon(base.type).kind in ARRAYS:
            r = lvalue_path(base, blk)
            if r is None:
                return None
            lo0, hi0, label0 = parts(r[0])
            if lo0 is not None and i is not None and size > 0:
                return mkpath(lo0 + i * size, lo0 + (i + 1) * size, label0 + "[]"), r[1] + [kids[1]]
            return mkpath(lo0, hi0, label0 + "[]"), r[1] + [kids[1]]
        off = base_off(base, blk)
        if off is None:
            return None
        n = num_off(off)
        if n is not None and i is not None and size > 0:
            return mkpath(n + i * size, n + (i + 1) * size, off + "[]"), [kids[1]]
        return mkpath(n, None if n is None else n + (1 << 30), off + "[]"), [kids[1]]
    if k == K.UNARY_OPERATOR and unary_op(e) == "*":
        kids = kids_of(e)
        off = base_off(kids[0], blk) if kids else None
        if off is None:
            return None
        n = num_off(off)
        return mkpath(n, None if n is None else n + max(size, 0), off + "*"), []
    return None


class Walker:
    def __init__(self, blk, after):
        self.blk, self.after = blk, after
        self.ev = []
        self.seq = 0

    def add(self, off, kind, a=None, b=None, line=0):
        if off >= self.after:
            self.seq += 1
            self.ev.append((off, self.seq, kind, a, b, line))

    def visit(self, e, mode="r", cond=False):
        e = strip(e)
        if e is None:
            return
        k = e.kind
        if k in SIZE_OF_EXPR:
            return
        blk = self.blk
        lp = None
        if k in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) or (k == K.UNARY_OPERATOR and unary_op(e) == "*"):
            lp = lvalue_path(e, blk)
        if lp is not None:
            path, subs = lp
            for s in subs:
                self.visit(s)
            st, en, line = e.extent.start.offset, e.extent.end.offset, e.location.line
            rec = "rec" if label_of(path) == "*" and canon(e.type).kind == TK.RECORD else None
            if mode == "w":
                self.add(en, "S", path, rec, line)
            elif mode == "rw":
                self.add(st, "L", path, None, line)
                self.add(en, "S", path, rec, line)
            elif mode == "addr" or canon(e.type).kind in ARRAYS:       # `&p->m`, or an array member decaying to its address (`f(p->mtx)`)
                self.add(st, "X", path, None, line)
            else:
                self.add(st, "L", path, None, line)
            return
        if blk.is_block(e):
            if mode in ("w", "rw", "addr"):
                self.add(e.extent.start.offset, "X", "<%s>" % mode, None, e.location.line)
            elif not cond:
                self.add(e.extent.start.offset, "X", "<value>", None, e.location.line)
            return
        if k == K.BINARY_OPERATOR:
            op = binop(e)
            kids = kids_of(e)
            if len(kids) == 2:
                if op == "=":
                    self.visit(kids[1])
                    self.visit(kids[0], "w")
                    return
                if op in COMPARE or op in ("&&", "||"):
                    self.visit(kids[0], cond=True)
                    self.visit(kids[1], cond=True)
                    return
        elif k == K.COMPOUND_ASSIGNMENT_OPERATOR:
            kids = kids_of(e)
            if len(kids) == 2:
                self.visit(kids[1])
                self.visit(kids[0], "rw")
                return
        elif k == K.UNARY_OPERATOR:
            op = unary_op(e)
            kids = kids_of(e)
            if kids and op == "!":
                self.visit(kids[0], cond=True)
                return
            if kids and op == "&":
                self.visit(kids[0], "addr")
                return
            if kids and op in ("++", "--"):
                self.visit(kids[0], "rw")
                return
        elif k == K.CONDITIONAL_OPERATOR:
            kids = kids_of(e)
            for i, c in enumerate(kids):
                self.visit(c, cond=(i == 0))
            return
        elif k == K.CALL_EXPR:
            self.call(e)
            return
        elif k.name in LOOPS:
            for c in kids_of(e):
                self.visit(c, cond=c.kind.is_expression())
            return
        for c in kids_of(e):
            self.visit(c)

    def call(self, e):
        kids = kids_of(e)
        name = callee_name(e)
        args = list(e.get_arguments())
        if kids and not (strip(kids[0]) is not None and strip(kids[0]).kind == K.DECL_REF_EXPR):
            self.visit(kids[0])                      # a call through a member of the block: `blk->cb(...)`
        for i, a in enumerate(args):
            off = base_off(a, self.blk)
            if off is None:
                self.visit(a)
                continue
            line, at = a.location.line, a.extent.start.offset
            if name in MEMSET and i == 0:
                self.add(at, "W" if off == "" else "P", name, None, line)
            elif name in MEMCPY and i == 0:
                self.add(at, "W" if off == "" else "P", name, None, line)
            elif name in MEMCPY and i == 1:
                n = num_off(off)
                self.add(at, "L", mkpath(n, None if n is None else n + (1 << 30), off + "*"), None, line)
            else:
                self.add(at, "E", name, (i, off), line)


def block_events(body, blk, after):
    w = Walker(blk, after)
    w.visit(body)
    return [(k, a, b, line) for _, _, k, a, b, line in sorted(w.ev, key=lambda x: (x[0], x[1]))]


# ------------------------------------------------------------------------------------------------------------ extraction

class Fn:
    """The per-function facts the join needs (plain picklable data)."""

    def __init__(self, fd, rel, prepass=True):
        self.fd, self.rel = fd, rel
        self.callees = set()
        self.name = fd.spelling
        self.params = [a.spelling for a in fd.get_arguments()]
        self.assigns = defaultdict(list)           # local variable key -> right-hand sides assigned to it
        self.stores = []                           # (lhs text, rhs is a literal, identifiers of the rhs, plain assignment)
        self.calls = set()
        self.callargs = set()                      # (callee, identifiers of its arguments)
        self.assign_ids = defaultdict(set)         # local variable name -> identifiers of what is assigned to it
        self.nonlocal_store = False
        self.body = None
        for k in fd.get_children():
            if k.kind == K.COMPOUND_STMT:
                self.body = k
        if self.body is not None and prepass:
            self.prepass()

    def prepass(self):
        for n in self.body.walk_preorder():
            k = n.kind
            if k == K.CALL_EXPR:
                self.calls.add(callee_name(n))
                if addrish(n.type):
                    self.callargs.add((callee_name(n), tuple(sorted({i for a in n.get_arguments() for i in re.findall(r"[A-Za-z_]\w*", text_of(a))}))))
                if addrish(n.type):
                    self.callees.add(callee_name(n))
            elif k == K.VAR_DECL:
                kids = [c for c in kids_of(n) if c.kind.is_expression()]
                if kids and not is_global_var(n):
                    self.assigns[var_key(n)].append(kids[-1])
                    self.assign_ids[n.spelling] |= set(re.findall(r"[A-Za-z_]\w*", text_of(kids[-1])))
            elif k in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR):
                kids = kids_of(n)
                if len(kids) != 2:
                    continue
                op = binop(n)
                if not op or not op.endswith("=") or op in COMPARE:
                    continue
                lhs = strip(kids[0])
                self.note_store(lhs, kids[1], op == "=")
            elif k == K.UNARY_OPERATOR and unary_op(n) in ("++", "--"):
                kids = kids_of(n)
                if kids:
                    self.note_store(strip(kids[0]), None, False)

    def note_store(self, lhs, rhs, plain):
        if lhs is None:
            return
        scope = "M"                                # memory behind a pointer, a member, an element
        if lhs.kind == K.DECL_REF_EXPR and lhs.referenced is not None and lhs.referenced.kind in (K.VAR_DECL, K.PARM_DECL):
            r = lhs.referenced
            scope = "L"
            if plain and rhs is not None and r.kind == K.VAR_DECL and not is_global_var(r):
                self.assigns[var_key(r)].append(rhs)
            if rhs is not None and r.kind == K.VAR_DECL and not is_global_var(r):
                self.assign_ids[r.spelling] |= set(re.findall(r"[A-Za-z_]\w*", text_of(rhs)))
            if r.kind == K.VAR_DECL and is_global_var(r):
                self.nonlocal_store = True
                scope = "G"
        else:
            self.nonlocal_store = True
            root = lhs
            while root is not None and root.kind in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
                sub = kids_of(root)
                root = strip(sub[0]) if sub else None
                if root is not None and canon(root.type).kind == TK.POINTER:
                    root = None
            if root is not None and root.kind == K.DECL_REF_EXPR and root.referenced is not None and root.referenced.kind == K.VAR_DECL and is_global_var(root.referenced):
                scope = "E"                        # an element / member of a global object
        ids = tuple(sorted(set(re.findall(r"[A-Za-z_]\w*", text_of(rhs))))) if rhs is not None else ()
        self.stores.append((text_of(lhs), rhs is not None and plain and is_zero_literal(rhs), ids, plain, scope))

    # origins of a returned value ------------------------------------------------------------------------------------
    def leaves(self, e, roots=(), seen=None):
        """[(kind, detail, roots)] of what the expression e may be: call / load / addr / null / param / other. roots = the local variables on the way."""
        seen = set() if seen is None else seen
        e = strip(e)
        if e is None:
            return [("other", "", roots)]
        k = e.kind
        if k == K.CALL_EXPR:
            return [("call", callee_name(e), roots)]
        if is_zero_literal(e):
            return [("null", "", roots)]
        if k == K.DECL_REF_EXPR:
            r = e.referenced
            if r is None:
                return [("other", "", roots)]
            if r.kind == K.PARM_DECL:
                return [("param", r.spelling, roots)]
            if r.kind == K.VAR_DECL and is_global_var(r):
                if canon(r.type).kind in ARRAYS:
                    return [("addr", r.spelling, roots)]
                return [("load", r.spelling, roots)]
            if r.kind == K.VAR_DECL:
                key = var_key(r)
                if key in seen:
                    return []
                seen = seen | {key}
                out = []
                for rhs in self.assigns.get(key, []):
                    out += self.leaves(rhs, roots + (r.spelling,), seen)
                return out or [("other", "", roots + (r.spelling,))]
            return [("other", "", roots)]
        if k == K.BINARY_OPERATOR and binop(e) in ("+", "-"):
            a, b = kids_of(e)
            pa, pb = addrish(a.type), addrish(b.type)
            if pa != pb:
                ptr, off = (a, b) if pa else (b, a)
                # the integer operand matters only as an advanced counter (`return base + off` with `off = g_top; g_top += n`)
                out = self.leaves(ptr, roots, seen)
                if strip(off) is None or strip(off).kind != K.INTEGER_LITERAL:
                    out = out + [("loadoff", x[1], x[2]) for x in out if x[0] == "load"]    # a global base plus a computed offset: carved out of a region
                return out + [x for x in self.leaves(off, roots, seen) if x[0] == "load"]
            out = self.leaves(a, roots, seen) + self.leaves(b, roots, seen)           # integer addresses (uptr + n)
            if not any(strip(x) is not None and strip(x).kind == K.INTEGER_LITERAL for x in (a, b)):
                out = out + [("loadoff", x[1], x[2]) for x in out if x[0] == "load"]
            return out
        if k == K.BINARY_OPERATOR and binop(e) in ("&", "|", "^", "*", "/", "%", "<<", ">>"):
            a, b = kids_of(e)                      # ROUND(p, align) and the like: the pointer is still the origin
            return self.leaves(a, roots, seen) + self.leaves(b, roots, seen)
        if k == K.UNARY_OPERATOR and unary_op(e) in ("~", "-"):
            kids = kids_of(e)
            return self.leaves(kids[0], roots, seen) if kids else [("other", "", roots)]
        if k == K.CONDITIONAL_OPERATOR:
            kids = kids_of(e)
            return (self.leaves(kids[1], roots, seen) + self.leaves(kids[2], roots, seen)) if len(kids) == 3 else [("other", "", roots)]
        if k == K.UNARY_OPERATOR and unary_op(e) == "&":
            kids = kids_of(e)
            op = strip(kids[0]) if kids else None
            while op is not None and op.kind in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
                sub = kids_of(op)
                nxt = strip(sub[0]) if sub else None
                if nxt is not None and canon(nxt.type).kind == TK.POINTER:
                    return self.leaves(nxt, roots, seen)           # &p->m, &p[i]: inside the block p points at
                op = nxt
            if op is not None and op.kind == K.DECL_REF_EXPR and op.referenced is not None and op.referenced.kind == K.VAR_DECL and is_global_var(op.referenced) \
                    and canon(op.referenced.type).kind in ARRAYS:
                return [("addr", op.referenced.spelling, roots)]       # &pool[i]: a slot of a global array
            return [("other", "", roots)]
        if k in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) or (k == K.UNARY_OPERATOR and unary_op(e) == "*"):
            if canon(e.type).kind in ARRAYS:
                return [("addr", text_of(e), roots)]
            return [("load", text_of(e), roots)]
        return [("other", "", roots)]

    # statements: the returns with the roots cleared before them -------------------------------------------------------
    def clear_roots(self, node):
        """The roots (variable names / lvalue texts) a memset-style call inside `node` clears."""
        out = set()
        for n in node.walk_preorder():
            if n.kind != K.CALL_EXPR:
                continue
            name = callee_name(n)
            if name in MEMSET or name in LIB_CLEAR:
                args = list(n.get_arguments())
                if name in MEMSET and args:
                    out |= self.exp_roots(args[0])
        return out

    def exp_roots(self, e):
        e = strip(e)
        if e is None:
            return set()
        if e.kind == K.DECL_REF_EXPR:
            return {e.spelling}
        if e.kind == K.BINARY_OPERATOR and binop(e) in ("+", "-"):
            a, b = kids_of(e)
            return self.exp_roots(a) | (self.exp_roots(b) if binop(e) == "+" and addrish(b.type) else set())
        if e.kind in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR, K.UNARY_OPERATOR):
            return {text_of(e)}
        return set()

    def walk(self, n, state, rets):
        """Returns (state after, terminated). `rets` collects (return expression, roots cleared before it, line)."""
        k = n.kind
        if k == K.RETURN_STMT:
            kids = kids_of(n)
            rets.append((kids[0] if kids else None, frozenset(state), n.location.line))
            return state, True
        if k == K.COMPOUND_STMT:
            for c in kids_of(n):
                state, done = self.walk(c, state, rets)
                if done:
                    return state, True
            return state, False
        if k == K.IF_STMT:
            kids = kids_of(n)
            state = state | self.clear_roots(kids[0])
            ts, tdone = self.walk(kids[1], set(state), rets)
            if len(kids) > 2:
                es, edone = self.walk(kids[2], set(state), rets)
            else:
                es, edone = state, False
            if tdone and edone:
                return state, True
            outs = [s for s, d in ((ts, tdone), (es, edone)) if not d]
            res = set(outs[0])
            for s in outs[1:]:
                res &= s
            return res, False
        if k.name in ("FOR_STMT", "WHILE_STMT", "DO_STMT", "SWITCH_STMT"):
            for c in kids_of(n):
                self.walk(c, set(state), rets)
            return state, False
        if k in (K.CASE_STMT, K.DEFAULT_STMT, K.LABEL_STMT):
            for c in kids_of(n):
                self.walk(c, set(state), rets)
            return state, False
        return state | self.clear_roots(n), False

    # call sites ------------------------------------------------------------------------------------------------------
    def call_sites(self, want):
        sites, used = [], set()
        for n in self.body.walk_preorder():
            k = n.kind
            dest = []
            if k == K.VAR_DECL and not is_global_var(n):
                kids = [c for c in kids_of(n) if c.kind.is_expression()]
                call = call_of(kids[-1]) if kids else None
                if call is not None:
                    dest.append((call, ("var", var_key(n)), n.spelling))
            elif k == K.BINARY_OPERATOR and binop(n) == "=":
                kids = kids_of(n)
                if len(kids) == 2:
                    call = call_of(kids[1])
                    lhs = strip(kids[0])
                    if call is not None and lhs is not None:
                        if lhs.kind == K.DECL_REF_EXPR and lhs.referenced is not None and lhs.referenced.kind == K.VAR_DECL and not is_global_var(lhs.referenced):
                            dest.append((call, ("var", var_key(lhs.referenced)), lhs.spelling))
                        else:
                            dest.append((call, ("lv", text_of(lhs)), text_of(lhs)))
            elif k == K.CALL_EXPR:
                for i, a in enumerate(n.get_arguments()):
                    call = call_of(a)
                    if call is not None and canon(a.type).kind != TK.RECORD:
                        dest.append((call, ("arg", callee_name(n), i), "%s arg %d" % (callee_name(n), i)))
            for call, d, label in dest:
                at = (call.extent.start.offset, call.location.line)
                if at in used or callee_name(call) not in want or not addrish(call.type):
                    continue
                used.add(at)
                sites.append(self.site(call, d, label))
        return sites

    def site(self, call, d, label):
        name, line, end = callee_name(call), call.location.line, call.extent.end.offset
        rec = dict(callee=name, line=line, dest=label, events=[], tracked=d[0])
        if d[0] == "var":
            rec["events"] = block_events(self.body, Block(var=d[1]), end)
        elif d[0] == "lv":
            rec["events"] = block_events(self.body, Block(text=d[1]), end)
        else:
            rec["events"] = [("E", d[1], (d[2], ""), line)]
        return rec


def ident(fd, rel):
    return dict(name=fd.spelling, file=rel, line=fd.location.line)


def analyse(fd, rel, mode, want):
    """mode p1: the shape of the function (returns, stores, callees); p2: the call sites of the names in `want`; p3: what the function does to its pointer
    parameters (for the callees of p2's events). `want` is a set of function names."""
    out = ident(fd, rel)
    body = next((k for k in fd.get_children() if k.kind == K.COMPOUND_STMT), None)
    if mode == "p1":
        f = Fn(fd, rel)
        out.update(params=f.params, ptr=addrish(fd.result_type), static=bool(fd.storage_class and fd.storage_class.name == "STATIC"),
                   int_param=any(canon(a.type).kind in INTS for a in fd.get_arguments()), returns=[], stores=sorted(set(f.stores)),
                   nonlocal_store=f.nonlocal_store, callees=sorted(f.callees), calls=sorted(f.calls), callargs=sorted(f.callargs))
        derived = {a.spelling for a in fd.get_arguments() if canon(a.type).kind in INTS}      # what the integer parameters flow into (the amount asked for)
        for _ in range(6):
            derived |= {v for v, ids in f.assign_ids.items() if ids & derived}
        out["size_param"] = any(not lit and set(ids) & derived for _, lit, ids, _, _ in f.stores)
        out["init"] = ([], False)
        if f.body is not None and out["ptr"]:
            rets = []
            f.walk(f.body, set(), rets)
            keys = set()
            for e, cleared, line in rets:
                out["returns"].append(dict(line=line, cleared=sorted(cleared), leaves=[] if e is None else f.leaves(e)))
                s0 = strip(e) if e is not None else None
                if s0 is not None and s0.kind == K.DECL_REF_EXPR and s0.referenced is not None and s0.referenced.kind == K.VAR_DECL and not is_global_var(s0.referenced):
                    keys.add(var_key(s0.referenced))
            # what the function itself writes into the object it returns (an object pool slot is constructed by its allocator)
            paths, whole = set(), False
            for key in keys:
                for kind, a, b, _ in block_events(f.body, Block(var=key), 0):
                    if kind == "S":
                        paths.add(a)
                        whole |= (b == "rec" and a == "*")
                    elif kind == "W":
                        whole = True
            out["init"] = (sorted(paths), whole)
        return out
    if body is None:
        return None
    if mode == "p2":
        f = Fn(fd, rel, prepass=False)
        sites = f.call_sites(want)
        return dict(out, sites=sites) if sites else None
    if fd.spelling not in want:
        return None
    pev = {}
    for i, a in enumerate(fd.get_arguments()):
        if canon(a.type).kind == TK.POINTER and canon(a.type).get_pointee().kind != TK.FUNCTIONPROTO and a.spelling:
            pev[i] = block_events(body, Block(var=var_key(a)), 0)
    return dict(out, pevents=pev)


def extract(tu, path, mode="p1", want=frozenset()):
    res = []
    for c in tu.cursor.get_children():
        if c.kind == K.FUNCTION_DECL and c.is_definition() and c.location.file is not None:
            rel = C.rel(c.location.file.name)
            if rel is None or not (rel.startswith("src/") or rel.startswith("include/")):
                continue
            if rel.startswith("include/") and "Generated by `fzgx headers" in Path(c.location.file.name).read_text(errors="replace")[:400]:
                continue
            r = analyse(c, rel, mode, want)
            if r is not None:
                res.append(r)
    return res


WANT = frozenset()      # set in main before the pool forks (phase 2 and 3 read it); the scan cache is salted with it


def scan_p1(tu, path):
    return extract(tu, path, "p1")


def scan_p2(tu, path):
    return extract(tu, path, "p2", WANT)


def scan_p3(tu, path):
    return extract(tu, path, "p3", WANT)


def parse_text(path, text):
    _SRC[path] = text.encode()             # text_of slices the source: an unsaved text must be what it reads, and no memo of an older text may stay
    for k in [k for k in _TEXT if k[0] == path]:
        del _TEXT[k]
    return ci.Index.create().parse(path, args=C.ARGS, unsaved_files=[(path, text)])


def need_names(world):
    """The allocators whose call sites are followed: every one that does not always clear, and the library roots."""
    return {a["name"] for a in world.allocs() if world.clears[id_(a)] != "always"} | LIB_ALLOC


def event_callees(facts):
    out = set()
    for f in facts:
        for s in f.get("sites", []):
            out |= {e[1] for e in s["events"] if e[0] == "E"}
        for evs in f.get("pevents", {}).values():
            out |= {e[1] for e in evs if e[0] == "E"}
    return out


def merge(base, extra, field):
    byid = {id_(f): f for f in base}
    for f in extra:
        if id_(f) in byid and field not in byid[id_(f)]:
            byid[id_(f)][field] = f[field]


def run_phases(scan_tu, tus):
    """The three phases over `tus` (an iterable of TU paths); scan_tu(fn, tus, want) returns the per-TU result lists of one phase."""
    global WANT
    p1 = scan_tu(scan_p1, tus, frozenset())
    flat1 = [f for r in p1 for f in r]
    world = World(flat1)
    WANT = frozenset(need_names(world))
    hit = [t for t, r in zip(tus, p1) if any(set(f["callees"]) & WANT for f in r)]
    p2 = scan_tu(scan_p2, hit, WANT)
    flat2 = [f for r in p2 for f in r]
    merge(flat1, flat2, "sites")
    done, want = set(), event_callees(flat2)
    for _ in range(DEPTH + 1):
        want -= done
        if not want:
            break
        defs = {d["file"] for n in want for d in world.byname.get(n, [])}
        hit = [t for t, r in zip(tus, p1) if any(f["file"] in defs or f["name"] in want for f in r)]
        p3 = scan_tu(scan_p3, hit, frozenset(want))
        flat3 = [f for r in p3 for f in r]
        merge(flat1, flat3, "pevents")
        done |= want
        want = event_callees(flat3)
    for f in flat1:
        f.setdefault("sites", [])
        f.setdefault("pevents", {})
    return flat1


def scan_text(path, text):
    """The facts of one text, all phases in process (the selftest, a pre-fix file)."""
    def scan_tu(fn, tus, want):
        global WANT
        WANT = frozenset(want)
        return [fn(parse_text(path, text), path) for _ in tus]
    return run_phases(scan_tu, [path])


# ---------------------------------------------------------------------------------------------------------------- the join

def related(p, written):
    """True when the bytes of path p overlap a written path (their spellings are compared when an offset is not a constant)."""
    lo, hi, label = parts(p)
    for w in written:
        wlo, whi, wl = parts(w)
        if lo is not None and wlo is not None and hi is not None and whi is not None:
            if lo < whi and wlo < hi or (lo == wlo and hi == whi):
                return True
            continue
        for a, b in ((label, wl), (wl, label)):
            if a == b or (a.startswith(b) and a[len(b)] in ".["):
                return True
    return False


class World:
    def __init__(self, facts):
        self.fns = {}
        for f in facts:
            self.fns.setdefault(id_(f), f)
        self.byname = defaultdict(list)
        for f in self.fns.values():
            self.byname[f["name"]].append(f)
        self.getter, self.setters = {}, defaultdict(set)
        for f in self.fns.values():
            lv = [lf for r in f["returns"] for lf in r["leaves"]]
            if len(lv) == 1 and lv[0][0] == "load" and not f["stores"]:
                self.getter[f["name"]] = lv[0][1]
            for t, lit, ids, plain, scope in f["stores"]:
                if plain and not lit and set(ids) <= set(f["params"]):
                    self.setters[t].add(f["name"])
        self.kind, self.clears = {}, {}
        self.resolve_alloc()
        self._pcls = {}

    def defs(self, name, file=None):
        ds = [d for d in self.byname.get(name, [])]
        same = [d for d in ds if d["file"] == file]
        return same or ds

    def advanced(self, f, detail, roots):
        """True when the function moves the lvalue `detail` on from what it handed out (`+=`, `++`, `= p->next`, `= p + n`), and not a plain swap
        (`old = g; g = new; return old`: the stored value does not come from what was loaded)."""
        mine = set(roots) | set(re.findall(r"(?<![\w.>])[A-Za-z_]\w*", detail))      # the base names of the lvalue, not its member names
        return any(t == detail and not lit and (not plain or set(ids) & mine) for t, lit, ids, plain, scope in f["stores"])

    @staticmethod
    def builds(f, roots):
        """True when the function writes members through the variable it returns (a pool slot is claimed and constructed: `o = &pool[i]; o->a = 1; return o`)."""
        return any(t.startswith(r + "->") or t.startswith(r + ".") or t.startswith(r + "[") for t, _, _, _, _ in f["stores"] for r in roots)

    def leaf_kind(self, f, leaf):
        kind, detail, roots = leaf
        if kind == "call":
            if detail in LIB_ALLOC or detail in LIB_CLEAR or any(id_(d) in self.kind for d in self.defs(detail, f["file"])):
                return "wrap"
            g = self.getter.get(detail)
            if g and set(f["calls"]) & self.setters.get(g, set()):
                return "bump"               # OSAllocFromArenaLo: `p = OSGetArenaLo(); ... OSSetArenaLo(p + n)`
            return None
        if kind == "load":
            if self.advanced(f, detail, roots):
                return "bump"
            return "slot" if self.builds(f, roots) else None
        if kind == "loadoff":
            return "slot" if any(scope == "E" and "[" in t for t, _, _, _, scope in f["stores"]) else None
        if kind == "addr":
            own = any(t.startswith(detail + "[") or t.startswith(detail + ".") for t, _, _, _, _ in f["stores"]) or self.builds(f, roots)
            return "slot" if own or any(not plain and scope == "G" for _, _, _, plain, scope in f["stores"]) or any(scope == "E" and "[" in t for t, _, _, _, scope in f["stores"]) else None
        return None

    def leaf_cleared(self, f, leaf, cleared):
        kind, detail, roots = leaf
        if set(roots) & set(cleared) or detail in cleared:
            return True
        if kind == "call":
            if detail in LIB_CLEAR:
                return True
            ds = self.defs(detail, f["file"])
            return bool(ds) and all(self.clears.get(id_(d)) == "always" for d in ds)
        return False

    def resolve_alloc(self):
        order = ["bump", "wrap", "slot"]
        for _ in range(8):
            changed = False
            for f in self.fns.values():
                kinds, flags = [], []
                for r in f["returns"]:
                    got = [(self.leaf_kind(f, lf), self.leaf_cleared(f, lf, r["cleared"])) for lf in r["leaves"]]
                    got = [(k, c) for k, c in got if k]
                    kinds += [k for k, _ in got]
                    if got:
                        flags.append(all(c for _, c in got))
                if not kinds:
                    continue
                kind = sorted(set(kinds), key=order.index)[0]
                clear = "always" if all(flags) else ("never" if not any(flags) else "some")
                if self.kind.get(id_(f)) != kind or self.clears.get(id_(f)) != clear:
                    self.kind[id_(f)], self.clears[id_(f)] = kind, clear
                    changed = True
            if not changed:
                break

    def init_of(self, a, depth=0):
        """(paths, whole): what the allocator `a` writes into the object it returns; a wrapper inherits its callee's."""
        paths, whole = a.get("init", ([], False))
        if (paths or whole) or depth > DEPTH or self.kind.get(id_(a)) != "wrap":
            return set(paths), whole
        for r in a["returns"]:
            for kind, detail, roots in r["leaves"]:
                if kind == "call":
                    for d in self.defs(detail, a["file"]):
                        if id_(d) in self.kind and id_(d) != id_(a):
                            return self.init_of(d, depth + 1)
        return set(), False

    def size_kind(self, a, depth=0):
        """`param` when the amount handed out follows a parameter: a parameter in the right-hand side of the store that advances the pool, a wrapper
        of such an allocator, or (a pool moved through a getter / setter pair) an integer parameter; else `fixed` (one object per call)."""
        kind = self.kind.get(id_(a))
        ps = set(a["params"])
        if kind == "bump":
            if a.get("size_param"):
                return "param"
            via_getter = any(lf[0] == "call" and lf[1] in self.getter for r in a["returns"] for lf in r["leaves"])
            return "param" if via_getter and a["int_param"] else "fixed"
        if kind == "wrap" and depth <= DEPTH:
            for r in a["returns"]:
                for lf in r["leaves"]:
                    if lf[0] == "call":
                        if lf[1] in LIB_ALLOC | LIB_CLEAR or any(c == lf[1] and set(ids) & ps for c, ids in a["callargs"]):
                            return "param"
                        for d in self.defs(lf[1], a["file"]):
                            if id_(d) in self.kind and id_(d) != id_(a):
                                return self.size_kind(d, depth + 1)
        return "fixed"

    def allocs(self):
        return [f for f in self.fns.values() if id_(f) in self.kind]

    # what a callee does to the block it receives in parameter `idx`: (status, [(path, line)]) ----------------------------
    def callee_class(self, name, idx, file, depth, stack):
        if name in MEMSET or name in MEMCPY:
            return "fills", []
        classes = []
        for d in self.defs(name, file):
            if idx not in d["pevents"]:
                continue
            key = (id_(d), idx)
            if key in stack or depth > DEPTH:
                classes.append(("fills", []))
                continue
            if key not in self._pcls:
                st, reads, meds = self.simulate(d["pevents"][idx], d["file"], depth + 1, stack + (key,))
                self._pcls[key] = (st, list(reads) + [p for _, ps, _ in meds for p in ps])
            classes.append(self._pcls[key])
        if not classes:
            return "fills", []
        for c in classes:
            if c[0] == "reads":
                return c
        return classes[0]

    def simulate(self, events, file, depth=0, stack=(), init=((), False)):
        """Walk the events of a block in source order. Returns (status, reads, meds): reads = [(path, line)] loaded before any write of a related path,
        meds = [(callee, [(path, line)], line)] handed to a callee that reads paths not written; status: reads / fills (written whole or lost
        track of) / partial (stores only) / none."""
        written, whole, unknown, stored = set(init[0]), bool(init[1]), False, False
        reads, meds = [], []
        for kind, a, b, line in events:
            if kind == "S":
                stored = True
                if b == "rec" and label_of(a) == "*":
                    whole = True
                written.add(a)
            elif kind == "L":
                if not (whole or unknown or related(a, written)):
                    reads.append((a, line))
                    written.add(a)
            elif kind == "W":
                whole = True
            elif kind in ("P", "X"):
                unknown = True
            elif kind == "E" and not (whole or unknown):
                i, off = b
                st, paths = self.callee_class(a, i, file, depth, stack)
                if st == "fills":
                    whole = True
                elif st == "reads":
                    un = list(paths) if off else [(p, ln) for p, ln in paths if not related(p, written)]
                    if un:
                        meds.append((a, un, line))
                    unknown = True
                elif st != "none":
                    unknown = True
        if reads or meds:
            return "reads", reads, meds
        if whole:
            return "fills", [], []
        if unknown:
            return "escaped", [], []
        return ("partial" if stored else "none"), [], []


def id_(f):
    return (f["file"], f["line"], f["name"])


def lib_allocs(w):
    """Pseudo-allocators for the library roots the tree calls (no body to read): malloc & co never clear."""
    seen = {}
    for f in w.fns.values():
        for s in f["sites"]:
            if s["callee"] in LIB_ALLOC and not w.byname.get(s["callee"]):
                seen[s["callee"]] = dict(name=s["callee"], file="<libc>", line=0, int_param=True)
    return list(seen.values())


def join(facts):
    w = World(facts)
    rows, table = [], []
    callers = defaultdict(lambda: defaultdict(list))
    libs = lib_allocs(w)
    for f in w.fns.values():
        for s in f["sites"]:
            for d in w.defs(s["callee"], f["file"]):
                if id_(d) in w.kind:
                    callers[id_(d)][id_(f)].append(s)
            if s["callee"] in {x["name"] for x in libs}:
                callers[id_(next(x for x in libs if x["name"] == s["callee"]))][id_(f)].append(s)
    stats = dict(allocs=0, never=0, some=0, always=0, sites=0)
    for a in sorted(w.allocs() + libs, key=id_):
        lib = a["file"] == "<libc>"
        clear = "never" if lib else w.clears[id_(a)]
        kind = "lib" if lib else w.kind[id_(a)]
        stats["allocs"] += 1
        stats[clear] += 1
        ncall = sum(len(v) for v in callers[id_(a)].values())
        size = "param" if lib else w.size_kind(a)
        table.append(dict(file=a["file"], line=a["line"], fn=a["name"], kind=kind, clear=clear, size=size, callers=ncall))
        if clear == "always":
            continue
        ncaller_rows = 0
        counts = defaultdict(int)
        for cid, sites in sorted(callers[id_(a)].items()):
            caller = w.fns[cid]
            stats["sites"] += len(sites)
            hi, med = [], []
            for s in sites:
                st, reads, meds = w.simulate(s["events"], caller["file"], init=w.init_of(a) if not lib else ((), False))
                counts[st] += 1
                if reads:
                    hi.append((s, reads))
                if meds:
                    med.append((s, meds))
            if not hi and not med:
                continue
            parts = []
            for s, reads in hi:
                parts.append("line %d: `%s` is read before it is written: %s" % (s["line"], s["dest"], ", ".join("`%s` (line %d)" % (label_of(r[0]), r[1]) for r in reads[:4])))
            for s, meds in med:
                for callee, un, ln in meds:
                    parts.append("line %d: `%s` handed to %s (line %d), which reads %s that this function did not write" % (
                        s["line"], s["dest"], callee, ln, ", ".join("`%s`" % label_of(p) for p, _ in un[:4])))
            ncaller_rows += 1
            rows.append(dict(rank="high" if hi else "med", file=caller["file"], line=min(s["line"] for s, _ in hi + med), fn=caller["name"], alloc=a["name"], alloc_file=a["file"],
                             key="%s|%s|%s" % (caller["file"], a["name"], caller["name"]), lines=sorted({s["line"] for s, _ in hi + med}), clear=clear,
                             msg="; ".join(parts), verdict=None, why=None))
        if not lib:
            rows.append(dict(rank="low", file=a["file"], line=a["line"], fn="*", alloc=a["name"], alloc_file=a["file"], key="%s|%s|*" % (a["file"], a["name"]),
                             lines=[a["line"]], clear=clear, verdict=None, why=None,
                             msg="%s allocator (%s size), clears on %s path on the host; %d call site(s): %d read first, %d filled whole, %d partly written, %d untouched, "
                                 "%d not followed (escaped or no verdict)" % (
                                     kind, size, {"never": "no", "some": "some"}[clear], ncall, counts["reads"], counts["fills"],
                                     counts["partial"], counts["none"], counts["escaped"])))
    return rows, table, stats


def apply_triage(rows, entries):
    used = set()
    for r in rows:
        for i, e in enumerate(entries):
            if e["file"] == r["file"] and e["fn"] == r["fn"] and e["key"] in (r["alloc"], r["key"]):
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


def show(rows, table, stale, stats, all_=False, only=None, want_table=False):
    order = {"high": 0, "med": 1, "low": 2, "triaged": 3}
    if want_table:
        for t in table:
            if _only.keep(only, t["file"], t["fn"]):
                print("%-44s %-6d %-26s %-5s clear=%-6s size=%-5s callers=%d" % (t["file"], t["line"], t["fn"], t["kind"], t["clear"], t["size"], t["callers"]))
    for r in sorted(rows, key=lambda r: (order[r["rank"]], r["file"], r["line"])):
        if r["rank"] in ("triaged", "low") and not all_:
            continue
        print("[%s] A-zero %s:%d %s: %s -> %s" % (r["rank"].upper(), r["file"], r["line"], r["fn"], r["alloc"], r["msg"]))
        if r["why"]:
            print("    %s: %s" % (r["verdict"], r["why"]))
    for e in stale:
        print("stale triage entry (no row): %s %s %s" % (e["file"], e["fn"], e["key"]))
    n = lambda k: sum(1 for r in rows if r["rank"] == k)
    print("%d row(s): %d high, %d med, %d low, %d triaged; %d allocator(s) (%d never clear, %d some paths, %d always), %d call site(s) of the unclear ones followed" % (
        len(rows), n("high"), n("med"), n("low"), n("triaged"), stats["allocs"], stats["never"], stats["some"], stats["always"], stats["sites"]))


# -------------------------------------------------------------------------------------------------------------- selftest

PRE = """
typedef unsigned long size_t; typedef unsigned int u32; typedef unsigned char u8; typedef unsigned long uptr;
void *memset(void *, int, size_t); void *memcpy(void *, const void *, size_t); void *calloc(size_t, size_t); void *malloc(size_t);
typedef struct Pool { u8 *cur; int left; } Pool;
typedef struct Node { int a; int b; struct Node *next; } Node;
typedef struct Big { int x[4]; int n; } Big;
extern Pool g_pool;
extern Node *g_free;
extern u8 g_arena[4096];
static u32 g_top;
extern int sink(int);
void fill_all(Node *n);
int read_a(Node *n);
void touch(Node *n);
int dump(Big *b) { return b->n; }
void *pool_bump(u32 size) { u8 *p; p = g_pool.cur; g_pool.cur += size; g_pool.left -= size; return p; }
void *pool_bump_clear(u32 size) { u8 *p; p = g_pool.cur; g_pool.cur += size; memset(p, 0, size); return p; }
void *pool_bump_hostclear(u32 size) { u8 *p; p = g_pool.cur; g_pool.cur += size;
#ifndef __MWERKS__
    __builtin_memset(p, 0, size);
#endif
    return p; }
void *pool_bump_half(u32 size, int flag) { u8 *p; p = g_pool.cur; g_pool.cur += size; if (flag) { memset(p, 0, size); return p; } return p; }
void *pool_bump_off(u32 size) { u32 off; off = g_top; g_top += size; return g_arena + off; }
Node *free_pop(void) { Node *n; n = g_free; if (n == 0) return 0; g_free = n->next; return n; }
void *wrap1(u32 size) { return pool_bump(size + 8); }
void *wrap2(u32 size) { return (u8 *)wrap1(size) + 8; }
void *wrap_clear(u32 size) { return pool_bump_clear(size); }
void *wrap_calloc(u32 size) { return calloc(1, size); }
void *wrap_malloc(u32 size) { return malloc(size); }
void *getter(void) { return g_pool.cur; }
Node *c_read(void) { Node *n = free_pop(); int v = n->a; sink(v); return n; }
void c_write_read(void) { Node *n = free_pop(); n->a = 1; sink(n->a); }
void c_memset(void) { Node *n = (Node *)free_pop(); memset(n, 0, sizeof(Node)); sink(n->a); }
void c_fill(void) { Node *n = free_pop(); fill_all(n); sink(n->a); }
void c_read_callee(void) { Node *n = free_pop(); n->a = 1; sink(read_a(n)); }
void c_read_callee_b(void) { Node *n = free_pop(); n->b = 1; sink(read_a(n)); }
void c_touch(void) { Node *n = free_pop(); touch(n); }
void c_rec(void) { Node *n = free_pop(); Node z; z.a = 1; z.b = 2; z.next = 0; *n = z; sink(n->b); }
void c_member_inc(void) { Node *n = free_pop(); n->a++; }
void c_cond(void) { Node *n = free_pop(); if (!n) return; n->a = 3; sink(n->a); }
typedef struct NodeV { int x; int y; } NodeV;
void c_view_ok(void) { Node *n = free_pop(); n->a = 1; sink(((NodeV *)n)->x); }
void c_view_bad(void) { Node *n = free_pop(); n->a = 1; sink(((NodeV *)n)->y); }
void c_off(void) { u8 *p = (u8 *)wrap1(16); u32 v = *(u32 *)(p + 4); sink(v); }
void c_off_w(void) { u8 *p = (u8 *)wrap1(16); *(u32 *)(p + 4) = 7; u32 v = *(u32 *)(p + 4); sink(v); }
void c_idx(void) { u32 *p = (u32 *)wrap1(16); p[2] = 1; sink(p[2]); sink(p[3]); }
void c_lv(void) { Pool q; q.cur = (u8 *)pool_bump(4); sink(q.cur[0]); }
void c_escape(Node **out) { Node *n = free_pop(); *out = n; sink(n->a); }
void c_arg(void) { sink(dump((Big *)pool_bump(sizeof(Big)))); }
void c_memcpy_src(Node *dst) { Node *n = free_pop(); memcpy(dst, n, sizeof(Node)); }
void c_clear_alloc(void) { Node *n = wrap_clear(8); sink(n->a); }
void c_calloc(void) { Node *n = calloc(1, 8); sink(n->a); }
void c_malloc(void) { Node *n = malloc(8); sink(n->a); }
void c_malloc_wrap(void) { Node *n = wrap_malloc(8); sink(n->a); }
"""
PRE2 = """
extern void *g_cb;
void *swap_cb(void *n) { void *old = g_cb; g_cb = n; return old; }
extern u8 *g_lo;
u8 *get_lo(void) { return g_lo; }
void set_lo(u8 *p) { g_lo = p; }
void *arena_alloc(u32 size) { u8 *p = get_lo(); set_lo(p + size); return p; }
typedef struct Obj { int a; int b; int c[4]; } Obj;
extern Obj g_objs[8];
Obj *obj_new(void) { int i; for (i = 0; i < 8; i++) { if (g_objs[i].a == 0) { Obj *o = &g_objs[i]; o->a = 1; o->b = 2; return o; } } return 0; }
typedef struct Mtx { float m[12]; } Mtx;
typedef struct Drawn { int fn; Mtx mtx; } Drawn;
void mtx_ident(float *m);
void c_arr_decay(void) { Drawn *d = (Drawn *)pool_bump(sizeof(Drawn)); d->fn = 1; mtx_ident(d->mtx.m); }
void c_obj_ok(void) { Obj *o = obj_new(); sink(o->a); sink(o->b); }
void c_obj_bad(void) { Obj *o = obj_new(); sink(o->c[1]); }
typedef struct Vt { void (*destroy)(struct Vt *); int z; } Vt;
void destroy(Vt *v) { sink(v->z); }
void c_indirect(void) { Vt *v = (Vt *)pool_bump(sizeof(Vt)); v->destroy = 0; v->destroy(v); }
"""
POST = """
void fill_all(Node *n) { n->a = 0; n->b = 0; n->next = 0; }
int read_a(Node *n) { return n->a; }
void touch(Node *n) { n->a = 1; }
"""


def selftest():
    ok_all, results = True, []

    def case(name, cond, detail=""):
        nonlocal ok_all
        results.append((name, bool(cond), detail))
        ok_all &= bool(cond)

    fake = str(C.ROOT / "src" / "_alloczero_selftest.c")
    facts = scan_text(fake, PRE + PRE2 + POST)
    rows, table, _ = join(facts)
    tb = {t["fn"]: t for t in table}
    by = {}
    for r in rows:
        by.setdefault(r["fn"], {}).setdefault(r["alloc"], r)

    def rank(fn, alloc):
        return by.get(fn, {}).get(alloc, {}).get("rank")
    case("bump on a member that the function advances: allocator, never clears", tb.get("pool_bump", {}).get("kind") == "bump" and tb["pool_bump"]["clear"] == "never", tb.get("pool_bump"))
    case("a memset of the returned block before the return: clears always", tb.get("pool_bump_clear", {}).get("clear") == "always", tb.get("pool_bump_clear"))
    case("a host-only (#ifndef __MWERKS__) memset counts", tb.get("pool_bump_hostclear", {}).get("clear") == "always", tb.get("pool_bump_hostclear"))
    case("a memset on one of two return paths: some", tb.get("pool_bump_half", {}).get("clear") == "some", tb.get("pool_bump_half"))
    case("`return base + off` with off advanced: bump, never", tb.get("pool_bump_off", {}).get("kind") == "bump" and tb["pool_bump_off"]["clear"] == "never", tb.get("pool_bump_off"))
    case("a free-list pop is an allocator", tb.get("free_pop", {}).get("kind") == "bump" and tb["free_pop"]["clear"] == "never", tb.get("free_pop"))
    case("wrappers follow the allocator (two levels, with a header offset)", tb.get("wrap1", {}).get("kind") == "wrap" and tb.get("wrap2", {}).get("kind") == "wrap" and tb["wrap2"]["clear"] == "never", (tb.get("wrap1"), tb.get("wrap2")))
    case("a wrapper of a clearing allocator clears; of calloc clears; of malloc never", tb.get("wrap_clear", {}).get("clear") == "always" and tb.get("wrap_calloc", {}).get("clear") == "always"
         and tb.get("wrap_malloc", {}).get("clear") == "never", (tb.get("wrap_clear"), tb.get("wrap_calloc"), tb.get("wrap_malloc")))
    case("a getter is no allocator", "getter" not in tb)
    case("a swap-and-return-old setter (`old = g; g = n; return old`) is no allocator", "swap_cb" not in tb, tb.get("swap_cb"))
    case("a getter and a setter of one global (OSAllocFromArenaLo): bump, never", tb.get("arena_alloc", {}).get("kind") == "bump" and tb["arena_alloc"]["clear"] == "never", tb.get("arena_alloc"))
    case("a pool slot that its allocator constructs is an allocator (slot)", tb.get("obj_new", {}).get("kind") == "slot", tb.get("obj_new"))
    case("members the slot allocator wrote are no read-before-write; one it did not write is", "obj_new" not in by.get("c_obj_ok", {}) and rank("c_obj_bad", "obj_new") == "high", (by.get("c_obj_ok"), by.get("c_obj_bad")))
    case("an array member passed to a callee is its address, not a read", "pool_bump" not in by.get("c_arr_decay", {}), by.get("c_arr_decay"))
    case("a call through a function pointer named like a function of the tree is not that function", "pool_bump" not in by.get("c_indirect", {}), by.get("c_indirect"))
    case("read before write of a member: high", rank("c_read", "free_pop") == "high", by.get("c_read"))
    case("write then read: no caller row", "free_pop" not in by.get("c_write_read", {}))
    case("memset of the block first: no caller row", "free_pop" not in by.get("c_memset", {}))
    case("block handed to a callee that fills it: no row", "free_pop" not in by.get("c_fill", {}))
    case("callee reads a member the caller wrote: no row", "free_pop" not in by.get("c_read_callee", {}), by.get("c_read_callee"))
    case("callee reads a member the caller did not write: med", rank("c_read_callee_b", "free_pop") == "med", by.get("c_read_callee_b"))
    case("callee that only writes: no row", "free_pop" not in by.get("c_touch", {}))
    case("whole-record assignment `*n = z` writes everything", "free_pop" not in by.get("c_rec", {}), by.get("c_rec"))
    case("`n->a++` is a read", rank("c_member_inc", "free_pop") == "high", by.get("c_member_inc"))
    case("a null test and a write before the read: no row", "free_pop" not in by.get("c_cond", {}))
    case("a load at an offset of a wrapper's block: high; written at the same offset first: none",
         rank("c_off", "wrap1") == "high" and "wrap1" not in by.get("c_off_w", {}), (by.get("c_off"), by.get("c_off_w")))
    case("byte ranges: p[2] written then p[2] read is no row, p[3] read is a row", rank("c_idx", "wrap1") == "high" and "p[3]" not in str(by.get("c_idx")) and "`[]` (line" in by["c_idx"]["wrap1"]["msg"]
         and by["c_idx"]["wrap1"]["msg"].count("(line") == 1, by.get("c_idx"))
    case("a view of the block through another struct (same bytes, other member names) is the same field", "free_pop" not in by.get("c_view_ok", {}) and rank("c_view_bad", "free_pop") == "high", (by.get("c_view_ok"), by.get("c_view_bad")))
    case("a block stored into another lvalue first is followed by its text", rank("c_lv", "pool_bump") == "high", by.get("c_lv"))
    case("the block escaping (`*out = n`) ends the walk", "free_pop" not in by.get("c_escape", {}), by.get("c_escape"))
    case("the allocation used directly as an argument: med when the callee reads", rank("c_arg", "pool_bump") == "med", by.get("c_arg"))
    case("memcpy from the block reads it (unwritten whole): high", rank("c_memcpy_src", "free_pop") == "high", by.get("c_memcpy_src"))
    case("a clearing allocator has no caller rows", "wrap_clear" not in {a for v in by.values() for a in v})
    case("an unclear allocator has an allocator-level `low` row", rank("*", "pool_bump") == "low" and rank("*", "free_pop") == "low", by.get("*"))
    case("the library root malloc: a read of the block is high", rank("c_malloc", "malloc") == "high", by.get("c_malloc"))
    case("a caller of a wrapper of malloc is followed", rank("c_malloc_wrap", "wrap_malloc") == "high", by.get("c_malloc_wrap"))
    case("calloc result read: no row", "calloc" not in by.get("c_calloc", {}))
    # the triage binds a row by file|fn|key and survives a line move
    r0 = [dict(by["c_read"]["free_pop"])]
    stale = apply_triage(r0, [dict(file=r0[0]["file"], fn="c_read", key="free_pop", verdict="harmless", why="selftest")])
    case("a triage entry closes its row and is not stale", r0[0]["rank"] == "triaged" and not stale, r0)
    # the pre-fix texts of M-170 and M-166
    for label, rev, rel, fn in (("M-170", "d320513f~1", "src/dol/os/heap.c", "fn_80009830"), ("M-166", "fdd1b514~1", "src/rel/main_rel/ord_tbl.c", "fn_1_548AC"),
                                ("M-166 PAL/JP copy", "835903a6~1", "src/rel/main_rel/font_c_regional.c", "fn_1_548AC")):
        path = str(C.ROOT / rel)
        try:
            pre = subprocess.run(["git", "show", "%s:%s" % (rev, rel)], capture_output=True, text=True, cwd=C.ROOT, check=True).stdout
        except (subprocess.CalledProcessError, OSError) as e:
            results.append(("pre-fix %s cases skipped: git show failed (%s)" % (rel, e), True, ""))
            continue
        _, tpre, _ = join(scan_text(path, pre))
        _, tnow, _ = join(scan_text(path, Path(path).read_text(errors="replace")))
        get = lambda tt: next((t for t in tt if t["fn"] == fn), None)
        case("pre-fix %s (%s): %s is an allocator that never clears" % (rel.rsplit("/", 1)[-1], label, fn), get(tpre) is not None and get(tpre)["clear"] == "never", get(tpre))
        case("current %s: %s clears on every path (host arm)" % (rel.rsplit("/", 1)[-1], fn), get(tnow) is not None and get(tnow)["clear"] == "always", get(tnow))
    for name, ok, detail in results:
        print(("ok   " if ok else "FAIL ") + name + ("" if ok else "  (%s)" % (detail,)))
    print("=== %d/%d cases pass" % (sum(ok for _, ok, _ in results), len(results)))
    return ok_all


# ------------------------------------------------------------------------------------------------------------------ main

def main():
    argv = sys.argv[1:]
    if "--selftest" in argv:
        return 0 if selftest() else 1
    pos = [a for a in argv if a.endswith(".c") and not a.startswith("--")
           and argv[argv.index(a) - 1] not in ("--only", "--json", "--jobs", "--triage", "--text", "--as")]
    only = _only.value(argv)
    files = [str(C.ROOT / f) for f in C.source_files(_only.read_all(argv))]
    if pos:
        known = [f for f in files if any(f.endswith(p) for p in pos)]
        files = known + [str((C.ROOT / p).resolve()) for p in pos if not any(f.endswith(p) for f in known)]
    text_file, text_as = opt("--text"), opt("--as")
    target = None
    if text_file:
        if not text_as:
            print("alloczero_audit: --text needs --as REL.c (the path under src/ the text stands for)", file=sys.stderr)
            return 2
        target = str(C.ROOT / "src" / text_as)
        text = Path(text_file).read_text(errors="replace")
        files = [f for f in files if f != target] + [target]

    def tree_scan(fn, tus, want):
        global WANT
        WANT = frozenset(want)
        real = [t for t in tus if t != target]
        got = dict(zip(real, C.scan(real, fn, label="files", cache=True, salt=sorted(want))))
        if target in tus:
            got[target] = fn(parse_text(target, text), target)
        return [got[t] for t in tus]
    flat = run_phases(tree_scan, files)
    rows, table, stats = join(flat)
    stale = [] if "--no-triage" in argv else apply_triage(rows, load_triage(opt("--triage", str(TRIAGE))))
    scanned = {f["file"] for f in flat}
    unscanned = [e for e in stale if e["file"] not in scanned]          # a PAL/JP entry in a plain run: its file is only read with --regional
    stale = [e for e in stale if e["file"] in scanned]
    rows = [r for r in rows if _only.keep(only, r["file"], r["fn"], r["alloc"])]
    show(rows, table, stale if not only else [], stats, "--all" in argv, only, "--table" in argv)
    if unscanned and not only:
        print("%d triage entr%s of files that were not scanned (PAL/JP copies: run with --regional)" % (len(unscanned), "y" if len(unscanned) == 1 else "ies"))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(dict(rows=rows, table=table), indent=1))
    nopen = sum(1 for r in rows if r["rank"] in ("high", "med"))
    return 1 if nopen else 0


if __name__ == "__main__":
    sys.exit(main())
