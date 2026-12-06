"""Fact collection of ptrwalk_audit.py (one libclang pass per translation unit; see that script for the checks).

Kept apart so that the scan cache (_clang.py, `scan(cache=True)`) is keyed by this file and the modules it builds on:
editing the report does not re-parse the tree.

Helpers are imported from rawgaps_scan (kids, tcls, peel, is_deref, where, var_key), copy_audit (layout, retail
layouts) and stack_audit (intval, binop, unop). Importing rawgaps_scan replaces C._scan_env with the hash of its own
module list; it is replaced again below with a list that contains this file."""
import collections
import hashlib
import os
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import _clang as C  # noqa: E402
import _digest  # noqa: E402
from _clang import K, ci, strip  # noqa: E402
from copy_audit import is_ptrlike_type, layout  # noqa: E402
from rawgaps_scan import is_addr, is_deref, kids, tcls, var_key, where  # noqa: E402
from stack_audit import BINOPS, intval, unop  # noqa: E402
from stride_audit import cvalue  # noqa: E402

sys.setrecursionlimit(20000)

_OPS = dict(BINOPS, Mul="*", Div="/", Rem="%", Shl="<<", Shr=">>", EQ="==", NE="!=", LT="<", GT=">", LE="<=", GE=">=",
            And="&", Or="|", Xor="^")


def binop(c):
    """Operator spelling of a BINARY_OPERATOR / COMPOUND_ASSIGNMENT_OPERATOR cursor (stack_audit.binop knows only
    some of them)."""
    try:
        return _OPS.get(c.binary_operator.name, c.binary_operator.name)
    except Exception:
        return None


def _scan_env(salt, shared=None):
    """Cache fingerprint: this file and the modules it builds on, the parse flags and the libclang in use."""
    h = hashlib.sha1()
    here = Path(__file__).resolve().parent
    for name in ("ptrwalk_scan.py", "rawgaps_scan.py", "_clang.py", "copy_audit.py", "stack_audit.py",
                 "stride_audit.py"):
        h.update(_digest.module_digest(here / name).encode())
    h.update(f"v{C.SCAN_CACHE_VERSION}".encode())
    lib = getattr(C, "_lib", None)
    h.update(repr((C.ARGS, str(lib), os.stat(lib).st_mtime_ns if lib else 0, str(salt))).encode())
    return h.hexdigest()


C._scan_env = _scan_env

TK = ci.TypeKind
INT_KINDS = {TK.CHAR_U, TK.UCHAR, TK.CHAR_S, TK.SCHAR, TK.USHORT, TK.SHORT, TK.UINT, TK.INT, TK.ULONG, TK.LONG,
             TK.ULONGLONG, TK.LONGLONG}
PTRISH = (TK.POINTER, TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO)
ARRAYS = (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY)
# name -> index of the size argument (the allocators of ptralloc_audit / lp64_audit)
ALLOCATORS = {"fn_1_4630": 1, "fn_1_45D0": 1, "OSAllocFromArenaLo": 0, "OSAllocFromArenaHi": 0, "OSAllocFromHeap": 1,
              "malloc": 0, "ARAlloc": 0, "mwsfcre_Alloc": 0}
# name -> (pointer argument, size argument)
BLOCKOPS = {"memset": (0, 2), "memcpy": (0, 2), "memmove": (0, 2), "__memcpy": (0, 2), "fn_80008BEC": (0, 2),
            "fn_80008BA8": (0, 2), "fn_800791E8": (0, 2), "fn_800794F0": (0, 2), "bzero": (0, 1),
            "DCFlushRange": (0, 1), "DCStoreRange": (0, 1), "DCInvalidateRange": (0, 1), "DCZeroRange": (0, 1)}
CMP_OPS = {"==", "!=", "<", ">", "<=", ">="}


# --- types --------------------------------------------------------------------------------------------------------

def unwrap(t):
    """Drop elaboration and typedefs of an aggregate-like type down to a pointer/array/record, keeping the typedef
    names of the element type (`uptr *` stays `uptr`)."""
    for _ in range(12):
        if t.kind == TK.ELABORATED:
            t = t.get_named_type()
        elif t.kind == TK.TYPEDEF and not is_ptrlike_type(t):
            t = t.get_declaration().underlying_typedef_type
        else:
            break
    return t


def elt_cls(t):
    """Class of one element of type t on the host: 'ptr' (pointer, function pointer, uptr/sptr), 'w32' (4-byte
    integer: u32, s32, int), 'w8' (byte), 'o' (anything else)."""
    c = t.get_canonical()
    if c.kind in PTRISH:
        return "ptr"
    sz = c.get_size()
    if c.kind in INT_KINDS or c.kind == TK.ENUM:
        if sz == 8 and is_ptrlike_type(t):
            return "ptr"
        if sz == 4:
            return "w32"
        if sz == 1:
            return "w8"
    return "o"


def base_cls(t):
    """Element class of a pointer / array type, or None when t is neither (or points to void / a record)."""
    u = unwrap(t)
    if u.kind == TK.POINTER:
        e = u.get_pointee()
    elif u.kind in ARRAYS:
        e = u.element_type
    else:
        return None
    cl = elt_cls(e)
    return None if cl == "o" else cl


def uptr_elt(t):
    """The elements of a pointer/array type are `uptr`/`sptr` integers (often plain words: weaker evidence than a
    real pointer type)."""
    u = unwrap(t)
    e = u.get_pointee() if u.kind == TK.POINTER else u.element_type if u.kind in ARRAYS else None
    return e is not None and e.get_canonical().kind in INT_KINDS


def is_byteptr(t):
    """Pointer to void / char / u8 / s8 (byte offsets)."""
    c = t.get_canonical()
    if c.kind != TK.POINTER:
        return False
    p = c.get_pointee().get_canonical()
    return p.kind == TK.VOID or (p.kind in INT_KINDS and p.get_size() == 1)


def has_sizeof(e):
    for n in e.walk_preorder():
        if n.kind == K.CXX_UNARY_EXPR:
            return True
    return False


def peelc(e):
    """Parentheses, implicit casts and C casts down to the operand."""
    for _ in range(30):
        e = strip(e)
        if e is None or e.kind != K.CSTYLE_CAST_EXPR:
            return e
        ks = kids(e)
        if len(ks) != 1:
            return e
        e = ks[0]
    return e


def cval_of(e):
    v = intval(e)
    if v is None:
        v = cvalue(e)
    return v


# --- stride-4 evidence ------------------------------------------------------------------------------------------

class Fn:
    def __init__(self, name):
        self.name = name
        self.binds = collections.defaultdict(list)     # var_key -> [rhs cursor]
        self.step4 = {}                                # var_key -> text: v += 4, v = v + 4, v++ (counted as stride 4)
        self.walkers = {}                              # var_key -> loop-step hint


def dref_key(e):
    """var_key of a DECL_REF to a local variable or parameter, else None."""
    e = strip(e)
    if e is not None and e.kind == K.DECL_REF_EXPR:
        r = e.referenced
        if r is not None and r.kind in (K.VAR_DECL, K.PARM_DECL):
            sp = r.semantic_parent
            if r.kind == K.PARM_DECL or (sp is not None and sp.kind != K.TRANSLATION_UNIT
                                         and r.storage_class not in (ci.StorageClass.STATIC, ci.StorageClass.EXTERN)):
                return var_key(r)
    return None


def prepass(fdecl):
    fn = Fn(fdecl.spelling)
    for n in fdecl.walk_preorder():
        k = n.kind
        if k == K.VAR_DECL and n.semantic_parent is not None and n.semantic_parent.kind != K.TRANSLATION_UNIT:
            init = [c for c in kids(n) if c.kind.is_expression()]
            if init:
                fn.binds[var_key(n)].append(init[-1])
        elif k == K.BINARY_OPERATOR and binop(n) == "=":
            ks = kids(n)
            if len(ks) == 2:
                vk = dref_key(ks[0])
                if vk is not None:
                    fn.binds[vk].append(ks[1])
                    r = peelc(ks[1])
                    if r is not None and r.kind == K.BINARY_OPERATOR and binop(r) == "+":
                        a, b = kids(r)
                        if dref_key(a) == vk and cval_of(b) == 4 or dref_key(b) == vk and cval_of(a) == 4:
                            fn.step4[vk] = "v = v + 4"
        elif k == K.COMPOUND_ASSIGNMENT_OPERATOR and binop(n) in ("+=", "-="):
            ks = kids(n)
            if len(ks) == 2:
                vk = dref_key(ks[0])
                if vk is not None and not has_sizeof(ks[1]) and cval_of(ks[1]) == 4:
                    fn.step4[vk] = "v " + binop(n) + " 4"
    return fn


def scaled4(e, fn, depth=0, seen=None):
    """Description of the stride-4 evidence in an offset expression (`k * 4`, `k << 2`, a sum containing one, a local
    bound only to such forms or stepped by 4), or None. Terms with sizeof are host-sized: no evidence."""
    e = strip(e)
    if e is None or depth > 4:
        return None
    if has_sizeof(e):
        return None
    if cval_of(e) is not None:
        return None
    k = e.kind
    if k == K.CSTYLE_CAST_EXPR:
        ks = kids(e)
        return scaled4(ks[0], fn, depth, seen) if len(ks) == 1 else None
    if k == K.BINARY_OPERATOR:
        op = binop(e)
        ks = kids(e)
        if len(ks) != 2:
            return None
        a, b = ks
        if op == "*":
            if cval_of(a) == 4 and cval_of(b) is None:
                return "4 * x"
            if cval_of(b) == 4 and cval_of(a) is None:
                return "x * 4"
        elif op == "<<":
            if cval_of(b) == 2 and cval_of(a) is None:
                return "x << 2"
        elif op in ("+", "-"):
            return scaled4(a, fn, depth + 1, seen) or scaled4(b, fn, depth + 1, seen)
        return None
    if k == K.DECL_REF_EXPR:
        vk = dref_key(e)
        if vk is None:
            return None
        if vk in fn.step4:
            return "%s (%s)" % (e.spelling, fn.step4[vk])
        seen = seen or set()
        if vk in seen:
            return None
        seen.add(vk)
        for rhs in fn.binds.get(vk, ()):
            d = scaled4(rhs, fn, depth + 1, seen)
            if d:
                return "%s = %s" % (e.spelling, d)
    return None


# --- naming of a base / sinks -----------------------------------------------------------------------------------

def anon_name(decl):
    """Stable name of an anonymous record: a hash of its member names (no path, no line number)."""
    names = "|".join(f.spelling for f in decl.type.get_canonical().get_fields())
    return "anon#" + hashlib.sha1(names.encode()).hexdigest()[:8]


def tname(t):
    """Canonical spelling of a type without the `(unnamed struct at /path:L:C)` form."""
    sp = t.get_canonical().spelling
    if "(unnamed" in sp or "(anonymous" in sp:
        return anon_name(t.get_canonical().get_declaration())
    return sp


def fkey(f):
    """(record spelling, field) of a field declaration (anonymous records by their member names)."""
    parent = f.semantic_parent
    pn = parent.spelling if parent is not None and parent.spelling and "(unnamed" not in parent.spelling \
        and "(anonymous" not in parent.spelling else anon_name(parent) if parent is not None else "?"
    return (pn, f.spelling)


def core_desc(e):
    """Stable name of a base expression (no line numbers)."""
    for _ in range(8):
        e = strip(e)
        if e is None:
            return "?"
        if e.kind == K.MEMBER_REF_EXPR:
            d = e.referenced
            return "%s.%s" % (fkey(d)[0], d.spelling) if d is not None else "member"
        if e.kind == K.DECL_REF_EXPR:
            return e.spelling
        if e.kind == K.ARRAY_SUBSCRIPT_EXPR:
            ks = kids(e)
            return core_desc(ks[0]) + "[]" if ks else "?"
        if e.kind == K.CALL_EXPR:
            return "%s()" % e.spelling
        if e.kind == K.UNARY_OPERATOR and is_addr(e) is not None:
            ks = kids(e)
            return "&" + core_desc(ks[0]) if ks else "?"
        ks = kids(e)
        if len(ks) == 1:
            e = ks[0]
            continue
        return e.kind.name.lower()
    return "?"


def fzgx_text(c):
    """The access is written with an FZGX_* accessor macro (host-aware by construction)."""
    try:
        for t in c.get_tokens():
            if t.spelling.startswith("FZGX_"):
                return True
    except Exception:
        pass
    return False


def sink_of(anc, node, want_ptr):
    """What the value loaded/stored through `node` (an lvalue expression: deref or subscript) is used for.
    Returns (kind, store?)."""
    ch = node
    i = len(anc) - 1
    while i >= 0 and anc[i].kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
        ch = anc[i]
        i -= 1
    if i < 0:
        return "use"
    p = anc[i]
    pk = p.kind
    pks = kids(p)
    if pk == K.BINARY_OPERATOR and binop(p) == "=" and pks and (pks[0] == ch or pks[0].extent == ch.extent):
        return "store"
    if pk == K.COMPOUND_ASSIGNMENT_OPERATOR and pks and pks[0].extent == ch.extent:
        return "store"
    if pk == K.UNARY_OPERATOR:
        if is_deref(p) is not None:
            return "deref"
        op = unop(p)
        if op in ("++", "--", "post++", "post--"):
            return "store"
        return "use"
    if pk in (K.MEMBER_REF_EXPR,):
        return "deref"
    if pk == K.ARRAY_SUBSCRIPT_EXPR and pks and pks[0].extent == ch.extent:
        return "deref"
    if pk == K.CALL_EXPR:
        return "call"
    if pk == K.CSTYLE_CAST_EXPR:
        if p.type.get_canonical().kind in PTRISH:
            return "cast"
        return "use"
    if pk == K.BINARY_OPERATOR:
        op = binop(p)
        if op in CMP_OPS:
            return "test"
        if op == "=":
            return "cast" if p.type.get_canonical().kind in PTRISH else "use"
    if pk == K.VAR_DECL:
        return "cast" if p.type.get_canonical().kind in PTRISH else "use"
    return "use"


def param_is_ptr(call, node):
    """The call passes `node` where the callee declares a pointer parameter."""
    d = call.referenced
    if d is None:
        return False
    try:
        pts = list(d.type.argument_types())
    except Exception:
        return False
    for i, a in enumerate(call.get_arguments()):
        if a.extent.start.offset <= node.extent.start.offset and node.extent.end.offset <= a.extent.end.offset:
            return i < len(pts) and pts[i].get_canonical().kind in PTRISH
    return False


# --- per-file scan ------------------------------------------------------------------------------------------------

def make_site(form, check, c, fname, base, access, stride, rank, why, extra=None, core=None):
    f, line = where(c)
    d = dict(check=check, form=form, file=f, line=line, fn=fname, base=base, access=access, stride=stride, rank=rank,
             why=why)
    if extra:
        d.update(extra)
    if core is not None and core.type.get_canonical().kind in (TK.POINTER,) + ARRAYS and uptr_elt(core.type):
        d["weak"] = True
    return d


def classify_access(cast, anc, fn, fname, out):
    """`cast` is a C cast to a pointer type PT whose operand is an additive byte/integer address, a subscripted or
    deref'd pointer array view or a stepped cursor; decide whether it names an element of a pointer array.

    Called for every CSTYLE_CAST_EXPR; returns nothing, appends sites to `out`."""
    pt = cast.type
    ec = base_cls(pt)
    if ec not in ("ptr", "w32"):
        return
    ks = kids(cast)
    if len(ks) != 1:
        return
    x = strip(ks[0])
    if x is None:
        return
    # the cast must be accessed: `*cast`, `cast[i]` or `*(cast + i)`
    chain = list(anc)
    node = cast
    while chain and chain[-1].kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
        node = chain.pop()
    if not chain:
        return
    par = chain[-1]
    pks = kids(par)
    access_node, access_kind = None, None
    if par.kind == K.UNARY_OPERATOR and is_deref(par) is not None:
        access_node, access_kind = par, "deref"
    elif par.kind == K.ARRAY_SUBSCRIPT_EXPR and pks and pks[0].extent == node.extent:
        access_node, access_kind = par, "index"
    elif par.kind == K.BINARY_OPERATOR and binop(par) in ("+", "-") and len(chain) >= 2:
        gp = chain[-2]
        gks = kids(gp)
        if gp.kind == K.UNARY_OPERATOR and is_deref(gp) is not None:
            access_node, access_kind = gp, "add-deref"
        elif gp.kind == K.ARRAY_SUBSCRIPT_EXPR and gks and gks[0].extent == par.extent:
            access_node, access_kind = gp, "add-index"
    if access_node is None:
        return
    if fzgx_text(cast):
        return
    sink_chain = chain[:-1] if access_kind in ("deref", "index") else chain[:-2]
    sink = sink_of(sink_chain, access_node, ec == "ptr")
    if ec == "w32":
        # a 4-byte word is read as a pointer when its value reaches a pointer (cast, pointer parameter or lvalue)
        if sink == "call":
            call = next((a for a in reversed(sink_chain) if a.kind == K.CALL_EXPR), None)
            if call is None or not param_is_ptr(call, access_node):
                sink = "use"
        elif sink not in ("cast", "store"):
            sink = "use"

    # 1. view of a pointer array through a 4-byte word type, or the reverse
    core = peelc(x)
    if core is not None and core.type.get_canonical().kind in (TK.POINTER,) + ARRAYS and not is_byteptr(core.type):
        cc = base_cls(core.type)
        if cc in ("ptr", "w32") and cc != ec:
            if cc == "ptr":
                rank = "proved" if access_kind in ("index", "add-index", "deref", "add-deref") else "likely"
                out.append(make_site("view32", "A", cast, fname, core_desc(core), "w32", "implicit 4",
                                     rank, "a pointer array (%s) read/written as 32-bit words through `%s`; sink %s" % (
                                         core.type.spelling, pt.spelling, sink), core=core))
            else:
                out.append(make_site("viewpp", "A", cast, fname, core_desc(core), "ptr", "implicit 4",
                                     "likely" if access_kind in ("index", "add-index") else "coincidence",
                                     "a 32-bit word array (%s) read through `%s`: the entries are 8 bytes wide" % (
                                         core.type.spelling, pt.spelling)))
            return
    # 2. byte-offset walk: `(T *)((u8 *)base + off)` with a stride-4 offset
    if access_kind in ("index", "add-index"):
        return      # `((T *)(b + off))[i]` is an index of its own element size
    if x.kind == K.BINARY_OPERATOR and binop(x) in ("+", "-"):
        a, b = kids(x)
        ta, tb = tcls(strip(a).type), tcls(strip(b).type)
        if ta == "ptr" and tb != "ptr":
            ptrside, off = a, b
        elif tb == "ptr" and tb != ta and binop(x) == "+":
            ptrside, off = b, a
        elif ta != "ptr" and tb != "ptr":
            # integer address + offset: the scaled side is the offset
            if scaled4(b, fn):
                ptrside, off = a, b
            elif scaled4(a, fn):
                ptrside, off = b, a
            else:
                ptrside, off = a, b
        else:
            return
        if tcls(strip(ptrside).type) == "ptr" and not is_byteptr(strip(ptrside).type):
            core2 = peelc(ptrside)
            # element-scaled pointer arithmetic (`items + k * 4`): not a byte offset
            if core2 is not None and not is_byteptr(core2.type) and \
                    strip(ptrside).type.get_canonical().kind == TK.POINTER and \
                    strip(ptrside).kind != K.CSTYLE_CAST_EXPR:
                return
        core = peelc(ptrside)
        if core is None:
            return
        bcls = base_cls(core.type) if core.type.get_canonical().kind in (TK.POINTER,) + ARRAYS else None
        const = cval_of(off)
        if const is not None:
            if const < 4 or const % 4:
                return
            if bcls != "ptr":
                return
            form, stride = "const", "+0x%X" % const
            rank = "proved" if sink not in ("use",) or ec == "ptr" else "likely"
        else:
            st = scaled4(off, fn)
            if not st:
                return
            form, stride = "off", st
            strong = bcls == "ptr"
            if strong:
                rank = "proved" if (sink != "use" or ec == "ptr") else "likely"
            elif ec == "ptr":
                rank = "likely"
            elif sink == "cast":
                rank = "likely"
            else:
                return
        out.append(make_site(form, "A", cast, fname, core_desc(core), ec, stride, rank,
                             "%s at byte offset %s over `%s` (%s); accessed as %s, sink %s" % (
                                 "constant" if const is not None else "variable", stride, core_desc(core),
                                 core.type.spelling, pt.spelling, sink), core=core))
        return
    # 3. a cursor stepped by 4 (`p += 4`) viewed as a pointer
    vk = dref_key(x)
    if vk is not None and vk in fn.step4 and access_kind in ("deref",):
        core = None
        for rhs in fn.binds.get(vk, ()):
            r = peelc(rhs)
            if r is not None and r.kind == K.BINARY_OPERATOR and binop(r) in ("+", "-"):
                r = peelc(kids(r)[0])
            if r is not None and r.type.get_canonical().kind in (TK.POINTER,) + ARRAYS and base_cls(r.type) == "ptr":
                core = r
                break
        nb = len(fn.binds.get(vk, ()))
        reused = nb > 3        # a register-like local that carries unrelated values: not a cursor
        if core is not None:
            rank = "proved" if sink != "use" or ec == "ptr" else "likely"
            out.append(make_site("step", "A", cast, fname, core_desc(core), ec, fn.step4[vk],
                                 "coincidence" if reused else rank,
                                 "cursor %s stepped (%s) over `%s` (%s) and read as %s, sink %s%s" % (
                                     x.spelling, fn.step4[vk], core_desc(core), core.type.spelling, pt.spelling,
                                     sink, " [the local is bound %d times: reused for unrelated values]" % nb
                                     if reused else ""), core=core))
        elif ec == "ptr":
            out.append(make_site("step", "A", cast, fname, x.spelling, ec, fn.step4[vk],
                                 "coincidence" if reused else "likely",
                                 "cursor %s stepped (%s) and read as %s: entries are 8 bytes wide%s" % (
                                     x.spelling, fn.step4[vk], pt.spelling,
                                     " [the local is bound %d times: reused for unrelated values]" % nb
                                     if reused else "")))


def memop_site(call, anc, fn, fname, out):
    """B: allocation / zeroing / copying of a pointer array in hard-coded 4-byte entries."""
    d = call.referenced
    name = d.spelling if d is not None else call.spelling
    args = list(call.get_arguments())
    if name in BLOCKOPS:
        pi, si = BLOCKOPS[name]
        if len(args) <= max(pi, si):
            return
        core = peelc(args[pi])
        if core is None or core.type.get_canonical().kind not in (TK.POINTER,) + ARRAYS:
            return
        if base_cls(core.type) != "ptr":
            return
        size = args[si]
        arr_n = None
        u = unwrap(core.type)
        if u.kind == TK.CONSTANTARRAY:
            arr_n = u.get_array_size()
        _size_row(call, fname, out, name, core, size, fn, arr_n, "block")
    elif name in ALLOCATORS:
        si = ALLOCATORS[name]
        if len(args) <= si:
            return
        # the destination: `lhs = (cast) alloc(...)` or `T **p = alloc(...)`
        chain = list(anc)
        while chain and chain[-1].kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
            chain.pop()
        if not chain:
            return
        p = chain[-1]
        lhs = None
        if p.kind == K.BINARY_OPERATOR and binop(p) == "=":
            lhs = kids(p)[0]
        elif p.kind == K.VAR_DECL:
            lhs = p
        if lhs is None:
            return
        lt = lhs.type
        if lt.get_canonical().kind not in (TK.POINTER,) or base_cls(lt) != "ptr":
            return
        _size_row(call, fname, out, name, lhs if lhs.kind != K.VAR_DECL else lhs, args[si], fn, None, "alloc")


def _size_row(call, fname, out, name, tgt, size, fn, arr_n, kind):
    if has_sizeof(size):
        return
    v = cval_of(size)
    st = None
    if v is None:
        st = scaled4(size, fn)
        if not st:
            return
        rank, stride = "proved", st
    else:
        if v < 8 or v % 4:
            return
        stride = "0x%X" % v
        rank = "likely"
        if arr_n:
            if v == arr_n * 4:
                rank = "proved"
            elif v % (arr_n * 8) == 0 or v == arr_n * 8:
                return
    base = core_desc(tgt) if tgt.kind != K.VAR_DECL else tgt.spelling
    out.append(make_site("alloc" if kind == "alloc" else "memop:" + name, "B", call, fname, base, "ptr", stride, rank,
                         "%s of the pointer array `%s` (%s) sized %s with no sizeof: 4 bytes per entry is the retail "
                         "pointer width%s" % (name, base, tgt.type.spelling, stride,
                                              (" (array of %d)" % arr_n) if arr_n else ""), core=tgt))


# --- object views (C) ------------------------------------------------------------------------------------------

def cleaves(t, base=0, depth=0, out=None):
    """[(retail offset, class, (record, field), path)] of the pointer members of t, class 'pp' (pointer to
    pointer-sized elements), 'p32' (pointer to 4-byte integers), 'ap' (array of pointers) or 'a32'."""
    if out is None:
        out = []
    if depth > 6 or len(out) > 512:
        return out
    c = t.get_canonical()
    if c.kind == TK.RECORD:
        info = layout(t)
        for f in c.get_fields():
            if not f.spelling:
                continue
            fi = info["fields"].get(f.spelling)
            if fi is None:
                continue
            ft = f.type
            ro = base + fi[1]
            fu = unwrap(ft)
            if fu.kind == TK.POINTER:
                cl = elt_cls(fu.get_pointee())
                if cl in ("ptr", "w32"):
                    out.append((ro, "pp" if cl == "ptr" else "p32", fkey(f), f.spelling))
            elif fu.kind in ARRAYS:
                e = fu.element_type
                n = max(fu.get_array_size(), 0) if fu.kind == TK.CONSTANTARRAY else 0
                ecl = elt_cls(e)
                if ecl in ("ptr", "w32") and n:
                    out.append((ro, "ap" if ecl == "ptr" else "a32", fkey(f), f.spelling))
                elif unwrap(e).get_canonical().kind == TK.RECORD and 0 < n <= 8:
                    rs = layout(e)["rs"]
                    for i in range(n):
                        cleaves(e, ro + i * rs, depth + 1, out)
            elif fu.get_canonical().kind == TK.RECORD:
                cleaves(ft, ro, depth + 1, out)
    return out


def view_of(cast):
    """(name, declared type, viewed record type) when `cast` is `(V *)&G` / `(V *)G` over a file-scope object, or
    `(V *)x` over any expression of type `D *` (D a record other than V)."""
    pt = unwrap(cast.type)
    if pt.kind != TK.POINTER:
        return None
    v = pt.get_pointee()
    if v.get_canonical().kind != TK.RECORD:
        return None
    ks = kids(cast)
    if len(ks) != 1:
        return None
    x = strip(ks[0])
    if x is None:
        return None
    a = is_addr(x) if x.kind == K.UNARY_OPERATOR else None
    if a is not None:
        x = strip(a)
        if x is None:
            return None
        r = x.referenced if x.kind == K.DECL_REF_EXPR else None
        if r is not None and r.kind == K.VAR_DECL and r.semantic_parent is not None \
                and r.semantic_parent.kind == K.TRANSLATION_UNIT \
                and unwrap(r.type).get_canonical().kind == TK.RECORD:
            return r.spelling, r.type, v
        return None
    xt = unwrap(x.type)
    if xt.kind == TK.POINTER and xt.get_pointee().get_canonical().kind == TK.RECORD \
            and xt.get_pointee().get_canonical() != v.get_canonical():
        return core_desc(x), xt.get_pointee(), v
    return None


def gen_rec(t):
    """The record type is declared in a header written by `fzgx headers` (members typed from the disassembly)."""
    d = unwrap(t).get_canonical().get_declaration()
    f = d.location.file
    p = C.rel(f.name) if f else None
    return bool(p and p.startswith("include/") and C.generated_header(p))


def per_file(tu, path):
    res = dict(sites=[], views=[], uses=[], errors=0)
    res["errors"] = sum(1 for d in tu.diagnostics if d.severity >= ci.Diagnostic.Error)
    seen_views = set()
    seen_uses = set()
    for top in tu.cursor.get_children():
        if top.kind != K.FUNCTION_DECL or not top.is_definition():
            continue
        f = top.location.file
        fp = C.rel(f.name) if f else None
        if fp is None or not (fp.startswith("src/") or fp.startswith("include/")):
            continue
        if fp.startswith("include/") and C.generated_header(fp):
            continue
        fn = prepass(top)
        fname = top.spelling
        body = next((c for c in top.get_children() if c.kind == K.COMPOUND_STMT), None)
        if body is None:
            continue
        sites = res["sites"]

        def visit(n, anc):
            k = n.kind
            if k == K.CSTYLE_CAST_EXPR:
                n0 = len(sites)
                classify_access(n, anc, fn, fname, sites)
                for st in sites[n0:]:
                    if st.pop("weak", False) and st["rank"] == "proved":
                        st["rank"] = "likely"
                        st["why"] += " [elements are uptr words, not pointer types]"
                v = view_of(n)
                if v is not None:
                    gname, gtype, vt = v
                    vk = (fname, gname, tname(vt), where(n)[0])
                    if vk not in seen_views:
                        seen_views.add(vk)
                        dl = cleaves(gtype)
                        vl = cleaves(vt)
                        for (dro, dcl, dkey, dname) in dl:
                            for (vro, vcl, vkey, vname) in vl:
                                if dro == vro and {dcl, vcl} in ({"pp", "p32"}, {"ap", "a32"}):
                                    res["views"].append(dict(
                                        ggen=gen_rec(gtype), vgen=gen_rec(vt),
                                        file=where(n)[0], line=where(n)[1], fn=fname, glob=gname,
                                        gtype=tname(gtype), vtype=tname(vt),
                                        ro=dro, dcls=dcl, vcls=vcl, dfield=dkey, vfield=vkey, dname=dname,
                                        vname=vname))
            elif k == K.CALL_EXPR:
                n0 = len(sites)
                memop_site(n, anc, fn, fname, sites)
                for st in sites[n0:]:
                    if st.pop("weak", False) and st["rank"] == "proved":
                        st["rank"] = "likely"
                        st["why"] += " [elements are uptr words, not pointer types]"
            elif k == K.MEMBER_REF_EXPR:
                d = n.referenced
                if d is not None and d.kind == K.FIELD_DECL:
                    fu = unwrap(d.type)
                    cl = None
                    if fu.kind == TK.POINTER:
                        cl = elt_cls(fu.get_pointee())
                    if cl in ("ptr", "w32"):
                        kind = "ref"
                        i = len(anc) - 1
                        ch = n
                        while i >= 0 and anc[i].kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
                            ch = anc[i]
                            i -= 1
                        if i >= 0:
                            p = anc[i]
                            pks = kids(p)
                            if p.kind == K.ARRAY_SUBSCRIPT_EXPR and pks and pks[0].extent == ch.extent:
                                kind = "index"
                            elif p.kind == K.BINARY_OPERATOR and binop(p) == "=" and pks and pks[0].extent == ch.extent:
                                kind = "assign"
                                r = peelc(pks[1]) if len(pks) > 1 else None
                                if r is not None and r.kind == K.CALL_EXPR:
                                    kind = "alloc"
                            elif p.kind == K.UNARY_OPERATOR and is_deref(p) is not None:
                                kind = "index"
                        uk = (fkey(d), kind, fname)
                        if uk not in seen_uses:
                            seen_uses.add(uk)
                            res["uses"].append(dict(field=fkey(d), kind=kind, fn=fname, file=where(n)[0],
                                                    line=where(n)[1], cls=cl))
            anc.append(n)
            try:
                for c in n.get_children():
                    visit(c, anc)
            finally:
                anc.pop()

        visit(body, [])
    return res
