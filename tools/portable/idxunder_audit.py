#!/usr/bin/env python3
"""Value-dependent index arithmetic: `(a - 1) * 6 + b` with `a == 0` (the M-058 class, r340).

M-058 (ghost.c `fn_1_F2740`): the time table `lbl_1_data_3E5B4` was indexed with the unsigned `(a - 1) * 6 + b`. For
`a == 0` the PowerPC build lands 24 bytes before the table, on the last six words of the table linked just before it (valid
retail data, read on purpose); AArch64 zero-extends the wrapped 32-bit value and reads 16 GiB past it. numconv_audit.py
does not look at unsigned index underflow and nothing else audits the value of an index, so the class needs its own tool.

What differs between the two targets is decided where the value meets the pointer, not by the declared type of the
operand: `u8`/`u16` operands are promoted to `int` (`x - 1` is -1, sign-extended on both targets), an `uptr`/64-bit value
wraps modulo 2^64 as PowerPC does. The audit therefore looks at every index (`T[i]`, `p + i`, `(T *)(base + i)`) and at the
subtractions `E - K` (K a positive constant) that reach it through `+ - * <<`, implicit conversions and one hop of a local
(`idx = expr; tbl[idx]`), and takes the type of each subtraction and of the conversions above it:

  I-wrap  the subtraction is computed in an unsigned 32-bit type and nothing between it and the index converts it to a
          signed type: for E < K the value is about 2^32 (or a multiple of the stride), and the host reads about 16 GiB
          away from the object. This is the shape that crashes.
  I-neg   the subtraction is signed (or 64-bit unsigned): E < K gives a small negative index. Retail reads the object
          linked before the table; the port links every data object alone, so the host reads another object or garbage.
          Only reported when the indexed object is a file-scope array or object (a table), as `tbl[k - 1]` on a heap
          pointer reads the same block on both.

Ranks (HIGH = proved, MED = likely, LOW = coincidence, as the other audits of this directory):
  proved       I-wrap whose minuend is a parameter, a field, a global, an array element or a call result and that no
               condition of the function names (no comparison, `!x`, bare test, switch, loop header on it).
  likely       I-wrap whose minuend is a plain local, or is a test that does not dominate the site without an exit before the
               site; I-neg of a table indexed by an opaque value that nothing tests.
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
ids), a value forwarded through several locals, `--n`/`n--` as the index, subtrahends that are not constants.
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
        self.assign = collections.defaultdict(list)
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
                    self.assign[n.spelling].append(init[-1])
            elif k == K.BINARY_OPERATOR and op_of(n) == "Assign":
                b = kids(n)
                lhs = strip(b[0]) if b else None
                if lhs is not None and lhs.kind == K.DECL_REF_EXPR:
                    self.assign[lhs.spelling].append(b[1])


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


def lv_off(e):
    """(reference key, constant offset) of `x`, `x - K` or `x + K` (casts skipped), else (None, 0)"""
    e = strip(e)
    while e is not None and e.kind == K.CSTYLE_CAST_EXPR:
        ks = kids(e)
        e = strip(ks[-1]) if ks else None
    if e is not None and e.kind == K.BINARY_OPERATOR and op_of(e) in ("Add", "Sub"):
        b = kids(e)
        if len(b) == 2:
            kv = const_of(strip(b[1]))
            if kv is not None:
                k = lvalue_key(b[0])
                return (k, kv if op_of(e) == "Add" else -kv) if k else (None, 0)
    return lvalue_key(e) if e is not None else None, 0


def facts(cond, truth):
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
                if op == "<":
                    return {rk: 1, "U:" + lk: 1}
                if op == ">":
                    return {lk: 1, "U:" + rk: 1}
                if op == "<=":
                    return {"U:" + lk: 1}
                if op == ">=":
                    return {"U:" + rk: 1}
                return {}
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
    k = lvalue_key(c)
    if k and truth:
        return {k: 1}      # `if (a)`: nonzero
    return {}


def merge(a, b):
    out = dict(a)
    for k, v in b.items():
        out[k] = max(out.get(k, 0), v)
    return out


def find_subs(e, path, fn, seen, out, depth=0):
    """subtractions `X - K` reaching the index `e` through + - * <<, casts and one local hop; `path` = nodes from the
    index down to `e`"""
    if e is None or depth > 14:
        return
    k = e.kind
    path = path + [e]
    if k in PASS:
        for c in kids(e)[-1:]:
            find_subs(c, path, fn, seen, out, depth + 1)
    elif k == K.CSTYLE_CAST_EXPR:
        t = itype(e.type)
        if t is None or t[0] < 4:      # a cast to u8/u16 wraps the same way everywhere
            return
        for c in kids(e)[-1:]:
            find_subs(c, path, fn, seen, out, depth + 1)
    elif k == K.BINARY_OPERATOR:
        o = op_of(e)
        b = kids(e)
        if len(b) != 2:
            return
        if o == "Sub":
            kv = const_of(strip(b[1]))
            if kv is not None and kv > 0 and itype(e.type) is not None:
                out.append((e, path, kv))
            find_subs(b[0], path, fn, seen, out, depth + 1)
            if kv is None:
                find_subs(b[1], path, fn, seen, out, depth + 1)
        elif o in ("Add", "Mul", "Shl"):
            for c in b:
                find_subs(c, path, fn, seen, out, depth + 1)
    elif k == K.DECL_REF_EXPR:
        d = e.referenced
        if d is not None and d.kind == K.VAR_DECL and storage(e) == "local" and e.spelling not in seen:
            for rhs in fn.assign.get(e.spelling, [])[:3]:
                find_subs(rhs, path, fn, seen | {e.spelling}, out, depth + 1)


def wrapped(sub, path):
    """True when the subtraction is unsigned 32-bit and every conversion above it keeps it unsigned or widens it"""
    t = itype(sub.type)
    if t is None or t[0] != 4 or not t[1]:
        return False
    for n in path[:path.index(sub)]:
        u = itype(n.type)
        if u is not None and u[0] == 4 and not u[1]:
            return False
    return True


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

        def site(n, act):  # noqa: C901
            for idx, base, form in sinks(n):
                found = []
                find_subs(idx, [], fn, frozenset(), found)
                for sub, p, kv in found:
                    res["sites"] += 1
                    check = "I-wrap" if wrapped(sub, p) else "I-neg"
                    mk = kids(sub)[0]
                    mrefs = refs_of(mk)
                    if not mrefs and storage(mk) != "call":
                        continue             # a constant expression: not value dependent
                    ro = root_object(base) if form != "addr" else None
                    sl = n.location
                    sfile = C.rel(sl.file.name) if sl.file else fp
                    if sfile is None or not (sfile.startswith("src/") or sfile.startswith("include/")):
                        sfile = fp
                    mkey = lvalue_key(mk)
                    if mkey:
                        ok = max(act.get(mkey, 0), fn.floor.get(mkey, 0)) >= kv
                    else:
                        ok = any(max(act.get(x, 0), fn.floor.get(x, 0)) >= kv for x in mrefs)
                    if not ok and mkey and "U:%s:%d" % (mkey, kv) in act:
                        ok = True
                    ikey = lvalue_key(idx)
                    if ikey and not ok:         # the index variable itself is tested (`if (r >= 0 && r < 4) tbl[r]`)
                        ok = ("U:" + ikey in act) if check == "I-wrap" else (ikey in act or "U:" + ikey in act)
                    if mkey:
                        tested = fn.low.get(mkey, 0) >= kv
                    else:
                        tested = any(fn.low.get(x, 0) >= kv for x in mrefs)
                    guard = "enclosed" if ok else ("elsewhere" if tested else "none")
                    out.append(dict(check=check, file=sfile, line=sl.line, fn=name, form=form, expr=text(idx),
                                    minuend=text(mk, 60), sub=kv, store=opacity(mk), guard=guard,
                                    base=text(base, 50) if form != "addr" else "(addr)",
                                    obj=list(ro) if ro else None, utype=itype(sub.type)))

        def walk(n, act):
            k = n.kind
            if k in (K.ARRAY_SUBSCRIPT_EXPR, K.BINARY_OPERATOR, K.CSTYLE_CAST_EXPR):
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
    return res


def rank_of(r):
    """-> (rank, why)"""
    if r["guard"] == "enclosed":
        return "coincidence", "guarded: a condition naming the minuend encloses the site or exits before it"
    ut = r["utype"]
    if r["check"] == "I-wrap":
        if r["store"] in ("param", "field", "global", "elem", "call") and r["guard"] == "none":
            return "proved", ("`%s - %d` is computed in an unsigned %d-bit type (value from a %s) and no condition of the "
                              "function tests it: 0 gives 2^32-%d, a host read about 16 GiB from the object (M-058)"
                              % (r["minuend"], r["sub"], 8 * ut[0], r["store"], r["sub"]))
        return "likely", ("`%s - %d` is computed in an unsigned %d-bit type (%s, %s): a value below %d wraps to 2^32 "
                          % (r["minuend"], r["sub"], 8 * ut[0], r["store"],
                             "a test that does not dominate the site" if r["guard"] == "elsewhere" else "no test", r["sub"])
                          + "- host read about 16 GiB from the object")
    obj = r["obj"]
    if (obj and obj[0] == "array" and obj[1] == "global" and r["guard"] == "none"
            and r["store"] in ("param", "field", "global", "elem", "call")):
        return "likely", ("`%s - %d` indexes the table `%s` with a signed value nothing tests: below %d retail reads the "
                          "object linked before it, the port's separate object" % (r["minuend"], r["sub"], obj[2], r["sub"]))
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
        key = "%s|%s|%s|%s - %d" % (r["check"], r["file"], r["fn"], r["minuend"], r["sub"])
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
