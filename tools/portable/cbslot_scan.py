"""Fact collection of cbslot_audit.py (one libclang pass per translation unit; see that script for the checks).

Kept apart so that the scan cache (_clang.py, `scan(cache=True)`) is keyed by this file and the modules it builds on: editing the
report does not re-parse the tree. Helpers come from rawgaps_scan (kids, tcls, peel, is_deref, where, var_key) and stack_audit
(intval, binop). Importing rawgaps_scan replaces C._scan_env by the hash of its own module list; it is replaced again below with a
list that contains this file.

Per function DEFINITION of the file (host parse: the `#ifdef __MWERKS__` branches are not seen):
  params   [{name, cls, size}]            cls: 'ptr', 'f', 'i<size>', '?'
  stores   [{p, w, ptrval, handle, line}]  `*(T *)P = v`, `((T *)P)[i] = v`, through a parameter P or a local alias of it (`T *q = (T *)P`):
                                           w = sizeof(T), ptrval = the stored value is a pointer (or a cast of one) and not an FZGX_MMU_HANDLE
  loads    [{p|v, w, line}]                the same deref read, keyed by parameter index (p) or by a variable name (v)
  calls    [{callee|None, shape, args: [{k, kind, p|v|name, w, line}]}]
                                           an argument that is a parameter / alias of one (`p`), a pointer variable (`v`, w = its pointee size) or `&obj`
                                           (`a`, w = sizeof(obj)); casts to integers (`(uptr)data`) are peeled
  addr     True when the function's address is taken (not called) anywhere in the file
"""
import hashlib
import os
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import _clang as C  # noqa: E402
import _digest  # noqa: E402
from _clang import K, ci  # noqa: E402
from rawgaps_scan import is_deref, kids, peel, tcls, var_key, where  # noqa: E402
from stack_audit import BINOPS, intval  # noqa: E402

sys.setrecursionlimit(20000)
TK = ci.TypeKind


def _scan_env(salt, shared=None):
    h = hashlib.sha1()
    here = Path(__file__).resolve().parent
    for name in ("cbslot_scan.py", "rawgaps_scan.py", "_clang.py", "copy_audit.py", "stack_audit.py"):
        h.update(_digest.module_digest(here / name).encode())
    h.update(f"v{C.SCAN_CACHE_VERSION}".encode())
    lib = getattr(C, "_lib", None)
    h.update(repr((C.ARGS, str(lib), os.stat(lib).st_mtime_ns if lib else 0, str(salt))).encode())
    return h.hexdigest()


C._scan_env = _scan_env

ASSIGN_OPS = {"=", "+=", "-=", "|=", "&=", "^=", "<<=", ">>=", "*="}


def binop(c):
    try:
        return BINOPS.get(c.binary_operator.name, c.binary_operator.name)
    except Exception:
        return None


def pointee_size(t):
    c = t.get_canonical()
    if c.kind == TK.POINTER:
        p = c.get_pointee().get_canonical()
        return p.get_size() if p.kind not in (TK.VOID, TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO, TK.RECORD) else 0
    return 0


class Fn:
    def __init__(self, c, path):
        self.c = c
        self.info = dict(name=c.spelling, file=where(c)[0], line=c.location.line, params=[], stores=[], loads=[], calls=[], addr=False)
        self.alias = {}          # var_key -> parameter index
        self.pidx = {}           # parameter var_key -> index
        for j, a in enumerate(c.get_arguments()):
            self.info["params"].append(dict(name=a.spelling, cls=tcls(a.type), size=max(a.type.get_canonical().get_size(), 0)))
            self.pidx[var_key(a)] = j

    # --- roots ---
    def root(self, e):
        """('p', j) for a parameter or an alias of one (a constant offset or an element index on it keeps the root), ('v', name, w) for another
        pointer variable, ('a', name, w) for `&obj`, None otherwise."""
        e = peel(e)
        if e is None:
            return None
        if e.kind == K.DECL_REF_EXPR and e.referenced is not None:
            d = e.referenced
            if d.kind in (K.PARM_DECL, K.VAR_DECL):
                k = var_key(d)
                if k in self.pidx:
                    return ("p", self.pidx[k])
                if k in self.alias:
                    return ("p", self.alias[k])
                t = tcls(d.type)
                if t == "ptr":
                    return ("v", d.spelling, pointee_size(d.type))
            return None
        if e.kind == K.BINARY_OPERATOR and binop(e) in ("+", "-"):
            ks = kids(e)
            if len(ks) == 2 and intval(ks[1]) is not None:
                return self.root(ks[0])
            return None
        if e.kind == K.UNARY_OPERATOR:
            ks = kids(e)
            if len(ks) == 1 and e.type.get_canonical().kind == TK.POINTER:
                inner = peel(ks[0])
                # a plain variable only: `&s->member` can be a view over the member and its neighbours (a u64 over two words)
                if inner is not None and e.type.get_canonical().get_pointee().get_canonical() == inner.type.get_canonical() \
                        and inner.kind == K.DECL_REF_EXPR:
                    sp = inner.type.spelling
                    pk = inner.type.get_canonical().kind == TK.POINTER or bool(re.search(r"\b(?:uptr|sptr|intptr_t|uintptr_t)\b", sp))
                    return ("a", self.name_of(inner), max(inner.type.get_canonical().get_size(), 0), pk)
        return None

    @staticmethod
    def name_of(e):
        e = peel(e)
        while e is not None and e.kind in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
            ks = kids(e)
            e = peel(ks[0]) if ks else None
        return e.spelling if e is not None and e.kind == K.DECL_REF_EXPR else "?"

    def deref_target(self, c):
        """(base expression, width) of a `*X` / `X[i]` whose X is a pointer: the width is the pointee of X's type AS CAST (the outermost
        pointer type of the operand before peeling), 0 for a record or void pointee."""
        if c.kind == K.ARRAY_SUBSCRIPT_EXPR:
            ks = kids(c)
            if len(ks) != 2:
                return None
            base = ks[0]
        else:
            base = is_deref(c)
            if base is None:
                return None
        t = base.type.get_canonical()
        if t.kind == TK.POINTER:
            p = t.get_pointee().get_canonical()
        elif t.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            p = t.element_type.get_canonical()
        else:
            return None
        if p.kind in (TK.RECORD, TK.VOID, TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO):
            return None
        # a pointer-typed access: the pointee is a pointer, or the integer typedef that holds an address (`uptr`, `sptr`)
        try:
            spelled = base.type.get_pointee().spelling if t.kind == TK.POINTER else base.type.element_type.spelling
        except Exception:
            spelled = ""
        pk = p.kind == TK.POINTER or bool(re.search(r"\b(?:uptr|sptr|intptr_t|uintptr_t)\b", spelled))
        return base, max(p.get_size(), 0), pk

    def ptr_valued(self, e):
        """(ptrval, handle): the stored value is a pointer (or an integer cast of one), and whether it went through an MMU handle macro."""
        txt = ""
        try:
            txt = " ".join(t.spelling for t in e.get_tokens())
        except Exception:
            pass
        handle = "FZGX_MMU_HANDLE" in txt or "fzgx_platform_mmu_handle" in txt or "FZGX_MMU_ADDR" in txt
        x = peel(e)
        # casts may hide a call: look through the first call to a handle function
        if x is not None and x.kind == K.CALL_EXPR and x.spelling in ("fzgx_platform_mmu_handle", "fzgx_platform_mmu_address"):
            return False, True
        return (x is not None and tcls(x.type) == "ptr" and x.kind != K.INTEGER_LITERAL), handle

    # --- walk ---
    def walk(self, c, lhs=False, store_rhs=None):
        k = c.kind
        if k == K.VAR_DECL:
            init = [x for x in kids(c)]
            for i in init:
                r = self.root(i) if tcls(c.type) == "ptr" else None
                if r is not None and r[0] == "p":
                    self.alias[var_key(c)] = r[1]
        if k in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR):
            ks = kids(c)
            op = binop(c)
            if len(ks) == 2 and op in ASSIGN_OPS:
                lhs_expr = peel(ks[0]) if ks[0].kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR) else ks[0]
                if lhs_expr is not None and lhs_expr.kind == K.DECL_REF_EXPR and tcls(lhs_expr.type) == "ptr" and op == "=":
                    r = self.root(ks[1])
                    d = lhs_expr.referenced
                    if r is not None and r[0] == "p" and d is not None:
                        self.alias[var_key(d)] = r[1]
                self.walk(ks[0], lhs=True, store_rhs=ks[1])
                self.walk(ks[1])
                return
        if k in (K.UNARY_OPERATOR, K.ARRAY_SUBSCRIPT_EXPR):
            dt = self.deref_target(c)
            if dt is not None:
                base, w, pk = dt
                r = self.root(base)
                if r is not None and w:
                    line = c.location.line
                    if lhs and store_rhs is not None:
                        pv, hd = self.ptr_valued(store_rhs)
                        if r[0] == "p":
                            self.info["stores"].append(dict(p=r[1], w=w, pk=pk, ptrval=pv, handle=hd, line=line))
                        else:
                            self.info["stores"].append(dict(v=r[1], w=w, pk=pk, ptrval=pv, handle=hd, line=line))
                    elif not lhs:
                        if r[0] == "p":
                            self.info["loads"].append(dict(p=r[1], w=w, pk=pk, line=line))
                        elif r[0] == "v":
                            self.info["loads"].append(dict(v=r[1], w=w, pk=pk, line=line))
        if k == K.CALL_EXPR:
            self.call(c)
            return
        if k == K.DECL_REF_EXPR and c.referenced is not None and c.referenced.kind == K.FUNCTION_DECL:
            self.info.setdefault("refs", set()).add(c.referenced.spelling)   # a function named outside a call position
        wrap = k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR)
        for x in c.get_children():
            if x.kind in (K.TYPE_REF, K.PARM_DECL):
                continue
            self.walk(x, lhs if wrap else False, store_rhs if wrap else None)

    def call(self, c):
        ks = [x for x in c.get_children() if x.kind != K.TYPE_REF]
        if not ks:
            return
        callee_e = peel(ks[0])
        callee = None
        if callee_e is not None and callee_e.kind == K.DECL_REF_EXPR and callee_e.referenced is not None \
                and callee_e.referenced.kind == K.FUNCTION_DECL:
            callee = callee_e.referenced.spelling
        else:
            self.walk(ks[0])
        args = ks[1:]
        rec = dict(callee=callee, shape=tuple(tcls(a.type) for a in args), nargs=len(args), line=c.location.line, args=[])
        for k, a in enumerate(args):
            r = self.root(a)
            if r is not None:
                d = dict(k=k, kind=r[0], line=a.location.line)
                if r[0] == "p":
                    d["p"] = r[1]
                else:
                    d["v"], d["w"] = r[1], r[2]
                    d["pk"] = r[3] if len(r) > 3 else False
                rec["args"].append(d)
            self.walk(a)
        self.info["calls"].append(rec)


def per_file(tu, path):
    out = dict(path=path, funcs=[], addr=[], errors=sum(1 for d in tu.diagnostics if d.severity >= 3))
    refs = set()
    for c in tu.cursor.get_children():
        f = c.location.file
        if f is None or C.rel(f.name) is None:
            continue
        if c.kind == K.FUNCTION_DECL and c.is_definition():
            fn = Fn(c, path)
            body = [x for x in c.get_children() if x.kind == K.COMPOUND_STMT]
            for b in body:
                fn.walk(b)
            info = fn.info
            refs |= info.pop("refs", set()) - {info["name"]}
            out["funcs"].append(info)
        elif c.kind == K.VAR_DECL:
            def scan(x):
                if x.kind == K.DECL_REF_EXPR and x.referenced is not None and x.referenced.kind == K.FUNCTION_DECL:
                    refs.add(x.referenced.spelling)
                for y in x.get_children():
                    scan(y)
            scan(c)
    out["addr"] = sorted(refs)
    return out
