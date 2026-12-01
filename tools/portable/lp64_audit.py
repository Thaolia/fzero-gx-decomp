#!/usr/bin/env python3
"""Audit: code whose meaning changes between the PowerPC build and an LP64 (AArch64) port.

The matching sources are also compiled by the Switch port (AArch64, LP64, little-endian). The same
families of crash keep coming back from it (docs/PORTABLE_TYPES.md, the port's DECOMP_REQUESTS.md
M-040..M-051). This tool parses every source the port compiles twice with libclang, once for
`powerpc-none-eabi` and once for `aarch64-none-elf` (the port's flags and includes, without
`__MWERKS__`), and reports:

  L  layout-variant types: a struct/union whose size or any field offset differs between the two
     targets (pointers, `long`, `uptr` members...), and file-scope objects of such a type.
  A  raw offsets: `*(T *)((u8 *)p + C)`, `base + i * C`, `(uptr)obj + C` ... where the base is (or
     holds the address of) a layout-variant object. C is resolved to the field it names in the
     PowerPC layout and to where that field sits on LP64 (`A` = moved or wrong width, `A-same` =
     same offset and width, harmless). `A-view` is a cast of a typed object to another record type
     whose fields agree on PowerPC and disagree on LP64 (M-040's five views). `A-stride` is
     `(T *)(buf + C)` with T layout-variant and C a multiple of T's PowerPC size.
  B  pointer truncation: clang's -Wshorten-64-to-32 (plus -Wint-conversion, -Wpointer-to-int-cast,
     -Wint-to-pointer-cast), each hit classified `pointer` when the converted value derives from a
     pointer (a pointer cast, `&x`, a pointer-returning call, a pointer-typed field, a local integer
     assigned from those in the same function), `uptr` when it is only a value typed uptr/sptr, and
     `integer` otherwise (sizes, counters: harmless). Also explicit `(u32)(uptr)p`-style casts of
     pointer-derived values, and addresses rebuilt from a 32-bit value (`B-widen`).
  C  literal sizes: memset/memcpy/memmove and allocator calls whose constant size is n times the
     PowerPC sizeof of the layout-variant type the destination points to / is cast to.
  D  (heuristic) native multi-byte loads from buffers the same function filled through a loader,
     decompressor or DVD read, without FZGX_BE* / __lwbrx / __lhbrx.

Allocator and loader lists (name -> size / buffer argument index) are ALLOCATORS, MEMFUNCS and
LOADERS below; a callee whose name matches ALLOC_RE / LOADER_RE is also treated as one (its size
argument found by parameter name). Code under `#ifdef __MWERKS__` is not seen (no __MWERKS__), and
layout primers (`fzgx_*` functions) are skipped.

Run from the decomp root with the system python3:
  python3 tools/portable/lp64_audit.py [--compile-game PATH] [--port PORT_ROOT] [--port-include DIR]
      [--only SUBSTRING] [--jobs N] [--file COPY.c[=REL/PATH.c]]... [--root DIR]
      [--json OUT.json] [--md OUT.md]
`--compile-game` is the port's compile_game.json: its `ok` entries (`source` relative to src/) are
the files scanned (default: every C file of config/GFZE01/units.json). `--port-include` is the
port's generated include directory (default: `include/` next to compile_game.json). `--file`
scans only the given files (e.g. an old revision extracted with `git show`), reported under
REL/PATH when given. `--root` takes the headers from DIR/include instead of the tree's (an old
revision's include/ extracted with `git archive REV include | tar -x -C DIR`), so that an old source
is parsed against the headers it was written for.
"""
import collections
import ctypes
import json
import multiprocessing
import os
import re
import sys
from pathlib import Path

import clang.cindex as ci

sys.path.insert(0, str(Path(__file__).resolve().parent))
import _clang  # noqa: E402  (sets up the libclang library)
from _clang import K, ROOT  # noqa: E402

TK = ci.TypeKind
BO = ci.BinaryOperator
INT_KINDS = {TK.BOOL, TK.CHAR_U, TK.UCHAR, TK.CHAR16, TK.CHAR32, TK.USHORT, TK.UINT, TK.ULONG,
             TK.ULONGLONG, TK.CHAR_S, TK.SCHAR, TK.WCHAR, TK.SHORT, TK.INT, TK.LONG, TK.LONGLONG,
             TK.ENUM}
UPTR_NAMES = {"uptr", "sptr", "uintptr_t", "intptr_t", "ptrdiff_t", "size_t", "ssize_t"}
POINTERISH_TYPEDEFS = {"uptr", "sptr", "uintptr_t", "intptr_t"}

# name -> index of the size argument
MEMFUNCS = {"memset": 2, "memcpy": 2, "memmove": 2, "bzero": 1, "__memclr": 1, "memclr": 1,
            "fn_80008BA8": 2,   # memcpy(dst, src, size) (DOL copy routine, ~490 callers)
            "fn_80008BEC": 2,   # memset(dst, value, size) (~480 callers)
            "fn_800793D4": 2}   # byte fill (avdisp_tail.c)
COPYFUNCS = {"memcpy", "memmove", "fn_80008BA8"}
ALLOCATORS = {"OSAllocFromArenaLo": 0, "OSAllocFromArenaHi": 0, "OSAllocFromHeap": 1,
              "OSAllocFixed": None, "ARAlloc": 0, "malloc": 0, "calloc": 1,
              "fn_80008E34": 1,   # OSAllocFromHeap (heap.c)
              "fn_80009830": 1,   # heap allocation with file/line (heap.c)
              "fn_80009CD4": 1,   # resize a heap block (heap.c)
              "fn_80009CAC": 1,
              "fn_1_45D0": 1,     # main_rel heap allocation (heap, size, file, line)
              "fn_1_4630": 1}
ALLOC_RE = re.compile(r"(?i)(^|_)(m|c|re)?alloc|Alloc[A-Z_]|_alloc$")
# name -> indices of the buffer arguments the call fills (None: every pointer argument);
# "ret" in the tuple: the returned pointer is a buffer too
LOADERS = {"fn_1_458A0": (1,), "fn_1_45964": (1,), "fn_1_12860": (0, 1), "fn_1_12F78": (1,),
           "fn_1_1289C": ("ret", 0), "fn_1_1304C": ("ret",), "fn_1_12B88": (1, 2), "fn_1_1361C": (1,),
           "DVDRead": (1,), "DVDReadAsync": (1,), "DVDReadPrio": (1,), "DVDReadAsyncPrio": (1,),
           "DVDReadAbsAsyncPrio": (1,), "CARDRead": (1,),
           "CARDReadAsync": (1,), "__CARDRead": None}
LOADER_RE = re.compile(r"(?i)dvdread|lzss|lz_?dec|decomp|unpack|loadfile|readfile|cardread")
SWAP_RE = re.compile(r"(?i)lwbrx|lhbrx|bswap|fzgx_be|be(16|32)_|swap(16|32)")

_lib = ci.conf.lib
_lib.clang_Cursor_Evaluate.argtypes = [ci.Cursor]
_lib.clang_Cursor_Evaluate.restype = ctypes.c_void_p
_lib.clang_EvalResult_getKind.argtypes = [ctypes.c_void_p]
_lib.clang_EvalResult_getKind.restype = ctypes.c_int
_lib.clang_EvalResult_getAsLongLong.argtypes = [ctypes.c_void_p]
_lib.clang_EvalResult_getAsLongLong.restype = ctypes.c_longlong
_lib.clang_EvalResult_dispose.argtypes = [ctypes.c_void_p]
_lib.clang_getCursorUnaryOperatorKind.argtypes = [ci.Cursor]
_lib.clang_getCursorUnaryOperatorKind.restype = ctypes.c_int
UO_ADDROF, UO_DEREF, UO_MINUS = 5, 6, 8


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


def opts(name):
    return [sys.argv[i + 1] for i, a in enumerate(sys.argv) if a == name and i + 1 < len(sys.argv)]


# ---------------------------------------------------------------------------------------------
# Lightweight tree over libclang cursors (children and kinds are read once).

class N:
    __slots__ = ("c", "k", "ch", "p", "_t")

    def __init__(self, c, p):
        self.c, self.k, self.p, self.ch, self._t = c, c.kind, p, [], None

    @property
    def t(self):
        if self._t is None:
            self._t = self.c.type
        return self._t


def build(c, p=None):
    n = N(c, p)
    n.ch = [build(x, n) for x in c.get_children()]
    return n


def walk(n):
    stack = [n]
    while stack:
        x = stack.pop()
        yield x
        stack.extend(reversed(x.ch))


def strip(n):
    """Parentheses and implicit casts."""
    while n is not None and n.k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR) and len(n.ch) == 1:
        n = n.ch[0]
    return n


def operand(n):
    """The operand of a C-style cast (its last child; type references come first)."""
    return n.ch[-1] if n.ch else None


def strip_all(n):
    while n is not None:
        if n.k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR) and len(n.ch) == 1:
            n = n.ch[0]
        elif n.k == K.CSTYLE_CAST_EXPR and n.ch:
            n = operand(n)
        else:
            break
    return n


def uop(n):
    return _lib.clang_getCursorUnaryOperatorKind(n.c) if n.k == K.UNARY_OPERATOR else 0


def bop(n):
    try:
        return n.c.binary_operator if n.k in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR) else None
    except Exception:
        return None


SIZEOF_KINDS = {"CXX_UNARY_EXPR", "UNARY_EXPR", "OFFSET_OF_EXPR", "MEMBER_REF"}  # MEMBER_REF: offsetof


def has_sizeof(n):
    return any(x.k.name in SIZEOF_KINDS for x in walk(n))


def const(n):
    """Integer value of a constant expression without sizeof/offsetof, else None."""
    if n is None or n.k in (K.DECL_REF_EXPR,) or not n.t.get_canonical().kind in INT_KINDS:
        return None
    r = _lib.clang_Cursor_Evaluate(n.c)
    if not r:
        return None
    try:
        if _lib.clang_EvalResult_getKind(r) != 1:
            return None
        v = _lib.clang_EvalResult_getAsLongLong(r)
    finally:
        _lib.clang_EvalResult_dispose(r)
    return None if has_sizeof(n) else v


# ---------------------------------------------------------------------------------------------
# Types and layouts

def canon(t):
    return t.get_canonical()


def strip_arrays(t):
    t = canon(t)
    while t.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY):
        t = canon(t.get_array_element_type())
    return t


def tkey(t):
    """Layout key of a record type (its definition's location), else None."""
    t = strip_arrays(t)
    if t.kind != TK.RECORD:
        return None
    d = t.get_declaration()
    loc = d.location
    if loc.file is None:
        return None
    return f"{loc.file.name}:{loc.line}:{loc.column}"


def is_ptr(t):
    return canon(t).kind in (TK.POINTER, TK.BLOCKPOINTER)


def int_bits(t):
    t = canon(t)
    if t.kind not in INT_KINDS:
        return 0
    return t.get_size() * 8


def pointee(t):
    t = canon(t)
    if t.kind == TK.POINTER:
        return canon(t.get_pointee())
    if t.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
        return canon(t.get_array_element_type())
    return None


def typedef_name(t):
    """`uptr` for a value typed uptr (through typedef sugar), else ''."""
    for _ in range(4):
        if t.kind == TK.ELABORATED:
            t = t.get_named_type()
        if t.kind == TK.TYPEDEF:
            name = t.get_typedef_name() if hasattr(t, "get_typedef_name") else t.spelling
            if name in UPTR_NAMES:
                return name
            t = t.get_declaration().underlying_typedef_type
        else:
            break
    return ""


def record_layouts(tu, main):
    """Every complete struct/union seen in the TU: key -> layout (sizes in bytes, offsets in bits)."""
    out, names = {}, {}

    def visit(c, depth=0):
        for x in c.get_children():
            k = x.kind
            if k in (K.STRUCT_DECL, K.UNION_DECL) and x.is_definition():
                key = tkey(x.type)
                if key and key not in out:
                    size = x.type.get_size()
                    if size > 0:
                        fields = []
                        for f in x.type.get_fields():
                            ft = canon(f.type)
                            et, count = ft, None
                            if ft.kind == TK.CONSTANTARRAY:
                                count = ft.get_array_size()
                                et = strip_arrays(ft)
                            fields.append({
                                "name": f.spelling or "<anon>", "off": f.get_field_offsetof(),
                                "size": max(ft.get_size(), 0), "rec": tkey(ft),
                                "count": count, "esize": max(et.get_size(), 0),
                                "ptr": is_ptr(et), "bits": f.get_bitfield_width() if f.is_bitfield() else 0,
                                "type": f.type.spelling})
                        out[key] = {"name": x.spelling or x.type.spelling, "size": size,
                                    "union": k == K.UNION_DECL, "fields": fields}
                visit(x, depth + 1)
            elif k == K.TYPEDEF_DECL:
                key = tkey(x.underlying_typedef_type)
                if key and key not in names:
                    names[key] = x.spelling
                visit(x, depth + 1)
            elif k in (K.FUNCTION_DECL, K.COMPOUND_STMT, K.DECL_STMT, K.VAR_DECL, K.LINKAGE_SPEC):
                if k == K.FUNCTION_DECL and x.location.file is not None and x.location.file.name != main:
                    continue
                visit(x, depth + 1)

    visit(tu.cursor)
    for key, v in out.items():
        n = v["name"]
        if not n or "unnamed" in n or "anonymous" in n:
            v["name"] = names.get(key, n)
    return out


class Layouts:
    """PowerPC and LP64 layouts of the TU's records, keyed alike."""

    def __init__(self, a64, ppc):
        self.a64, self.ppc = a64, ppc
        self._variant = {}

    def both(self, key):
        return key in self.a64 and key in self.ppc

    def variant(self, key):
        if key is None or not self.both(key):
            return False
        if key not in self._variant:
            a, p = self.a64[key], self.ppc[key]
            v = a["size"] != p["size"] or len(a["fields"]) != len(p["fields"]) or any(
                fa["off"] != fp["off"] for fa, fp in zip(a["fields"], p["fields"]))
            self._variant[key] = v
        return self._variant[key]

    def name(self, key):
        return (self.a64.get(key) or self.ppc.get(key) or {}).get("name") or key

    def sizes(self, key):
        return self.ppc[key]["size"], self.a64[key]["size"]

    def resolve(self, key, off, depth=0):
        """The field at PowerPC byte offset `off` of record `key`: (path, lp64 offset, field, width
        mismatch info) or None. Offsets past the record are taken as array elements of it."""
        if not self.both(key) or depth > 8:
            return None
        psz, asz = self.sizes(key)
        idx, rem = (off // psz, off % psz) if psz and off >= psz else (0, off)
        base_a = idx * asz
        prefix = f"[{idx}]." if idx else ""
        pf, af = self.ppc[key]["fields"], self.a64[key]["fields"]
        for fp, fa in zip(pf, af):
            if fp["bits"]:
                continue
            o = fp["off"] // 8
            if o <= rem < o + max(fp["size"], 1):
                inner = rem - o
                if fp["rec"] and self.both(fp["rec"]):
                    ep, ea = self.sizes(fp["rec"])
                    k, r = (inner // ep, inner % ep) if fp["count"] and ep else (0, inner)
                    sub = self.resolve(fp["rec"], r, depth + 1)
                    sub_k = f"[{k}]" if fp["count"] else ""
                    if sub:
                        path, a_off, leaf = sub
                        return (f"{prefix}{fp['name']}{sub_k}.{path}", base_a + fa["off"] // 8 + k * ea + a_off, leaf)
                    return (f"{prefix}{fp['name']}{sub_k}+{r:#x}", base_a + fa["off"] // 8 + k * ea + r, fa)
                if fp["count"] and fp["esize"]:
                    k, r = inner // fp["esize"], inner % fp["esize"]
                    ae = fa["esize"]
                    suffix = f"[{k}]" + (f"+{r:#x}" if r else "")
                    return (f"{prefix}{fp['name']}{suffix}", base_a + fa["off"] // 8 + k * ae + r, fa)
                return (f"{prefix}{fp['name']}" + (f"+{inner:#x}" if inner else ""),
                        base_a + fa["off"] // 8 + inner, fa)
        return (f"{prefix}<padding+{rem:#x}>", None, None)

    def array_elements(self, key, path="", depth=0, out=None):
        """PowerPC element size -> (array path, LP64 element size) of every array of records in `key`."""
        out = {} if out is None else out
        if not self.both(key) or depth > 6:
            return out
        for fp, fa in zip(self.ppc[key]["fields"], self.a64[key]["fields"]):
            if fp["rec"] and self.both(fp["rec"]):
                if fp["count"]:
                    out.setdefault(fp["esize"], (f"{path}{fp['name']}[]", fa["esize"]))
                self.array_elements(fp["rec"], f"{path}{fp['name']}.", depth + 1, out)
        return out

    def leaves(self, key, ppc_base=0, a64_base=0, path="", depth=0, out=None):
        """Scalar leaves (ppc offset, lp64 offset, path, ppc size, lp64 size), two elements per array."""
        out = [] if out is None else out
        if not self.both(key) or depth > 6:
            return out
        for fp, fa in zip(self.ppc[key]["fields"], self.a64[key]["fields"]):
            if fp["bits"]:
                continue
            po, ao = ppc_base + fp["off"] // 8, a64_base + fa["off"] // 8
            name = f"{path}{fp['name']}"
            if fp["rec"] and self.both(fp["rec"]):
                ep, ea = self.sizes(fp["rec"])
                for k in range(min(fp["count"] or 1, 2)):
                    sub = f"{name}[{k}]." if fp["count"] else name + "."
                    self.leaves(fp["rec"], po + k * ep, ao + k * ea, sub, depth + 1, out)
            else:
                out.append((po, ao, name, fp["size"], fa["size"]))
        return out


# ---------------------------------------------------------------------------------------------
# Per-function analysis

def callee_name(n):
    if n.k != K.CALL_EXPR:
        return ""
    if n.c.spelling:
        return n.c.spelling
    f = strip_all(n.ch[0]) if n.ch else None
    return f.c.spelling if f is not None and f.k == K.DECL_REF_EXPR else ""


def var_of(n):
    """The VAR_DECL/PARM_DECL a DECL_REF_EXPR names, as a hashable key (USR or location)."""
    n = strip(n)
    if n is None or n.k != K.DECL_REF_EXPR:
        return None
    r = n.c.referenced
    if r is None or r.kind not in (K.VAR_DECL, K.PARM_DECL):
        return None
    return r.get_usr() or f"{r.location.line}:{r.location.column}:{r.spelling}"


class Func:
    """One function body: assignments of its locals, read back position-sensitively (the last
    assignment textually before a use reaches it; with none before, e.g. a loop, all of them)."""

    def __init__(self, fn, lay):
        self.fn, self.lay = fn, lay
        self.name = fn.c.spelling
        self.assigns = collections.defaultdict(list)   # var -> [(offset, rhs node)]
        self.vtype = {}
        self.locals = set()
        for x in walk(fn):
            if x.k in (K.VAR_DECL, K.PARM_DECL):
                key = x.c.get_usr() or f"{x.c.location.line}:{x.c.location.column}:{x.c.spelling}"
                self.vtype[key] = x.t
                self.locals.add(key)
                if x.k == K.VAR_DECL and x.ch and x.ch[-1].k not in (K.TYPE_REF, K.INIT_LIST_EXPR) \
                        and x.ch[-1].k.is_expression():
                    self.assigns[key].append((x.c.extent.end.offset, x.ch[-1], x))
            elif x.k == K.BINARY_OPERATOR and bop(x) == BO.Assign and len(x.ch) == 2:
                v = var_of(x.ch[0])
                if v:
                    self.assigns[v].append((x.c.extent.end.offset, x.ch[1], x))
        for v in self.assigns:
            self.assigns[v].sort(key=lambda t: t[0])
        self._memo, self._busy = {}, set()
        self.stride = {}
        for v, rhss in self.assigns.items():
            strides = {self.stride_of(strip(r)) for _, r, _ in rhss}
            if len(strides) == 1 and None not in strides:
                self.stride[v] = strides.pop()
        self.ptr = _AnyView(self, 0)
        self.vrec = _AnyView(self, 1)

    def _info(self, v, i):
        """(pointer evidence, variant record key, from-32-bit line, the record is an array element)
        of assignment i of v."""
        key = (v, i)
        if key in self._memo:
            return self._memo[key]
        if key in self._busy:
            return (None, None, None, None)
        self._busy.add(key)
        r = self.assigns[v][i][1]
        e = self.ptr_evidence(r)
        b = self.address_base(r)
        rec = b[0] if b and self.lay.variant(b[0]) else None
        arr = bool(rec and b[3])
        f32 = None
        if int_bits(self.vtype.get(v, r.t)) == 64 and not e:
            s_ = strip(r)
            if s_ is not None and s_.k != K.INTEGER_LITERAL and int_bits(s_.t) == 32 and const(s_) is None:
                f32 = r.c.location.line
        self._busy.discard(key)
        self._memo[key] = (e, rec, f32, arr)
        return self._memo[key]

    def reaching(self, v, pos):
        """Indices of the assignments of v that reach position pos."""
        rows = self.assigns.get(v) or []
        before = [i for i, row in enumerate(rows) if row[0] < pos]
        if not before:
            return list(range(len(rows)))
        last = before[-1]
        # an assignment inside an if/else that does not contain the use: every assignment of that
        # if statement may reach it (both branches)
        top, p = None, rows[last][2].p
        while p is not None and p.k != K.FUNCTION_DECL:
            if p.k == K.IF_STMT:
                e = p.c.extent
                if not (e.start.offset <= pos <= e.end.offset):
                    top = (e.start.offset, e.end.offset)
            p = p.p
        if top is None:
            return [last]
        return [i for i in before if top[0] <= rows[i][0] <= top[1]] or [last]

    def at(self, n, what):
        """Pointer evidence (0), variant record (1), from-32 line (2) or array-ness of that record (3)
        of the variable n names."""
        v = var_of(n)
        if v is None or v not in self.locals:
            return None
        for i in self.reaching(v, n.c.extent.start.offset):
            got = self._info(v, i)[what]
            if got:
                return got
        return None

    def stride_of(self, n):
        if n is None:
            return None
        if bop(n) == BO.Mul and len(n.ch) == 2:
            a, b = const(n.ch[0]), const(n.ch[1])
            if a is not None and b is None:
                return a
            if b is not None and a is None:
                return b
        if bop(n) == BO.Shl and len(n.ch) == 2:
            b = const(n.ch[1])
            if b is not None and const(n.ch[0]) is None and 0 < b < 16:
                return 1 << b
        v = var_of(n)
        if v and v in self.stride:
            return self.stride[v]
        return None

    def ptr_evidence(self, n, depth=0):
        n = strip(n) if n is not None else None
        if n is None or depth > 12:
            return None
        t = canon(n.t)
        if t.kind in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO):
            if n.k == K.CALL_EXPR:
                return f"call `{callee_name(n)}` returns a pointer"
            if n.k == K.MEMBER_REF_EXPR:
                return f"pointer field `{n.c.spelling}`"
            return f"pointer `{n.t.spelling}`"
        k = n.k
        if k == K.CSTYLE_CAST_EXPR:
            o = strip(operand(n))
            if o is not None and canon(o.t).kind in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY,
                                                      TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO):
                return f"cast from pointer `{o.t.spelling}`"
            return self.ptr_evidence(o, depth + 1)
        if k == K.UNARY_OPERATOR:
            return "&x" if uop(n) == UO_ADDROF else None
        b = bop(n)
        if b is not None and len(n.ch) == 2:
            if b == BO.Add:
                return self.ptr_evidence(n.ch[0], depth + 1) or self.ptr_evidence(n.ch[1], depth + 1)
            if b == BO.Sub:
                l, r = self.ptr_evidence(n.ch[0], depth + 1), self.ptr_evidence(n.ch[1], depth + 1)
                return l if l and not r else None
            if b in (BO.And, BO.Or) and (const(n.ch[1]) is not None or const(n.ch[0]) is not None):
                return self.ptr_evidence(n.ch[0], depth + 1) or self.ptr_evidence(n.ch[1], depth + 1)
            if b in (BO.Assign, BO.Comma):
                return self.ptr_evidence(n.ch[1], depth + 1)
            return None
        if k == K.CONDITIONAL_OPERATOR and len(n.ch) == 3:
            return self.ptr_evidence(n.ch[1], depth + 1) or self.ptr_evidence(n.ch[2], depth + 1)
        if k == K.DECL_REF_EXPR:
            e = self.at(n, 0)
            if e:
                return f"`{n.c.spelling}` holds {e}"
        return None

    def uptr_typed(self, n):
        n = strip(n)
        while n is not None and n.k == K.CSTYLE_CAST_EXPR:
            n = strip(operand(n))
        if n is None:
            return ""
        name = typedef_name(n.t)
        return name if name in POINTERISH_TYPEDEFS else ""

    def terms(self, n, sign=1, out=None, depth=0):
        """Additive terms of an address expression: [(sign, node)]; implicit casts stripped."""
        out = [] if out is None else out
        n = strip(n)
        b = bop(n)
        if depth < 12 and b in (BO.Add, BO.Sub) and len(n.ch) == 2:
            if b == BO.Sub and is_ptr(n.ch[0].t) and is_ptr(n.ch[1].t):
                out.append((sign, n))
                return out
            self.terms(n.ch[0], sign, out, depth + 1)
            self.terms(n.ch[1], sign if b == BO.Add else -sign, out, depth + 1)
        else:
            out.append((sign, n))
        return out

    def scale(self, n):
        """Byte scale of integer terms in pointer arithmetic `n` (1 for integer arithmetic,
        None when the pointer's element is a record: typed arithmetic, portable)."""
        t = canon(n.t)
        if t.kind != TK.POINTER:
            return 1
        e = canon(t.get_pointee())
        if e.kind in (TK.VOID,):
            return 1
        if e.kind == TK.RECORD or e.kind in (TK.CONSTANTARRAY,):
            return None
        sz = e.get_size()
        return sz if sz > 0 else None

    def address_base(self, n, depth=0):
        """(record key, extra PowerPC offset or None, description) of the object an address
        expression is based on, through casts, `&`, byte-array members and tainted locals."""
        n = strip(n)
        if n is None or depth > 10:
            return None
        k = n.k
        if k == K.CSTYLE_CAST_EXPR:
            o = strip(operand(n))
            if o is None:
                return None
            pt = pointee(o.t)
            if pt is not None and pt.kind == TK.RECORD:
                inner = strip(o.ch[0]) if o.k == K.UNARY_OPERATOR and uop(o) == UO_ADDROF and o.ch else None
                return (tkey(pt), 0, f"`{o.t.spelling}`", inner is not None and inner.k == K.ARRAY_SUBSCRIPT_EXPR)
            return self.address_base(o, depth + 1)
        if k == K.UNARY_OPERATOR and uop(n) == UO_ADDROF and n.ch:
            x = strip(n.ch[0])
            if x is None:
                return None
            st = strip_arrays(x.t)
            if st.kind == TK.RECORD:
                return (tkey(st), 0, f"`&{x.c.spelling or '...'}` ({x.t.spelling})",
                        canon(x.t).kind == TK.CONSTANTARRAY or x.k == K.ARRAY_SUBSCRIPT_EXPR)
            if x.k == K.ARRAY_SUBSCRIPT_EXPR and x.ch:
                inner = self.address_base(x.ch[0], depth + 1)
                idx = const(x.ch[1]) if len(x.ch) > 1 else None
                if inner and inner[1] is not None and idx is not None:
                    return (inner[0], inner[1] + idx * max(canon(x.t).get_size(), 1), inner[2], inner[3])
            return None
        if k == K.MEMBER_REF_EXPR:
            t = canon(n.t)
            if t.kind == TK.CONSTANTARRAY:
                et = strip_arrays(t)
                if et.kind == TK.RECORD:
                    return (tkey(et), 0, f"member `{n.c.spelling}` ({n.t.spelling})", True)
                f = n.c.referenced
                if f is not None and f.kind == K.FIELD_DECL:
                    pk = tkey(f.semantic_parent.type)
                    if pk and self.lay.both(pk):
                        for fp in self.lay.ppc[pk]["fields"]:
                            if fp["name"] == f.spelling:
                                return (pk, fp["off"] // 8, f"member `{f.spelling}` of `{self.lay.name(pk)}`", False)
            return None
        t = canon(n.t)
        if t.kind in (TK.POINTER,):
            pt = canon(t.get_pointee())
            if pt.kind == TK.RECORD:
                return (tkey(pt), 0, f"`{n.t.spelling}`", False)
        if t.kind == TK.CONSTANTARRAY:
            et = strip_arrays(t)
            if et.kind == TK.RECORD:
                return (tkey(et), 0, f"`{n.c.spelling}` ({n.t.spelling})", True)
        if k == K.DECL_REF_EXPR:
            rec = self.at(n, 1)
            if rec:
                return (rec, None, f"`{n.c.spelling}` (holds the address of `{self.lay.name(rec)}`)",
                        bool(self.at(n, 3)))
        b = bop(n)
        if b in (BO.Add, BO.Sub) and len(n.ch) == 2:
            # `p + i * size` stays inside the object; `p + C` past its PowerPC size (an aligned
            # buffer after it, a file header) does not
            for x in n.ch:
                r = self.address_base(x, depth + 1)
                if r and self.lay.variant(r[0]):
                    ps = self.lay.sizes(r[0])[0]
                    if any((const(y) or 0) >= ps for y in n.ch if y is not x):
                        return None
                    return (r[0], None, r[2], True)
        return None


class _AnyView:
    """`v in f.ptr`: some assignment of v (anywhere in the function) has the property."""

    def __init__(self, f, what):
        self.f, self.what = f, what

    def __contains__(self, v):
        return self[v] is not None

    def __getitem__(self, v):
        if v is None or v not in self.f.locals:
            return None
        for i in range(len(self.f.assigns.get(v) or [])):
            got = self.f._info(v, i)[self.what]
            if got:
                return got
        return None


class FileScan:
    def __init__(self, tu, path, report_as, lay):
        self.tu, self.path, self.report_as, self.lay = tu, path, report_as, lay
        self.findings = []
        self._lines = {}

    def text(self, fname, line):
        if fname not in self._lines:
            try:
                self._lines[fname] = Path(fname).read_text(errors="replace").splitlines()
            except OSError:
                self._lines[fname] = []
        ls = self._lines[fname]
        return ls[line - 1].strip()[:200] if 0 < line <= len(ls) else ""

    def where(self, n):
        loc = n.c.location if isinstance(n, N) else n
        fname = loc.file.name if loc.file else self.path
        shown = self.report_as if fname == self.path else (_clang.rel(fname) or fname)
        return fname, shown, loc.line

    def add(self, check, n, func, msg, cls="", **extra):
        fname, shown, line = self.where(n)
        row = {"check": check, "file": shown, "line": line, "function": func or "",
               "code": self.text(fname, line), "why": msg}
        if cls:
            row["class"] = cls
        row.update(extra)
        self.findings.append(row)


def target_pointee(n):
    """Pointee type of the pointer an address expression is converted to (the cast above it)."""
    p = n.p
    while p is not None and p.k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
        p = p.p
    if p is not None and p.k == K.CSTYLE_CAST_EXPR and is_ptr(p.t):
        return canon(p.t).get_pointee(), p
    return None, None


def check_A(fs, f, n):
    """n: an additive address expression (BINARY_OPERATOR + or -) not itself a term of a larger one."""
    lay = f.lay
    scale = f.scale(n)
    if scale is None:
        return
    terms = f.terms(n)
    consts, strides, bases, other = 0, [], [], []
    for sign, t in terms:
        c = const(t)
        if c is not None:
            consts += sign * c
            continue
        if has_sizeof(t) and not f.ptr_evidence(t):
            return  # a sizeof term: the offset is computed portably
        s = f.stride_of(t)
        if s is not None:
            strides.append(s)
            continue
        if is_ptr(t.t) or f.ptr_evidence(t) or f.at(t, 1):
            bases.append(t)
        else:
            other.append(t)
    if len(bases) != 1 or other or (consts == 0 and not strides):
        return
    consts *= scale
    strides = [s * scale for s in strides]
    tp, cast = target_pointee(n)
    if tp is None and not is_ptr(n.t):
        p = n.p
        while p is not None and p.k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
            p = p.p
        v = None
        if p is not None and bop(p) == BO.Assign and p.ch:
            v = var_of(p.ch[0])
        elif p is not None and p.k == K.VAR_DECL:
            v = p.c.get_usr()
        if v is None or (v not in f.vrec and v not in f.ptr):
            return  # integer arithmetic that is not used as an address
    base = f.address_base(bases[0])
    # (T *)(buf + C) with T layout-variant and C a multiple of its PowerPC size
    if (base is None or not lay.variant(base[0])) and tp is not None:
        tk = tkey(tp)
        if tk and lay.variant(tk):
            ps, as_ = lay.sizes(tk)
            hits = [s for s in strides if ps and s % ps == 0] + ([consts] if ps and consts and consts % ps == 0 else [])
            if hits and ps != as_:
                fs.add("A-stride", n, f.name,
                       f"`{lay.name(tk)}` is {ps:#x} bytes on PowerPC, {as_:#x} on LP64; offset/stride "
                       f"{', '.join(hex(h) for h in hits)} counts PowerPC elements",
                       type=lay.name(tk), offset=hits[0], ppc_size=ps, lp64_size=as_)
        return
    if base is None:
        if strides or consts:
            if f.ptr_evidence(bases[0]) and canon(bases[0].t).kind in INT_KINDS and tp is not None:
                fs.add("A-untyped", n, f.name,
                       f"raw offset {consts:#x} from an integer address of unknown type", offset=consts)
        return
    key, extra, desc, is_array = base
    if not lay.variant(key):
        return
    ps, as_ = lay.sizes(key)
    off = consts + (extra or 0)
    notes, bug = [], False
    elems = lay.array_elements(key)
    for s in strides:
        if s == ps and ps != as_:
            notes.append(f"stride {s:#x} = PowerPC sizeof(`{lay.name(key)}`), LP64 {as_:#x}")
            bug = True
        elif s in elems and elems[s][1] != s:
            notes.append(f"stride {s:#x} = PowerPC element size of `{elems[s][0]}`, LP64 {elems[s][1]:#x}")
            bug = True
        else:
            notes.append(f"stride {s:#x}")
    res = lay.resolve(key, off) if off >= 0 else None
    field = lp64 = None
    if res:
        field, lp64, leaf = res
        acc = canon(tp).get_size() if tp is not None and canon(tp).kind != TK.RECORD else 0
        if lp64 is None:
            notes.append(f"{off:#x} is padding of `{lay.name(key)}` on PowerPC")
        elif lp64 != off:
            notes.append(f"{off:#x} is `{field}` on PowerPC, at {lp64:#x} on LP64")
            bug = True
        else:
            notes.append(f"{off:#x} is `{field}`, same offset on LP64")
        if leaf is not None and acc and lp64 is not None:
            if leaf["ptr"] and leaf["count"] is None and acc != leaf["size"]:
                notes.append(f"the field is a pointer ({leaf['size']} bytes on LP64), accessed as {acc} bytes")
                bug = True
            elif tp is not None and is_ptr(tp) and not leaf["ptr"] and leaf["esize"] == 4:
                notes.append(f"accessed as a pointer ({acc} bytes) where the field is 4 bytes")
                bug = True
    elif off < 0:
        notes.append(f"negative offset {off:#x}")
    if extra is None:
        notes.append("base offset into the object unknown")
    check = "A" if bug else "A-same"
    if bug and off >= ps and not is_array:
        check = "A-beyond"
        notes.append(f"the offset is past the end of `{lay.name(key)}`: the type is probably a partial view")
    fs.add(check, n, f.name,
           f"base {desc}: `{lay.name(key)}` ({ps:#x} bytes PowerPC, {as_:#x} LP64); " + "; ".join(notes),
           type=lay.name(key), offset=off, field=field, lp64_offset=lp64, strides=strides)


def check_view(fs, f, n):
    """A C-style cast of a typed object to a pointer to another record type."""
    lay = f.lay
    if not is_ptr(n.t):
        return
    to = strip_arrays(canon(n.t).get_pointee())
    tk = tkey(to)
    if not tk or not lay.both(tk):
        return
    o = strip(operand(n))
    if o is None:
        return
    if o.k == K.UNARY_OPERATOR and uop(o) == UO_ADDROF and o.ch:
        src_t = strip_arrays(strip(o.ch[0]).t) if strip(o.ch[0]) is not None else None
    else:
        pt = pointee(o.t)
        src_t = strip_arrays(pt) if pt is not None else None
    sk = tkey(src_t) if src_t is not None else None
    if not sk or sk == tk or not lay.both(sk) or not (lay.variant(sk) or lay.variant(tk)):
        return
    src = {po: (ao, path, psz, asz) for po, ao, path, psz, asz in lay.leaves(sk)}
    conflicts = []
    for po, ao, path, psz, asz in lay.leaves(tk):
        s = src.get(po)
        if s and s[0] != ao and not PAD_RE.search(path.rsplit(".", 1)[-1]):
            conflicts.append(f"`{path}` (+{po:#x}): {ao:#x} in the view, {s[0]:#x} in `{lay.name(sk)}` (`{s[1]}`)")
    (sp, sa), (tp_, ta) = lay.sizes(sk), lay.sizes(tk)
    overflow = tp_ <= sp and ta > sa
    if not conflicts and not overflow:
        return
    why = (f"`{lay.name(sk)}` ({sp:#x}/{sa:#x}) viewed as `{lay.name(tk)}` ({tp_:#x}/{ta:#x}) "
           f"(PowerPC/LP64 sizes)")
    if overflow:
        why += f"; the view is {ta - sa:#x} bytes larger than the object on LP64"
    if conflicts:
        why += f"; {len(conflicts)} field(s) at the same PowerPC offset differ on LP64: " + "; ".join(conflicts[:3])
    fs.add("A-view", n, f.name, why, source_type=lay.name(sk), view_type=lay.name(tk), conflicts=len(conflicts),
           overflow=overflow)


def size_arg_index(n, name):
    if name in MEMFUNCS:
        return MEMFUNCS[name]
    if name in ALLOCATORS:
        return ALLOCATORS[name]
    if ALLOC_RE.search(name):
        ref = n.c.referenced
        if ref is not None:
            for i, a in enumerate(ref.get_arguments()):
                if re.search(r"(?i)size|len|bytes|^n$|count", a.spelling or ""):
                    return i
            args = list(ref.get_arguments())
            if len(args) == 1 and canon(args[0].type).kind in INT_KINDS:
                return 0
    return None


def check_C(fs, f, n, name):
    lay = f.lay
    idx = size_arg_index(n, name)
    args = [x for x in n.ch[1:]]
    if idx is None or idx >= len(args):
        return
    sz = strip(args[idx])
    c, mult = const(sz), None
    if c is None and sz is not None and bop(sz) == BO.Mul and len(sz.ch) == 2:
        a, b = const(sz.ch[0]), const(sz.ch[1])
        c = a if a is not None and b is None else b if b is not None and a is None else None
        mult = "n *"
    if c is None or c <= 0:
        return
    cands = []
    if name in MEMFUNCS:
        for a in args[:2 if name in COPYFUNCS else 1]:
            o = strip(a)
            if o is not None and o.k == K.UNARY_OPERATOR and uop(o) == UO_ADDROF and o.ch:
                cands.append(strip_arrays(strip(o.ch[0]).t))
            elif o is not None:
                pt = pointee(o.t)
                if pt is not None:
                    cands.append(strip_arrays(pt))
                bare = strip_all(o)
                if bare is not None and bare.k == K.DECL_REF_EXPR:
                    rec = f.at(bare, 1)
                    if rec:
                        cands.append(rec)
    else:
        p = n.p
        while p is not None and p.k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
            if p.k == K.CSTYLE_CAST_EXPR and is_ptr(p.t):
                cands.append(strip_arrays(canon(p.t).get_pointee()))
            p = p.p
        if p is not None and p.k == K.BINARY_OPERATOR and bop(p) == BO.Assign and p.ch:
            pt = pointee(p.ch[0].t)
            if pt is not None:
                cands.append(strip_arrays(pt))
            v = var_of(p.ch[0])
            if v in f.vrec:
                cands.append(f.vrec[v])
        elif p is not None and p.k == K.VAR_DECL:
            pt = pointee(p.t)
            if pt is not None:
                cands.append(strip_arrays(pt))
    seen = set()
    for t in cands:
        k = t if isinstance(t, str) else tkey(t)
        if not k or k in seen or not lay.variant(k):
            continue
        seen.add(k)
        ps, as_ = lay.sizes(k)
        if ps != as_ and ps and c % ps == 0:
            fs.add("C", n, f.name,
                   f"`{name}` size {mult + ' ' if mult else ''}{c:#x} ({c}) = {c // ps} x PowerPC sizeof(`{lay.name(k)}`) "
                   f"= {ps:#x}; LP64 sizeof is {as_:#x}", callee=name, size=c, type=lay.name(k),
                   ppc_size=ps, lp64_size=as_)
            return


def native_load(n):
    """A read of a 2/4/8-byte scalar through a dereference, subscript or `->`: the address node."""
    t = canon(n.t)
    if t.kind not in INT_KINDS and t.kind not in (TK.FLOAT, TK.DOUBLE):
        return None
    if t.get_size() not in (2, 4, 8):
        return None
    if n.k == K.UNARY_OPERATOR and uop(n) == UO_DEREF and n.ch:
        return n.ch[0]
    if n.k == K.ARRAY_SUBSCRIPT_EXPR and n.ch:
        return n.ch[0]
    if n.k == K.MEMBER_REF_EXPR and n.ch:
        b = n.ch[0]
        if is_ptr(b.t):
            return b
    return None


def is_read(n):
    p = n.p
    while p is not None and p.k in (K.PAREN_EXPR,):
        n, p = p, p.p
    if p is None:
        return True
    if p.k in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR) and p.ch and p.ch[0] is n and \
            bop(p) in (BO.Assign,):
        return False
    if p.k == K.UNARY_OPERATOR and uop(p) == UO_ADDROF:
        return False
    return True


def root_var(n, depth=0):
    """The variable an address expression is based on: `v`, `(T *)v`, `v + C`, `(u8 *)v + i`."""
    n = strip_all(n)
    if n is None or depth > 8:
        return None
    if n.k == K.DECL_REF_EXPR:
        return var_of(n)
    b = bop(n)
    if b in (BO.Add, BO.Sub) and len(n.ch) == 2:
        for x in n.ch:
            sx = strip_all(x)
            if sx is not None and (is_ptr(sx.t) or int_bits(sx.t) == 64 or sx.k != K.DECL_REF_EXPR or
                                   canon(sx.t).kind in INT_KINDS):
                r = root_var(x, depth + 1)
                if r and (is_ptr(strip(x).t) or int_bits(strip(x).t) >= 32):
                    return r
    return None


def check_D(fs, f):
    bufs = {}
    for x in walk(f.fn):
        if x.k != K.CALL_EXPR:
            continue
        name = callee_name(x)
        spec = LOADERS.get(name, "re" if LOADER_RE.search(name or "") else False)
        if spec is False:
            continue
        args = x.ch[1:]
        idxs = range(len(args)) if spec in (None, "re") else [i for i in spec if isinstance(i, int)]
        for i in idxs:
            if i >= len(args):
                continue
            a = strip_all(args[i])
            if a is None or (a.k == K.UNARY_OPERATOR and uop(a) == UO_ADDROF):
                continue
            if canon(a.t).kind == TK.POINTER and strip_arrays(canon(a.t).get_pointee()).kind == TK.RECORD:
                continue
            v = root_var(a)
            if v:
                bufs.setdefault(v, (name, x.c.location.line))
        if spec not in (None, "re", False) and "ret" in spec or spec == "re":
            p = x.p
            while p is not None and p.k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
                p = p.p
            if p is not None and p.k == K.BINARY_OPERATOR and bop(p) == BO.Assign:
                v = var_of(p.ch[0])
                if v:
                    bufs.setdefault(v, (name, x.c.location.line))
            elif p is not None and p.k == K.VAR_DECL:
                key = p.c.get_usr() or f"{p.c.location.line}:{p.c.location.column}:{p.c.spelling}"
                bufs.setdefault(key, (name, x.c.location.line))
    if not bufs:
        return
    for _ in range(4):
        grew = False
        for v, rhss in f.assigns.items():
            if v in bufs:
                continue
            for _, r, _ in rhss:
                w = root_var(r)
                if w in bufs:
                    bufs[v] = bufs[w]
                    grew = True
                    break
        if not grew:
            break
    for x in walk(f.fn):
        addr = native_load(x)
        if addr is None or not is_read(x):
            continue
        w = root_var(addr)
        if w not in bufs:
            continue
        hit = (strip_all(addr).c.spelling or "buffer", bufs[w])
        p, swapped = x.p, False
        while p is not None and p.k != K.FUNCTION_DECL:
            if p.k == K.CALL_EXPR and SWAP_RE.search(callee_name(p)):
                swapped = True
                break
            p = p.p
        if swapped:
            continue
        fs.add("D", x, f.name,
               f"native {canon(x.t).get_size()}-byte load from `{hit[0]}`, filled by `{hit[1][0]}` (line {hit[1][1]})",
               loader=hit[1][0])


def check_B_ast(fs, f, x):
    """Explicit truncation `(u32)(uptr)p` and addresses rebuilt from 32-bit values."""
    if x.k == K.CSTYLE_CAST_EXPR:
        if int_bits(x.t) == 32 and x.ch:
            o = strip(operand(x))
            if o is not None and int_bits(o.t) == 64:
                e = f.ptr_evidence(o)
                if e:
                    fs.add("B", x, f.name, f"explicit cast to `{x.t.spelling}` of a pointer value ({e})",
                           cls="pointer", how="explicit")
                elif f.uptr_typed(o):
                    fs.add("B", x, f.name, f"explicit cast to `{x.t.spelling}` of a `{f.uptr_typed(o)}` value",
                           cls="uptr", how="explicit")
        if is_ptr(x.t) and x.ch:
            o = strip(operand(x))
            terms = f.terms(o) if o is not None else []
            for _, t in terms:
                line = f.at(t, 2) if int_bits(t.t) == 64 else None
                if line:
                    fs.add("B-widen", x, f.name,
                           f"address built from `{t.c.spelling}`, which holds a 32-bit value (line {line})",
                           cls="pointer")
                    break


def sink_kind(n):
    """Where an implicitly converted value goes: field, array, global, local, argument, return."""
    p = n.p
    while p is not None and p.k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
        n, p = p, p.p
    if p is None:
        return "?"
    if p.k == K.BINARY_OPERATOR and bop(p) == BO.Assign and p.ch:
        lhs = strip(p.ch[0])
        if lhs is None:
            return "?"
        if lhs.k == K.MEMBER_REF_EXPR:
            return "field"
        if lhs.k == K.ARRAY_SUBSCRIPT_EXPR:
            return "array"
        if lhs.k == K.UNARY_OPERATOR:
            return "memory"
        if lhs.k == K.DECL_REF_EXPR:
            r = lhs.c.referenced
            if r is not None and r.kind == K.VAR_DECL and r.semantic_parent is not None and \
                    r.semantic_parent.kind == K.TRANSLATION_UNIT:
                return "global"
            return "local"
        return "?"
    if p.k == K.VAR_DECL:
        return "local"
    if p.k == K.CALL_EXPR:
        return "argument"
    if p.k == K.RETURN_STMT:
        return "return"
    if p.k == K.COMPOUND_ASSIGNMENT_OPERATOR:
        return "compound"
    if p.k == K.INIT_LIST_EXPR:
        return "initializer"
    return p.k.name.lower()


PAD_RE = re.compile(r"(?i)^_?pad|^reserved|^unused|^filler")
DIAG_SHORTEN = re.compile(r"implicit conversion loses integer precision")
DIAG_P2I = re.compile(r"incompatible pointer to integer conversion|cast to smaller integer type")
DIAG_I2P = re.compile(r"cast to '.*' from smaller integer type|incompatible integer to pointer conversion")


def per_file(job):
    path, report_as, a64_args, ppc_args, inc = job
    if "index" not in _worker:
        _worker["index"] = ci.Index.create()
    idx = _worker["index"]
    try:
        ppc_tu = idx.parse(path, args=ppc_args)
        a64_tu = idx.parse(path, args=a64_args)
    except ci.TranslationUnitLoadError as e:
        return {"path": report_as, "error": str(e), "findings": [], "types": {}, "globals": []}
    errors = [str(d) for d in a64_tu.diagnostics if d.severity >= 3]
    lay = Layouts(record_layouts(a64_tu, path), record_layouts(ppc_tu, path))
    fs = FileScan(a64_tu, path, report_as, lay)
    funcs, impl, skipped = [], {}, []
    for c in a64_tu.cursor.get_children():
        if c.kind != K.FUNCTION_DECL or not c.is_definition() or c.location.file is None:
            continue
        fname = c.location.file.name
        if fname != path and not fname.startswith(inc):
            continue
        if "fzgx_" in c.spelling:
            skipped.append((fname, c.extent.start.line, c.extent.end.line))
            continue
        funcs.append(build(c))
    variant_globals = []
    for c in a64_tu.cursor.get_children():
        if c.kind == K.VAR_DECL and c.location.file is not None and c.location.file.name == path:
            k = tkey(c.type)
            if k and lay.variant(k):
                ps, as_ = lay.sizes(k)
                variant_globals.append({"name": c.spelling, "file": report_as, "line": c.location.line,
                                        "type": c.type.spelling, "record": lay.name(k),
                                        "ppc_size": ps, "lp64_size": as_, "definition": c.is_definition()})
    owner = {}
    for fn in funcs:
        f = Func(fn, lay)
        for x in walk(fn):
            if x.k == K.UNEXPOSED_EXPR and len(x.ch) == 1 and int_bits(x.t) == 32 and int_bits(x.ch[0].t) == 64:
                ext = x.c.extent
                if ext.start.file is not None:
                    impl.setdefault((ext.start.file.name, ext.start.line), []).append(
                        (ext.start.column, ext.end.column if ext.end.line == ext.start.line else 10 ** 6, x, f))
            if x.k == K.BINARY_OPERATOR and bop(x) in (BO.Add, BO.Sub):
                p = x.p
                while p is not None and p.k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
                    p = p.p
                if not (p is not None and bop(p) in (BO.Add, BO.Sub)):
                    check_A(fs, f, x)
            elif x.k == K.CSTYLE_CAST_EXPR:
                check_view(fs, f, x)
            elif x.k == K.CALL_EXPR:
                name = callee_name(x)
                if name:
                    check_C(fs, f, x, name)
            check_B_ast(fs, f, x)
        check_D(fs, f)
        s, e = fn.c.extent.start, fn.c.extent.end
        owner[(fn.c.location.file.name, s.line, e.line)] = f.name
    for d in a64_tu.diagnostics:
        msg = d.spelling
        loc = d.location
        if loc.file is None:
            continue
        fname = loc.file.name
        if fname != path and not fname.startswith(inc):
            continue
        func = next((nm for (fl, a, b), nm in owner.items() if fl == fname and a <= loc.line <= b), "")
        if (fname.startswith(inc) and not func) or any(fl == fname and a <= loc.line <= b for fl, a, b in skipped):
            continue
        if DIAG_SHORTEN.search(msg):
            cand = [(e - s, x, f) for s, e, x, f in impl.get((fname, loc.line), []) if s <= loc.column <= e]
            cls, why, sink = "integer", "", "?"
            hit = None
            if cand:
                _, x, f = min(cand, key=lambda t: t[0])
                hit = (x, f)
            if hit:
                x, f = hit
                e = f.ptr_evidence(x.ch[0])
                sink = sink_kind(x)
                if e:
                    cls, why = "pointer", e
                elif f.uptr_typed(x.ch[0]):
                    cls, why = "uptr", f"`{f.uptr_typed(x.ch[0])}`-typed value"
                else:
                    why = f"`{x.ch[0].t.spelling}` value"
            else:
                why = "conversion not located in the AST"
                cls = "unresolved"
            fs.add("B", loc, func, f"{msg}: {why}", cls=cls, how="implicit", sink=sink)
        elif DIAG_P2I.search(msg):
            fs.add("B", loc, func, msg, cls="pointer", how="pointer-to-int")
        elif DIAG_I2P.search(msg):
            fs.add("B-widen", loc, func, msg, cls="pointer", how="int-to-pointer")
    types = {}
    for key in lay.a64:
        if lay.variant(key):
            ps, as_ = lay.sizes(key)
            moved = sum(1 for fa, fp in zip(lay.a64[key]["fields"], lay.ppc[key]["fields"]) if fa["off"] != fp["off"])
            k = _clang.rel(key.split(":")[0]) or key.split(":")[0]
            types[f"{k}:{':'.join(key.split(':')[1:])}"] = {"name": lay.name(key), "ppc_size": ps,
                                                            "lp64_size": as_, "moved_fields": moved}
    return {"path": report_as, "errors": errors[:5], "findings": fs.findings, "types": types,
            "globals": variant_globals}


_worker = {}


# ---------------------------------------------------------------------------------------------

def module_of(rel):
    parts = rel.split("/")
    if parts[0] == "rel" and len(parts) > 2:
        return parts[1]
    if parts[0] == "src" and len(parts) > 3 and parts[1] == "rel":
        return parts[2]
    return "main(dol)" if "dol/" in rel else parts[0]


def main():
    port = Path(opt("--port", str(Path.home() / "dev/claude/fzero-gx-port")))
    root = Path(opt("--root", str(ROOT))).resolve()
    cg = opt("--compile-game")
    port_inc = opt("--port-include")
    if port_inc is None:
        port_inc = str(Path(cg).parent / "include") if cg else str(port / "build/probe/include")
    common = ["-std=gnu11", "-ffreestanding", "-nostdinc", "-fno-builtin", "-fsigned-char", "-D__SWITCH__",
              "-include", str(port / "src/compat/mwcc_intrinsics.h"), "-I", str(port / "src/compat"),
              "-I", str(root / "include"), "-I", port_inc,
              "-DBUILD_VERSION=0", "-DVERSION_GFZE01", "-DNDEBUG=1", "-D__declspec(x)=",
              "-Wshorten-64-to-32", "-Wint-conversion", "-Wno-error=int-conversion",
              "-Wpointer-to-int-cast", "-Wint-to-pointer-cast", "-Wno-error=incompatible-pointer-types",
              "-ferror-limit=0"]
    files = []
    extra = opts("--file")
    if extra:
        for spec in extra:
            src, _, as_ = spec.partition("=")
            src = str(Path(src).resolve())
            files.append((src, as_ or (_clang.rel(src) or src), str(ROOT / "src" / Path(as_).parent) if as_ else None))
    else:
        if cg:
            rows = json.loads(Path(cg).read_text())
            rels = sorted({"src/" + r["source"] for r in rows if r.get("ok")})
        else:
            rels = _clang.source_files([])
        if "--only" in sys.argv:
            rels = [r for r in rels if opt("--only") in r]
        files = [(str(ROOT / r), r, None) for r in rels if (ROOT / r).exists()]
    jobs = []
    for path, as_, incdir in files:
        add = ["-I", incdir] if incdir else []
        jobs.append((path, as_, ["--target=aarch64-none-elf"] + common + add,
                     ["--target=powerpc-none-eabi"] + common + add, str(root / "include")))
    njobs = int(opt("--jobs", os.cpu_count() or 1))
    results = []
    if njobs <= 1:
        it = map(per_file, jobs)
        pool = None
    else:
        pool = multiprocessing.get_context("fork").Pool(njobs)
        it = pool.imap(per_file, jobs, chunksize=2)
    try:
        for n, r in enumerate(it, 1):
            if n % 250 == 0:
                print(f"{n}/{len(jobs)} files", file=sys.stderr)
            results.append(r)
    finally:
        if pool is not None:
            pool.close()
            pool.join()
    report(results)


def report(results):
    seen, findings = set(), []
    for r in results:
        for row in r["findings"]:
            k = (row["check"], row["file"], row["line"], row["why"])
            if k in seen:
                continue
            seen.add(k)
            row["module"] = module_of(row["file"])
            findings.append(row)
    types, globs = {}, []
    for r in results:
        types.update(r["types"])
        globs.extend(r["globals"])
    errs = {r["path"]: r.get("errors") or r.get("error") for r in results if r.get("errors") or r.get("error")}

    def bucket(row):
        if row["check"] == "B":
            return f"B:{row.get('class')}"
        return row["check"]

    counts = collections.Counter(bucket(r) for r in findings)
    per_mod = collections.defaultdict(collections.Counter)
    per_file_ = collections.defaultdict(collections.Counter)
    for r in findings:
        per_mod[r["module"]][bucket(r)] += 1
        per_file_[r["file"]][bucket(r)] += 1
    rep = {"files": len(results), "counts": dict(counts), "per_module": {m: dict(c) for m, c in per_mod.items()},
           "variant_types": types, "variant_globals": globs, "parse_errors": errs, "findings": findings}
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(rep, indent=1) + "\n")
    order = ["A", "A-view", "A-stride", "A-beyond", "C", "B:pointer", "B-widen", "B:uptr", "D", "A-same", "A-untyped",
             "B:integer", "B:unresolved"]
    main_checks = ["A", "A-view", "A-stride", "C", "B:pointer", "B-widen"]
    print(f"{len(results)} files, {len(types)} layout-variant types, {len(globs)} variant globals")
    for k in order:
        if counts.get(k):
            print(f"  {k:12} {counts[k]}")
    if opt("--md"):
        md = ["# LP64 audit (tools/portable/lp64_audit.py)", "",
              f"{len(results)} files scanned; {len(types)} layout-variant record types; "
              f"{len(globs)} file-scope objects of a variant type; {len(errs)} files with libclang errors.", "",
              "| check | count | meaning |", "|---|---|---|"]
        meaning = {"A": "raw PowerPC offset/stride into a layout-variant object: moved field or wrong width",
                   "A-view": "typed object cast to another record whose layout disagrees on LP64",
                   "A-stride": "(T *)(buf + C): C counts PowerPC sizeof(T)",
                   "C": "constant size = n x PowerPC sizeof of the destination's variant type",
                   "B:pointer": "pointer-derived value truncated to 32 bits",
                   "B-widen": "address built from a 32-bit value",
                   "B:uptr": "uptr/sptr-typed value truncated (origin unknown, likely an address)",
                   "D": "HEURISTIC: native multi-byte load from a loader-filled buffer",
                   "A-beyond": "offset past the end of the base's declared type (partial view; JSON only)",
                   "A-same": "raw offset into a variant object that lands on the same field (harmless)",
                   "A-untyped": "raw offset from an integer address of unknown type (JSON only)",
                   "B:integer": "64->32 truncation of a non-pointer value (JSON only)",
                   "B:unresolved": "diagnostic not mapped to the AST (JSON only)"}
        for k in order:
            if counts.get(k):
                md.append(f"| {k} | {counts[k]} | {meaning[k]} |")
        md += ["", "## Per module", "", "| module | " + " | ".join(main_checks + ["D"]) + " |",
               "|---|" + "---|" * (len(main_checks) + 1)]
        for m, c in sorted(per_mod.items(), key=lambda kv: -sum(kv[1][k] for k in main_checks)):
            md.append(f"| {m} | " + " | ".join(str(c.get(k, 0)) for k in main_checks + ["D"]) + " |")
        md += ["", "## Top 20 files (checks A, A-view, A-stride, C, B:pointer, B-widen)", "",
               "| file | total | " + " | ".join(main_checks) + " |", "|---|---|" + "---|" * len(main_checks)]
        top = sorted(per_file_.items(), key=lambda kv: -sum(kv[1][k] for k in main_checks))[:20]
        for fl, c in top:
            md.append(f"| {fl} | {sum(c[k] for k in main_checks)} | " + " | ".join(str(c.get(k, 0)) for k in main_checks) + " |")
        for k in main_checks + ["D"]:
            rows = [r for r in findings if bucket(r) == k]
            if not rows:
                continue
            if k == "A-view":
                pairs = collections.defaultdict(list)
                for r in rows:
                    pairs[(r["source_type"], r["view_type"])].append(r)
                md += ["", f"## A-view ({len(rows)} casts, {len(pairs)} object/view type pairs)", "",
                       "| object type | view type | casts | first site | function | why |", "|---|---|---|---|---|---|"]
                for (st, vt), rs in sorted(pairs.items(), key=lambda kv: -len(kv[1])):
                    r = min(rs, key=lambda r: (r["file"], r["line"]))
                    why = r["why"].replace("|", "\\|")
                    md.append(f"| `{st}` | `{vt}` | {len(rs)} | {r['file']}:{r['line']} | {r['function']} | {why} |")
                continue
            title = f"## {k}" + (" (heuristic)" if k == "D" else "")
            md += ["", title, "", "| file:line | function | code | why |", "|---|---|---|---|"]
            for r in sorted(rows, key=lambda r: (r["file"], r["line"])):
                code = r["code"].replace("|", "\\|")
                why = r["why"].replace("|", "\\|")
                md.append(f"| {r['file']}:{r['line']} | {r['function']} | `{code}` | {why} |")
        if errs:
            md += ["", "## Files with libclang errors", ""] + [f"- {p}: {e if isinstance(e, str) else e[0]}" for p, e in sorted(errs.items())]
        Path(opt("--md")).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    main()
