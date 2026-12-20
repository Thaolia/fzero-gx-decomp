#!/usr/bin/env python3
"""ONE global object walked with two element sizes that agree on retail and differ on the host (class 61, round 11).

M-162 (console, `archive.c`): `lbl_1_bss_8B56C` is 12 key/handle pairs of 8 bytes on retail (a pointer and a `u32`, a 0x60-byte object). Three pieces of
text walk it: the slot search `(&lbl_1_bss_8B56C.unk_0)[slot * 2]` (a `uptr` pair: 8 bytes on retail, 16 on LP64), the allocation
`(Obj *)((u8 *)&lbl_1_bss_8B56C + i * 8)` (a literal 8 on both) and the find / clear `((fn_1_12DAEC_Handle *)&lbl_1_bss_8B56C)[i]` (a record of
8 bytes on retail, 16 on LP64). Retail: every walk has stride 8, they agree. Host: 16, 8 and 16: entry `i` of the allocation is half of entry `i / 2` of the
others, so the key stored by `fn_1_12D404` was searched in another slot. No audit has the shape (names are defined once and used consistently; each
access taken alone is right on one of the two targets), so it was found on the console. It is not `stride_audit` (a PowerPC record size written as a literal: one
access, compared with a table of record sizes) and not `ptrwalk` / `padview` / `rawoff` (one access against the declared or the viewed record): this audit
compares the ACCESSES OF ONE OBJECT WITH EACH OTHER.

Rule (libclang on the port's AArch64 parse, the PowerPC parse of the same file, bodies skipped, for the retail sizes):
  access  per global object G, every place a function steps over it:
            `P[e]`            P an array / pointer expression rooted at G (`G`, `G.m`, `&G`, `&G.m`, `(T *)&G`, `(u8 *)G`, a cast chain, a macro that
                              expands to one, a local that the last assignment before the use binds to one: `p = (T *)&G;`, also an integer local `v = (uptr)&G`)
            `P + e`, `P - e`  the same P, pointer arithmetic (element = the pointee) or integer arithmetic on an integer alias (element = 1 byte)
            `p++`, `p--`, `p += k`  a local bound to G
          its stride in bytes is element * m, m = the constant factor of `e` (`i`, `i * 8`, `i << 3`, `slot * 2 + 1`, a local `off = k * 4` or
          stepped `off += 8`; a sum of two variables: their gcd; unknown factors are left out). A constant index is not a stride. The element is a pair
          (retail, host): a pointer or a `long` is 4 / 8, a record is its PowerPC size / its AArch64 size (the retail size from the PowerPC parse by type
          name; a type that has no pointer or `long` inside is the same on both). The object's own declaration, when it is an array, counts as one
          more access (its element pair): `u32 table[41]` walked with `(u8 *)table + (state << 2)` is the M-065 shape.
  group   two accesses overlap when the member path of one is a prefix of the other's (a pointer to a scalar member that is indexed walks the whole
          object: path `()`), and flagged when their retail strides are EQUAL and their host strides DIFFER.
  rank    high = one access is a byte walk (element 1, factor >= 2: a literal stride written for retail) against a typed access or the declaration, at the
                 same place (same constant byte offset or same member path) (M-162: (8, 8) against (8, 16); M-065: (4, 4) against the pointer array's (4, 8));
          med  = typed against typed, or a byte walk at another place (two views of one object with the same retail size and different LP64 sizes: also
                 found by padview / view / stride when the record is wider, here as a cross-check);
          low  = every pair is between accesses at different constant byte offsets (a view of the second half against a view of the first), or an access has no
                 place (path `()` and no constant offset: a cursor computed from `base + variable`, `ghost.c`'s lifted walkers): listed with --all, not by auditall.
  triage  stridemix_triage.json: [{file, obj, why}] (`obj` a regex over the object's name, `file` the anchor's file); a triaged row is info.

Not seen: a stride held in a field or a call result (`e->size`, `sizeof` of a variable), an object reached only through a parameter or a returned
pointer (no global root: `void f(T *p) { p[i] }`), a pointer stored in a global and walked later (`gCursor++`), accesses of a header's `static inline`
function (the parse reports the functions the file defines), the `__MWERKS__` arm (the host parse), a local re-bound under control flow (the last assignment
before the use in TEXT order is used), loops that step by a variable stride, a union whose members are walked as different arrays (the path is the member
name: they are disjoint here), strides that differ only by padding that the PowerPC parse and the host agree on.

  python3 tools/portable/stridemix_audit.py [FILE.c ...] [--only SUBSTR] [--all] [--scope SUBSTR[,SUBSTR]] [--no-triage] [--dump OBJ] [--stats] [--jobs N] [--json OUT] [--no-scan-cache] [--regional]
  --scope   NARROW parse (a witness over the files of a request; accesses of other files are not seen: the rows of the whole tree may differ)
  --all     also the `low` rows (the default prints high and med)
  --dump S  print every access recorded for the objects whose name holds S (to see what a row rests on)
Witness: stridemix-M162 (`48de627c~1`: archive.c, `lbl_1_bss_8B56C`).
"""
import ctypes
import json
import math
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
TRIAGE = HERE / "stridemix_triage.json"
if __name__ == "__main__" and ("-h" in sys.argv[1:] or "--help" in sys.argv[1:]):
    print(__doc__)
    sys.exit(0)
sys.path.insert(0, str(HERE))

import _clang as C  # noqa: E402
import _only  # noqa: E402
from _clang import K, ci  # noqa: E402
from tblextent_audit import literal, peel, walk  # noqa: E402

TK = ci.TypeKind
sys.setrecursionlimit(20000)
PPC_ARGS = C.ppc_args(C.ARGS)
_lib = ci.conf.lib
_lib.clang_getCursorUnaryOperatorKind.argtypes = [ci.Cursor]
_lib.clang_Cursor_Evaluate.argtypes = [ci.Cursor]
_lib.clang_Cursor_Evaluate.restype = ctypes.c_void_p
_lib.clang_EvalResult_getKind.argtypes = [ctypes.c_void_p]
_lib.clang_EvalResult_getKind.restype = ctypes.c_int
_lib.clang_EvalResult_getAsLongLong.argtypes = [ctypes.c_void_p]
_lib.clang_EvalResult_getAsLongLong.restype = ctypes.c_longlong
_lib.clang_EvalResult_dispose.argtypes = [ctypes.c_void_p]
UO_POSTINC, UO_POSTDEC, UO_PREINC, UO_PREDEC, UO_ADDR, UO_DEREF, UO_PLUS, UO_MINUS = 1, 2, 3, 4, 5, 6, 7, 8
INTS = {TK.CHAR_U, TK.UCHAR, TK.CHAR_S, TK.SCHAR, TK.USHORT, TK.SHORT, TK.UINT, TK.INT, TK.ULONG, TK.LONG, TK.ULONGLONG, TK.LONGLONG, TK.ENUM}
WORD = {TK.LONG, TK.ULONG, TK.POINTER}      # 4 bytes on retail (ILP32), 8 on the port (LP64)
LIT_MIN = 2                                  # a byte walk needs a factor of at least 2 to be a literal stride


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


def binop(c):
    try:
        return c.binary_operator.name
    except Exception:  # noqa: BLE001
        return None


def unop(c):
    return _lib.clang_getCursorUnaryOperatorKind(c) if c.kind == K.UNARY_OPERATOR else 0


def kids(c):
    return [k for k in c.get_children() if k.kind != K.TYPE_REF]


def const(c):
    """The value of a constant integer expression (a literal, an enumerator, `offsetof`, `LAYOUT_OFFSETOF`, arithmetic of them) through clang's evaluator;
    None for anything that reads a variable."""
    v = literal(c)
    if v is not None:
        return v
    c = peel(c)
    if c is None or c.kind in (K.DECL_REF_EXPR, K.CALL_EXPR, K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) or not c.type.get_canonical().kind in INTS:
        return None
    r = _lib.clang_Cursor_Evaluate(c)
    if not r:
        return None
    try:
        return int(_lib.clang_EvalResult_getAsLongLong(r)) if _lib.clang_EvalResult_getKind(r) == 1 else None
    finally:
        _lib.clang_EvalResult_dispose(r)


def local_key(c):
    """A stable key of the local variable (not a parameter) `c` names through casts, else None."""
    c = peel(c)
    if c is None or c.kind != K.DECL_REF_EXPR or c.referenced is None or c.referenced.kind != K.VAR_DECL:
        return None
    d = c.referenced
    if d.semantic_parent is None or d.semantic_parent.kind != K.FUNCTION_DECL:
        return None
    return (d.spelling, d.location.line, d.location.column)


def global_decl(c):
    """The file-scope variable `c` names, else None."""
    if c is None or c.kind != K.DECL_REF_EXPR or c.referenced is None or c.referenced.kind != K.VAR_DECL:
        return None
    d = c.referenced
    return d if d.semantic_parent is not None and d.semantic_parent.kind == K.TRANSLATION_UNIT else None


def objkey(d):
    """The identity of a file-scope object: its name, or (file, name) for a `static` one (two files may each have their own)."""
    name = d.spelling
    try:
        name = d.mangled_name.lstrip("\x01") or name      # `extern T f_obj_G __asm__("G")` and `G__fzgx_owner` are views of G: one object
    except Exception:  # noqa: BLE001
        pass
    if d.storage_class == ci.StorageClass.STATIC:
        return "%s::%s" % (C.rel(d.location.file.name) or d.location.file.name if d.location.file else "?", name)
    return name


# --- sizes -------------------------------------------------------------------------------------------------------------

class Sizes:
    """(retail, host) sizes of a type: the host one is clang's, the retail one comes from the PowerPC parse of the same file, only for a type that holds
    a pointer or a `long` (any other type is the same on both targets)."""

    def __init__(self, path):
        self.path = path
        self.ppc = None
        self.memo = {}
        self.unknown = 0       # accesses whose retail element size the PowerPC parse could not give

    def table(self):
        if self.ppc is None:
            self.ppc = {}
            try:
                tu = C._worker["index"].parse(self.path, args=PPC_ARGS, options=ci.TranslationUnit.PARSE_SKIP_FUNCTION_BODIES)
            except Exception:  # noqa: BLE001
                return self.ppc
            for c in tu.cursor.get_children():
                if c.kind == K.TYPEDEF_DECL:
                    nm = c.spelling
                elif c.kind in (K.STRUCT_DECL, K.UNION_DECL) and c.spelling and c.is_definition():
                    nm = ("struct " if c.kind == K.STRUCT_DECL else "union ") + c.spelling
                else:
                    continue
                try:
                    s = c.type.get_size() if c.kind != K.TYPEDEF_DECL else c.underlying_typedef_type.get_size()
                except Exception:  # noqa: BLE001
                    continue
                if s > 0:
                    self.ppc.setdefault(nm, s)
        return self.ppc

    def wide(self, t):
        """True when the type holds a pointer or a `long` (its retail size is not its host size)."""
        ct = t.get_canonical()
        key = ("w", ct.spelling)
        if key in self.memo:
            return self.memo[key]
        self.memo[key] = False
        if ct.kind in WORD:
            r = True
        elif ct.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            r = self.wide(ct.element_type)
        elif ct.kind == TK.RECORD:
            r = any(self.wide(f.type) for f in ct.get_fields())
        else:
            r = False
        self.memo[key] = r
        return r

    def pair(self, t):
        """(retail, host) of one element of type `t`, or None when the retail size is not known."""
        ct = t.get_canonical()
        if ct.kind in (TK.VOID, TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO):
            return (1, 1)
        host = t.get_size()
        if host <= 0:
            return None
        if not self.wide(t):
            return (host, host)
        if ct.kind in WORD:
            return (4, host)
        if ct.kind == TK.CONSTANTARRAY:
            e = self.pair(ct.element_type)
            return (e[0] * ct.get_array_size(), host) if e else None
        nm = t.spelling.replace("const ", "").replace("volatile ", "").strip()
        tbl = self.table()
        r = tbl.get(nm)
        if r is None and ct.kind == TK.RECORD:
            d = ct.get_declaration()
            if d.spelling:
                r = tbl.get(("struct " if d.kind == K.STRUCT_DECL else "union ") + d.spelling)
        return (r, host) if r else None


# --- factors -----------------------------------------------------------------------------------------------------------

class Fn:
    """What one function does with its locals: the assignments in source order (the last one before a use binds the local to an object)
    and the constant steps of its integer locals (`off += 8`, `i++`)."""

    def __init__(self, fn):
        self.defs = {}      # local key -> [(line, col, rhs cursor)]
        self.steps = {}     # local key -> set of constant step sizes
        self.root_memo = {}
        self.coeff_memo = {}
        for n in walk(fn):
            if n.kind == K.VAR_DECL and n.semantic_parent is not None and n.semantic_parent.kind == K.FUNCTION_DECL:
                ks = kids(n)
                if ks:
                    self.defs.setdefault((n.spelling, n.location.line, n.location.column), []).append((n.location.line, n.location.column, ks[-1]))
            elif n.kind == K.BINARY_OPERATOR:
                op, ks = binop(n), kids(n)
                if len(ks) != 2:
                    continue
                lk = local_key(ks[0])
                if not lk:
                    continue
                if op == "Assign":
                    self.defs.setdefault(lk, []).append((n.location.line, n.location.column, ks[1]))
                elif op in ("AddAssign", "SubAssign"):
                    v = const(ks[1])
                    self.steps.setdefault(lk, set()).add(abs(v) if v else None)
            elif n.kind == K.UNARY_OPERATOR and unop(n) in (UO_POSTINC, UO_POSTDEC, UO_PREINC, UO_PREDEC):
                ks = kids(n)
                lk = local_key(ks[0]) if ks else None
                if lk:
                    self.steps.setdefault(lk, set()).add(1)
        for v in self.defs.values():
            v.sort(key=lambda t: (t[0], t[1]))

    def reaching(self, lk, c):
        """The right-hand side of the last assignment to local `lk` before cursor `c` in source order, else None."""
        best = None
        pos = (c.location.line, c.location.column)
        for line, col, rhs in self.defs.get(lk, ()):
            if (line, col) <= pos:
                best = rhs
        return best

    def factor(self, e):
        """`coeff` of an index expression, None when it contains `sizeof` (the author already wrote the host's size: `i * (6 * sizeof(void *))`)."""
        if any(n.kind == K.CXX_UNARY_EXPR for n in [e, *walk(e)]):
            return None
        return self.coeff(e)

    def coeff(self, e, depth=0):
        """The constant factor of the variable part of an index expression: 0 for a constant, None when unknown."""
        e = peel(e)
        if e is None or depth > 12:
            return None
        if const(e) is not None:
            return 0
        k = e.kind
        if k == K.DECL_REF_EXPR:
            lk = local_key(e)
            if not lk:
                return 1
            if lk in self.coeff_memo:
                return self.coeff_memo[lk]
            self.coeff_memo[lk] = 1          # a cycle (`i = i + 1`) reads 1
            vals = set()
            for _l, _c, rhs in self.defs.get(lk, ()):
                v = self.coeff(rhs, depth + 1)
                if v:
                    vals.add(v)
                elif v is None:
                    vals.add(None)
            for s in self.steps.get(lk, ()):
                vals.add(s)
            vals.discard(0)
            r = 1 if not vals else (next(iter(vals)) if len(vals) == 1 else None)
            self.coeff_memo[lk] = r
            return r
        if k == K.UNARY_OPERATOR and unop(e) in (UO_PLUS, UO_MINUS):
            ks = kids(e)
            return self.coeff(ks[0], depth + 1) if ks else None
        if k == K.BINARY_OPERATOR:
            op, ks = binop(e), kids(e)
            if len(ks) != 2:
                return None
            if op == "Mul":
                lv, rv = const(ks[0]), const(ks[1])
                if rv is not None:
                    cl = self.coeff(ks[0], depth + 1)
                    return None if cl is None else cl * abs(rv)
                if lv is not None:
                    cr = self.coeff(ks[1], depth + 1)
                    return None if cr is None else cr * abs(lv)
                return None
            if op == "Shl":
                rv = const(ks[1])
                cl = self.coeff(ks[0], depth + 1)
                return None if rv is None or cl is None or not 0 <= rv < 32 else cl << rv
            if op in ("Add", "Sub"):
                cl, cr = self.coeff(ks[0], depth + 1), self.coeff(ks[1], depth + 1)
                if cl is None or cr is None:
                    return None
                if cr == 0:
                    return cl
                if cl == 0:
                    return cr
                return math.gcd(cl, cr)
            return None
        if k in (K.CALL_EXPR, K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
            return 1
        return None


# --- roots -------------------------------------------------------------------------------------------------------------

class Root:
    """The object an address expression points into: the declaration, the member path, the constant byte offset (None: not constant), and `wide`
    (a pointer to a scalar member that is indexed: it walks the whole object)."""
    __slots__ = ("decl", "path", "off", "wide")

    def __init__(self, decl, path=(), off=0, wide=False):
        self.decl, self.path, self.off, self.wide = decl, path, off, wide

    def more(self, name=None, off=0, wide=False):
        return Root(self.decl, self.path + ((name,) if name else ()), None if self.off is None or off is None else self.off + off, self.wide or wide)


class Roots:
    def __init__(self, fn, info):
        self.fn, self.info = fn, info
        self.memo = {}

    def addr(self, c, depth=0):
        """The Root an address-valued expression (a pointer, an array that decays, an integer that holds an address) points into, else None."""
        c = peel(c)
        if c is None or depth > 14:
            return None
        k = c.kind
        if k == K.DECL_REF_EXPR:
            d = global_decl(c)
            if d is not None:
                return Root(d) if d.type.get_canonical().kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY) else None
            lk = local_key(c)
            if lk:
                rhs = self.info.reaching(lk, c)
                if rhs is not None:
                    mk = (lk, rhs.location.line, rhs.location.column)
                    if mk in self.memo:
                        return self.memo[mk]
                    self.memo[mk] = None
                    self.memo[mk] = self.addr(rhs, depth + 1)
                    return self.memo[mk]
            return None
        if k == K.UNARY_OPERATOR and unop(c) == UO_ADDR:
            ks = kids(c)
            return self.lval(ks[0], depth + 1) if ks else None
        if k == K.BINARY_OPERATOR and binop(c) in ("Add", "Sub"):
            ks = kids(c)
            if len(ks) != 2:
                return None
            for a, b in ((ks[0], ks[1]), (ks[1], ks[0])):
                r = self.addr(a, depth + 1)
                if r is not None and (a.type.get_canonical().kind == TK.POINTER or a.type.get_canonical().kind in INTS):
                    v = const(b)
                    elem = 1
                    ct = a.type.get_canonical()
                    if ct.kind == TK.POINTER:
                        elem = max(ct.get_pointee().get_size(), 1)
                    return Root(r.decl, r.path, None if v is None or r.off is None else r.off + v * elem * (1 if binop(c) == "Add" else -1), r.wide)
            return None
        if k in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) and c.type.get_canonical().kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            return self.lval(c, depth + 1)       # an array member decays to its address
        return None

    def lval(self, c, depth=0):
        """The Root an lvalue designates part of, else None."""
        c = peel(c)
        if c is None or depth > 14:
            return None
        k = c.kind
        if k == K.DECL_REF_EXPR:
            d = global_decl(c)
            return Root(d) if d is not None else None
        if k == K.MEMBER_REF_EXPR:
            ks = kids(c)
            if not ks or c.referenced is None:
                return None
            base = peel(ks[0])
            arrow = base is not None and base.type.get_canonical().kind == TK.POINTER
            r = self.addr(base, depth + 1) if arrow else self.lval(base, depth + 1)
            if r is None:
                return None
            try:
                off = c.referenced.get_field_offsetof() // 8
            except Exception:  # noqa: BLE001
                off = None
            return r.more(c.referenced.spelling, off)
        if k == K.ARRAY_SUBSCRIPT_EXPR:
            ks = kids(c)
            if len(ks) != 2:
                return None
            b = peel(ks[0])
            r = self.lval(b, depth + 1) if b is not None and b.type.get_canonical().kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY) else self.addr(b, depth + 1)
            return r.more("[]", None) if r is not None else None
        if k == K.UNARY_OPERATOR and unop(c) == UO_DEREF:
            ks = kids(c)
            return self.addr(ks[0], depth + 1) if ks else None
        return None


def scalar_member(c):
    """True when the address-of expression `c` takes the address of a member that is not an array (a pointer to one scalar, walked as an array)."""
    c = peel(c)
    if c is None or c.kind != K.UNARY_OPERATOR or unop(c) != UO_ADDR:
        return False
    ks = kids(c)
    t = peel(ks[0]) if ks else None
    return t is not None and t.kind == K.MEMBER_REF_EXPR and t.type.get_canonical().kind not in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY)


def accesses_of(fn, sizes):
    """Every stride access of one function: [(decl, root, kind, retail, host, factor, elem spelling, line)]."""
    info = Fn(fn)
    roots = Roots(fn, info)
    out = []

    def rec(root, elem_t, factor, line, pointer_base):
        if root is None or not factor or factor < 0 or root.decl is None:
            return
        pr = (1, 1) if elem_t is None else sizes.pair(elem_t)      # elem_t None: integer arithmetic on an address held in an integer, one byte per unit
        if pr is None:
            sizes.unknown += 1
            return
        wide = root.wide or pointer_base
        out.append((root.decl, root.path, wide, root.off, "lit" if pr == (1, 1) and factor >= LIT_MIN else "typed", pr[0] * factor, pr[1] * factor,
                    factor, ("u8" if elem_t is None else elem_t.spelling.replace("const ", "").strip() or "?"), line))

    for n in walk(fn):
        if n.location.file is None:
            continue
        k = n.kind
        if k == K.ARRAY_SUBSCRIPT_EXPR:
            ks = kids(n)
            if len(ks) != 2:
                continue
            base = peel(ks[0])
            if base is None:
                continue
            bt = ks[0].type.get_canonical()      # the type the cast chain ends in, not the peeled operand's
            if bt.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
                root = roots.lval(base)
                pointer_base = False
            else:
                root = roots.addr(base)
                pointer_base = scalar_member(base)
            f = info.factor(ks[1])
            if f:
                rec(root, n.type, f, n.location.line, pointer_base)
        elif k == K.BINARY_OPERATOR and binop(n) in ("Add", "Sub"):
            ks = kids(n)
            if len(ks) != 2:
                continue
            for a, b in ((ks[0], ks[1]), (ks[1], ks[0])):
                pa = peel(a)
                if pa is None:
                    continue
                ct = a.type.get_canonical()
                if ct.kind != TK.POINTER and ct.kind not in INTS:
                    continue
                if binop(n) == "Sub" and a is ks[1]:
                    continue
                root = roots.addr(pa)
                if root is None:
                    continue
                f = info.factor(b)
                if f:
                    elem = ct.get_pointee() if ct.kind == TK.POINTER else None
                    if elem is None:
                        rec(root, None, f, n.location.line, scalar_member(pa))
                    else:
                        rec(root, elem, f, n.location.line, scalar_member(pa))
                break
        elif k == K.BINARY_OPERATOR and binop(n) in ("AddAssign", "SubAssign"):
            ks = kids(n)
            lk = local_key(ks[0]) if len(ks) == 2 else None
            pl = peel(ks[0]) if lk else None
            if pl is None:
                continue
            root = roots.addr(pl)
            ct = pl.type.get_canonical()
            if root is not None:
                f = info.factor(ks[1])
                if f:
                    rec(root, ct.get_pointee() if ct.kind == TK.POINTER else None, f, n.location.line, False)
        elif k == K.UNARY_OPERATOR and unop(n) in (UO_POSTINC, UO_POSTDEC, UO_PREINC, UO_PREDEC):
            ks = kids(n)
            lk = local_key(ks[0]) if ks else None
            pl = peel(ks[0]) if lk else None
            if pl is None:
                continue
            ct = pl.type.get_canonical()
            if ct.kind == TK.POINTER:
                rec(roots.addr(pl), ct.get_pointee(), 1, n.location.line, False)
    return out


def file_scan(tu, path):
    """One file: the stride accesses of its functions, and the declared element pair of every array object it touches."""
    sizes = Sizes(path)
    path = C.rel(path) or path
    acc = {}
    decl = {}
    for c in tu.cursor.get_children():
        if c.kind != K.FUNCTION_DECL or not c.is_definition() or not c.location.file or C.rel(c.location.file.name) != path:
            continue
        for d, pth, wide, off, kind, r, h, f, elem, line in accesses_of(c, sizes):
            key = objkey(d)
            ct = d.type.get_canonical()
            if key not in decl and ct.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
                et = ct.element_type
                pr = sizes.pair(et) if et.get_size() > 1 else None      # a byte array (the owner view) has no element size to disagree with
                if pr:
                    decl[key] = (pr[0], pr[1], et.spelling.replace("const ", "").strip(), d.location.line)
            acc.setdefault(key, {})[(c.spelling, kind, r, h, elem, pth, wide, off)] = line
    rows = []
    for key, d in acc.items():
        for (fn, kind, r, h, elem, pth, wide, off), line in d.items():
            rows.append((key, fn, line, kind, r, h, elem, pth, wide, off))
    return dict(path=path, acc=rows, decl={k: v for k, v in decl.items() if k in acc}, unknown=sizes.unknown)


# --- the rule ----------------------------------------------------------------------------------------------------------

def overlap(a, b):
    pa = () if a["wide"] else a["path"]
    pb = () if b["wide"] else b["path"]
    n = min(len(pa), len(pb))
    return pa[:n] == pb[:n]


def located(a):
    """The access has a place in the object: a member path, or a constant byte offset (an unplaced one is a cursor computed from `base + variable`)."""
    return bool(a["path"]) or a["off"] is not None


def same_place(a, b):
    return (a["off"] is not None and a["off"] == b["off"]) or (bool(a["path"]) and a["path"] == b["path"])


def analyse(results):
    by = {}
    for r in results:
        for key, fn, line, kind, rs, hs, elem, pth, wide, off in r["acc"]:
            by.setdefault(key, []).append(dict(file=r["path"], fn=fn, line=line, kind=kind, r=rs, h=hs, elem=elem, path=tuple(pth), wide=wide, off=off))
        for key, (rs, hs, elem, line) in r["decl"].items():
            by.setdefault(key, []).append(dict(file=r["path"], fn="(declaration)", line=line, kind="decl", r=rs, h=hs, elem=elem, path=(), wide=False, off=0))
    triage = [] if "--no-triage" in sys.argv else (json.loads(TRIAGE.read_text()) if TRIAGE.exists() else [])
    rows = []
    for key, accs in sorted(by.items()):
        if len({(a["r"], a["h"]) for a in accs}) < 2:
            continue
        pairs = []
        for i, a in enumerate(accs):
            for b in accs[i + 1:]:
                if a["r"] == b["r"] and a["h"] != b["h"] and overlap(a, b):
                    pairs.append((a, b))
        if not pairs:
            continue
        strong = [p for p in pairs if located(p[0]) and located(p[1])]
        used = []
        for a, b in (strong or pairs):
            for x in (a, b):
                if x not in used:
                    used.append(x)
        real = [x for x in used if x["kind"] != "decl"]
        if not real:
            continue
        if not strong or all(p[0]["off"] is not None and p[1]["off"] is not None and p[0]["off"] != p[1]["off"] for p in strong):
            rank = "low"
        elif any((p[0]["kind"] == "lit") != (p[1]["kind"] == "lit") and same_place(*p) for p in strong):
            rank = "high"
        else:
            rank = "med"
        retail = sorted({x["r"] for x in used})
        anchor = next((x for x in sorted(real, key=lambda x: (x["kind"] != "lit", x["file"], x["line"]))), real[0])
        name = key.split("::")[-1]
        tri = [e for e in triage if e["file"] == anchor["file"] and re.fullmatch(e["obj"], name)]
        if tri:
            rank = "triaged"
        detail = "; ".join("%s:%d %s `%s` (%d, %d)" % (x["file"].rsplit("/", 1)[-1], x["line"], x["fn"], x["elem"] + (" +" if x["kind"] == "lit" else " []" if x["kind"] == "decl" else ""),
                                                      x["r"], x["h"]) for x in used[:6]) + (" ..." if len(used) > 6 else "")
        rows.append(dict(rank=rank, cls="S-mix", file=anchor["file"], line=anchor["line"], fn=anchor["fn"], obj=name,
                         why=tri[0]["why"] if tri else "", msg="`%s` walked with retail stride %s and host strides %s" % (
                             name, "/".join(map(str, retail)), "/".join(str(h) for h in sorted({x["h"] for x in used}))),
                         detail=detail, sites=[dict(file=x["file"], line=x["line"], fn=x["fn"], elem=x["elem"], kind=x["kind"], r=x["r"], h=x["h"], path=list(x["path"]), off=x["off"]) for x in used]))
    order = {"high": 0, "med": 1, "low": 2, "triaged": 3}
    rows.sort(key=lambda x: (order[x["rank"]], x["file"], x["line"]))
    return rows


def main():
    argv = sys.argv[1:]
    pos = _only.positional(sys.argv)
    only = _only.value(argv)
    files = [str(C.ROOT / f) for f in C.source_files(_only.read_all(argv), data=True)]
    if "--scope" in argv:
        subs = opt("--scope").split(",")
        files = [f for f in files if any(x in f for x in subs)]
        print("stridemix_audit: --scope parses %d file(s) only: the rows of the whole tree may differ" % len(files), file=sys.stderr)
    if pos:
        known = [f for f in files if any(f.endswith(p) for p in pos)]
        files = known + [str((C.ROOT / p).resolve()) for p in pos if not any(f.endswith(p) for f in known)]
    results = list(C.scan(files, file_scan, label="files", cache=True))
    if opt("--dump"):         # every access recorded for the objects whose name contains the argument
        for r in results:
            for a in r["acc"]:
                if opt("--dump") in a[0]:
                    print("access", r["path"], *a)
            for k, v in r["decl"].items():
                if opt("--dump") in k:
                    print("decl", r["path"], k, v)
    rows = analyse(results)
    if only:
        rows = [r for r in rows if _only.keep(only, r["file"], r["fn"], r["obj"])]
    for r in rows:
        if r["rank"] in ("high", "med") or "--all" in argv:
            print("[%s] %s %s:%d %s: %s (%s)" % (r["rank"].upper(), r["cls"], r["file"], r["line"], r["fn"], r["msg"], r["detail"]))
    if "--stats" in argv:
        objs = {}
        for r in results:
            for a in r["acc"]:
                objs.setdefault(a[0], set()).add((a[4], a[5]))
        print("stats: %d access record(s) on %d object(s); %d object(s) with two or more (retail, host) pairs; %d access(es) dropped for an unknown retail size" % (
            sum(len(r["acc"]) for r in results), len(objs), sum(1 for v in objs.values() if len(v) > 1), sum(r["unknown"] for r in results)))
    print("%d row(s): %d high, %d med, %d low, %d triaged; %d file(s)" % (
        len(rows), *(sum(1 for r in rows if r["rank"] == k) for k in ("high", "med", "low", "triaged")), len(results)))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(rows, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
