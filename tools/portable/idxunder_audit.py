#!/usr/bin/env python3
"""Value-dependent index arithmetic: `(a - 1) * 6 + b` with `a == 0` (the M-058 class, r340).

M-058 (ghost.c `fn_1_F2740`): the time table `lbl_1_data_3E5B4` was indexed with the unsigned `(a - 1) * 6 + b`. For
`a == 0` the PowerPC build lands 24 bytes before the table, on the last six words of the table linked just before it (valid
retail data, read on purpose); AArch64 zero-extends the wrapped 32-bit value and reads 16 GiB past it. numconv_audit.py
does not look at unsigned index underflow and nothing else audits the value of an index, so the class needs its own tool.

What differs between the two targets is decided where the value meets the pointer, not by the declared type of the
operand: `u8`/`u16` operands are promoted to `int` (`x - 1` is -1, sign-extended on both targets), an `uptr`/64-bit value
wraps modulo 2^64 as PowerPC does. The audit therefore looks at every index (`T[i]`, `p + i`, `(T *)(base + i)`) and at the
subtractions that reach it through `+ - * <<`, implicit conversions and the variables written on the way (`idx = expr;
tbl[idx]`, any number of locals, parameters, and members/globals written in the same function): `E - K` (K a positive
constant), `E - B` (B not a constant, r490), and the decrements `--n`, `n -= k` (and `n--` when the value is read through a
variable), which are `n - 1` / `n - k`; and takes the type of the conversions above the subtraction:

  I-wrap  the value reaches the index as an unsigned 32-bit one (the outermost 32-bit integer type between the subtraction
          and the index decides, so `u32 y = (s32)a - 1; tbl[y]` wraps and `s32 x = a - 1; tbl[x]` does not): for E < K the
          value is about 2^32 (or a multiple of the stride), and the host reads about 16 GiB away from the object. This is
          the shape that crashes.
  I-neg   it reaches the index signed (or 64-bit): E < K gives a small negative index. Retail reads the object linked before
          the table; the port links every data object alone, so the host reads another object or garbage. Only reported
          when the indexed object is a file-scope array or object (a table), as `tbl[k - 1]` on a heap pointer reads the
          same block on both.
Rows say which form they are (`kind` in --json: const `a - 1`, var `a - b`, dec `--n`/`n -= k`) and `hop` ("field" when the
value went through a member or a global). A variable subtrahend is bounded only by a test that relates the two operands
(`a >= b`, `b < a`, a loop `i < a`), by a test of the whole subtraction (`(a - b - 1) < 0`), and for `K - b` by an upper
bound on b (a test, a mask, a u8/u16, a remainder). A decrement is judged where it is written (`while (n != 0 && ...) --n;`
is guarded for the use after the loop), a write after the site that no loop brings back is ignored.

Ranks (HIGH = proved, MED = likely, LOW = coincidence, as the other audits of this directory):
  proved       I-wrap whose minuend (and, for `a - b`, subtrahend) is a parameter, a field, a global, an array element or a
               call result, that did not go through a member or a global, and that no condition of the function names (no
               comparison, `!x`, bare test, switch, loop header on it).
  likely       I-wrap whose minuend is a plain local, or is a test that does not dominate the site without an exit before the
               site, or that went through a member or a global; I-neg of a table indexed by an opaque value that nothing tests.
  triaged      a proved/likely row listed in tools/portable/idxunder_triage.json ([{file, fn?, check?, expr?, why}], `why`
               mandatory; `expr` a substring of the index text).
  coincidence  (--all) guarded: the site sits in a branch/loop/`&&` whose condition names the minuend, or after an
               early-exit test on it; any other I-neg.
Keys are stable (`check|file|fn|minuend - K`; no line numbers; the sites of one minuend are one row).

  python3 tools/portable/idxunder_audit.py [FILE.c ...] [--only SUBSTR] [--all] [--rev REV] [--jobs N]
        [--json OUT] [--md OUT] [--triage F | --no-triage] [--no-scan-cache]

--rev REV audits the tree of a git revision (`git archive` into a scratch directory, `build/GFZE01/include` linked
from the live tree, a private scan cache): `--rev 99fdaaf~1 --only ghost.c` reports `fn_1_F2740` (M-058 pre-fix).
Not handled: a subtraction hidden in a macro that is a function call, a minuend bounded by the data (a table of small
ids), a value forwarded through a call (an argument `f(a - 1)` whose callee indexes with the parameter, a callee that
returns `a - 1`), a write killed by a later write (the hop takes every earlier write of the variable), a member told apart
only by its spelling (`p->n` and `(*p).n` are two).
"""
import collections
import fnmatch
import json
import os
import re
import subprocess
import sys
import tempfile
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
    if not rev or os.environ.get("IDXUNDER_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="idxunder_rev_")).resolve()
    subprocess.run("git archive %s include src config | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=live)
    (tmp / "build/GFZE01").mkdir(parents=True)
    (tmp / "build/GFZE01/include").symlink_to(live / "build/GFZE01/include")
    args = []
    for i, a in enumerate(sys.argv[1:], 1):
        if a == "--rev" or sys.argv[i - 1] == "--rev":
            continue
        if sys.argv[i - 1] in ("--json", "--md", "--triage"):
            a = str((live / a).resolve())
        args.append(a)
    env = dict(os.environ, IDXUNDER_REV_CHILD="1", FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args:
        args += ["--triage", str(HERE / "idxunder_triage.json")]
    r = subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env)
    sys.exit(r.returncode)


if __name__ == "__main__":
    _rev_reexec()

import ctypes  # noqa: E402

import _clang as C  # noqa: E402
from _clang import K, ci, scan, source_files, strip  # noqa: E402

TK = ci.TypeKind
ROOT = C.ROOT
RANKORDER = {"proved": 0, "likely": 1, "triaged": 2, "coincidence": 3}
SEV = {"proved": "high", "likely": "med", "triaged": "info", "coincidence": "low"}
sys.setrecursionlimit(20000)

lib = ci.conf.lib
lib.clang_Cursor_Evaluate.argtypes = [ci.Cursor]
lib.clang_Cursor_Evaluate.restype = ctypes.c_void_p
lib.clang_EvalResult_getKind.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsLongLong.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsLongLong.restype = ctypes.c_longlong
lib.clang_EvalResult_dispose.argtypes = [ctypes.c_void_p]

INTS = {TK.CHAR_U, TK.UCHAR, TK.USHORT, TK.UINT, TK.ULONG, TK.ULONGLONG, TK.CHAR_S, TK.SCHAR, TK.SHORT, TK.INT,
        TK.LONG, TK.LONGLONG}
UNSIGNED = {TK.CHAR_U, TK.UCHAR, TK.USHORT, TK.UINT, TK.ULONG, TK.ULONGLONG}
EXITS = {K.RETURN_STMT, K.GOTO_STMT, K.BREAK_STMT, K.CONTINUE_STMT}
LOOPS = {K.WHILE_STMT, K.FOR_STMT, K.DO_STMT}
PASS = {K.PAREN_EXPR, K.UNEXPOSED_EXPR}


def kids(c):
    return [k for k in c.get_children() if k.kind not in (K.TYPE_REF, K.UNEXPOSED_ATTR)]


def op_of(c):
    try:
        return c.binary_operator.name
    except Exception:   # noqa: BLE001
        return None


def const_of(c):
    """integer value of a constant expression, or None"""
    try:
        r = lib.clang_Cursor_Evaluate(c)
    except Exception:   # noqa: BLE001
        return None
    if not r:
        return None
    try:
        if lib.clang_EvalResult_getKind(r) == 1:
            return int(lib.clang_EvalResult_getAsLongLong(r))
    finally:
        lib.clang_EvalResult_dispose(r)
    return None


def itype(t):
    """(size, unsigned) of an integer type, else None"""
    c = t.get_canonical()
    if c.kind in INTS:
        return c.get_size(), c.kind in UNSIGNED
    return None


def text(c, limit=110):
    s = re.sub(r"\s+", " ", " ".join(t.spelling for t in c.get_tokens()))
    s = s.split(" # ")[0]       # the extent of a node next to an #if/#endif runs on into the next declaration
    return s if len(s) <= limit else s[:limit - 3] + "..."


def ref_key(n):
    if n.kind == K.DECL_REF_EXPR:
        d = n.referenced
        if d is not None and d.kind in (K.VAR_DECL, K.PARM_DECL):
            return "v:" + n.spelling
    elif n.kind == K.MEMBER_REF_EXPR:
        return "m:" + n.spelling
    elif n.kind == K.ARRAY_SUBSCRIPT_EXPR:
        return "e:" + text(n, 60)
    elif n.kind == K.UNARY_OPERATOR and next((t.spelling for t in n.get_tokens()), "") == "*":
        return "t:" + text(n, 80)       # `*(u32 *)&obj.unk_18`, the accessor spelling of this code base
    return None


def refs_of(e):
    return {k for k in (ref_key(n) for n in e.walk_preorder()) if k}


def storage(n):
    """'param' | 'local' | 'global' | 'field' | 'elem' | 'call' | 'const' | 'other' for the innermost operand"""
    n = strip(n)
    k = n.kind
    if k == K.DECL_REF_EXPR:
        d = n.referenced
        if d is None:
            return "other"
        if d.kind == K.PARM_DECL:
            return "param"
        if d.kind == K.VAR_DECL:
            return "local" if d.semantic_parent is not None and d.semantic_parent.kind == K.FUNCTION_DECL else "global"
        return "const"
    if k == K.MEMBER_REF_EXPR:
        return "field"
    if k == K.ARRAY_SUBSCRIPT_EXPR:
        return "elem"
    if k == K.CALL_EXPR:
        return "call"
    if k in (K.INTEGER_LITERAL, K.CHARACTER_LITERAL):
        return "const"
    if k == K.UNARY_OPERATOR:
        ks = kids(n)
        return storage(ks[0]) if ks else "other"
    return "other"


def opacity(e):
    """the strongest storage class among the leaves of a minuend (param/field/global/elem/call beat a local)"""
    found = set()
    for n in e.walk_preorder():
        if n.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR, K.CALL_EXPR):
            s = storage(n)
            if s != "const":
                found.add(s)
    for s in ("param", "field", "global", "elem", "call"):
        if s in found:
            return s
    return "local" if "local" in found else "other"


def root_object(n):
    """the declared object an index expression selects from: ('array'|'ptr', 'global'|'local'|'param'|'field', name)"""
    n = strip(n)
    while n is not None and n.kind == K.CSTYLE_CAST_EXPR:
        ks = kids(n)
        n = strip(ks[-1]) if ks else None
    if n is None:
        return None
    cls = "array" if n.type.get_canonical().kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY) else "ptr"
    for m in n.walk_preorder():
        if m.kind == K.DECL_REF_EXPR and m.referenced is not None and m.referenced.kind == K.VAR_DECL:
            return cls, storage(m), m.spelling
        if m.kind == K.DECL_REF_EXPR and m.referenced is not None and m.referenced.kind == K.PARM_DECL:
            return cls, "param", m.spelling
        if m.kind == K.MEMBER_REF_EXPR:
            return cls, "field", m.spelling
    return cls, "other", ""


class Fn:
    """per-function facts: every condition's references (for 'tested anywhere') and the right-hand sides assigned to
    each local (one hop of `idx = expr;`)"""

    def __init__(self, fd):
        self.low = {}     # lower bounds some condition of the function proves on a branch that does not exit
        self.assign = collections.defaultdict(list)   # reference key -> right-hand sides and decrement nodes written to it
        self.loops = []   # (file, start, end) of every loop: a write after a site in the same loop still reaches it
        self.cur = None   # (file, offset) of the site being examined
        self.pairs = []   # reference sets of every condition: a test that names both operands of `a - b`
        self.floor = {}   # local -> least value it ever holds, when every write is a constant, `++` or `+= const`
        bad = set()
        floors = {}
        for n in fd.walk_preorder():
            k = n.kind
            if k == K.VAR_DECL and n.semantic_parent is not None and n.semantic_parent.kind == K.FUNCTION_DECL:
                init = [c for c in kids(n) if c.kind not in (K.PARM_DECL,)]
                cv = const_of(strip(init[-1])) if init else None
                if init and cv is None:
                    bad.add("v:" + n.spelling)
                elif init:
                    floors["v:" + n.spelling] = min(floors.get("v:" + n.spelling, cv), cv)
            elif k == K.BINARY_OPERATOR and op_of(n) == "Assign":
                b = kids(n)
                lk = lvalue_key(b[0]) if b else None
                if lk and lk.startswith("v:"):
                    cv = const_of(strip(b[1]))
                    if cv is None:
                        bad.add(lk)
                    else:
                        floors[lk] = min(floors.get(lk, cv), cv)
            elif k == K.COMPOUND_ASSIGNMENT_OPERATOR:
                b = kids(n)
                lk = lvalue_key(b[0]) if b else None
                toks = [t.spelling for t in n.get_tokens()]
                cv = const_of(strip(b[1])) if len(b) == 2 else None
                if lk and lk.startswith("v:") and not (("+=" in toks) and cv is not None and cv > 0):
                    bad.add(lk)
            elif k == K.UNARY_OPERATOR:
                b = kids(n)
                toks = [t.spelling for t in n.get_tokens()]
                lk = lvalue_key(b[0]) if b else None
                if lk and lk.startswith("v:") and toks and ("--" in (toks[0], toks[-1]) or toks[0] == "&"):
                    bad.add(lk)
        self.floor = {x: v for x, v in floors.items() if x not in bad}
        for n in fd.walk_preorder():
            k = n.kind
            ks = kids(n)
            if k in LOOPS:
                self.loops.append((n.extent.start.file.name if n.extent.start.file else None, n.extent.start.offset,
                                   n.extent.end.offset))
            if k in (K.IF_STMT, K.CONDITIONAL_OPERATOR, K.WHILE_STMT, K.DO_STMT, K.FOR_STMT) and ks:
                self.pairs.append(refs_of(ks[-1] if k == K.DO_STMT else ks[0]) if k != K.FOR_STMT
                                  else set().union(*[refs_of(c) for c in ks[:-1]]))
            elif k == K.BINARY_OPERATOR and op_of(n) in ("LAnd", "LOr") and len(ks) == 2:
                self.pairs.append(refs_of(ks[0]))
            if k in (K.IF_STMT, K.CONDITIONAL_OPERATOR) and ks:
                truths = (True, False)
                if k == K.IF_STMT and len(ks) >= 2 and exits(ks[1]):
                    truths = (False,)
                elif k == K.IF_STMT and len(ks) == 3 and exits(ks[2]):
                    truths = (True,)
                for t in truths:
                    self.low = merge(self.low, facts(ks[0], t))
            elif k in (K.WHILE_STMT, K.DO_STMT, K.FOR_STMT) and ks:
                for c in (ks[:-1] if k == K.FOR_STMT else ks[:1] if k == K.WHILE_STMT else ks[-1:]):
                    self.low = merge(self.low, facts(c, True))
            elif k == K.SWITCH_STMT and ks:
                self.low = merge(self.low, {x: INF for x in refs_of(ks[0])})
            elif k == K.BINARY_OPERATOR and op_of(n) in ("LAnd", "LOr") and len(ks) == 2:
                self.low = merge(self.low, facts(ks[0], True))
                self.low = merge(self.low, facts(ks[0], False))
            if k == K.VAR_DECL and n.semantic_parent is not None and n.semantic_parent.kind == K.FUNCTION_DECL:
                init = [c for c in kids(n) if c.kind not in (K.PARM_DECL,)]
                if init:
                    self.assign["v:" + n.spelling].append(init[-1])
            elif k == K.BINARY_OPERATOR and op_of(n) == "Assign":
                b = kids(n)
                lk = akey(b[0]) if b else None
                if lk and len(b) == 2:
                    self.assign[lk].append(b[1])
            elif k == K.COMPOUND_ASSIGNMENT_OPERATOR or (k == K.UNARY_OPERATOR and dec_form(n)):
                b = kids(n)
                lk = akey(b[0]) if b else None
                if lk and (k == K.UNARY_OPERATOR or "-=" in [t.spelling for t in n.get_tokens()]):
                    self.assign[lk].append(n)       # `n -= k;` / `n--;` after which `n` is read: a subtraction of `n`


def reaches(fn, node):
    """False when `node` (a write to a variable) comes after the site being examined in the text and no loop contains
    both: the value it stores cannot be the one the site reads"""
    if fn.cur is None or node.location.file is None or node.location.file.name != fn.cur[0]:
        return True
    off = node.location.offset
    if off < fn.cur[1]:
        return True
    return any(fl == fn.cur[0] and a <= off <= b and a <= fn.cur[1] <= b for fl, a, b in fn.loops)


def dec_form(n):
    """a `--x` / `x--` expression (the operator tokens of a unary node), 'pre' | 'post' | None"""
    toks = [t.spelling for t in n.get_tokens()]
    if toks and toks[0] == "--":
        return "pre"
    if toks and toks[-1] == "--":
        return "post"
    return None


def exits(stmt):
    """True when a statement list ends in a return/goto/break/continue (the early-exit guard)"""
    c = stmt
    while c is not None and c.kind == K.COMPOUND_STMT:
        ks = kids(c)
        c = ks[-1] if ks else None
    return c is not None and c.kind in EXITS


INF = 1 << 40
CMP = {"LT": "<", "GT": ">", "LE": "<=", "GE": ">=", "EQ": "==", "NE": "!="}
NEG = {"<": ">=", ">": "<=", "<=": ">", ">=": "<", "==": "!=", "!=": "=="}
FLIP = {"<": ">", ">": "<", "<=": ">=", ">=": "<=", "==": "==", "!=": "!="}


def lvalue_key(e):
    """reference key of an expression that is one lvalue (a variable, a member, an array element), else None"""
    e = strip(e)
    while e is not None and e.kind == K.CSTYLE_CAST_EXPR:
        ks = kids(e)
        e = strip(ks[-1]) if ks else None
    return ref_key(e) if e is not None else None


def akey(e):
    """key of a variable or member written in the function (hops): a member is told apart by its whole spelling
    (`p->count` is not `q->count`), a variable by its name"""
    e = strip(e)
    while e is not None and e.kind == K.CSTYLE_CAST_EXPR:
        ks = kids(e)
        e = strip(ks[-1]) if ks else None
    if e is None:
        return None
    if e.kind == K.MEMBER_REF_EXPR:
        return "M:" + text(e, 80)
    if e.kind == K.DECL_REF_EXPR and e.referenced is not None and e.referenced.kind in (K.VAR_DECL, K.PARM_DECL):
        return "v:" + e.spelling
    return None


def lv_off(e):
    """(reference key, constant offset) of `x`, `x - K` or `x + K` (casts skipped), else (None, 0)"""
    e = strip(e)
    while e is not None and e.kind == K.CSTYLE_CAST_EXPR:
        ks = kids(e)
        e = strip(ks[-1]) if ks else None
    if e is not None and e.kind == K.UNARY_OPERATOR and dec_form(e):
        b = kids(e)
        if b:       # `n-- > 0` tests the old n, `--n > 0` the new one
            return lvalue_key(b[0]), (0 if dec_form(e) == "post" else -1)
    if e is not None and e.kind == K.BINARY_OPERATOR and op_of(e) in ("Add", "Sub"):
        b = kids(e)
        if len(b) == 2:
            kv = const_of(strip(b[1]))
            if kv is not None:
                k = lvalue_key(b[0])
                return (k, kv if op_of(e) == "Add" else -kv) if k else (None, 0)
    return lvalue_key(e) if e is not None else None, 0


def sub_tests(cond):
    """{"S:<text>": 1} for every subtraction a comparison of `cond` tests as a whole (`(a - b - 1) < 0`, `(u32)(a - b) > 9`):
    the value is bounded at that site, whatever the operands are"""
    out = {}
    for n in cond.walk_preorder():
        if n.kind == K.BINARY_OPERATOR and op_of(n) in CMP:
            for o in kids(n):
                o = strip(o)
                while o is not None and o.kind == K.CSTYLE_CAST_EXPR:
                    ks = kids(o)
                    o = strip(ks[-1]) if ks else None
                if o is not None and o.kind == K.BINARY_OPERATOR and op_of(o) == "Sub":
                    out["S:" + text(o, 120)] = 1
    return out


def facts(cond, truth):
    return merge(_facts(cond, truth), sub_tests(cond)) if cond is not None else {}


def _facts(cond, truth):
    """{ref key: lowest value the reference can have} proved by `cond` evaluating to `truth` (a lower bound only: an
    upper-bound test such as `a >= 6` says nothing about `a - 1`)"""
    c = strip(cond)
    if c is None:
        return {}
    ks = kids(c)
    if c.kind == K.UNARY_OPERATOR and ks and next((t.spelling for t in c.get_tokens()), "") == "!":
        return facts(ks[0], not truth)
    if c.kind == K.BINARY_OPERATOR and len(ks) == 2:
        o = op_of(c)
        if o in ("LAnd", "LOr"):
            both = (o == "LAnd") == truth       # && true / || false: both sides known
            fa, fb = facts(ks[0], truth), facts(ks[1], truth)
            if both:
                return {k: max(fa.get(k, 0), fb.get(k, 0)) for k in set(fa) | set(fb)}
            return {k: min(fa[k], fb[k]) for k in set(fa) & set(fb)}
        if o in CMP:
            op = CMP[o] if truth else NEG[CMP[o]]
            (lk, lo), (rk, ro) = lv_off(ks[0]), lv_off(ks[1])
            lc, rc = const_of(strip(ks[0])), const_of(strip(ks[1]))
            off = 0
            if lk and rc is not None:
                key, c0, off = lk, rc - lo, lo
            elif rk and lc is not None:
                key, c0, op, off = rk, lc - ro, FLIP[op], ro
            elif lk and rk:
                # `x < y` / `y > x`: y is above x, and x (an index or a count) is not below 0: y >= 1
                # R:a:b = "a >= b" for the subtraction `a - b` of two variables (offsets make it a different relation)
                rel = {} if lo or ro else ({"R:%s:%s" % (lk, rk): 1} if op in (">", ">=", "==") else {})
                if not (lo or ro) and op in ("<", "<=", "=="):
                    rel["R:%s:%s" % (rk, lk)] = 1
                if op == "<":
                    return {**rel, rk: 1, "U:" + lk: 1}
                if op == ">":
                    return {**rel, lk: 1, "U:" + rk: 1}
                if op == "<=":
                    return {**rel, "U:" + lk: 1}
                if op == ">=":
                    return {**rel, "U:" + rk: 1}
                return rel
            elif lk:
                key, c0 = lk, None
            elif rk:
                key, c0, op = rk, None, FLIP[op]
            else:
                return {}
            if op == ">":
                return {key: INF if c0 is None else c0 + 1}
            if op == ">=":
                return {key: INF if c0 is None else c0}
            if op == "==":
                return {key: INF if c0 is None else c0, "U:" + key: 1}
            if op in ("<", "<="):
                # an upper-bound test: it rejects a wrapped 32-bit value; `x - K < C` tests the subtraction itself
                return {"U:" + key: 1, "U:%s:%d" % (key, -off): 1} if off else {"U:" + key: 1}
            if op == "!=" and c0 == 0:
                return {key: 1}
        return {}
    if c.kind == K.UNARY_OPERATOR and ks and dec_form(c) and truth:
        k = lvalue_key(ks[0])      # `while (n--)` / `while (--n)`: n was not 0 when the decrement ran
        return {k: 1} if k else {}
    k = lvalue_key(c)
    if k and truth:
        return {k: 1}      # `if (a)`: nonzero
    return {}


def merge(a, b):
    out = dict(a)
    for k, v in b.items():
        out[k] = max(out.get(k, 0), v)
    return out


def is_ptr(n):
    return n.type.get_canonical().kind in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY)


def find_subs(e, path, fn, seen, out, depth=0, hop=None, post=False):
    """subtractions reaching the index `e` through + - * <<, casts and the writes to the variables on the way:
    `X - K`, `X - Y` (Y not a constant), `--x`, `x -= k`, and, after a hop through a variable that is written elsewhere
    in the function, `x--`. `out` gets (node, path, K or None, Y or None, hop); `path` = nodes from the index down to
    `e`; `hop` is "field" once the value went through a member or a global (a write the function may order any way)"""
    if e is None or depth > 14:
        return
    k = e.kind
    path = path + [e]
    if k in PASS:
        for c in kids(e)[-1:]:
            find_subs(c, path, fn, seen, out, depth + 1, hop, post)
    elif k == K.CSTYLE_CAST_EXPR:
        t = itype(e.type)
        if t is None or t[0] < 4:      # a cast to u8/u16 wraps the same way everywhere
            return
        for c in kids(e)[-1:]:
            find_subs(c, path, fn, seen, out, depth + 1, hop, post)
    elif k == K.UNARY_OPERATOR:
        d = dec_form(e)
        t = itype(e.type)
        if (d == "pre" or (d == "post" and post)) and t is not None and t[0] >= 4:
            out.append((e, path, 1, None, hop))
    elif k == K.COMPOUND_ASSIGNMENT_OPERATOR:
        b = kids(e)
        t = itype(e.type)
        if len(b) == 2 and "-=" in [x.spelling for x in e.get_tokens()] and t is not None and t[0] >= 4 \
                and not is_ptr(b[0]):
            kv = const_of(strip(b[1]))
            if kv is None:
                out.append((e, path, None, b[1], hop))
            elif kv > 0:
                out.append((e, path, kv, None, hop))
    elif k == K.BINARY_OPERATOR:
        o = op_of(e)
        b = kids(e)
        if len(b) != 2:
            return
        if o == "Sub":
            kv = const_of(strip(b[1]))
            if itype(e.type) is not None and not is_ptr(b[0]) and not is_ptr(b[1]):
                if kv is not None and kv > 0:
                    out.append((e, path, kv, None, hop))
                elif kv is None:
                    out.append((e, path, None, b[1], hop))
            find_subs(b[0], path, fn, seen, out, depth + 1, hop, post)
            if kv is None:
                find_subs(b[1], path, fn, seen, out, depth + 1, hop, post)
        elif o in ("Add", "Mul", "Shl"):
            # the count of `x << n` scales nothing once the value went through a variable
            for c in (b[:1] if o == "Shl" and post else b):
                find_subs(c, path, fn, seen, out, depth + 1, hop, post)
        elif o == "Assign":
            find_subs(b[1], path, fn, seen, out, depth + 1, hop, post)
    elif k in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR):
        key = akey(e)
        if key is None or key in seen or key not in fn.assign:
            return
        if k == K.DECL_REF_EXPR and e.referenced.kind == K.VAR_DECL and storage(e) == "global":
            hop = "field"
        elif k == K.MEMBER_REF_EXPR:
            hop = "field"
        for rhs in [r for r in fn.assign[key] if reaches(fn, r)][:4]:
            find_subs(rhs, path, fn, seen | {key}, out, depth + 1, hop, True)


def ubound(e, fn, seen, depth=0):
    """greatest value an unsigned expression can hold (a mask, a u8/u16 type, a remainder, a shift of those, a local only
    written with such values), or None. `K - x` cannot wrap while x <= K."""
    e = strip(e)
    if e is None or depth > 8:
        return None
    cv = const_of(e)
    if cv is not None:
        return cv if cv >= 0 else None
    t = e.type.get_canonical().kind
    k = e.kind
    if k == K.CSTYLE_CAST_EXPR:
        ks = kids(e)
        inner = ubound(ks[-1], fn, seen, depth + 1) if ks else None
        ct = itype(e.type)
        lim = (1 << (8 * ct[0])) - 1 if ct and ct[1] and ct[0] < 8 else None
        return min(x for x in (inner, lim) if x is not None) if (inner is not None or lim is not None) else None
    if t in (TK.UCHAR, TK.CHAR_U):
        return 0xFF
    if t == TK.USHORT:
        return 0xFFFF
    if k == K.BINARY_OPERATOR:
        b = kids(e)
        o = op_of(e)
        if len(b) == 2 and o == "And":
            xs = [x for x in (ubound(b[0], fn, seen, depth + 1), ubound(b[1], fn, seen, depth + 1)) if x is not None]
            return min(xs) if xs else None
        if len(b) == 2 and o == "Rem":
            c = const_of(strip(b[1]))
            return c - 1 if c and c > 0 else None
        if len(b) == 2 and o == "Shr":
            c = const_of(strip(b[1]))
            lb = ubound(b[0], fn, seen, depth + 1)
            if c is not None and 0 <= c < 32:
                return (lb if lb is not None else 0xFFFFFFFF) >> c
        if len(b) == 2 and o == "Sub" and const_of(strip(b[0])) is not None and const_of(strip(b[0])) >= 0:
            return const_of(strip(b[0]))      # `K - x`: in [0, K] while x does (the circular case is judged at its own site)
        return None
    if k == K.DECL_REF_EXPR and e.referenced is not None and e.referenced.kind == K.VAR_DECL \
            and storage(e) == "local" and e.spelling not in seen:
        rhs = fn.assign.get("v:" + e.spelling)
        if not rhs or any(r.kind in (K.UNARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR) for r in rhs):
            return None
        bs = [ubound(r, fn, seen | {e.spelling}, depth + 1) for r in rhs]
        return None if None in bs else max(bs)
    return None


def wrapped(sub, path):
    """True when the value reaches the index as an unsigned 32-bit one: the outermost 32-bit integer type on the way from the
    subtraction to the index decides (a negative value stays negative through a signed type, and is 2^32 - k through an
    unsigned one whatever type the subtraction itself has: `u32 y = (s32)a - 1;` wraps, `s32 x = a - 1; tbl[x]` does not)"""
    for n in path[:path.index(sub) + 1]:
        t = itype(n.type)
        if t is not None and t[0] == 4:
            return t[1]
    return False


def sinks(top):
    """(index expression, base expression, form) for every place `top` uses an integer as an element offset"""
    k = top.kind
    b = kids(top)
    if k == K.ARRAY_SUBSCRIPT_EXPR and len(b) == 2:
        return [(b[1], b[0], "[]")]
    if k == K.BINARY_OPERATOR and op_of(top) in ("Add", "Sub") and len(b) == 2:
        if top.type.get_canonical().kind != TK.POINTER:
            return []
        l, r = b
        lp = l.type.get_canonical().kind in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY)
        rp = r.type.get_canonical().kind in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY)
        if lp and not rp:
            return [(r, l, "ptr+")]
        if rp and not lp:
            return [(l, r, "ptr+")]
    if k == K.COMPOUND_ASSIGNMENT_OPERATOR and len(b) == 2 and "+=" in [t.spelling for t in top.get_tokens()]:
        if b[0].type.get_canonical().kind == TK.POINTER and itype(b[1].type) is not None:
            return [(b[1], b[0], "ptr+=")]
    if k == K.CSTYLE_CAST_EXPR and top.type.get_canonical().kind == TK.POINTER and b:
        inner = b[-1]
        if itype(inner.type) is not None:
            return [(inner, inner, "addr")]
    return []


def per_file(tu, path):
    res = dict(rows=[], errors=sum(1 for d in tu.diagnostics if d.severity >= ci.Diagnostic.Error), sites=0)
    for top in tu.cursor.get_children():
        if top.kind != K.FUNCTION_DECL or not top.is_definition():
            continue
        f = top.location.file
        fp = C.rel(f.name) if f else None
        if fp is None or not (fp.startswith("src/") or fp.startswith("include/")):
            continue
        if fp.startswith("include/") and C.generated_header(fp):
            continue
        body = next((c for c in top.get_children() if c.kind == K.COMPOUND_STMT), None)
        if body is None:
            continue
        fn = Fn(top)
        out = res["rows"]
        name = top.spelling

        pending = []
        subacts = {}      # facts holding at each subtraction node: a hop's guard is the one around the write, not the use

        def site(n, act):
            for idx, base, form in sinks(n):
                found = []
                fn.cur = (n.location.file.name if n.location.file else None, n.location.offset)
                find_subs(idx, [], fn, frozenset(), found)
                for item in found:
                    pending.append((n, act, idx, base, form, item))

        def judge(n, act, idx, base, form, item):  # noqa: C901
            sub, p, kv, sref, hop = item
            res["sites"] += 1
            check = "I-wrap" if wrapped(sub, p) else "I-neg"
            mk = kids(sub)[0]
            mrefs = refs_of(mk)
            srefs = refs_of(sref) if sref is not None else set()
            if not mrefs and not srefs and storage(mk) != "call":
                return             # a constant expression: not value dependent
            act = merge(act, subacts.get(sub.hash, {}))
            ro = root_object(base) if form != "addr" else None
            sl = n.location
            sfile = C.rel(sl.file.name) if sl.file else fp
            if sfile is None or not (sfile.startswith("src/") or sfile.startswith("include/")):
                sfile = fp
            mkey = lvalue_key(mk)
            mkeys = [mkey] if mkey else sorted(mrefs)
            if sref is None:
                ok = any(max(act.get(x, 0), fn.floor.get(x, 0)) >= kv for x in mkeys)
                if not ok and mkey and "U:%s:%d" % (mkey, kv) in act:
                    ok = True
                tested = any(fn.low.get(x, 0) >= kv for x in mkeys)
                label = str(kv)
            else:
                # `a - b`: only a test that relates the operands bounds it (`a >= b`, `b <= a`, a loop `i < a` over
                # `b = i`); `K - b` needs an upper bound on b (a test, or a value that cannot exceed K: `x & 0xFF`, a u8).
                skey = lvalue_key(sref)
                skeys = [skey] if skey else sorted(srefs)
                if mrefs:
                    rel = ["R:%s:%s" % (m, x) for m in mkeys for x in skeys]
                    ok = any(x in act for x in rel)
                    tested = any(x in fn.low for x in rel) or any(
                        (set(mkeys) & q) and (set(skeys) & q) for q in fn.pairs)
                else:
                    kc, ub = const_of(strip(mk)), ubound(sref, fn, frozenset())
                    ok = any("U:" + x in act for x in skeys) or (kc is not None and ub is not None and ub <= kc)
                    tested = any("U:" + x in fn.low for x in skeys)
                label = text(sref, 40)
            if not ok:      # the subtraction, or one that contains it (`a - b - 1` for `a - b`), is tested as a whole
                for q in p[:p.index(sub) + 1] + ([sub] if sub.kind == K.BINARY_OPERATOR else []):
                    q = strip(q)
                    if q is not None and q.kind == K.BINARY_OPERATOR and op_of(q) == "Sub" and "S:" + text(q, 120) in act:
                        ok = True
                        break
            ikey = lvalue_key(idx)
            if ikey and not ok:         # the index variable itself is tested (`if (r >= 0 && r < 4) tbl[r]`)
                ok = ("U:" + ikey in act) if check == "I-wrap" else (ikey in act or "U:" + ikey in act)
            guard = "enclosed" if ok else ("elsewhere" if tested else "none")
            skind = "dec" if sub.kind in (K.UNARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR) else \
                ("var" if sref is not None else "const")
            out.append(dict(check=check, file=sfile, line=sl.line, fn=name, form=form, expr=text(idx),
                            minuend=text(mk, 60), sub=label, store=opacity(mk),
                            sstore=opacity(sref) if sref is not None else "const", kind=skind, hop=hop,
                            guard=guard, base=text(base, 50) if form != "addr" else "(addr)",
                            obj=list(ro) if ro else None, utype=itype(sub.type)))

        def walk(n, act):
            k = n.kind
            if k in (K.UNARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR) or (k == K.BINARY_OPERATOR and op_of(n) == "Sub"):
                subacts[n.hash] = act
            if k in (K.ARRAY_SUBSCRIPT_EXPR, K.BINARY_OPERATOR, K.CSTYLE_CAST_EXPR, K.COMPOUND_ASSIGNMENT_OPERATOR):
                site(n, act)
            ks = kids(n)
            if k in (K.IF_STMT, K.CONDITIONAL_OPERATOR) and ks:
                walk(ks[0], act)
                if len(ks) > 1:
                    walk(ks[1], merge(act, facts(ks[0], True)))
                for c in ks[2:]:
                    walk(c, merge(act, facts(ks[0], False)))
            elif k == K.WHILE_STMT and ks:
                walk(ks[0], act)
                for c in ks[1:]:
                    walk(c, merge(act, facts(ks[0], True)))
            elif k == K.SWITCH_STMT and ks:
                walk(ks[0], act)
                r = {x: INF for x in refs_of(ks[0])}
                for c in ks[1:]:
                    walk(c, merge(act, r))
            elif k == K.DO_STMT and ks:
                for c in ks:
                    walk(c, act)
            elif k == K.FOR_STMT and ks:
                # `for (i = C; ...; i++)` keeps i >= C; a condition `i > C` / `i >= C` bounds it from below
                inner = dict(act)
                head = ks[:-1]
                for c in head:
                    walk(c, act)
                    for n2 in c.walk_preorder():
                        if n2.kind == K.BINARY_OPERATOR and op_of(n2) == "Assign":
                            b = kids(n2)
                            kk, cv = lvalue_key(b[0]), const_of(strip(b[1]))
                            if kk and cv is not None and cv > 0:
                                inner[kk] = max(inner.get(kk, 0), cv)
                        elif n2.kind == K.VAR_DECL:
                            b = kids(n2)
                            cv = const_of(strip(b[-1])) if b else None
                            if cv is not None and cv > 0:
                                inner["v:" + n2.spelling] = max(inner.get("v:" + n2.spelling, 0), cv)
                for c in head:
                    if c.kind not in (K.BINARY_OPERATOR, K.UNARY_OPERATOR, K.DECL_STMT, K.COMPOUND_ASSIGNMENT_OPERATOR):
                        inner = merge(inner, facts(c, True))
                    elif c.kind == K.BINARY_OPERATOR and op_of(c) in CMP:
                        inner = merge(inner, facts(c, True))
                walk(ks[-1], inner)
            elif k == K.BINARY_OPERATOR and op_of(n) in ("LAnd", "LOr") and len(ks) == 2:
                walk(ks[0], act)
                walk(ks[1], merge(act, facts(ks[0], op_of(n) == "LAnd")))
            elif k == K.COMPOUND_STMT:
                cur = act
                for c in ks:
                    walk(c, cur)
                    if c.kind == K.IF_STMT:
                        ik = kids(c)
                        if len(ik) >= 2 and exits(ik[1]):
                            cur = merge(cur, facts(ik[0], False))
                        elif len(ik) == 3 and exits(ik[2]):
                            cur = merge(cur, facts(ik[0], True))
            else:
                for c in ks:
                    walk(c, act)

        walk(body, {})
        for args in pending:
            judge(*args)
    return res


OPAQUE = ("param", "field", "global", "elem", "call")


def rank_of(r):
    """-> (rank, why)"""
    if r["guard"] == "enclosed":
        return "coincidence", "guarded: a condition naming the minuend encloses the site or exits before it"
    ut = r["utype"]
    var = r["kind"] == "var"
    what = {"const": "`%s - %s`", "var": "`%s - %s`", "dec": "the decrement `%s - %s`"}[r["kind"]] % (r["minuend"], r["sub"])
    opaque = r["store"] in OPAQUE and (r["sstore"] in OPAQUE or not var) and r["hop"] is None
    if r["check"] == "I-wrap":
        if opaque and r["guard"] == "none":
            return "proved", ("%s is computed in an unsigned %d-bit type (value from a %s) and no condition of the "
                              "function tests it: %s gives about 2^32, a host read about 16 GiB from the object (M-058)"
                              % (what, 8 * ut[0], r["store"],
                                 "the operand below the subtrahend" if var else "a value below %s" % r["sub"]))
        return "likely", ("%s reaches the index as an unsigned 32-bit value (%s, %s%s): a value below the subtrahend wraps "
                          "to about 2^32 - host read about 16 GiB from the object"
                          % (what, r["store"] if not var else "%s/%s" % (r["store"], r["sstore"]),
                             "a test that does not dominate the site" if r["guard"] == "elsewhere" else "no test",
                             ", through a member or a global" if r["hop"] else ""))
    obj = r["obj"]
    if (obj and obj[0] == "array" and obj[1] == "global" and r["guard"] == "none" and opaque):
        return "likely", ("%s indexes the table `%s` with a signed value nothing tests: below the subtrahend retail reads the "
                          "object linked before it, the port's separate object" % (what, obj[2]))
    return "coincidence", "signed subtraction on a pointer or a guarded/local value: reads one element before the object on both targets"


def load_triage(path):
    p = Path(path)
    if not p.exists():
        return []
    out = json.loads(p.read_text())
    for r in out:
        if not r.get("why"):
            raise SystemExit("idxunder_triage: every entry needs a `why`: %r" % (r,))
    return out


def main():
    valued = {"--only", "--jobs", "--json", "--md", "--rev", "--triage"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    files = explicit if explicit else source_files([], data=True)
    results = list(scan(files, per_file, label="files", cache=True))
    errors = sum(r["errors"] for r in results)
    sites = sum(r["sites"] for r in results)
    rows = {}
    for r in (x for res in results for x in res["rows"]):
        rank, why = rank_of(r)
        key = "%s|%s|%s|%s - %s" % (r["check"], r["file"], r["fn"], r["minuend"], r["sub"])
        row = dict(r, rank=rank, msg="index `%s` of `%s`: %s" % (r["expr"], r["base"], why), key=key, count=1)
        old = rows.get(key)
        if old is None:
            rows[key] = row
        else:
            old["count"] += 1
            if RANKORDER[rank] < RANKORDER[old["rank"]]:
                row["count"] = old["count"]
                rows[key] = row
    rows = list(rows.values())
    only = opt("--only")
    if only and not explicit:
        rows = [r for r in rows if only in r["file"] or only in r["fn"]]
    triage = [] if "--no-triage" in sys.argv else load_triage(opt("--triage", HERE / "idxunder_triage.json"))
    for r in rows:
        r["msg"] = re.sub(r"\((?:unnamed|anonymous) [a-z]+ at [^)]*\)", "(anonymous)", r["msg"])
        for t in triage:
            if fnmatch.fnmatch(r["file"], t["file"]) and t.get("fn", r["fn"]) == r["fn"] \
                    and t.get("check", r["check"]) == r["check"] and (not t.get("expr") or t["expr"] in r["expr"]) \
                    and r["rank"] in ("proved", "likely"):
                r["rank"] = "triaged"
                r["msg"] += " | triaged: " + t["why"]
                break
        r["sev"] = SEV[r["rank"]]
    rows.sort(key=lambda r: (RANKORDER[r["rank"]], r["check"], r["file"], r["line"]))
    counts = collections.Counter(r["rank"] for r in rows)
    shown = ("proved", "likely", "triaged", "coincidence") if "--all" in sys.argv else ("proved", "likely")
    for r in rows:
        if r["rank"] in shown:
            print("%-11s %-6s %s:%d %s: %s%s" % (r["rank"], r["check"], r["file"], r["line"], r["fn"], r["msg"],
                                                 " (x%d)" % r["count"] if r["count"] > 1 else ""))
    print(", ".join("%s %d" % (k, counts.get(k, 0)) for k in ("proved", "likely", "triaged", "coincidence")))
    bycheck = collections.Counter((r["check"], r["rank"]) for r in rows)
    print("; ".join("%s: %s" % (c, " ".join("%s %d" % (k, bycheck.get((c, k), 0)) for k in
                                            ("proved", "likely", "triaged", "coincidence")))
                    for c in ("I-wrap", "I-neg")))
    print("files %d, libclang error diagnostics %d, index sites with a subtraction %d" % (len(files), errors, sites))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps({"counts": dict(counts), "errors": errors, "findings": rows},
                                                  indent=1, default=list) + "\n")
    if opt("--md"):
        md = ["# idxunder_audit (tools/portable/idxunder_audit.py)", ""]
        md += ["- %s: %d" % (k, counts.get(k, 0)) for k in ("proved", "likely", "triaged", "coincidence")]
        for rk in ("proved", "likely", "triaged"):
            md += ["", "## " + rk, "", "| file:line | function | check | what |", "|---|---|---|---|"]
            md += ["| %s:%d | %s | %s | %s |" % (r["file"], r["line"], r["fn"], r["check"], r["msg"].replace("|", "\\|"))
                   for r in rows if r["rank"] == rk]
        Path(opt("--md")).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    main()
