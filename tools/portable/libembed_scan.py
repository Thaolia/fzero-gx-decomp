#!/usr/bin/env python3
"""The extraction pass of libembed_audit.py, in a module of its own: the scan cache entry of every file (`_clang.job_cached(shared=True)`)
is keyed by this file and what it imports (_clang, portflags) and not by the analysis in libembed_audit.py, so that a change of a
judgement, a rank, the command line or `_only` does not parse the tree again (r800; before, every edit of libembed_audit.py re-read
3866 files). per_file(job) takes the (path, name, host args, retail args) jobs libembed_audit.main builds and parses the file with the host
(aarch64) and retail (powerpc32) layouts. It reads no command line: the flags are in the job (`--rev` runs bypass the cache).
"""
import ctypes
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import _clang  # noqa: E402

ci, K, ROOT = _clang.ci, _clang.K, _clang.ROOT
TK = ci.TypeKind
BO = ci.BinaryOperator
lib = ci.conf.lib
lib.clang_Cursor_Evaluate.argtypes = [ci.Cursor]
lib.clang_Cursor_Evaluate.restype = ctypes.c_void_p
lib.clang_EvalResult_getKind.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsLongLong.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsLongLong.restype = ctypes.c_longlong
lib.clang_EvalResult_dispose.argtypes = [ctypes.c_void_p]
lib.clang_getCursorUnaryOperatorKind.argtypes = [ci.Cursor]
UO_ADDR = 5
REV_TMP = []
LIBDIRS = ("include/dolphin/", "include/dolphin.h", "include/sofdec/", "include/adx/", "include/msl/",
           "include/runtime/", "include/sasnd/", "include/platform/")
SLOT_ELEMS = (TK.CHAR_S, TK.CHAR_U, TK.UCHAR, TK.SCHAR, TK.SHORT, TK.USHORT, TK.INT, TK.UINT, TK.LONG, TK.ULONG,
              TK.FLOAT, TK.DOUBLE, TK.LONGLONG, TK.ULONGLONG)


LIBC = {"memcpy", "memset", "memmove", "memcmp", "strcpy", "strncpy", "strcmp", "strncmp", "strcat", "strlen",
        "sprintf", "snprintf", "printf", "OSReport", "__memcpy", "__memset", "bzero", "DCFlushRange", "DCInvalidateRange",
        "DCStoreRange", "DCZeroRange", "memclr", "memchr", "strchr", "OSPanic", "sscanf"}


def const(c):
    r = lib.clang_Cursor_Evaluate(c)
    if not r:
        return None
    try:
        return lib.clang_EvalResult_getAsLongLong(r) if lib.clang_EvalResult_getKind(r) == 1 else None
    finally:
        lib.clang_EvalResult_dispose(r)


def real(f):
    if f is None:
        return None
    r = _clang.rel(f)
    if r:
        return r
    for tmp in REV_TMP:
        try:
            return str(Path(f).resolve().relative_to(tmp))
        except ValueError:
            pass
    return None


def is_lib(path):
    return bool(path) and path.startswith(LIBDIRS)


def unop(c):
    return lib.clang_getCursorUnaryOperatorKind(c) if c.kind == K.UNARY_OPERATOR else 0


def peel(c):
    """Skip parentheses and implicit conversions."""
    while c is not None and c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
        kids = list(c.get_children())
        if len(kids) != 1:
            break
        c = kids[0]
    return c


def pos(c):
    loc = c.location
    return (real(loc.file.name) if loc.file else None, loc.line, loc.column)


def rid_of(decl, t=None):
    """Stable id of a record across the two ABIs: file + name (typedef name for an anonymous struct)."""
    f = real(decl.location.file.name) if decl.location.file else None
    name = decl.spelling
    if not name or name.startswith(("struct (", "union (")):
        name = ""
        if t is not None:
            sp = t.spelling
            if sp and not sp.startswith(("struct", "union", "(")):
                name = sp.replace("const ", "").replace("volatile ", "").strip()
        if not name:
            name = "anon@%d" % decl.location.line
    return "%s:%s" % (f, name)


def members(t):
    out = []
    for f in t.get_fields():
        if f.is_bitfield():
            continue
        ft = f.type.get_canonical()
        out.append((f.spelling, f.get_field_offsetof() // 8, max(ft.get_size(), 0)))
    return out


def leaves(t, base=0, path="", depth=0, out=None):
    """[(offset, size, path)] of the scalar/array/pointer leaves of a record, nested records flattened."""
    out = [] if out is None else out
    if depth > 5:
        return out
    for f in t.get_fields():
        if f.is_bitfield():
            continue
        ft = f.type.get_canonical()
        off = base + f.get_field_offsetof() // 8
        name = (path + "." + f.spelling if path else f.spelling) if f.spelling else path
        if ft.kind == TK.RECORD:
            leaves(ft, off, name, depth + 1, out)
        elif ft.get_size() > 0:
            out.append((off, ft.get_size(), name))
    return out


class Extractor:
    def __init__(self, tu, main):
        self.tu, self.main = tu, main
        self.sites = {}     # (file, line, col, kind) -> payload
        self.sizes = {}     # rid -> (size, lib, file)
        self.types = {}     # rid -> (size, leaves) of the records a site or a prototype names
        self.owners = {}    # rid -> (size, members) of the records that own a slot
        self.protos = {}    # function name -> [rid | None per parameter] (definitions)
        self.embeds = {}    # rid -> payload
        self.defs = {}      # external array definitions: name -> size
        self.strides = {}   # (file, line, col) -> payload
        self.fn_types = None
        self.fn = None

    # ----- records
    def rec_info(self, ct, d):
        rid = rid_of(d, ct)
        if rid not in self.sizes:
            f = real(d.location.file.name) if d.location.file else None
            self.sizes[rid] = (ct.get_size(), is_lib(f), f)
        return rid

    def type_info(self, ct, d):
        rid = self.rec_info(ct, d)
        if rid not in self.types:
            self.types[rid] = (ct.get_size(), leaves(ct))
        return rid

    # ----- slots
    def slot_of(self, e, rel=0, depth=0):
        """(kind, decl, rel) when `e` evaluates to the address of a member / array variable."""
        e = peel(e)
        if e is None or depth > 8:
            return None
        if e.kind == K.MEMBER_REF_EXPR:
            ref = e.referenced
            if ref is None or ref.kind != K.FIELD_DECL:
                return None
            if e.type.get_canonical().kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
                return ("field", ref, rel)
            return None
        if e.kind == K.DECL_REF_EXPR:
            ref = e.referenced
            if ref is not None and ref.kind == K.VAR_DECL and ref.type.get_canonical().kind == TK.CONSTANTARRAY:
                et = ref.type.get_canonical().element_type.get_canonical()
                if et.kind in SLOT_ELEMS:
                    return ("var", ref, rel)
            return None
        if unop(e) == UO_ADDR:
            sub = peel(list(e.get_children())[0])
            if sub is None:
                return None
            if sub.kind == K.MEMBER_REF_EXPR:
                ref = sub.referenced
                if ref is not None and ref.kind == K.FIELD_DECL:
                    ft = ref.type.get_canonical()
                    if ft.kind == TK.POINTER:
                        return None
                    return ("field", ref, rel)
                return None
            if sub.kind == K.ARRAY_SUBSCRIPT_EXPR:
                kids = list(sub.get_children())
                i = const(kids[1]) if len(kids) == 2 else None
                if i is None:
                    return None
                return self.slot_of(kids[0], rel + i * max(sub.type.get_canonical().get_size(), 1), depth + 1)
            if sub.kind == K.DECL_REF_EXPR:
                return self.slot_of(sub, rel, depth + 1)
            return None
        if e.kind == K.CSTYLE_CAST_EXPR:
            t = e.type.get_canonical()
            kids = list(e.get_children())
            if t.kind == TK.POINTER and kids and t.get_pointee().get_canonical().kind != TK.RECORD:
                return self.slot_of(kids[-1], rel, depth + 1)
            return None
        if e.kind == K.BINARY_OPERATOR and e.binary_operator in (BO.Add, BO.Sub):
            kids = list(e.get_children())
            if len(kids) != 2:
                return None
            n = const(kids[1])
            if n is None:
                return None
            pt = kids[0].type.get_canonical()
            if pt.kind == TK.CONSTANTARRAY:
                sz = pt.element_type.get_canonical().get_size()
            elif pt.kind == TK.POINTER:
                sz = pt.get_pointee().get_canonical().get_size()
            else:
                return None
            return self.slot_of(kids[0], rel + (n if e.binary_operator == BO.Add else -n) * max(sz, 1), depth + 1)
        return None

    def site(self, c, expr, ptype, pending=None):
        """Record the conversion of `expr` (a slot address) to pointer type `ptype` (a record pointer), or,
        with `pending=(callee, argument index)`, to an opaque parameter whose real type a definition gives."""
        pt = ptype.get_canonical()
        if pt.kind != TK.POINTER:
            return
        tt = pt.get_pointee().get_canonical()
        td = None
        if pending is None:
            if tt.kind != TK.RECORD or tt.get_size() <= 0:
                return
            td = tt.get_declaration()
        s = self.slot_of(expr)
        if s is None:
            return
        kind, decl, rel = s
        key = pos(c) + (kind,)
        if key[0] is None:
            return
        payload = dict(kind=kind, rel=rel, fn=self.fn, pending=pending)
        if td is not None:
            payload["trid"] = self.type_info(tt, td)
            payload["tname"] = td.spelling or payload["trid"].split(":", 1)[1]
        ft = decl.type.get_canonical()
        et = ft
        while et.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            et = et.element_type.get_canonical()
        if kind == "field":
            par = decl.semantic_parent
            if par is None or par.kind != K.STRUCT_DECL:
                return
            pty = par.type.get_canonical()
            orid = rid_of(par, par.type)
            if orid not in self.owners:
                self.owners[orid] = (pty.get_size(), members(pty))
            payload.update(owner=orid, fname=decl.spelling, foff=decl.get_field_offsetof() // 8,
                           fsize=max(ft.get_size(), 0))
            # a record-typed member (or array of them) viewed as the same record: not a slot problem
            if td is not None and et.kind == TK.RECORD and et.get_declaration() == td:
                return
        else:
            payload.update(vname=decl.spelling, vsize=ft.get_size(),
                           local=decl.semantic_parent is not None and decl.semantic_parent.kind != K.TRANSLATION_UNIT,
                           ext=decl.linkage == ci.LinkageKind.EXTERNAL,
                           isdef=decl.storage_class != ci.StorageClass.EXTERN)
        self.sites[key] = payload

    # ----- walk
    def visit(self, c):
        k = c.kind
        if k == K.CSTYLE_CAST_EXPR:
            kids = list(c.get_children())
            if kids:
                self.site(c, kids[-1], c.type)
        elif k == K.CALL_EXPR:
            callee = c.referenced
            if callee is not None and callee.kind == K.FUNCTION_DECL:
                params = list(callee.get_arguments())
                for i, (p, a) in enumerate(zip(params, c.get_arguments())):
                    pa = peel(a)
                    if pa is None or pa.kind == K.CSTYLE_CAST_EXPR:
                        continue
                    pp = p.type.get_canonical()
                    if pp.kind != TK.POINTER:
                        continue
                    if pp.get_pointee().get_canonical().kind == TK.RECORD:
                        self.site(a, a, p.type)
                    elif callee.spelling not in LIBC:
                        self.site(a, a, p.type, pending=(callee.spelling, i))
        elif k == K.VAR_DECL:
            kids = list(c.get_children())
            init = kids[-1] if kids and kids[-1].kind not in (K.TYPE_REF, K.PARM_DECL) else None
            if init is not None and c.type.get_canonical().kind == TK.POINTER and peel(init) is not None \
                    and peel(init).kind != K.CSTYLE_CAST_EXPR:
                self.site(c, init, c.type)
        elif k == K.BINARY_OPERATOR and c.binary_operator == BO.Assign:
            kids = list(c.get_children())
            if len(kids) == 2 and kids[0].type.get_canonical().kind == TK.POINTER and peel(kids[1]) is not None \
                    and peel(kids[1]).kind != K.CSTYLE_CAST_EXPR:
                self.site(kids[1], kids[1], kids[0].type)
        elif k == K.BINARY_OPERATOR and c.binary_operator in (BO.Mul, BO.Div, BO.Rem):
            kids = list(c.get_children())
            if len(kids) == 2:
                v = const(kids[1])
                if v is not None and v >= 0x10 and const(kids[0]) is None:
                    self.strides[pos(c)] = dict(c=v, fn=self.fn, types=self.fn_types)
        if k in (K.MEMBER_REF_EXPR, K.DECL_REF_EXPR, K.CSTYLE_CAST_EXPR, K.CALL_EXPR) and self.fn_types is not None:
            self.note_type(c.type)
        for ch in c.get_children():
            self.visit(ch)

    def note_type(self, t):
        t = t.get_canonical()
        while t.kind in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            t = (t.get_pointee() if t.kind == TK.POINTER else t.element_type).get_canonical()
        if t.kind == TK.RECORD and t.get_size() > 0:
            d = t.get_declaration()
            self.fn_types.add(self.rec_info(t, d))

    def proto(self, fn):
        """Record-pointer parameters of a definition: the library's own prototype of a function that other
        files declare with `void *` (extern void AXARTInitArtPitch(void *);)."""
        rids = []
        for p in fn.get_arguments():
            pp = p.type.get_canonical()
            rid = None
            if pp.kind == TK.POINTER:
                tt = pp.get_pointee().get_canonical()
                if tt.kind == TK.RECORD and tt.get_size() > 0:
                    rid = self.type_info(tt, tt.get_declaration())
            rids.append(rid)
        if any(rids):
            self.protos[fn.spelling] = rids

    def embed(self, c):
        """Game records that embed another record by value."""
        d = c
        f = real(d.location.file.name) if d.location.file else None
        if f is None or is_lib(f) or not d.is_definition():
            return
        t = d.type.get_canonical()
        got = []
        for fl in t.get_fields():
            if fl.is_bitfield():
                continue
            ft = fl.type.get_canonical()
            et, n = ft, 1
            while et.kind == TK.CONSTANTARRAY:
                n *= max(et.element_count, 1)
                et = et.element_type.get_canonical()
            if et.kind == TK.RECORD and et.get_size() > 0:
                ed = et.get_declaration()
                got.append(dict(erid=self.rec_info(et, ed), esize=et.get_size(), n=n))
            else:
                got.append(None)
        if not any(got):
            return
        rid = rid_of(d, d.type)
        self.embeds[rid] = dict(file=f, line=d.location.line, size=t.get_size(), members=members(t),
                                kinds=got, name=d.spelling or rid.split(":", 1)[1])

    def run(self):
        for ch in self.tu.cursor.get_children():
            f = ch.location.file
            if f is None:
                continue
            if ch.kind == K.STRUCT_DECL:
                self.embed(ch)
            elif ch.kind == K.TYPEDEF_DECL:
                for g in ch.get_children():
                    if g.kind == K.STRUCT_DECL:
                        self.embed(g)
            elif ch.kind == K.FUNCTION_DECL and self.main.endswith("libembed_all.c") and real(f.name):
                self.proto(ch)
            elif ch.kind == K.FUNCTION_DECL and ch.is_definition():
                if f.name == self.main or (real(f.name) and not is_lib(real(f.name))):
                    self.proto(ch)
                    self.fn, self.fn_types = ch.spelling, set()
                    self.visit(ch)
                    self.fn = self.fn_types = None
            elif ch.kind == K.VAR_DECL and f.name == self.main:
                if ch.storage_class != ci.StorageClass.EXTERN and ch.linkage == ci.LinkageKind.EXTERNAL:
                    self.defs[ch.spelling] = ch.type.get_canonical().get_size()
                self.visit(ch)


def per_file(job):
    path, name, argsa, argsp = job
    idx = ci.Index.create()
    res = {}
    for abi, args in (("h", argsa), ("r", argsp)):
        tu = idx.parse(path, args=args, options=0)
        ex = Extractor(tu, path)
        try:
            ex.run()
        except Exception as e:  # noqa: BLE001 - one odd construct must not drop the file
            return {"path": name, "error": "%s: %r" % (abi, e)}
        res[abi] = ex
    h, r = res["h"], res["r"]
    out = dict(path=name, sites={}, sizes={}, embeds={}, strides={}, types={}, owners={}, protos={},
               defs={k: (v, r.defs.get(k)) for k, v in h.defs.items()})
    widen = {rid for rid, (sz, lb, f) in h.sizes.items() if rid in r.sizes and r.sizes[rid][0] != sz}
    for k, v in h.sites.items():
        rv = r.sites.get(k)
        if rv is None:
            continue
        if v.get("trid") and v["trid"] not in widen:
            continue            # a type of equal size cannot overrun a slot that holds it on the console
        out["sites"][k] = (v, rv)
        for ex_ in (h, r):
            if v["kind"] == "field":
                out["owners"][(v["owner"], "h" if ex_ is h else "r")] = ex_.owners.get(v["owner"])
    for rid, (sz, lb, f) in h.sizes.items():
        rr = r.sizes.get(rid)
        out["sizes"][rid] = (sz, rr[0] if rr else None, lb, f)
    for rid in {v["trid"] for v, _ in out["sites"].values() if v.get("trid")} | \
            {x for ids in h.protos.values() for x in ids if x in widen}:
        if rid in h.types and rid in r.types:
            out["types"][rid] = (h.types[rid], r.types[rid])
    for fn, ids in h.protos.items():
        if any(x in widen for x in ids if x):
            out["protos"][fn] = [x if x in widen else None for x in ids]
    for rid, v in h.embeds.items():
        out["embeds"][rid] = (v, r.embeds.get(rid))
    for k, v in h.strides.items():
        out["strides"][k] = dict(v, types=sorted(x for x in (v["types"] or ()) if x in widen))
    return out


per_file = _clang.job_cached(per_file, shared=True)
