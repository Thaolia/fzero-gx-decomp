#!/usr/bin/env python3
"""Read-only-data write audit: code that writes into a string literal or a `const` object.

Built from the port's M-115 (main_rel/_prolog.c fn_1_814 stored two language bytes over the string
literal "ja.gmo" through `(struct X *)((u8 *)"ja.gmo")`). MWCC places string literals, and on the
GameCube every object, in writable RAM, so retail code may write them. The port's GCC puts string
literals and `const` objects in .rodata, which the Switch maps read-only (emulators map it writable,
so only the console faults: data abort, write permission).

A write is an assignment, a compound assignment, `++`/`--`, or a destination argument of memcpy,
memmove, __memcpy, memset, __memset, strcpy, strncpy, strcat, strncat, sprintf, snprintf, vsprintf,
fn_80008BA8 (copy), fn_80008BEC (fill), fn_800791E8, fn_800794F0. A pointer passed to a function that
writes through that parameter (one call level: the callee's direct writes or known-writer calls
only) counts as a write at the call site. The target is resolved through casts, locals assigned from
it (initialiser and every assignment, flow-insensitive), `&"..."[k]`, `&obj.member`, `&a[i]`,
`p + k`, array decay, `->` and `.` member views and `*`.

Classes:
  R-literal   the target is a string literal (or a local/global pointer initialised from one)
  R-const     the target is an object defined `const` (any TU, any data unit), reached by name through any declaration: the definition may be
              const while the users' declaration (a header, an `extern`) is not. The port compiles
              `__declspec(x)` away (-D__declspec(x)=), so a section attribute places nothing there:
              only `const` selects .rodata
  R-castconst the target pointer's pointee was `const` and a cast removed it, and the origin is not
              a resolved object (a `const T *` parameter written through a cast: the caller decides)
Ranks: INFO an R-const object whose type holds pointers (GCC puts it in .data.rel.ro, which libnx's
switch.ld leaves writable; only pointer-free const objects and literals fault); HIGH direct write; MED through a callee's parameter (call site reported); LOW cast-stripped
origin unknown. The tool parses as the host (`__MWERKS__` undefined), like the other audits.

Known false-positive classes: a pointer variable assigned a literal on one path and a buffer on
another (flow-insensitive); a const object whose users only read it but whose name coincides with a
written object elsewhere (static objects are matched by file); R-castconst rows whose pointer only
ever points at writable data.

Validated: on `git show 1ec33e92~1:src/rel/main_rel/_prolog.c` it reports fn_1_814 (R-literal HIGH);
on HEAD it does not.

Usage (from the repository root):
    python3 tools/portable/rodata_audit.py [--only SUBSTR] [--jobs N] [--all] [--json OUT] [--md OUT]
        [FILE.c ...] [--file OLDCOPY.c=REL/PATH.c ...]
(`--file OLD.c=REL/PATH.c` scans OLD.c in place of REL/PATH.c: validation on a pre-fix text.
`--all` adds R-castconst rows.)
"""
import json
import sys
from collections import defaultdict
from pathlib import Path

if "--help" in sys.argv or "-h" in sys.argv:
    print(__doc__)
    sys.exit(0)

sys.path.insert(0, str(Path(__file__).resolve().parent))
import _clang as C  # noqa: E402
from _clang import K, ci, strip  # noqa: E402
from stack_audit import binop, unop  # noqa: E402

TK = ci.TypeKind
# name -> destination argument index
WRITERS = {"memcpy": 0, "memmove": 0, "__memcpy": 0, "memset": 0, "__memset": 0, "strcpy": 0,
           "strncpy": 0, "strcat": 0, "strncat": 0, "sprintf": 0, "snprintf": 0, "vsprintf": 0,
           "fn_80008BA8": 0, "fn_80008BEC": 0, "fn_800791E8": 0, "fn_800794F0": 0}
SUBST = {}
MAXDEPTH = 8


def lab(name):
    return SUBST.get(name) or C.rel(name) or name


def loc(c):
    f = c.location.file
    return (f.name if f else "", c.location.line, c.location.column)


def is_const_obj(t):
    """True for a const-qualified object type, arrays judged by their element."""
    while t.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY):
        t = t.element_type
    return t.is_const_qualified()


def has_ptr(t, depth=0):
    """True when the type holds a pointer (or function pointer) anywhere: such a const object needs a
    relocation, so GCC puts it in .data.rel.ro, which libnx does not remap read-only."""
    c = t.get_canonical()
    while c.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY):
        c = c.element_type.get_canonical()
    if c.kind == TK.POINTER:
        return True
    if c.kind == TK.RECORD and depth < 6:
        return any(has_ptr(f.type, depth + 1) for f in c.get_fields())
    return False


def storage(d):
    """Static storage duration of a VAR_DECL: global or `static` local."""
    p = d.semantic_parent
    if p is not None and p.kind == K.TRANSLATION_UNIT:
        return True
    return d.storage_class == ci.StorageClass.STATIC


class Fn:
    def __init__(self, fd, path):
        self.fd = fd
        self.path = path
        self.name = fd.spelling
        self.params = {loc(p): i for i, p in enumerate(fd.get_arguments())}
        self.assigns = defaultdict(list)
        self.events = []     # direct writes: dict(kind, roots, line, via)
        self.calls = []      # (callee, [roots per arg], line)

    def collect(self, c):
        kids = list(c.get_children())
        if c.kind == K.VAR_DECL and c.type.get_canonical().kind == TK.POINTER and kids:
            self.assigns[loc(c)].append(kids[-1])
        if c.kind == K.BINARY_OPERATOR and binop(c) == "=" and len(kids) == 2:
            lhs = strip(kids[0])
            if lhs is not None and lhs.kind == K.DECL_REF_EXPR and lhs.referenced is not None and \
                    lhs.referenced.type.get_canonical().kind == TK.POINTER:
                self.assigns[loc(lhs.referenced)].append(kids[1])
        for x in kids:
            self.collect(x)

    # ---- resolution -------------------------------------------------------------------------
    def lv(self, e, d=0):
        """Storage roots of lvalue e."""
        e = strip(e)
        out = []
        if e is None or d > MAXDEPTH:
            return out
        k = e.kind
        if k == K.STRING_LITERAL:
            return [("lit", e.spelling[:40])]
        if k == K.DECL_REF_EXPR:
            r = e.referenced
            if r is not None and r.kind == K.VAR_DECL and storage(r):
                return [("obj", r.spelling, "" if r.linkage == ci.LinkageKind.EXTERNAL else lab(r.location.file.name))]
            return out
        kids = list(e.get_children())
        if k == K.MEMBER_REF_EXPR and kids:
            if strip(kids[0]).type.get_canonical().kind == TK.POINTER:
                return self.ptr(kids[0], d + 1)
            return self.lv(kids[0], d + 1)
        if k == K.ARRAY_SUBSCRIPT_EXPR and kids:
            if strip(kids[0]).type.get_canonical().kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
                return self.lv(kids[0], d + 1)
            return self.ptr(kids[0], d + 1)
        if k == K.UNARY_OPERATOR and unop(e) == "*" and kids:
            return self.ptr(kids[0], d + 1)
        return out

    def ptr(self, e, d=0):
        """Roots of the object a pointer-valued expression points into."""
        e = strip(e)
        out = []
        if e is None or d > MAXDEPTH:
            return out
        k = e.kind
        kids = list(e.get_children())
        t = e.type.get_canonical()
        if k == K.STRING_LITERAL:
            return [("lit", e.spelling[:40])]
        if k == K.CSTYLE_CAST_EXPR and kids:
            inner = strip(kids[-1])
            out = list(self.ptr(inner, d + 1))
            ti = inner.type.get_canonical() if inner is not None else None
            if t.kind == TK.POINTER and ti is not None and ti.kind in (TK.POINTER, TK.CONSTANTARRAY) and not out:
                src = ti.get_pointee() if ti.kind == TK.POINTER else ti.element_type
                if src.get_canonical().is_const_qualified() and not t.get_pointee().is_const_qualified():
                    out.append(("cc", ti.spelling))
            return out
        if t.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY) and k in (
                K.DECL_REF_EXPR, K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
            return self.lv(e, d + 1)
        if k == K.DECL_REF_EXPR:
            r = e.referenced
            if r is None or r.kind not in (K.VAR_DECL, K.PARM_DECL) or t.kind != TK.POINTER:
                return out
            kk = loc(r)
            if r.kind == K.PARM_DECL and kk in self.params:
                out.append(("param", self.name, self.params[kk]))
            for a in self.assigns.get(kk, [])[:6]:
                for x in self.ptr(a, d + 1):
                    if x not in out:
                        out.append(x)
            if r.kind == K.VAR_DECL and storage(r) and not self.assigns.get(kk):
                init = [x for x in r.get_children() if x.kind not in (K.TYPE_REF, K.UNEXPOSED_ATTR)]
                for a in init[-1:]:
                    out += self.ptr(a, d + 1)
            return out
        if k == K.UNARY_OPERATOR and unop(e) == "&" and kids:
            return self.lv(kids[0], d + 1)
        if k == K.BINARY_OPERATOR and binop(e) in ("+", "-") and len(kids) == 2:
            for a in kids:
                if strip(a).type.get_canonical().kind in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
                    out += self.ptr(a, d + 1)
            return out
        if k == K.CONDITIONAL_OPERATOR:
            for x in kids[1:]:
                out += [s for s in self.ptr(x, d + 1) if s not in out]
            return out
        return out

    # ---- walk -------------------------------------------------------------------------------
    def walk(self, c):
        k = c.kind
        kids = list(c.get_children())
        if k == K.BINARY_OPERATOR and binop(c) == "=" or k == K.COMPOUND_ASSIGNMENT_OPERATOR:
            if len(kids) == 2:
                self.add("assign", self.lv(kids[0]), c)
        elif k == K.UNARY_OPERATOR and unop(c) in ("++", "--", "post++", "post--") and kids:
            self.add("incdec", self.lv(kids[0]), c)
        elif k == K.CALL_EXPR:
            args = list(c.get_arguments())
            name = c.spelling
            if name in WRITERS and len(args) > WRITERS[name]:
                self.add(name, self.ptr(args[WRITERS[name]]), c)
            roots = [self.ptr(a) if strip(a).type.get_canonical().kind in (
                TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY) else [] for a in args]
            if any(roots) and name not in WRITERS:
                self.calls.append((name, roots, c.location.line))
        for x in kids:
            self.walk(x)

    def add(self, kind, roots, c):
        if roots:
            self.events.append({"kind": kind, "roots": roots, "line": c.location.line})


def file_scan(tu, path):
    out = {"consts": [], "fns": [], "path": path}
    seen = set()
    for c in tu.cursor.walk_preorder():
        f = c.location.file
        if f is None or (C.rel(f.name) is None and f.name != path):
            continue
        if c.kind == K.VAR_DECL and c.storage_class != ci.StorageClass.EXTERN and storage(c) and is_const_obj(c.type):
            out["consts"].append({"name": c.spelling, "static": c.linkage != ci.LinkageKind.EXTERNAL, "ptr": has_ptr(c.type),
                                  "file": lab(f.name), "line": c.location.line})
        if c.kind == K.FUNCTION_DECL and c.is_definition():
            if loc(c) in seen:
                continue
            seen.add(loc(c))
            fn = Fn(c, path)
            body = [x for x in c.get_children() if x.kind == K.COMPOUND_STMT]
            for b in body:
                fn.collect(b)
                fn.walk(b)
            if fn.events or fn.calls:
                out["fns"].append({"name": fn.name, "file": lab(f.name), "path": f.name, "events": fn.events,
                                   "calls": fn.calls, "params": len(list(c.get_arguments()))})
    return out


def resolve(files):
    consts, fns = {}, {}
    for r in files:
        for c in r["consts"]:
            consts.setdefault((c["name"], c["file"] if c["static"] else ""), c)
        for f in r["fns"]:
            fns.setdefault((f["file"], f["name"], f["events"] and f["events"][0]["line"] or 0), f)
    pw = defaultdict(list)    # callee name -> [(param idx, event)]
    for f in fns.values():
        for ev in f["events"]:
            for r in ev["roots"]:
                if r[0] == "param":
                    pw[f["name"]].append((r[2], f["file"], ev))
    res = []
    seen = set()

    def judge(f, ev_kind, line, roots, via):
        for r in roots:
            if r[0] == "lit":
                cls, rank, what = "R-literal", "HIGH", r[1]
            elif r[0] == "obj":
                c = consts.get((r[1], r[2]))
                if c is None:
                    continue
                cls, rank, what = "R-const", "HIGH", f"{r[1]} (const at {c['file']}:{c['line']})"
                if c["ptr"]:
                    rank, what = "INFO", what + " [holds pointers: .data.rel.ro, writable on the console]"
            elif r[0] == "cc":
                cls, rank, what = "R-castconst", "LOW", r[1]
            else:
                continue
            if via:
                rank = "MED" if rank == "HIGH" else rank
            sid = (cls, f["file"], f["name"], line, what, via)
            if sid in seen:
                continue
            seen.add(sid)
            res.append({"class": cls, "rank": rank, "fn": f["name"], "file": f["file"], "line": line,
                        "kind": ev_kind, "target": what, "via": via})

    for f in fns.values():
        for ev in f["events"]:
            judge(f, ev["kind"], ev["line"], ev["roots"], "")
        for callee, roots, line in f["calls"]:
            for idx, pfile, ev in pw.get(callee, []):
                if idx < len(roots):
                    judge(f, "call", line, roots[idx], f"{callee} writes its parameter {idx} ({pfile}:{ev['line']})")
    order = {"HIGH": 0, "MED": 1, "LOW": 2, "INFO": 3}
    res.sort(key=lambda r: (order[r["rank"]], r["class"], r["file"], r["line"]))
    return res


def main():
    argv = sys.argv[1:]

    def opts(name):
        return [argv[i + 1] for i, a in enumerate(argv) if a == name]

    pos = [a for a in argv if a.endswith(".c") and not a.startswith("--")
           and argv[argv.index(a) - 1] not in ("--file", "--only", "--json", "--md", "--jobs")]
    files = [str(C.ROOT / f) for f in C.source_files([], data=True)]
    for spec in opts("--file"):
        old, relname = spec.split("=", 1)
        target = str((C.ROOT / relname).resolve())
        files = [f for f in files if str(Path(f).resolve()) != target]
        files.append(str(Path(old).resolve()))
        SUBST[str(Path(old).resolve())] = relname
    results = list(C.scan(files, file_scan, label="files", cache=True, salt=sorted(SUBST.items())))
    res = resolve(results)
    only = opts("--only")[0] if opts("--only") else None
    if only:
        res = [r for r in res if only in r["file"] or only in r["fn"] or only in r["target"]]
    if pos:
        res = [r for r in res if any(r["file"].endswith(p) or p.endswith(r["file"]) for p in pos)]
    if "--all" not in argv:
        res = [r for r in res if r["class"] != "R-castconst"]
    for r in res:
        print(f"[{r['rank']}] {r['class']} {r['file']}:{r['line']} {r['fn']}: {r['kind']} -> {r['target']}"
              + (f"  (via {r['via']})" if r["via"] else ""))
    cnt = defaultdict(int)
    for r in res:
        cnt[(r["class"], r["rank"])] += 1
    print(f"{len(res)} finding(s): " + ", ".join(f"{k[0]} {k[1]} {v}" for k, v in sorted(cnt.items())))
    if opts("--json"):
        Path(opts("--json")[0]).write_text(json.dumps(res, indent=1))
    if opts("--md"):
        md = ["# Read-only data write audit", ""]
        for r in res:
            md.append(f"- **{r['rank']} {r['class']}** `{r['file']}:{r['line']}` {r['fn']} {r['kind']} -> {r['target']}"
                      + (f" (via {r['via']})" if r["via"] else ""))
        Path(opts("--md")[0]).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    main()
