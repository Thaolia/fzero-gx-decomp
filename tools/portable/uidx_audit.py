#!/usr/bin/env python3
"""An unsigned 32-bit index that receives a negative value (the M-155 class 53, r770).

M-155 (car.c): `fn_1_862A8(u32 arg0, ...)` does `&lbl_1_bss_6D838[arg0]` and `fn_1_11ABC` passes `camera->unk_6`, a signed field that camera
mode 5 sets to -1 on purpose. On PowerPC `table + (u32)-1 * size` wraps in 32 bits and lands just before the table (retail reads it and goes
on); on LP64 the argument zero-extends to 0xffffffff and the address lands 4 GiB * size away. Nothing else audits the SIGN of a value that
becomes an index: idxunder_audit looks for `E - K` underflow, idxext_audit for small positive literals past a table, `numconv_audit` for
conversions of floats and 64-bit values.

What matters is where the value meets the pointer: the integer operand of `T[e]`, `p + e`, `p - e`, `p += e` whose type is a 32-bit
UNSIGNED integer (unsigned int, u32, an enum without negative enumerators: GCC and clang give it `unsigned int`; MWCC gives it a signed int).
`u8`/`u16` operands are promoted to `int` (255 / 65535 on both targets), `unsigned long` / `uptr` and `long` are 64 bits on the host and wrap
modulo 2^64 as PowerPC wraps modulo 2^32, an `int` index is sign-extended on both: none of them can show the class. (The audit keeps every
stride, 1 included: `((u8 *)base)[off]` with `off` u32 = -1 is as wrong as a table of 0x640-byte records.)

A flow-insensitive, name-based dataflow (libclang, host parse), nodes as in idxext_audit (a global `G:name`, an automatic or a parameter
`L:file:fn:name`, the n-th parameter of a function `P:callee:n`, the result of a function `R:callee`, a member `M:Record.field`, an array
variable stands for its elements):
  sources  a value that converts INTO a 32-bit unsigned node (assignment, initialiser, call argument -> parameter, return) and can be negative:
           lit  a constant with the sign bit set (`-1`, `0xFFFFFFFF`, a negative enumerator)
           sig  a signed-typed expression (s8/s16/s32/long, a signed field, array element, call result, `a - b`) that is not provably
                non-negative: a local whose every write is a non-negative constant / unsigned value / `++` / `+=` of such is non-negative
  edges    `a = b`, `T a = b`, `a[k] = b`, argument -> parameter, `return b` between nodes of an unsigned 32-bit (or wider integer, which keeps
           the zero-extended value) type, through casts, parentheses, `?:`, comma and `* <<` by a constant; a node that its own function
           compares with `< > <= >=` (not the tautology `u < 0`, `u >= 0`), `== -1` or switches on absorbs what reaches it (guarded)
  sinks    pointer arithmetic / subscript whose index expression has a 32-bit unsigned type (or 64-bit built from one), the unsigned node it reads
           (`direct`: the node alone or scaled by `* <<`; `arith`: inside `+ - | ^`, where `x + 1` of -1 is 0), and a signed expression CAST to
           u32 right in the index (`tbl[(u32)i]`)
Ranks (the unit is one index node of one function):
  high      a negative evidence (lit or sig, `ev` in --json) reaches a `direct` sink node through parameters, locals and returns only
  med       the same through a member or a global (a name-based carrier shared by every instance), or into an `arith` sink
  guarded   the sink's function compares the node (or a local it was copied from): listed with --all
  triaged   a row of tools/portable/uidx_triage.json ([{file, fn?, table?, node?, why}], `why` mandatory; `file` may be a glob for the copies of one
            PAL/JP fragment, `fn` a list of names), or (r820, `twin_inherit`) a row of a PAL/JP fragment whose USA twin or sibling fragment is closed so, with
            the same producer of the value and the same function text
  unknown   a `direct` u32 sink whose node no negative value reaches in the tree (callers by function pointer, nobody): the last number of the
            summary line, not a row (3350 on HEAD)
Keys: `U-idx|file|function|`table[node]` stride S`.

  python3 tools/portable/uidx_audit.py [FILE.c ...] [--only SUBSTR] [--jobs N] [--rev REV] [--all] [--check] [--json OUT]
        [--triage F | --no-triage] [--no-scan-cache] [--regional]
  --only    the rows of the files that match; the scan is the whole tree (r790: a negative value reaches an index from callers in other files)
  --all     also the guarded and triaged rows
  --check   exit status 1 when an untriaged high/med row is shown (default 0: the rows are a report)
Validated: `--rev b0bbc69a~1 --only car.c` (the tree before M-155's host CAR_SLOT) reports `fn_1_862A8` and its siblings, fed by the signed
`camera->unk_6`; HEAD reports none (the sinks index through `(s32)`).
Not seen: a value forwarded through a call whose callee the tree does not define (a callback), a value stored through a pointer, a table of
u32 initialised with -1 in a data unit, a negative value that arrives through arithmetic (`a - b` of unsigned operands is idxunder_audit's).
Flow-insensitive, in both directions: a u32 parameter or local that its function compares (`< > <= >=`, `== -1`, a switch) absorbs the unsigned
states that reach it and a sink whose function tests the node is `guarded`, whichever side of the test the use is on (fn_1_426C tests
`arg0 < 32` to return for small ids: -1 passes; its callers test `!= -1`); a signed local is non-negative when every write to it is. `sig` rows
have no value evidence, only the signed type: the tool also reports whether the signed source is tested against 0 / -1 anywhere (`sentinel`).
"""
import ctypes
import fnmatch
import json
import os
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
    if not rev or os.environ.get("UIDX_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="uidx_rev_")).resolve()
    subprocess.run("git archive %s include src config | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=live)
    (tmp / "build/GFZE01").mkdir(parents=True)
    (tmp / "build/GFZE01/include").symlink_to(live / "build/GFZE01/include")
    args = []
    for i, a in enumerate(sys.argv[1:], 1):
        if a == "--rev" or sys.argv[i - 1] == "--rev":
            continue
        if sys.argv[i - 1] in ("--json", "--triage"):
            a = str((live / a).resolve())
        args.append(a)
    env = dict(os.environ, UIDX_REV_CHILD="1", FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args:
        args += ["--triage", str(HERE / "uidx_triage.json")]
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
from _twin import twin_inherit  # noqa: E402  (a PAL/JP fragment takes the closed row of its twin, r820)

TK = ci.TypeKind
sys.setrecursionlimit(20000)
TRIAGE = HERE / "uidx_triage.json"
REL_OPS = {"LT", "GT", "LE", "GE"}
EQ_OPS = {"EQ", "NE"}
SCALE_OPS = {"Mul", "Shl"}
ARITH_OPS = {"Add", "Sub", "Or", "Xor"}
STOP_OPS = {"And", "Shr", "Rem", "Div", "LT", "GT", "LE", "GE", "EQ", "NE", "LAnd", "LOr"}
CARRIERS = ("G:", "M:")
INT32 = 2 ** 31
NONNEG_CALLS = {"__cntlzw", "strlen", "abs"}


def canon(t):
    return t.get_canonical()


def cls(t):
    """u32 (unsigned int), u64 (unsigned long on the host), s32 (signed up to 32 bits), s64 (long), small (u8, u16, bool), x (not an integer)."""
    t = canon(t)
    k = t.kind
    if k == TK.ENUM:
        try:
            return cls(t.get_declaration().enum_type)
        except Exception:
            return "x"
    if k == TK.UINT:
        return "u32"
    if k in (TK.ULONG, TK.ULONGLONG):
        return "u64" if t.get_size() == 8 else "u32"
    if k in (TK.UCHAR, TK.CHAR_U, TK.USHORT, TK.BOOL):
        return "small"
    if k in (TK.INT, TK.SHORT, TK.SCHAR, TK.CHAR_S):
        return "s32"
    if k in (TK.LONG, TK.LONGLONG):
        return "s32" if t.get_size() <= 4 else "s64"
    return "x"


_lib = ci.conf.lib
_lib.clang_Cursor_Evaluate.argtypes = [ci.Cursor]
_lib.clang_Cursor_Evaluate.restype = ctypes.c_void_p
_lib.clang_EvalResult_getKind.argtypes = [ctypes.c_void_p]
_lib.clang_EvalResult_getKind.restype = ctypes.c_int
_lib.clang_EvalResult_getAsLongLong.argtypes = [ctypes.c_void_p]
_lib.clang_EvalResult_getAsLongLong.restype = ctypes.c_longlong
_lib.clang_EvalResult_dispose.argtypes = [ctypes.c_void_p]
CXEval_Int = 1


def fold(c):
    """The integer value of a constant expression (clang's own evaluator), else None."""
    if c.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR, K.CALL_EXPR):
        if c.kind != K.DECL_REF_EXPR or c.referenced is None or c.referenced.kind != K.ENUM_CONSTANT_DECL:
            return None
    r = _lib.clang_Cursor_Evaluate(c)
    if not r:
        return None
    try:
        return int(_lib.clang_EvalResult_getAsLongLong(r)) if _lib.clang_EvalResult_getKind(r) == CXEval_Int else None
    finally:
        _lib.clang_EvalResult_dispose(r)


def negbit(v):
    """A constant whose 32-bit pattern has the sign bit set: -1, -2, 0xFFFFFFFF."""
    return v < 0 or INT32 <= v < 2 * INT32


def binop(c):
    try:
        return c.binary_operator.name
    except Exception:
        return None


def unop(c):
    """The first token of a unary operator (`-`, `~`, `!`, `*`, `&`, `+`, `++`, `--`); a postfix `p++` is told by its last token."""
    try:
        toks = [t.spelling for t in c.get_tokens()]
    except Exception:
        return None
    if not toks:
        return None
    if toks[0] in ("++", "--"):
        return toks[0]
    if toks[-1] in ("++", "--"):
        return "post" + toks[-1]
    return toks[0]


def kids_expr(c):
    return [k for k in c.get_children() if k.kind != K.TYPE_REF]


def peel(c):
    """Parentheses and implicit/explicit casts down to the meaningful operand; the list of the casts' type classes is the chain."""
    chain = []
    while c is not None and c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
        kids = kids_expr(c)
        if len(kids) != 1:
            break
        chain.append(cls(c.type))
        c = kids[0]
    return c, chain


def decl_key(r):
    return (r.spelling, r.location.line, r.location.column)


class Ctx:
    def __init__(self, rel, fn):
        self.rel, self.fn = rel, fn
        self.writes = defaultdict(list)       # decl key -> [(op, rhs cursor)]
        self.nn_memo = {}
        self.cmps = set()                     # nodes this function tests (bound / sign tests)


def local_var(r):
    return (r is not None and r.kind == K.VAR_DECL and r.storage_class.name != "STATIC" and r.semantic_parent is not None
            and r.semantic_parent.kind in (K.FUNCTION_DECL, K.COMPOUND_STMT))


def record_name(f, rel):
    p = f.semantic_parent
    nm = (p.spelling or p.type.spelling) if p is not None else ""
    if not nm or "unnamed" in nm or "anonymous" in nm:
        nm = "anon@%s:%d" % (rel, p.location.line if p is not None else 0)
    return nm


def node_of(c, ctx):
    """(node id, class, short name) of a (peeled) value leaf, or None. An array variable stands for its elements."""
    if c is None:
        return None
    k = c.kind
    if k == K.DECL_REF_EXPR:
        r = c.referenced
        if r is None or r.kind not in (K.VAR_DECL, K.PARM_DECL):
            return None
        cl = cls(c.type)
        if cl == "x":
            return None
        if r.kind == K.PARM_DECL or local_var(r):
            return "L:%s:%s:%s" % (ctx.rel, ctx.fn, c.spelling), cl, c.spelling
        if r.storage_class.name == "STATIC":
            return "G:%s:%s" % (ctx.rel, c.spelling), cl, c.spelling
        return "G:%s" % c.spelling, cl, c.spelling
    if k == K.MEMBER_REF_EXPR:
        r = c.referenced
        cl = cls(c.type)
        if r is None or r.kind != K.FIELD_DECL or cl == "x":
            return None
        nm = "%s.%s" % (record_name(r, ctx.rel), c.spelling)
        return "M:" + nm, cl, c.spelling
    if k == K.ARRAY_SUBSCRIPT_EXPR:
        kids = kids_expr(c)
        cl = cls(c.type)
        if len(kids) != 2 or cl == "x":
            return None
        b, _ = peel(kids[0])
        if b is None or b.kind not in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR):
            return None
        if canon(b.type).kind not in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            return None
        n = node_of(b, ctx)
        return (n[0], cl, n[2] + "[]") if n else None
    if k == K.CALL_EXPR:
        kids = kids_expr(c)
        ce, _ = peel(kids[0]) if kids else (None, [])
        cl = cls(c.type)
        if ce is not None and ce.kind == K.DECL_REF_EXPR and cl != "x":
            return "R:%s" % ce.spelling, cl, ce.spelling + "()"
    return None


def nonneg_var(r, ctx, seen):
    """A local int whose every write is non-negative (flow-insensitive: `for (i = 0; i < n; i++)` yes, `i = n - 1` or `i--` no)."""
    if not local_var(r):
        return False
    if cls(r.type) in ("u32", "u64", "small"):
        return True
    key = decl_key(r)
    if key in ctx.nn_memo:
        return ctx.nn_memo[key]
    if key in seen:
        return True
    ws = ctx.writes.get(key)
    if not ws:
        return False
    seen = seen | {key}
    ok = True
    for op, rhs in ws:
        if op in ("addr", "dec", "sub"):
            ok = False
        elif op in ("inc",):
            continue
        elif op in ("=", "add", "mul", "or", "and", "xor", "shl", "shr", "div", "rem"):
            if rhs is None or not nonneg(rhs, ctx, seen):
                ok = False
        else:
            ok = False
        if not ok:
            break
    if not seen - {key}:
        ctx.nn_memo[key] = ok
    return ok


def nonneg(c, ctx, seen=frozenset(), depth=0):
    """An expression that cannot be negative (conservative: unknown is False)."""
    if c is None or depth > 30:
        return False
    v = fold(c)
    if v is not None:
        return 0 <= v < INT32
    cl = cls(c.type)
    if cl in ("u32", "u64", "small"):
        return True
    k = c.kind
    if k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
        kids = kids_expr(c)
        return len(kids) == 1 and nonneg(kids[0], ctx, seen, depth + 1)
    if k == K.DECL_REF_EXPR:
        r = c.referenced
        return r is not None and r.kind == K.VAR_DECL and nonneg_var(r, ctx, seen)
    if k == K.BINARY_OPERATOR:
        op = binop(c)
        kids = kids_expr(c)
        if len(kids) != 2:
            return False
        a, b = kids
        if op in ("Add", "Mul", "Or", "Xor", "Div"):
            return nonneg(a, ctx, seen, depth + 1) and nonneg(b, ctx, seen, depth + 1)
        if op == "And":
            return nonneg(a, ctx, seen, depth + 1) or nonneg(b, ctx, seen, depth + 1)
        if op in ("Shr", "Rem", "Shl"):
            return nonneg(a, ctx, seen, depth + 1)
        if op == "Comma":
            return nonneg(b, ctx, seen, depth + 1)
        if op in ("LT", "GT", "LE", "GE", "EQ", "NE", "LAnd", "LOr"):
            return True
        return False
    if k == K.CONDITIONAL_OPERATOR:
        kids = kids_expr(c)
        return len(kids) == 3 and nonneg(kids[1], ctx, seen, depth + 1) and nonneg(kids[2], ctx, seen, depth + 1)
    if k == K.CALL_EXPR:
        ce, _ = peel(kids_expr(c)[0]) if kids_expr(c) else (None, [])
        return ce is not None and ce.spelling in NONNEG_CALLS
    if k == K.UNARY_OPERATOR:
        op = unop(c)
        kids = kids_expr(c)
        if op == "!":
            return True
        if op == "+" and len(kids) == 1:
            return nonneg(kids[0], ctx, seen, depth + 1)
        return False
    return False


def describe(c):
    t = c.type.spelling
    k = c.kind
    if k == K.MEMBER_REF_EXPR:
        return "%s field `%s`" % (t, c.spelling)
    if k == K.CALL_EXPR:
        ce, _ = peel(kids_expr(c)[0]) if kids_expr(c) else (None, [])
        return "%s result of `%s()`" % (t, ce.spelling if ce is not None else "?")
    if k == K.ARRAY_SUBSCRIPT_EXPR:
        return "%s array element" % t
    if k == K.DECL_REF_EXPR:
        r = c.referenced
        return "%s %s `%s`" % (t, "parameter" if r is not None and r.kind == K.PARM_DECL else ("local" if local_var(r) else "global"), c.spelling)
    return "%s expression" % t


def values(c, ctx, mode, u32seen, alone=True, out=None, depth=0):
    """What a value expression carries. mode 'feed' (an assignment / argument / return: the bits move on, a cast to a signed type does not stop
    them) or 'sink' (the value meets the pointer: a cast to a signed type sign-extends and ends the walk). Appends to `out`:
    ('node', id, cls, short, alone), ('lit', text), ('sig', description). `alone` = nothing but casts, parentheses, `?:`, comma and `* <<` by a
    constant above the leaf (the value of the leaf, not `leaf + 1`)."""
    if out is None:
        out = []
    if c is None or depth > 40:
        return out
    cl = cls(c.type)
    if cl == "u32":
        u32seen = True
    v = fold(c)
    if v is not None:
        if alone and negbit(v):
            out.append(("const", v))
        return out
    k = c.kind
    if k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
        kids = kids_expr(c)
        if len(kids) != 1:
            return out
        if k != K.PAREN_EXPR:
            cc = cls(kids[0].type)
            if cl == "small" and k == K.CSTYLE_CAST_EXPR:
                return out
            if mode == "sink" and cl == "s32" and cc != "s32":
                return out              # sign-extended where it meets the pointer: the same on both targets
            if cl in ("s64", "u64") and cc == "s32":
                return out              # sign-extending widening
        return values(kids[0], ctx, mode, u32seen, alone, out, depth + 1)
    if k == K.CONDITIONAL_OPERATOR:
        for x in kids_expr(c)[1:]:
            values(x, ctx, mode, u32seen, alone, out, depth + 1)
        return out
    if k == K.BINARY_OPERATOR:
        op = binop(c)
        kids = kids_expr(c)
        if len(kids) != 2:
            return out
        if op == "Comma":
            return values(kids[1], ctx, mode, u32seen, alone, out, depth + 1)
        if op in STOP_OPS:
            return out
        if cl in ("s32", "s64"):
            # signed arithmetic: the expression as a whole is the value (`a - b` can be negative, `i * 4` of an index cannot be told)
            if alone and u32seen and not nonneg(c, ctx):
                out.append(("sig", "%s expression" % c.type.spelling, None))
            return out
        if op in SCALE_OPS:
            consts = [fold(x) is not None for x in kids]
            if any(consts):
                for x in kids:
                    if fold(x) is None:
                        values(x, ctx, mode, u32seen, alone, out, depth + 1)
                return out
            return out
        if op in ARITH_OPS:
            for x in kids:
                values(x, ctx, mode, u32seen, False, out, depth + 1)
        return out
    if k == K.UNARY_OPERATOR:
        return out
    n = node_of(c, ctx)
    if n is None:
        # an unnamed signed value (deref of a pointer, a member of an unnamed base): the type is all there is
        if k in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR, K.CALL_EXPR) and cl in ("s32", "s64") and alone and u32seen:
            if not nonneg(c, ctx):
                out.append(("sig", describe(c), None))
        return out
    nid, ncl, short = n
    if ncl in ("u32", "u64", "s64") or (ncl == "s32" and (mode == "feed" or u32seen)):
        out.append(("node", nid, ncl, short, alone))
    if ncl in ("s32", "s64") and alone and u32seen and not nonneg(c, ctx):
        out.append(("sig", describe(c), nid))
    return out


def feed(dst, dst_cls, rhs, ctx, facts, line):
    """`dst` (a node of class dst_cls, or 'P' for a call argument: the class is the callee parameter's, known at the merge) takes the value
    of `rhs`. Seeds: a constant with the sign bit set, a signed expression that is converted to u32; edges: the nodes the value is read from."""
    if dst_cls in ("small", "x"):
        return
    start32 = dst_cls in ("u32", "P")
    where = (ctx.rel, ctx.fn, line)
    for v in values(rhs, ctx, "feed", start32):
        if v[0] == "node":
            if v[1] != dst and v[4]:
                facts["edges"].append((v[1], dst))
        elif v[0] == "const":
            x = v[1]
            if dst_cls == "P":
                kind = "neg" if x < 0 else "lit"
            elif dst_cls == "s32":
                kind = "neg"
            elif dst_cls == "s64":
                kind = "neg" if x < 0 else None
            elif dst_cls == "u32":
                kind = "lit"
            else:
                kind = "lit" if x >= 0 else None
            if kind:
                facts["seeds"].append((dst, kind, str(x) if x < 0 else "0x%X" % x) + where + (None,))
        elif v[0] == "sig" and dst_cls in ("u32", "P"):
            facts["seeds"].append((dst, "sigc" if dst_cls == "P" else "sig", v[1]) + where + (v[2],))


def compare_nodes(c, ctx):
    """The nodes a comparison operand reads (through casts, parentheses and arithmetic)."""
    out = []

    def go(x, d=0):
        if x is None or d > 30:
            return
        if x.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR, K.BINARY_OPERATOR, K.CONDITIONAL_OPERATOR, K.UNARY_OPERATOR):
            for y in kids_expr(x):
                go(y, d + 1)
            return
        n = node_of(x, ctx)
        if n:
            out.append(n[0])
    go(c)
    return out


def analyse(fd, rel, facts):
    name = fd.spelling
    ctx = Ctx(rel, name)
    static_fn = fd.storage_class.name == "STATIC"
    params = list(fd.get_arguments())
    for i, p in enumerate(params):
        pn = "L:%s:%s:%s" % (rel, name, p.spelling)
        facts["ncls"][pn] = cls(p.type)
        facts["edges"].append((pnode(name, i, rel if static_fn else None), pn))
    body = next((k for k in fd.get_children() if k.kind == K.COMPOUND_STMT), None)
    if body is None:
        return
    nodes = []

    def collect(c):
        nodes.append(c)
        for k in c.get_children():
            collect(k)
    collect(body)
    # writes of the locals (for the non-negative proof) and address-taken locals
    for c in nodes:
        k = c.kind
        if k == K.VAR_DECL and local_var(c):
            inits = [x for x in c.get_children() if x.kind not in (K.TYPE_REF, K.INIT_LIST_EXPR, K.UNEXPOSED_ATTR)]
            if inits:
                ctx.writes[decl_key(c)].append(("=", inits[-1]))
        elif k == K.BINARY_OPERATOR and binop(c) == "Assign":
            kk = kids_expr(c)
            lhs, _ = peel(kk[0]) if kk else (None, [])
            if lhs is not None and lhs.kind == K.DECL_REF_EXPR and local_var(lhs.referenced):
                ctx.writes[decl_key(lhs.referenced)].append(("=", kk[1]))
        elif k == K.COMPOUND_ASSIGNMENT_OPERATOR:
            kk = kids_expr(c)
            lhs, _ = peel(kk[0]) if kk else (None, [])
            if lhs is not None and lhs.kind == K.DECL_REF_EXPR and local_var(lhs.referenced):
                op = {"AddAssign": "add", "SubAssign": "sub", "MulAssign": "mul", "OrAssign": "or", "AndAssign": "and", "XorAssign": "xor",
                      "ShlAssign": "shl", "ShrAssign": "shr", "DivAssign": "div", "RemAssign": "rem"}.get(binop(c), "?")
                ctx.writes[decl_key(lhs.referenced)].append((op, kk[1]))
        elif k == K.UNARY_OPERATOR:
            kk = kids_expr(c)
            sub, _ = peel(kk[0]) if kk else (None, [])
            if sub is not None and sub.kind == K.DECL_REF_EXPR and local_var(sub.referenced):
                op = unop(c)
                ctx.writes[decl_key(sub.referenced)].append(({"++": "inc", "post++": "inc", "--": "dec", "post--": "dec", "&": "addr"}.get(op, "?"), None))
    cmps = ctx.cmps
    for c in nodes:
        if c.kind == K.BINARY_OPERATOR:
            op = binop(c)
            kk = kids_expr(c)
            if op in REL_OPS and len(kk) == 2:
                for i in (0, 1):
                    other = fold(kk[1 - i])
                    ucl = cls(kk[i].type)
                    # `u < 0` / `u >= 0` on an unsigned operand is a tautology, not a guard (a signed cast makes it one); a signed operand is
                    # guarded against negatives by a test with 0, 1 or a negative constant or with another variable, not by `x < 5`
                    if ucl in ("u32", "u64", "small"):
                        if other == 0 and (op in ("LT", "GE") if i == 0 else op in ("GT", "LE")):
                            continue
                    elif other is not None and other > 1:
                        continue
                    cmps.update(compare_nodes(kk[i], ctx))
                    if other is not None and other <= 0 and cls(kk[i].type) in ("s32", "s64"):
                        facts["negtest"].extend(compare_nodes(kk[i], ctx))
            elif op in EQ_OPS and len(kk) == 2:
                for i in (0, 1):
                    v = fold(kk[1 - i])
                    if v is not None and negbit(v):
                        cmps.update(compare_nodes(kk[i], ctx))
                        facts["negtest"].extend(compare_nodes(kk[i], ctx))
        elif c.kind == K.SWITCH_STMT:
            kk = kids_expr(c)
            if kk:
                cmps.update(compare_nodes(kk[0], ctx))
    sinks = []
    rets = []
    for c in nodes:
        k = c.kind
        line = c.location.line
        if k == K.VAR_DECL:
            n = node_of_decl(c, ctx)
            if n:
                inits = [x for x in c.get_children() if x.kind not in (K.TYPE_REF, K.INIT_LIST_EXPR, K.UNEXPOSED_ATTR)]
                facts["ncls"][n[0]] = n[1]
                if inits and canon(c.type).kind != TK.CONSTANTARRAY:
                    feed(n[0], n[1], inits[-1], ctx, facts, line)
        elif k == K.BINARY_OPERATOR:
            op = binop(c)
            kk = kids_expr(c)
            if op == "Assign" and len(kk) == 2:
                lhs, _ = peel(kk[0])
                n = node_of(lhs, ctx)
                if n:
                    facts["ncls"][n[0]] = n[1]
                    feed(n[0], n[1], kk[1], ctx, facts, line)
            if op in ("Add", "Sub") and len(kk) == 2:
                sink_site(c, kk, ctx, facts, sinks, line)
        elif k == K.COMPOUND_ASSIGNMENT_OPERATOR:
            kk = kids_expr(c)
            if binop(c) in ("AddAssign", "SubAssign") and len(kk) == 2:
                sink_site(c, kk, ctx, facts, sinks, line)
        elif k == K.CSTYLE_CAST_EXPR and canon(c.type).kind == TK.POINTER:
            # `(T *)(base + off)` with an integer base (`uptr`): the address is built in 64-bit integer arithmetic
            kk = kids_expr(c)
            add, _ = peel(kk[0]) if len(kk) == 1 else (None, [])
            if add is not None and add.kind == K.BINARY_OPERATOR and binop(add) in ("Add", "Sub") and cls(add.type) in ("u64", "s64"):
                ops = kids_expr(add)
                if len(ops) == 2 and all(canon(o.type).kind not in (TK.POINTER,) for o in ops):
                    int_sink(add, ops, ctx, facts, sinks, line)
        elif k == K.CALL_EXPR:
            kk = kids_expr(c)
            ce, _ = peel(kk[0]) if kk else (None, [])
            if ce is not None and ce.kind == K.DECL_REF_EXPR and ce.referenced is not None and ce.referenced.kind == K.FUNCTION_DECL:
                r = ce.referenced
                st = r.storage_class.name == "STATIC"
                frel = C.rel(r.location.file.name) if (st and r.location.file) else None
                for j, a in enumerate(kk[1:]):
                    feed(pnode(ce.spelling, j, frel), "P", a, ctx, facts, line)
        elif k == K.RETURN_STMT:
            kk = kids_expr(c)
            if kk and cls(fd.result_type) not in ("x", "small"):
                rets.append((kk[0], line))
        elif k == K.ARRAY_SUBSCRIPT_EXPR:
            kk = kids_expr(c)
            if len(kk) == 2:
                sink_site(c, kk, ctx, facts, sinks, line)
    rc = cls(fd.result_type)
    facts["ncls"]["R:" + name] = rc
    if rc in ("s32", "s64") and rets and all(nonneg(r, ctx) for r, _ in rets):
        facts["nonneg_ret"].append("R:" + name)    # a signed result that no return statement can make negative
    for rhs, line in rets:
        feed("R:" + name, rc, rhs, ctx, facts, line)
    facts["fns"].append((rel, name, sorted(cmps)))
    facts["sinks"].extend(sinks)


def pnode(name, i, frel):
    return "P:%s:%s:%d" % (frel, name, i) if frel else "P:%s:%d" % (name, i)


def node_of_decl(c, ctx):
    cl = cls(c.type) if canon(c.type).kind != TK.CONSTANTARRAY else cls(canon(c.type).element_type)
    if cl == "x":
        return None
    if local_var(c):
        return "L:%s:%s:%s" % (ctx.rel, ctx.fn, c.spelling), cl, c.spelling
    if c.storage_class.name == "STATIC":
        return "G:%s:%s" % (ctx.rel, c.spelling), cl, c.spelling
    return "G:%s" % c.spelling, cl, c.spelling


def base_name(b):
    """The name of the table / pointer a subscript or an addition works on."""
    walk = [b]
    while walk:
        x = walk.pop(0)
        if x.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR) and x.spelling:
            return x.spelling
        walk[:0] = list(x.get_children())[:1]
    return "?"


def sink_site(c, kk, ctx, facts, sinks, line):
    """`T[e]`, `p + e`, `e + p`, `p - e`, `p += e`: e is the integer operand."""
    k = c.kind
    a, b = kk
    ta, tb = canon(a.type), canon(b.type)
    pa = ta.kind in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY)
    pb = tb.kind in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY)
    if pa == pb:
        return
    base, idx, tp = (a, b, ta) if pa else (b, a, tb)
    if k == K.BINARY_OPERATOR and binop(c) == "Sub" and not pa:
        return
    icl = cls(idx.type)
    if icl not in ("u32", "u64", "s64"):
        return
    pointee = tp.get_pointee() if tp.kind == TK.POINTER else tp.element_type
    try:
        stride = max(1, canon(pointee).get_size())
    except Exception:
        stride = 1
    table = base_name(base)
    for v in values(idx, ctx, "sink", icl == "u32"):
        if v[0] == "node":
            if v[2] == "s32" and not v[4]:
                continue
            facts["sinks"].append(dict(node=v[1], cls=v[2], short=v[3], form="direct" if v[4] else "arith", stride=stride, table=table,
                                       file=ctx.rel, fn=ctx.fn, line=line, ev=None))
        else:
            ev = ("lit", str(v[1])) if v[0] == "const" else ("sig", v[1])
            facts["sinks"].append(dict(node=None, cls=icl, short="<cast>", form="direct", stride=stride, table=table, file=ctx.rel, fn=ctx.fn,
                                       line=line, ev=ev))


def int_sink(add, ops, ctx, facts, sinks, line):
    """A pointer built as `(T *)(a + b)` from integers: each operand that is a 32-bit unsigned value zero-extends on the host (a constant is the
    base address, a 64-bit value a pointer or a size: only u32 nodes and signed expressions cast to u32 count)."""
    for i, o in enumerate(ops):
        table = base_name(ops[1 - i])
        for v in values(o, ctx, "sink", False):
            if v[0] == "node" and v[2] == "u32":
                facts["sinks"].append(dict(node=v[1], cls=v[2], short=v[3], form="direct" if v[4] else "arith", stride=1, table=table,
                                           file=ctx.rel, fn=ctx.fn, line=line, ev=None))
            elif v[0] == "sig":
                facts["sinks"].append(dict(node=None, cls="u32", short="<cast>", form="direct", stride=1, table=table, file=ctx.rel,
                                           fn=ctx.fn, line=line, ev=("sig", v[1])))


def file_scan(tu, path):
    facts = {"seeds": [], "edges": [], "sinks": [], "fns": [], "ncls": {}, "negtest": [], "nonneg_ret": []}
    me = C.rel(path)
    if me is None:
        return facts
    for k in tu.cursor.get_children():
        loc = k.location
        if loc.file is None:
            continue
        r = C.rel(loc.file.name)
        if r is None or r.startswith("build/"):
            continue
        if k.kind == K.FUNCTION_DECL and k.is_definition():
            analyse(k, r, facts)
        elif k.kind == K.VAR_DECL and canon(k.type).kind != TK.CONSTANTARRAY:
            ctx = Ctx(r, "")
            n = node_of_decl(k, ctx)
            inits = [x for x in k.get_children() if x.kind not in (K.TYPE_REF, K.INIT_LIST_EXPR, K.UNEXPOSED_ATTR)]
            if n and inits:
                facts["ncls"][n[0]] = n[1]
                feed(n[0], n[1], inits[-1], ctx, facts, loc.line)
    return facts


def load_triage(path):
    if not path or not Path(path).exists():
        return []
    out = json.loads(Path(path).read_text())
    for e in out:
        if not e.get("why"):
            sys.exit(f"{path}: an entry without `why`: {e}")
    return out


def main():
    argv = sys.argv[1:]
    pos = [a for a in argv if a.endswith(".c") and not a.startswith("--")
           and argv[argv.index(a) - 1] not in ("--only", "--json", "--jobs", "--triage")]
    only = _only.value(argv)      # the report only: a value reaches an index through callers in other files (r790)
    files = [str(C.ROOT / f) for f in C.source_files(_only.read_all(argv))]
    if pos:
        known = [f for f in files if any(f.endswith(p) for p in pos)]
        files = known + [str((C.ROOT / p).resolve()) for p in pos if not any(f.endswith(p) for f in known)]
    seeds, edges, sinks, ncls, fn_cmps, negtest, nonneg_ret = [], [], [], {}, defaultdict(set), set(), set()
    for r in C.scan(files, file_scan, label="files", cache=True):
        seeds.extend(r["seeds"])
        edges.extend(r["edges"])
        sinks.extend(r["sinks"])
        ncls.update(r["ncls"])
        negtest.update(r["negtest"])
        nonneg_ret.update(r["nonneg_ret"])
        for f, fn, ns in r["fns"]:
            fn_cmps[(f, fn)].update(ns)
    # guarded nodes: compared by their own function (a u32 parameter or local that a bound test names: -1 fails it on both targets)
    guarded = {n for (f, fn), ns in fn_cmps.items() for n in ns if n.startswith("L:")}
    seeds = [x for x in seeds if not (x[1] in ("sig", "sigc") and x[6] in nonneg_ret)]
    succ = defaultdict(set)
    pred = defaultdict(set)
    for a, b in edges:
        succ[a].add(b)
        pred[b].add(a)

    def trans(kind, m):
        """The state a value takes when it is stored in node m (None = it stops): neg = a negative value in a signed node, lit / sig = a u32
        (or zero-extended wider) value that is 0x80000000 and up / that came from a signed expression, sigc = a signed argument that becomes sig
        if the parameter is u32."""
        if m.startswith("P:"):
            return kind
        cd = ncls.get(m)
        if cd is None or cd in ("small", "x"):
            return None
        if kind == "neg":
            return {"s32": "neg", "s64": "neg", "u32": "lit"}.get(cd)
        if kind == "lit":
            return {"u32": "lit", "u64": "lit", "s64": "lit", "s32": "neg"}.get(cd)
        if kind == "sig":
            return {"u32": "sig", "u64": "sig", "s64": "sig"}.get(cd)
        if kind == "sigc":
            return "sig" if cd == "u32" else None
        return None
    # one BFS per mode: (node, state) -> first provenance (kind of the seed, text, file, fn, line); literal seeds go first, so a literal wins
    reach = {}                       # (node, state, hop_ok) -> provenance

    def run(hop_ok):
        res = {}
        q = deque()
        order = {"neg": 0, "lit": 0, "sig": 1, "sigc": 1}
        for dst, kind, text, f, fn, line, srcn in sorted(seeds, key=lambda x: (order[x[1]],) + tuple(map(str, x))):
            st = kind
            if not hop_ok and st in ("lit", "sig") and dst.startswith(CARRIERS):
                continue
            if (dst, st) not in res:
                res[(dst, st)] = ((kind, text, f, fn, line, srcn), None)
                q.append((dst, st))
        while q:
            n, st = q.popleft()
            if st in ("lit", "sig") and n in guarded:
                continue
            for m in sorted(succ.get(n, ())):
                t = trans(st, m)
                if t is None or (not hop_ok and t in ("lit", "sig") and m.startswith(CARRIERS)):
                    continue
                if (m, t) not in res:
                    res[(m, t)] = (res[(n, st)][0], (n, st))
                    q.append((m, t))
        for (n, st), p in res.items():
            chain, cur = [], (n, st)
            while cur is not None and len(chain) < 12:
                chain.append(cur[0])
                cur = res[cur][1]
            reach[(n, st, hop_ok)] = p[0] + (chain[::-1],)
    for hop_ok in (False, True):
        run(hop_ok)

    def ancestors_guarded(node):
        if node in guarded:
            return True
        if not node.startswith("L:"):
            return False
        pre = node.rsplit(":", 1)[0] + ":"
        seen, q = {node}, deque([node])
        while q:
            x = q.popleft()
            for y in pred.get(x, ()):
                if y.startswith(pre) and y not in seen:
                    if y in guarded:
                        return True
                    seen.add(y)
                    q.append(y)
        return False
    triage = [] if "--no-triage" in argv else load_triage(opt("--triage", str(TRIAGE)))
    rows, seen_rows = [], {}
    nounknown = 0
    rk = {"high": 0, "med": 1, "guarded": 2, "triaged": 3}
    for s in sinks:
        node = s["node"]
        short = s["short"]
        hop = False
        if s["ev"]:
            e0 = (s["ev"][0], s["ev"][1], s["file"], s["fn"], s["line"], None, [])
            guard = False
        else:
            # a signed leaf under a cast to u32 in the index: the value of the node itself is the evidence; an unsigned one: lit / sig states
            states = ("neg",) if s["cls"] == "s32" else ("lit", "sig")
            e0 = None
            for hop in (False, True):
                for st in states:
                    e0 = reach.get((node, st, hop))
                    if e0:
                        break
                if e0:
                    break
            if not e0:
                if s["form"] == "direct" and s["cls"] == "u32":
                    nounknown += 1
                continue
            guard = node in fn_cmps.get((s["file"], s["fn"]), ()) or ancestors_guarded(node)
        if guard:
            rank = "guarded"
        elif (not hop) and s["form"] == "direct":
            rank = "high"
        else:
            rank = "med"
        key = (s["file"], s["fn"], s["table"], short)
        row = seen_rows.get(key)
        if row is not None:
            if rk[rank] < rk[row["was"]] and row["rank"] != "triaged":
                row["rank"] = row["was"] = rank
            continue
        why = next((t["why"] for t in triage if fnmatch.fnmatch(s["file"], t["file"])
                    and s["fn"] in ([t["fn"]] if isinstance(t.get("fn"), str) else t.get("fn", [s["fn"]]))
                    and t.get("table", s["table"]) == s["table"] and t.get("node", short) == short), None)
        row = dict(rank="triaged" if why else rank, file=s["file"], line=s["line"], fn=s["fn"], table=s["table"], node=short, cls=s["cls"],
                   form=s["form"], stride=s["stride"], ev="sig" if e0[0] in ("sig", "sigc") else "lit",
                   src="%s %s at %s:%s:%d" % ("signed" if e0[0] in ("sig", "sigc") else "negative", e0[1], e0[2], e0[3], e0[4]),
                   hop=bool(hop), why=why, was=rank, path=e0[6], sentinel=bool(e0[5] and e0[5] in negtest))
        seen_rows[key] = row
        rows.append(row)
    order = {"high": 0, "med": 1, "guarded": 2, "triaged": 3}
    twin_inherit(rows, lambda r: r["why"])
    rows.sort(key=lambda r: (order[r["rank"]], r["file"], r["line"], r["fn"]))
    if only:
        rows = [r for r in rows if only in r["file"]]
    show = [r for r in rows if r["rank"] in ("high", "med") or "--all" in argv]
    for r in show:
        print("[%s] U-idx %s:%d %s: `%s[%s]` (%s, %s, stride %d)%s <- %s%s%s" % (
            r["rank"].upper(), r["file"], r["line"], r["fn"], r["table"], r["node"], r["cls"], r["form"], r["stride"],
            " via member/global" if r["hop"] else "", r["src"], " (the source is tested against 0/-1 in the tree)" if r["sentinel"] else "",
            "\n    why: " + r["why"] if r["why"] else ""))
    cnt = {k: sum(1 for r in rows if r["rank"] == k) for k in order}
    nopen = cnt["high"] + cnt["med"]
    print("%d row(s): %d high (%d lit, %d sig of which %d tested against 0/-1 in the tree), %d med, %d guarded, %d triaged; %d sink site(s), %d u32 direct sink(s) no negative value reaches" % (
        len(rows), cnt["high"], sum(1 for r in rows if r["rank"] == "high" and r["ev"] == "lit"),
        sum(1 for r in rows if r["rank"] == "high" and r["ev"] == "sig"), sum(1 for r in rows if r["rank"] == "high" and r["sentinel"]),
        cnt["med"], cnt["guarded"], cnt["triaged"], len(sinks), nounknown))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(rows, indent=1))
    return 1 if "--check" in argv and nopen else 0


if __name__ == "__main__":
    sys.exit(main())
