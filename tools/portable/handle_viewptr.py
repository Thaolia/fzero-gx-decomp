"""H-viewptr: a local struct view declares a POINTER at a retail offset where the same record holds a 32-bit handle.

Built from M-107 #3 (effect.c's 17 handler views declared `void *`/`Obj *` at +0x34/+0x38 of a record whose
writers store FZGX_MMU_HANDLE words), M-108 (`SelfObj_64388.node`) and M-109 (background.c `BurnerEntry.name`
against mdlload.c's `MdlEntry`, two u32 handles).  On LP64 the pointer is 8 bytes: it reads the next field into
its high half and shifts every later member of the view.

Two halves, run inside handle_audit's per-file visit (no extra parse) and joined across files:

  * Families.  A union-find over nodes that name the same record: struct types (T:), function parameters
    (P:fn:i), function results (R:fn), locals (L:), globals' value/address (GV:/GA:).  Edges: a cast of a node
    to a struct pointer, `v = e` / `T *v = e`, a call `F(e)` (P:F:i ~ e), `return e` (R:fn ~ e), a global
    initialised with function names (a handler table: the same parameter position of every handler), function
    names passed at one argument position of one callee (a registration call), `*(T **)&G`, and the pointer
    members found at one retail offset of two views of one family (their pointees are the same object).
    Record types smaller than 0x10 retail bytes never join a family through casts or parameters (Vec & co.).
  * Handle evidence.  `x->f`, `s.f`, `*(u32 *)((u8 *)p + K)`, `((u32 *)p)[K]` of a 32-bit integer type that is
    an argument of FZGX_MMU_ADDR, or the left side of an assignment from FZGX_MMU_HANDLE, at retail offset X of
    the record's family.  Retail offsets are computed from the host AST with PowerPC EABI rules (pointer 4,
    long long/double aligned 8) so a member's offset does not depend on the host's pointer width.
  * Finding.  A view of the family declaring a pointer (or `uptr`/`sptr`) member at retail offset X with handle
    evidence at X, where the view's type node reaches an evidence node within MAXDEPTH hops of the explicit
    graph without crossing a hub (a node of more than MAXDEG neighbours; a slot node of more than MAXSLOT).
    The union-find alone merges whole subsystems (SJ/ADX/AX: 388 rows, nearly all noise); the bounded path is
    what keeps only the effect/background/mdlload shapes.  High when the pointer member is read somewhere or
    the path is short (6 hops); medium otherwise (an unused pointer still shifts the members after it).
    A path that rides a slot node shared by SOFTSLOT or more views (one below the MAXSLOT bound: 7 of the 8 a slot may have)
    is `low` (it does not gate) unless another path of the bound avoids such a node.  Why (r640): a function table moved from
    a data import (not parsed) into a hoisted TU and the family merges re-keyed the slot groups; groups of 9 views, blocked
    until then, became groups of exactly 8 and 34 SJ/ADX/AX rows appeared (all paths through a slot node of 8, 6 to 12 hops;
    the real rows mix.c and rob.c: no slot node, or one of 6 views).  The rows stay listed (`low`); `--slots-evidence` of
    handle_audit.py keeps their confidence.
    Known gaps: records linked only through untyped (`void *`) parameters or callbacks invoked through a
    table the tool cannot see, and a record handed over as an integer.
"""
import collections

import clang.cindex as ci

from _clang import K

T = ci.TypeKind
I32 = {T.UINT, T.INT}
CHAIN = (K.PAREN_EXPR, K.UNEXPOSED_EXPR)
PTRNAMES = ("uptr", "sptr")
MMU_ADDR = "fzgx_platform_mmu_address"
MMU_HANDLE = "fzgx_platform_mmu_handle"
SMALL = 0x10
SIZES = {T.BOOL: 1, T.CHAR_U: 1, T.UCHAR: 1, T.CHAR_S: 1, T.SCHAR: 1, T.USHORT: 2, T.SHORT: 2, T.UINT: 4,
         T.INT: 4, T.ULONG: 4, T.LONG: 4, T.ULONGLONG: 8, T.LONGLONG: 8, T.FLOAT: 4, T.DOUBLE: 8,
         T.LONGDOUBLE: 8, T.ENUM: 4, T.POINTER: 4}


def strip(c):
    while c is not None and c.kind in CHAIN:
        k = list(c.get_children())
        if len(k) != 1:
            break
        c = k[0]
    return c


class Uf:
    def __init__(self):
        self.p = {}

    def find(self, a):
        self.p.setdefault(a, a)
        while self.p[a] != a:
            self.p[a] = self.p[self.p[a]]
            a = self.p[a]
        return a

    def union(self, a, b):
        a, b = self.find(a), self.find(b)
        if a != b:
            self.p[a] = b


class Collector:
    def __init__(self, rel, tu, path):
        self.rel = rel
        self.path = path
        self.statics = {c.spelling for c in tu.cursor.get_children()
                        if c.kind == K.FUNCTION_DECL and c.linkage == ci.LinkageKind.INTERNAL}
        self.recs = {}      # rid -> dict(name, file, line, size, ptrs[(off, name, pointee_rid, file, line)], ints{off: name})
        self.edges = []
        self.ev = []        # (node, off, tag, file, line)
        self.puse = set()   # (rid, off)
        self._lay = {}      # canonical record hash -> (size, align, offs{field hash: off}, rid)
        self._fn_tab = None

    # ---- layout -------------------------------------------------------------------------------
    def size_align(self, t):
        t = t.get_canonical()
        k = t.kind
        if k == T.CONSTANTARRAY:
            s, a = self.size_align(t.element_type)
            return s * max(t.element_count, 0), a
        if k == T.INCOMPLETEARRAY:
            return 0, self.size_align(t.element_type)[1]
        if k == T.RECORD:
            r = self.layout(t)
            return (r[0], r[1]) if r else (0, 1)
        if k in SIZES:
            s = SIZES[k]
            return s, min(s, 8)
        s = max(t.get_size(), 0)
        return s, max(1, min(t.get_align(), 8)) if s else 1

    def rid_of(self, d):
        f = self.rel(d.location.file.name) if d.location.file else None
        return "%s:%d:%s" % (f or (d.location.file.name if d.location.file else "?"), d.location.line, d.spelling)

    def layout(self, t):
        """(size, align, {field decl hash: absolute offset}, rid) of a record type under PowerPC EABI rules."""
        t = t.get_canonical()
        d = t.get_declaration()
        if d is None or t.kind != T.RECORD:
            return None
        key = d.hash
        if key in self._lay:
            return self._lay[key]
        self._lay[key] = None  # recursion guard
        union = d.kind == K.UNION_DECL
        off, align, size = 0, 1, 0
        offs = {}
        bitpos = None
        flat = []
        for f in t.get_fields():
            ft = f.type
            fs, fa = self.size_align(ft)
            if f.is_bitfield():
                bits = f.get_bitfield_width()
                unit = max(fs, 1) * 8
                cur = (off * 8 if bitpos is None else bitpos)
                if cur % unit + bits > unit:
                    cur = (cur + unit - 1) // unit * unit
                offs[f.hash] = cur // 8 // fa * fa
                bitpos = cur + bits
                off = (bitpos + 7) // 8
                align = max(align, fa)
                continue
            bitpos = None
            fa = max(fa, 1)
            if not union:
                off = (off + fa - 1) // fa * fa
            at = 0 if union else off
            offs[f.hash] = at
            ct = ft.get_canonical()
            base = at
            while ct.kind == T.CONSTANTARRAY and ct.element_count > 0:
                ct = ct.element_type.get_canonical()
            if not f.spelling and ct.kind == T.RECORD:  # anonymous member: its fields count in this record
                sub = self.layout(ct)
                if sub:
                    for h, o in sub[2].items():
                        offs[h] = base + o
            if union:
                size = max(size, fs)
            else:
                off += fs
            align = max(align, fa)
        size = max(size, off)
        size = (size + align - 1) // align * align
        rid = self.rid_of(d)
        res = (size, align, offs, rid)
        self._lay[key] = res
        info = {"name": d.spelling or t.spelling, "size": size, "ptrs": [], "ints": {}}
        fl = d.location.file
        info["file"] = (self.rel(fl.name) if fl else None) or (fl.name if fl else "?")
        info["line"] = d.location.line
        self.recs[rid] = info
        self.leaves(t, 0, info, set())
        return res

    def leaves(self, t, base, info, seen):
        """Flatten pointer and 32-bit-integer leaves of a record at absolute retail offsets."""
        t = t.get_canonical()
        lay = self._lay.get(t.get_declaration().hash)
        if lay is None:
            return
        for f in t.get_fields():
            if f.is_bitfield() or f.hash not in lay[2]:
                continue
            off = base + lay[2][f.hash]
            ft = f.type
            n = 1
            ct = ft.get_canonical()
            while ct.kind == T.CONSTANTARRAY:
                n *= max(ct.element_count, 1)
                ct = ct.element_type.get_canonical()
            es = self.size_align(ct)[0] if ct.kind != T.POINTER else 4
            if ct.kind == T.RECORD:
                if n > 16:
                    continue
                sub = self.layout(ct)
                if sub is None:
                    continue
                for k in range(n):
                    self.leaves(ct, off + k * sub[0], info, seen)
                continue
            ptr = ct.kind == T.POINTER or (ct.kind in (T.ULONG, T.LONG, T.ULONGLONG, T.LONGLONG)
                                           and self.base_spelling(ft) in PTRNAMES)
            if ptr:
                pt = ct.get_pointee().get_canonical() if ct.kind == T.POINTER else None
                prid = None
                if pt is not None and pt.kind == T.RECORD:
                    pl = self.layout(pt)
                    prid = pl[3] if pl else None
                loc = f.location
                fl = (self.rel(loc.file.name) or loc.file.name) if loc.file else None
                for k in range(min(n, 8)):
                    info["ptrs"].append((off + k * es, f.spelling or "?", prid, fl, loc.line))
            elif ct.kind in I32 and n == 1 and f.spelling:
                info["ints"][off] = f.spelling

    @staticmethod
    def base_spelling(t):
        s = t.spelling.replace("const ", "").replace("volatile ", "").strip()
        while t.kind == T.TYPEDEF or s in PTRNAMES:
            break
        return s

    def q(self, name):
        """A static function's name is only unique within its file."""
        return name + "@" + self.path if name in self.statics else name

    def ptrish(self, t):
        c = t.get_canonical()
        return c.kind == T.POINTER or (c.kind in (T.ULONG, T.LONG, T.ULONGLONG, T.LONGLONG)
                                       and self.base_spelling(t) in PTRNAMES)

    # ---- nodes ----------------------------------------------------------------------------------
    def rec_of_ptr(self, t):
        c = t.get_canonical()
        if c.kind != T.POINTER:
            return None
        p = c.get_pointee().get_canonical()
        while p.kind in (T.CONSTANTARRAY, T.INCOMPLETEARRAY):
            p = p.element_type.get_canonical()
        if p.kind != T.RECORD:
            return None
        return self.layout(p)

    def tnode(self, lay, small_ok=False):
        if lay is None or (lay[0] < SMALL and not small_ok):
            return None
        return "T:" + lay[3]

    def union(self, a, b):
        if a and b and a != b:
            self.edges.append((a, b))

    def var_node(self, r, fn, params):
        if r.kind == K.PARM_DECL and params is not None and r.spelling in params:
            return "P:%s:%d" % (self.q(fn), params[r.spelling])
        if r.kind == K.VAR_DECL:
            if r.semantic_parent.kind == K.TRANSLATION_UNIT or r.storage_class in (ci.StorageClass.EXTERN, ci.StorageClass.STATIC):
                if r.semantic_parent.kind == K.TRANSLATION_UNIT:
                    return "GV:" + r.spelling
            return "L:%s:%s:%s" % (self.path, fn, r.spelling)
        if r.kind == K.PARM_DECL:
            return "L:%s:%s:%s" % (self.path, fn, r.spelling)
        return None

    def node_of(self, e, fn, params):
        while e is not None:
            if e.kind in CHAIN:
                k = list(e.get_children())
                if len(k) != 1:
                    return None
                e = k[0]
                continue
            if e.kind == K.CSTYLE_CAST_EXPR:
                k = list(e.get_children())
                inner = k[-1] if k else None
                tn = self.tnode(self.rec_of_ptr(e.type))
                if tn:
                    self.union(tn, self.node_of(inner, fn, params))
                    return tn
                e = inner
                continue
            break
        if e is None:
            return None
        if e.kind == K.DECL_REF_EXPR and e.referenced is not None:
            r = e.referenced
            if r.kind in (K.PARM_DECL, K.VAR_DECL):
                ct = r.type.get_canonical()
                if ct.kind in (T.CONSTANTARRAY, T.INCOMPLETEARRAY) and r.semantic_parent.kind == K.TRANSLATION_UNIT:
                    et = ct
                    while et.kind in (T.CONSTANTARRAY, T.INCOMPLETEARRAY):
                        et = et.element_type.get_canonical()
                    n = "GA:" + r.spelling
                    if et.kind == T.RECORD:
                        self.union(n, self.tnode(self.layout(et), True))
                    return n
                if ct.kind == T.RECORD or not self.ptrish(r.type):
                    return None
                n = self.var_node(r, fn, params)
                self.union(n, self.tnode(self.rec_of_ptr(r.type)))
                return n
        if e.kind == K.UNARY_OPERATOR:
            tk = [x.spelling for x in e.get_tokens()]
            k = list(e.get_children())
            if tk and tk[0] == "&" and k:
                o = strip(k[0])
                if o is not None and o.kind == K.DECL_REF_EXPR and o.referenced is not None \
                        and o.referenced.kind == K.VAR_DECL and o.referenced.semantic_parent.kind == K.TRANSLATION_UNIT:
                    n = "GA:" + o.referenced.spelling
                    ct = o.referenced.type.get_canonical()
                    while ct.kind in (T.CONSTANTARRAY, T.INCOMPLETEARRAY):
                        ct = ct.element_type.get_canonical()
                    if ct.kind == T.RECORD:
                        self.union(n, self.tnode(self.layout(ct), True))
                    return n
            if tk and tk[0] == "*" and k:
                # `*(T **)&G`: the value of G is a pointer to T
                o = strip(k[0])
                if o is not None and o.kind == K.CSTYLE_CAST_EXPR:
                    pp = o.type.get_canonical()
                    kk = list(o.get_children())
                    if pp.kind == T.POINTER and pp.get_pointee().get_canonical().kind == T.POINTER and kk:
                        inner = self.node_of(kk[-1], fn, params)
                        if inner and inner.startswith("GA:"):
                            gv = "GV:" + inner[3:]
                            self.union(gv, self.tnode(self.rec_of_ptr(pp.get_pointee()), True))
                            return gv
        if e.kind in (K.MEMBER_REF_EXPR, K.UNARY_OPERATOR, K.ARRAY_SUBSCRIPT_EXPR) and self.ptrish(e.type):
            acc = self.access(e, fn, params)
            if acc:
                return "PT:%s@%d" % (acc[0], acc[1])
        if e.kind == K.CALL_EXPR and e.spelling not in (MMU_ADDR, MMU_HANDLE):
            r = e.referenced
            if r is not None and r.kind == K.FUNCTION_DECL:
                if self.rec_of_ptr(r.result_type) is None:
                    return "RC:" + self.q(e.spelling)  # joins its callers only if some return of it names a typed object
                n = "R:" + self.q(e.spelling)
                self.union(n, self.tnode(self.rec_of_ptr(r.result_type), True))
                return n
        return None

    # ---- accesses -------------------------------------------------------------------------------
    def field_off(self, rec_t, f):
        lay = self.layout(rec_t)
        if lay and f.hash in lay[2]:
            return lay[2][f.hash]
        return None

    def access(self, n, fn, params):
        """(node, retail offset, accessed type) of a memory access expression, else None."""
        n = strip(n)
        if n is None:
            return None
        if n.kind == K.MEMBER_REF_EXPR:
            f = n.referenced
            kids = list(n.get_children())
            if f is None or f.kind != K.FIELD_DECL or not kids:
                return None
            b = strip(kids[0])
            bt = kids[0].type.get_canonical()
            if bt.kind == T.POINTER:
                rt = bt.get_pointee().get_canonical()
                if rt.kind != T.RECORD:
                    return None
                o = self.field_off(rt, f)
                if o is None:
                    return None
                lay = self.layout(rt)
                self.node_of(kids[0], fn, params)  # records the hub edges of the base variable
                return "T:" + lay[3], o, n.type
            if bt.kind != T.RECORD:
                return None
            sub = self.field_off(bt, f)
            if sub is None:
                return None
            lay = self.layout(bt)
            if b is not None and b.kind == K.MEMBER_REF_EXPR:
                a = self.access(b, fn, params)
                if a is None:
                    return None
                return a[0], a[1] + sub, n.type
            if b is not None and b.kind == K.DECL_REF_EXPR and b.referenced is not None \
                    and b.referenced.kind == K.VAR_DECL and b.referenced.semantic_parent.kind == K.TRANSLATION_UNIT:
                self.union("GA:" + b.referenced.spelling, "T:" + lay[3])
            return "T:" + lay[3], sub, n.type
        if n.kind == K.ARRAY_SUBSCRIPT_EXPR:
            k = list(n.get_children())
            if len(k) != 2:
                return None
            idx = self.const(k[1])
            base = strip(k[0])
            if idx is None or base is None or base.kind != K.CSTYLE_CAST_EXPR:
                return None
            at = base.type.get_canonical()
            if at.kind != T.POINTER:
                return None
            es = self.size_align(at.get_pointee())[0]
            kk = list(base.get_children())
            r = self.base_off(kk[-1], fn, params) if kk else None
            return (r[0], r[1] + idx * es, n.type) if r else None
        if n.kind == K.UNARY_OPERATOR:
            tk = [x.spelling for x in n.get_tokens()]
            k = list(n.get_children())
            if not (tk and tk[0] == "*" and k):
                return None
            o = strip(k[0])
            if o is not None and o.kind == K.CSTYLE_CAST_EXPR:
                kk = list(o.get_children())
                r = self.base_off(kk[-1], fn, params) if kk else None
                return (r[0], r[1], n.type) if r else None
        return None

    def const(self, e):
        e = strip(e)
        if e is None:
            return None
        if e.kind == K.INTEGER_LITERAL:
            t = [x.spelling for x in e.get_tokens()]
            try:
                return int(t[0].rstrip("uUlL"), 0)
            except (ValueError, IndexError):
                return None
        if e.kind == K.CSTYLE_CAST_EXPR:
            k = list(e.get_children())
            return self.const(k[-1]) if k else None
        if e.kind == K.BINARY_OPERATOR:
            tk = [x.spelling for x in e.get_tokens()]
            k = list(e.get_children())
            if len(k) == 2:
                a, b = self.const(k[0]), self.const(k[1])
                if a is not None and b is not None:
                    for op, fnc in (("+", lambda x, y: x + y), ("*", lambda x, y: x * y), ("-", lambda x, y: x - y)):
                        if op in tk:
                            return fnc(a, b)
        return None

    def base_off(self, e, fn, params):
        """(node, offset) of `X` or `X + K` / `(u8 *)X + K` where X names a record pointer."""
        e = strip(e)
        if e is None:
            return None
        while e.kind == K.CSTYLE_CAST_EXPR:
            k = list(e.get_children())
            e = strip(k[-1]) if k else None
            if e is None:
                return None
        if e.kind == K.BINARY_OPERATOR:
            tk = [x.spelling for x in e.get_tokens()]
            k = list(e.get_children())
            if len(k) == 2 and "+" in tk:
                for a, b in ((0, 1), (1, 0)):
                    c = self.const(k[b])
                    if c is not None:
                        r = self.base_off(k[a], fn, params)
                        return (r[0], r[1] + c) if r else None
            return None
        nd = self.node_of(e, fn, params)
        return (nd, 0) if nd else None

    # ---- visit ----------------------------------------------------------------------------------
    def visit(self, n, anc, fn, params, where):
        k = n.kind
        if k == K.FUNCTION_DECL and n.is_definition():
            self.ret_typed = self.rec_of_ptr(n.result_type) is not None
            for i, p in enumerate(n.get_arguments()):
                self.union("P:%s:%d" % (self.q(n.spelling), i), self.tnode(self.rec_of_ptr(p.type), True))
        elif k == K.VAR_DECL:
            if n.semantic_parent.kind == K.TRANSLATION_UNIT:
                names = []
                self.fnrefs(n, names)
                names = names or [None]
                if len(names) > 1:
                    for i in range(4):
                        for a in names:
                            self.union("TB:%s:%s:%d" % (self.path, n.spelling, i), "P:%s:%d" % (a, i))
            else:
                kids = [c for c in n.get_children() if c.kind not in (K.TYPE_REF, K.PARM_DECL)]
                nn = self.var_node(n, fn, params)
                self.union(nn, self.tnode(self.rec_of_ptr(n.type)))
                if kids and nn:
                    self.union(nn, self.node_of(kids[-1], fn, params))
        elif k == K.BINARY_OPERATOR:
            try:
                is_assign = n.binary_operator.name == "Assign"
            except Exception:
                is_assign = False
            if is_assign:
                kids = list(n.get_children())
                if len(kids) == 2:
                    lhs = strip(kids[0])
                    if lhs is not None and self.ptrish(lhs.type) and not self.reused_local(lhs):
                        self.union(self.node_of(lhs, fn, params), self.node_of(kids[1], fn, params))
                        self.slot_store(lhs, kids[1], fn, params)
                    self.store_ctx(kids, fn, params, where)
        elif k == K.CALL_EXPR and n.spelling not in (MMU_ADDR, MMU_HANDLE):
            r = n.referenced
            cbs = []
            if r is None or r.kind != K.FUNCTION_DECL:
                kk = list(n.get_children())
                cal = strip(kk[0]) if kk else None
                while cal is not None and cal.kind == K.CSTYLE_CAST_EXPR:
                    q = list(cal.get_children())
                    cal = strip(q[-1]) if q else None
                if cal is not None and cal.kind == K.MEMBER_REF_EXPR:
                    acc = self.access(cal, fn, params)
                    if acc:
                        for i, a in enumerate(n.get_arguments()):
                            self.union("FS:%s@%d:%d" % (acc[0], acc[1], i), self.node_of(a, fn, params))
            if r is not None and r.kind == K.FUNCTION_DECL:
                pts = [p.type for p in r.get_arguments()]
                for i, a in enumerate(n.get_arguments()):
                    # an untyped parameter (`void *`) is shared by callers of every type: no edge
                    if i < len(pts) and self.rec_of_ptr(pts[i]) is not None:
                        self.union("P:%s:%d" % (self.q(n.spelling), i), self.node_of(a, fn, params))
                    s = strip(a)
                    while s is not None and s.kind == K.CSTYLE_CAST_EXPR:
                        kk = list(s.get_children())
                        s = strip(kk[-1]) if kk else None
                    if s is not None and s.kind == K.DECL_REF_EXPR and s.referenced is not None \
                            and s.referenced.kind == K.FUNCTION_DECL:
                        cbs.append((i, self.q(s.spelling)))
                by = collections.defaultdict(list)
                for i, f in cbs:
                    by[i].append(f)
                for i, fs in by.items():
                    self.cb.setdefault((self.q(n.spelling), i), []).extend(fs)
        elif k == K.RETURN_STMT and fn:
            kids = list(n.get_children())
            if kids:
                if self.ret_typed or self.typed_expr(kids[0]):
                    self.union(("R:" if self.ret_typed else "RR:") + self.q(fn), self.node_of(kids[0], fn, params))
                else:
                    nd = self.node_of(kids[0], fn, params)
                    if nd and nd.startswith("RC:"):  # `return g(x);` takes the object g returns
                        self.union("RW:" + self.q(fn), nd)
        if k in (K.MEMBER_REF_EXPR, K.UNARY_OPERATOR, K.ARRAY_SUBSCRIPT_EXPR):
            self.load_ctx(n, anc, fn, params, where)

    cb = None
    ret_typed = False

    def typed_expr(self, e):
        """The expression names a record pointer by type (a cast to one or a variable declared as one)."""
        e = strip(e)
        if e is None:
            return False
        if e.kind == K.CSTYLE_CAST_EXPR:
            return self.rec_of_ptr(e.type) is not None
        return e.kind == K.DECL_REF_EXPR and self.rec_of_ptr(e.type) is not None

    def reused_local(self, lhs):
        """An untyped (`void *`, `uptr`) local or parameter is reused for unrelated objects: only its initialiser counts."""
        return lhs.kind == K.DECL_REF_EXPR and lhs.referenced is not None \
            and lhs.referenced.kind in (K.VAR_DECL, K.PARM_DECL) \
            and lhs.referenced.semantic_parent.kind != K.TRANSLATION_UNIT and self.rec_of_ptr(lhs.type) is None

    def fn_of(self, e):
        s = strip(e)
        while s is not None and s.kind == K.CSTYLE_CAST_EXPR:
            kk = list(s.get_children())
            s = strip(kk[-1]) if kk else None
        if s is not None and s.kind == K.DECL_REF_EXPR and s.referenced is not None \
                and s.referenced.kind == K.FUNCTION_DECL:
            return self.q(s.spelling)
        return None

    def slot_store(self, lhs, rhs, fn, params):
        """`x->cb = (void *)handler`: the handler runs with the record that stores it as its first argument."""
        f = self.fn_of(rhs)
        if f is None:
            return
        acc = self.access(lhs, fn, params)
        if acc is None:
            return
        for i in range(4):
            self.union("FS:%s@%d:%d" % (acc[0], acc[1], i), "P:%s:%d" % (f, i))
        self.union("P:%s:0" % f, acc[0])

    def fnrefs(self, n, out):
        for c in n.get_children():
            if c.kind == K.DECL_REF_EXPR and c.referenced is not None and c.referenced.kind == K.FUNCTION_DECL:
                out.append(self.q(c.spelling))
            else:
                self.fnrefs(c, out)

    def mmu_arg(self, anc):
        i = len(anc) - 1
        while i >= 0 and anc[i].kind in CHAIN + (K.CSTYLE_CAST_EXPR,):
            i -= 1
        return i >= 0 and anc[i].kind == K.CALL_EXPR and anc[i].spelling == MMU_ADDR

    def load_ctx(self, n, anc, fn, params, where):
        ft = n.type.get_canonical()
        acc = None
        if ft.kind == T.POINTER or ft.kind in I32 or ft.kind in (T.ULONG, T.LONG, T.ULONGLONG, T.LONGLONG):
            acc = self.access(n, fn, params)
        if acc is None:
            return
        node, off, at = acc
        c = at.get_canonical()
        fl, ln = where(n)
        if c.kind == T.POINTER or (c.kind in (T.ULONG, T.LONG, T.ULONGLONG, T.LONGLONG) and self.base_spelling(at) in PTRNAMES):
            self.puse.add((node, off))
            if n.kind != K.MEMBER_REF_EXPR:
                self.ev.append((node, off, "rawptr", fl, ln))
        elif c.kind in I32 and self.mmu_arg(anc):
            self.ev.append((node, off, "mmu_arg", fl, ln))

    def store_ctx(self, kids, fn, params, where):
        r = strip(kids[1])
        if r is None or r.kind != K.CALL_EXPR or r.spelling != MMU_HANDLE:
            return
        acc = self.access(kids[0], fn, params)
        if acc and acc[2].get_canonical().kind in I32:
            fl, ln = where(kids[0])
            self.ev.append((acc[0], acc[1], "mmu_handle", fl, ln))

    def finish(self):
        for (callee, i), fs in self.cb.items():
            for f in fs:
                self.union("CB:%s:%d" % (callee, i), "P:%s:0" % f)
        return {"recs": self.recs, "edges": self.edges, "ev": self.ev, "puse": list(self.puse)}


def make(rel, tu, path):
    c = Collector(rel, tu, path)
    c.cb = {}
    return c


HUBS = ("T:", "L:", "GV:", "GA:", "PT:", "FS:", "R:", "RR:", "RC:", "P:")
MAXDEG = 50
MAXSLOT = 8
MAXDEPTH = 12


SOFTSLOT = MAXSLOT - 1


def aggregate(parts, keep, soft=True):
    """Join the per-file results and return finding rows. soft=False: no `low` for paths through a nearly full slot node."""
    recs, ev, puse = {}, [], set()
    uf = Uf()
    edges = []
    rr, weak = set(), []
    for p in parts:
        for a, b in p["edges"]:
            if a.startswith("RR:") or b.startswith("RR:"):
                rr.add((a if a.startswith("RR:") else b)[3:])
            if a.startswith("RW:") or b.startswith("RW:"):
                weak.append(((a if a.startswith("RW:") else b)[3:], (b if a.startswith("RW:") else a)[3:]))
    for _ in range(6):  # `return g(x);` is typed when g's returns are
        rr |= {f for f, g in weak if g in rr}
    for p in parts:
        recs.update(p["recs"])
        for a, b in p["edges"]:
            if a.startswith("RW:") or b.startswith("RW:"):
                f, g = (a if a.startswith("RW:") else b)[3:], (b if a.startswith("RW:") else a)[3:]
                if g in rr:
                    edges.append(("RR:" + f, "RC:" + g))
                    edges.append(("RC:" + g, "RR:" + g))
                continue
            if a.startswith("RC:") or b.startswith("RC:"):
                x = a if a.startswith("RC:") else b
                if x[3:] not in rr:
                    continue
                edges.append((x, "RR:" + x[3:]))
            edges.append((a, b))
        ev += p["ev"]
        puse.update(p["puse"])
    slots = set()
    for a, b in edges:
        for x in (a, b):
            if x.startswith(("PT:", "FS:")):
                slots.add(x)
    for rid, r in recs.items():  # a declared pointer member is the slot node of its type
        for off, nm, prid, fl, ln in r["ptrs"]:
            if prid:
                x = "PT:T:%s@%d" % (rid, off)
                slots.add(x)
                edges.append((x, "T:" + prid))
    for a, b in edges:
        uf.union(a, b)

    def slot_key(x):
        kind, rest = x.split(":", 1)
        t, tail = rest.rsplit("@", 1)
        off, _, i = tail.partition(":")
        return (kind, uf.find(t), off, i)

    for _ in range(8):  # slots at one offset of one family hold the same kind of object
        before = len({uf.find(a) for a in list(uf.p)})
        sk = {}
        for x in sorted(slots):
            key = slot_key(x)
            if key in sk:
                uf.union(sk[key], x)
            sk.setdefault(key, x)
        if len({uf.find(a) for a in list(uf.p)}) == before:
            break
    for x in slots:
        edges.append((x, "SK:%s" % (slot_key(x),)))
    adj = collections.defaultdict(set)
    for a, b in edges:
        adj[a].add(b)
        adj[b].add(a)
    aggregate.last = (uf, recs, ev, adj)

    def blocked(x):
        if x.startswith("SK:"):  # a slot shared by many views of a merged family proves nothing
            return len(adj[x]) > MAXSLOT
        return x.startswith(HUBS) and len(adj[x]) > MAXDEG

    def full(x):
        return x.startswith("SK:") and len(adj[x]) >= SOFTSLOT

    def reach(start, targets, avoid_full=False):
        """Nearest target within MAXDEPTH hops that avoids hub nodes: (node, hops, rides a nearly full slot node)."""
        seen = {start: (0, None)}
        q = collections.deque([start])
        while q:
            x = q.popleft()
            if x in targets and x != start:
                path, y = [], x
                while y is not None:
                    path.append(y)
                    y = seen[y][1]
                return x, seen[x][0], any(full(n) for n in path)
            if seen[x][0] >= MAXDEPTH or (x != start and blocked(x) and x not in targets):
                continue
            for y in adj[x]:
                if y not in seen and not (avoid_full and full(y)):
                    seen[y] = (seen[x][0] + 1, x)
                    q.append(y)
        return None

    fam_ev = collections.defaultdict(lambda: collections.defaultdict(list))
    for node, off, tag, fl, ln in ev:
        if tag in ("mmu_arg", "mmu_handle"):
            fam_ev[uf.find(node)][off].append((tag, node, fl, ln))
    fam_types = collections.defaultdict(list)
    for rid in recs:
        fam_types[uf.find("T:" + rid)].append(rid)
    rows, seen = [], set()
    for g, offs in fam_ev.items():
        for rid in fam_types.get(g, []):
            r = recs[rid]
            for off, nm, prid, fl, ln in r["ptrs"]:
                if off not in offs or (fl, ln, nm) in seen or not keep(fl):
                    continue
                targets = {e[1] for e in offs[off] if e[1] != "T:" + rid}
                hit = reach("T:" + rid, targets) if targets else None
                if hit is None:
                    continue
                if hit[2] and soft:      # a path of the bound that avoids a nearly full slot node counts in full
                    hit = reach("T:" + rid, targets, True) or hit
                seen.add((fl, ln, nm))
                evs = [e for e in offs[off] if e[1] == hit[0]]
                used = ("T:" + rid, off) in puse
                slot = hit[2] and soft
                rows.append({"class": "H-viewptr", "conf": "low" if slot else "high" if used or hit[1] <= 6 else "med",
                             "score": 1 if slot else 6 if used else 4, "file": fl, "line": ln, "fn": None,
                             "what": "view %s declares pointer `%s` at retail +0x%X; the record holds a 32-bit handle there (%s, %d hops)" % (
                                 r["name"] or rid, nm, off, "; ".join("%s at %s:%s" % (t, f2, l2) for t, _, f2, l2 in evs[:2]), hit[1]),
                             "text": "", "why": ["pointer member read" if used else "pointer member unused (still shifts later members)"]
                             + (["the path rides a slot node shared by %d+ views (the bound is %d): not proof" % (SOFTSLOT, MAXSLOT)] if slot else [])})
    return rows
