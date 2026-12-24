#!/usr/bin/env python3
"""Short arrays indexed past their dimension: GCC takes the index as in bounds (r380; the `Manager.part` defect of bg_cas_c.c).

bg_cas_c.c `fn_1_FCFA4` drew the emblems of a race with `for (i = 0; (s16)i < m->unk_4; i++) m->part[i]...`, `part` being
`Part part[1]` followed by padding and another member: on retail the four parts lie 0x4100 apart in one block and the
array is the way to reach them. GCC -O2 (-faggressive-loop-optimizations) takes `part[i]` with `i >= 1` as undefined, so the
loop runs once: the host asm had no loop at all, only the first emblem was drawn. Neither -Warray-bounds (gccsweep) nor
-Waggressive-loop-optimizations says a word about it: the access is in bounds as far as GCC knows, and only the number of
iterations is cut.

When GCC does that. Every array member that is the last member of its struct is treated as a flexible array
(-fstrict-flex-arrays=0, the default), whatever its dimension, *when it is reached through a pointer*. It is not when
  nonlast   another member follows it in the struct (`Part part[1]; u8 pad[..]; Sub sub;`),
  nested    the struct that ends with it is itself followed by another member of the outer struct the access goes through
            (`outer->in.arr[i]` with `in` not last in `outer`),
  element   the access goes through an element of an array (`t->tbl[k].arr[i]`, `gtbl[k].arr[i]`: the next element follows it;
            `p[k].arr[i]` with `p` a pointer is not: measured),
  declared  the base is a declared object (`g.arr[i]`, a global or a local): its size bounds the array,
  object    the array is itself a declared object of dimension <= maxdim (`u8 lbl[1]; lbl[i]`: the retail run of objects).
The array is then at most `dim` elements, an index that can reach `dim` is undefined, and GCC uses it (loop trip count,
value ranges, dead-code removal). Unions do not make a member non-final.

Accesses looked at: `E->arr[i]`, `E.arr[i]`, `&E->arr[i]`, `*(E->arr + i)` (an `ARRAY_SUBSCRIPT_EXPR`, or `+`/`-` on the decayed
member), for arrays of dimension 0..2 (`--maxdim N`). Per access: the index expression's upper bound is derived from the
constants it is made of, the conditions around the site (`i < K`, `i <= K`, `i == K`, `&&`/`||`/`!`, early exits, loop headers),
the constants a local is ever assigned, `& K`, `% K`, comparisons and `?:`.

Ranks (HIGH / MED / LOW, `triaged` = listed in tools/portable/shortarr_triage.json with a `why` and the `rank` it was written
for: a row that comes back at a higher rank stays visible):
  S-short  HIGH  a non-final array of dimension 0 or 1 (nonlast / nested / element / declared / object) indexed by an expression
                 that can exceed dim - 1 (a loop variable bounded by a variable, a parameter, anything unbounded). A 1-element
                 array indexed by a variable is the retail "view" idiom (the elements are other members or other objects):
                 when the index is a loop's variable the row says so, this is the shape GCC cuts to one iteration.
           MED   the same on an array of dimension 2: usually a true pair (two channels, two memory cards, stereo) whose
                 index is bounded by the data, not by the code: read the count that bounds it. --asm adds `loop-cut`.
           LOW   the index is bounded by the dimension (`i < K`, `& K`, constants assigned): shown with --all.
  S-const  MED   a non-final array indexed by a constant >= dim.
           LOW   the same on a final array (`u8 data[1]` and `data[5]`: the flexible-array idiom, valid through a pointer),
                 and `*(E->arr + i)` in both classes (measured: GCC derives no bound from pointer arithmetic, only from
                 subscripts).
  `object` rows (a global/local array object `u8 lbl[1]` indexed by a variable) are looked at for dimension 1 only: a pair
  of objects is an ordinary array.
Keys are stable (`class|file|fn|Type.member`; no line numbers; the sites of one member in one function are one row).

  python3 tools/portable/shortarr_audit.py [FILE.c ...] [--only SUBSTR] [--all] [--rev REV] [--jobs N] [--maxdim N]
        [--json OUT] [--md OUT] [--triage F | --no-triage] [--no-scan-cache] [--asm] [--port DIR]

--asm (slow) compiles the files that hold a HIGH row twice with the port's GCC flags (portflags.json), with and without
-fno-aggressive-loop-optimizations, and counts the loops (the distinct targets of backward branches) of each function:
`loop-cut` = fewer loops with the optimisation (the defect is live: the loop of the host asm is gone), `same` = nothing
cut (the index may still be folded: read the code), `inlined?` = the function is not in the asm. Not compiled: the
`*_regional.c` fragments.
--rev REV audits the tree of a git revision (`git archive` into a scratch directory, `build/GFZE01/include` linked from the
live tree, a private scan cache): `--rev 84c9b081~1 --only bg_cas_c.c --no-triage --asm` reports `Manager.part` / `fn_1_FCFA4` (HIGH)
on the text before the fix. With the port's `-fwrapv` (r500) the loop count no longer drops (3 and 3, was 3 and 4: `-fwrapv` alone
changes the scalar loop count of the compile without the optimisation) and the verdict is `differs, same loop count: read the
diff`; adding `-fwrapv` to the `shortarr-asm` drop list of portflags.json brings `loop-cut` back, at the cost of a base that is
not the port's.
Not handled: a pointer taken to the array first (`p = m->part; p[i]`), an index forwarded through several locals, an array
reached through a `void *` or a cast, a record whose array is hidden by a macro that is a function call.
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
    if not rev or os.environ.get("SHORTARR_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="shortarr_rev_")).resolve()
    subprocess.run("git archive %s include src config | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=live)
    (tmp / "build/GFZE01").mkdir(parents=True)
    (tmp / "build/GFZE01/include").symlink_to(live / "build/GFZE01/include")
    args = []
    for i, a in enumerate(sys.argv[1:], 1):
        if a == "--rev" or sys.argv[i - 1] == "--rev":
            continue
        if sys.argv[i - 1] in ("--json", "--md", "--triage", "--port"):
            a = str((live / a).resolve())
        args.append(a)
    env = dict(os.environ, SHORTARR_REV_CHILD="1", SHORTARR_LIVE=str(live), FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args:
        args += ["--triage", str(HERE / "shortarr_triage.json")]
    if "--port" not in args:
        args += ["--port", str(Path(os.environ.get("FZGX_PORT") or live / ".fzgx/portable/port").resolve())]
    r = subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env)
    sys.exit(r.returncode)


if __name__ == "__main__":
    _rev_reexec()

import ctypes  # noqa: E402

import _clang as C  # noqa: E402
import portflags  # noqa: E402
from _clang import K, ci, scan, source_files, strip  # noqa: E402

TK = ci.TypeKind
ROOT = C.ROOT
RANK = {"HIGH": 0, "MED": 1, "LOW": 2, "triaged": 3}
SEV = {"HIGH": "high", "MED": "med", "LOW": "low", "triaged": "info"}
sys.setrecursionlimit(20000)

lib = ci.conf.lib
lib.clang_Cursor_Evaluate.argtypes = [ci.Cursor]
lib.clang_Cursor_Evaluate.restype = ctypes.c_void_p
lib.clang_EvalResult_getKind.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsLongLong.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsLongLong.restype = ctypes.c_longlong
lib.clang_EvalResult_dispose.argtypes = [ctypes.c_void_p]

EXITS = {K.RETURN_STMT, K.GOTO_STMT, K.BREAK_STMT, K.CONTINUE_STMT}
CMP = {"LT": "<", "GT": ">", "LE": "<=", "GE": ">=", "EQ": "==", "NE": "!="}
NEG = {"<": ">=", ">": "<=", "<=": ">", ">=": "<", "==": "!=", "!=": "=="}
FLIP = {"<": ">", ">": "<", "<=": ">=", ">=": "<=", "==": "==", "!=": "!="}
ARRAYS = (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY)
UTYPE_MAX = {TK.UCHAR: 255, TK.CHAR_U: 255, TK.USHORT: 65535, TK.BOOL: 1}


def maxdim():
    return int(opt("--maxdim", 2))


def kids(c):
    return [k for k in c.get_children() if k.kind not in (K.TYPE_REF, K.UNEXPOSED_ATTR)]


def op_of(c):
    try:
        return c.binary_operator.name
    except Exception:   # noqa: BLE001
        return None


def const_of(c):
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


def text(c, limit=90):
    s = re.sub(r"\s+", " ", " ".join(t.spelling for t in c.get_tokens()))
    s = s.split(" # ")[0]
    return s if len(s) <= limit else s[:limit - 3] + "..."


def skipcasts(e):
    """strip parentheses, implicit conversions and explicit casts"""
    while e is not None:
        e = strip(e)
        if e is not None and e.kind == K.CSTYLE_CAST_EXPR:
            ks = kids(e)
            e = ks[-1] if ks else None
            continue
        break
    return e


def lvalue_key(e):
    e = skipcasts(e)
    if e is None:
        return None
    if e.kind == K.DECL_REF_EXPR:
        d = e.referenced
        if d is not None and d.kind in (K.VAR_DECL, K.PARM_DECL):
            return "v:" + e.spelling
    elif e.kind == K.MEMBER_REF_EXPR:
        return "m:" + text(e, 60)
    elif e.kind == K.ARRAY_SUBSCRIPT_EXPR:
        return "e:" + text(e, 60)
    return None


def exits(stmt):
    c = stmt
    while c is not None and c.kind == K.COMPOUND_STMT:
        ks = kids(c)
        c = ks[-1] if ks else None
    return c is not None and c.kind in EXITS


# ---------------------------------------------------------------------------------------------------------------------
# upper bounds of an index

def merge(a, b):
    """combine two sets of upper bounds that both hold"""
    out = dict(a)
    for k, v in b.items():
        out[k] = min(out.get(k, v), v)
    return out


def ubounds(cond, truth):
    """{key: inclusive upper bound} proved by `cond` evaluating to `truth`"""
    c = strip(cond)
    if c is None:
        return {}
    ks = kids(c)
    if c.kind == K.UNARY_OPERATOR and ks and next((t.spelling for t in c.get_tokens()), "") == "!":
        return ubounds(ks[0], not truth)
    if c.kind == K.BINARY_OPERATOR and len(ks) == 2:
        o = op_of(c)
        if o in ("LAnd", "LOr"):
            if (o == "LAnd") == truth:
                return merge(ubounds(ks[0], truth), ubounds(ks[1], truth))
            a, b = ubounds(ks[0], truth), ubounds(ks[1], truth)
            return {k: max(a[k], b[k]) for k in set(a) & set(b)}
        if o in CMP:
            op = CMP[o] if truth else NEG[CMP[o]]
            lc, rc = const_of(strip(ks[0])), const_of(strip(ks[1]))
            if rc is not None and lc is None:
                key = lvalue_key(ks[0])
            elif lc is not None and rc is None:
                key, rc, op = lvalue_key(ks[1]), lc, FLIP[op]
            else:
                return {}
            if not key:
                return {}
            if op == "<":
                return {key: rc - 1}
            if op in ("<=", "=="):
                return {key: rc}
    return {}


class Fn:
    """per-function facts: the constants each local is ever assigned (a local that is assigned anything else, modified
    in place or whose address is taken has no entry)"""

    def __init__(self, fd):
        asg = collections.defaultdict(list)
        bad = set()
        for n in fd.walk_preorder():
            k = n.kind
            ks = kids(n)
            if k == K.VAR_DECL and n.semantic_parent is not None and n.semantic_parent.kind == K.FUNCTION_DECL:
                init = [c for c in ks if c.kind != K.PARM_DECL]
                if init:
                    cv = const_of(strip(init[-1]))
                    (asg["v:" + n.spelling].append(cv) if cv is not None else bad.add("v:" + n.spelling))
            elif k == K.BINARY_OPERATOR and op_of(n) == "Assign" and len(ks) == 2:
                lk = lvalue_key(ks[0])
                if lk and lk.startswith("v:"):
                    cv = const_of(strip(ks[1]))
                    (asg[lk].append(cv) if cv is not None else bad.add(lk))
            elif k == K.COMPOUND_ASSIGNMENT_OPERATOR and ks:
                lk = lvalue_key(ks[0])
                if lk and lk.startswith("v:"):
                    bad.add(lk)
            elif k == K.UNARY_OPERATOR and ks:
                toks = [t.spelling for t in n.get_tokens()]
                lk = lvalue_key(ks[0])
                if lk and lk.startswith("v:") and toks and ("--" in (toks[0], toks[-1]) or "++" in (toks[0], toks[-1])
                                                            or toks[0] == "&"):
                    bad.add(lk)
        params = {c.spelling for c in fd.get_children() if c.kind == K.PARM_DECL}
        self.consts = {k: max(v) for k, v in asg.items() if k not in bad and v and k[2:] not in params}


def maxval(e, act, fn, depth=0):
    """an upper bound (inclusive) of the integer expression `e`, or None"""
    if e is None or depth > 12:
        return None
    e = strip(e)
    cv = const_of(e)
    if cv is not None:
        return cv
    k = e.kind
    if k == K.CSTYLE_CAST_EXPR:
        ks = kids(e)
        inner = maxval(ks[-1], act, fn, depth + 1) if ks else None
        tm = UTYPE_MAX.get(e.type.get_canonical().kind)
        known = [x for x in (inner, tm) if x is not None]
        return min(known) if known else None
    if k in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
        key = lvalue_key(e)
        v = [x for x in (act.get(key), fn.consts.get(key), UTYPE_MAX.get(e.type.get_canonical().kind)) if x is not None]
        return min(v) if v else None
    ks = kids(e)
    if k == K.CONDITIONAL_OPERATOR and len(ks) == 3:
        a = maxval(ks[1], merge(act, ubounds(ks[0], True)), fn, depth + 1)
        b = maxval(ks[2], merge(act, ubounds(ks[0], False)), fn, depth + 1)
        return max(a, b) if a is not None and b is not None else None
    if k == K.UNARY_OPERATOR and ks:
        return 1 if next((t.spelling for t in e.get_tokens()), "") == "!" else None
    if k == K.BINARY_OPERATOR and len(ks) == 2:
        o = op_of(e)
        if o in CMP or o in ("LAnd", "LOr"):
            return 1
        lc, rc = const_of(strip(ks[0])), const_of(strip(ks[1]))
        if o == "And":
            vals = [x for x in (lc, rc, maxval(ks[0], act, fn, depth + 1) if lc is None else None,
                                maxval(ks[1], act, fn, depth + 1) if rc is None else None) if x is not None and x >= 0]
            return min(vals) if vals else None
        if o == "Rem" and rc is not None and rc > 0:
            return rc - 1
        a, b = maxval(ks[0], act, fn, depth + 1), maxval(ks[1], act, fn, depth + 1)
        if o == "Add" and a is not None and b is not None:
            return a + b
        if o == "Sub" and a is not None and rc is not None:
            return a - rc
        if o == "Mul" and a is not None and b is not None and a >= 0 and b >= 0:
            return a * b
        if o == "Shr" and a is not None and rc is not None and 0 <= rc < 32 and a >= 0:
            return a >> rc
    return None


# ---------------------------------------------------------------------------------------------------------------------
# the array member of an access and why GCC knows its size

def record_name(rec, mref):
    """`Manager` for `typedef struct {...} Manager` (an anonymous record is named by the typedef of the object's type)"""
    s = rec.type.spelling
    if s and "unnamed" not in s and "anonymous" not in s:
        return re.sub(r"^(struct|union) ", "", s)
    for ch in kids(mref)[:1]:
        t = strip(ch)
        if t is not None:
            s = t.type.spelling.replace("const ", "").replace("*", "").strip()
            s = re.sub(r"^(struct|union) ", "", s)
            if s and "unnamed" not in s and "anonymous" not in s:
                return s
    first = next((c.spelling for c in rec.get_children() if c.kind == K.FIELD_DECL), "")
    return "anon{%s}" % first


def last_field(fd):
    fields = [c for c in fd.semantic_parent.get_children() if c.kind == K.FIELD_DECL]
    return bool(fields) and fields[-1] == fd


def why_not_flex(m):
    """why GCC bounds the array member reached by member reference `m` (None when it may be flexible): the reason and
    the chain of members"""
    cur = m
    chain = []
    while cur is not None and cur.kind == K.MEMBER_REF_EXPR:
        fd = cur.referenced
        if fd is None:
            return None, chain
        par = fd.semantic_parent
        chain.append(fd.spelling)
        if par is not None and par.kind == K.STRUCT_DECL and not last_field(fd):
            return ("nonlast" if cur is m else "nested"), chain
        ks = kids(cur)
        obj = strip(ks[0]) if ks else None
        if obj is None or obj.type.get_canonical().kind == TK.POINTER:
            return None, chain          # through a pointer: the type alone decides, and it ends the array
        cur = obj
    if cur is None:
        return None, chain
    if cur.kind == K.ARRAY_SUBSCRIPT_EXPR:
        ks = kids(cur)         # `p[k].arr[i]` through a pointer is not an array element for GCC (measured); `t->tbl[k].arr[i]` is
        b = strip(ks[0]) if ks else None
        return ("element", chain) if b is not None and b.type.get_canonical().kind in ARRAYS else (None, chain)
    if cur.kind == K.DECL_REF_EXPR and cur.referenced is not None and cur.referenced.kind == K.VAR_DECL:
        return "declared", chain
    return None, chain


def array_member(e):
    """-> (MEMBER_REF_EXPR cursor, dim) when `e` (a decayed member array) is an array member of dimension <= maxdim"""
    e = strip(e)
    if e is None or e.type.get_canonical().kind not in ARRAYS:
        return None
    t = e.type.get_canonical()
    dim = t.element_count if t.kind == TK.CONSTANTARRAY else 0
    if e.kind == K.DECL_REF_EXPR and t.kind == TK.CONSTANTARRAY and dim == 1:    # a pair of objects (`[2]`) is an ordinary array
        d = e.referenced           # a short array object (global, local, static): its own size bounds it
        return (e, dim) if d is not None and d.kind == K.VAR_DECL else None
    if e.kind != K.MEMBER_REF_EXPR or dim > maxdim() or e.referenced is None or e.referenced.kind != K.FIELD_DECL:
        return None
    return e, dim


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
        name = top.spelling
        out = res["rows"]

        def site(n, act, loops):
            ks = kids(n)
            if len(ks) != 2:
                return
            form = "[]"
            if n.kind == K.ARRAY_SUBSCRIPT_EXPR:
                am, idx = array_member(ks[0]), ks[1]
            elif n.kind == K.BINARY_OPERATOR and op_of(n) in ("Add", "Sub") and n.type.get_canonical().kind == TK.POINTER:
                form = "ptr+"
                am, idx = array_member(ks[0]), ks[1]
                if am is None and op_of(n) == "Add":
                    am, idx = array_member(ks[1]), ks[0]
            else:
                return
            if am is None:
                return
            m, dim = am
            if m.kind == K.DECL_REF_EXPR:
                reason, chain, rname, rf = "object", [m.spelling], "(object)", m.referenced.location.file
            else:
                reason, chain = why_not_flex(m)
                rec = m.referenced.semantic_parent
                rname = record_name(rec, m)
                rf = rec.location.file
            cv = const_of(strip(idx))
            res["sites"] += 1
            sl = n.location
            sfile = C.rel(sl.file.name) if sl.file else fp
            if sfile is None or not (sfile.startswith("src/") or sfile.startswith("include/")):
                sfile = fp
            row = dict(file=sfile, line=sl.line, fn=name, record=rname, member=m.spelling, dim=dim, reason=reason, form=form,
                       chain=".".join(reversed(chain)), idx=text(idx, 60), rfile=C.rel(rf.name) if rf else None)
            if cv is not None:
                if 0 <= cv < dim:
                    return
                row.update(cls="S-const", value=cv, loop=None, upto=cv)
            else:
                if reason is None:
                    return      # a final array reached through a pointer is the flexible-array idiom
                ik = lvalue_key(idx)
                row.update(cls="S-short", value=None, upto=maxval(idx, act, fn), loop=loops.get(ik) if ik else None)
            out.append(row)

        def walk(n, act, loops):  # noqa: C901
            k = n.kind
            if k in (K.ARRAY_SUBSCRIPT_EXPR, K.BINARY_OPERATOR):
                site(n, act, loops)
            ks = kids(n)
            if k in (K.IF_STMT, K.CONDITIONAL_OPERATOR) and ks:
                walk(ks[0], act, loops)
                if len(ks) > 1:
                    walk(ks[1], merge(act, ubounds(ks[0], True)), loops)
                for c in ks[2:]:
                    walk(c, merge(act, ubounds(ks[0], False)), loops)
            elif k in (K.WHILE_STMT, K.DO_STMT, K.FOR_STMT) and ks:
                if k == K.FOR_STMT:
                    head, bd = ks[:-1], ks[-1:]
                elif k == K.WHILE_STMT:
                    head, bd = ks[:1], ks[1:]
                else:
                    head, bd = ks[-1:], ks[:-1]
                inner, lp = act, dict(loops)
                for c in head:
                    cc = strip(c)
                    if cc.kind == K.BINARY_OPERATOR and (op_of(cc) in CMP or op_of(cc) in ("LAnd", "LOr")):
                        inner = merge(inner, ubounds(cc, True))
                        for sub in cc.walk_preorder():
                            if sub.kind == K.BINARY_OPERATOR and op_of(sub) in CMP:
                                for side in kids(sub):
                                    lk = lvalue_key(side)
                                    if lk and const_of(strip(side)) is None:
                                        lp[lk] = text(cc, 60)
                for c in head:
                    walk(c, act, loops)
                for c in bd:
                    walk(c, inner, lp)
            elif k == K.BINARY_OPERATOR and op_of(n) in ("LAnd", "LOr") and len(ks) == 2:
                walk(ks[0], act, loops)
                walk(ks[1], merge(act, ubounds(ks[0], op_of(n) == "LAnd")), loops)
            elif k == K.COMPOUND_STMT:
                cur = act
                for c in ks:
                    walk(c, cur, loops)
                    if c.kind == K.IF_STMT:
                        ik = kids(c)
                        if len(ik) >= 2 and exits(ik[1]):
                            cur = merge(cur, ubounds(ik[0], False))
                        elif len(ik) == 3 and exits(ik[2]):
                            cur = merge(cur, ubounds(ik[0], True))
            else:
                for c in ks:
                    walk(c, act, loops)

        walk(body, {}, {})
    return res


# ---------------------------------------------------------------------------------------------------------------------
# ranks, triage

def rank_of(r):
    """-> (rank, why)"""
    where = {"nonlast": "a member follows it in `%s`" % r["record"],
             "nested": "`%s` is not the last member of its struct (access path %s)" % (r["chain"].split(".")[-1], r["chain"]),
             "element": "the access goes through an element of an array of structs (the next element follows it)",
             "declared": "the base is a declared object, whose size bounds the array",
             "object": "an array object of that dimension: its size bounds it",
             None: "final member reached through a pointer (flexible-array idiom)"}[r["reason"]]
    if r["form"] == "ptr+":
        return "LOW", ("pointer arithmetic `%s` on the non-final array %s.%s[%d]: GCC derives no bound from `arr + i` (measured: the "
                       "loop is kept), only from subscripts; the access stays within the object only if the index does" % (
                           r["idx"], r["record"], r["member"], r["dim"]))
    if r["cls"] == "S-const":
        if r["reason"] is None:
            return "LOW", "constant index %d >= dim %d of the final array %s.%s (flexible idiom: valid through a pointer)" % (
                r["value"], r["dim"], r["record"], r["member"])
        return "MED", "constant index %d >= dim %d of %s.%s: %s; GCC takes it as undefined" % (
            r["value"], r["dim"], r["record"], r["member"], where)
    ub = r["upto"]
    if ub is not None and ub < r["dim"]:
        return "LOW", "index `%s` is bounded by %d < dim %d of %s.%s" % (r["idx"], ub, r["dim"], r["record"], r["member"])
    shape = ""
    if r["loop"]:
        shape = "; `%s` is a loop variable bounded by `%s` only: GCC runs the loop at most %d time(s)" % (
            r["idx"], r["loop"], max(r["dim"], 1))
    return ("HIGH" if r["dim"] <= 1 else "MED"), "index `%s` %s on %s.%s[%d]: %s%s" % (
        r["idx"], "reaches %d" % ub if ub is not None else "is not bounded", r["record"], r["member"], r["dim"], where, shape)


def load_triage(path):
    p = Path(path)
    if not p.exists():
        return []
    out = json.loads(p.read_text())
    for r in out:
        if not r.get("why") or r.get("rank") not in ("HIGH", "MED", "LOW"):
            raise SystemExit("shortarr_triage: every entry needs a `why` and the `rank` it was written for (a row that "
                             "comes back at a higher rank is a regression the entry must not hide): %r" % (r,))
    return out


# ---------------------------------------------------------------------------------------------------------------------
# --asm: does GCC cut a loop of the function?
# A lower loop count is only a lead: when a loop is vectorised, -faggressive-loop-optimizations bounds the trip count and the
# vector loop and its epilogue disappear while the scalar loop keeps every iteration (r410: game.c, 6 functions, none lost). A
# real cut shows in the `upper_bound` of -fdump-tree-cunrolli-details or in a missing scalar loop of the host asm.

BRANCH = re.compile(r"^\s+(?:b[a-z.]*|cbn?z|tbn?z)\s+.*?(\.L\d+)\s*$")   # gcc prints `bne`, not `b.ne`


def loops_of(asm):
    """{function: number of distinct backward-branch targets} of a gcc -S listing"""
    out, cur, labels = {}, None, set()
    for ln in asm.splitlines():
        m = re.match(r"\s+\.type\s+(\S+),\s*%function", ln)
        if m:
            cur, labels = m.group(1), set()
            out[cur] = set()
            continue
        if cur is None:
            continue
        if re.match(r"\s+\.size\s", ln):
            cur = None
            continue
        m = re.match(r"^(\.L\d+):", ln)
        if m:
            labels.add(m.group(1))
            continue
        m = BRANCH.match(ln)
        if m and m.group(1) in labels:
            out[cur].add(m.group(1))
    return {k: len(v) for k, v in out.items()}


def compile_s(src, extra, port, incdir):
    # the port's flags (portflags.json) but for -fno-aggressive-loop-optimizations: the base compile must not have it, `extra` adds it
    cmd = ["nice", "-n", "15", "/opt/devkitpro/devkitA64/bin/aarch64-none-elf-gcc"] + portflags.gcc_flags(
        "aarch64", "GFZE01", port=port, consumer="shortarr-asm") + ["-fno-ipa-icf"] + extra + [     # no folding: `b twin` holds no loop
        "-I", str(ROOT / "include"), "-I", str(incdir), "-S", str(ROOT / src), "-o", "-"]
    r = subprocess.run(cmd, capture_output=True, text=True)
    return r.stdout if r.returncode == 0 else None


def asm_check(job):
    src, port, incdir = job
    a = compile_s(src, [], Path(port), Path(incdir))
    b = compile_s(src, portflags.pick("-fno-aggressive-loop-optimizations"), Path(port), Path(incdir))
    if a is None or b is None:
        return src, None
    return src, (loops_of(a), loops_of(b), a == b)


def run_asm(rows):
    from multiprocessing.pool import ThreadPool
    live = Path(os.environ.get("SHORTARR_LIVE") or ROOT)
    port = Path(opt("--port") or os.environ.get("FZGX_PORT") or live / ".fzgx/portable/port").resolve()
    incdir = live / ".fzgx/portable/port_include/GFZE01"
    files = sorted({r["file"] for r in rows if "_regional" not in r["file"]})
    with ThreadPool(min(int(opt("--jobs", 4)), max(len(files), 1))) as pool:
        res = dict(pool.map(asm_check, [(f, str(port), str(incdir)) for f in files]))
    for r in rows:
        if "_regional" in r["file"]:
            r["asm"] = "not compiled (regional)"
        elif res.get(r["file"]) is None:
            r["asm"] = "compile failed"
        else:
            la, lb, same = res[r["file"]]
            if r["fn"] not in la:
                r["asm"] = "inlined? (not in the asm)"
            elif la[r["fn"]] < lb[r["fn"]]:
                r["asm"] = "loop-cut (%d loop(s) with the optimisation, %d without)" % (la[r["fn"]], lb[r["fn"]])
            elif same:
                r["asm"] = "same"
            elif la[r["fn"]] > lb[r["fn"]]:
                r["asm"] = "differs (%d loops with, %d without)" % (la[r["fn"]], lb[r["fn"]])
            else:
                r["asm"] = "differs, same loop count (%d): read the diff" % la[r["fn"]]
        r["msg"] += " | asm: " + r["asm"]


def main():
    valued = {"--only", "--jobs", "--json", "--md", "--rev", "--triage", "--port", "--maxdim"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    files = explicit if explicit else source_files([], data=True)
    results = list(scan(files, per_file, label="files", cache=True))
    errors = sum(r["errors"] for r in results)
    sites = sum(r["sites"] for r in results)
    rows = {}
    for r in (x for res in results for x in res["rows"]):
        rank, why = rank_of(r)
        key = "%s|%s|%s|%s.%s" % (r["cls"], r["file"], r["fn"], r["record"], r["member"])
        row = dict(r, rank=rank, msg=why, key=key, count=1)
        old = rows.get(key)
        if old is None:
            rows[key] = row
        else:
            old["count"] += 1
            if RANK[rank] < RANK[old["rank"]]:
                row["count"] = old["count"]
                rows[key] = row
    rows = list(rows.values())
    only = opt("--only")
    if only and not explicit:
        rows = [r for r in rows if only in r["file"] or only in r["fn"] or only in r["record"]]
    triage = [] if "--no-triage" in sys.argv else load_triage(opt("--triage", HERE / "shortarr_triage.json"))
    for r in rows:
        r["msg"] = re.sub(r"\((?:unnamed|anonymous) [a-z]+ at [^)]*\)", "(anonymous)", r["msg"])
        name = r["record"] + "." + r["member"]
        r["rank0"] = r["rank"]      # the rank before triage: --asm looks at every HIGH row, listed or not
        for t in triage:
            fns = t.get("fn", "*")
            mems = t.get("member", "*")
            if fnmatch.fnmatchcase(r["file"], t["file"]) \
                    and any(fnmatch.fnmatchcase(r["fn"], f) for f in (fns if isinstance(fns, list) else [fns])) \
                    and any(fnmatch.fnmatchcase(x, m) for m in (mems if isinstance(mems, list) else [mems])
                            for x in (name, r["member"])) \
                    and t.get("cls", r["cls"]) == r["cls"] and r["rank"] == t["rank"]:
                r["rank"] = "triaged"
                r["msg"] += " | triaged: " + t["why"]
                break
        r["sev"] = SEV[r["rank"]]
    rows.sort(key=lambda r: (RANK[r["rank"]], r["cls"], r["file"], r["line"]))
    if "--asm" in sys.argv:
        run_asm([r for r in rows if r["rank0"] in ("HIGH", "MED") and r["cls"] == "S-short"])
    counts = collections.Counter(r["rank"] for r in rows)
    shown = tuple(RANK) if "--all" in sys.argv else ("HIGH", "MED")
    for r in rows:
        if r["rank"] in shown:
            print("%-8s %-7s %s:%d %s: %s%s" % (r["rank"], r["cls"], r["file"], r["line"], r["fn"], r["msg"],
                                                " (x%d)" % r["count"] if r["count"] > 1 else ""))
    print(", ".join("%s %d" % (k, counts.get(k, 0)) for k in RANK))
    bycls = collections.Counter((r["cls"], r["rank"]) for r in rows)
    print("; ".join("%s: %s" % (c, " ".join("%s %d" % (k, bycls.get((c, k), 0)) for k in RANK)) for c in ("S-short", "S-const")))
    print("files %d, libclang error diagnostics %d, accesses to a short array member (dim <= %d) %d"
          % (len(files), errors, maxdim(), sites))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps({"counts": dict(counts), "errors": errors, "findings": rows},
                                                  indent=1, default=list) + "\n")
    if opt("--md"):
        md = ["# shortarr_audit (tools/portable/shortarr_audit.py)", ""]
        md += ["- %s: %d" % (k, counts.get(k, 0)) for k in RANK]
        for rk in ("HIGH", "MED", "LOW", "triaged"):
            md += ["", "## " + rk, "", "| file:line | function | class | what |", "|---|---|---|---|"]
            md += ["| %s:%d | %s | %s | %s |" % (r["file"], r["line"], r["fn"], r["cls"], r["msg"].replace("|", "\\|"))
                   for r in rows if r["rank"] == rk]
        Path(opt("--md")).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    main()
