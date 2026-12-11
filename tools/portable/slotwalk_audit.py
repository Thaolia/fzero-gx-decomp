#!/usr/bin/env python3
"""A record walked as an array of pointer-wide slots, whose host layout does not tile the slots (the M-147 class, r740).

M-147 (console, story mission 4): `fn_1_7ACDC` (screen_effect_b.c) filled a local `LoadArgs {sptr a; uptr b; uptr c; u32 d;}` with
`{0, 0, 0, 0}` as the terminator of a table and handed `&args` to `fn_1_1384C(void *)`, whose definition (stcoli.c) takes
`Fn1_1384C_List **` and walks it with `for (tab = list; tab[0] != 0; tab++)`. On PowerPC the four members are four 4-byte slots; on
LP64 the walk reads 8-byte slots, so the fourth one is `d` (4 bytes) plus 4 bytes of structure padding, which `= {0, 0, 0, 0}` does not
write: stack garbage (`0x2`, `0x4`), a pointer `0x200000000`, a data abort. Why nothing saw it:
  the caller declares `extern void fn_1_1384C(void *)`: no audit that reads a call site sees a pointer-to-pointer parameter;
  lp64_audit P-*, protomatch   compare declarations and widths of scalars, not the layout of the record behind a `void *`;
  ptrwalk_audit   starts from a pointer ARRAY (an allocation, a `void **` member): a record is not one;
  rawoff / rawgaps / padview / viewshift   compare views of one object at constant offsets: here nothing is read at a constant offset;
  evalorder / localinit / initview   do not know that the padding of a local is read.
A `typedef char T_has_no_padding[(sizeof(T) == N * sizeof(uptr)) ? 1 : -1]` next to the record (the fix of r700) closes the class for one
record and nobody looks for the others.

What this audit does (libclang, aarch64 host parse, `__MWERKS__` branches not parsed: a host fix that keeps the original text for
MWCC makes the row disappear, as in the other parsing audits):
  1. a FUNCTION DEFINITION is a slot walker for a parameter `p` when `p`, or a local derived from it by assignment / cast / `+ k`, is
     indexed (`tab[k]`), stepped (`tab++`, `tab += n`) with an element that is a pointer or an 8-byte integer (`uptr`, `u64`, `long`);
     a parameter passed on to a function that walks it is a walker too (the walk of fn_1_1384C is in a static inline helper);
  2. a CALL that hands `&V` (or `(T)&V`) of a RECORD variable `V` to a walked parameter, by name, whatever the caller declared
     (`void *`, an unprototyped `extern`), is the finding, and so is a local `E **t = (E **)&V;` walked in the same function (`direct`);
  3. the host layout of the record is cut in 8-byte slots (clang's offsets): a slot that is not exactly one pointer-wide leaf
     (a 4-byte member, a float pair, padding, a narrower array) is a MISMATCH and is named in the row. A record whose leaves tile
     the slots (every member a pointer, `uptr`, 8-byte integer, in 8-byte steps: `LoadArgs` since r700) is not reported.
Ranks: proved = the variable is an automatic of the caller, the mismatch has padding bytes or a narrow member, and nothing writes the whole
slot (an initialiser list or no initialiser: the bytes come from the stack); likely = a static or global record, a record handed through
a member or a parameter, or a mismatch made of whole members that are not pointers (the walk reads two floats as a pointer);
weak = the parameter is only INDEXED (`tbl[state](...)`: the reach of the index is unknown, the slots past it may never be read; a walk with
a step (`tab++`, `tab += n`) that reads the cursor runs to a terminator and is `proved` / `likely`); with --all;
triaged = a row of tools/portable/slotwalk_triage.json ([{file, fn?, callee?, record?, why}], `why` mandatory).
Not seen: a terminator walk written with an index (`for (i = 0; tab[i] != 0; i++)`: indexed only, so `weak`), a walker reached through a function pointer or a table of callbacks, an array of records walked with a stride of 8, a record
copied into a pointer array by `memcpy`, a walk written as `*(void **)((u8 *)p + off)` (ptrwalk_audit's A forms), a walker whose
parameter is an integer address. The join is by function NAME across files (two static helpers of one name, or the PAL/JP fragments,
share their facts).

  python3 tools/portable/slotwalk_audit.py [FILE.c ...] [--only SUBSTR (rows of the matching files; the scan is the whole tree)] [--jobs N] [--rev REV] [--all] [--check] [--json OUT]
        [--triage F | --no-triage] [--no-scan-cache]
  --all     also the triaged rows and the walkers with no caller that hands a record
  --check   exit status 1 when an untriaged proved/likely row is shown (default 0: the rows are a report)
  --rev REV audits the tree of a git revision (a scratch copy, a private scan cache; rawgaps_audit's wrapper)
Validated: on the tree before the M-147 fix (`--rev c0e41335~1`) it reports `fn_1_7ACDC` once (screen_effect_b.c: the call
`fn_1_1384C(&args)`, slot 3 = `d` and 4 bytes of padding; the walker is `fn_1_1384C_find`, two calls down); on HEAD it reports no open row
(34 walked parameters, 1 row closed in the triage file, 7 `weak` rows: an index, not a walk to a terminator).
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
if __name__ == "__main__" and ("-h" in sys.argv[1:] or "--help" in sys.argv[1:]):
    print(__doc__)
    sys.exit(0)
sys.path.insert(0, str(HERE))


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


def _rev_reexec():
    """--rev REV: extract the revision and run this script again with the copy as the current directory."""
    rev = opt("--rev")
    if not rev or os.environ.get("SLOTWALK_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="slotwalk_rev_")).resolve()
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
    env = dict(os.environ, SLOTWALK_REV_CHILD="1", FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args:
        args += ["--triage", str(HERE / "slotwalk_triage.json")]
    try:
        r = subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)      # the scratch copy of the revision (~50 MB) goes with the run
    sys.exit(r.returncode)


if __name__ == "__main__":
    _rev_reexec()

import _clang as C  # noqa: E402
import _only  # noqa: E402
from _clang import K, ci  # noqa: E402

TK = ci.TypeKind
sys.setrecursionlimit(20000)

TRIAGE = HERE / "slotwalk_triage.json"
INT8 = {TK.ULONG, TK.LONG, TK.ULONGLONG, TK.LONGLONG}
SKIP_DECL = {K.STRUCT_DECL, K.UNION_DECL, K.ENUM_DECL, K.TYPEDEF_DECL, K.FIELD_DECL}
LEAF_CAP = 512


def canon(t):
    return t.get_canonical()


def ptrish8(t):
    """A type that fills one 8-byte slot as an address: a pointer, an 8-byte integer."""
    t = canon(t)
    return t.kind == TK.POINTER or (t.kind in INT8 and t.get_size() == 8)


def strip(c):
    """Parentheses, implicit and explicit casts down to the meaningful operand."""
    while c is not None and c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
        kids = list(c.get_children())
        if not kids:
            break
        c = kids[-1] if c.kind == K.CSTYLE_CAST_EXPR else kids[0]
        if c.kind == K.TYPE_REF:
            return None
    return c


def unary_op(c):
    """The spelling of the operator of a UNARY_OPERATOR cursor (libclang has no accessor): its first or last token."""
    toks = [t.spelling for t in c.get_tokens()]
    for t in (toks[:1] + toks[-1:]):
        if t in ("++", "--", "&", "*", "-", "!", "~"):
            return t
    return None


def binop(c):
    try:
        return {"Assign": "=", "Add": "+", "Sub": "-", "NE": "!=", "EQ": "==", "AddAssign": "+=", "SubAssign": "-="}.get(
            c.binary_operator.name, c.binary_operator.name)
    except Exception:
        return None


def refs(c, out=None):
    """Names of the variables a subtree reads (DECL_REF_EXPR of a variable or parameter)."""
    out = set() if out is None else out
    if c.kind == K.DECL_REF_EXPR:
        r = c.referenced
        if r is not None and r.kind in (K.VAR_DECL, K.PARM_DECL):
            out.add(c.spelling)
        return out
    if c.kind == K.CALL_EXPR:
        for a in list(c.get_children())[1:]:
            refs(a, out)
        return out
    for k in c.get_children():
        refs(k, out)
    return out


def leaves(t, base, out, path=""):
    """(offset, size, ptrish, name) leaves of a canonical type; arrays of at most LEAF_CAP leaves are expanded."""
    t = canon(t)
    if t.kind == TK.RECORD:
        for f in t.get_fields():
            ft = canon(f.type)
            off = base + f.get_field_offsetof() // 8
            if f.is_bitfield():
                out.append((off, max(1, ft.get_size()), False, path + f.spelling))
            else:
                leaves(ft, off, out, path + f.spelling + ".")
    elif t.kind == TK.CONSTANTARRAY:
        et = canon(t.element_type)
        n = t.element_count
        if n * max(1, len(list(et.get_fields())) if et.kind == TK.RECORD else 1) > LEAF_CAP:
            out.append((base, t.get_size(), False, path.rstrip(".") + "[]"))
            return
        for i in range(n):
            leaves(et, base + i * et.get_size(), out, "%s[%d]." % (path.rstrip("."), i) if path else "[%d]." % i)
    else:
        out.append((base, t.get_size(), ptrish8(t), path.rstrip(".")))


def mismatch(rt):
    """The slots of 8 bytes of a record type that are not one pointer-wide leaf: [(slot, description)]. Empty: the slots tile."""
    out = []
    leaves(rt, 0, out)
    size = canon(rt).get_size()
    bad = []
    for k in range((size + 7) // 8):
        lo, hi = 8 * k, 8 * k + 8
        inside = [l for l in out if l[0] < hi and l[0] + l[1] > lo]
        if len(inside) == 1 and inside[0][0] == lo and inside[0][1] == 8 and inside[0][2]:
            continue
        cov = sorted((max(l[0], lo), min(l[0] + l[1], hi)) for l in inside)
        pad, at = 0, lo
        for a, b in cov:
            pad += max(0, a - at)
            at = max(at, b)
        pad += max(0, min(hi, size) - at) + max(0, hi - max(size, at)) * 0
        what = " + ".join("`%s` (%d)" % (l[3] or "?", l[1]) for l in inside) or "nothing"
        bad.append((k, "slot %d (+0x%X): %s%s" % (k, lo, what, " + %d padding byte(s)" % pad if pad else ""), pad > 0))
    return bad


def var_info(ref):
    """(storage, init) of a VAR_DECL cursor: local / static-local / global, none / list / expr."""
    local = ref.semantic_parent is not None and ref.semantic_parent.kind in (K.FUNCTION_DECL, K.COMPOUND_STMT)
    sc = ref.storage_class.name if ref.storage_class else "NONE"
    storage = ("static-local" if sc == "STATIC" else "local") if local else "global"
    kinds = [k.kind for k in ref.get_children() if k.kind not in (K.TYPE_REF, K.PARM_DECL, K.UNEXPOSED_ATTR)]
    return storage, ("list" if K.INIT_LIST_EXPR in kinds else "expr" if kinds else "none")


def record_of_addr(e):
    """For `&V` (casts and parentheses stripped) with V a variable of RECORD type: (V cursor, name), else None."""
    e = strip(e)
    if e is None or e.kind != K.UNARY_OPERATOR or canon(e.type).kind != TK.POINTER:
        return None
    kids = list(e.get_children())
    if not kids:
        return None
    v = strip(kids[0])
    if v is None or v.kind != K.DECL_REF_EXPR:
        return None
    r = v.referenced
    if r is None or r.kind not in (K.VAR_DECL, K.PARM_DECL) or canon(r.type).kind != TK.RECORD:
        return None
    return (r, v.spelling) if unary_op(e) == "&" else None


def derive_from(rhs, derived, recvars=None):
    """The roots a pointer expression carries: a derived variable, `&V` of a record variable, `p + k` / `p - k`, through casts and
    parentheses. Nothing else (`p->next`, a call result, `a[i]`): that is another object."""
    e = strip(rhs)
    if e is None:
        return set()
    if e.kind == K.DECL_REF_EXPR:
        return set(derived.get(e.spelling, ()))
    if e.kind == K.BINARY_OPERATOR and binop(e) in ("+", "-"):
        kids = list(e.get_children())
        # `&V + k` points INTO the record (a member): not its first slot
        return {r for r in derive_from(kids[0], derived) if r[0] == "p"} if kids and canon(e.type).kind == TK.POINTER else set()
    if e.kind == K.UNARY_OPERATOR and canon(e.type).kind == TK.POINTER:
        ra = record_of_addr(e)
        if ra is not None:
            return {("v", ra[1])}
    return set()


def analyse_function(fd, rel, facts):
    """Facts of one function definition: its walked parameters, forwarded parameters, record addresses handed to calls."""
    name = fd.spelling
    params = {}
    for i, a in enumerate(fd.get_arguments()):
        if canon(a.type).kind == TK.POINTER:
            params[a.spelling] = ("p", i)
    derived = {n: {r} for n, r in params.items()}      # variable name -> roots (("p", i) or ("v", name))
    recvars = {}                                         # record variables whose address is taken: name -> cursor
    body = next((k for k in fd.get_children() if k.kind == K.COMPOUND_STMT), None)
    if body is None:
        return
    assigns, nodes, par = [], [], {}

    def collect(c, parent):
        nodes.append(c)
        par[c.hash] = parent
        for k in c.get_children():
            collect(k, c)

    collect(body, None)

    def is_lhs(c):
        """c is the left side of a plain assignment (a store: the walk does not READ the slot)."""
        p = par.get(c.hash)
        while p is not None and p.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
            c, p = p, par.get(p.hash)
        if p is None or p.kind != K.BINARY_OPERATOR or binop(p) != "=":
            return False
        kids = list(p.get_children())
        return bool(kids) and kids[0].hash == c.hash
    for c in nodes:
        if c.kind == K.VAR_DECL:
            init = [k for k in c.get_children() if k.kind not in (K.TYPE_REF, K.INIT_LIST_EXPR)]
            if init and canon(c.type).kind in (TK.POINTER,):
                assigns.append((c.spelling, init[-1]))
        elif c.kind == K.BINARY_OPERATOR and binop(c) == "=":
            kids = list(c.get_children())
            lhs = strip(kids[0]) if kids else None
            if lhs is not None and lhs.kind == K.DECL_REF_EXPR:
                assigns.append((lhs.spelling, kids[1]))
        if c.kind == K.UNARY_OPERATOR:
            ra = record_of_addr(c)
            if ra is not None:
                recvars[ra[1]] = ra[0]
    changed = True
    while changed:
        changed = False
        for lhs, rhs in assigns:
            src = derive_from(rhs, derived)
            if src and not src <= derived.get(lhs, set()):
                derived.setdefault(lhs, set()).update(src)
                changed = True
    walks, fwds, reads = defaultdict(list), defaultdict(set), set()
    for c in nodes:
        k = c.kind
        if k == K.ARRAY_SUBSCRIPT_EXPR:
            kids = list(c.get_children())
            roots = derive_from(kids[0], derived) if kids else set()
            bt = canon(kids[0].type) if kids else None
            if roots and ptrish8(c.type) and bt is not None and bt.kind == TK.POINTER and ptrish8(bt.get_pointee()) and not is_lhs(c):
                for r in roots:
                    walks[r].append(("index", "index of %s" % canon(c.type).spelling))
                    reads.add(r)
        elif k == K.UNARY_OPERATOR:
            kids = list(c.get_children())
            op = strip(kids[0]) if kids else None
            if op is not None and op.kind == K.DECL_REF_EXPR and canon(op.type).kind == TK.POINTER \
                    and ptrish8(canon(op.type).get_pointee()) and op.spelling in derived:
                o = unary_op(c)
                if o in ("++", "--"):
                    for r in derived.get(op.spelling, set()):
                        walks[r].append(("step", "step of %s" % canon(op.type).spelling))
                elif o == "*" and not is_lhs(c):
                    for r in derived.get(op.spelling, set()):
                        reads.add(r)
        elif k == K.COMPOUND_ASSIGNMENT_OPERATOR:
            kids = list(c.get_children())
            op = strip(kids[0]) if kids else None
            if op is not None and op.kind == K.DECL_REF_EXPR and canon(op.type).kind == TK.POINTER \
                    and ptrish8(canon(op.type).get_pointee()):
                for r in derived.get(op.spelling, set()):
                    walks[r].append(("step", "step of %s" % canon(op.type).spelling))
        elif k == K.CALL_EXPR:
            kids = list(c.get_children())
            callee = kids[0].spelling if kids else ""
            if kids and kids[0].kind in (K.UNEXPOSED_EXPR, K.DECL_REF_EXPR):
                ce = strip(kids[0])
                callee = ce.spelling if ce is not None and ce.kind == K.DECL_REF_EXPR else callee
            if not callee:
                continue
            for j, a in enumerate(kids[1:]):
                for r in derive_from(a, derived):
                    if r[0] == "p":
                        fwds[r].add((callee, j))
                ra = record_of_addr(a)
                if ra is not None and not callee.startswith("__builtin"):
                    r, vname = ra
                    storage, init = var_info(r)
                    facts["calls"].append(dict(file=rel, line=c.location.line, fn=name, callee=callee, arg=j, var=vname, storage=storage,
                                               init=init, record=canon(r.type).spelling.replace("struct ", "").replace("union ", ""),
                                               rtype=r.type, param=r.kind == K.PARM_DECL))
    for r in list(walks):
        if r not in reads:      # stepped but never read (a clearing loop, `*p++ = 0`): the slots are not interpreted
            del walks[r]
    fdef = dict(file=rel, line=fd.location.line, params={}, direct=[])
    for r, ws in walks.items():
        if r[0] == "p":
            fdef["params"].setdefault(r[1], {"walk": [], "fwd": []})["walk"] = sorted(set(ws))
        else:
            rv = recvars.get(r[1])
            if rv is not None and canon(rv.type).kind == TK.RECORD:
                storage, init = var_info(rv)
                fdef["direct"].append(dict(var=r[1], storage=storage, init=init, why=sorted(set(ws)), line=fd.location.line,
                                           record=canon(rv.type).spelling.replace("struct ", "").replace("union ", ""), rtype=rv.type))
    for r, fs in fwds.items():
        if r[0] == "p":
            fdef["params"].setdefault(r[1], {"walk": [], "fwd": []})["fwd"] = sorted(fs)
    if fdef["params"] or fdef["direct"]:
        facts["defs"].setdefault(name, []).append(fdef)


def file_scan(tu, path):
    """One file: its slot-walking function definitions and every record address handed to a call. Plain data only (cacheable)."""
    facts = {"defs": {}, "calls": []}
    me = C.rel(path)
    if me is None:
        return facts

    def top(c):
        for k in c.get_children():
            loc = k.location
            if loc.file is None or C.rel(loc.file.name) is None:
                continue
            if k.kind == K.FUNCTION_DECL and k.is_definition():
                r = C.rel(loc.file.name)
                if r.startswith("build/"):
                    continue
                analyse_function(k, r, facts)
    top(tu.cursor)
    # layouts of every record seen, as plain data (the cursor types do not pickle)
    cache = {}
    for item in facts["calls"] + [d for dl in facts["defs"].values() for f in dl for d in f["direct"]]:
        t = item.pop("rtype")
        key = item["record"]
        if key not in cache:
            cache[key] = [(k, d, p) for k, d, p in mismatch(t)]
        item["mismatch"] = cache[key]
        item["size"] = canon(t).get_size()
    return facts


def load_triage(path):
    if not path or not Path(path).exists():
        return []
    out = json.loads(Path(path).read_text())
    for e in out:
        if not e.get("why"):
            sys.exit(f"{path}: an entry without `why`: {e}")
    return out


def judge(storage, init, mm, param=False, kind="step"):
    if kind != "step":
        return "weak"           # an indexed table: the reach of the index is unknown, the slots past it may never be read
    pad = any(p for _, _, p in mm)
    if storage == "local" and not param and (pad or init in ("list", "none")):
        return "proved"
    return "likely"


def main():
    argv = sys.argv[1:]
    pos = [a for a in argv if a.endswith(".c") and not a.startswith("--")
           and argv[argv.index(a) - 1] not in ("--only", "--json", "--jobs", "--triage")]
    only = _only.value(argv)      # the report only: a walker and the record handed to it are often in different files (r790)
    files = [str(C.ROOT / f) for f in C.source_files(_only.read_all(argv))]
    if pos:
        known = [f for f in files if any(f.endswith(p) for p in pos)]
        files = known + [str((C.ROOT / p).resolve()) for p in pos if not any(f.endswith(p) for f in known)]
    results = list(C.scan(files, file_scan, label="files", cache=True))
    defs, calls, directs = defaultdict(list), [], []
    for r in results:
        for n, dl in r["defs"].items():
            defs[n].extend(dl)
        calls.extend(r["calls"])
    # walked[(fn, i)] = [(kind, text)]; closure over the forwards (a static helper walks, its caller passes the parameter on)
    def kind_of(ev):
        return "step" if any(k == "step" for k, _ in ev) else "index"

    walked = {}
    for n, dl in defs.items():
        for d in dl:
            for i, p in d["params"].items():
                if p["walk"]:
                    walked.setdefault((n, int(i)), [tuple(w) for w in p["walk"]])
    changed = True
    while changed:
        changed = False
        for n, dl in defs.items():
            for d in dl:
                for i, p in d["params"].items():
                    best = walked.get((n, int(i)))
                    for g, j in p["fwd"]:
                        ev = walked.get((g, j))
                        if ev and (best is None or (kind_of(best) == "index" and kind_of(ev) == "step" and best[0][1].startswith("passed"))):
                            best = [(kind_of(ev), "passed to %s arg %d: %s" % (g, j, ev[0][1]))]
                            walked[(n, int(i))] = best
                            changed = True
    rows = []
    for c in calls:
        ev = walked.get((c["callee"], c["arg"]))
        if not ev or not c["mismatch"]:
            continue
        rows.append(dict(check="call", file=c["file"], line=c["line"], fn=c["fn"], callee=c["callee"], arg=c["arg"], record=c["record"],
                         var=c["var"], storage=c["storage"], init=c["init"], mismatch=[m[1] for m in c["mismatch"]],
                         evidence=ev[0][1], rank=judge(c["storage"], c["init"], c["mismatch"], c["param"], kind_of(ev))))
    for n, dl in defs.items():
        for d in dl:
            for dr in d["direct"]:
                if dr["mismatch"] and dr["why"]:
                    rows.append(dict(check="direct", file=d["file"], line=dr["line"], fn=n, callee="", arg=-1, record=dr["record"],
                                     var=dr["var"], storage=dr["storage"], init=dr["init"], mismatch=[m[1] for m in dr["mismatch"]],
                                     evidence=dr["why"][0][1], rank=judge(dr["storage"], dr["init"], dr["mismatch"], False, kind_of(dr["why"]))))
    triage = [] if "--no-triage" in argv else load_triage(opt("--triage", str(TRIAGE)))
    seen, out = set(), []
    for r in sorted(rows, key=lambda r: (r["file"], r["fn"], r["callee"], r["var"], r["line"])):
        key = (r["check"], r["file"], r["fn"], r["callee"], r["arg"], r["record"], r["var"])
        if key in seen:
            continue
        seen.add(key)
        r["why"] = next((e["why"] for e in triage if e["file"] == r["file"] and e.get("fn", r["fn"]) == r["fn"]
                         and e.get("callee", r["callee"]) == r["callee"] and e.get("record", r["record"]) == r["record"]), None)
        if r["why"]:
            r["rank"] = "triaged"
        out.append(r)
    if only:
        out = [r for r in out if only in r["file"]]
    show = [r for r in out if r["rank"] in ("proved", "likely") or "--all" in argv]
    for r in sorted(show, key=lambda r: ({"proved": 0, "likely": 1, "weak": 2, "triaged": 3}[r["rank"]], r["file"], r["line"])):
        tgt = ("-> %s arg %d" % (r["callee"], r["arg"])) if r["check"] == "call" else "walked in place"
        print("[%s] S-slot %s:%d %s: %s `%s` (%s, init %s) %s %s" % (r["rank"].upper(), r["file"], r["line"], r["fn"], r["record"], r["var"],
                                                                   r["storage"], r["init"], tgt, "; ".join(r["mismatch"])))
        print("    walker: %s%s" % (r["evidence"], "\n    why: " + r["why"] if r["why"] else ""))
    if "--all" in argv:
        for (n, i), ev in sorted(walked.items()):
            print("walker %s arg %d: %s %s" % (n, i, kind_of(ev), ev[0][1]))
    nopen = sum(1 for r in out if r["rank"] in ("proved", "likely"))
    print("%d row(s): %d proved, %d likely, %d weak, %d triaged; %d slot-walked parameter(s) in %d function(s)" % (
        len(out), sum(1 for r in out if r["rank"] == "proved"), sum(1 for r in out if r["rank"] == "likely"),
        sum(1 for r in out if r["rank"] == "weak"), sum(1 for r in out if r["rank"] == "triaged"), len(walked), len({n for n, _ in walked})))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(out, indent=1))
    return 1 if "--check" in argv and nopen else 0


if __name__ == "__main__":
    sys.exit(main())
