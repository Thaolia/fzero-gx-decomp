#!/usr/bin/env python3
"""A sentinel or out-of-domain value that reaches a fixed-table index, a shift count or an `x - K` offset (class 54, r800).

Two defects of this family were found on the console. M-155 (class 53): camera mode 5 stores -1 in `unk_6`, `camera_get_mode()` returns it, a `u32`
parameter of car.c indexes `lbl_1_bss_6D838[arg0]` with it: PowerPC wraps `table + (u32)-1 * size` in 32 bits and reads the bytes just before the
table, the host zero-extends to 0xffffffff and lands 4 GiB * size away. M-149 (class 49): a custom machine is type 50, `fn_1_7F518` indexes a table
of 41 names with it: retail reads the next object of the link (a code address), the host reads the next object in memory. The two audits that found
them each read one half: uidx_audit the SIGN of an unsigned index, idxext_audit small POSITIVE literals past the extent of a table. Nothing followed
a "none found" marker through a call: a lookup that returns -1 / 0xFFFF / 0 for a miss and a caller that hands the result to a table, a shift or an
offset (`T[type - 50]` for the types below 50).

A flow-insensitive, name-based VALUE SET (libclang, host parse) of the values a program writes as markers:
  seeds   a constant assigned to a node, passed as an argument or returned, that is
            neg    negative (-1, -2, ...)
            mark   a conventional "none" marker: 0x7F 0x80 0xFF 0x7FFF 0x8000 0xFFFF 0xFFFFFFFF
            miss   any constant returned AFTER a search loop of the function (a loop that holds a `return`): the "not found" value
            range  `x - K` under a guard that leaves x a lower bound C below K (`if (x >= 41) i = x - 50`: -9 is a value of i): the value C - K
          a value is held by its node as the node's type holds it (`-1` in a u8 is 255, in a u16 0xFFFF, in a u32 0xFFFFFFFF); a local that is counted
          (`i++`, `n += 2`) keeps no seed (strlen's `n = -1; do n++`)
  nodes   a global (`G:`), an automatic or a parameter (`L:file:fn:name`), the n-th parameter of a function (`P:callee:n`), the result of a
          function (`R:callee`), a member (`M:Record.field`: shared by every instance of the record); an array, and a pointer to integers, stands for
          its elements (`arr[i]`, `*p`, `&x` of an out-parameter)
  edges   `a = b`, `T a = b`, argument -> parameter, `return b` -> `R:callee`, through casts (the value is converted to the type of what it is stored
          in), `?:`, comma, `x + K`, `x - K`, `x & M`, `x * K`, `x << K`, `-x`
  sinks   `T[e]` / `p + e` / `p - e` / `p += e` (e through casts, `?:`, `+ - const`, `* const`; the extent N of T when it is an array), and
          `a << n`, `a >> n`, `a <<= n` (the count n of a shift by a variable)
  offending value (e = the value after the sink's own operations)
          index  e < 0, e >= N, e >= 2^31 for a table of unknown extent (a zero-extended -1)
          shift  PowerPC `slw`/`srw` take the count modulo 64 and give 0 for 32..63, AArch64 takes it modulo the width: a 32-bit shift differs when
                 `e & 63 >= 32`; a 64-bit left or unsigned right shift (the runtime's `__shl2i` / `__shr2u`, build/GFZE01/asm/dol/runtime/runtime.s:
                 every slw/srw sees only the low 6 bits of the count) is modulo 64 on both targets and never differs (`1ULL << n` of game.c's
                 fn_1_34AC0 with the id from fn_1_12C7B8: counted in the summary line, no row); `__shr2i` (signed 64-bit right) differs for e < 0 or
                 e >= 64
  guards  a relational test or a switch of the node in the sink's function covers every value; `x == c`, `x != c` and `if (x)` cover that constant
          only (a test against -1 does not cover -9); a test of a local the node was copied into (`slot = racer->unk_475; if (slot != -1)`) counts;
          a local its own function tests absorbs the values it covers (they go no further)
Rows (unit: one sink of one function; keys `S-idx|file|function|`table[node]``, `S-shl|...|`<< node``, `S-off` when the value itself is in range and only
the offset takes it out):
  high      an offending value reaches the node through parameters, locals and returns only, and no test of the function covers it
  med       the same through a member, a global or an array (`hop`: a name-based carrier shared by every instance; "the carrier is compared elsewhere"
            marks a none-marker some function tests, which is how M-155's -1 was meant)
  low       unproved: the sink reads the result of a lookup that returns its SIGNED parameter unchanged under a one-sided test and a constant elsewhere
            (`if (arg < 41) return arg;`): the type admits negative values; no seed reaches it
  guarded   the sink's function tests the node for that value (listed with --all, no finding)
  triaged   a row of tools/portable/sentinel_triage.json ([{file?, fn?, class?, table?, node?, src?, why}]: at least one of file / fn / src, `src` a
            substring of the row's source text, e.g. `_prolog.c:fn_1_ECC:` closes every row whose value comes from that function; `why` mandatory)
Rules added at r810 (all off with `--legacy-rules`, which reproduces the r800 rows exactly; `--cands` lists every offending value of a row, so that a
triage entry's `why` can cover all of them, not only the one the row shows):
  extent  the extent of a table behind the array-to-pointer decay (`tab16[i]`: the base is `int *` to clang, the old code read that type and never knew N):
          a marker or a constant past a table of 2 or more entries is a row (0xFF into 16 entries); `arr + e` keeps no extent (one past the end is legal)
  kills   a test that dominates ONE use removes the values it excludes from that edge / sink: the branch of `if (x != -1)`, the arm of `x < lo ? lo : x`
          (the CLAMP macros), the right side of `&&` / `||`, `while (x ...)`, and the statements after `if (x == -1) return;`; the tested expression and the leaf are
          compared structurally (not by text: a macro expansion reads as one token run), and the span from the test to the use must hold no write to a name of the
          expression, no `&` of a local, no label, and for a member / global / call no call but the same getter (a callee can store the sentinel); a loop that holds
          the use extends the span to its end
  cast    `(s8)x != -1` covers the value 255 of a u16 x (the test sees the cast value)
  mod     `x % N` (N > 0) is an operation of the value chain (C truncates: -1 % 16 is -1)
Not seen: a value stored through a pointer variable or a function pointer, struct copies, a marker that comes from a data unit or from arithmetic of two
variables, `x -= K` / `x++` (compound updates), a pointer argument that a callee only fills (`memset(&obj->m, 0, n)`: the audit treats `&member` passed to a function as an in/out element, so every caller of a fill function is joined through its parameter: a hub, r810 ahx_decode.c), NULL as a sentinel (gccsweep `null-dereference`, class 51), a loop that ends on its bound (`for (i = 0;
i < n; i++) if (..) break;` then `t[i]` with i == n: idxext's bound check), a lower bound that a test gives on another path (`if (x < 41) return;` is seen,
a `goto` is not), the range of a value that only a type bounds (`u8` against a 41-entry table: idxext, class 49). Sizes (`memcpy(d, s, -1)`) are seen as
the pointer arithmetic of the runtime's copy loop, not as a size.

  python3 tools/portable/sentinel_audit.py [FILE.c ...] [--only SUBSTR] [--jobs N] [--rev REV] [--all] [--check] [--json OUT]
        [--triage F | --no-triage] [--legacy-rules] [--cands] [--no-scan-cache] [--regional] [--raw OUT | --from-raw IN]
  --only      the rows of the files that match; the scan is the whole tree (a marker reaches a table through callers in other files)
  --all       also the guarded, triaged and unproved rows
  --check     exit status 1 when an untriaged high/med row is shown (default 0: the rows are a report)
  --raw/--from-raw  write / read the facts of the scan (a pickle): a change of the rows' rules or of the triage needs no new parse
Validated: the pre-fix car.c (`git show b0bbc69a~1:src/rel/main_rel/car.c` over the tree) gives `S-idx car.c fn_1_862A8 lbl_1_bss_6D838[arg0]` high, from
`camera_get_mode()` (camera.c: -1); HEAD gives the same sink with the CAR_SLOT cast (a read before the table on both targets), closed in the triage file.
`--rev b0bbc69a~1 --only car.c` is the whole-tree run on that revision. The r790 suspicion `unk_6 - 50` for the types 41..49 (fn_1_8472C car.c 4535-4542,
fn_1_84860 car.c 4807-4809) is `S-idx` high through the `range` seed; fn_1_12C710's -1 into fn_1_7F49C (suspicion (a)) is `S-idx` high, closed.
"""
import bisect
import json
import os
import pickle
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
    if not rev or os.environ.get("SENTINEL_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="sentinel_rev_")).resolve()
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
    env = dict(os.environ, SENTINEL_REV_CHILD="1", FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args:
        args += ["--triage", str(HERE / "sentinel_triage.json")]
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
from uidx_audit import base_name, binop, canon, fold, kids_expr, local_var, record_name  # noqa: E402
from uidx_audit import unop as _unop  # noqa: E402

_UNOP = {}


def unop(c):
    """uidx_audit's unop (the operator of a unary expression, read from its tokens: slow) once per cursor."""
    r = _UNOP.get(c)
    if r is None and c not in _UNOP:
        if len(_UNOP) > 200000:
            _UNOP.clear()
        r = _UNOP[c] = _unop(c)
    return r

TK = ci.TypeKind
sys.setrecursionlimit(20000)
TRIAGE = HERE / "sentinel_triage.json"
LEGACY = "--legacy-rules" in sys.argv      # the rules as they were at r800: no guard kills, no array extent behind the decay, no `%`, no cast-aware `==`
MARKS = {0x7F, 0x80, 0xFF, 0x7FFF, 0x8000, 0xFFFF, 0xFFFFFFFF}
MAXSET = 24
MAXABS = 1 << 20
REL_OPS = {"LT", "GT", "LE", "GE"}
EQ_OPS = {"EQ", "NE"}
LOOPS = (K.FOR_STMT, K.WHILE_STMT, K.DO_STMT)
INTT = {TK.BOOL: (8, False), TK.CHAR_U: (8, False), TK.UCHAR: (8, False), TK.CHAR_S: (8, True), TK.SCHAR: (8, True),
        TK.USHORT: (16, False), TK.SHORT: (16, True), TK.UINT: (32, False), TK.INT: (32, True)}


def vt(t):
    """(bits, signed) of an integer type, else None."""
    t = canon(t)
    k = t.kind
    if k == TK.ENUM:
        try:
            return vt(t.get_declaration().enum_type)
        except Exception:
            return None
    if k in INTT:
        return INTT[k]
    if k in (TK.ULONG, TK.ULONGLONG):
        return (t.get_size() * 8, False)
    if k in (TK.LONG, TK.LONGLONG):
        return (t.get_size() * 8, True)
    return None


def elem_vt(t):
    """The integer type of a scalar, of the element of an array, of the pointee of a pointer to integers (None for anything else), and
    whether the type is a sequence."""
    t = canon(t)
    seq = False
    while t.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.POINTER):
        seq = True
        t = canon(t.get_pointee() if t.kind == TK.POINTER else t.element_type)
    return vt(t), seq


def conv(v, bits, signed):
    v &= (1 << bits) - 1
    if signed and v >= 1 << (bits - 1):
        v -= 1 << bits
    return v


def apply_ops(v, ops):
    for op in ops:
        k = op[0]
        if k == "c":
            v = conv(v, op[1], op[2])
        elif k == "add":
            v += op[1]
        elif k == "and":
            v &= op[1]
        elif k == "mul":
            v *= op[1]
        elif k == "shl":
            v <<= op[1]
        elif k == "neg":
            v = -v
        elif k == "mod":
            v = (abs(v) % op[1]) * (1 if v >= 0 else -1)       # C's `%` truncates toward zero: the sign of the dividend
        if abs(v) > 1 << 70:
            return v
    return v


class Ctx:
    def __init__(self, rel, fn):
        self.rel, self.fn = rel, fn
        self.lbs = []        # (node id, lower bound C, start offset, end offset): `if (x >= C) { ... x - K ... }`
        self.fa = None       # the function's FnInfo (parents, preorder, writes, calls) once its body is collected


def node_of(c, ctx):
    """(node id, integer vt, short name) of an integer lvalue / value leaf (an array or a pointer to integers stands for its elements), or None."""
    while c is not None and c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR) and len(kids_expr(c)) == 1:
        c = kids_expr(c)[0]
    if c is None:
        return None
    k = c.kind
    if k == K.DECL_REF_EXPR:
        r = c.referenced
        if r is None or r.kind not in (K.VAR_DECL, K.PARM_DECL):
            return None
        t, _ = elem_vt(c.type)
        if t is None:
            return None
        if r.kind == K.PARM_DECL or local_var(r):
            return "L:%s:%s:%s" % (ctx.rel, ctx.fn, c.spelling), t, c.spelling
        if r.storage_class.name == "STATIC":
            return "G:%s:%s" % (ctx.rel, c.spelling), t, c.spelling
        return "G:%s" % c.spelling, t, c.spelling
    if k == K.MEMBER_REF_EXPR:
        r = c.referenced
        t, _ = elem_vt(c.type)
        if r is None or r.kind != K.FIELD_DECL or t is None:
            return None
        return "M:%s.%s" % (record_name(r, ctx.rel), c.spelling), t, c.spelling
    if k == K.ARRAY_SUBSCRIPT_EXPR:
        kids = kids_expr(c)
        if len(kids) != 2 or vt(c.type) is None:
            return None
        return node_of(kids[0], ctx)
    if k == K.UNARY_OPERATOR and vt(c.type) is not None:
        kids = kids_expr(c)
        if len(kids) == 1 and unop(c) == "*":
            return node_of(kids[0], ctx)
        return None
    if k == K.CALL_EXPR:
        kids = kids_expr(c)
        ce = kids[0] if kids else None
        while ce is not None and ce.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR) and len(kids_expr(ce)) == 1:
            ce = kids_expr(ce)[0]
        t = vt(c.type)
        if ce is not None and ce.kind == K.DECL_REF_EXPR and ce.referenced is not None and ce.referenced.kind == K.FUNCTION_DECL and t is not None:
            return "R:%s" % callee_key(ce.referenced), t, ce.spelling + "()"
    return None


def callee_key(r):
    """`name`, or `file:name` for a static function (two translation units can define the same static name)."""
    if r.storage_class.name == "STATIC" and r.location.file is not None:
        return "%s:%s" % (C.rel(r.location.file.name), r.spelling)
    return r.spelling


def pnode(r, i):
    return "P:%s:%d" % (callee_key(r), i)


def terms(c, ctx, pre=(), out=None, depth=0):
    """What an integer expression carries: ("lit", value) and ("node", (id, vt, short), ops) with ops the transformations from the node's value
    to the expression's: ("c", bits, signed) a conversion, ("add", k), ("and", m), ("mul", k), ("shl", k), ("neg",)."""
    if out is None:
        out = []
    if c is None or depth > 30:
        return out
    v = fold(c)
    if v is not None:
        out.append(("lit", apply_ops(v, tuple(reversed(pre)))))
        return out
    k = c.kind
    if k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
        kids = kids_expr(c)
        if len(kids) != 1:
            return out
        inner = kids[0]
        a, b = vt(c.type), vt(inner.type)
        if k == K.CSTYLE_CAST_EXPR and a is None:
            return out
        if a is not None and b is not None and a != b:
            return terms(inner, ctx, pre + (("c", a[0], a[1]),), out, depth + 1)
        return terms(inner, ctx, pre, out, depth + 1)
    if k == K.CONDITIONAL_OPERATOR:
        for x in kids_expr(c)[1:]:
            terms(x, ctx, pre, out, depth + 1)
        return out
    if k == K.BINARY_OPERATOR:
        op = binop(c)
        kk = kids_expr(c)
        if len(kk) != 2:
            return out
        if op == "Comma":
            return terms(kk[1], ctx, pre, out, depth + 1)
        if op == "Assign":
            return terms(kk[1], ctx, pre, out, depth + 1)
        fa, fb = fold(kk[0]), fold(kk[1])
        if op in ("Add", "Sub") and (fa is None) != (fb is None):
            if fb is not None:
                return terms(kk[0], ctx, pre + (("add", fb if op == "Add" else -fb),), out, depth + 1)
            if op == "Add":
                return terms(kk[1], ctx, pre + (("add", fa),), out, depth + 1)
            return out
        if op == "Rem" and fb is not None and fb > 0 and fa is None:
            return terms(kk[0], ctx, pre + (("mod", fb),), out, depth + 1)       # `x % N`: -1 % 16 is -1 in C
        if op in ("Mul", "Shl", "And") and fb is not None and fa is None:
            if op == "And":
                return terms(kk[0], ctx, pre + (("and", fb),), out, depth + 1) if fb >= 0 else out
            if fb >= 0 and (op == "Mul" or fb < 64):
                return terms(kk[0], ctx, pre + (("mul", fb) if op == "Mul" else ("shl", fb),), out, depth + 1)
        return out
    if k == K.UNARY_OPERATOR:
        kk = kids_expr(c)
        if len(kk) == 1 and vt(c.type) is not None and unop(c) == "-":
            return terms(kk[0], ctx, pre + (("neg",),), out, depth + 1)
    n = node_of(c, ctx)
    if n is not None and vt(c.type) is not None:
        ops = tuple(reversed(pre))
        out.append(("node", n, ops, c))
        if ctx.lbs and any(o[0] == "add" and o[1] < 0 for o in ops) and not any(o[0] == "mod" for o in ops):
            off = c.extent.start.offset
            tight = [lb for nid, lb, a, b in ctx.lbs if nid == n[0] and a <= off <= b]       # the tightest bound that holds here
            if tight:
                lo = apply_ops(max(tight), ops)
                if lo < 0:
                    out.append(("range", lo, n[2]))      # `x - K` under `x >= C` with C < K: the smallest value it can take
    return out


def ptr_nodes(c, ctx):
    """The element nodes a pointer / array expression stands for: (node, bidirectional) list. `&x` (an out-parameter) is bidirectional."""
    res = []
    while c is not None and c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR) and len(kids_expr(c)) == 1:
        c = kids_expr(c)[0]
    if c is None:
        return res
    k = c.kind
    if k in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR):
        t = canon(c.type)
        if t.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.POINTER):
            n = node_of(c, ctx)
            if n:
                res.append((n, False))
    elif k == K.UNARY_OPERATOR and unop(c) == "&":
        kk = kids_expr(c)
        if kk:
            n = node_of(kk[0], ctx)
            if n:
                res.append((n, canon(kk[0].type).kind not in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.POINTER)))
    elif k == K.BINARY_OPERATOR and binop(c) in ("Add", "Sub"):
        for x in kids_expr(c):
            if canon(x.type).kind in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
                res.extend(ptr_nodes(x, ctx))
    return res


def compare_nodes(c, ctx):
    """The nodes a comparison operand reads (through casts, parentheses and arithmetic)."""
    out = []

    def go(x, d=0):
        if x is None or d > 30:
            return
        n = node_of(x, ctx) if x.kind not in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR, K.BINARY_OPERATOR, K.CONDITIONAL_OPERATOR) else None
        if n:
            out.append(n[0])
            return
        if x.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR, K.BINARY_OPERATOR, K.CONDITIONAL_OPERATOR, K.UNARY_OPERATOR):
            for y in kids_expr(x):
                go(y, d + 1)
    go(c)
    return out


def cast_compare(c, ctx):
    """(node id, conversions) of a comparison operand written with an explicit cast, `(s8)x != -1`: the test sees the value `x` has after the casts
    (255 in a u16 is -1 here), which `compare_nodes` drops. None when there is no explicit cast or the operand is not a node."""
    chain, explicit = [], False
    while c is not None and c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR) and len(kids_expr(c)) == 1:
        inner = kids_expr(c)[0]
        a, b = vt(c.type), vt(inner.type)
        if c.kind == K.CSTYLE_CAST_EXPR:
            if a is None:
                return None
            explicit = True
        if a is not None and b is not None and a != b:
            chain.append(("c", a[0], a[1]))
        c = inner
    if not explicit:
        return None
    n = node_of(c, ctx)
    return (n[0], tuple(reversed(chain))) if n else None


def seed_kind(v):
    if v < 0:
        return "neg"
    if v in MARKS:
        return "mark"
    return None


# --- guards that are not the function-wide `covers`: the tests that dominate ONE use (r810) --------------------------------------------------
# A leaf that is read under `if (x != -1)`, in the arm of `x < lo ? lo : x` (the CLAMP macro), after `if (x == -1) return;`, or in `x != -1 && f(x)`
# cannot carry the values the test excludes THERE. Each edge / sink records them as `kills` (relation, constant) of the leaf's own node; the
# propagation skips a value the kills exclude. A kill needs (a) the tested expression and the leaf to be the same expression (structural fingerprint,
# not text: the tokens of a macro expansion all read as the macro call), and (b) nothing between the test and the use that can change it: no
# write to a name of the expression, no `&` of a local, no goto/label, no call (a callee can store the sentinel) unless the expression is a local
# whose address is never taken; a loop that holds the use extends the span to its end (a write after the use reaches the next iteration).
REL_NAME = {"EQ": "eq", "NE": "ne", "LT": "lt", "LE": "le", "GT": "gt", "GE": "ge"}
REL_NEG = {"eq": "ne", "ne": "eq", "lt": "ge", "ge": "lt", "le": "gt", "gt": "le"}
REL_FLIP = {"eq": "eq", "ne": "ne", "lt": "gt", "gt": "lt", "le": "ge", "ge": "le"}
JUMPS = (K.GOTO_STMT, K.LABEL_STMT, K.INDIRECT_GOTO_STMT)


def peel_implicit(c):
    while c is not None and c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR) and len(kids_expr(c)) == 1:
        c = kids_expr(c)[0]
    return c


def fprint(c, d=0):
    """A structural fingerprint of a side-effect-free expression (implicit casts and parentheses ignored), or None."""
    c = peel_implicit(c)
    if c is None or d > 12:
        return None
    k = c.kind
    v = fold(c)
    if v is not None:
        return ("k", v)
    kk = kids_expr(c)
    if k == K.DECL_REF_EXPR:
        r = c.referenced
        if r is None:
            return None
        return ("d", c.spelling, r.location.line, r.location.column, r.location.file.name if r.location.file else "")
    if k == K.MEMBER_REF_EXPR:
        if len(kk) != 1:
            return None
        b = fprint(kk[0], d + 1)
        return None if b is None else ("m", c.spelling, b)
    if k == K.ARRAY_SUBSCRIPT_EXPR:
        if len(kk) != 2:
            return None
        a, b = fprint(kk[0], d + 1), fprint(kk[1], d + 1)
        return None if a is None or b is None else ("a", a, b)
    if k == K.CALL_EXPR:
        parts = [fprint(x, d + 1) for x in kk]
        return None if not parts or any(x is None for x in parts) else ("c",) + tuple(parts)
    if k == K.CSTYLE_CAST_EXPR:
        if len(kk) != 1:
            return None
        b = fprint(kk[0], d + 1)
        return None if b is None else ("cast", canon(c.type).spelling, b)
    if k == K.UNARY_OPERATOR:
        op = unop(c)
        if len(kk) != 1 or op in (None, "++", "--", "post++", "post--"):
            return None
        b = fprint(kk[0], d + 1)
        return None if b is None else ("u", op, b)
    if k == K.BINARY_OPERATOR:
        op = binop(c)
        if len(kk) != 2 or op is None or "Assign" in op or op == "Comma":
            return None
        a, b = fprint(kk[0], d + 1), fprint(kk[1], d + 1)
        return None if a is None or b is None else ("b", op, a, b)
    return None


def idents(c, out=None):
    """The variable and member names an expression reads (not the called functions)."""
    if out is None:
        out = set()
    if c.kind == K.DECL_REF_EXPR and c.referenced is not None and c.referenced.kind in (K.VAR_DECL, K.PARM_DECL):
        out.add(c.spelling)
    elif c.kind == K.MEMBER_REF_EXPR:
        out.add(c.spelling)
    for x in c.get_children():
        if x.kind != K.TYPE_REF:
            idents(x, out)
    return out


def pure_local(c):
    """An expression made of local variables, parameters and constants only (no member, pointer, subscript or call)."""
    c = peel_implicit(c)
    if c is None:
        return False
    if fold(c) is not None:
        return True
    if c.kind == K.DECL_REF_EXPR:
        r = c.referenced
        return r is not None and (r.kind == K.PARM_DECL or local_var(r))
    if c.kind in (K.CSTYLE_CAST_EXPR, K.UNARY_OPERATOR, K.BINARY_OPERATOR):
        if c.kind == K.UNARY_OPERATOR and unop(c) in ("*", "&", "++", "--", "post++", "post--"):
            return False
        return all(pure_local(x) for x in kids_expr(c))
    return False


class FnInfo:
    """The preorder of a function body with what the guard check needs: parents, children, subtree ends, the writes, the calls, the labels (all as
    indexes of the preorder: the offsets of a macro expansion cannot order the nodes of one expansion)."""

    def __init__(self, body):
        self.nodes, self.idx, self.par, self.kids, self.last, self.kind, self.pos = [], {}, [], [], [], [], []
        self._collect(body, -1, 0)
        self.writes, self.calls, self.addr, self.jumps = [], [], [], []
        for i, c in enumerate(self.nodes):
            k = self.kind[i]
            if k == K.BINARY_OPERATOR and binop(c) == "Assign" or k == K.COMPOUND_ASSIGNMENT_OPERATOR:
                kk = kids_expr(c)
                self.writes.append((i, idents(kk[0]) if kk else set()))
            elif k == K.UNARY_OPERATOR:
                op = unop(c)
                if op in ("++", "--", "post++", "post--", "&"):
                    kk = kids_expr(c)
                    if kk:
                        (self.writes if op != "&" else self.addr).append((i, idents(kk[0])))
            elif k == K.VAR_DECL:
                self.writes.append((i, {c.spelling}))
            elif k == K.CALL_EXPR:
                self.calls.append(i)
            elif k in JUMPS:
                self.jumps.append(i)
        self.w_idx = [w[0] for w in self.writes]
        self.fp, self.atoms, self.early = {}, {}, {}

    def _collect(self, c, par, pos):
        i = len(self.nodes)
        self.nodes.append(c)
        self.idx[c] = i
        self.par.append(par)
        self.kind.append(c.kind)
        self.pos.append(pos)
        self.kids.append([])
        self.last.append(i)
        if par >= 0:
            self.kids[par].append(i)
        for n, x in enumerate(c.get_children()):
            self._collect(x, i, n)
        self.last[i] = len(self.nodes) - 1

    def chain(self, i):
        while i >= 0:
            yield i
            i = self.par[i]

    def between(self, lst, lo, hi):
        """The entries of a list sorted by index (writes, calls) whose index is in [lo, hi]."""
        a, b = bisect.bisect_left(lst, lo), bisect.bisect_right(lst, hi)
        return range(a, b)


def cond_atoms(cond, truth):
    """[(fingerprint, relation, constant)] a condition gives when it is `truth`: comparisons of an expression with a constant, through `!`, `&&` (true)
    and `||` (false); a bare expression is `!= 0` / `== 0`."""
    c = peel_implicit(cond)
    if c is None:
        return []
    if c.kind == K.UNARY_OPERATOR and unop(c) == "!":
        kk = kids_expr(c)
        return cond_atoms(kk[0], not truth) if len(kk) == 1 else []
    if c.kind == K.BINARY_OPERATOR:
        op = binop(c)
        kk = kids_expr(c)
        if len(kk) != 2:
            return []
        if op == "LAnd":
            return cond_atoms(kk[0], True) + cond_atoms(kk[1], True) if truth else []
        if op == "LOr":
            return [] if truth else cond_atoms(kk[0], False) + cond_atoms(kk[1], False)
        if op in ("EQ", "NE", "LT", "LE", "GT", "GE"):
            fa, fb = fold(kk[0]), fold(kk[1])
            if (fa is None) == (fb is None):
                return []
            rel = REL_NAME[op]
            if fb is not None:
                operand, const = kk[0], fb
            else:
                operand, const, rel = kk[1], fa, REL_FLIP[rel]
            f = fprint(operand)
            if f is None:
                return []
            return [(f, rel if truth else REL_NEG[rel], const)]
        return []
    f = fprint(c)
    return [] if f is None or f[0] == "k" else [(f, "ne" if truth else "eq", 0)]


def exits(stmt):
    """`return`, or a block that ends in a `return`."""
    if stmt is None:
        return False
    if stmt.kind == K.RETURN_STMT:
        return True
    if stmt.kind == K.COMPOUND_STMT:
        kk = list(stmt.get_children())
        return bool(kk) and exits(kk[-1])
    return False


def fp_at(fa, i):
    if i not in fa.fp:
        fa.fp[i] = fprint(fa.nodes[i])
    return fa.fp[i]


def atoms_at(fa, cond, truth):
    if (cond, truth) not in fa.atoms:
        fa.atoms[(cond, truth)] = cond_atoms(fa.nodes[cond], truth)
    return fa.atoms[(cond, truth)]


def early_exits(fa, p):
    """For a block: [(position of the statement, the condition's index, the statement's last index)] of `if (cond) return ...;` statements."""
    if p not in fa.early:
        out = []
        for s in fa.kids[p]:
            sk = fa.kids[s]
            if fa.kind[s] == K.IF_STMT and len(sk) == 2 and exits(fa.nodes[sk[1]]):
                out.append((fa.pos[s], sk[0], fa.last[s]))
        fa.early[p] = out
    return fa.early[p]


def kills_for(leaf, ctx):
    """The (relation, constant) pairs that hold for the value of `leaf` where it is read (a tuple, empty when nothing dominates it)."""
    fa = ctx.fa
    li = fa.idx.get(leaf) if fa is not None and leaf is not None else None
    if li is None:
        return ()
    guards = []          # (condition index, truth, span start index, same-expression, scope child index)
    child, p = li, fa.par[li]
    while p >= 0:
        kk, pk = fa.kids[p], fa.kind[p]
        if pk == K.IF_STMT and len(kk) >= 2:
            if child == kk[1]:
                guards.append((kk[0], True, fa.last[kk[0]] + 1, False, child))
            elif len(kk) > 2 and child == kk[2]:
                guards.append((kk[0], False, fa.last[kk[0]] + 1, False, child))
        elif pk == K.CONDITIONAL_OPERATOR and len(kk) == 3:
            if child == kk[1]:
                guards.append((kk[0], True, fa.last[kk[0]] + 1, True, child))
            elif child == kk[2]:
                guards.append((kk[0], False, fa.last[kk[0]] + 1, True, child))
        elif pk == K.BINARY_OPERATOR and len(kk) == 2 and child == kk[1] and binop(fa.nodes[p]) in ("LAnd", "LOr"):
            guards.append((kk[0], binop(fa.nodes[p]) == "LAnd", fa.last[kk[0]] + 1, True, child))
        elif pk == K.WHILE_STMT and len(kk) == 2 and child == kk[1]:
            guards.append((kk[0], True, fa.last[kk[0]] + 1, False, child))
        elif pk == K.COMPOUND_STMT:
            for pos, cond, slast in early_exits(fa, p):
                if pos < fa.pos[child]:
                    guards.append((cond, False, slast + 1, False, child))
        child, p = p, fa.par[p]
    if not guards:
        return ()
    lp = fp_at(fa, li)
    if lp is None:
        return ()
    preds = set()
    anc = None
    for cond, truth, start, same, scope in guards:
        atoms = [a for a in atoms_at(fa, cond, truth) if a[0] == lp]
        if not atoms:
            continue
        if anc is None:
            leaf_c = fa.nodes[li]
            ids, local = idents(leaf_c), pure_local(leaf_c)
            anc = set(fa.chain(li))
        end = li
        for x in fa.chain(li):          # a loop inside the guarded part: a write after the use reaches the next iteration
            if x == scope:
                break
            if fa.kind[x] in LOOPS:
                end = max(end, fa.last[x])
        ok = not any(start <= j <= end and j not in anc for j in fa.jumps)
        if ok:
            ws = [fa.writes[n] for n in fa.between(fa.w_idx, start, end)]
            ok = not any(j not in anc and (ids & w) for j, w in ws)
        if ok and local:
            ok = not any(ids & a for _, a in fa.addr)
        elif ok:
            cs = [fa.calls[n] for n in fa.between(fa.calls, start, end)]
            ok = all(j in anc or fp_at(fa, j) == lp for j in cs)
            if ok and lp[0] == "c":                # a call leaf (a getter read twice in one clamp): only in one expression, with no write at all
                ok = same and not any(fa.w_idx[n] not in anc for n in fa.between(fa.w_idx, start, end))
        if ok:
            preds.update((rel, cv) for _, rel, cv in atoms)
    return tuple(sorted(preds))


def killed(v, kills, t):
    """True when the value `v` of a node of integer type `t` contradicts one of the relations the guards give (compared as C compares: an
    unsigned 32-bit or wider node converts the constant, anything narrower is promoted to int)."""
    for rel, c in kills:
        cc = conv(c, t[0], False) if t and not t[1] and t[0] >= 32 else c
        holds = {"eq": v == cc, "ne": v != cc, "lt": v < cc, "le": v <= cc, "gt": v > cc, "ge": v >= cc}[rel]
        if not holds:
            return True
    return False



def analyse(fd, rel, facts):
    name = fd.spelling
    ctx = Ctx(rel, name)
    key = callee_key(fd)
    params = list(fd.get_arguments())
    for i, p in enumerate(params):
        t, _ = elem_vt(p.type)
        pn = "L:%s:%s:%s" % (rel, name, p.spelling)
        if t is not None:
            facts["ncls"][pn] = t
            facts["ncls"]["P:%s:%d" % (key, i)] = t
            facts["edges"].append(("P:%s:%d" % (key, i), pn, (), ()))
    body = next((k for k in fd.get_children() if k.kind == K.COMPOUND_STMT), None)
    if body is None:
        return
    ctx.fa = FnInfo(body)
    nodes = ctx.fa.nodes
    cmps = set()                  # nodes a relational test or a switch names: every value is covered
    eqs = set()                   # (node, constant) of `x == c`, `x != c`, `if (x)` (c = 0): only that value is covered
    first_seed = len(facts["seeds"])
    updated = set()          # locals that are counted (`i++`, `n += 2`): a constant they start from is no marker (strlen's `n = -1; do n++`)

    def put_seed(dst, v, kind, line):
        facts["seeds"].append((dst, v, kind, rel, name, line))

    def feed(dst, rhs, line, miss=False):
        """`dst` (a node (id, vt, short)) takes the value of the integer expression `rhs`."""
        if not dst[0].startswith("P:"):
            facts["ncls"][dst[0]] = dst[1]       # a parameter node has the type of the definition's parameter, not of the argument
        for t in terms(rhs, ctx):
            if t[0] == "range":
                put_seed(dst[0], t[1], "range", line)
            elif t[0] == "lit":
                kind = seed_kind(t[1])
                if kind is None and miss:
                    kind = "miss"
                if kind:
                    put_seed(dst[0], t[1], kind, line)
            else:
                if t[1][0] != dst[0] or t[2]:
                    facts["edges"].append((t[1][0], dst[0], t[2], kills_for(t[3], ctx)))
                    facts["ncls"].setdefault(t[1][0], t[1][1])

    def feed_ptr(dst, rhs):
        for n, both in ptr_nodes(rhs, ctx):
            if n[0] != dst[0]:
                facts["edges"].append((n[0], dst[0], (), ()))
                if both:
                    facts["edges"].append((dst[0], n[0], (), ()))
                facts["ncls"].setdefault(n[0], n[1])
                facts["ncls"].setdefault(dst[0], dst[1])
    # a search loop: a loop that holds a `return`; a constant returned after the end of one is the "not found" value
    loop_ends = []
    for c in nodes:
        if c.kind in LOOPS:
            if any(x.kind == K.RETURN_STMT for x in _walk(c)):
                loop_ends.append(c.extent.end.line)
    for c in nodes:
        k = c.kind
        if k in (K.IF_STMT, K.WHILE_STMT, K.CONDITIONAL_OPERATOR) or (k == K.UNARY_OPERATOR and unop(c) == "!") or \
                (k == K.BINARY_OPERATOR and binop(c) in ("LAnd", "LOr")):
            # a bare `if (x)` / `!x` / `x && y`: a test of 0
            kk = kids_expr(c)
            conds = kk[:1] if k in (K.IF_STMT, K.WHILE_STMT, K.CONDITIONAL_OPERATOR, K.UNARY_OPERATOR) else kk
            for cond in conds:
                p0 = cond
                while p0 is not None and p0.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR) and len(kids_expr(p0)) == 1:
                    p0 = kids_expr(p0)[0]
                n0 = node_of(p0, ctx) if p0 is not None and p0.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR,
                                                                         K.CALL_EXPR) else None
                if n0:
                    eqs.add((n0[0], 0))
        if k == K.IF_STMT:
            lower_bounds(c, ctx)
    for c in nodes:
        k = c.kind
        line = c.location.line
        if k == K.BINARY_OPERATOR:
            op = binop(c)
            kk = kids_expr(c)
            if len(kk) != 2:
                continue
            if op in REL_OPS or op in EQ_OPS:
                for i in (0, 1):
                    other = fold(kk[1 - i])
                    if op in REL_OPS and other == 0 and (cls_u(kk[i]) and (op in ("LT", "GE") if i == 0 else op in ("GT", "LE"))):
                        continue        # `u < 0`, `u >= 0` of an unsigned operand: a tautology, not a guard
                    if op in EQ_OPS and other is not None:
                        eqs.update((n, other) for n in compare_nodes(kk[i], ctx))
                        cc = cast_compare(kk[i], ctx)
                        if cc:
                            eqs.add((cc[0], other, cc[1]))
                    else:
                        cmps.update(compare_nodes(kk[i], ctx))
            elif op == "Assign":
                lhs = kk[0]
                n = node_of(lhs, ctx)
                if n:
                    seq = canon(lhs.type).kind in (TK.POINTER, TK.CONSTANTARRAY)
                    if vt(lhs.type) is not None:
                        feed(n, kk[1], line)
                    elif seq:
                        feed_ptr(n, kk[1])
            elif op in ("Shl", "Shr"):
                shift_sink(c, kk, ctx, facts, line, op)
            elif op in ("Add", "Sub"):
                ptr_sink(c, kk, ctx, facts, line)
        elif k == K.COMPOUND_ASSIGNMENT_OPERATOR:
            kk = kids_expr(c)
            op = binop(c)
            if kk:
                un = node_of(kk[0], ctx)
                if un and un[0].startswith("L:") and op not in ("ShlAssign", "ShrAssign", "OrAssign", "AndAssign", "XorAssign"):
                    updated.add(un[0])
            if len(kk) == 2 and op in ("ShlAssign", "ShrAssign"):
                shift_sink(c, kk, ctx, facts, line, "Shl" if op == "ShlAssign" else "Shr")
            elif len(kk) == 2 and op in ("AddAssign", "SubAssign"):
                ptr_sink(c, kk, ctx, facts, line)
        elif k == K.VAR_DECL:
            inits = [x for x in c.get_children() if x.kind not in (K.TYPE_REF, K.INIT_LIST_EXPR, K.UNEXPOSED_ATTR)]
            if inits and local_var(c) and canon(c.type).kind != TK.CONSTANTARRAY:
                t, seq = elem_vt(c.type)
                if t is not None:
                    dst = ("L:%s:%s:%s" % (rel, name, c.spelling), t, c.spelling)
                    if seq:
                        feed_ptr(dst, inits[-1])
                    else:
                        feed(dst, inits[-1], line)
        elif k == K.CALL_EXPR:
            kk = kids_expr(c)
            ce = kk[0] if kk else None
            while ce is not None and ce.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR) and len(kids_expr(ce)) == 1:
                ce = kids_expr(ce)[0]
            if ce is not None and ce.kind == K.DECL_REF_EXPR and ce.referenced is not None and ce.referenced.kind == K.FUNCTION_DECL:
                for j, a in enumerate(kk[1:]):
                    pn = pnode(ce.referenced, j)
                    ta = vt(a.type)
                    if ta is not None:
                        feed((pn, ta, "arg%d" % j), a, line)
                    elif canon(a.type).kind in (TK.POINTER, TK.CONSTANTARRAY):
                        for n, both in ptr_nodes(a, ctx):
                            facts["edges"].append((n[0], pn, (), ()))
                            facts["ncls"].setdefault(n[0], n[1])
                            if both:
                                facts["edges"].append((pn, n[0], (), ()))
        elif k == K.RETURN_STMT:
            kk = kids_expr(c)
            rt = vt(fd.result_type)
            if kk and rt is not None:
                miss = any(line > e for e in loop_ends)
                feed(("R:" + key, rt, name + "()"), kk[0], line, miss=miss)
                if any(t[0] == "lit" for t in terms(kk[0], ctx)):
                    facts["rets"][key]["lit"] = True
                if fold(kk[0]) is None:
                    leaf = leaf_domain(kk[0], ctx)
                    if leaf:
                        facts["rets"][key]["dom"].append(leaf)
        elif k == K.UNARY_OPERATOR:
            kk = kids_expr(c)
            if len(kk) == 1 and vt(c.type) is not None and unop(c) in ("++", "--", "post++", "post--"):
                un = node_of(kk[0], ctx)
                if un and un[0].startswith("L:"):
                    updated.add(un[0])
        elif k == K.SWITCH_STMT:
            kk = kids_expr(c)
            if kk:
                cmps.update(compare_nodes(kk[0], ctx))
        elif k == K.ARRAY_SUBSCRIPT_EXPR:
            kk = kids_expr(c)
            if len(kk) == 2:
                subscript_sink(c, kk, ctx, facts, line)
    if updated:
        facts["seeds"][first_seed:] = [x for x in facts["seeds"][first_seed:] if x[0] not in updated]
    facts["fns"].append((rel, name, sorted(cmps), sorted(eqs)))


def lower_bounds(c, ctx):
    """`if (x >= C) { ... }`, `if (x < C) {...} else { ... }`, `if (x < C) return;` then the rest: the nodes the branch knows a lower bound of
    (conjuncts of `&&` count). Appended to ctx.lbs as (node, C, start offset, end offset)."""
    kk = kids_expr(c)
    if len(kk) < 2:
        return

    def conj(x):
        while x is not None and x.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR) and len(kids_expr(x)) == 1:
            x = kids_expr(x)[0]
        if x is not None and x.kind == K.BINARY_OPERATOR and binop(x) == "LAnd":
            return [y for z in kids_expr(x) for y in conj(z)]
        return [x] if x is not None else []

    def bound(x, want):
        """The lower bound C a comparison conjunct gives (want 'then': the condition holds; 'else': it does not), as (node id, C) or None."""
        if x.kind != K.BINARY_OPERATOR or binop(x) not in REL_OPS:
            return None
        op, ops = binop(x), kids_expr(x)
        if len(ops) != 2:
            return None
        for i in (0, 1):
            cv = fold(ops[1 - i])
            if cv is None:
                continue
            ts = [t for t in terms(ops[i], ctx) if t[0] == "node"]
            if len(ts) != 1 or any(o[0] != "c" for o in ts[0][2]):
                continue
            eff = op if i == 0 else {"LT": "GT", "GT": "LT", "LE": "GE", "GE": "LE"}[op]       # the comparison as `x OP c`
            if want == "else":
                eff = {"LT": "GE", "LE": "GT", "GT": "LE", "GE": "LT"}[eff]
            if eff in ("GE", "GT"):
                return ts[0][1][0], cv + (1 if eff == "GT" else 0)
        return None
    then = kk[1]
    els = kk[2] if len(kk) > 2 else None
    cond = kk[0]
    for x in conj(cond):
        b = bound(x, "then")
        if b:
            ctx.lbs.append((b[0], b[1], then.extent.start.offset, then.extent.end.offset))
    if len(conj(cond)) == 1:
        b = bound(conj(cond)[0], "else")
        if b:
            if els is not None:
                ctx.lbs.append((b[0], b[1], els.extent.start.offset, els.extent.end.offset))
            if any(x.kind == K.RETURN_STMT for x in ([then] + list(then.get_children()))):
                ctx.lbs.append((b[0], b[1], c.extent.end.offset, 1 << 60))        # the rest of the function (and of the file)


def _walk(c):
    yield c
    for k in c.get_children():
        yield from _walk(k)


def cls_u(c):
    t = vt(c.type)
    return t is not None and not t[1]


def leaf_domain(c, ctx):
    """(vt, how) of the leaf of a returned non-constant expression: how = param / data / call / expr."""
    while c is not None and c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR) and len(kids_expr(c)) == 1:
        c = kids_expr(c)[0]
    if c is None:
        return None
    t = vt(c.type)
    if t is None:
        return None
    if c.kind == K.DECL_REF_EXPR and c.referenced is not None and c.referenced.kind == K.PARM_DECL:
        return (t, "param")
    if c.kind in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR, K.DECL_REF_EXPR):
        return (t, "data")
    if c.kind == K.CALL_EXPR:
        return (t, "call")
    return (t, "expr")


def add_sink(facts, kind, bound, table, e, ctx, line, stride, lbound=0):
    """`lbound` is the extent the audit knew before r810 (a subscript whose base is an array expression that did not decay); `bound` adds the
    extent of an array behind the decay cast. The two are equal for anything but a subscript of an array."""
    if lbound == 0:
        lbound = bound
    for t in terms(e, ctx):
        if t[0] == "range":
            facts["sinks"].append(dict(kind=kind, bound=bound, lbound=lbound, table=table, node=None, short=t[2], vt=None, ops=(), rangev=t[1],
                                       file=ctx.rel, fn=ctx.fn, line=line, stride=stride, kills=()))
        elif t[0] == "node":
            facts["sinks"].append(dict(kind=kind, bound=bound, lbound=lbound, table=table, node=t[1][0], short=t[1][2], vt=t[1][1], ops=t[2],
                                       file=ctx.rel, fn=ctx.fn, line=line, stride=stride, kills=kills_for(t[3], ctx)))
            facts["ncls"].setdefault(t[1][0], t[1][1])


def subscript_sink(c, kk, ctx, facts, line):
    base, idx = kk
    tb = canon(base.type)
    lbound = 0
    if tb.kind == TK.CONSTANTARRAY:
        bound, ti = tb.element_count, tb
    elif tb.kind in (TK.POINTER, TK.INCOMPLETEARRAY):
        bound, ti = None, tb
        lbound = None
        inner = peel_implicit(base)          # `table[i]`: the base is the table behind the array-to-pointer decay
        ta = canon(inner.type) if inner is not None else None
        if ta is not None and ta.kind == TK.CONSTANTARRAY and ta.element_count >= 2:
            bound = ta.element_count
    else:
        return
    if vt(idx.type) is None:
        return
    pointee = canon(ti.get_pointee() if ti.kind == TK.POINTER else ti.element_type)
    try:
        stride = max(1, pointee.get_size())
    except Exception:
        stride = 1
    add_sink(facts, "idx", bound, base_name(base), idx, ctx, line, stride, lbound)


def ptr_sink(c, kk, ctx, facts, line):
    a, b = kk
    ta, tb = canon(a.type), canon(b.type)
    pa = ta.kind in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY)
    pb = tb.kind in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY)
    if pa == pb:
        return
    base, idx, tp = (a, b, ta) if pa else (b, a, tb)
    if vt(idx.type) is None:
        return
    pointee = canon(tp.get_pointee() if tp.kind == TK.POINTER else tp.element_type)
    try:
        stride = max(1, pointee.get_size())
    except Exception:
        stride = 1
    add_sink(facts, "idx", None, base_name(base), idx, ctx, line, stride)


def shift_sink(c, kk, ctx, facts, line, op):
    lhs, cnt = kk
    w = vt(c.type) if c.kind == K.BINARY_OPERATOR else vt(lhs.type)
    if w is None or vt(cnt.type) is None or fold(cnt) is not None:
        return
    # the bound of a shift: (width of the promoted left operand, "L"/"R", signed)
    add_sink(facts, "shl", (max(w[0], 32), "L" if op == "Shl" else "R", w[1]), "<<" if op == "Shl" else ">>", cnt, ctx, line, 0)


def file_scan(tu, path):
    facts = {"seeds": [], "edges": [], "sinks": [], "fns": [], "ncls": {}, "rets": defaultdict(lambda: {"lit": False, "dom": []})}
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
    facts["rets"] = {a: b for a, b in facts["rets"].items()}
    return facts


def load_triage(path):
    if not path or not Path(path).exists():
        return []
    out = json.loads(Path(path).read_text())
    for e in out:
        if not e.get("why"):
            sys.exit(f"{path}: an entry without `why`: {e}")
        if not any(k in e for k in ("file", "fn", "src")):
            sys.exit(f"{path}: an entry that names no file, function or source: {e}")
    return out


def offending(kind, bound, vtype, e):
    """An effective index / count `e` that makes the two targets disagree.
    Index: outside the table (below it, past its extent, or 2^31 and up for a table of unknown extent: a zero-extended -1).
    Shift count (PowerPC `slw`/`srw` take the count modulo 64 and give 0 for 32..63, AArch64 takes it modulo the width): a 32-bit shift differs
    when `e & 63 >= 32`; a 64-bit left or unsigned shift (`__shl2i`, `__shr2u` of the runtime, read in build/GFZE01/asm/dol/runtime/runtime.s) is
    modulo 64 on both targets and never differs; `__shr2i` (signed 64-bit right) differs for a negative count or one of 64 and up."""
    if kind == "shl":
        bits, d, sg = bound
        if bits == 32:
            return (e & 63) >= 32
        return d == "R" and sg and (e < 0 or e >= 64)
    if e < 0:
        return True
    if bound is not None:
        return e >= bound
    return e >= 1 << 31


def domain_offending(kind, bound, ops, dom_vt):
    """The domain of a type (every value of it) against the sink: True when some value goes out of range (unproved rows)."""
    bits, signed = dom_vt
    lo, hi = (-(1 << (bits - 1)), (1 << (bits - 1)) - 1) if signed else (0, (1 << bits) - 1)
    if any(op[0] in ("add", "neg") and (op[1] if op[0] == "add" else 1) < 0 for op in ops):
        return False
    elo, ehi = apply_ops(lo, ops), apply_ops(hi, ops)
    return offending(kind, bound, None, min(elo, ehi)) or offending(kind, bound, None, max(elo, ehi))


def main():
    argv = sys.argv[1:]
    pos = _only.positional(sys.argv)
    only = _only.value(argv)      # the report only: a marker reaches a table through callers of other files
    files = [str(C.ROOT / f) for f in C.source_files(_only.read_all(argv))]
    if pos:
        known = [f for f in files if any(f.endswith(p) for p in pos)]
        files = known + [str((C.ROOT / p).resolve()) for p in pos if not any(f.endswith(p) for f in known)]
    seeds, edges, sinks, ncls, fsum = [], [], [], {}, defaultdict(lambda: {"lit": False, "dom": []})
    rel_guard, eq_guard = defaultdict(set), defaultdict(lambda: defaultdict(set))     # (file, fn) -> nodes; (file, fn) -> {node: constants}
    if opt("--from-raw"):
        results = pickle.loads(Path(opt("--from-raw")).read_bytes())
    else:
        results = list(C.scan(files, file_scan, label="files", cache=True))
        if opt("--raw"):
            Path(opt("--raw")).write_bytes(pickle.dumps(results))
    for r in results:
        seeds.extend(r["seeds"])
        edges.extend(r["edges"])
        sinks.extend(r["sinks"])
        ncls.update(r["ncls"])
        for f, fn, ns, eqs in r["fns"]:
            rel_guard[(f, fn)].update(ns)
            for e in eqs:
                if len(e) > 2 and LEGACY:
                    continue
                eq_guard[(f, fn)][e[0]].add((e[1], e[2] if len(e) > 2 else ()))
        for key, d in r["rets"].items():
            fsum[key]["lit"] |= d["lit"]
            fsum[key]["dom"].extend(d["dom"])
    # a local that its own function tests is a guard for the values the test covers: every value for a relational test or a switch, the
    # constants of `==` / `!=` / `if (x)` for an equality test (a test against -1 does not cover -9)
    lrel = {n for ns in rel_guard.values() for n in ns if n.startswith("L:")}
    leq = defaultdict(set)
    for m in eq_guard.values():
        for n, cs in m.items():
            if n.startswith("L:"):
                leq[n] |= cs
    tested = {n for ns in rel_guard.values() for n in ns if not n.startswith("L:")}      # carriers some function compares
    tested |= {n for m in eq_guard.values() for n in m if not n.startswith("L:")}

    def eqm(c, ops, v, t):
        """The test `node == c` (through the casts `ops`) holds for the value `v`: a cast-free test converts the constant to the node's type, a test
        written with an explicit cast compares the value after the casts."""
        if ops:
            w = apply_ops(v, ops)
            fin = ops[-1]
            return w == (conv(c, fin[1], False) if fin[1] >= 32 and not fin[2] else c)
        return (conv(c, *t) if t else c) == v

    def covers1(node, v, fnkey):
        if node in rel_guard.get(fnkey, ()):
            return True
        t = ncls.get(node)
        return any(eqm(c, ops, v, t) for c, ops in eq_guard.get(fnkey, {}).get(node, ()))

    def absorbed(node, v):
        if not node.startswith("L:"):
            return False
        if node in lrel:
            return True
        t = ncls.get(node)
        return any(eqm(c, ops, v, t) for c, ops in leq.get(node, ()))
    succ = defaultdict(list)
    pred = defaultdict(set)
    copies = defaultdict(list)       # node -> [(local, ops)] of the locals / parameters it is copied into: `slot = racer->unk_475; if (slot != -1)`
    for a, b, ops, kills in edges:
        if LEGACY and any(o[0] == "mod" for o in ops):
            continue
        succ[a].append((b, ops, () if LEGACY else kills))
        pred[b].add(a)
        if b.startswith("L:") and all(o[0] == "c" for o in ops):
            copies[a].append((b, ops))

    def covers(node, v, fnkey):
        """The function `fnkey` tests `node`, or a local it copied the value into, in a way that covers the value `v`."""
        if covers1(node, v, fnkey):
            return True
        pre = "L:%s:%s:" % fnkey
        for b, ops in copies.get(node, ()):
            if b.startswith(pre):
                w = apply_ops(v, ops)
                t = ncls.get(b)
                if covers1(b, conv(w, *t) if t else w, fnkey):
                    return True
        return False
    # value sets: {node: {value: (seed, parent)}}; a value is held as its node's type holds it
    vals = defaultdict(dict)
    order = {"neg": 0, "range": 1, "mark": 2, "miss": 3}
    q = deque()
    for dst, v, kind, f, fn, line in sorted(seeds, key=lambda s: (order[s[2]],) + tuple(map(str, s))):
        t = ncls.get(dst)
        v = conv(v, *t) if t else v
        if v not in vals[dst] and len(vals[dst]) < MAXSET:
            vals[dst][v] = ((kind, f, fn, line), None)
            q.append((dst, v))
    while q:
        n, v = q.popleft()
        if absorbed(n, v):
            continue
        for m, ops, kills in succ.get(n, ()):
            if kills and killed(v, kills, ncls.get(n)):
                continue            # a test of this very use excludes the value (r810)
            w = apply_ops(v, ops)
            t = ncls.get(m)
            if t:
                w = conv(w, *t)
            if abs(w) > MAXABS and not (w == conv(-1, *t) if t else False) and w not in MARKS:
                continue
            d = vals[m]
            if w not in d and len(d) < MAXSET:
                d[w] = (vals[n][v][0], (n, v))
                q.append((m, w))

    def chain(n, v):
        out = []
        while len(out) < 12:
            out.append(n)
            p = vals[n][v][1]
            if p is None:
                break
            n, v = p
        return out[::-1]

    def lookups(node, fnpre):
        """The result nodes `R:f` a sink node is a copy of within its own function (the node itself, or locals assigned from it)."""
        out, seen, qq = [], {node}, deque([node])
        while qq:
            x = qq.popleft()
            if x.startswith("R:"):
                out.append(x[2:])
                continue
            for y in pred.get(x, ()):
                if y not in seen and (y.startswith("R:") or y.startswith(fnpre)):
                    seen.add(y)
                    qq.append(y)
        return out
    triage = [] if "--no-triage" in argv else load_triage(opt("--triage", str(TRIAGE)))
    rows, seen_rows = [], {}
    rk = {"high": 0, "med": 1, "low": 2, "guarded": 3, "triaged": 4}
    what = {"neg": "negative", "range": "lower bound of its guard", "mark": "marker", "miss": "not-found value"}
    n64 = 0
    for s in sinks:
        if LEGACY:
            if any(o[0] == "mod" for o in s["ops"]):
                continue
            s = dict(s, bound=s.get("lbound", s["bound"]), kills=())
        node = s["node"]
        fnkey = (s["file"], s["fn"])
        short = s["short"]
        kind_cls = "S-shl" if s["kind"] == "shl" else "S-idx"
        cands = []          # (priority, value, effective, provenance, chain, covered)
        if node is None:   # `x - K` under `x >= C`, right in the sink
            e = s["rangev"]
            if offending(s["kind"], s["bound"], None, e):
                cands.append((1, e, e, ("range",) + (s["file"], s["fn"], s["line"]), [s["fn"]], False))
        else:
            d = vals.get(node, {})
            for v in sorted(d, key=lambda x: (order[d[x][0][0]], abs(x), x)):
                e = apply_ops(v, s["ops"])
                if s.get("kills") and killed(v, s["kills"], ncls.get(node)):
                    continue
                if offending(s["kind"], s["bound"], s["vt"], e):
                    cands.append((order[d[v][0][0]], v, e, d[v][0], None, covers(node, v, fnkey)))
        if cands:
            live = [c for c in cands if not c[5]]
            pick = (live or cands)[0]
            _, v, e, prov, ch, covered = pick
            if ch is None:
                ch = chain(node, v)
            if any(o[0] == "add" for o in s["ops"]) and node is not None and not offending(s["kind"], s["bound"], s["vt"], v):
                kind_cls = "S-off"
            if node is None:
                kind_cls = "S-off"
            hop = any(x.startswith(("M:", "G:")) for x in ch)
            designed = any(x in tested for x in ch)
            rank = "guarded" if not live else ("med" if hop else "high")
            where = "%s:%s:%d" % (prov[1], prov[2], prov[3])
            if prov[0] == "range":
                src = "`%s` can be %d: `x - K` where its guard leaves a lower bound below K (%s)" % (short, e, where)
            else:
                # the index the sink uses, not only the value of the node: a u32 holding 0xFFFFFFFF is a different index when the sink
                # zero-extends it (M-155 before CAR_SLOT) and when it sign-extends it (`(s32)`, the same sink after the fix)
                src = "%s %d at %s, index %d%s" % (what[prov[0]], v, where, e, " (zero-extended)" if e == v and e >= 1 << 31 else "")
            ev = dict(value=v, eff=e, kind=prov[0], src=src, path=ch, hop=hop, designed=designed,
                      others=sorted({"%s %d at %s:%s:%d, index %d%s" % (what[c[3][0]], c[1], c[3][1], c[3][2], c[3][3], c[2],
                                                                          " (the function tests it)" if c[5] else "") for c in cands}))
        else:
            if s["kind"] == "shl" and s["bound"][0] == 64 and not (s["bound"][1] == "R" and s["bound"][2]):
                n64 += 1
                continue
            if node is None or s["kind"] not in ("shl", "idx"):
                continue
            fns = lookups(node, "L:%s:%s:" % (s["file"], s["fn"]))
            dom = None
            for f in fns:
                fs = fsum.get(f)
                if fs and fs["lit"] and not any(o[0] == "add" and o[1] < 0 for o in s["ops"]):
                    for dv, how in fs["dom"]:
                        if how == "param" and dv[1] and domain_offending(s["kind"], s["bound"], s["ops"], dv):
                            dom = (f, dv, how)
                            break
                if dom:
                    break
            if not dom:
                continue
            guard = node in rel_guard.get(fnkey, ()) or bool(eq_guard.get(fnkey, {}).get(node))
            rank = "guarded" if guard else "low"
            ev = dict(value=None, eff=None, kind="domain", src="`%s()` returns its signed %d-bit parameter unchanged (and a constant on another path)" % (
                dom[0].rsplit(":", 1)[-1], dom[1][0]), path=[node], hop=False, designed=False, others=[])
        key = (s["file"], s["fn"], kind_cls, s["table"], short)
        row = seen_rows.get(key)
        if row is not None:
            others = sorted(set(row["others"]) | set(ev["others"]))
            if rk[rank] < rk[row["was"]] and row["rank"] != "triaged":
                row.update(rank=rank, was=rank, **ev)
            row["others"] = others
            continue
        why = None if rank == "guarded" else next((t["why"] for t in triage if t.get("file", s["file"]) == s["file"] and t.get("fn", s["fn"]) == s["fn"]
                    and t.get("class", kind_cls) == kind_cls and t.get("table", s["table"]) == s["table"]
                    and t.get("node", short) == short and (not t.get("src") or t["src"] in ev["src"])), None)
        row = dict(rank="triaged" if why else rank, was=rank, cls=kind_cls, file=s["file"], line=s["line"], fn=s["fn"], table=s["table"],
                   node=short, bound=s["bound"], stride=s["stride"], why=why, **ev)
        seen_rows[key] = row
        rows.append(row)
    rows.sort(key=lambda r: (rk[r["rank"]], r["file"], r["line"], r["fn"]))
    if only:
        rows = [r for r in rows if _only.keep(only, r["file"], r["fn"])]
    show = [r for r in rows if r["rank"] in ("high", "med") or "--all" in argv]
    for r in show:
        if r["cls"] == "S-shl":
            tgt = "`%s %s` (width %d)" % (r["table"], r["node"], r["bound"][0])
        else:
            tgt = "`%s[%s]`%s" % (r["table"], r["node"], " (%d entries)" % r["bound"] if r["bound"] else "")
        print("[%s] %s %s:%d %s: %s <- %s%s%s" % (
            r["rank"].upper(), r["cls"], r["file"], r["line"], r["fn"], tgt, r["src"],
            (" via member/global/array" + (", the carrier is compared elsewhere" if r["designed"] else "")) if r["hop"] else "",
            "\n    why: " + r["why"] if r["why"] else ""))
        if "--cands" in argv:
            for o in r["others"]:
                print("    candidate: " + o)
    cnt = {k: sum(1 for r in rows if r["rank"] == k) for k in rk}
    nopen = cnt["high"] + cnt["med"]
    print("%d row(s): %d high, %d med, %d unproved, %d guarded, %d triaged; %d sink(s), %d seed(s), %d node(s) with a value, "
          "%d 64-bit shift(s) equal on both targets" % (
              len(rows), cnt["high"], cnt["med"], cnt["low"], cnt["guarded"], cnt["triaged"], len(sinks), len(seeds), len(vals), n64))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(rows, indent=1))
    return 1 if "--check" in argv and nopen else 0


if __name__ == "__main__":
    sys.exit(main())
