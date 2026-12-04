#!/usr/bin/env python3
"""Numeric-semantics audit: operations the C standard leaves undefined or implementation-defined, where the
PowerPC (MWCC, the retail behaviour) and AArch64 (devkitA64 GCC, the port) give different results.

Built from the port's 0 km/h report: `(s32)` of an `f32` NaN is 0x80000000 on PowerPC (`fctiwz`) and 0 on AArch64
(`fcvtzs`); nothing else audited this kind of difference. Measured with the toolchains of this repository (MWCC
GC/1.2.5n `-O4,p`, devkitA64 GCC `-O2`, see the table below), which decides what is worth reporting:

  float -> int         PowerPC                                  AArch64 GCC                     differs
    s32 / s64 / long   fctiwz (saturates, NaN = 0x80000000)    fcvtzs (saturates, NaN = 0)     NaN only
    u32                call __cvt_fp2unsigned (negative, NaN    fcvtzu (negative, NaN = 0,      never (the port's
                       = 0, saturates at 2^32-1)                saturates)                      mwcc_runtime.c agrees)
    u8 / u16           fctiwz, the register keeps the whole     fcvtzu (negative = 0)           negative values wrap
                       word and the consumer truncates                                          (-1.0f -> 255) on PPC
    s8 / s16           fctiwz, truncated by the consumer        fcvtzs, truncated               never (NaN gives 0 on both)
  shifts               slw/srw/sraw take the count modulo 64    lsl/lsr/asr (w) modulo 32       count >= 32 or < 0
                       (count 32..63: 0, or the sign for sraw)
  int division         divw/divwu by 0: undefined (not probed:  sdiv/udiv by 0 = 0              signed x / 0 with x < 0;
                       the ISA leaves it open, Gekko is said to                                 `%` by 0 returns x on both
                       return -1 for a negative dividend, else 0)
  abs(INT_MIN)         INT_MIN                                  INT_MIN (neg wraps)             never (UB only for the optimizer)

Measured here as well: plain `char` is signed in MWCC (`extsb`), as the port's -fsigned-char makes it; `f32 + f32 + f32`
is `fadds` (single precision) on PowerPC, as in C on AArch64; `(u8)f` and `(u8)(s32)f` give the same bytes when the
result is stored (`stb`) and differ when it is returned (MWCC adds `clrlwi`), so `(u8)(s32)(x)` is the neutral portable
spelling only for stores; double -> float is IEEE on both (not reported).
Not covered, with the reason (each measured or read in the sources): `float` arithmetic (fused multiply-add is on
both sides, `-fp_contract on`; the rounding of a fused result can differ only where the two compilers fuse different
pairs, which is not a source property); the math library (the game calls its own `lbl_8006D0B4`-family functions
(src/dol/av/mathutil.c: host branch special-cases NaN/inf/zero), `__fabs` (fabs) and, in the retail MSL, a
handful of libm calls listed by `--libm`); `memcmp` (the port's callers compare with 0 only: --libm lists them).

Classes (rank: HIGH is reserved for a source that evidently diverges, MEDIUM for a plausible one, LOW for a case with
no evidence (listed by --all), SAME for a case the tables above prove identical on both targets: counted in the summary
line, never listed):
  N-f2i    a float/double converted to an integer (explicit cast, assignment, argument, return, initializer,
           comparison with an integer). HIGH: the result type differs on a value the source can evidently
           produce: a signed word fed by a NaN-prone expression (division by a variable that no visible test
           guards, acos/asin/atan2/pow/log/fmod/sqrt call) and used as an array index or printed; or an
           unsigned u8/u16 fed by a subtraction/negation/trigonometric value. MEDIUM: a signed word that can see a
           NaN (the source is an opaque float: call result, member, global, parameter) and is printed (a `%d`
           call argument, directly or through a local) or indexes an array, or is NaN-prone; an unsigned u8/u16
           from an opaque float. LOW: constant in range, u32, s8/s16, a source a visible test guards.
  N-shift  `<<`/`>>`/`<<=`/`>>=` whose count is not a constant below the promoted width. HIGH: `C - v` with C >= width
           (count 32 when v is 0), a constant count out of range. MEDIUM: any other variable count that is not
           masked (`& 31`), not the variable of a loop bounded by a constant and not tested before.
  N-div    signed integer `/` whose divisor is not a nonzero constant and is not tested before; MEDIUM when the
           dividend can be negative (a signed variable). `%`, unsigned and guarded divisions are LOW.
  N-ovf    a signed overflow test written with the wrapped sum (`a + b < a`): the optimizer removes it. HIGH.
  Every N-f2i row carries its recipe (`=> FZGX_F2S32(...)` or `(u8)FZGX_F2S32(...)`, with the include to add);
  `--fix-list` prints the exact `file:line:col old -> new` edits. The summary counts the sites already converted
  (`converted N`) and checks that every file spelling FZGX_F2S32 includes fzgx_numconv.h (`[N-include]` rows) before
  its first use. A store to a u8/u16 is neutral under MWCC; a return, or a function whose schedule shifts, may not
  be (measure with unitcheck; the device is `#ifdef __MWERKS__ plain #else portable #endif`; first try to prove the source bounded).
  N-abs    abs/labs/__abs of a signed 32-bit value (LOW: both targets return INT_MIN).
  N-libm   a call to a libm function or memcmp/qsort (`--libm`, LOW, listing only).
  N-const  a constant float expression out of the destination's range (MEDIUM).

Each finding carries the source text, the destination type, the sink (index, display, store, argument...) and the
reason. A cross-file note is added to an N-f2i row whose source is a call/member whose hex-suffixed name
(`unk_17C`, `f17C`) is assigned from a NaN-prone expression elsewhere in the tree (the member's retail offset is part of
the name in this code base): that is how fn_1_289B4's `f17C = 216.0 * (len / mass)` links to the HUD's `(s32)` of
fn_1_8652C's result in fn_1_CADC4.

Validation: the 0 km/h chain (`--only enemy_ctrl_b.c` reports fn_1_CADC4 and fn_1_CAEBC as N-f2i MEDIUM+, with the
note naming coli_b.c fn_1_289B4); counts per rank in the summary line.

Usage (from the repository root):
  python3 tools/portable/numconv_audit.py [--only SUBSTR] [--rev REV] [--all] [--libm] [--fix-list] [--jobs N]
        [--json OUT] [--md OUT] [--raw OUT.pickle | --from-raw IN.pickle] [FILE.c ...]
  --help          this text (no scan)
  --only SUBSTR   report findings whose file, function or text contains SUBSTR (the whole tree is still parsed)
  --rev REV       parse a git revision of src/ and include/ (validation on a pre-fix text); skips the scan cache
  --fix-list      print `file:line:col  old  ->  new` for every listed N-f2i row that has a portable spelling (no edit)
  --all           also print LOW rows (the JSON/Markdown outputs always hold every class except LOW counted rows)
  --raw/--from-raw  save the per-file facts / rank again without parsing (a whole-tree parse takes minutes)
The per-file facts are cached in .fzgx/portable/scan_cache (_clang.job_cached): a second run is instant.
Known false positives: an f32 that cannot be NaN for a reason outside the function (the HUD value above is one of
them if the mass is never 0); a guard the heuristic does not see (a clamp in another function, an earlier return);
a shift count bounded by the data (a table of small constants). Exit status is 0.
"""
import json
import multiprocessing
import os
import pickle
import re
import subprocess
import sys
import tempfile
from collections import defaultdict
from pathlib import Path

if "-h" in sys.argv or "--help" in sys.argv:
    print(__doc__)
    sys.exit(0)

sys.path.insert(0, str(Path(__file__).resolve().parent))
import ctypes  # noqa: E402

import _clang  # noqa: E402
from _clang import K, ci  # noqa: E402

TK = ci.TypeKind
ROOT = _clang.ROOT
sys.setrecursionlimit(20000)

lib = ci.conf.lib
lib.clang_Cursor_Evaluate.argtypes = [ci.Cursor]
lib.clang_Cursor_Evaluate.restype = ctypes.c_void_p
lib.clang_EvalResult_getKind.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsDouble.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsDouble.restype = ctypes.c_double
lib.clang_EvalResult_getAsLongLong.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsLongLong.restype = ctypes.c_longlong
lib.clang_EvalResult_dispose.argtypes = [ctypes.c_void_p]

BINOPS = {"Shl": "<<", "Shr": ">>", "Div": "/", "Rem": "%", "Sub": "-", "Add": "+", "Mul": "*", "ShlAssign": "<<=",
          "ShrAssign": ">>=", "DivAssign": "/=", "RemAssign": "%=", "Assign": "=", "LT": "<", "GT": ">", "LE": "<=",
          "GE": ">=", "EQ": "==", "NE": "!=", "And": "&", "Or": "|", "Xor": "^", "LAnd": "&&", "LOr": "||",
          "Comma": ",", "AddAssign": "+=", "SubAssign": "-=", "MulAssign": "*="}
NAN_CALLS = re.compile(r"^(sqrtf?|__frsqrte|acosf?|asinf?|atan2f?|powf?|logf?|log10f?|fmodf?|lbl_8006D(?:0E8|118)|"
                       r"mathutil_(?:acos|asin|atan2?)\w*|atan\w*|acos\w*|asin\w*)$")
SIGN_CALLS = re.compile(r"^(sinf?|cosf?|tanf?|atan2f?|atanf?|lbl_8006D\w+|mathutil_\w+|sin\w*|cos\w*|atan\w*)$")
LIBM = re.compile(r"^(sqrt|fabs|atan2|atan|acos|asin|floor|ceil|fmod|pow|sin|cos|tan|exp|log|log10|round|trunc|"
                  r"modf|ldexp|frexp|memcmp|qsort|strcmp)f?$")
ABS = {"abs", "labs", "__abs"}
DISPLAY_NAME = re.compile(r"printf|Print|Text|Digit|Disp|Draw|Font|Number|Num[A-Z]")
HEXNAME = re.compile(r"^(?:unk_|(?:f|fl|flt|h|b|w|d|v|p)(?=[0-9A-Fa-f]*[0-9]))([0-9A-Fa-f]{2,4})$")


# --------------------------------------------------------------------------- libclang helpers


def tinfo(t):
    """('f', size) | ('i', size, signed) | ('b',) | ('p',) | None for a canonical type."""
    c = t.get_canonical()
    k = c.kind
    if k in (TK.FLOAT, TK.DOUBLE, TK.LONGDOUBLE):
        return ("f", c.get_size())
    if k == TK.BOOL:
        return ("b",)
    if k in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
        return ("p",)
    if k == TK.ENUM:
        return ("i", 4, True)
    if TK.CHAR_U.value <= k.value <= TK.INT128.value:
        signed = k in (TK.CHAR_S, TK.SCHAR, TK.WCHAR, TK.SHORT, TK.INT, TK.LONG, TK.LONGLONG, TK.INT128)
        if k in (TK.CHAR_U, TK.UCHAR) and "char" == t.spelling.replace("const ", "").strip():
            signed = True     # plain char: the port compiles with -fsigned-char, as MWCC does
        return ("i", c.get_size(), signed)
    return None


def evaluate(c):
    """('i', value) | ('f', value) for a compile-time constant expression, else None."""
    try:
        r = lib.clang_Cursor_Evaluate(c)
    except Exception:
        return None
    if not r:
        return None
    try:
        k = lib.clang_EvalResult_getKind(r)
        if k == 1:
            return ("i", int(lib.clang_EvalResult_getAsLongLong(r)))
        if k == 2:
            return ("f", float(lib.clang_EvalResult_getAsDouble(r)))
    finally:
        lib.clang_EvalResult_dispose(r)
    return None


def kids(c):
    return [k for k in c.get_children() if k.kind not in (K.TYPE_REF, K.UNEXPOSED_ATTR)]


def strip(c, casts=True):
    """Skip parentheses and implicit casts (and, with `casts`, explicit casts) down to the operand."""
    while c is not None and (c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR) or (casts and c.kind == K.CSTYLE_CAST_EXPR)):
        ks = kids(c)
        if not ks:
            break
        c = ks[-1]
    return c


def binop(c):
    try:
        return BINOPS.get(c.binary_operator.name, c.binary_operator.name)
    except Exception:
        return None


def unminus(c):
    """True for a unary minus (the operator is the first token of the extent)."""
    if c.kind != K.UNARY_OPERATOR:
        return False
    for t in c.get_tokens():
        return t.spelling == "-"
    return False


def text(c, limit=90):
    s = " ".join(t.spelling for t in c.get_tokens())
    s = re.sub(r"\s+", " ", s)
    s = s.split(" # ")[0]
    return s if len(s) <= limit else s[:limit - 3] + "..."


def callee(c):
    n = c.spelling
    if n:
        return n
    for k in kids(c):
        k = strip(k)
        if k is not None and k.kind == K.DECL_REF_EXPR:
            return k.spelling
    return ""


def refs_of(e):
    """Names of the variables and members an expression reads."""
    out = set()
    for n in e.walk_preorder():
        if n.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR) and n.spelling:
            out.add(n.spelling)
    return out


def hexkey(name):
    m = HEXNAME.match(name or "")
    k = m.group(1).upper().lstrip("0") if m else None
    return k if k and len(k) >= 3 else None     # two digits collide across unrelated records


# --------------------------------------------------------------------------- per-function context


class Func:
    def __init__(self, fd):
        self.fd = fd
        self.conds = []        # (line, names)  every condition of the function, for "tested before"
        self.disp = set()      # names passed to a call that has a '%' string literal argument (displayed)
        self.index = set()     # names used as an array index
        self.bounded = set()   # loop variables bounded by a constant
        self.assigned = defaultdict(list)   # name -> [(line, nan_prone_text)]
        self.scan()

    def scan(self):
        for n in self.fd.walk_preorder():
            k = n.kind
            if k in (K.IF_STMT, K.WHILE_STMT, K.DO_STMT, K.FOR_STMT, K.CONDITIONAL_OPERATOR, K.SWITCH_STMT):
                ks = kids(n)
                cond = None
                if k in (K.IF_STMT, K.CONDITIONAL_OPERATOR) and ks:
                    cond = ks[0]
                elif k == K.WHILE_STMT and ks:
                    cond = ks[0]
                elif k == K.DO_STMT and ks:
                    cond = ks[-1]
                elif k == K.FOR_STMT and len(ks) >= 3:
                    cond = ks[1]
                elif k == K.SWITCH_STMT and ks:
                    cond = ks[0]
                if cond is not None:
                    self.conds.append((n.location.line, refs_of(cond), n.extent.end.line))
                    if k == K.FOR_STMT:
                        self.loop_bound(ks[1])
            elif k == K.CALL_EXPR:
                args = kids(n)[1:] if kids(n) and kids(n)[0].kind in (K.DECL_REF_EXPR, K.UNEXPOSED_EXPR) else kids(n)
                if any((a2 := strip(a)) is not None and a2.kind == K.STRING_LITERAL and "%" in a2.spelling
                       for a in args):
                    for a in args:
                        a2 = strip(a)
                        if a2 is not None and a2.kind == K.DECL_REF_EXPR:
                            self.disp.add(a2.spelling)
            elif k == K.ARRAY_SUBSCRIPT_EXPR:
                ks = kids(n)
                if len(ks) == 2:
                    for r in refs_of(ks[1]):
                        self.index.add(r)

    def loop_bound(self, cond):
        c = strip(cond, False)
        if c is None or c.kind != K.BINARY_OPERATOR or binop(c) not in ("<", "<=", "!="):
            return
        ks = kids(c)
        if len(ks) != 2:
            return
        v = evaluate(ks[1])
        if v and v[0] == "i" and v[1] <= 33:
            for r in refs_of(ks[0]):
                self.bounded.add(r)

    def tested(self, names, line, ancestors=True):
        """A condition at or before `line` (same function) mentions one of `names`."""
        if not names:
            return False
        for cl, cn, end in self.conds:
            if cl <= line and (names & cn) and (line - cl <= 60 or end >= line):
                return True
        return False


# --------------------------------------------------------------------------- analysis of one expression


def src_facts(e):
    """What can be read from a floating expression: constness, NaN-prone parts, sign evidence."""
    f = dict(const=None, div=[], divrefs=[], calls=[], nan_calls=[], sign_calls=[], sub=False, members=[], leaf="?",
             refs=[])
    f["const"] = evaluate(e)
    f["itv"] = itv(e)
    top = strip(e)
    if top is not None:
        if top.kind == K.DECL_REF_EXPR:
            f["leaf"] = "var:" + top.spelling
        elif top.kind == K.MEMBER_REF_EXPR:
            f["leaf"] = "member:" + top.spelling
        elif top.kind == K.CALL_EXPR:
            f["leaf"] = "call:" + callee(top)
        elif top.kind == K.ARRAY_SUBSCRIPT_EXPR:
            f["leaf"] = "elem"
        elif top.kind in (K.FLOATING_LITERAL, K.INTEGER_LITERAL):
            f["leaf"] = "const"
        elif top.kind == K.BINARY_OPERATOR:
            f["leaf"] = "expr"
            if binop(top) == "-":
                f["sub"] = True
        elif unminus(top):
            f["sub"] = True
            f["leaf"] = "expr"
        else:
            f["leaf"] = top.kind.name.lower()
        if top.kind == K.BINARY_OPERATOR and binop(top) == "+":
            for k in kids(top):
                k = strip(k)
                if k is not None and ((k.kind == K.BINARY_OPERATOR and binop(k) == "-") or unminus(k)):
                    f["sub"] = True
    for n in e.walk_preorder():
        k = n.kind
        if k == K.BINARY_OPERATOR and binop(n) == "/":
            ks = kids(n)
            if len(ks) == 2:
                dt = tinfo(n.type)
                if dt and dt[0] == "f":
                    v = evaluate(ks[1])
                    dv = strip(ks[1])
                    constish = dv is not None and dv.kind == K.DECL_REF_EXPR and (
                        dv.type.is_const_qualified() or "rodata" in dv.spelling)
                    if not (v and v[1] != 0) and not constish:
                        f["div"].append(text(ks[1], 40))
                        f["divrefs"].append(sorted(refs_of(ks[1])))
        elif k == K.CALL_EXPR:
            name = callee(n)
            f["calls"].append(name)
            if NAN_CALLS.match(name):
                f["nan_calls"].append(name)
            if SIGN_CALLS.match(name):
                f["sign_calls"].append(name)
        elif k == K.MEMBER_REF_EXPR:
            f["members"].append(n.spelling)
        elif k == K.DECL_REF_EXPR and n.spelling:
            f["refs"].append(n.spelling)
    return f


INF = float("inf")
SIN_CALLS = {"lbl_8006D188": (-1.0, 1.0)}
ABS_CALLS = {"__fabs", "__fabsf", "fabs", "fabsf", "labs", "__abs", "abs"}
NONNEG_CALLS = {"lbl_8006D0B4", "lbl_8006D0E8", "sqrt", "sqrtf"}


def itv(e):
    """(lo, hi, exact) bounds of a numeric expression from constants and the few calls whose range is known
    (sin, fabs, sqrt). `exact` is False as soon as an unknown leaf (variable, member, call) is involved: the
    bounds are then (-inf, inf) for that leaf and only tell what the known parts guarantee."""
    c = evaluate(e)
    if c is not None:
        v = float(c[1])
        return (v, v, True)
    e0 = e
    while e0 is not None and e0.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
        ks = kids(e0)
        if not ks:
            break
        e0 = ks[-1]
    unknown = (-INF, INF, False)
    if e0 is None:
        return unknown
    if e0.kind == K.BINARY_OPERATOR:
        op = binop(e0)
        ks = kids(e0)
        if len(ks) != 2 or op not in ("+", "-", "*", "/"):
            return unknown
        a, b = itv(ks[0]), itv(ks[1])
        ex = a[2] and b[2]
        if op == "+":
            return (a[0] + b[0], a[1] + b[1], ex)
        if op == "-":
            return (a[0] - b[1], a[1] - b[0], ex)
        if op == "*":
            try:
                prods = [x * y for x in a[:2] for y in b[:2]]
            except Exception:
                return unknown
            prods = [0.0 if (x != x) else x for x in prods]
            return (min(prods), max(prods), ex)
        if b[0] == b[1] and b[0] != 0:
            q = [x / b[0] for x in a[:2]]
            return (min(q), max(q), ex)
        return unknown
    if e0.kind == K.UNARY_OPERATOR and unminus(e0):
        ks = kids(e0)
        if ks:
            a = itv(ks[0])
            return (-a[1], -a[0], a[2])
    if e0.kind == K.CONDITIONAL_OPERATOR:
        ks = kids(e0)
        if len(ks) == 3:
            a, b = itv(ks[1]), itv(ks[2])
            return (min(a[0], b[0]), max(a[1], b[1]), a[2] and b[2])
    if e0.kind == K.CALL_EXPR:
        name = callee(e0)
        if name in SIN_CALLS:
            lo, hi = SIN_CALLS[name]
            return (lo, hi, True)
        ks = kids(e0)[1:] if len(kids(e0)) > 1 else []
        if name in ABS_CALLS and ks:
            a = itv(ks[0])
            if a[0] >= 0:
                return a
            if a[1] <= 0:
                return (-a[1], -a[0], a[2])
            return (0.0, max(-a[0], a[1]), a[2])
        if name in NONNEG_CALLS:
            return (0.0, INF, False)
    return unknown


def climb(node, parents):
    """The sink of a value: ('index'|'var'|'member'|'arg'|'return'|'cond'|'switch'|'other', detail)."""
    child = node
    for p in reversed(parents):
        k = p.kind
        if k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
            child = p
            continue
        if k == K.ARRAY_SUBSCRIPT_EXPR:
            ks = kids(p)
            if len(ks) == 2 and (ks[1] is child or ks[1] == child):
                return ("index", "")
            return ("other", "")
        if k == K.VAR_DECL:
            return ("var", p.spelling)
        if k == K.RETURN_STMT:
            return ("return", "")
        if k == K.SWITCH_STMT:
            return ("switch", "")
        if k == K.CALL_EXPR:
            ks = kids(p)
            pos = next((i for i, a in enumerate(ks) if a == child), -1)
            name = callee(p)
            lit = any((a2 := strip(a)) is not None and a2.kind == K.STRING_LITERAL and "%" in a2.spelling for a in ks)
            if lit or DISPLAY_NAME.search(name):
                return ("display", name)
            return ("arg", "%s#%d" % (name, pos - 1))
        if k == K.BINARY_OPERATOR:
            op = binop(p)
            ks = kids(p)
            if op == "=":
                if len(ks) == 2 and ks[1] == child:
                    lhs = strip(ks[0])
                    if lhs is not None and lhs.kind == K.DECL_REF_EXPR:
                        return ("var", lhs.spelling)
                    if lhs is not None and lhs.kind == K.MEMBER_REF_EXPR:
                        return ("member", lhs.spelling)
                    return ("store", "")
                return ("other", "")
            if op in ("<", ">", "<=", ">=", "==", "!=", "&&", "||"):
                return ("cond", "")
            child = p
            continue
        if k in (K.UNARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR, K.CONDITIONAL_OPERATOR, K.INIT_LIST_EXPR):
            child = p
            continue
        return ("other", "")
    return ("other", "")


def in_range(v, size, signed):
    bits = size * 8
    lo, hi = (-(1 << (bits - 1)), (1 << (bits - 1)) - 1) if signed else (0, (1 << bits) - 1)
    return lo <= int(v) <= hi


# --------------------------------------------------------------------------- the scan of one file


def visit(node, parents, fn, out, path, st):
    k = node.kind
    try:
        if k in (K.CSTYLE_CAST_EXPR, K.UNEXPOSED_EXPR):
            conv(node, parents, fn, out, path, st)
        elif k in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR):
            binary(node, parents, fn, out, path, st)
        elif k == K.CALL_EXPR:
            call(node, parents, fn, out, path, st)
    except Exception as ex:   # noqa: BLE001 - one odd construct must not drop the function
        st["errors"] += 1
        st.setdefault("err_msg", repr(ex))
    parents.append(node)
    for ch in node.get_children():
        if ch.kind in (K.TYPE_REF, K.UNEXPOSED_ATTR):
            continue
        visit(ch, parents, fn, out, path, st)
    parents.pop()


def src_of(node, st):
    """Source text of a cursor's extent in the file being parsed (None when the extent lies in another file)."""
    e = node.extent
    if e.start.file is None or str(Path(e.start.file.name).resolve()) != st["root"]:
        return None
    return st["src"][e.start.offset:e.end.offset].decode("utf-8", "replace")


def unparen(s):
    """`(x)` -> `x` when one balanced pair wraps the whole text."""
    s = s.strip()
    if s.startswith("(") and s.endswith(")"):
        depth = 0
        for i, ch in enumerate(s):
            depth += ch == "("
            depth -= ch == ")"
            if depth == 0 and i < len(s) - 1:
                return s
        return s[1:-1].strip()
    return s


def row(cls, node, fn, path, **kw):
    d = dict(cls=cls, file=path, line=node.location.line, col=node.location.column, fn=fn.fd.spelling if fn else "",
             text=text(node))
    d.update(kw)
    return d


def edit_of(node, inner, explicit, d, st):
    """The textual edit that makes the conversion portable, or None: FZGX_F2S32(x) for a signed word; `(u8)FZGX_F2S32(x)`
    for an unsigned u8/u16; nothing for u32, s8/s16 and 64-bit integers (include/fzgx_numconv.h covers 32-bit words).
    `old`/`new` are source texts (`exact`: the extent text and the parsed tokens agree, so the edit can be applied
    by hand; False inside a macro expansion: edit the macro or its argument)."""
    size, signed = d[1], d[2]
    if size == 4 and signed:
        narrow = None
    elif size < 4 and not signed:
        narrow = node.type.spelling
    else:
        return None
    cur = src_of(inner, st)
    whole = src_of(node, st)
    if cur is None or whole is None:
        return dict(old=None, new=None, exact=False)
    cur = cur.strip()
    call_ = "FZGX_F2S32(%s)" % unparen(cur)
    if narrow is None:
        old, new = (whole.strip() if explicit else cur), call_
        full = call_
    else:
        # an explicit `(u8)` keeps its cast: only the operand is wrapped
        old, new = cur, (call_ if explicit else "(%s)%s" % (narrow, call_))
        full = "(%s)%s" % (narrow, call_)
    tk = re.sub(r"\s+", "", " ".join(t.spelling for t in inner.get_tokens()))
    exact = re.sub(r"\s+", "", cur) == tk
    return dict(old=old, new=new, full=full, exact=exact)


def conv(node, parents, fn, out, path, st):
    d = tinfo(node.type)
    if not d or d[0] != "i":
        return
    ks = kids(node)
    if not ks:
        return
    inner = ks[-1]
    s = tinfo(inner.type)
    if not s or s[0] != "f":
        return
    explicit = node.kind == K.CSTYLE_CAST_EXPR
    f = src_facts(inner)
    sink = climb(node, parents)
    names = set(f["refs"]) | set(f["members"])
    guarded = fn.tested(names, node.location.line) if fn else False
    divguard = bool(f["div"]) and all(any(fn.tested({r}, node.location.line) for r in rs) if rs else False
                                      for rs in f["divrefs"]) if fn else False
    var_sink = None
    if sink[0] == "var" and fn:
        v = sink[1]
        var_sink = [x for x, st_ in (("display", v in fn.disp), ("index", v in fn.index)) if st_]
    out.append(row("N-f2i", node, fn, path, dest=node.type.spelling, dsize=d[1], dsigned=d[2], src=text(inner, 70),
                   srctype=inner.type.spelling, explicit=explicit, facts=f, sink=sink, var_sink=var_sink,
                   guarded=guarded, divguard=divguard, edit=edit_of(node, inner, explicit, d, st)))


def binary(node, parents, fn, out, path, st):
    op = binop(node)
    ks = kids(node)
    if len(ks) != 2:
        return
    if op in ("<<", ">>", "<<=", ">>="):
        lt = tinfo(ks[0].type)
        rt = tinfo(ks[1].type)
        if not lt or lt[0] != "i" or not rt or rt[0] != "i":
            return
        width = max(lt[1], 4) * 8
        cnt = ks[1]
        v = evaluate(cnt)
        if v and v[0] == "i":
            if 0 <= v[1] < width:
                return
            out.append(row("N-shift", node, fn, path, op=op, width=width, const=v[1], count="const", lsize=lt[1],
                           signed=lt[2], guarded=False, bounded=False, masked=False, csub=None))
            return
        c = strip(cnt)
        masked = False
        csub = None
        if c is not None and c.kind == K.BINARY_OPERATOR:
            o = binop(c)
            cks = kids(c)
            if o == "&" and len(cks) == 2:
                m = evaluate(cks[1]) or evaluate(cks[0])
                if m and m[0] == "i" and 0 <= m[1] < width:
                    masked = True
            elif o in ("%",) and len(cks) == 2:
                m = evaluate(cks[1])
                if m and m[0] == "i" and 0 < m[1] <= width:
                    masked = True
            elif o == "-" and len(cks) == 2:
                m = evaluate(cks[0])
                if m and m[0] == "i":
                    csub = m[1]
        refs = refs_of(cnt)
        bounded = bool(refs) and fn is not None and refs <= fn.bounded
        tested = fn.tested(refs, node.location.line) if fn else False
        out.append(row("N-shift", node, fn, path, op=op, width=width, const=None, count=text(cnt, 40), lsize=lt[1],
                       signed=lt[2], guarded=tested, bounded=bounded, masked=masked, csub=csub, rsize=rt[1],
                       rsigned=rt[2], countleaf=("var" if c is not None and c.kind == K.DECL_REF_EXPR else
                                                 "member" if c is not None and c.kind == K.MEMBER_REF_EXPR else
                                                 "call" if c is not None and c.kind == K.CALL_EXPR else "expr")))
        return
    if op in ("/", "%", "/=", "%="):
        rt = tinfo(node.type)
        if not rt or rt[0] != "i":
            return
        dv = evaluate(ks[1])
        if dv and dv[0] == "i" and dv[1] != 0:
            return
        refs = refs_of(ks[1])
        sizeof = strip(ks[1]) is not None and strip(ks[1]).kind == K.CXX_UNARY_EXPR
        if sizeof:
            return
        lt = tinfo(ks[0].type)
        out.append(row("N-div", node, fn, path, op=op, signed=rt[2], size=rt[1], dsigned=lt[2] if lt else None,
                       guarded=fn.tested(refs, node.location.line) if fn else False, divisor=text(ks[1], 40),
                       dividend=text(ks[0], 40), divconst=bool(dv), divleaf=strip(ks[1]).kind.name.lower()))
        return
    if op in ("<", ">", "<=", ">="):
        # signed overflow test: (a + b) < a, a < (a + b), (a + C) < a
        for a, b in ((ks[0], ks[1]), (ks[1], ks[0])):
            sa = strip(a, False)
            if sa is not None and sa.kind == K.BINARY_OPERATOR and binop(sa) in ("+", "-"):
                t = tinfo(sa.type)
                if not t or t[0] != "i" or not t[2] or t[1] < 4:
                    continue
                ops = [text(strip(x, False), 60) for x in kids(sa)]
                if evaluate(b) is None and text(strip(b, False), 60) in ops:
                    out.append(row("N-ovf", node, fn, path, expr=text(sa, 60)))
                    return


def call(node, parents, fn, out, path, st):
    name = callee(node)
    if name == "fzgx_f2s32":
        st["converted"] += 1
    elif name in ABS:
        ks = kids(node)[1:] if len(kids(node)) > 1 else []
        if ks:
            t = tinfo(ks[0].type)
            if t and t[0] == "i" and t[2] and t[1] == 4:
                out.append(row("N-abs", node, fn, path, callee=name))
    elif LIBM.match(name):
        out.append(row("N-libm", node, fn, path, callee=name))


def per_file(job):
    path, display, args = job
    try:
        tu = ci.Index.create().parse(path, args=args, options=0)
    except Exception as ex:   # noqa: BLE001
        return {"path": display, "error": repr(ex)}
    out = []
    root = str(Path(path).resolve())
    srcb = Path(path).read_bytes()
    st = dict(errors=0, converted=0, root=root, src=srcb)
    members = defaultdict(list)    # float members assigned from a NaN-prone expression: name -> [(line, text, fn)]
    accessors = {}                 # function name -> member its float result reads (`return tbl[i].unk_17C;`)
    for fd in tu.cursor.get_children():
        f = fd.location.file
        if f is None or str(Path(f.name).resolve()) != root:
            continue
        if fd.kind == K.FUNCTION_DECL and fd.is_definition():
            fn = Func(fd)
            parents = []
            visit(fd, parents, fn, out, display, st)
            for n in fd.walk_preorder():
                if n.kind == K.RETURN_STMT:
                    rk = kids(n)
                    e = strip(rk[0]) if rk else None
                    rt = tinfo(fd.result_type)
                    if e is not None and e.kind == K.MEMBER_REF_EXPR and rt and rt[0] == "f":
                        accessors[fd.spelling] = e.spelling
                if n.kind == K.BINARY_OPERATOR and binop(n) == "=":
                    ks = kids(n)
                    if len(ks) == 2:
                        lhs = strip(ks[0])
                        t = tinfo(ks[0].type)
                        if lhs is not None and lhs.kind == K.MEMBER_REF_EXPR and t and t[0] == "f":
                            sf = src_facts(ks[1])
                            if (sf["div"] or sf["nan_calls"]) and not sf["const"]:
                                members[lhs.spelling].append((n.location.line, text(ks[1], 70), fd.spelling))
        elif fd.kind == K.VAR_DECL:
            fn = None
            parents = []
            visit(fd, parents, fn, out, display, st)
    # FZGX_F2S32 users must include include/fzgx_numconv.h, and before the first use (blocks are compiled in order)
    lines = srcb.decode("utf-8", "replace").splitlines()
    use = next((n for n, ln in enumerate(lines, 1) if re.search(r"\bFZGX_F2S32\b", ln)
                and not re.match(r"\s*(//|/\*|\*)", ln)), 0)
    inc = next((n for n, ln in enumerate(lines, 1) if re.match(r'\s*#\s*include\s*[<"]fzgx_numconv\.h[>"]', ln)), 0)
    via = any(Path(i.include.name).name == "fzgx_numconv.h" for i in tu.get_includes())
    return {"path": display, "rows": out, "members": dict(members), "accessors": accessors, "errors": st["errors"],
            "err_msg": st.get("err_msg"), "converted": st["converted"], "use": use, "inc": inc, "via": via}


per_file = _clang.job_cached(per_file)


# --------------------------------------------------------------------------- ranking


def rank_shift(r):
    if r["const"] is not None:
        return "HIGH", "constant count %d outside 0..%d" % (r["const"], r["width"] - 1)
    if r["masked"]:
        return "SAME", "masked"
    if r["bounded"]:
        return "SAME", "loop variable bounded by a constant"
    if r["csub"] is not None and r["csub"] == r["width"] and not r["guarded"]:
        return "HIGH", "count %d - v is %d when v == 0 (PPC: 0 / sign, AArch64: the value unchanged)" % (
            r["csub"], r["csub"])
    if r["guarded"]:
        return "LOW", "count tested before"
    if r["csub"] is not None and r["csub"] == r["width"] - 1:
        return "LOW", "bit-index idiom %d - v (v is a bit number)" % r["csub"]
    return "MEDIUM", "variable count `%s` (%s): >= %d or negative differs (PPC modulo 64, AArch64 modulo %d)" % (
        r["count"], r["countleaf"], r["width"], r["width"])


def rank_div(r):
    if r["op"] in ("%", "%="):
        return "SAME", "% by zero returns the dividend on both"
    if not r["signed"]:
        return "SAME", "unsigned: divwu and udiv both give 0"
    if r["guarded"]:
        return "LOW", "divisor tested before"
    if r["dsigned"] is False:
        return "SAME", "unsigned dividend"
    return "MEDIUM", "signed / by `%s`: x / 0 with x < 0 gives -1 on PPC, 0 on AArch64" % r["divisor"]


def finish(results):
    taint, access = {}, {}
    for res in results:
        for nm, lst in res.get("members", {}).items():
            hk = hexkey(nm)
            if hk:
                for line, tx, fn in lst:
                    taint.setdefault(hk, ("%s:%d %s" % (res["path"], line, fn), tx))
        access.update(res.get("accessors", {}))
    findings, seen = [], set()
    for res in results:
        for r in res.get("rows", []):
            key = (r["file"], r["line"], r["col"], r["cls"])
            if key in seen:
                continue
            seen.add(key)
            c = r["cls"]
            if c == "N-f2i":
                rank, why = rank_f2i(r, taint, access)
                if why.startswith("N-const"):
                    r["cls"] = "N-const"
            elif c == "N-shift":
                rank, why = rank_shift(r)
            elif c == "N-div":
                rank, why = rank_div(r)
            elif c == "N-ovf":
                rank, why = "HIGH", "signed overflow test `%s` is removed by the optimizer" % r["expr"]
            elif c == "N-abs":
                rank, why = "SAME", "abs(INT_MIN) = INT_MIN on both"
            else:
                rank, why = "LOW", "library call"
            r["rank"], r["why"] = rank, why
            findings.append(r)
    return findings


def rank_f2i(r, taint, access):
    f = r["facts"]
    cand = list(f["members"])
    if f["leaf"].startswith("member:"):
        cand.append(f["leaf"].split(":", 1)[1])
    elif f["leaf"].startswith("call:"):
        m = access.get(f["leaf"].split(":", 1)[1])
        if m:
            cand.append(m)
    link = None
    for nm in cand:
        hk = hexkey(nm)
        if hk and hk in taint:
            link = (hk,) + taint[hk]
    return rank_f2i_core(r, link)


def rank_f2i_core(r, link):
    f = r["facts"]
    size, signed = r["dsize"], r["dsigned"]
    sink = r["sink"]
    vs = r.get("var_sink") or []
    c = f["const"]
    if c is not None:
        v = c[1]
        if v == v and abs(v) != float("inf") and in_range(int(v), size, signed):
            return "SAME", "constant in range"
        if size < 4 and signed and v == v and abs(v) < 2 ** 31:
            return "SAME", "constant wraps to the same narrow signed value on both (GCC folds it modulo 2^N)"
        return "MEDIUM", "N-const: constant %s out of range for %s (GCC folds it to an unspecified value, PPC saturates/wraps)" % (
            v, r["dest"])
    if size == 4 and not signed:
        return "SAME", "u32: __cvt_fp2unsigned and fcvtzu agree (negative and NaN give 0)"
    if size < 4 and signed:
        return "SAME", "s8/s16: truncated word, NaN gives 0 on both"
    nan_prone = bool((f["div"] and not r["divguard"]) or f["nan_calls"])
    shown = sink[0] == "display" or "display" in vs
    indexed = sink[0] == "index" or "index" in vs
    if size >= 4 and signed:
        why = []
        if nan_prone:
            why.append("NaN-prone source (%s)" % ", ".join(f["div"][:1] + f["nan_calls"][:1]))
        if link:
            why.append("source offset 0x%s is assigned from `%s` at %s" % (link[0], link[2], link[1]))
        if shown:
            why.append("printed")
        if indexed:
            why.append("array index")
        tail = " -> NaN: PPC 0x80000000, AArch64 0"
        opaque = f["leaf"].startswith(("call:", "member:", "var:", "elem"))
        if (nan_prone or link) and (shown or indexed):
            return "HIGH", "; ".join(why) + tail
        if nan_prone or link or ((shown or indexed) and opaque):
            return "MEDIUM", "; ".join(why or ["opaque float source `%s`" % f["leaf"]]) + tail
        if r["guarded"]:
            return "LOW", "tested before"
        return "LOW", "no NaN evidence (sink %s)" % sink[0]
    if size < 4 and not signed:
        lo, hi, exact = f["itv"]
        if lo >= 0:
            return "SAME", "non-negative by range"
        if r["guarded"]:
            return "LOW", "tested before"
        if exact:
            return "HIGH", "unsigned %s from a value in [%g, %g]: PPC wraps a negative (-1.0 -> 255), AArch64 gives 0" % (
                r["dest"], lo, hi)
        if f["sub"] or f["sign_calls"]:
            return "MEDIUM", "unsigned %s from a difference or a sine of opaque values (%s): a negative wraps on PPC, " \
                "gives 0 on AArch64" % (r["dest"], "subtraction" if f["sub"] else ",".join(f["sign_calls"][:1]))
        if f["leaf"].startswith(("member:", "var:", "call:", "elem")):
            return "MEDIUM", "unsigned %s from an opaque float (%s): a negative value wraps on PPC, gives 0 on AArch64" % (
                r["dest"], f["leaf"])
        return "LOW", "unsigned narrow, no sign evidence"
    return "LOW", ""


# --------------------------------------------------------------------------- driver


ARGV = list(sys.argv)
FIX_LIST = "--fix-list" in ARGV
ALL = "--all" in ARGV
LIBM_FLAG = "--libm" in ARGV


def recipe(r):
    """What to write for an N-f2i row, as a one-line hint (empty when the class needs none)."""
    if r["cls"] != "N-f2i":
        return ""
    e = r.get("edit")
    if not e:
        if r["cls"] == "N-const" or r["rank"] == "SAME":
            return ""
        return "no FZGX_F2S32 form (%s): fold or clamp by hand" % r["dest"]
    new = e.get("full") or "FZGX_F2S32(%s)" % r["src"]
    return "%s  [#include \"fzgx_numconv.h\"; unitcheck: a u8/u16 store is neutral under MWCC, a return or a long " \
        "schedule may not be (then the device: #ifdef __MWERKS__ the plain conversion #else portable #endif)]" % new


def include_check(results):
    """Files that spell FZGX_F2S32 must include fzgx_numconv.h themselves, before the first use."""
    bad = []
    for x in results:
        use, inc = x.get("use"), x.get("inc")
        if not use:
            continue
        if not inc and not x.get("via"):
            bad.append("%s:%d uses FZGX_F2S32 but never includes fzgx_numconv.h" % (x["path"], use))
        elif not inc:
            bad.append("%s:%d uses FZGX_F2S32, includes fzgx_numconv.h only through another header" % (x["path"], use))
        elif inc > use:
            bad.append("%s:%d uses FZGX_F2S32 before the include at line %d" % (x["path"], use, inc))
    return sorted(bad)


def opt(name, default=None):
    a = ARGV
    return a[a.index(name) + 1] if name in a else default


def main():
    valued = {"--only", "--jobs", "--json", "--md", "--rev", "--raw", "--from-raw"}
    explicit = [a for i, a in enumerate(ARGV[1:], 1) if a.endswith(".c") and ARGV[i - 1] not in valued]
    only = opt("--only")
    # report-only options do not change what a file yields: keep them out of the scan-cache key (_clang._scan_env)
    cleaned, skip = [sys.argv[0]], False
    for a in ARGV[1:]:
        if skip:
            skip = False
        elif a == "--only":
            skip = True
        elif a not in ("--all", "--libm", "--fix-list"):
            cleaned.append(a)
    sys.argv[:] = cleaned
    rev = opt("--rev")
    if opt("--from-raw"):
        results = pickle.loads(Path(opt("--from-raw")).read_bytes())
    else:
        root = ROOT
        args = list(_clang.ARGS)
        if rev:
            tmp = Path(tempfile.mkdtemp(prefix="numconv_rev_")).resolve()
            subprocess.run("git archive %s include src | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=ROOT)
            root = tmp
            args = [a if a != str(ROOT / "include") else str(tmp / "include") for a in args]
        # --only narrows the report, not the parse, so that the cross-file notes stay complete
        files = explicit or _clang.source_files([], data=True)
        jobs = [(str(root / f), f, args) for f in files if (root / f).exists()]
        njobs = int(opt("--jobs", os.cpu_count() or 1))
        if njobs <= 1 or len(jobs) <= 1:
            it, pool = map(per_file, jobs), None
        else:
            pool = multiprocessing.get_context("fork").Pool(njobs)
            it = pool.imap(per_file, jobs, chunksize=4)
        results = []
        try:
            for n, r in enumerate(it, 1):
                if n % 500 == 0:
                    print(f"{n}/{len(jobs)} files", file=sys.stderr)
                if r.get("error"):
                    print(f"parse error {r['path']}: {r['error']}", file=sys.stderr)
                    continue
                results.append(r)
        finally:
            if pool is not None:
                pool.close()
                pool.join()
        if opt("--raw"):
            Path(opt("--raw")).write_bytes(pickle.dumps(results))
    findings = finish(results)
    show_libm = LIBM_FLAG
    order = {"HIGH": 0, "MEDIUM": 1, "LOW": 2, "SAME": 3}
    findings.sort(key=lambda r: (order[r["rank"]], r["cls"], r["file"], r["line"]))
    if only:
        findings = [r for r in findings if only in r["file"] or only in r["fn"] or only in r["text"]]
    if not show_libm:
        findings = [r for r in findings if r["cls"] != "N-libm" or ALL]
    cnt = defaultdict(int)
    for r in findings:
        cnt[(r["cls"], r["rank"])] += 1
    kept = [r for r in findings if r["rank"] in ("HIGH", "MEDIUM") or
            (r["rank"] == "LOW" and (ALL or (r["cls"] == "N-libm" and show_libm)))]
    errors = sum(x.get("errors", 0) for x in results)
    converted = sum(x.get("converted", 0) for x in results)
    # the recipe for the opaque N-f2i rows; `--fix-list` prints the exact textual edit
    for r in kept:
        r["recipe"] = recipe(r)
    for r in kept:
        print("[%s %s] %s:%d %s: %s  | %s%s" % (r["cls"], r["rank"], r["file"], r["line"], r["fn"], r["text"], r["why"],
                                              ("  => " + r["recipe"]) if r["recipe"] else ""))
    badinc = [m for m in include_check(results) if not only or only in m]
    for msg in badinc:
        print("[N-include] " + msg)
    if FIX_LIST:
        print("# fix list (nothing is edited; `old` is the source text, `new` the portable spelling, include "
              "\"fzgx_numconv.h\" once at the top of the file):")
        for r in kept:
            e = r.get("edit")
            if r["cls"] != "N-f2i" or not e:
                continue
            tag = "" if e["exact"] else "   [inside a macro or spelled differently: edit by hand]"
            print("%s:%d:%d  %s  ->  %s%s" % (r["file"], r["line"], r["col"], e["old"] or r["src"], e["new"] or "-", tag))
    users = sum(1 for x in results if x.get("use"))
    summary = "%d finding(s) listed of %d: %s; converted %d (FZGX_F2S32 sites already in the tree, %d file(s) use it, " \
        "include check %s)%s" % (
        len(kept), len(findings), ", ".join("%s %s %d" % (c, k, n) for (c, k), n in sorted(cnt.items())), converted, users,
        ("%d problem(s)" % len(badinc)) if badinc else "ok",
        ("; %d node(s) skipped on errors" % errors) if errors else "")
    print(summary)
    outrows = []
    for r in kept:
        outrows.append(dict(cls=r["cls"], rank=r["rank"], file=r["file"], line=r["line"], fn=r["fn"], text=r["text"],
                            why=r["why"], msg=r["why"] + " | " + r["text"], recipe=r.get("recipe") or "",
                            edit=r.get("edit")))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(outrows, indent=1))
    if opt("--md"):
        md = ["# numconv_audit", "", summary, "", "| rank | class | where | text | why |", "|---|---|---|---|---|"]
        for r in outrows:
            md.append("| %s | %s | %s:%d %s | `%s` | %s |" % (r["rank"], r["cls"], r["file"], r["line"], r["fn"],
                                                              r["text"].replace("|", "\\|"), r["why"].replace("|", "\\|")))
        Path(opt("--md")).write_text("\n".join(md) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
