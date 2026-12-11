#!/usr/bin/env python3
"""Stack-object overflow audit: a callee reaches past the local whose address it was given.

Built from the port's M-103 class (live_camera.c fn_1_EE44 gave fn_8006F4E0 an s16 local; the callee
writes three s16 angles) and the r115/r120 stack-write fixes (Vec3 results into 1-8 byte locals,
quaternions into 12-byte locals, a 64-byte result into a smaller view). On LP64 the PowerPC frame
padding that absorbed these writes is gone, so they smash the host stack.

For every call argument that is `&local`, an array local, `&local.member`, `&local[i]` or a cast of
one of those, the tool computes the bytes from that address to the end of the local object (LP64
sizes) and the bytes the callee touches through the matching parameter. The callee extent comes
from its definition (`p->m`, `*p`, `p[i]`, `*(T *)((u8 *)p + c)`, memcpy/memset with a constant
size, local pointers initialised from the parameter, pass-through to further callees followed
transitively), else from the declared prototype pointee. Accesses through a cast of `&local`
inside the function itself (`*(Quat *)&v`) are checked the same way.

Classes: S-write (a definition writes past the local), S-read (a definition only reads past it),
S-proto (no definition: the non-const prototype pointee is larger than the local), S-cast (the
function itself accesses past the local through a pointer cast).

Validated on the pre-fix texts of 7e955c43 (live_camera, background, bg_san_d, effect, mdlload) and
a1646b47 (coli_b, mwsfdset): every reference bug is reported there and none on HEAD.

Known false-positive classes: non-constant indices are counted from element 0 (never over-report,
but a constant `p[i]` bound is an upper bound when guarded by a branch); a callee that only
touches the wider part under a flag; `Mtx`-like array parameters (decayed pointee is one row);
a callee whose extent depends on a mode or length argument (fdlibm `prec`, a size-bounded
mbtowc); a prototype pointee that is larger than what the callee really writes (S-proto is the weakest
class, check the callee's source).

Usage (from the repository root):
    python3 tools/portable/stack_audit.py [--only SUBSTR] [--jobs N] [--json OUT] [--md OUT] [FILE.c ...] [TREE.c=OLDCOPY.c ...]
(TREE.c=OLDCOPY.c scans OLDCOPY.c in place of TREE.c: validation on a pre-fix text). `--only SUBSTR` and the FILE.c arguments narrow the rows to
those files; the scan is the whole tree (r790: the extent a callee reaches is read from its definition, which is in another file).
"""
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import _only  # noqa: E402
from _clang import K, ci, rel, scan, source_files, strip  # noqa: E402

TK = ci.TypeKind
MEMFUNCS = {"memcpy": ((0, "w"), (1, "r")), "memmove": ((0, "w"), (1, "r")), "memset": ((0, "w"),),
            "__memcpy": ((0, "w"), (1, "r")), "bzero": ((0, "w"),), "memclr": ((0, "w"),)}
MEMSIZE = {"memcpy": 2, "memmove": 2, "memset": 2, "__memcpy": 2, "bzero": 1, "memclr": 1}
UNSIZED = ("str", "wcs", "sprintf", "snprintf", "vsprintf", "printf", "sscanf", "strcmp")
ASSIGN_OPS = {"=", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>="}


SUBST = {}  # parsed path -> tree path it stands for (validation on a pre-fix copy)


def lab(name):
    return SUBST.get(name) or rel(name)


def key(d):
    return (d.spelling, d.location.line, d.location.column)


def intval(e):
    e = strip(e)
    if e is None:
        return None
    if e.kind == K.INTEGER_LITERAL:
        for t in e.get_tokens():
            try:
                return int(t.spelling.rstrip("uUlL"), 0)
            except ValueError:
                return None
        return None
    if e.kind == K.UNARY_OPERATOR:
        op = unop(e)
        kids = list(e.get_children())
        if op == "-" and len(kids) == 1:
            v = intval(kids[0])
            return -v if v is not None else None
        if op == "+" and len(kids) == 1:
            return intval(kids[0])
    if e.kind == K.CSTYLE_CAST_EXPR:
        kids = list(e.get_children())
        return intval(kids[-1]) if kids else None
    return None


BINOPS = {"Assign": "=", "AddAssign": "+=", "SubAssign": "-=", "MulAssign": "*=", "DivAssign": "/=",
          "RemAssign": "%=", "AndAssign": "&=", "OrAssign": "|=", "XorAssign": "^=", "ShlAssign": "<<=",
          "ShrAssign": ">>=", "Add": "+", "Sub": "-", "Comma": ","}


def binop(c):
    """Operator spelling of a BINARY_OPERATOR / COMPOUND_ASSIGNMENT_OPERATOR cursor."""
    try:
        return BINOPS.get(c.binary_operator.name, c.binary_operator.name)
    except Exception:
        return None


_src = {}


def unop(c):
    """Prefix/postfix operator of a UNARY_OPERATOR, read from the source text of its extent."""
    f = c.extent.start.file
    if f is None:
        return None
    if f.name not in _src:
        _src[f.name] = Path(f.name).read_bytes()
    data = _src[f.name]
    a, b = c.extent.start.offset, c.extent.end.offset
    head, tail = data[a:a + 2], data[max(b - 2, a):b]
    for op in (b"++", b"--"):
        if head == op:
            return op.decode()
        if tail == op:
            return "post" + op.decode()
    ch = head[:1].decode("latin1")
    return ch if ch in "&*-+!~" else None


def fsize(t):
    s = t.get_size()
    return s if s > 0 else 0


class FnScan:
    """Walks one function body: pointer provenance of locals/params, accesses, call arguments."""

    def __init__(self, fd, path):
        self.fd = fd
        self.path = path
        self.params = {key(p): i for i, p in enumerate(fd.get_arguments())}
        self.alias = {}      # pointer local key -> set of (root, off)
        self.acc = []        # (root, off, size, 'r'|'w')
        self.calls = []      # (callcursor, argi, root, off)
        self.sites = []
        self.adv = set()     # pointer variables moved with p++ / p += n: loop-walked, extents unknown

    # --- pointer provenance -------------------------------------------------------------------
    def ptr_of(self, e):
        """Set of (root, off) the pointer expression e may hold, or None."""
        e = strip(e)
        if e is None:
            return None
        k = e.kind
        if k == K.DECL_REF_EXPR:
            d = e.referenced
            if d is None or d.kind not in (K.PARM_DECL, K.VAR_DECL):
                return None
            t = d.type.get_canonical()
            if t.kind == TK.POINTER:
                kk = key(d)
                if d.kind == K.PARM_DECL and kk in self.params:
                    return {(("P", kk), 0)}
                if kk in self.alias:
                    return set(self.alias[kk])
                return None
            if t.kind in (TK.CONSTANTARRAY,) and d.semantic_parent is not None and \
                    d.semantic_parent.kind == K.FUNCTION_DECL and d.kind == K.VAR_DECL:
                return {(("L", key(d), fsize(t), d.spelling), 0)}
            return None
        if k == K.CSTYLE_CAST_EXPR:
            kids = list(e.get_children())
            return self.ptr_of(kids[-1]) if kids else None
        if k == K.UNARY_OPERATOR and unop(e) == "&":
            kids = list(e.get_children())
            r = self.lval(kids[0]) if kids else None
            if r is None:
                return None
            roots, off, size, via = r
            return {(ro, o + off) for ro, o in roots} if roots else None
        if k in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) and e.type.get_canonical().kind in (
                TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            r = self.lval(e)
            if r is None:
                return None
            roots, off, size, via = r
            return {(ro, o + off) for ro, o in roots}
        if k == K.BINARY_OPERATOR:
            op = binop(e)
            kids = list(e.get_children())
            if op in ("+", "-") and len(kids) == 2:
                for a, b in ((kids[0], kids[1]), (kids[1], kids[0])):
                    if op == "-" and a is kids[1]:
                        continue
                    r = self.ptr_of(a)
                    if r is None:
                        continue
                    ta = strip(a).type.get_canonical()
                    scale = 1
                    if ta.kind == TK.POINTER:
                        scale = max(fsize(ta.get_pointee().get_canonical()), 1)
                    c = intval(b)
                    if c is None:
                        c = 0
                    if op == "-":
                        c = -c
                    return {(ro, o + c * scale) for ro, o in r}
            if op == "=" and len(kids) == 2:
                return self.ptr_of(kids[1])
        if k == K.CONDITIONAL_OPERATOR:
            kids = list(e.get_children())
            out = set()
            for x in kids[1:]:
                r = self.ptr_of(x)
                if r:
                    out |= r
            return out or None
        return None

    def lval(self, e):
        """(roots, offset, size, via_pointer) for an lvalue chain, or None."""
        e = strip(e)
        if e is None:
            return None
        k = e.kind
        if k == K.DECL_REF_EXPR:
            d = e.referenced
            if d is None or d.kind not in (K.PARM_DECL, K.VAR_DECL):
                return None
            t = d.type.get_canonical()
            if t.kind == TK.POINTER or d.kind == K.PARM_DECL:
                return None
            if d.kind == K.VAR_DECL and (d.semantic_parent is None or d.semantic_parent.kind != K.FUNCTION_DECL):
                return None
            s = fsize(t)
            if s == 0:
                return None
            return ({(("L", key(d), s, d.spelling), 0)}, 0, s, False)
        if k == K.MEMBER_REF_EXPR:
            kids = list(e.get_children())
            f = e.referenced
            if not kids or f is None:
                return None
            try:
                bits = f.get_field_offsetof()
            except Exception:
                return None
            if bits < 0:
                return None
            size = fsize(e.type.get_canonical())
            off = bits // 8
            if f.is_bitfield() and size:
                off = bits // (8 * size) * size   # the storage unit that holds the bit-field
            bt = strip(kids[0]).type.get_canonical()
            if bt.kind == TK.POINTER:
                r = self.ptr_of(kids[0])
                if r is None:
                    return None
                return ({(ro, o + off) for ro, o in r}, 0, size, True)
            r = self.lval(kids[0])
            if r is None:
                return None
            return (r[0], r[1] + off, size, r[3])
        if k == K.ARRAY_SUBSCRIPT_EXPR:
            kids = list(e.get_children())
            if len(kids) != 2:
                return None
            es = fsize(e.type.get_canonical())
            i = intval(kids[1])
            base = strip(kids[0])
            bt = base.type.get_canonical()
            if bt.kind == TK.POINTER:
                r = self.ptr_of(base)
                if r is None:
                    return None
                return ({(ro, o + (i or 0) * es) for ro, o in r}, 0, es, True)
            r = self.lval(base)
            if r is None:
                return None
            return (r[0], r[1] + (i or 0) * es, es, r[3])
        if k == K.UNARY_OPERATOR and unop(e) == "*":
            kids = list(e.get_children())
            r = self.ptr_of(kids[0]) if kids else None
            if r is None:
                return None
            return (r, 0, fsize(e.type.get_canonical()), True)
        return None

    def mark_adv(self, e):
        e = strip(e)
        if e is not None and e.kind == K.DECL_REF_EXPR and e.referenced is not None and \
                e.referenced.type.get_canonical().kind == TK.POINTER:
            self.adv.add(key(e.referenced))

    def self_advance(self, kids):
        """`p = p + n` style: the right side mentions the assigned pointer."""
        l = strip(kids[0])
        if l is None or l.kind != K.DECL_REF_EXPR or l.referenced is None:
            return False
        if l.referenced.type.get_canonical().kind != TK.POINTER:
            return False
        stack = [kids[1]]
        while stack:
            x = stack.pop()
            if x.kind == K.DECL_REF_EXPR and x.referenced is not None and key(x.referenced) == key(l.referenced):
                return True
            stack.extend(x.get_children())
        return False

    # --- walk ---------------------------------------------------------------------------------
    def access(self, e, mode):
        r = self.lval(e)
        if r is None:
            return
        roots, off, size, via = r
        if not via or size <= 0:
            return
        for ro, o in roots:
            self.acc.append((ro, o + off, size, mode, e.location.line))

    def walk(self, c, skip=False, wr=False, rw=False):
        k = c.kind
        kids = list(c.get_children())
        if k == K.VAR_DECL and c.type.get_canonical().kind == TK.POINTER and kids:
            r = self.ptr_of(kids[-1])
            if r:
                self.alias.setdefault(key(c), set()).update(r)
        if k in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) or (k == K.UNARY_OPERATOR and unop(c) == "*"):
            if not skip and c.type.get_canonical().kind not in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
                if wr:
                    self.access(c, "w")
                    if rw:
                        self.access(c, "r")
                else:
                    self.access(c, "r")
            for i, x in enumerate(kids):
                if k == K.UNARY_OPERATOR:
                    self.walk(x)
                elif i == 0:
                    self.walk(x, skip=True)
                else:
                    self.walk(x)
            return
        if k in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR) and len(kids) == 2:
            op = binop(c)
            if op in ASSIGN_OPS:
                if op != "=" or self.self_advance(kids):
                    self.mark_adv(kids[0])
                if op == "=" and strip(kids[0]).kind == K.DECL_REF_EXPR:
                    d = strip(kids[0]).referenced
                    if d is not None and d.kind == K.VAR_DECL and d.type.get_canonical().kind == TK.POINTER:
                        r = self.ptr_of(kids[1])
                        if r:
                            self.alias.setdefault(key(d), set()).update(r)
                self.walk(kids[0], wr=True, rw=(op != "="))
                self.walk(kids[1])
                return
        if k == K.UNARY_OPERATOR:
            op = unop(c)
            if op in ("++", "--", "post++", "post--") and kids:
                self.mark_adv(kids[0])
                self.walk(kids[0], wr=True, rw=True)
                return
            if op == "&" and kids:
                self.walk(kids[0], skip=True)
                return
        if k == K.CALL_EXPR:
            callee = c.referenced
            name = callee.spelling if callee is not None else ""
            args = list(c.get_arguments())
            memw = MEMFUNCS.get(name)
            if memw:
                n = intval(args[MEMSIZE[name]]) if len(args) > MEMSIZE[name] else None
                for ai, mode in memw:
                    if ai < len(args) and n:
                        r = self.ptr_of(args[ai])
                        for ro, o in (r or ()):
                            self.acc.append((ro, o, n, mode, c.location.line))
            for i, a in enumerate(args):
                r = self.ptr_of(a)
                if r and name.startswith(UNSIZED):
                    r = None   # NUL-terminated / format-driven: no extent to compare
                if r:
                    for ro, o in r:
                        self.calls.append((c, i, ro, o, name))
                    self.walk(a, skip=True)
                else:
                    self.walk(a)
            for x in kids:
                if x not in args and strip(x) is not None and strip(x).kind != K.DECL_REF_EXPR:
                    pass
            return
        for x in kids:
            self.walk(x)


def per_file(tu, path):
    defs, sites, casts = [], [], []

    def visit(fd):
        fs = FnScan(fd, path)
        try:
            body = [x for x in fd.get_children() if x.kind == K.COMPOUND_STMT]
        except Exception:
            return
        for b in body:
            fs.walk(b)
        file = lab(fd.location.file.name)
        static = fd.storage_class == ci.StorageClass.STATIC
        dkey = (file + "::" if static else "") + fd.spelling
        info = {"file": file, "fn": fd.spelling, "key": dkey, "static": static, "params": {}}
        for i, p in enumerate(fd.get_arguments()):
            pt = p.type.get_canonical()
            if pt.kind == TK.POINTER:
                chr_ = pt.get_pointee().get_canonical().kind in (TK.CHAR_S, TK.SCHAR, TK.UCHAR, TK.CHAR_U)
                info["params"][i] = {"r": 0, "w": 0, "edges": [], "wline": 0, "chr": chr_}
        for ro, o, size, mode, line in fs.acc:
            if ro[0] == "P" and ro[1] in fs.adv:
                continue
            if ro[0] == "P":
                i = fs.params[ro[1]]
                if i in info["params"]:
                    d = info["params"][i]
                    ext = max(o, 0) + size
                    if ext > d[mode]:
                        d[mode] = ext
                        if mode == "w":
                            d["wline"] = line
            else:
                _, k, total, nm = ro
                if o + size > total and o >= 0:
                    casts.append({"kind": "S-cast", "file": file, "line": line, "fn": fd.spelling, "local": nm,
                                  "avail": total - o, "ext": size, "mode": mode})
        for call, argi, ro, o, name in fs.calls:
            if ro[0] == "P" and ro[1] in fs.adv:
                continue
            callee = call.referenced
            ptype = None
            pconst = None
            if callee is not None:
                try:
                    pa = list(callee.get_arguments())
                    ft = callee.type.get_canonical()
                    ats = list(ft.argument_types()) if ft.kind == TK.FUNCTIONPROTO else []
                    if argi < len(ats):
                        t = ats[argi].get_canonical()
                        if t.kind == TK.POINTER:
                            pe = t.get_pointee().get_canonical()
                            ptype = (fsize(pe), pe.spelling)
                            pconst = pe.is_const_qualified()
                except Exception:
                    pass
            cstatic = callee is not None and callee.storage_class == ci.StorageClass.STATIC
            ckey = ((lab(callee.location.file.name) or callee.location.file.name) + "::" if cstatic and callee.location.file else "") + name
            rec = {"callee": name, "ckey": ckey, "argi": argi, "off": o, "ptype": ptype, "pconst": pconst,
                   "line": call.location.line}
            if ro[0] == "P":
                i = fs.params[ro[1]]
                if i in info["params"]:
                    info["params"][i]["edges"].append(rec)
            else:
                _, k, total, nm = ro
                rec.update({"file": file, "fn": fd.spelling, "local": nm, "avail": total - o})
                if total - o > 0:
                    sites.append(rec)
        defs.append(info)

    def top(c):
        for x in c.get_children():
            if x.location.file is None:
                continue
            if x.kind == K.FUNCTION_DECL and x.is_definition() and lab(x.location.file.name):
                visit(x)
    top(tu.cursor)
    return {"defs": defs, "sites": sites, "casts": casts}


def resolve(defs):
    """Fixed point over pass-through edges: extents per (key, param)."""
    table = {}
    for d in defs:
        table.setdefault(d["key"], []).append(d)
    ext = {}  # (key, i) -> {'r','w','p'(proto-derived write/unknown)}
    for d in defs:
        for i, p in d["params"].items():
            e = ext.setdefault((d["key"], i), {"r": 0, "w": 0, "p": 0, "via": "", "chr": False})
            e["chr"] = p["chr"]    # char data is NUL-terminated text far more often than a sized record
            e["r"] = 0 if p["chr"] else max(e["r"], p["r"])
            e["w"] = max(e["w"], p["w"])
    for _ in range(5):
        changed = False
        for d in defs:
            for i, p in d["params"].items():
                e = ext[(d["key"], i)]
                for ed in p["edges"]:
                    ck = ed["ckey"] if ed["ckey"] in table else ed["callee"]
                    sub = ext.get((ck, ed["argi"]))
                    if sub is not None:
                        for m in ("r", "w", "p"):
                            v = sub[m] + ed["off"] if sub[m] else 0
                            if v > e[m] and not (m == "r" and e["chr"]):
                                e[m] = v
                                e["via"] = ed["callee"]
                                changed = True
                    elif ed["ptype"] and ed["ptype"][0] > 1 and ed["ptype"][1] != "void":
                        m = "r" if ed["pconst"] else "p"
                        v = ed["off"] + ed["ptype"][0]
                        if v > e[m]:
                            e[m] = v
                            e["via"] = ed["callee"] + "(proto)"
                            changed = True
        if not changed:
            break
    return ext, table


def report(results):
    defs = [d for r in results for d in r["defs"]]
    ext, table = resolve(defs)
    out = []
    seen = set()
    for r in results:
        for s in r["sites"]:
            ck = s["ckey"] if s["ckey"] in table else s["callee"]
            e = ext.get((ck, s["argi"]))
            if e is not None:
                cls, n = None, 0
                for m, c in (("w", "S-write"), ("p", "S-proto"), ("r", "S-read")):
                    v = e[m]
                    if v > s["avail"] and (n == 0):
                        cls, n = c, v
                rec = dict(s, cls=cls, ext=n, via=e["via"]) if cls else None
            else:
                pt = s["ptype"]
                if pt and pt[0] > s["avail"] - 0 and pt[1] != "void" and not s["pconst"]:
                    rec = dict(s, cls="S-proto", ext=pt[0], via="prototype " + pt[1])
                elif pt and pt[0] > s["avail"] and pt[1] != "void":
                    rec = dict(s, cls="S-read", ext=pt[0], via="prototype " + pt[1])
                else:
                    rec = None
            if rec:
                k = (rec["file"], rec["line"], rec["callee"], rec["argi"], rec["local"])
                if k not in seen:
                    seen.add(k)
                    out.append(rec)
    for r in results:
        for c in r["casts"]:
            k = (c["file"], c["line"], c["local"], "cast")
            if k not in seen:
                seen.add(k)
                c = dict(c, cls="S-cast", callee="", argi=0, via="")
                out.append(c)
    out.sort(key=lambda x: (x["cls"], x["file"], x["line"]))
    return out


def main(argv):
    # FILE.c arguments and --only narrow the rows, not the scan: the extent a callee reaches is read from its definition in another file (r790)
    explicit, only = _only.positional(argv), _only.value(argv)
    files = _only.with_explicit(source_files(_only.read_all(argv), data=False), explicit)
    for a in argv[1:]:
        if "=" in a and a.split("=")[0].endswith(".c"):
            tree, new = a.split("=", 1)
            new = str(Path(new).resolve())
            SUBST[new] = tree
            files = [f for f in files if f != tree] + [new]
    results = list(scan(files, per_file, cache=True, salt=sorted(SUBST.items())))
    out = report(results)
    if explicit:
        want = _only.rels(explicit)
        out = [r for r in out if _only.listed(r["file"], want)]
    out = [r for r in out if _only.keep(only, r["file"])]
    counts = {}
    for r in out:
        counts[r["cls"]] = counts.get(r["cls"], 0) + 1
    for r in out:
        if r["cls"] == "S-cast":
            print(f"{r['cls']:8} {r['file']}:{r['line']} {r['fn']}: {r['local']} has {r['avail']} bytes, "
                  f"{r['mode']} of {r['ext']} through a cast")
        else:
            print(f"{r['cls']:8} {r['file']}:{r['line']} {r['fn']}: {r['callee']} arg{r['argi']} <- {r['local']} "
                  f"({r['avail']} bytes left) callee reaches {r['ext']} [{r['via']}]")
    for cls in ("S-write", "S-read", "S-proto", "S-cast"):
        print(f"{counts.get(cls, 0)} finding(s) {cls}")
    if "--json" in argv:
        Path(argv[argv.index("--json") + 1]).write_text(json.dumps(out, indent=1))
    if "--md" in argv:
        lines = ["# stack_audit", ""] + [f"- {c}: {counts.get(c, 0)}" for c in ("S-write", "S-read", "S-proto", "S-cast")] + [""]
        for r in out:
            lines.append(f"- `{r['cls']}` {r['file']}:{r['line']} {r['fn']} {r['callee']}#{r['argi']} {r['local']} "
                         f"avail {r['avail']} ext {r['ext']} {r['via']}")
        Path(argv[argv.index("--md") + 1]).write_text("\n".join(lines) + "\n")


if __name__ == "__main__":
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__)
        sys.exit(0)
    main(sys.argv)
