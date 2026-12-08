#!/usr/bin/env python3
"""The extraction pass of sibview_audit.py (kept in its own module so that the scan cache entry, `job_cached(shared=True)`, depends on this
file and the viewshift extractor it extends, and not on the analysis in sibview_audit.py: a change of a rank or of a threshold does not
parse the tree again).

SibExtractor is viewshift_audit.Extractor plus the function-interface links of one file: a set of node pairs, a node being a record id
(`file:name`) or a slot `@fn:j` (the j-th parameter of the function) / `@fn:ret` (its result). Used through per_file(job) with the
(path, name, host args, retail args) jobs that viewshift_audit.main builds.
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import _clang as C  # noqa: E402
import viewshift_audit as V  # noqa: E402
from _clang import K, ci  # noqa: E402

TK = ci.TypeKind
sys.setrecursionlimit(20000)


class SibExtractor(V.Extractor):
    """viewshift's extractor plus the function-interface links (a set of node pairs: records `rid`, slots `@fn:j`, `@fn:ret`)."""

    def __init__(self, tu, main):
        super().__init__(tu, main)
        self.links = set()

    def rec(self, t):
        """node name of the record a pointer type points to (None: not a pointer to a complete record)"""
        t = t.get_canonical()
        if t.kind != TK.POINTER:
            return None
        d = V.rec_decl(t.get_pointee())
        if d is None or d.get_definition() is None or d.type.get_size() <= 0:
            return None
        return self.note(d.get_definition() or d)

    def link(self, a, b):
        if a and b and a != b:
            self.links.add((a, b) if a < b else (b, a))

    def call_of(self, e, depth=0):
        """the call whose result a pointer expression is (casts, parentheses and implicit conversions stripped)"""
        while e is not None and depth < 8:
            if e.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
                ks = V.kids(e)
                if len(ks) != 1:
                    return None
                e, depth = ks[0], depth + 1
                continue
            if e.kind == K.CALL_EXPR:
                r = e.referenced
                return e if r is not None and r.kind == K.FUNCTION_DECL else None
            return None
        return None

    def callee(self, e):
        c = self.call_of(e)
        return c.referenced.spelling if c is not None else None

    def allocates(self, call, vrid):
        """the call sizes a fresh object of the record (`coli_host_alloc(n * sizeof(ColiRec38))`): the cast gives it a type, it is
        not a second view of an object another view names"""
        for c in call.walk_preorder():
            if c.kind == K.TYPE_REF:
                d = V.rec_decl(c.type)
                if d is not None and V.rid_of(d) == vrid:
                    return True
        return False

    def src_node(self, e):
        """node of the value a pointer expression carries: the slot `@f:ret` of the call it is, else the record it points to"""
        g = self.callee(e)
        if g is not None:
            return "@%s:ret" % g
        while e is not None and e.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR) and len(V.kids(e)) == 1:
            e = V.kids(e)[0]
        return self.rec(e.type) if e is not None else None

    def decl(self, c):
        """a function declaration (any file): its parameters and its result are slots of the records they name"""
        for j, a in enumerate(c.get_arguments()):
            self.link("@%s:%d" % (c.spelling, j), self.rec(a.type))
        self.link("@%s:ret" % c.spelling, self.rec(c.result_type))

    def run(self):
        for c in self.tu.cursor.get_children():
            if c.kind == K.FUNCTION_DECL and c.spelling:
                self.decl(c)
        super().run()

    def flow(self, n):
        super().flow(n)
        t = n.type.get_canonical()
        if t.kind != TK.POINTER:
            return
        ks = V.kids(n)
        call = self.call_of(ks[-1]) if ks else None
        v = self.rec(t) if call is not None else None
        if v is not None and not self.allocates(call, v):
            self.link(v, "@%s:ret" % call.referenced.spelling)

    def walk(self, n, mode):
        if n.kind == K.CALL_EXPR:
            r = n.referenced
            if r is not None and r.kind == K.FUNCTION_DECL and r.spelling:
                for j, a in enumerate(n.get_arguments()):
                    if a.type.get_canonical().kind == TK.POINTER:
                        self.link("@%s:%d" % (r.spelling, j), self.src_node(a))
        super().walk(n, mode)


def per_file(job):
    path, name, argsa, argsp = job
    idx = ci.Index.create()
    res = {}
    for abi, args in (("h", argsa), ("r", argsp)):
        tu = idx.parse(path, args=args, options=0)
        ex = SibExtractor(tu, path)
        try:
            ex.run()
        except Exception as e:  # noqa: BLE001 - one odd construct must not drop the file
            return {"path": name, "error": "%s: %r" % (abi, e)}
        res[abi] = ex
    h, r = res["h"], res["r"]
    out = V.pair(name, h, r)
    out["links"] = sorted(h.links)
    return out


per_file = C.job_cached(per_file, shared=True)
