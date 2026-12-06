"""Fact collection of rawgaps_audit.py (one libclang pass per translation unit; see that script for the checks).

Kept apart so that the scan cache (tools/portable/_clang.py, `scan(cache=True)`) is keyed by this file, _clang.py,
copy_audit.py (layouts) and stack_audit.py only: editing the evaluation or the report does not re-parse the tree."""
import collections
import hashlib
import os
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import _clang as C  # noqa: E402
import _digest  # noqa: E402
from _clang import K, ci, strip  # noqa: E402
from copy_audit import COPIERS, ev_size, tinfo  # noqa: E402
from stack_audit import binop, intval, unop  # noqa: E402


def _scan_env(salt, shared=None):
    """Cache fingerprint: this file and the modules it builds on, the parse flags and the libclang in use (the command
    line of the audit does not change what one file yields)."""
    h = hashlib.sha1()
    here = Path(__file__).resolve().parent
    for name in ("rawgaps_scan.py", "_clang.py", "copy_audit.py", "stack_audit.py"):
        h.update(_digest.module_digest(here / name).encode())
    h.update(f"v{C.SCAN_CACHE_VERSION}".encode())
    lib = getattr(C, "_lib", None)
    h.update(repr((C.ARGS, str(lib), os.stat(lib).st_mtime_ns if lib else 0, str(salt))).encode())
    return h.hexdigest()


C._scan_env = _scan_env

TK = ci.TypeKind
ROOT = C.ROOT
MMU_NAMES = {"fzgx_platform_mmu_handle", "FZGX_MMU_HANDLE"}


def tcls(t):
    """'ptr', 'f', or 'i<size>' for integers/enums/bool, '?' otherwise."""
    c = t.get_canonical()
    k = c.kind
    if k in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY, TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO):
        return "ptr"
    if k == TK.BOOL:
        return "i1"
    if k == TK.ENUM or TK.CHAR_U.value <= k.value <= TK.INT128.value:
        return "i%d" % max(c.get_size(), 0)
    if k in (TK.FLOAT, TK.DOUBLE, TK.LONGDOUBLE):
        return "f"
    return "?"


def kids(c):
    return [k for k in c.get_children() if k.kind not in (K.TYPE_REF, K.UNEXPOSED_ATTR, K.NAMESPACE_REF, K.PARM_DECL)]


def peel(e):
    """Parentheses, implicit casts and C casts down to the operand (the type of every layer is lost)."""
    while e is not None and e.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
        ks = kids(e)
        if len(ks) != 1:
            break
        e = ks[0]
    return e


def where(c):
    f = c.location.file
    return (C.rel(f.name) if f else None) or (f.name if f else ""), c.location.line


def is_record(t):
    c = t.get_canonical()
    if c.kind != TK.RECORD:
        return False
    d = c.get_declaration()
    return d.kind in (K.STRUCT_DECL, K.UNION_DECL) and c.get_size() > 0


def rec_target(t):
    """The record a pointer / array / record type designates (or None)."""
    c = t.get_canonical()
    if c.kind == TK.POINTER:
        c = c.get_pointee().get_canonical()
    while c.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
        c = c.element_type.get_canonical()
    return c if is_record(c) else None


def var_key(d):
    return (d.spelling, d.location.line, d.location.column)


def is_deref(c):
    """UNARY_OPERATOR `*x` (macro-safe: the result is the pointee of the operand's pointer or array type)."""
    if c.kind != K.UNARY_OPERATOR:
        return None
    ks = kids(c)
    if len(ks) != 1:
        return None
    ct = ks[0].type.get_canonical()
    own = c.type.get_canonical()
    if ct.kind == TK.POINTER and ct.get_pointee().get_canonical() == own:
        return ks[0]
    if ct.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY) and ct.element_type.get_canonical() == own:
        return ks[0]
    return None


def is_addr(c):
    """UNARY_OPERATOR `&x`: the result points to the operand's type."""
    if c.kind != K.UNARY_OPERATOR:
        return None
    ks = kids(c)
    if len(ks) != 1:
        return None
    own = c.type.get_canonical()
    if own.kind == TK.POINTER and own.get_pointee().get_canonical() == ks[0].type.get_canonical() \
            and is_deref(c) is None:
        return ks[0]
    return None


def pointee_size(t):
    c = t.get_canonical()
    if c.kind == TK.POINTER:
        s = c.get_pointee().get_canonical().get_size()
    elif c.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
        s = c.element_type.get_canonical().get_size()
    else:
        s = 1
    return s if s > 0 else 1


# --- per-function evidence --------------------------------------------------------------------------------------

class Fn:
    def __init__(self, name):
        self.name = name
        self.params = {}        # var_key -> index
        self.binds = collections.defaultdict(list)     # var_key -> [rhs cursor]
        self.moved = set()
        self.ctypes = collections.defaultdict(dict)    # var_key -> {record key: 'callee'}: passed to a `Rec *` parameter
        self.raw = []           # (cursor, loops snapshot)
        self.calls = []
        self.derefs = []
        self.convs = []
        self.stores = []        # (lhs cursor, rhs cursor, line)
        self.loops = []         # stack of dicts


def flat(e):
    """(core, byte offset, has_var, element size of the outermost pointer) of an address expression.

    Peels casts, parentheses and `+`/`-` of a pointer (scaled by the pointee size of the operand at that level) or of an
    integer base (scale 1); the core is the first node that is none of those."""
    off, var = 0, False
    for _ in range(40):
        e = strip(e)
        if e is None:
            break
        if e.kind == K.CSTYLE_CAST_EXPR:
            ks = kids(e)
            if len(ks) != 1:
                break
            e = ks[0]
            continue
        if e.kind == K.BINARY_OPERATOR and binop(e) in ("+", "-"):
            ks = kids(e)
            if len(ks) != 2:
                break
            a, b = ks
            op = binop(e)
            ta, tb = tcls(strip(a).type), tcls(strip(b).type)
            if ta == "ptr" and tb != "ptr":
                ptr, idx, sc = a, b, pointee_size(strip(a).type)
            elif tb == "ptr" and op == "+" and ta != "ptr":
                ptr, idx, sc = b, a, pointee_size(strip(b).type)
            else:
                if intval(b) is not None:
                    ptr, idx, sc = a, b, 1
                elif intval(a) is not None and op == "+":
                    ptr, idx, sc = b, a, 1
                else:
                    var = True
                    e = a
                    continue
            v = intval(idx)
            if v is None:
                var = True
            else:
                off += (v if op == "+" else -v) * sc
            e = ptr
            continue
        break
    return e, off, var


_CUR = {"types": {}}


def tkey(t):
    return tinfo(t, _CUR["types"])


def resolve(e, fn, depth=0, seen=None):
    """({record type key: kind}, {(fn, param index)}) the expression designates; kind 'type' (an expression of a
    record pointer/array/object type) or 'local' (reached through the bindings of a local)."""
    recs, params = {}, set()
    if seen is None:
        seen = set()
    stack = [e]
    steps = 0
    while stack and steps < 60:
        steps += 1
        e = stack.pop()
        e = strip(e)
        if e is None:
            continue
        if e.kind == K.CSTYLE_CAST_EXPR:
            t = rec_target(e.type)
            if t is not None and e.type.get_canonical().kind == TK.POINTER:
                recs.setdefault(tkey(t), "type")
                continue
            ks = kids(e)
            if ks:
                stack.append(ks[0])
            continue
        t = rec_target(e.type)
        if t is not None and tcls(e.type) == "ptr" and e.kind != K.UNARY_OPERATOR:
            recs.setdefault(tkey(t), "type")
            continue
        if e.kind == K.UNARY_OPERATOR:
            a = is_addr(e)
            if a is not None:
                at = a.type.get_canonical()
                t2 = at if is_record(at) else rec_target(at)
                if t2 is not None:
                    recs.setdefault(tkey(t2), "type")
            continue            # a dereference loads what the record holds: not the record
        if e.kind in (K.BINARY_OPERATOR, K.ARRAY_SUBSCRIPT_EXPR):
            continue            # byte arithmetic moves off the record's start; an element is not its container
        if e.kind == K.DECL_REF_EXPR:
            r = e.referenced
            if r is None:
                continue
            if r.kind == K.PARM_DECL:
                if var_key(r) in fn.params:
                    params.add((fn.name, fn.params[var_key(r)]))
                # a parameter is also bound by assignments in the body
            if r.kind in (K.VAR_DECL, K.PARM_DECL):
                k = var_key(r)
                if k in seen or depth > 5:
                    continue
                seen.add(k)
                for tk_, ev_ in fn.ctypes.get(k, {}).items():
                    recs.setdefault(tk_, ev_)
                for rhs in fn.binds.get(k, ()):
                    r2, p2 = resolve(rhs, fn, depth + 1, seen)
                    for kk in r2:
                        recs.setdefault(kk, "local")
                    params |= p2
            continue
    return recs, params


# --- per-file scan ------------------------------------------------------------------------------------------------

def raw_slot(e, fn):
    """Slot of a word read through a computed address: keyed by the function and the constant retail offset."""
    ks = kids(e)
    if e.kind == K.UNARY_OPERATOR:
        core, off, var = flat(ks[0])
    else:
        core, off, var = flat(ks[0])
        v = intval(ks[1]) if len(ks) > 1 else None
        if v is None:
            var = True
        else:
            off += v * max(e.type.get_canonical().get_size(), 1)
    return ("R", fn.name, "?" if var else hex(off))


def slot_of(e, fn):
    """Key of the storage an lvalue read designates: member (record, field), global, local, parameter; None otherwise."""
    for _ in range(12):
        e = strip(e)
        if e is None:
            return None
        if e.kind == K.CSTYLE_CAST_EXPR:
            ks = kids(e)
            if len(ks) != 1:
                return None
            e = ks[0]
            continue
        if e.kind == K.ARRAY_SUBSCRIPT_EXPR:
            ks = kids(e)
            if not ks:
                return None
            if tcls(strip(ks[0]).type) == "ptr" and strip(ks[0]).type.get_canonical().kind == TK.POINTER:
                return raw_slot(e, fn)          # `((u32 *)p)[i]`: a word read through a pointer
            e = ks[0]
            continue
        if e.kind == K.UNARY_OPERATOR and is_deref(e) is not None:
            return raw_slot(e, fn)              # `*(u32 *)(p + K)`
        break
    if e is None:
        return None
    if e.kind == K.MEMBER_REF_EXPR:
        d = e.referenced
        if d is None:
            return None
        parent = d.semantic_parent
        pn = parent.spelling if parent is not None and parent.spelling else "anon@%s" % (
            parent.location.line if parent is not None else 0)
        pf = where(parent)[0] if parent is not None and not parent.spelling else ""
        return ("M", pn + pf, d.spelling)
    if e.kind == K.DECL_REF_EXPR:
        r = e.referenced
        if r is None:
            return None
        if r.kind == K.PARM_DECL:
            return ("P", fn.name, fn.params.get(var_key(r), -1))
        if r.kind == K.VAR_DECL:
            sp = r.semantic_parent
            if sp is not None and sp.kind == K.TRANSLATION_UNIT:
                return ("G", r.spelling)
            if r.storage_class == ci.StorageClass.STATIC or r.storage_class == ci.StorageClass.EXTERN:
                return ("G", r.spelling)
            return ("L", fn.name, r.spelling, var_key(r))
    return None


def slots_of(e, fn, depth=0, seen=None):
    """Slot keys an integer-valued expression is read from, following single hops through locals."""
    if seen is None:
        seen = set()
    k = slot_of(e, fn)
    if k is None:
        return []
    if k[0] != "L" or depth > 3:
        return [k]
    if k[3] in seen:
        return [k]
    seen.add(k[3])
    out = [k]
    ee = strip(e)
    while ee is not None and ee.kind in (K.CSTYLE_CAST_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
        ks = kids(ee)
        ee = strip(ks[0]) if ks else None
    if ee is not None and ee.kind == K.DECL_REF_EXPR and ee.referenced is not None:
        for rhs in fn.binds.get(var_key(ee.referenced), ()):
            out += slots_of(rhs, fn, depth + 1, seen)
    return out


def rhs_kind(e):
    """What a stored value is: 'fn' (function address), 'ptr' (a data pointer), 'handle' (FZGX_MMU_HANDLE), 'other'."""
    for _ in range(30):
        e = strip(e)
        if e is None:
            return "other"
        t = e.type.get_canonical()
        if e.kind == K.CALL_EXPR:
            if e.spelling in MMU_NAMES:
                return "handle"
            return "ptr" if t.kind == TK.POINTER else "other"
        if t.kind in (TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO):
            return "fn"
        if t.kind == TK.POINTER:
            if t.get_pointee().get_canonical().kind in (TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO):
                return "fn"
            return "ptr"
        if t.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            return "ptr"
        if e.kind in (K.CSTYLE_CAST_EXPR,) or (e.kind == K.UNARY_OPERATOR and is_addr(e) is not None):
            ks = kids(e)
            if len(ks) != 1:
                return "other"
            e = ks[0]
            continue
        if e.kind == K.BINARY_OPERATOR and binop(e) in ("+", "-"):
            ks = kids(e)
            for k in ks:
                if tcls(strip(k).type) == "ptr":
                    e = k
                    break
            else:
                return "other"
            continue
        return "other"
    return "other"


def loop_info(c):
    """Counting loop: (var key, start, bound N exclusive, step) when the condition is `v < N`/`v <= N`/`v != N`."""
    ks = kids(c)
    ci_ = None
    if c.kind == K.FOR_STMT:
        for n, k in enumerate(ks[:-1]):          # the body is the last child
            if k.kind == K.BINARY_OPERATOR and binop(k) in ("LT", "LE", "NE", "<", "<=", "!="):
                ci_ = n
                break
    elif c.kind == K.WHILE_STMT and ks and ks[0].kind == K.BINARY_OPERATOR \
            and binop(ks[0]) in ("LT", "LE", "NE", "<", "<=", "!="):
        ci_ = 0
    if ci_ is None:
        return None
    cond = ks[ci_]
    ck = kids(cond)
    if len(ck) != 2:
        return None
    lv = peel(ck[0])
    n = intval(ck[1])
    if n is None or lv is None or lv.kind != K.DECL_REF_EXPR or lv.referenced is None:
        return None
    if binop(cond) in ("LE", "<="):
        n += 1
    start, step = 0, 1
    if c.kind == K.FOR_STMT:
        init = ks[ci_ - 1] if ci_ >= 1 else None
        if init is not None:
            cands = [init] + list(init.get_children())
            for x in cands:
                if x.kind == K.VAR_DECL and x.spelling == lv.spelling:
                    ik = kids(x)
                    s0 = intval(ik[-1]) if ik else None
                    start = s0 if s0 is not None else 0
                elif x.kind == K.BINARY_OPERATOR and binop(x) in ("=", "Assign"):
                    kk = kids(x)
                    p0 = peel(kk[0]) if len(kk) == 2 else None
                    if p0 is not None and p0.kind == K.DECL_REF_EXPR and p0.spelling == lv.spelling:
                        s0 = intval(kk[1])
                        start = s0 if s0 is not None else 0
        inc = ks[ci_ + 1] if ci_ + 1 < len(ks) - 1 else None
        if inc is not None and inc.kind == K.COMPOUND_ASSIGNMENT_OPERATOR:
            kk = kids(inc)
            st = intval(kk[1]) if len(kk) == 2 else None
            step = st if st else 1
    return (var_key(lv.referenced), start, n, step)


def index_form(idx, loops):
    """(const, None) for a constant index; (None, (loop, add)) for `loopvar [+ c]`; (None, None) otherwise."""
    v = intval(idx)
    if v is not None:
        return v, None
    e = peel(idx)
    add = 0
    if e is not None and e.kind == K.BINARY_OPERATOR and binop(e) in ("+", "-", "Add", "Sub"):
        ck = kids(e)
        c0 = intval(ck[1]) if len(ck) == 2 else None
        if c0 is not None:
            add = c0 if binop(e) in ("+", "Add") else -c0
            e = peel(ck[0])
    if e is not None and e.kind == K.DECL_REF_EXPR and e.referenced is not None:
        for lp in reversed(loops):
            if lp["var"] == var_key(e.referenced):
                return None, (lp, add)
    return None, None


def raw_elem_ok(t):
    """The element type of a raw access: integer of at most 4 bytes, float or double (a host-sized stride would not be
    a retail offset)."""
    tc = tcls(t)
    if tc == "f":
        return True
    return tc in ("i1", "i2", "i4")


def per_file(tu, path):
    out = {"path": C.rel(path) or path, "types": {}, "raw": [], "win": [], "argflow": [], "conv": [], "stores": [],
           "blob": [], "uses": [], "pcast": []}
    _CUR["types"] = out["types"]

    def walk(c, fn, loops, par=None):
        k = c.kind
        if k == K.VAR_DECL:
            ik = [x for x in kids(c) if x.kind != K.INIT_LIST_EXPR]
            if ik and c.type.get_canonical().kind not in (TK.CONSTANTARRAY, TK.RECORD):
                fn.binds[var_key(c)].append(ik[-1])
        elif k == K.BINARY_OPERATOR and binop(c) in ("=", "Assign"):
            kk = kids(c)
            if len(kk) == 2:
                l = peel(kk[0])
                if l is not None and l.kind == K.DECL_REF_EXPR and l.referenced is not None and \
                        l.referenced.kind in (K.VAR_DECL, K.PARM_DECL):
                    fn.binds[var_key(l.referenced)].append(kk[1])
                    core, off, var = flat(kk[1])
                    if core is not None and core.kind == K.DECL_REF_EXPR and core.referenced is not None \
                            and var_key(core.referenced) == var_key(l.referenced) and (off != 0 or var):
                        fn.moved.add(var_key(l.referenced))      # `p = (u8 *)p + K`: the variable walks the object
                fn.stores.append((kk[0], kk[1]))
        elif k == K.COMPOUND_ASSIGNMENT_OPERATOR:
            kk = kids(c)
            l = peel(kk[0]) if kk else None
            if l is not None and l.kind == K.DECL_REF_EXPR and l.referenced is not None:
                fn.moved.add(var_key(l.referenced))
        elif k == K.UNARY_OPERATOR:
            kk = kids(c)
            l = peel(kk[0]) if kk else None
            if l is not None and l.kind == K.DECL_REF_EXPR and l.referenced is not None and \
                    l.referenced.kind in (K.VAR_DECL, K.PARM_DECL) and tcls(l.type) in ("ptr", "i1", "i2", "i4", "i8") \
                    and l.type.get_canonical().kind not in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
                if unop(c) in ("++", "--", "post++", "post--") or is_addr(c) is not None:
                    fn.moved.add(var_key(l.referenced))
            d = is_deref(c)
            if d is not None and tcls(c.type) != "ptr":
                fn.derefs.append((c, list(loops), par))
        elif k == K.ARRAY_SUBSCRIPT_EXPR:
            fn.raw.append((c, list(loops)))
        elif k == K.CALL_EXPR:
            fn.calls.append((c, list(loops)))
            ref = c.referenced
            if ref is not None and ref.kind == K.FUNCTION_DECL:
                for pa, aa in zip(ref.get_arguments(), c.get_arguments()):
                    rt = rec_target(pa.type) if tcls(pa.type) == "ptr" else None
                    a0 = peel(aa)
                    if rt is not None and a0 is not None and a0.kind == K.DECL_REF_EXPR and a0.referenced is not None \
                            and a0.referenced.kind in (K.VAR_DECL, K.PARM_DECL) and rec_target(a0.type) is None:
                        fn.ctypes[var_key(a0.referenced)].setdefault(tkey(rt), "callee")
        elif k in (K.CSTYLE_CAST_EXPR, K.UNEXPOSED_EXPR):
            t = c.type.get_canonical()
            if k == K.CSTYLE_CAST_EXPR and t.kind == TK.POINTER and fn.params:
                rt = rec_target(t)
                kk = kids(c)
                a0 = peel(kk[0]) if len(kk) == 1 else None
                if rt is not None and a0 is not None and a0.kind == K.DECL_REF_EXPR and a0.referenced is not None \
                        and a0.referenced.kind == K.PARM_DECL and var_key(a0.referenced) in fn.params:
                    out["pcast"].append({"fn": fn.name, "i": fn.params[var_key(a0.referenced)], "rec": tkey(rt)})
            if t.kind == TK.POINTER and t.get_pointee().get_canonical().kind in (TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO):
                if len(kids(c)) == 1:
                    fn.convs.append(c)
        if k in (K.FOR_STMT, K.WHILE_STMT):
            li = loop_info(c)
            if li is not None:
                loops = loops + [{"var": li[0], "start": li[1], "n": li[2], "step": li[3]}]
        for ch in c.get_children():
            walk(ch, fn, loops, par if k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR) else k)

    def site_of(c, fn, core, off, var, esz, recs, params):
        f, line = where(c)
        moved = core is not None and core.kind == K.DECL_REF_EXPR and core.referenced is not None \
            and var_key(core.referenced) in fn.moved
        return {"file": f, "line": line, "fn": fn.name, "esz": esz, "off": off, "var": var, "recs": recs,
                "params": sorted(params), "moved": moved,
                "base": var_key(core.referenced) if core is not None and core.kind == K.DECL_REF_EXPR
                and core.referenced is not None else None}

    def finish(fn):
        fname = fn.name
        for c, loops in fn.raw:
            ks = kids(c)
            if len(ks) != 2 or not raw_elem_ok(c.type):
                continue
            base, idx = ks
            core, off, var = flat(base)
            if core is None or var:
                continue
            recs, params = resolve(core, fn)
            if not recs and not params and not (core.kind == K.DECL_REF_EXPR and core.referenced is not None
                                                 and core.referenced.kind in (K.VAR_DECL, K.PARM_DECL)):
                continue
            esz = max(c.type.get_canonical().get_size(), 1)
            const, lp = index_form(idx, loops)
            s = site_of(c, fn, core, off, var, esz, recs, params)
            if const is not None:
                s.update(form="sub", K=off + const * esz)
                out["raw"].append(s)
            elif lp is not None and lp[0]["step"] == 1:
                s.update(form="loop", N=lp[0]["n"], start=lp[0]["start"], add=lp[1])
                out["win"].append(s)
        for c, loops, par in fn.derefs:
            d = is_deref(c)
            t = c.type.get_canonical()
            core, off, var = flat(d)
            if core is None or var:
                continue
            recs, params = resolve(core, fn)
            if not recs and not params and not (core.kind == K.DECL_REF_EXPR and core.referenced is not None
                                                 and core.referenced.kind in (K.VAR_DECL, K.PARM_DECL)):
                continue
            s = site_of(c, fn, core, off, var, max(t.get_size(), 1), recs, params)
            if t.kind == TK.RECORD and is_record(t):
                if par in (K.MEMBER_REF_EXPR, K.UNARY_OPERATOR, K.ARRAY_SUBSCRIPT_EXPR):
                    continue                    # a view (`(*(V *)p).member`, `&*(V *)p`), not a whole-struct copy
                bk = tkey(t)
                if set(recs) == {bk}:
                    continue                    # the object's own type: a typed access
                s.update(form="blob", blob=bk, K=off)
                out["blob"].append(s)
            elif raw_elem_ok(t):
                s.update(form="deref", K=off)
                out["raw"].append(s)
        wanted = {s["base"] for s in out["raw"] + out["win"] + out["blob"] if s["fn"] == fname and s.get("base")}
        for c, loops in fn.calls:
            callee = c.spelling
            ref = c.referenced
            f, line = where(c)
            if wanted:
                for i, a in enumerate(c.get_arguments()):
                    a0 = peel(a)
                    if a0 is not None and a0.kind == K.DECL_REF_EXPR and a0.referenced is not None \
                            and var_key(a0.referenced) in wanted:
                        out["uses"].append({"file": f, "fn": fname, "var": var_key(a0.referenced), "callee": callee, "i": i})
            pnames = [a.spelling for a in ref.get_arguments()] if ref is not None and ref.kind == K.FUNCTION_DECL else []
            ents, consts = [], []
            for i, a in enumerate(c.get_arguments()):
                r, p = resolve(a, fn)
                v, host = ev_size(a)
                if v is not None and not host and v >= 8:
                    consts.append((i, v))
                if r or p:
                    ents.append({"i": i, "recs": r, "params": sorted(p)})
            if callee and ref is not None and ref.kind == K.FUNCTION_DECL:
                for e in ents:
                    out["argflow"].append({"callee": callee, "i": e["i"], "recs": e["recs"], "params": e["params"]})
            if consts and ents and callee not in COPIERS:
                out["win"].append({"form": "call", "file": f, "line": line, "fn": fname, "callee": callee, "args": ents,
                                   "consts": consts, "pnames": pnames})
        seen_conv = set()
        for c in fn.convs:
            inner = strip(kids(c)[0])
            if inner is None:
                continue
            tc = tcls(inner.type)
            if not tc.startswith("i") or int(tc[1:]) >= 8 or int(tc[1:]) == 0:
                continue
            if inner.kind not in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR, K.DECL_REF_EXPR, K.UNARY_OPERATOR):
                continue
            if inner.kind == K.DECL_REF_EXPR and (inner.referenced is None or
                                                    inner.referenced.kind not in (K.VAR_DECL, K.PARM_DECL)):
                continue
            if inner.kind == K.UNARY_OPERATOR and is_deref(inner) is None:
                continue
            f, line = where(c)
            sl = slots_of(inner, fn)
            if not sl:
                continue
            key = (f, line, sl[0])
            if key in seen_conv:
                continue
            seen_conv.add(key)
            out["conv"].append({"file": f, "line": line, "fn": fname, "slots": sl, "sz": int(tc[1:])})
        for lhs, rhs in fn.stores:
            lt = tcls(lhs.type)
            if not lt.startswith("i") or int(lt[1:]) >= 8 or int(lt[1:]) == 0:
                continue
            sk = slot_of(lhs, fn)
            if sk is None or sk[0] in ("L", "P"):
                continue
            f, line = where(lhs)
            out["stores"].append({"slot": sk, "kind": rhs_kind(rhs), "file": f, "line": line, "fn": fname})

    sys.setrecursionlimit(20000)
    for c in tu.cursor.get_children():
        loc = c.location.file
        if loc is None or not (loc.name == path or (C.rel(loc.name) or "").startswith(("src/", "include/"))):
            continue
        if c.kind == K.FUNCTION_DECL and c.is_definition():
            fn = Fn(c.spelling)
            for i, p in enumerate(c.get_arguments()):
                fn.params[var_key(p)] = i
                rt = rec_target(p.type) if tcls(p.type) == "ptr" else None
                if rt is not None:
                    out["pcast"].append({"fn": fn.name, "i": i, "rec": tkey(rt)})
            for b in c.get_children():
                if b.kind == K.COMPOUND_STMT:
                    walk(b, fn, [])
            finish(fn)
    return out
