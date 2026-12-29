"""Per-file scan of ctxview_audit.py: the records of one translation unit under both ABIs (aarch64 host, powerpc32
console) and a walk of the host parse's code (members accessed, casts and calls between records, tables of
functions). Kept in its own file so that the scan cache, keyed on this file and _clang.py only, survives edits of
the judgement code and of the command line of ctxview_audit.py (see `_scan_env`)."""
import hashlib
import os
import re
from collections import defaultdict
from pathlib import Path

import _clang
import _digest

ci, K = _clang.ci, _clang.K
TK = ci.TypeKind
REV_TMP = []
OFFSET_NAME = re.compile(r"^(unk|field|pad|value|arg|at|lab|v)_?[0-9A-Fa-f]{1,4}$", re.I)   # named after its offset: no evidence
OPAQUE = re.compile(r"^(pad|_pad|unused|fill|gap|reserved|dummy|padding|_)", re.I)
ANON = ("(anonymous", "(unnamed")
ARRAYS = (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY)
_REAL = {}
_TEXT = {}


def _scan_env(salt, shared=None):
    """Cache fingerprint of `_clang.job_cached`: this file, _clang.py and the libclang in use. The command line
    of the audit (--only, --all, --json, --scope...) does not change what one file yields; the parse flags are
    part of the job itself."""
    h = hashlib.sha1()
    for p in (Path(__file__), Path(_clang.__file__)):
        h.update(_digest.module_digest(p).encode())
    h.update(f"v{_clang.SCAN_CACHE_VERSION}".encode())
    lib = getattr(_clang, "_lib", None)
    h.update(repr((_clang.ARGS, str(lib), os.stat(lib).st_mtime_ns if lib else 0, str(salt))).encode())
    return h.hexdigest()


_clang._scan_env = _scan_env


def real(f):
    if f is None:
        return None
    if f in _REAL:
        return _REAL[f]
    r = _clang.rel(f)
    if not r:
        for tmp in REV_TMP:
            try:
                r = str(Path(f).resolve().relative_to(tmp))
                break
            except ValueError:
                pass
    _REAL[f] = r or None
    return _REAL[f]


def rec_name(decl, t):
    name = decl.spelling
    if name and not name.startswith(("struct (", "union (", "(unnamed", "(anonymous")):
        return name
    sp = t.spelling
    if sp and not sp.startswith(("struct (", "union (", "(", "struct ", "union ")):
        return sp.replace("const ", "").replace("volatile ", "").strip()
    if sp.startswith(("struct ", "union ")) and "(" not in sp:
        return sp.split(" ", 1)[1].strip()
    return ""


def ptr_code(ft):
    """0 not a pointer, 1 data pointer, 2 function pointer."""
    if ft.kind != TK.POINTER:
        return 0
    return 2 if ft.get_pointee().get_canonical().kind in (TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO) else 1


def text_digest(record):
    """Digest of the source text of a record definition: the same under both ABIs (offsets and type sizes are not)."""
    start, end = record.extent.start, record.extent.end
    k = (start.file.name if start.file else None, start.offset, end.offset)
    if k not in _TEXT:
        text = " ".join(t.spelling for t in record.get_tokens())
        _TEXT[k] = hashlib.sha1(text.encode()).hexdigest()[:12]
    return _TEXT[k]


def rloc(cur):
    """(file, line, column) of a record definition or of a field: the key shared by every translation unit. A generated
    PAL/JP fragment unit (tools/portable/regunits.py) reads as its TU but has line numbers of its own, so two different
    records of two units sit at one position: a key of a unit carries a digest of the record's text as well, and only
    equal definitions are one record."""
    record = None
    if cur.kind in (K.STRUCT_DECL, K.UNION_DECL):
        cur = record = cur.get_definition() or cur
    elif cur.kind == K.FIELD_DECL:
        record = cur.semantic_parent
    loc = cur.location
    if not loc.file:
        return (None, loc.line, loc.column)
    key = (real(loc.file.name), loc.line, loc.column)
    if record is not None and "/regfrag/" in loc.file.name:
        key += (text_digest(record),)
    return key


def clean(sp):
    return "" if not sp or any(a in sp for a in ANON) else sp


def flatten(t, base=0, path="", out=None, contains=None, depth=0):
    """Leaves of a record type: path -> (offset, size, pointer code, field location). Nested records are flattened;
    arrays are kept under `[]path` (padding included, told apart by name); bit-fields are skipped."""
    out = {} if out is None else out
    if depth > 6:
        return out
    for f in t.get_fields():
        if f.is_bitfield():
            continue
        ft = f.type.get_canonical()
        off = base + f.get_field_offsetof() // 8
        sp = clean(f.spelling)
        name = (path + "." + sp if path else sp) if sp else path
        if ft.kind == TK.RECORD:
            if contains is not None:
                contains.add(rloc(ft.get_declaration()))
            flatten(ft, off, name, out, contains, depth + 1)
            continue
        if ft.kind in ARRAYS:
            et = ft.element_type.get_canonical()
            if et.kind == TK.RECORD and contains is not None:
                contains.add(rloc(et.get_declaration()))
            if sp:
                out["[]" + name] = (off, max(ft.get_size(), 0), et.kind == TK.POINTER, rloc(f))
            continue
        if ft.get_size() <= 0 or not sp or OPAQUE.match(sp):
            continue
        out[name] = (off, ft.get_size(), ptr_code(ft), rloc(f))
    return out


# ---- the body walk (host parse only): which members are accessed, which records meet --------------------------

def rkey(t):
    """Key of the record a (pointer to, array of) record type designates; None when it is no record."""
    t = t.get_canonical()
    for _ in range(5):
        if t.kind == TK.POINTER:
            t = t.get_pointee().get_canonical()
        elif t.kind in ARRAYS:
            t = t.element_type.get_canonical()
        else:
            break
    if t.kind != TK.RECORD:
        return None
    k = rloc(t.get_declaration())
    return k if k[0] else None


def kids_of(c):
    return list(c.get_children())


def strip_casts(c):
    """Innermost operand under parentheses, implicit conversions and explicit casts, and how many explicit ones."""
    n = 0
    for _ in range(16):
        if c.kind in (K.UNEXPOSED_EXPR, K.PAREN_EXPR):
            kids = kids_of(c)
            if len(kids) != 1:
                break
            c = kids[0]
        elif c.kind == K.CSTYLE_CAST_EXPR:
            kids = kids_of(c)
            if not kids:
                break
            c = kids[-1]
            n += 1
        else:
            break
    return c, n


def root_of(c, f, fn):
    """The named object an expression is read from: a global, a call result or a local of the function."""
    for _ in range(12):
        k = c.kind
        if k in (K.UNEXPOSED_EXPR, K.PAREN_EXPR, K.CSTYLE_CAST_EXPR, K.UNARY_OPERATOR, K.ARRAY_SUBSCRIPT_EXPR):
            kids = kids_of(c)
            if not kids:
                return None
            c = kids[0] if k == K.ARRAY_SUBSCRIPT_EXPR else kids[-1]
            continue
        if k == K.DECL_REF_EXPR:
            r = c.referenced
            if r is None or r.kind not in (K.VAR_DECL, K.PARM_DECL):
                return None
            sp = r.semantic_parent
            if r.kind == K.VAR_DECL and sp is not None and sp.kind == K.TRANSLATION_UNIT:
                if r.linkage == ci.LinkageKind.EXTERNAL:
                    return ("g", r.spelling)
                return ("s", f, r.spelling)
            return ("l", f, fn, r.spelling)
        if k == K.CALL_EXPR:
            r = c.referenced
            if r is not None and r.kind == K.FUNCTION_DECL and r.linkage == ci.LinkageKind.EXTERNAL:
                return ("f", r.spelling)
        return None
    return None


def int_literal(c):
    c, _ = strip_casts(c)
    if c.kind != K.INTEGER_LITERAL:
        return None
    try:
        return int(next(iter(c.get_tokens())).spelling.rstrip("uUlL"), 0)
    except (ValueError, StopIteration):
        return None


def shape_of(fc):
    def s(t):
        t = t.get_canonical()
        if t.kind == TK.POINTER or t.kind in ARRAYS:
            return "P"
        if t.kind == TK.VOID:
            return "V"
        return ("F%d" if t.kind in (TK.FLOAT, TK.DOUBLE) else "I%d") % t.get_size()      # signedness does not matter
    return (s(fc.result_type), tuple(s(p.type) for p in fc.get_arguments()))



def walk_expr(root, st, f, fn):
    acc, raw = st["acc"], st["raw"]
    for n in root.walk_preorder():
        k = n.kind
        if k == K.MEMBER_REF_EXPR:
            r = n.referenced
            if r is not None and r.kind == K.FIELD_DECL:
                s = acc[rloc(r)]
                if len(s) < 6:
                    s.add((f, fn))
        elif k == K.UNEXPOSED_EXPR:
            a = rkey(n.type)
            if a is not None:
                kids = kids_of(n)
                if len(kids) == 1:
                    b = rkey(kids[0].type)
                    if b is not None and b != a:
                        st["conv"].add((b, a))
        elif k == K.CSTYLE_CAST_EXPR:
            dst = rkey(n.type)
            kids = kids_of(n) if dst is not None else ()
            if kids:
                src, _ = strip_casts(kids[-1])
                sk = rkey(src.type)
                if sk is not None and sk != dst:
                    st["cast"].add((sk, dst))
                rt = root_of(kids[-1], f, fn)
                if rt is not None:
                    st["root"].add((rt, dst))
        elif k == K.CALL_EXPR:
            r = n.referenced
            if r is not None and r.kind == K.FUNCTION_DECL and r.linkage == ci.LinkageKind.EXTERNAL:
                for i, a in enumerate(n.get_arguments()):
                    src, _ = strip_casts(a)
                    ak = rkey(src.type)
                    if ak is not None:
                        st["callargs"].add((r.spelling, i, ak))
        elif k == K.BINARY_OPERATOR and n.type.get_canonical().kind == TK.POINTER:
            kids = kids_of(n)       # (u8 *)p + 0x2A8: a byte offset from a record pointer
            if len(kids) == 2:
                for lit_c, base in ((kids[1], kids[0]), (kids[0], kids[1])):
                    v = int_literal(lit_c)
                    if v is None or v < 4:
                        continue
                    src, ncast = strip_casts(base)
                    if ncast:
                        bk = rkey(src.type)
                        if bk is not None:
                            s = raw[(bk, v)]
                            if len(s) < 6:
                                s.add((f, fn))
                    break


def walk_tu(tu):
    st = dict(acc=defaultdict(set), raw=defaultdict(set), cast=set(), conv=set(), root=set(), callargs=set(),
              fsigs=set(), gvars=set(), tables=set())
    for c in tu.cursor.get_children():
        if c.location.file is None:
            continue
        f = real(c.location.file.name)
        if f is None:
            continue
        k = c.kind
        if k == K.FUNCTION_DECL:
            if c.linkage != ci.LinkageKind.EXTERNAL:
                if c.is_definition():
                    for b in c.get_children():
                        if b.kind == K.COMPOUND_STMT:
                            walk_expr(b, st, f, c.spelling)
                continue
            keys = tuple(rkey(p.type) for p in c.get_arguments())
            if any(keys):
                st["fsigs"].add((c.spelling, shape_of(c), keys))
            if c.is_definition():
                for b in c.get_children():
                    if b.kind == K.COMPOUND_STMT:
                        walk_expr(b, st, f, c.spelling)
        elif k == K.VAR_DECL:
            vk = rkey(c.type)
            if vk is not None and c.linkage == ci.LinkageKind.EXTERNAL:
                st["gvars"].add((c.spelling, vk))
            if c.is_definition():
                names, stack = [], kids_of(c)
                while stack:
                    n = stack.pop()
                    if n.kind == K.DECL_REF_EXPR:
                        r = n.referenced
                        if r is not None and r.kind == K.FUNCTION_DECL and r.linkage == ci.LinkageKind.EXTERNAL:
                            names.append(r.spelling)
                    stack.extend(kids_of(n))
                if len(set(names)) >= 2:
                    st["tables"].add(tuple(sorted(set(names))))
                for n in kids_of(c):
                    walk_expr(n, st, f, "<%s>" % c.spelling)
    st["acc"] = {k: tuple(sorted(v)) for k, v in st["acc"].items()}
    st["raw"] = {k: tuple(sorted(v)) for k, v in st["raw"].items()}
    return st


def records(tu, main):
    """{(file, line, col): {name, file, line, leaves, size, contains}} of the struct/union definitions of the
    translation unit: every top-level one (headers included) and every one nested in the main file."""
    out = {}

    def take(c):
        if c.kind not in (K.STRUCT_DECL, K.UNION_DECL) or not c.is_definition():
            return
        loc = c.location
        f = real(loc.file.name) if loc.file else None
        if f is None:
            return
        t = c.type.get_canonical()
        if t.get_size() <= 0:
            return
        key = rloc(c)
        if key in out:
            return
        cont = set()
        leaves = flatten(t, 0, "", None, cont)
        out[key] = dict(name=rec_name(c, c.type), file=f, line=loc.line, size=t.get_size(), leaves=leaves,
                        contains=sorted(cont, key=str))

    for c in tu.cursor.get_children():
        take(c)
        loc = c.location
        if loc.file is not None and os.path.realpath(loc.file.name) == os.path.realpath(main):
            # a struct defined inside a function body is a block-scope view: found by the one-level walk below
            if c.kind == K.FUNCTION_DECL and c.is_definition():
                for d in c.get_children():
                    if d.kind == K.COMPOUND_STMT:
                        for st in d.get_children():
                            if st.kind == K.DECL_STMT:
                                for dd in st.get_children():
                                    take(dd)
    return out


def per_file(job):
    path, name, argsa, argsp = job
    idx = ci.Index.create()
    res, walk = {}, None
    for abi, args in (("h", argsa), ("r", argsp)):
        try:
            tu = idx.parse(path, args=args, options=0)
            res[abi] = records(tu, path)
            if abi == "h":
                incs = sorted({x for x in (real(i.include.name) for i in tu.get_includes()) if x})
                walk = walk_tu(tu)
        except Exception as e:  # noqa: BLE001 - one odd construct must not drop the file
            return {"path": name, "error": "%s: %r" % (abi, e), "recs": {}}
    out = {}
    for key, h in res["h"].items():
        r = res["r"].get(key)
        if r is None:
            continue
        leaves = {}
        for lp, (ho, hs, hp, fl) in h["leaves"].items():
            rv = r["leaves"].get(lp)
            if rv is not None:
                leaves[lp] = (rv[0], rv[1], ho, hs, max(hp, rv[2]), fl)
        out[key] = dict(name=h["name"], file=h["file"], line=h["line"], hsize=h["size"], rsize=r["size"],
                        leaves=leaves, contains=h["contains"])
    return {"path": name, "recs": out, "includes": incs, "walk": walk}


per_file = _clang.job_cached(per_file)


