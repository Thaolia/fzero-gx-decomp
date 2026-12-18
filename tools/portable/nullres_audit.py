#!/usr/bin/env python3
"""A NULL result that retail never sees and the host can produce, used as a base without a test (class 56, r810).

Retail maps low memory: a store or load through NULL, or through NULL + a small offset, goes on (class 51). The host faults at once. Three defects of
this family were found on the console and nothing audited them as a family: an allocator that fails (M-105, `fn_1_1304C` streamed into two 32 KB buffers
that heap 2 could not give), a lookup that misses (`fn_1_86854(id)` returns 0 for a machine type that has no record) and a member that is NULL for a state
the host reaches (M-150, `fn_1_A2E5C` read `data->unk_6C0` through the NULL `Car::unk_3A0` of a custom machine), plus the host-only `NULL` of the guards
written in earlier rounds (garage clamp, camera accessors).

A flow-insensitive, name-based "may be NULL" set (libclang, host parse) with a flow-sensitive treatment of locals:
  seeds    null    a NULL constant (`0`, `NULL`, `(T *)0`) assigned to, passed as, initialised into or returned as a pointer;
                   an initialiser list element of a pointer table (`{a, 0, b}`)
           alloc   the same literal returned by an allocator (a function that calls `fn_80009830` / `fn_80008E34` / `malloc`, directly or through
                   other allocators): the allocation failed
           ext     a library lookup / allocator the tree only declares (`malloc`, `strchr`, `bsearch`...)
           tested  a pointer MEMBER, GLOBAL or RESULT that some function compares with NULL (`if (e->m)`, `m == 0`, `!m`, `m && ...`) although no
                   store of NULL is seen: the code treats NULL as a legal value of it ("the carrier is compared elsewhere", the evidence of M-150:
                   burner.c / driver.c / bg_cas_c.c test `Car.unk_3A0`)
  nodes    a global (`G:`), a member (`M:Record.field`), the n-th parameter of a function (`P:callee:n`), the result of a function (`R:callee`), a
           local array of pointers (`A:`), an out-parameter (`O:callee:n`, `*out = e`). A local pointer variable is NOT a node: its value at a use is
           the set of definitions that reach it (the last definition that dominates the use, the definitions after it, the later definitions of the
           enclosing loop), so `p = NULL; p = &x; p->m` is no row. A pointer-sized integer (`uptr`) that holds a pointer carries the value through casts.
  edges    `a = b`, `T a = b`, argument -> parameter, `return b` -> `R:callee`, `&x` of a pointer local -> `O:` of the callee, casts, `?:`, comma,
           `p + k`, `p - k`, `&p->m`, `&p[i]`, `(p + k) & m` (derived values stay NULL + a small offset: a fault on the host, a read of low memory
           on the console). With the same field name, `unk_XXXX` members at an offset of 0x100 or more of different records are linked
           (the names are retail offsets: a private prefix view `{ u8 unk_0[0x3A0]; void *unk_3A0; }` names the same slot as `Car.unk_3A0`)
  sinks    `e->m`, `*e`, `e[i]` (e a pointer), the pointer arguments of `memcpy`/`memmove`/`memset`/`strcpy`/`strlen`... (not under `&`, `sizeof`)
  guards   positional, per access path (`data`, `car->unk_3A0`, `f(x)->m`): the then-branch of `if (p)` / `p != NULL` (and the else-branch of `p == NULL`),
           the rest of the block after `if (!p) return;` (or `goto`, `break`, `continue`, `OSPanic`), the right side of `p && ...` / `!p || ...`, the
           branches of `p ? a : b`, the body of `while (p)` / `for (...; p; ...)`. A leaf a guard covers contributes no value to what it feeds.
           r850: the guard key (`pkey(c, g=ctx)`) reads a dereference written inside a macro argument (`FZGX_MMU_ADDR(*(u32 *)p)`) and
           spells `*v` / `v->m` of a local `v` whose only definition is `v = &G` (G a global object, `.` members and constant subscripts only,
           no `&v`) as `G` / `G.m`, so `if (*v0)` covers `lbl->objects`. The row names (the key of auditall) are made with the plain `pkey`: they do
           not change. A guard key never names a node: it adds no `tested` seed.
  refills  `if (X == NULL) { X = e; }` (also `if (!X)`; X a local, the if a direct statement of a block, the assignment at the top level of the
           arm, no goto in the arm, no label or `case` between the if and the use): after the if, the definitions of X that came before it contribute nothing to a use in the rest
           of the enclosing block, the arm's own definitions and the later ones do (`e` can itself be NULL: it stays a seed). A member / global /
           subscript path stored by the statement just above (`P = f(); if (P == NULL) { P = d; }`) takes no value from `f()` (the pair is atomic).
Rows (unit: one access path in one function; keys `N-deref|file|function|`path``, `N-call` for a library call):
  high      the value comes from an allocator's failure (`alloc`) or from a lookup's miss (a function with parameters that returns NULL), through
            results, parameters and locals only, with no test of the path before the sink; a small constant size demotes an allocator row to med
  med       the same through a member, a global or an array (a name-based carrier shared by every instance), or a NULL returned by a function with no
            parameters, or passed as an argument (`f(0)`), through results, parameters and locals
  low       `tested` seeds, a value that crosses a link of members of different records, a derived value (`p + k`) of any of the above
  info      `triaged` (nullres_triage.json: `why` mandatory), `fatal` (the allocator panics on the host before it returns NULL: fn_1_4630)
            A NULL that an `#ifndef __MWERKS__` arm returns (a host-only guard of an earlier round) is ranked like any other and marked `(host-only arm)`:
            retail never runs it, so a caller that dereferences its result is a host-only fault by construction
  guarded   a test covers the sink (listed with --all, no finding)
Not seen: a NULL stored through a pointer variable (`*pp = 0` of a local pointer-to-pointer), a function pointer, a member that is zero because the
object was never initialised (`Car.unk_3A0` of a record the loader did not fill: only the tests and the stores of 0 show it), a value that a loop
carries around from a later definition above an earlier use of a different block, a guard in a callee (`if (!check(p)) return;`) or in the caller
of an inline helper that reads the path itself (`GetBankWave`), a test of a COPY of the path (`v = P; if (!v) return; ... P->m`: sound only with no call or
store between, and every case met had calls), a path of one record tested through another spelling (a macro over `P.unk_0`), `p` compared with
another pointer, an `assert` macro that expands to nothing on the host, a count that is 0 while the pointer is NULL, a NULL that a host constructor
replaces in another function (`coli_build_frames`: stored in `coli_build_model_entry`, repaired by its caller).
Lines (r850): the facts of a PAL/JP fragment unit are scanned at the unit's lines; main() moves them to the lines of the `*_regional.c` itself
(`unit_linemap`: the unit's prologue and blocks are verbatim copies of the file's, found by text) before the rows are made, and the host-only
lines of the several units of one regional file add up (they overwrote one another).

  python3 tools/portable/nullres_audit.py [FILE.c ...] [--only SUBSTR] [--jobs N] [--rev REV] [--all] [--check] [--json OUT] [--set]
        [--triage F | --no-triage] [--no-scan-cache] [--regional] [--raw OUT | --from-raw IN] [--group [--baseline FILE]]
  --only      the rows of the files that match; the scan is the whole tree (a NULL reaches a sink through callers and callees of other files)
  --all       also the guarded, triaged and info rows
  --set       print the set of pointer-returning functions that can return NULL (`R:` nodes with a value), one line each, and its size
  --group     report instead of rows: the high/med/low rows grouped by NULL source (`file:fn`, the unit of a nullres_triage.json `src`) and by
              dereferencing function, with counts, what the rows share (origin, rank, host-only arm, derived, member hop, library sink) and a
              triage stub for a source of 5 rows or more. Read-only: keys and ranks are unchanged. `--baseline state/portable/audit_baseline.json`
              keeps only the rows whose auditall key is `untriaged` / `unproven` there (or absent): the rows still to read
  --check     exit status 1 when an untriaged high/med row is shown (default 0: the rows are a report)
  --raw/--from-raw  write / read the facts of the scan (a pickle): a change of the ranking or of the triage needs no new parse
"""
import itertools
import json
import os
import pickle
import re
import shutil
import subprocess
import sys
import tempfile
from collections import defaultdict, deque
from pathlib import Path

HERE = Path(__file__).resolve().parent
if __name__ == "__main__" and ("-h" in sys.argv[1:] or "--help" in sys.argv[1:]):
    print(__doc__)
    sys.exit(0)
sys.path.insert(0, str(HERE))


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


def _rev_reexec():
    """--rev REV: extract the revision and run this script again with the copy as the current directory."""
    rev = opt("--rev")
    if not rev or os.environ.get("NULLRES_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="nullres_rev_")).resolve()
    subprocess.run("git archive %s include src config | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=live)
    (tmp / "build/GFZE01").mkdir(parents=True)
    (tmp / "build/GFZE01/include").symlink_to(live / "build/GFZE01/include")
    args = []
    for i, a in enumerate(sys.argv[1:], 1):
        if a == "--rev" or sys.argv[i - 1] == "--rev":
            continue
        if sys.argv[i - 1] in ("--json", "--triage", "--raw", "--from-raw"):
            a = str((live / a).resolve())
        args.append(a)
    env = dict(os.environ, NULLRES_REV_CHILD="1", FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args:
        args += ["--triage", str(HERE / "nullres_triage.json")]
    try:
        r = subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)      # the scratch copy of the revision goes with the run
    sys.exit(r.returncode)


if __name__ == "__main__":
    _rev_reexec()

import _clang as C  # noqa: E402
import _only  # noqa: E402
from _clang import K, ci  # noqa: E402
from uidx_audit import binop, canon, fold, kids_expr, local_var, record_name  # noqa: E402

TK = ci.TypeKind
sys.setrecursionlimit(20000)
TRIAGE = HERE / "nullres_triage.json"
LOOPS = (K.FOR_STMT, K.WHILE_STMT, K.DO_STMT)
EXITS = (K.RETURN_STMT, K.GOTO_STMT, K.BREAK_STMT, K.CONTINUE_STMT)
NORET = {"OSPanic", "abort", "exit", "__assert_fail", "__assert"}
# functions the tree only declares (libc) and that return NULL: name -> index of the size argument (None: no size)
EXT_NULL = {"malloc": 0, "calloc": 0, "realloc": 1, "strchr": None, "strrchr": None, "strstr": None, "memchr": None, "bsearch": None, "fopen": None,
            "getenv": None}
# allocators of the DOL (`fn_80009830` is OSAllocFromHeap's core, `fn_80008E34` the SDK name): the roots of the allocator family
ALLOC_ROOTS = {"fn_80009830", "fn_80008E34", "OSAllocFromHeap", "OSAlloc"} | set(EXT_NULL) & {"malloc", "calloc", "realloc"}
SIZE_ARG = {"fn_80009830": 1, "fn_80008E34": 1, "OSAllocFromHeap": 1, "OSAlloc": 0, "malloc": 0, "calloc": 0, "realloc": 1}
# library calls whose pointer arguments are read or written at once: name -> the pointer argument indexes
LIB_SINKS = {"memcpy": (0, 1), "memmove": (0, 1), "memset": (0,), "memcmp": (0, 1), "strcpy": (0, 1), "strncpy": (0, 1), "strcat": (0, 1),
             "strlen": (0,), "strcmp": (0, 1), "strncmp": (0, 1), "sprintf": (0, 1), "snprintf": (0, 2)}
LINK_MIN = 0x100     # `unk_XXXX` members from this retail offset up are linked across records of the same field name
LINK_MAX = 6         # ... when at most this many records have one
UNK = re.compile(r"^unk_([0-9A-Fa-f]+)$")


_src = {}


def uop(c):
    """The prefix operator of a unary-operator cursor (`*`, `&`, `!`), "" for any other: the first byte of its extent in the file, so that a
    cursor with a large extent is not tokenised (uidx_audit's `unop` lists every token of the extent: 14 million spelling calls for sound.c)."""
    loc = c.extent.start
    f = loc.file
    if f is None:
        return ""
    data = _src.get(f.name)
    if data is None:
        data = _src[f.name] = Path(f.name).read_bytes()
    ch = data[loc.offset:loc.offset + 1]
    if ch.isalpha() or ch == b"_":
        # the operator comes from a macro (`#define CAR_AT(T, p, m) (*(T *)((u8 *)(p) + (uptr)&((Car *)0)->m))`): the extent starts at the macro name.
        # An address-of is the one prefix operator that turns a non-pointer operand into a pointer: without it `&((T *)0)->m` (offsetof) was a read of NULL
        kk = kids_expr(c)
        if kk and is_ptr(c.type) and not is_ptr(kk[0].type):
            return "&"
        return ""
    return {b"*": "*", b"&": "&", b"!": "!"}.get(ch, "")


def uop_g(c):
    """`uop`, plus the `*` of a dereference written inside a macro argument (`FZGX_MMU_ADDR(*(u32 *)p)`: the extent of the operator starts at the
    macro name, so `uop` reads it as no operator). Told by the types: a pointer operand whose result is its pointee and not an `int` (`!p` is an
    `int`: a pointee of type `int` stays ambiguous and is not an operator here). Only the guard keys (`pkey(c, g=ctx)`) read this: the sinks and the
    row names keep `uop`, so no sink and no key appears."""
    o = uop(c)
    if o:
        return o
    kk = kids_expr(c)
    if len(kk) == 1 and is_ptr(kk[0].type):
        ct = canon(c.type)
        if ct.kind != TK.INT and ct.spelling == canon(canon(kk[0].type).get_pointee()).spelling:
            return "*"
    return ""


def nodable(t):
    """A data pointer, or a pointer-sized integer that can hold one (`uptr`)."""
    t = canon(t)
    if t.kind == TK.POINTER:
        return canon(t.get_pointee()).kind not in (TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO)
    return t.kind in (TK.ULONG, TK.LONG, TK.ULONGLONG, TK.LONGLONG) and t.get_size() == 8


def is_ptr(t):
    return canon(t).kind == TK.POINTER


def peel(c):
    while c is not None and c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR) and len(kids_expr(c)) == 1:
        c = kids_expr(c)[0]
    return c


def null_const(c):
    """c is a NULL pointer constant: a pointer-typed expression that folds to 0 (`0`, `NULL`, `(T *)0`)."""
    if c is None or not is_ptr(c.type):
        return False
    q = c
    while q is not None and q.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR) and len(kids_expr(q)) == 1:
        q = kids_expr(q)[0]
    if q is None:
        return False
    if q.kind == K.INTEGER_LITERAL:
        return fold(q) == 0
    return False


def callee_key(r):
    """`name`, or `file:name` for a static function (two translation units can define the same static name)."""
    if r.storage_class.name == "STATIC" and r.location.file is not None:
        return "%s:%s" % (C.rel(r.location.file.name), r.spelling)
    return r.spelling


def direct_callee(c):
    kk = kids_expr(c)
    ce = kk[0] if kk else None
    while ce is not None and ce.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR) and len(kids_expr(ce)) == 1:
        ce = kids_expr(ce)[0]
    if ce is not None and ce.kind == K.DECL_REF_EXPR and ce.referenced is not None and ce.referenced.kind == K.FUNCTION_DECL:
        return ce.referenced
    return None


def decl_id(r):
    return (r.spelling, r.location.line, r.location.column)


def pkey(c, depth=0, g=None):
    """The access path of an expression as text (casts and parentheses stripped), None when it has no stable spelling.
    `g` (a Ctx) asks for the guard key: the same text, except that a dereference written inside a macro argument is read (`uop_g`) and that
    `*v` / `v->m` of a local `v` whose only definition is `v = &G` (a global object, `Ctx.alias`) is spelled as `G` / `G.m`. The row names
    (`base`, the key of auditall) are made with `g=None`: they never change."""
    c = peel(c)
    if c is None or depth > 12:
        return None
    k = c.kind
    if k == K.DECL_REF_EXPR:
        return c.spelling
    if k == K.MEMBER_REF_EXPR:
        kk = kids_expr(c)
        if len(kk) != 1:
            return None
        if g is not None and is_ptr(kk[0].type):
            t = alias_of(kk[0], g)
            if t is not None:
                return "%s.%s" % (t, c.spelling)
        b = pkey(kk[0], depth + 1, g)
        if b is None:
            return None
        arrow = is_ptr(kk[0].type)
        return "%s%s%s" % (b, "->" if arrow else ".", c.spelling)
    if k == K.ARRAY_SUBSCRIPT_EXPR:
        kk = kids_expr(c)
        if len(kk) != 2:
            return None
        b = pkey(kk[0], depth + 1, g)
        v = fold(kk[1])
        i = str(v) if v is not None else pkey(kk[1], depth + 1, g)
        return None if b is None or i is None else "%s[%s]" % (b, i)
    if k == K.UNARY_OPERATOR and (uop(c) if g is None else uop_g(c)) == "*":
        kk = kids_expr(c)
        if g is not None and len(kk) == 1:
            t = alias_of(kk[0], g)
            if t is not None:
                return t
        b = pkey(kk[0], depth + 1, g) if len(kk) == 1 else None
        return None if b is None else "*" + b
    if k == K.CALL_EXPR:
        kk = kids_expr(c)
        if not kk:
            return None
        f = pkey(kk[0], depth + 1, g)
        args = [pkey(a, depth + 1, g) if fold(a) is None else str(fold(a)) for a in kk[1:]]
        if f is None or any(a is None for a in args):
            return None
        return "%s(%s)" % (f, ",".join(args))
    if k == K.INTEGER_LITERAL:
        v = fold(c)
        return None if v is None else str(v)
    if k == K.BINARY_OPERATOR:
        kk = kids_expr(c)
        if len(kk) == 2 and binop(c) in ("Add", "Sub"):
            a, b = pkey(kk[0], depth + 1, g), pkey(kk[1], depth + 1, g)
            return None if a is None or b is None else "(%s%s%s)" % (a, "+" if binop(c) == "Add" else "-", b)
    return None


def alias_of(c, ctx):
    """The text of the global object `G` when `c` is a local pointer `v` whose only definition in the function is `v = &G` (never `&v`, never
    changed again): `*v` is then `G` at every moment after the definition, so a test of one covers the other. None otherwise."""
    q = peel(c)
    if q is None or q.kind != K.DECL_REF_EXPR or q.referenced is None:
        return None
    return ctx.alias.get(decl_id(q.referenced))


def global_object(x):
    """`x` names a global object without a dereference: `G`, `G.m`, `G.arr[3]` (a file-scope variable, `.` members, constant subscripts of arrays).
    Its address is the same whenever it is taken, so `&x` held in a local stays `x`."""
    x = peel(x)
    if x is None:
        return False
    if x.kind == K.DECL_REF_EXPR:
        r = x.referenced
        return r is not None and r.kind == K.VAR_DECL and not local_var(r)
    if x.kind == K.MEMBER_REF_EXPR:
        kk = kids_expr(x)
        return len(kk) == 1 and not is_ptr(kk[0].type) and global_object(kk[0])
    if x.kind == K.ARRAY_SUBSCRIPT_EXPR:
        kk = kids_expr(x)
        if len(kk) != 2 or fold(kk[1]) is None:
            return False
        b = peel(kk[0])
        return b is not None and canon(b.type).kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY) and global_object(b)
    return False


class Ctx:
    def __init__(self, rel, fn, key):
        self.rel, self.fn, self.key = rel, fn, key
        self.regions = defaultdict(list)     # path key -> [(start, end)] the path is not NULL in
        self.loops = []                      # (start, end) of the loops
        self.addr_taken = set()              # local objects whose address is taken: a callee may store through it
        self.arms = []                       # ((start, end) of the then arm, (start, end) of the else arm) of every if with an else
        self.defs = defaultdict(list)        # local decl id -> [(offset, terms, block (start, end) or None)]
        self.exempt = set()                  # hashes of the member / subscript nodes under an `&`
        self.alias = {}                      # local decl id -> text of the global object G for a local whose only definition is `v = &G`
        self.refills = defaultdict(list)     # local decl id -> [(if start, if end, end of the block)] of `if (X == NULL) { X = ...; }`
        self.labels = []                     # offsets of the labels and `case`s of the function: a jump may enter a region sideways
        self.skip_feed = set()               # hashes of the member stores `P = e;` that the next statement `if (P == NULL) P = ...;` replaces
        self.nguard = 0
        self.body = (0, 1 << 60)


def classify(c, ctx):
    """('local', decl id), ('node', node id, short) of an lvalue / value leaf of a pointer, or None."""
    c = peel(c)
    if c is None:
        return None
    k = c.kind
    if k == K.DECL_REF_EXPR:
        r = c.referenced
        if r is None or r.kind not in (K.VAR_DECL, K.PARM_DECL):
            return None
        t = canon(r.type)
        if t.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            if not nodable(t.element_type):
                return None
            if r.kind == K.PARM_DECL or local_var(r):
                return ("node", "A:%s:%s:%s" % (ctx.rel, ctx.fn, c.spelling), c.spelling)
        elif not nodable(t):
            return None
        elif r.kind == K.PARM_DECL or local_var(r):
            return ("local", decl_id(r), c.spelling)
        if r.storage_class.name == "STATIC":
            return ("node", "G:%s:%s" % (ctx.rel, c.spelling), c.spelling)
        return ("node", "G:%s" % c.spelling, c.spelling)
    if k == K.MEMBER_REF_EXPR:
        r = c.referenced
        t = canon(c.type)
        if t.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            t = canon(t.element_type)
        if r is None or r.kind != K.FIELD_DECL or not nodable(t):
            return None
        b = kids_expr(c)
        if len(b) == 1 and not is_ptr(b[0].type):
            # a member of a local struct / union with no name (`struct { T *value; } v;`, the lifter's one-field carriers): it is a
            # local in all but spelling, so the definitions that reach the use decide, as for a pointer local
            bd = peel(b[0])
            if bd is not None and bd.kind == K.DECL_REF_EXPR and bd.referenced is not None and bd.referenced.kind in (K.VAR_DECL, K.PARM_DECL) \
                    and (bd.referenced.kind == K.PARM_DECL or local_var(bd.referenced)) and decl_id(bd.referenced) not in ctx.addr_taken \
                    and any(w in canon(bd.type).spelling for w in ("unnamed", "anonymous")):
                return ("local", ("S",) + decl_id(bd.referenced) + (c.spelling,), c.spelling)
        return ("node", "M:%s.%s" % (record_name(r, ctx.rel), c.spelling), c.spelling)
    if k == K.ARRAY_SUBSCRIPT_EXPR:
        kk = kids_expr(c)
        if len(kk) != 2 or not nodable(c.type):
            return None
        bt = canon(kk[0].type)
        if bt.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            n = classify(kk[0], ctx)
            return n if n and n[0] == "node" else None
        return None
    if k == K.CALL_EXPR:
        r = direct_callee(c)
        if r is not None and nodable(c.type):
            return ("node", "R:%s" % callee_key(r), r.spelling + "()")
    return None


def guarded(ctx, key, off):
    if key is None:
        return False
    return any(a <= off < b for a, b in ctx.regions.get(key, ()))


def guard_at(ctx, c, off):
    """A test covers the leaf `c` at `off`: its name key, or its guard key (`pkey(c, g=ctx)`: a dereference inside a macro argument, an alias
    `*v` of a global)."""
    k = pkey(c)
    if guarded(ctx, k, off):
        return True
    g = pkey(c, 0, ctx)
    return g is not None and g != k and guarded(ctx, g, off)


def terms(c, ctx, pos, derived=False, out=None, depth=0):
    """What a pointer expression may be: ("null", line, derived), ("node", id, derived, site) with `site` the call's literal arguments,
    ("ext", name, line, derived)."""
    if out is None:
        out = []
    if c is None or depth > 25:
        return out
    if null_const(c):
        out.append(("null", c.location.line, derived))
        return out
    k = c.kind
    if k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
        kk = kids_expr(c)
        if len(kk) == 1:
            return terms(kk[0], ctx, pos, derived, out, depth + 1)
        return out
    if k == K.CONDITIONAL_OPERATOR:
        for x in kids_expr(c)[1:]:
            terms(x, ctx, x.extent.start.offset, derived, out, depth + 1)
        return out
    if k == K.BINARY_OPERATOR:
        op = binop(c)
        kk = kids_expr(c)
        if len(kk) != 2:
            return out
        if op == "Comma":
            return terms(kk[1], ctx, pos, derived, out, depth + 1)
        if op == "Assign":
            return terms(kk[1], ctx, pos, derived, out, depth + 1)
        if op in ("Add", "Sub"):
            for x in kk:
                if nodable(x.type) and fold(x) is None and (is_ptr(x.type) or not is_ptr(kk[1 - kk.index(x)].type)):
                    terms(x, ctx, pos, True, out, depth + 1)
            return out
        if op in ("And", "Or") and nodable(c.type):
            fa, fb = fold(kk[0]), fold(kk[1])
            if (fa is None) != (fb is None):
                terms(kk[0] if fa is None else kk[1], ctx, pos, True, out, depth + 1)
        return out
    if k == K.UNARY_OPERATOR:
        kk = kids_expr(c)
        o = uop(c)
        if o == "" and len(kk) == 1 and is_ptr(c.type) and is_ptr(kk[0].type):
            return terms(kk[0], ctx, pos, True, out, depth + 1)        # `p++`, `--p`: the pointer itself, moved
        if o == "&" and kk:
            # `&p->m`, `&p[i]`, `&*p`: the base pointer plus an offset; `&x`, `&g.m`, `&arr[i]`: never NULL
            q = peel(kk[0])
            while q is not None:
                if q.kind == K.MEMBER_REF_EXPR:
                    b = kids_expr(q)
                    if not b:
                        return out
                    if is_ptr(b[0].type):
                        return terms(b[0], ctx, pos, True, out, depth + 1)
                    q = peel(b[0])
                elif q.kind == K.ARRAY_SUBSCRIPT_EXPR:
                    b = kids_expr(q)
                    if not b:
                        return out
                    if is_ptr(b[0].type):
                        return terms(b[0], ctx, pos, True, out, depth + 1)
                    q = peel(b[0])
                elif q.kind == K.UNARY_OPERATOR and uop(q) == "*":
                    b = kids_expr(q)
                    return terms(b[0], ctx, pos, True, out, depth + 1) if b else out
                else:
                    return out
        return out
    if not nodable(c.type) and canon(c.type).kind not in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
        return out
    if canon(c.type).kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
        return out        # an array decays to its own address
    n = classify(c, ctx)
    if n is None:
        return out
    if guard_at(ctx, c, pos):
        ctx.nguard += 1
        return out
    if n[0] == "local":
        for t in reaching(ctx, n[1], pos):
            if t[0] == "ext":
                out.append(t[:3] + (t[3] or derived,) + t[4:])
            else:
                out.append(t[:2] + (t[2] or derived,) + t[3:])
        return out
    if c.kind == K.CALL_EXPR:
        r = direct_callee(c)
        site = tuple(fold(a) if a.kind != K.PAREN_EXPR else fold(a) for a in kids_expr(c)[1:])
        if r is not None and r.spelling in EXT_NULL and not r.is_definition():
            out.append(("ext", r.spelling, c.location.line, derived, site))
            return out
        out.append(("node", n[1], derived, site, c.location.line))
        return out
    out.append(("node", n[1], derived, None, c.location.line))
    return out


def reaching(ctx, decl, pos):
    """The terms of the definitions of a local that reach `pos`: the last one whose block holds `pos`, the ones after it, and the later definitions of
    the loop that holds `pos`."""
    ds = ctx.defs.get(decl, ())

    def sibling(dpos):
        """The definition lies in one arm of an if/else and the use in the other: one run takes only one of them."""
        return any((a0 <= dpos < a1 and b0 <= pos < b1) or (b0 <= dpos < b1 and a0 <= pos < a1) for (a0, a1), (b0, b1) in ctx.arms)
    skipped = [d for d in ds if d[0] < pos and sibling(d[0])]
    before = [d for d in ds if d[0] < pos and not sibling(d[0])]
    last = None
    for i in range(len(before) - 1, -1, -1):
        blk = before[i][2]
        if blk is not None and blk[0] <= pos < blk[1]:
            last = i
            break
    use = before[last:] if last is not None else before
    kill = refill_cut(ctx, decl, pos)
    if kill is not None:
        use = [d for d in use if d[0] >= kill]
    out = []
    for d in use:
        out.extend(d[1])
    lp = [(a, b) for a, b in ctx.loops if a <= pos < b]
    if lp and kill is not None and lp[0][0] <= kill:
        lp = []          # the `if (X == NULL)` is in the loop, before the use: whatever reaches the loop top from a later iteration passes it again
    if lp:
        a, b = lp[0]          # the outermost loop around the use
        for d in ds:
            if pos <= d[0] < b and not (last is not None and d in use):
                out.extend(d[1])
            elif d in skipped and a <= d[0]:
                out.extend(d[1])          # the other arm of the previous iteration
    return out


def refill_cut(ctx, decl, pos):
    """The offset before which the definitions of the local `decl` do not reach `pos`, or None. `if (X == NULL) { X = e; }` (or `if (!X)`) with
    the assignment at the top level of the arm leaves X non-NULL or holding the arm's own values at the end of the if, whatever it held before: the
    definitions before the if contribute nothing to a use in the rest of the enclosing block, the arm's definitions (kept by the caller, they
    lie after the cut) and the later ones do. A label or a `case` between the if and the use may enter the region sideways: no cut."""
    cut = None
    for s0, e0, rend in ctx.refills.get(decl, ()):
        if e0 <= pos < rend and not any(s0 < l < pos for l in ctx.labels):
            cut = s0 if cut is None else max(cut, s0)
    return cut


def has_call(x):
    return x.kind == K.CALL_EXPR or any(has_call(y) for y in x.get_children())


def has_goto(x):
    return x.kind == K.GOTO_STMT or any(has_goto(y) for y in x.get_children())


def null_test(cond, ctx):
    """What a condition that is exactly a test of one pointer for NULL (`!X`, `X == NULL`, `NULL == X`; no `&&` / `||` around it) tests:
    ("local", decl id) or ("path", pkey of a member / global / subscript path with no call in it). None for any other condition."""
    c = peel(cond)
    if c is None:
        return None
    x = None
    if c.kind == K.UNARY_OPERATOR and uop(c) == "!":
        kk = kids_expr(c)
        x = peel(kk[0]) if len(kk) == 1 else None
    elif c.kind == K.BINARY_OPERATOR and binop(c) == "EQ":
        kk = kids_expr(c)
        if len(kk) == 2:
            for i in (0, 1):
                z = kk[1 - i]
                if fold(z) == 0 or null_const(z):
                    x = peel(kk[i])
                    break
    if x is None or not nodable(x.type) or has_call(x):
        return None
    n = classify(x, ctx)
    if n is None:
        return None
    if n[0] == "local":
        return ("local", n[1])
    key = pkey(x)
    return ("path", key) if key is not None else None


def refill_assigns(then, target, ctx):
    """The assignments `X = e;` at the top level of the arm `then` of an `if (X is NULL)` (`target`: what `null_test` returned): the arm gives X a
    value of its own whatever path it takes out of the arm. [] when the arm has a goto: a label elsewhere may leave it before the assignment."""
    if has_goto(then):
        return []
    out = []
    for st in (list(then.get_children()) if then.kind == K.COMPOUND_STMT else [then]):
        if st.kind == K.BINARY_OPERATOR and binop(st) == "Assign":
            kk = kids_expr(st)
            if len(kk) != 2 or not nodable(kk[0].type):
                continue
            n = classify(kk[0], ctx)
            if n is None:
                continue
            if target[0] == "local":
                hit = n[0] == "local" and n[1] == target[1]
            else:
                hit = n[0] == "node" and not has_call(kk[0]) and pkey(kk[0]) == target[1]
            if hit:
                out.append(st)
    return out


def find_aliases(body, ctx):
    """ctx.alias: the locals that are the address of a global object for the whole function (`v0 = &lbl_1_bss_3BE0;` once, never `&v0`, never
    assigned or stepped again): decl id -> the text of the object."""
    ndef, rhs = defaultdict(int), {}

    def walk(c):
        k = c.kind
        if k == K.VAR_DECL and local_var(c) and is_ptr(canon(c.type)):
            inits = [x for x in c.get_children() if x.kind not in (K.TYPE_REF, K.UNEXPOSED_ATTR)]
            if inits:
                ndef[decl_id(c)] += 1 if inits[-1].kind != K.INIT_LIST_EXPR else 2
                rhs[decl_id(c)] = inits[-1]
        elif k == K.BINARY_OPERATOR and (binop(c) or "").endswith("Assign"):
            kk = kids_expr(c)
            q = peel(kk[0]) if kk else None
            if q is not None and q.kind == K.DECL_REF_EXPR and q.referenced is not None and local_var(q.referenced):
                i = decl_id(q.referenced)
                ndef[i] += 1 if binop(c) == "Assign" else 2
                rhs[i] = kk[1]
        elif k == K.UNARY_OPERATOR and uop(c) == "":
            kk = kids_expr(c)
            q = peel(kk[0]) if kk else None
            if q is not None and q.kind == K.DECL_REF_EXPR and q.referenced is not None and local_var(q.referenced):
                ndef[decl_id(q.referenced)] += 2          # `v++`, `--v`
        for x in c.get_children():
            walk(x)
    walk(body)
    for i, n in ndef.items():
        if n != 1 or i in ctx.addr_taken:
            continue
        q = peel(rhs[i])
        if q is not None and q.kind == K.UNARY_OPERATOR and uop(q) == "&":
            kk = kids_expr(q)
            if kk and global_object(kk[0]):
                t = pkey(kk[0])
                if t is not None:
                    ctx.alias[i] = t


def cond_keys(c, want_true, ctx):
    """The (path key, node id or None) pairs that are not NULL when the condition `c` is true (want_true) or false."""
    c = peel(c)
    out = []
    if c is None:
        return out
    k = c.kind
    if k == K.BINARY_OPERATOR:
        op = binop(c)
        kk = kids_expr(c)
        if len(kk) != 2:
            return out
        if op == "LAnd":
            a, b = cond_keys(kk[0], want_true, ctx), cond_keys(kk[1], want_true, ctx)
            return a + b if want_true else [x for x in a if x in b]
        if op == "LOr":
            a, b = cond_keys(kk[0], want_true, ctx), cond_keys(kk[1], want_true, ctx)
            return [x for x in a if x in b] if want_true else a + b
        if op in ("NE", "EQ"):
            for i in (0, 1):
                z = kk[1 - i]
                if fold(z) == 0 or null_const(z):
                    # `x != 0` true, `x == 0` false
                    if (op == "NE") == want_true:
                        return keys_of(kk[i], ctx)
                    return []
            return []
        if op == "Assign":
            return keys_of(kk[0], ctx) if want_true else []
        return out
    if k == K.UNARY_OPERATOR and uop(c) == "!":
        kk = kids_expr(c)
        return cond_keys(kk[0], not want_true, ctx) if kk else out
    if want_true and canon(c.type).kind in (TK.POINTER, TK.ULONG, TK.LONG, TK.ULONGLONG, TK.LONGLONG, TK.INT, TK.UINT):
        return keys_of(c, ctx)
    return out


def keys_of(c, ctx):
    """The path key of an operand of a NULL test, and the node it stands for when it is not a local."""
    q = peel(c)
    if q is not None and q.kind == K.BINARY_OPERATOR and binop(q) == "Assign":
        kk = kids_expr(q)
        q = peel(kk[0]) if kk else None
    if q is None:
        return []
    key = pkey(q)
    n = classify(q, ctx)
    out = [] if key is None else [(key, n[1] if n and n[0] == "node" else None)]
    g = pkey(q, 0, ctx)
    if g is not None and g != key:
        out.append((g, None))        # the guard key never names a node: no new `tested` seed comes from a spelling the name key could not read
    return out


def ends_flow(s):
    """The statement leaves the block: it is (or ends with) a return / goto / break / continue or a call of a function that does not return."""
    if s is None:
        return False
    if s.kind == K.COMPOUND_STMT:
        ch = list(s.get_children())
        return bool(ch) and ends_flow(ch[-1])
    if s.kind in EXITS:
        return True
    if s.kind == K.CALL_EXPR:
        return s.spelling in NORET
    if s.kind == K.IF_STMT:
        kk = list(s.get_children())
        return len(kk) == 3 and ends_flow(kk[1]) and ends_flow(kk[2])
    return any(s.kind == K.UNEXPOSED_EXPR and ends_flow(x) for x in s.get_children())


def address_taken(c, ctx):
    """The local objects whose address is taken anywhere in the function (a callee may store through it)."""
    if c.kind == K.UNARY_OPERATOR and uop(c) == "&":
        kk = kids_expr(c)
        q = peel(kk[0]) if kk else None
        while q is not None and q.kind in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
            b = kids_expr(q)
            q = peel(b[0]) if b and not is_ptr(b[0].type) else None
        if q is not None and q.kind == K.DECL_REF_EXPR and q.referenced is not None:
            ctx.addr_taken.add(decl_id(q.referenced))
    for x in c.get_children():
        address_taken(x, ctx)


def prepass(c, enclosing_end, ctx, tested, parent=None):
    """Regions in which a path is not NULL; loops; the nodes a test names."""
    k = c.kind
    kk = list(c.get_children())
    if k == K.COMPOUND_STMT:
        enclosing_end = c.extent.end.offset
    if k in LOOPS:
        ctx.loops.append((c.extent.start.offset, c.extent.end.offset))
    if k in (K.LABEL_STMT, K.CASE_STMT, K.DEFAULT_STMT):
        ctx.labels.append(c.extent.start.offset)
    if k == K.IF_STMT and len(kk) >= 2:
        cond, then = kk[0], kk[1]
        els = kk[2] if len(kk) > 2 else None
        nt = null_test(cond, ctx)
        # a direct statement of a block only: an `else if`, a brace-less loop or if body is run on some paths of the block, not on all
        if nt is not None and nt[0] == "local" and parent is not None and parent.kind == K.COMPOUND_STMT and refill_assigns(then, nt, ctx):
            ctx.refills[nt[1]].append((c.extent.start.offset, c.extent.end.offset, enclosing_end))
        if els is not None:
            ctx.arms.append(((then.extent.start.offset, then.extent.end.offset), (els.extent.start.offset, els.extent.end.offset)))
        for want, region in ((True, then), (False, els)):
            if region is None:
                continue
            for key, nid in cond_keys(cond, want, ctx):
                ctx.regions[key].append((region.extent.start.offset, region.extent.end.offset))
                if nid:
                    tested.add((nid, c.location.line))
        for want, branch in ((False, then), (True, els)):
            # the branch leaves the block: the other outcome of the test holds for the rest of the enclosing block
            if branch is not None and ends_flow(branch):
                for key, nid in cond_keys(cond, want, ctx):
                    ctx.regions[key].append((c.extent.end.offset, enclosing_end))
    elif k == K.CONDITIONAL_OPERATOR and len(kk) == 3:
        for want, region in ((True, kk[1]), (False, kk[2])):
            for key, nid in cond_keys(kk[0], want, ctx):
                ctx.regions[key].append((region.extent.start.offset, region.extent.end.offset))
                if nid:
                    tested.add((nid, c.location.line))
    elif k == K.BINARY_OPERATOR and len(kk) == 2 and binop(c) in ("LAnd", "LOr"):
        for key, nid in cond_keys(kk[0], binop(c) == "LAnd", ctx):
            ctx.regions[key].append((kk[1].extent.start.offset, kk[1].extent.end.offset))
            if nid:
                tested.add((nid, c.location.line))
    elif k == K.WHILE_STMT and len(kk) == 2:
        for key, nid in cond_keys(kk[0], True, ctx):
            ctx.regions[key].append((kk[1].extent.start.offset, kk[1].extent.end.offset))
            if nid:
                tested.add((nid, c.location.line))
    elif k == K.FOR_STMT and kk:
        body = kk[-1]
        for x in kk[:-1]:
            if x.kind not in (K.DECL_STMT,) and not (x.kind == K.BINARY_OPERATOR and binop(x) in ("Assign", "Comma")):
                for key, nid in cond_keys(x, True, ctx):
                    ctx.regions[key].append((body.extent.start.offset, body.extent.end.offset))
                    if nid:
                        tested.add((nid, c.location.line))
    for x in kk:
        prepass(x, enclosing_end, ctx, tested, c)


def analyse(fd, rel, facts):
    name = fd.spelling
    key = callee_key(fd)
    ctx = Ctx(rel, name, key)
    body = next((k for k in fd.get_children() if k.kind == K.COMPOUND_STMT), None)
    if body is None:
        return
    ctx.body = (body.extent.start.offset, body.extent.end.offset)
    calls = set()
    tested = set()
    address_taken(body, ctx)
    find_aliases(body, ctx)
    prepass(body, ctx.body[1], ctx, tested)
    for nid, line in tested:
        facts["tested"].append((nid, rel, name, line))
    seen_sinks = set()
    is_ptr_fn = nodable(fd.result_type) and is_ptr(fd.result_type)
    # parameters: their value is the node P:callee:n at the function's entry
    for i, p in enumerate(fd.get_arguments()):
        if nodable(p.type):
            ctx.defs[decl_id(p)].append((ctx.body[0], [("node", "P:%s:%d" % (key, i), False, None, 0)], ctx.body))

    def feed(dst, rhs, pos, line):
        """The node `dst` takes the pointer expression `rhs`."""
        for t in terms(rhs, ctx, pos):
            add_term_edge(dst, t, rel, name, line)

    def add_term_edge(dst, t, rel_, fn_, line):
        if t[0] == "null":
            facts["seeds"].append((dst, "null", rel_, fn_, t[1] or line, t[2], None))
        elif t[0] == "ext":
            facts["seeds"].append((dst, "ext", rel_, fn_, t[2], t[3], t[1]))
        else:
            if t[1] != dst or t[2]:
                facts["edges"].append((t[1], dst, 1 if t[2] else 0))

    def in_block(parents):
        """The block extent a definition made here dominates: the nearest enclosing compound, unless a conditional construct lies between."""
        for p in reversed(parents):
            if p.kind == K.COMPOUND_STMT:
                return (p.extent.start.offset, p.extent.end.offset)
            if p.kind in (K.IF_STMT, K.WHILE_STMT, K.FOR_STMT, K.DO_STMT, K.SWITCH_STMT, K.CASE_STMT, K.DEFAULT_STMT, K.CONDITIONAL_OPERATOR) or \
                    (p.kind == K.BINARY_OPERATOR and binop(p) in ("LAnd", "LOr")):
                return None
        return None

    def mark_exempt(q):
        q = peel(q)
        while q is not None:
            if q.kind == K.MEMBER_REF_EXPR:
                ctx.exempt.add(q.hash)
                b = kids_expr(q)
                if not b or is_ptr(b[0].type):
                    return
                q = peel(b[0])
            elif q.kind == K.ARRAY_SUBSCRIPT_EXPR:
                ctx.exempt.add(q.hash)
                b = kids_expr(q)
                # the array operand reaches here as a decayed (pointer typed) implicit cast of the member: look at the member itself, so that
                # `&((T *)0)->arr[i]` (the offsetof idiom) does not count `->arr` as a read
                pb = peel(b[0]) if b else None
                if pb is None or is_ptr(pb.type):
                    return
                q = pb
            elif q.kind == K.UNARY_OPERATOR and uop(q) == "*":
                ctx.exempt.add(q.hash)
                return
            else:
                return

    def sink(c, base, what, kind="N-deref"):
        if c.hash in ctx.exempt:
            return
        pos = c.extent.start.offset
        ts = terms(base, ctx, pos)
        if not ts:
            return
        bk = pkey(base) or "".join(t.spelling for t in itertools.islice(base.get_tokens(), 24))
        sig = (kind, bk, tuple(sorted((t[0], t[1]) if t[0] != "node" else (t[0], t[1]) for t in ts)))
        if sig in seen_sinks:
            return
        seen_sinks.add(sig)
        facts["sinks"].append(dict(kind=kind, file=rel, fn=name, line=c.location.line, base=bk, what=what, terms=ts))

    def mark_refilled_stores(c):
        """`P = e; if (P == NULL) { P = d; }` as two statements in a row (P a member / global / subscript path): the stored `e` is replaced
        at once when it is NULL, so what P holds after the pair is `e` non-NULL or `d`. `d` is its own store (visited, fed); `e` feeds nothing."""
        ch = list(c.get_children())
        for st, nx in zip(ch, ch[1:]):
            if st.kind != K.BINARY_OPERATOR or binop(st) != "Assign" or nx.kind != K.IF_STMT:
                continue
            kk, ik = kids_expr(st), list(nx.get_children())
            if len(kk) != 2 or len(ik) < 2 or not nodable(kk[0].type) or has_call(kk[0]):
                continue
            n = classify(kk[0], ctx)
            nt = null_test(ik[0], ctx)
            if n and n[0] == "node" and nt is not None and nt[0] == "path" and nt[1] == pkey(kk[0]) and refill_assigns(ik[1], nt, ctx):
                ctx.skip_feed.add(st.hash)

    def visit(c, parents):
        k = c.kind
        if k == K.COMPOUND_STMT:
            mark_refilled_stores(c)
        if k == K.CALL_EXPR:
            r = direct_callee(c)
            args = kids_expr(c)[1:]
            if r is not None:
                ck = callee_key(r)
                calls.add(r.spelling)
                for j, a in enumerate(args):
                    if nodable(a.type):
                        for t in terms(a, ctx, a.extent.start.offset):
                            add_term_edge("P:%s:%d" % (ck, j), t, rel, name, c.location.line)
                    # `f(&p)`: the callee may store a pointer through its out-parameter
                    q = peel(a)
                    if q is not None and q.kind == K.UNARY_OPERATOR and uop(q) == "&":
                        kk = kids_expr(q)
                        n = classify(kk[0], ctx) if kk else None
                        if n and n[0] == "local":
                            ctx.defs[n[1]].append((c.extent.end.offset, [("node", "O:%s:%d" % (ck, j), False, None, c.location.line)], None))
                if r.spelling in LIB_SINKS and not r.is_definition():
                    for j in LIB_SINKS[r.spelling]:
                        if j < len(args) and is_ptr(args[j].type):
                            sink(c, args[j], "%s(arg %d)" % (r.spelling, j), "N-call")
        elif k == K.MEMBER_REF_EXPR:
            b = kids_expr(c)
            if len(b) == 1 and is_ptr(b[0].type) and c.hash not in ctx.exempt:
                sink(c, b[0], "->" + c.spelling)
        elif k == K.UNARY_OPERATOR:
            o = uop(c)
            kk = kids_expr(c)
            if o == "*" and kk and is_ptr(kk[0].type) and c.hash not in ctx.exempt:
                sink(c, kk[0], "*")
            elif o == "&" and kk:
                mark_exempt(kk[0])
        elif k == K.ARRAY_SUBSCRIPT_EXPR:
            b = kids_expr(c)
            if len(b) == 2 and is_ptr(b[0].type) and c.hash not in ctx.exempt:
                sink(c, b[0], "[]")
        elif k == K.CXX_UNARY_EXPR:
            return        # sizeof / alignof: nothing is evaluated
        elif k == K.BINARY_OPERATOR and binop(c) == "Assign":
            kk = kids_expr(c)
            if len(kk) == 2 and nodable(kk[0].type):
                n = classify(kk[0], ctx)
                pos = kk[1].extent.start.offset
                if n and n[0] == "local":
                    ctx.defs[n[1]].append((c.extent.end.offset, terms(kk[1], ctx, pos), in_block(parents)))
                elif n and n[0] == "node":
                    if c.hash not in ctx.skip_feed:
                        feed(n[1], kk[1], pos, c.location.line)
                else:
                    q = peel(kk[0])
                    if q is not None and q.kind == K.UNARY_OPERATOR and uop(q) == "*":
                        b = peel(kids_expr(q)[0]) if kids_expr(q) else None
                        pn = classify(b, ctx) if b is not None else None
                        if pn and pn[0] == "local" and pn[1] in param_ids:
                            feed("O:%s:%d" % (key, param_ids[pn[1]]), kk[1], pos, c.location.line)
        elif k == K.VAR_DECL:
            inits = [x for x in c.get_children() if x.kind not in (K.TYPE_REF, K.UNEXPOSED_ATTR)]
            t = canon(c.type)
            if local_var(c) and nodable(t) and inits and inits[-1].kind != K.INIT_LIST_EXPR:
                ctx.defs[decl_id(c)].append((c.extent.end.offset, terms(inits[-1], ctx, inits[-1].extent.start.offset), in_block(parents)))
            elif inits and t.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY) and nodable(t.element_type) and inits[-1].kind == K.INIT_LIST_EXPR:
                n = classify_decl(c)
                if n:
                    for e in inits[-1].get_children():
                        if is_ptr(e.type):
                            feed(n, e, e.extent.start.offset, c.location.line)
        elif k == K.RETURN_STMT:
            kk = kids_expr(c)
            if kk and nodable(fd.result_type):
                for t in terms(kk[0], ctx, kk[0].extent.start.offset):
                    add_term_edge("R:" + key, t, rel, name, c.location.line)
        for x in c.get_children():
            visit(x, parents + [c])

    def classify_decl(c):
        if local_var(c):
            return "A:%s:%s:%s" % (rel, name, c.spelling)
        if c.storage_class.name == "STATIC":
            return "G:%s:%s" % (rel, c.spelling)
        return "G:%s" % c.spelling

    param_ids = {decl_id(p): i for i, p in enumerate(fd.get_arguments()) if is_ptr(p.type) and is_ptr(canon(p.type).get_pointee())}
    visit(body, [])
    facts["fns"].append((rel, name, key, sorted(calls), ctx.nguard, is_ptr_fn, bool(list(fd.get_arguments()))))
    ctx.regions.clear()


def host_only_lines(path):
    """The line numbers of a file that lie in an `#ifndef __MWERKS__` / `#if !defined(__MWERKS__)` arm (and its #else of `#ifdef __MWERKS__`)."""
    try:
        text = Path(path).read_text(errors="replace").split("\n")
    except OSError:
        return set()
    out, stack = set(), []         # stack of (is_host_arm)
    for n, line in enumerate(text, 1):
        s = line.strip()
        if s.startswith("#"):
            d = s[1:].strip()
            if d.startswith("ifndef") and "__MWERKS__" in d:
                stack.append(True)
            elif d.startswith("ifdef") and "__MWERKS__" in d:
                stack.append(False)
            elif d.startswith("if") and "__MWERKS__" in d:
                stack.append("!" in d.split("__MWERKS__")[0] or "ifndef" in d)
            elif d.startswith("if"):
                stack.append(stack[-1] if stack else False)
            elif d.startswith("else") and stack:
                stack[-1] = not stack[-1]
            elif d.startswith("endif") and stack:
                stack.pop()
            continue
        if stack and stack[-1]:
            out.add(n)
    return out


def unit_linemap(unit_path, rel):
    """{line of a generated fragment unit: line of the `*_regional.c` it was cut from} (tools/portable/regunits.py: the unit is the prologue
    and the blocks of the fragment's symbols, copied line by line, so every line of a segment keeps its place inside it). None when the unit
    is not one of those, or a segment of it cannot be found in the unit: the rows then keep the unit's own lines, as before."""
    ru = C._regunits()
    hit = ru._names().get(Path(unit_path).name)
    if hit is None:
        return None
    tu, symbols = hit
    try:
        reg = (C.ROOT / "src" / tu).read_text().splitlines()
        unit = Path(unit_path).read_text().splitlines()
    except OSError:
        return None
    tf = ru.tufile
    prologue, blocks, cur, body, bstart = [], {}, None, [], 0
    for n, ln in enumerate(reg, 1):
        m = tf.BEGIN_RE.match(ln)
        if m and cur is None:
            cur, body, bstart = m.group("name"), [], n + 1
            continue
        m = tf.END_RE.match(ln)
        if m and cur is not None and m.group("name") == cur:
            blocks[cur] = (bstart, body)
            cur = None
            continue
        if cur is not None:
            body.append(ln)
        elif not blocks:
            prologue.append(ln)

    def trim(first, lines):
        """tufile.parse strips the empty lines at both ends of a prologue / body"""
        a, b = 0, len(lines)
        while a < b and lines[a] == "":
            a += 1
        while b > a and lines[b - 1] == "":
            b -= 1
        return first + a, lines[a:b]
    segs = [(False,) + trim(1, prologue)] + [(True,) + trim(*blocks[x]) for x in symbols if x in blocks]
    if len(segs) != len(symbols) + 1:
        return None
    lm, ptr = {}, 0
    for needed, first, lines in segs:
        if not lines:
            continue
        i = next((j for j in range(ptr, len(unit) - len(lines) + 1) if unit[j] == lines[0] and unit[j:j + len(lines)] == lines), None)
        if i is None:
            if needed:
                return None
            continue
        for t in range(len(lines)):
            lm[i + t + 1] = first + t
        ptr = i + len(lines)
    return lm


def remap_unit_lines(r):
    """The facts of a fragment unit name the `*_regional.c` (C.rel) at the unit's lines; main() moves every line of that file to its own place in
    the regional file (done after the scan, not in it: a cached scan stays valid when a block above moves). The host-only lines follow."""
    u = r.get("unit")
    lm = unit_linemap(*u) if u else None
    if not lm:
        return
    rel = u[1]

    def mv(n):
        return lm.get(n, n)
    for sd in r["sinks"]:
        if sd["file"] != rel:
            continue          # a function of a header scanned through the unit: its lines are the header's own
        sd["line"] = mv(sd["line"])
        ts = []
        for t in sd["terms"]:
            if t[0] == "null":
                t = (t[0], mv(t[1])) + tuple(t[2:])
            elif t[0] == "ext":
                t = t[:2] + (mv(t[2]),) + tuple(t[3:])
            ts.append(t)
        sd["terms"] = ts
    r["seeds"] = [(dst, kind, f, fn, mv(line) if f == rel else line, derived, extra) for dst, kind, f, fn, line, derived, extra in r["seeds"]]
    r["tested"] = [(nid, f, fn, mv(line) if f == rel else line) for nid, f, fn, line in r["tested"]]
    if rel in r["hostlines"]:
        r["hostlines"][rel] = sorted({lm[n] for n in r["hostlines"][rel] if n in lm})


def file_scan(tu, path):
    facts = {"seeds": [], "edges": [], "sinks": [], "fns": [], "tested": [], "members": [], "hostlines": {}}
    me = C.rel(path)
    if me is None:
        return facts
    if "/regfrag/" in str(path).replace("\\", "/"):
        facts["unit"] = (str(path), me)
    seen_files = {}
    for k in tu.cursor.get_children():
        loc = k.location
        if loc.file is None:
            continue
        r = C.rel(loc.file.name)
        if r is None or r.startswith("build/"):
            continue
        if k.kind == K.FUNCTION_DECL and k.is_definition():
            if r not in seen_files:
                seen_files[r] = host_only_lines(loc.file.name)
            facts["hostlines"][r] = sorted(seen_files[r])
            analyse(k, r, facts)
        elif k.kind == K.VAR_DECL and canon(k.type).kind != TK.CONSTANTARRAY:
            pass
        elif k.kind == K.VAR_DECL:
            t = canon(k.type)
            ctx = Ctx(r, "", "")
            inits = [x for x in k.get_children() if x.kind == K.INIT_LIST_EXPR]
            if nodable(t.element_type) and inits:
                nid = ("G:%s:%s" % (r, k.spelling)) if k.storage_class.name == "STATIC" else "G:%s" % k.spelling
                for e in inits[0].get_children():
                    if is_ptr(e.type):
                        for tm in terms(e, ctx, 0):
                            if tm[0] == "null":
                                facts["seeds"].append((nid, "null", r, "", tm[1], False, None))
                            elif tm[0] == "node":
                                facts["edges"].append((tm[1], nid, 0))
        elif k.kind in (K.STRUCT_DECL, K.UNION_DECL):
            for f in k.get_children():
                if f.kind == K.FIELD_DECL and is_ptr(f.type):
                    m = UNK.match(f.spelling)
                    if m and int(m.group(1), 16) >= LINK_MIN:
                        facts["members"].append(("M:%s.%s" % (record_name(f, r), f.spelling), f.spelling))
    return facts


def load_triage(path):
    if not path or not Path(path).exists():
        return []
    out = json.loads(Path(path).read_text())
    for e in out:
        if not e.get("why"):
            sys.exit(f"{path}: an entry without `why`: {e}")
        if not any(k in e for k in ("file", "fn", "src", "path")):
            sys.exit(f"{path}: an entry that names no file, function, path or source: {e}")
    return out


PRIO = {"alloc": 0, "null": 1, "ext": 2, "tested": 3}
SRC_RE = re.compile(r"^(?P<what>.*?) at (?P<sf>\S+?):(?P<sfn>[^:\s]+):(?P<line>\d+)(?P<rest>.*)$")
GROUP_MIN = 5       # --group: a source that feeds at least this many rows gets a nullres_triage.json entry stub


def _auditall():
    """auditall as a module, loaded by name when --group --baseline asks for it: an import statement would make the whole audit table part of
    this audit's cache fingerprint (a report mode must not re-run the audit when auditall changes)."""
    import importlib
    return importlib.import_module("auditall")


def baseline_keys(path):
    """{auditall key: verdict} of the nullres rows of `path` (state/portable/audit_baseline.json), in the canonical form of the current KEY_RULES.
    The keys come from auditall's own adapter and key function (the origin of the NULL is dropped, a layout number of the path becomes N), never
    from a copy of its formula."""
    auditall = _auditall()
    keys = json.loads(Path(path).read_text())["keys"]
    canon = auditall.canon_baseline(keys, {})[0]
    return {k: v.get("verdict") for k, v in canon.items() if k.startswith("nullres|")}


def row_key(r):
    auditall = _auditall()
    return auditall.key_of("nullres", auditall.ad_nullres([r])[0])


def group_report(rows, baseline=None):
    """--group: the rows nobody cleared (high, med, low), grouped by NULL source (the unit of a nullres_triage.json `src` entry: `file:fn:`)
    and by dereferencing function, with the counts and what the rows of a group share, so that one proof can clear a group. Read-only: no
    key and no rank changes."""
    todo = [r for r in rows if r["rank"] in ("high", "med", "low")]
    scope = "not cleared by nullres_triage.json"
    if baseline:
        known = baseline_keys(baseline)
        keyed = [(r, row_key(r)) for r in rows]
        todo = [r for r, k in keyed if r["rank"] in ("high", "med", "low") and (known.get(k) in ("untriaged", "unproven") or k not in known)]
        in_run = {k for _, k in keyed}
        untri = {k for k, v in known.items() if v in ("untriaged", "unproven")}
        scope = "untriaged/unproven in %s or new (baseline: %d such keys, %d still a row of this run, %d absent from it: fixed since, or a run " \
                "without --regional; %d row(s) not in the baseline)" % (baseline, len(untri), len(untri & in_run), len(untri - in_run),
                                                                          sum(1 for r, k in keyed if k not in known and r["rank"] in ("high", "med", "low")))
    by_src, by_fn = defaultdict(list), defaultdict(list)
    for r in todo:
        m = SRC_RE.match(r["src"])
        sk = "%s:%s" % (m.group("sf"), m.group("sfn")) if m else r["src"]
        by_src[sk].append((r, m))
        by_fn[(r["file"], r["fn"])].append((r, m))

    def counts(items, f, n=4):
        c = defaultdict(int)
        for it in items:
            c[f(it)] += 1
        return ", ".join("%s x%d" % (k, v) for k, v in sorted(c.items(), key=lambda kv: (-kv[1], kv[0]))[:n])

    def sink(r):
        return r["what"].split(" -> ", 1)[-1]

    def hint(items):
        """what every row of the group shares: origin kind, ranks, how the NULL travels, how it is used"""
        rs = [r for r, _ in items]
        out = []
        kinds = {r["vkind"] for r in rs}
        out.append("origin " + "/".join(sorted(kinds)))
        out.append("rank " + "/".join(sorted({r["rank"] for r in rs})))
        for label, pred in (("host-only arm", lambda r, m: m and "(host-only arm)" in m.group("rest")),
                            ("derived NULL+offset", lambda r, m: m and "derived" in m.group("rest")),
                            ("through member/global/array", lambda r, m: r["hop"]),
                            ("through a link of records", lambda r, m: m and "link of members" in m.group("rest")),
                            ("library call sink", lambda r, m: r["cls"] == "N-call")):
            n = sum(1 for r, m in items if pred(r, m))
            if n:
                out.append(label + (" (all)" if n == len(items) else " (%d of %d)" % (n, len(items))))
        lines = {m.group("line") for _, m in items if m}
        if len(lines) > 1:
            out.append("%d source lines" % len(lines))
        return "; ".join(out)

    print("== NULL sources of the %d high/med/low row(s) %s, by number of rows ==" % (len(todo), scope))
    for sk, items in sorted(by_src.items(), key=lambda kv: (-len(kv[1]), kv[0])):
        fns = {(r["file"], r["fn"]) for r, _ in items}
        files = {r["file"] for r, _ in items}
        m = next((m for _, m in items if m), None)
        print("%4d  %s  [%s]  %d deref function(s) in %d file(s)" % (len(items), sk, m.group("what") if m else "?", len(fns), len(files)))
        print("        %s" % hint(items))
        print("        sinks: %s" % counts(items, lambda it: sink(it[0])))
        print("        derefs: %s" % counts(items, lambda it: "%s:%s" % (it[0]["file"].rsplit("/", 1)[-1], it[0]["fn"])))
        if len(items) >= GROUP_MIN:
            print('        triage stub: {"src": "%s:", "why": "<one proof for the %d rows>"}' % (sk, len(items)))
    print()
    print("== dereferencing functions (%d), by number of rows ==" % len(by_fn))
    for (f, fn), items in sorted(by_fn.items(), key=lambda kv: (-len(kv[1]), kv[0])):
        if len(items) < 2:
            continue
        print("%4d  %s %s  from %d source(s): %s" % (len(items), f, fn, len({sk for sk, v in by_src.items() for it in v if it[0]["fn"] == fn and it[0]["file"] == f}),
                                                    counts(items, lambda it: ("%s:%s" % (it[1].group("sf").rsplit("/", 1)[-1], it[1].group("sfn"))) if it[1] else "?", 3)))
        print("        %s" % hint(items))
    one = sum(1 for items in by_fn.values() if len(items) < 2)
    print("(%d function(s) with a single row not listed)" % one)


def main():
    argv = sys.argv[1:]
    pos = _only.positional(sys.argv)
    only = _only.value(argv)      # the report only: a NULL reaches a sink through callers and callees of other files
    files = [str(C.ROOT / f) for f in C.source_files(_only.read_all(argv))]
    if pos:
        known = [f for f in files if any(f.endswith(p) for p in pos)]
        files = known + [str((C.ROOT / p).resolve()) for p in pos if not any(f.endswith(p) for f in known)]
    if opt("--from-raw"):
        results = pickle.loads(Path(opt("--from-raw")).read_bytes())
    else:
        results = list(C.scan(files, file_scan, label="files", cache=True))
        if opt("--raw"):
            Path(opt("--raw")).write_bytes(pickle.dumps(results))
    seeds, edges, sinks, fnrows, members, hostlines, tested = [], [], [], {}, defaultdict(set), {}, defaultdict(list)
    nguard = 0
    for r in results:
        remap_unit_lines(r)
        seeds.extend(r["seeds"])
        edges.extend(r["edges"])
        sinks.extend(r["sinks"])
        for f, fn, key, calls, ng, isptr, hasparams in r["fns"]:
            fnrows[key] = (f, fn, set(calls), isptr, hasparams)
            nguard += ng
        for nid, nm in r["members"]:
            members[nm].add(nid)
        for f, v in r["hostlines"].items():
            hostlines.setdefault(f, set()).update(v)        # a regional file is read through several units: their host-only lines add up
        for nid, f, fn, line in r["tested"]:
            tested[nid].append((f, fn, line))
    # the allocator family: the roots, then every pointer function that calls one of them
    alloc = set(ALLOC_ROOTS)
    changed = True
    while changed:
        changed = False
        for key, (f, fn, calls, isptr, hasparams) in fnrows.items():
            if fn not in alloc and key not in alloc and isptr and calls & alloc:
                alloc.add(fn)
                alloc.add(key)
                changed = True
    # view links: `unk_XXXX` pointer members of different records with one name (retail offsets)
    links = []
    for nm, ids in members.items():
        if 2 <= len(ids) <= LINK_MAX:
            ids = sorted(ids)
            for a in ids:
                for b in ids:
                    if a != b:
                        links.append((a, b, 2))
    edges = list(set(edges)) + links
    succ = defaultdict(list)
    for a, b, fl in edges:
        succ[a].append((b, fl))
    # seeds with their kind: a null returned by an allocator is `alloc`, one on a host-only line is `hostguard`
    seed_nodes = defaultdict(list)
    for dst, kind, f, fn, line, derived, extra in seeds:
        k2 = kind
        if kind == "null" and dst.startswith("R:") and (dst[2:] in alloc or fn in alloc):
            k2 = "alloc"
        host = line in hostlines.get(f, ())
        seed_nodes[dst].append((k2, f, fn, line, host, extra))
    tested_names = {n.rsplit(".", 1)[-1] for n in tested if n.startswith("M:")}
    tseeds = []
    for nid, where in tested.items():
        if nid.startswith(("M:", "G:", "R:")) and nid not in seed_nodes:
            tseeds.append((nid, where[0]))
    # value sets: one reason per node and kind (a lookup's miss is not hidden by an allocator failure that reaches the same node), each a breadth-first walk
    vals = {}                   # kind -> node -> (seed info, parent node, flags)
    for prio in ("alloc", "null", "ext", "tested"):
        q = deque()
        vp = vals[prio] = {}
        if prio == "tested":
            for nid, (f, fn, line) in sorted(tseeds):
                vp[nid] = ((f, fn, line, False, None), None, 0)
                q.append(nid)
        else:
            for nid in sorted(seed_nodes):
                best = [s for s in seed_nodes[nid] if s[0] == prio]
                if best:
                    s = sorted(best, key=lambda x: (x[4], x[1], x[3]))[0]
                    vp[nid] = ((s[1], s[2], s[3], s[4], s[5]), None, 0)
                    q.append(nid)
        while q:
            n = q.popleft()
            info, _, fl = vp[n]
            for m, e in succ.get(n, ()):
                if m not in vp:
                    vp[m] = (info, n, fl | e)
                    q.append(m)

    def chain(kind, n):
        out = []
        vp = vals[kind]
        while n is not None and len(out) < 12:
            out.append(n)
            n = vp[n][1]
        return out[::-1]
    allvals = {n for vp in vals.values() for n in vp}
    if "--set" in argv:
        res = sorted(n for n in allvals if n.startswith("R:") and any(n in vals[k] for k in ("alloc", "null", "ext")))
        for n in res:
            print(n[2:], "/".join(k for k in ("alloc", "null", "ext") if n in vals[k]))
        print("%d pointer-returning function(s) that can return NULL (%d allocator-family functions, %d R: nodes in all)" % (
            len(res), len([a for a in alloc if a in fnrows]), sum(1 for n in allvals if n.startswith("R:"))))
        return 0
    triage = [] if "--no-triage" in argv else load_triage(opt("--triage", str(TRIAGE)))
    rk = {"high": 0, "med": 1, "low": 2, "info": 3, "guarded": 4, "triaged": 5}
    rows, seen = [], {}

    def triage_why(s, src):
        return next((t["why"] for t in triage if t.get("file", s["file"]) == s["file"] and t.get("fn", s["fn"]) == s["fn"]
                     and t.get("class", s["kind"]) == s["kind"] and t.get("path", s["base"]) == s["base"]
                     and (not t.get("src") or t["src"] in src)), None)

    def judge(kind, info, ch, derived, flags, s):
        """(rank, why or None, text of the origin) of one reason a sink's base may be NULL."""
        sf, sfn, sline, host, extra = info
        hop = any(x.startswith(("M:", "G:", "A:")) for x in ch)
        viewed = bool(flags & 2)
        lookup = False
        root = ch[0] if ch else None
        if root and root.startswith("R:") and kind == "null":
            fr = fnrows.get(root[2:])
            lookup = bool(fr and fr[4])
        if viewed:
            # a link of members of different records: med when some function tests a member of that name for NULL (the designed-NULL evidence of M-150)
            rank = "med" if any(x.startswith("M:") and x.rsplit(".", 1)[-1] in tested_names for x in ch) and not derived else "low"
        elif kind == "tested":
            rank = "low"
        elif kind == "alloc":
            # one allocation that fails and leaves a global or a member NULL is one cause with a row per reader: low
            rank = "low" if hop else "high"
        elif kind == "ext" or lookup:
            rank = "med" if hop else "high"
        else:
            rank = "low" if (hop or derived) else "med"
        if derived and rank == "high":
            rank = "med"
        why = None
        if kind == "alloc" and sfn == "fn_1_4630":
            rank, why = "info", "fatal: fn_1_4630 panics on the host (fzgx_alloc_failed fatal=1) before it returns NULL"
        if kind == "alloc" and rank == "high":
            for t in s["terms"]:
                if t[0] == "node" and t[1].startswith("R:") and t[3]:
                    si = SIZE_ARG.get(t[1][2:], 1)
                    if si < len(t[3]) and t[3][si] is not None and 0 <= t[3][si] < 0x400:
                        rank = "med"      # a small constant size: the heap has to be full for it to fail
        if lookup and rank == "high" and ch:
            # a lookup whose every argument is a literal at the call the sink reads: the id is not data-dependent there
            for t in s["terms"]:
                if t[0] == "node" and t[1] == ch[-1] and t[3] and all(v is not None for v in t[3]):
                    rank = "med"
        what = {"alloc": "allocation failure", "null": "NULL", "ext": "library NULL (%s)" % extra, "tested": "a NULL some function tests for"}[kind]
        if lookup:
            what = "lookup miss"
        src = "%s at %s:%s:%d%s%s%s" % (what, sf, sfn or "(data)", sline, " (host-only arm)" if host else "", ", derived (NULL + offset)" if derived else "",
                                        ", through a link of members of different records" if viewed else "")
        return rank, why, src, hop, what

    for s in sinks:
        best = None
        for t in s["terms"]:
            cands = []
            if t[0] == "null":
                cands.append(("null", (s["file"], s["fn"], t[1], t[1] in hostlines.get(s["file"], ()), "literal"), [], t[2], 0))
            elif t[0] == "ext":
                cands.append(("ext", (s["file"], s["fn"], t[2], False, t[1]), [], t[3], 0))
            else:
                for kind in ("alloc", "null", "ext", "tested"):
                    v = vals[kind].get(t[1])
                    if v is not None:
                        cands.append((kind, v[0], chain(kind, t[1]), t[2], v[2]))
            for kind, info, ch, derived, flags in cands:
                rank, why, src, hop, what = judge(kind, info, ch, derived, flags, s)
                # a triaged origin never hides another one that reaches the same sink: the untriaged candidates compete first
                tri = why is None and rank != "info" and triage_why(s, src) is not None
                if best is None or (tri, rk[rank], PRIO[kind]) < (best[7], rk[best[0]], PRIO[best[5]]):
                    best = (rank, why, src, hop, ch, kind, what, tri)
        if best is None:
            continue
        rank, why, src, hop, ch, kind, what, tri = best
        key = (s["file"], s["fn"], s["kind"], s["base"])
        row = seen.get(key)
        ev = dict(src=src, path=ch, hop=hop, vkind=kind)
        if row is not None:
            if row["rank"] == "triaged":
                if not tri:
                    row.update(rank=rank, was=rank, why=why, **ev)      # an origin nobody cleared: the triaged one must not hide it
            elif not tri and rk[rank] < rk[row["was"]]:
                row.update(rank=rank, was=rank, **ev)
            continue
        if why is None:
            why = triage_why(s, src)
        row = dict(rank=("triaged" if why and rank != "info" else rank), was=rank, cls=s["kind"], file=s["file"], line=s["line"], fn=s["fn"],
                   base=s["base"], what=what + " -> " + s["what"], why=why, **ev)
        seen[key] = row
        rows.append(row)
    rows.sort(key=lambda r: (rk[r["rank"]], r["file"], r["line"], r["fn"]))
    if only:
        rows = [r for r in rows if _only.keep(only, r["file"], r["fn"])]
    show = [r for r in rows if r["rank"] in ("high", "med") or "--all" in argv]
    if "--group" in argv:
        group_report(rows, opt("--baseline"))
        show = []
    for r in show:
        print("[%s] %s %s:%d %s: `%s` (%s) <- %s%s%s" % (
            r["rank"].upper(), r["cls"], r["file"], r["line"], r["fn"], r["base"], r["what"], r["src"],
            (" via member/global/array" if r["hop"] else ""), "\n    why: " + r["why"] if r["why"] else ""))
    cnt = {k: sum(1 for r in rows if r["rank"] == k) for k in rk}
    nopen = cnt["high"] + cnt["med"]
    print("%d row(s): %d high, %d med, %d low, %d info, %d triaged; %d sink(s), %d seed(s), %d node(s) with a value, %d nullable result(s), "
          "%d guarded leaf(s)" % (len(rows), cnt["high"], cnt["med"], cnt["low"], cnt["info"], cnt["triaged"], len(sinks), len(seeds), len(allvals),
                                  sum(1 for n in allvals if n.startswith("R:") and any(n in vals[k] for k in ("alloc", "null", "ext"))), nguard))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(rows, indent=1))
    return 1 if "--check" in argv and nopen else 0


if __name__ == "__main__":
    sys.exit(main())
