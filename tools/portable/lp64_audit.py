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
  X  cross-object views (the port's M-050, M-056): an access through the address of a global
     (`&g`, an array global, `&g[k]`, `&g.m`, casts, `+ C`, and locals assigned from those) whose
     extent (offset + width, 1 for an address `&g + C` passed to a call; a member's offset + size; a memset/memcpy constant size; a record view
     passed on whole) passes the object. The object's size is its C definition in the scanned files
     (or `--index`) and its retail size from config/GFZE01/**/symbols.txt. `X-retail`: the PowerPC
     extent passes the retail symbol, i.e. the code relies on the next retail objects being
     adjacent (listed as "lands on"), which only MWCC's link guarantees. `X-def`: within retail,
     past the C definition. `X-lp64`: only the AArch64 extent passes the C definition. `X-copy`: a
     `<function>__[fzgx_obj_]<retail object>` defined as storage of its own instead of an alias, and
     named by a function body
     (`X-copy-const`, info: a const copy, same bytes, harmless).
     Asm-label aliases resolve to their owner; FZGX_OWNER byte views (`*__fzgx_owner`) are skipped.
  P  call/definition ABI mismatches (M-049, M-055): every direct call (function pointers skipped) is
     compared with the function's definition (anywhere in the scanned files, or `--index`), using
     the arguments' AArch64 classes as passed after the declaration in scope converted (or, when
     unprototyped, promoted) them. `P-trunc` pointer or uptr-typed value into a parameter narrower
     than 64 bits, `P-widen` 32-bit value into a pointer/uptr parameter, `P-float` float/double
     or integer/floating register class (`P-int64`, info: a 32-bit integer into a non-address
     64-bit parameter, zero-extended by AArch64), `P-struct` struct by value against anything else,
     `P-count` fewer arguments while the definition reads a missing one (`P-count-info`: missing
     ones unread, or extras; `P-unread`: a mismatch on a parameter never read), `P-ret` result
     used while the definition returns void or another class (`P-struct-reg`, info: a struct of
     <= 8 bytes against an integer in the same register). `mode`: `unproto` (unprototyped
     declaration), `proto` (prototype that disagrees with the definition), `knr` (K&R definition
     in scope), `cast` (call through a cast of the function).

Verdicts. Every row has a `severity`: `defect` (A, I, A-view, A-stride, C, C-infer, B:pointer,
B-widen, B:uptr, D, X-*, P-trunc/widen/float/struct/count/ret, P-decl) or `info` (A-same, I-same,
I-ambiguous, I-beyond, A-beyond, A-untyped, B:integer, B:uptr-int, B:unresolved, P-int64,
P-count-info, P-struct-reg, P-unread, X-copy-const: INFO_BUCKETS). The summary prints the defect
count and the informational count apart; the JSON keeps every row (`--defects-only` drops the
informational ones). False-positive patterns handled, each with its precise condition:
  - `B:uptr-int`: a uptr/sptr-typed value that is not an address, so truncating it loses nothing:
    every assignment reaching it (position-sensitive, local variables only; parameters are unknown)
    is a literal, a value of at most 32 bits, a value masked to 32 bits, a difference of two
    addresses or arithmetic of those; or an explicit cast only compared with constants / switched on.
    A difference of two addresses is also not B:pointer.
  - A: `(uptr)&((T *)0)->member` (offsetof spelled as a null-pointer member address) is evaluated
    by libclang for the AArch64 layout only and is portable by construction: such a term makes the
    expression a typed offset (like sizeof). Gap: its record type is not compared with the base's.
  - A-view: the operand is an expansion of FZGX_RUN / FZGX_RUN_ADDR (it names the real object).
  - B-widen: `v = 32-bit value; v += address` (a later compound assignment of an address-like
    value makes the variable an address, not a 32-bit value).

Allocator and loader lists (name -> size / buffer argument index) are ALLOCATORS, MEMFUNCS and
LOADERS below; a callee whose name matches ALLOC_RE / LOADER_RE is also treated as one (its size
argument found by parameter name). Code under `#ifdef __MWERKS__` is not seen (no __MWERKS__), and
layout primers (`fzgx_*` functions) are skipped.

Run from the decomp root with the system python3:
  python3 tools/portable/lp64_audit.py [--compile-game PATH] [--port PORT_ROOT] [--port-include DIR]
      [--only SUBSTRING] [--jobs N] [--file COPY.c[=REL/PATH.c]]... [--root DIR]
      [--index REPORT.json] [--raw OUT.pickle | --from-raw IN.pickle] [--json OUT.json] [--md OUT.md]
      [--defects-only]
`--defects-only` drops the informational rows (INFO_BUCKETS) from the JSON and the Markdown; the counts
and the `defects` / `info` totals always cover every row. Every row carries `severity`.
`--compile-game` is the port's compile_game.json: its `ok` entries (`source` relative to src/) are
the files scanned (default: every C file of config/GFZE01/units.json). `--port-include` is the
port's generated include directory (default: `include/` next to compile_game.json). `--file`
scans only the given files (e.g. an old revision extracted with `git show`), reported under
REL/PATH when given. `--root` takes the headers from DIR/include instead of the tree's (an old
revision's include/ extracted with `git archive REV include | tar -x -C DIR`), so that an old source
is parsed against the headers it was written for. `--index` takes the global and function
definitions (`x_defs`, `p_defs`) of an earlier whole-tree report for the files not scanned now, so
that X and P see the definitions of the rest of the tree when `--file` scans a few files.
`--raw` saves the per-file results; `--from-raw` rebuilds the report from them without parsing.
"""
import collections
import ctypes
import json
import multiprocessing
import os
import re
import sys
import tempfile
from pathlib import Path

import clang.cindex as ci

sys.path.insert(0, str(Path(__file__).resolve().parent))
import _clang  # noqa: E402  (sets up the libclang library)
import declpick  # noqa: E402
import portflags  # noqa: E402
from _clang import K, ROOT  # noqa: E402

if __name__ == "__main__":      # -h / --help and an unknown option stop here: before r10 `--help` ran the whole audit (a __main__ block: not in the cache digest)
    import _usage
    _usage.check_options(sys.argv, __doc__, [__file__, "_clang.py"])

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


def null_offsetof(x):
    """`&((T *)0)->member[...]`: the offset of a member, evaluated by libclang for the AArch64 layout
    only, so it is portable by construction (the constant is the layout's own, on every target)."""
    if x.k != K.UNARY_OPERATOR or uop(x) != UO_ADDROF or not x.ch:
        return False
    y = strip(x.ch[0])
    while y is not None and y.k in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) and y.ch:
        y = strip(y.ch[0])
    while y is not None and y.k in (K.CSTYLE_CAST_EXPR, K.UNEXPOSED_EXPR, K.PAREN_EXPR) and y.ch:
        y = y.ch[-1]
    return y is not None and y.k == K.INTEGER_LITERAL and any(
        t.spelling == "0" for t in y.c.get_tokens())


def has_sizeof(n):
    return any(x.k.name in SIZEOF_KINDS or null_offsetof(x) for x in walk(n))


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
                                    "union": k == K.UNION_DECL, "fields": fields, "tag": x.spelling}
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
        self.params = set()
        self.compound = collections.defaultdict(list)   # var -> [rhs of `v op= rhs`]
        for x in walk(fn):
            if x.k == K.COMPOUND_ASSIGNMENT_OPERATOR and len(x.ch) == 2:
                v = var_of(x.ch[0])
                if v:
                    self.compound[v].append(x.ch[1])
            if x.k in (K.VAR_DECL, K.PARM_DECL):
                key = x.c.get_usr() or f"{x.c.location.line}:{x.c.location.column}:{x.c.spelling}"
                self.vtype[key] = x.t
                self.locals.add(key)
                if x.k == K.PARM_DECL:
                    self.params.add(key)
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
            if s_ is not None and s_.k != K.INTEGER_LITERAL and int_bits(s_.t) == 32 and const(s_) is None \
                    and not any(self.addr_like(c) and not self.int_origin(c) for c in self.compound.get(v, ())):
                # (`v = 32-bit; v += 64-bit address`: the compound assignment makes v the address)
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

    def addr_like(self, n):
        n = strip(n)
        if n is None:
            return False
        return bool(is_ptr(n.t) or self.ptr_evidence(n) or self.uptr_typed(n))

    def addr_diff(self, n):
        """`a - b` with both operands addresses: a distance, not an address."""
        n = strip(n)
        while n is not None and n.k == K.CSTYLE_CAST_EXPR and n.ch:
            n = strip(operand(n))
        if n is None or n.k != K.BINARY_OPERATOR or bop(n) != BO.Sub or len(n.ch) != 2:
            return False
        # each side one address (plus offsets): `base + p - base2` is an address, not a distance
        def one_address(x):
            ts = [t for _, t in self.terms(x)]
            return self.addr_like(x) and sum(1 for t in ts if self.addr_like(t)) <= 1 and \
                all(self.addr_like(t) or const(t) is not None for t in ts)
        return all(one_address(x) for x in n.ch)

    def int_origin(self, n, depth=0, busy=None):
        """True when a uptr/sptr-typed value provably is not an address: every value that reaches it
        is a literal, a value of at most 32 bits, a masked value (`& 0xFFFF`), a difference of two
        addresses or arithmetic of such. A parameter, a uptr field/call result or a pointer is unknown
        (False). Truncating such a value to 32 bits loses nothing."""
        n = strip(n)
        if n is None or depth > 14:
            return False
        busy = set() if busy is None else busy
        if const(n) is not None:
            return True
        t = canon(n.t)
        if t.kind in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO):
            return False
        k = n.k
        if k == K.CSTYLE_CAST_EXPR:
            o = strip(operand(n))
            if o is None or is_ptr(o.t):
                return False
            if 0 < int_bits(o.t) <= 32 and not typedef_name(o.t) in POINTERISH_TYPEDEFS:
                return True
            return self.int_origin(o, depth + 1, busy)
        b = bop(n)
        if k == K.BINARY_OPERATOR and b is not None and len(n.ch) == 2:
            l, r = n.ch
            if b == BO.And:
                for c in (const(l), const(r)):
                    if c is not None and 0 <= c < 1 << 32:
                        return True
            if b == BO.Sub and self.addr_diff(n):
                return True
            if b in (BO.Assign, BO.Comma):
                return self.int_origin(r, depth + 1, busy)
            if b in (BO.Add, BO.Sub, BO.Mul, BO.Div, BO.Rem, BO.Shl, BO.Shr, BO.And, BO.Or, BO.Xor):
                return self.int_origin(l, depth + 1, busy) and self.int_origin(r, depth + 1, busy)
            return False
        if k == K.CONDITIONAL_OPERATOR and len(n.ch) == 3:
            return self.int_origin(n.ch[1], depth + 1, busy) and self.int_origin(n.ch[2], depth + 1, busy)
        if k == K.UNARY_OPERATOR and uop(n) in (UO_MINUS, 7, 9, 10):   # + - ~ !
            return bool(n.ch) and self.int_origin(n.ch[0], depth + 1, busy)
        if k == K.DECL_REF_EXPR:
            v = var_of(n)
            if v is None:
                return False
            if v in self.params or v not in self.locals:
                return False
            if v in busy:
                return True
            rows = self.assigns.get(v)
            if not rows:
                return False
            rows = [rows[i] for i in self.reaching(v, n.c.extent.start.offset)]
            busy = busy | {v}
            return all(self.int_origin(r, depth + 1, busy) for _, r, _ in rows) and \
                all(self.int_origin(c, depth + 1, busy) for c in self.compound.get(v, ()))
        if k in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR, K.CALL_EXPR, K.UNARY_OPERATOR):
            nm = typedef_name(n.t)
            return 0 < int_bits(n.t) <= 32 and nm not in POINTERISH_TYPEDEFS
        return 0 < int_bits(n.t) <= 32 and typedef_name(n.t) not in POINTERISH_TYPEDEFS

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
        if e.kind == TK.POINTER:
            return 4  # offsets are PowerPC offsets: a pointer element is 4 bytes there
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
        self.iacc = []  # raw offsets from an untyped base, typed later from callers / globals (check I)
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
        elif iroot(f, t) is not None and target_pointee(n)[0] is not None:
            bases.append(t)  # an integer address from a parameter or a global: check I types it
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
    if base is None:
        record_I(fs, f, n, bases[0], consts, strides, tp, cast, terms, scale)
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
        tn = canon(n.t)
        if (tn.kind == TK.POINTER and canon(tn.get_pointee()).kind == TK.POINTER and lp64 is not None
                and not strides and consts % 4 == 0 and extra is not None):
            # typed arithmetic on a pointer element: 4 bytes of PowerPC offset are 8 on LP64
            b0 = lay.resolve(key, extra)
            if b0 and b0[1] is not None and b0[1] + consts // 4 * 8 == lp64:
                return
        mem = re.match(r"member `(\w+)` of ", desc)
        if mem and lp64 is not None and field.startswith(mem.group(1) + "["):
            # `rec.bytes + C` addresses the byte array through the member: its own displacement
            # applies on every target, whatever the member's offset in the record
            return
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


def from_run_macro(fs, o):
    """The operand is an expansion of FZGX_RUN / FZGX_RUN_ADDR (include/fzgx_run.h): its location is
    the macro invocation."""
    loc = o.c.location
    if loc.file is None:
        return False
    fs.text(loc.file.name, loc.line)
    ls = fs._lines.get(loc.file.name) or []
    return 0 < loc.line <= len(ls) and ls[loc.line - 1][loc.column - 1:].startswith("FZGX_RUN")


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
    if from_run_macro(fs, o):
        return  # FZGX_RUN(access, object): the value is `object`, not the view's base type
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


# ---------------------------------------------------------------------------------------------
# I: raw PowerPC offsets from an untyped base (M-051, M-060, M-064, M-067). The base is a `void *`
# / `u8 *` / integer parameter, a local copied from one, or the value of a global read through a
# local one-field view. Its record type is inferred from the rest of the tree: the record pointer
# every caller passes for that parameter (through pass-through parameters too), or the record
# pointer type the global is declared with in another file. The offset is then resolved in that
# record's PowerPC layout, like check A.

def _param_index(fn_cursor, ref):
    for i, a in enumerate(fn_cursor.get_arguments()):
        if a == ref or (a.get_usr() and a.get_usr() == ref.get_usr()) or \
                (a.location.line == ref.location.line and a.location.column == ref.location.column):
            return i
    return None


def iroot(f, n, depth=0):
    """("param", function, index) or ("global", name) an untyped address value comes from."""
    n = strip(n)
    while n is not None and n.k in (K.CSTYLE_CAST_EXPR, K.PAREN_EXPR):
        n = strip(operand(n)) if n.k == K.CSTYLE_CAST_EXPR else strip(n.ch[0] if n.ch else None)
    if n is None or depth > 8:
        return None
    if n.k == K.DECL_REF_EXPR:
        r = n.c.referenced
        if r is None:
            return None
        if r.kind == K.PARM_DECL:
            i = _param_index(f.fn.c, r)
            return ("param", f.name, i) if i is not None else None
        if r.kind == K.VAR_DECL:
            v = var_of(n)
            if v in f.locals:
                memo = f.__dict__.setdefault("_iroot", {})
                if v in memo:
                    return memo[v]
                memo[v] = None  # a cycle through this local resolves to nothing
                roots = set()
                for _, rhs, _ in f.assigns.get(v) or []:
                    roots.add(iroot(f, rhs, depth + 1))
                    if len(roots) > 1:
                        break
                memo[v] = roots.pop() if len(roots) == 1 else None
                return memo[v]
            if r.semantic_parent is not None and r.semantic_parent.kind == K.TRANSLATION_UNIT:
                return ("global", r.spelling)
        return None
    if n.k == K.MEMBER_REF_EXPR and n.ch:
        fld = n.c.referenced
        if fld is None or fld.kind != K.FIELD_DECL or fld.get_field_offsetof() != 0:
            return None
        return _global_of(n.ch[0])
    if n.k == K.UNARY_OPERATOR and uop(n) == UO_DEREF and n.ch:
        return _global_of(n.ch[0])
    return None


def _global_of(n):
    """The global G of `G`, `*(T *)&G`, `(*(T *)&G)`, `((T *)&G)->`."""
    n = strip(n)
    for _ in range(8):
        if n is None:
            return None
        if n.k in (K.PAREN_EXPR,) and n.ch:
            n = strip(n.ch[0])
        elif n.k == K.CSTYLE_CAST_EXPR:
            n = strip(operand(n))
        elif n.k == K.UNARY_OPERATOR and uop(n) in (UO_DEREF, UO_ADDROF) and n.ch:
            n = strip(n.ch[0])
        else:
            break
    if n is not None and n.k == K.DECL_REF_EXPR:
        r = n.c.referenced
        if r is not None and r.kind == K.VAR_DECL and r.semantic_parent is not None \
                and r.semantic_parent.kind == K.TRANSLATION_UNIT:
            return ("global", r.spelling)
    return None


def record_I(fs, f, n, basenode, consts, strides, tp, cast, terms, scale):
    root = iroot(f, basenode)
    if root is None or (consts == 0 and not strides):
        return
    if any(any(x.k == K.MEMBER_REF_EXPR for x in walk(t)) for _, t in terms if const(t) is not None):
        return  # the constant is an offsetof-style `&((T *)0)->m`: computed for each target already
    fname, shown, line = fs.where(n)
    lit = None
    cterms = [(s, t) for s, t in terms if const(t) is not None]
    if len(cterms) == 1 and cterms[0][0] == 1 and scale == 1 and fname == fs.path:
        t = strip(cterms[0][1])
        if t is not None and t.k == K.INTEGER_LITERAL:
            e = t.c.extent
            if e.start.file is not None and e.start.file.name == fs.path:
                lit = [e.start.offset, e.end.offset]
    acc, accptr, ctype = 0, False, None
    if tp is not None and canon(tp).kind != TK.RECORD:
        acc = max(canon(tp).get_size(), 0)
        accptr = is_ptr(tp)
        if cast is not None and fname == fs.path:
            ce = cast.c.extent
            ctype = [ce.start.offset, ce.end.offset, tp.spelling]
    fs.iacc.append({"file": shown, "line": line, "function": f.name, "code": fs.text(fname, line),
                    "root": list(root), "off": consts, "strides": strides, "acc": acc, "accptr": accptr,
                    "lit": lit, "ctype": ctype, "path": fs.path if fname == fs.path else None})


def _rec_closure(lay, key, out):
    if key in out or not lay.both(key):
        return
    out[key] = (lay.a64[key], lay.ppc[key])
    for fd in lay.ppc[key]["fields"]:
        if fd["rec"]:
            _rec_closure(lay, fd["rec"], out)


def scan_I(fs, pairs, a64_tu, lay):
    """Typed evidence for check I: record pointers passed to each callee parameter (or untyped
    pass-through parameters), record-pointer globals, and the layouts they need."""
    args, recs = [], {}
    for fn, f in pairs:
        for x in walk(fn):
            if x.k != K.CALL_EXPR or not x.ch:
                continue
            name = callee_name(x)
            if not name:
                continue
            fnode = strip_all(x.ch[0])
            r_ = fnode.c.referenced if fnode is not None and fnode.k == K.DECL_REF_EXPR else None
            dt = canon(r_.type) if r_ is not None and r_.kind == K.FUNCTION_DECL else None
            if dt is not None and dt.kind == TK.FUNCTIONPROTO:
                for i, pt in enumerate(dt.argument_types()):
                    pt = canon(pt)
                    if pt.kind == TK.POINTER and canon(pt.get_pointee()).kind == TK.RECORD:
                        k = tkey(canon(pt.get_pointee()))
                        if k and lay.both(k):
                            args.append([name, i, k, None])
                            _rec_closure(lay, k, recs)
            for i, a in enumerate(x.ch[1:]):
                b = f.address_base(a)
                if b and b[1] == 0 and lay.both(b[0]):
                    args.append([name, i, b[0], None])
                    _rec_closure(lay, b[0], recs)
                    continue
                r = iroot(f, a)
                if r and r[0] == "param":
                    args.append([name, i, None, list(r)])
    globs = {}
    for c in a64_tu.cursor.get_children():
        if c.kind != K.VAR_DECL:
            continue
        t = canon(c.type)
        if t.kind == TK.POINTER:
            pt = canon(t.get_pointee())
            k = tkey(pt) if pt.kind == TK.RECORD else None
            if k and lay.both(k):
                globs[c.spelling] = k
                _rec_closure(lay, k, recs)
    vis = sorted({lay.name(k) for k in lay.a64 if lay.variant(k)})
    return {"iargs": args, "iglobs": globs, "irecs": recs, "ivis": vis}


def _cname(lay, key):
    d = lay.a64.get(key) or {}
    return f"struct {d['tag']}" if d.get("tag") else lay.name(key)


def _pick_I(lay, keys, off):
    """One record among the types the callers pass: the only shared (include/) type, or any when
    every candidate puts the offset at the same LP64 place; None when they disagree."""
    names = {}
    for k in sorted(keys):
        names.setdefault(lay.name(k), k)
    if len(names) == 1:
        return next(iter(names.values()))
    shared = {n: k for n, k in names.items() if "/include/" in k}
    if len(shared) == 1:
        return next(iter(shared.values()))
    places = set()
    for k in names.values():
        r = lay.resolve(k, off) if off >= 0 and lay.both(k) else None
        places.add(r[1] if r else None)
    if len(places) == 1 and None not in places:
        return next(iter(shared.values())) if shared else next(iter(names.values()))
    return None


def eval_I(results):
    a64, ppc, vis = {}, {}, {}
    ptypes = collections.defaultdict(set)
    through = collections.defaultdict(set)
    gtypes = collections.defaultdict(set)
    for r in results:
        for k, (a, p) in (r.get("irecs") or {}).items():
            a64.setdefault(k, a)
            ppc.setdefault(k, p)
        vis[r["path"]] = set(r.get("ivis") or [])
        for callee, i, key, src in r.get("iargs") or []:
            if key:
                ptypes[(callee, i)].add(key)
            elif src:
                through[(callee, i)].add((src[1], src[2]))
        for g, k in (r.get("iglobs") or {}).items():
            gtypes[g].add(k)
    for _ in range(6):  # parameters passed on untyped: inherit the caller's inferred types
        changed = False
        for dst, srcs in through.items():
            for s in srcs:
                add = ptypes.get(s, set()) - ptypes[dst]
                if add:
                    ptypes[dst] |= add
                    changed = True
        if not changed:
            break
    lay = Layouts(a64, ppc)
    out = []
    for r in results:
        for acc in r.get("iacc") or []:
            root = acc["root"]
            keys = ptypes.get((root[1], root[2]), set()) if root[0] == "param" else gtypes.get(root[1], set())
            keys = {k for k in keys if lay.both(k)}
            src = (f"parameter {root[2] + 1} of `{root[1]}`" if root[0] == "param" else f"the value of `{root[1]}`")
            base = {k_: acc[k_] for k_ in ("file", "line", "function", "code")}
            if not keys:
                continue
            key = _pick_I(lay, keys, acc["off"])
            if key is None:
                out.append(dict(base, check="I-ambiguous", why=f"{src} receives " + ", ".join(
                    sorted(f"`{lay.name(k)}`" for k in keys)) + f"; raw offset {acc['off']:#x}"))
                continue
            if not lay.variant(key):
                continue
            name = lay.name(key)
            ps, as_ = lay.sizes(key)
            off = acc["off"]
            res = lay.resolve(key, off) if off >= 0 else None
            notes, bug, fix = [], False, None
            for s in acc["strides"]:
                if s == ps:
                    notes.append(f"stride {s:#x} = PowerPC sizeof(`{name}`), LP64 {as_:#x}")
                    bug = True
                else:
                    notes.append(f"stride {s:#x}")
            if res:
                field, lp64, leaf = res
                if lp64 is None:
                    notes.append(f"{off:#x} is padding of `{name}` on PowerPC")
                elif lp64 != off:
                    notes.append(f"{off:#x} is `{field}` on PowerPC, at {lp64:#x} on LP64")
                    bug = True
                else:
                    notes.append(f"{off:#x} is `{field}`, same offset on LP64")
                widen = None
                if leaf is not None and acc["acc"] and lp64 is not None:
                    if leaf["ptr"] and acc["acc"] != leaf["esize"]:
                        notes.append(f"the field is a pointer ({leaf['esize']} bytes on LP64), accessed as "
                                     f"{acc['acc']} bytes")
                        bug = True
                        widen = True
                exact = lp64 is not None and "+" not in field and "<padding" not in field
                if bug and exact and acc["lit"] and not acc["strides"] and off < ps:
                    fix = {"lit": acc["lit"], "expr": f"(uptr)&(({_cname(lay, key)} *)0)->{field}",
                           "ctype": acc["ctype"] if widen else None, "visible": name in vis.get(r["path"], ()),
                           "shared": "/include/" in key, "path": acc["path"]}
            check = "I" if bug else "I-same"
            if bug and off >= ps:
                check = "I-beyond"
            row = dict(base, check=check, type=name, offset=off, field=res[0] if res else None,
                       lp64_offset=res[1] if res else None,
                       why=f"base is {src}, inferred `{name}` ({ps:#x} bytes PowerPC, {as_:#x} LP64); "
                           + "; ".join(notes))
            if fix:
                row["fix"] = fix
            out.append(row)
    return out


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


# ---------------------------------------------------------------------------------------------
# C-infer: an allocation whose constant size is a PowerPC size (M-054, M-066, M-068). The buffer's
# type is not at the allocation: it is the record a callee treats it as, once the address has been
# stored in a local, a global or a record field and passed on. The destination is followed to every
# call it reaches; the callee's parameter type (declared, a cast of the parameter, a typed local
# initialised from it) gives the record, and the constant is matched against its PowerPC size.

def dest_id(f, n):
    """Identity of a storage location an address is kept in: local, global, or record field."""
    n = strip(n)
    while n is not None and n.k in (K.CSTYLE_CAST_EXPR, K.PAREN_EXPR):
        n = strip(operand(n)) if n.k == K.CSTYLE_CAST_EXPR else strip(n.ch[0] if n.ch else None)
    if n is None:
        return None
    if n.k == K.ARRAY_SUBSCRIPT_EXPR and n.ch:
        return dest_id(f, n.ch[0])
    if n.k == K.DECL_REF_EXPR:
        r = n.c.referenced
        if r is None or r.kind not in (K.VAR_DECL, K.PARM_DECL):
            return None
        if r.semantic_parent is not None and r.semantic_parent.kind == K.TRANSLATION_UNIT:
            return ("global", r.spelling)
        return ("local", f.name, var_of(n))
    if n.k == K.MEMBER_REF_EXPR:
        fld = n.c.referenced
        if fld is not None and fld.kind == K.FIELD_DECL:
            parent = fld.semantic_parent
            pname = parent.spelling or parent.type.spelling if parent is not None else ""
            return ("field", pname, fld.spelling)
    return None


def scan_C_infer(fs, pairs, lay):
    allocs, passes, ptype = [], [], []
    for fn, f in pairs:
        # callee-side evidence: the record each parameter is used as
        params = list(fn.c.get_arguments())
        for i, a in enumerate(params):
            t = canon(a.type)
            if t.kind == TK.POINTER and canon(t.get_pointee()).kind == TK.RECORD:
                k = tkey(canon(t.get_pointee()))
                if k and lay.variant(k):
                    ptype.append([f.name, i, k])
        for x in walk(fn):
            if x.k == K.CSTYLE_CAST_EXPR and is_ptr(x.t):
                pt = canon(canon(x.t).get_pointee())
                if pt.kind == TK.RECORD:
                    r = iroot(f, operand(x))
                    k = tkey(pt)
                    if r and r[0] == "param" and r[1] == f.name and k and lay.variant(k):
                        ptype.append([f.name, r[2], k])
            elif x.k == K.VAR_DECL and x.ch and is_ptr(x.t):
                pt = canon(canon(x.t).get_pointee())
                if pt.kind == TK.RECORD and x.ch[-1].k.is_expression():
                    r = iroot(f, x.ch[-1])
                    k = tkey(pt)
                    if r and r[0] == "param" and r[1] == f.name and k and lay.variant(k):
                        ptype.append([f.name, r[2], k])
            if x.k != K.CALL_EXPR or not x.ch:
                continue
            name = callee_name(x)
            if not name:
                continue
            args = x.ch[1:]
            for i, a in enumerate(args):
                d = dest_id(f, a)
                if d:
                    passes.append([list(d), name, i])
            idx = size_arg_index(x, name)
            if idx is None or name in MEMFUNCS or idx >= len(args):
                continue
            sz = strip(args[idx])
            c = const(sz) if sz is not None else None
            if c is None or c <= 0 or sz.k != K.INTEGER_LITERAL:
                continue
            p = x.p
            while p is not None and p.k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
                p = p.p
            d = None
            if p is not None and p.k == K.BINARY_OPERATOR and bop(p) == BO.Assign and p.ch:
                d = dest_id(f, p.ch[0])
            elif p is not None and p.k == K.VAR_DECL:
                d = ("local", f.name, p.c.get_usr() or f"{p.c.location.line}:{p.c.location.column}:{p.c.spelling}")
            if not d:
                continue
            fname, shown, line = fs.where(x)
            e = sz.c.extent
            lit = [e.start.offset, e.end.offset] if e.start.file is not None and e.start.file.name == fs.path else None
            allocs.append({"file": shown, "line": line, "function": f.name, "code": fs.text(fname, line),
                           "callee": name, "size": c, "dest": list(d), "lit": lit,
                           "path": fs.path if fname == fs.path else None})
    recs = {}
    for _, _, k in ptype:
        _rec_closure(lay, k, recs)
    return {"callocs": allocs, "cpasses": passes, "cptype": ptype, "crecs": recs}


def eval_C_infer(results):
    a64, ppc, vis = {}, {}, {}
    ptype = collections.defaultdict(set)
    passes = collections.defaultdict(set)
    for r in results:
        for k, (a, p) in list((r.get("crecs") or {}).items()) + list((r.get("irecs") or {}).items()):
            a64.setdefault(k, a)
            ppc.setdefault(k, p)
        vis[r["path"]] = set(r.get("ivis") or [])
        for fn, i, k in r.get("cptype") or []:
            ptype[(fn, i)].add(k)
        for d, fn, i in r.get("cpasses") or []:
            passes[tuple(d)].add((fn, i))
    lay = Layouts(a64, ppc)
    out = []
    for r in results:
        for al in r.get("callocs") or []:
            keys = set()
            for fi in passes.get(tuple(al["dest"]), ()):
                keys |= {k for k in ptype.get(fi, ()) if lay.variant(k)}
            if len({lay.name(k) for k in keys}) != 1:
                continue
            key = next(iter(keys))
            name = lay.name(key)
            ps, as_ = lay.sizes(key)
            c = al["size"]
            via = ", ".join(sorted(f"`{fn}` arg {i + 1}" for fn, i in passes.get(tuple(al["dest"]), ())
                                   if key in ptype.get((fn, i), ())))
            expr, why = None, None
            if ps and c % ps == 0:
                n = c // ps
                expr = f"{n} * sizeof({_cname(lay, key)})" if n > 1 else f"sizeof({_cname(lay, key)})"
                why = f"{c:#x} = {n} x PowerPC sizeof(`{name}`) ({ps:#x}); LP64 {as_:#x}"
            elif c > ps:
                for fp in lay.ppc[key]["fields"]:
                    ek = fp["rec"] if fp["count"] else None
                    if not ek or not lay.both(ek):
                        continue
                    pe, ae = lay.sizes(ek)
                    if pe and (c - ps) % pe == 0:
                        m = (c - ps) // pe
                        expr = f"sizeof({_cname(lay, key)}) + {m} * sizeof({_cname(lay, ek)})"
                        why = (f"{c:#x} = PowerPC sizeof(`{name}`) ({ps:#x}) + {m} x sizeof(`{lay.name(ek)}`) "
                               f"({pe:#x}); LP64 {as_:#x} + {m} x {ae:#x}")
                        break
            if why is None:
                if c < as_:
                    why = f"{c:#x} bytes for a `{name}` ({ps:#x} PowerPC, {as_:#x} LP64): too small on LP64"
                else:
                    continue
            row = dict({k_: al[k_] for k_ in ("file", "line", "function", "code")}, check="C-infer",
                       type=name, size=c, ppc_size=ps, lp64_size=as_,
                       why=f"`{al['callee']}` buffer stored in {al['dest'][0]} `{al['dest'][-1]}`, used as "
                           f"`{name}` by {via}: {why}")
            if expr and al["lit"]:
                row["fix"] = {"lit": al["lit"], "expr": expr, "path": al["path"],
                              "visible": name in vis.get(r["path"], ()), "shared": "/include/" in key}
            out.append(row)
    return out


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


def compared_with_constant(x):
    """The cast value is only compared with / switched on integer constants: a truncated address
    cannot be misused there (the defect classes are dereferences and stores of the narrow value)."""
    p = x.p
    while p is not None and p.k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
        x, p = p, p.p
    if p is None:
        return False
    if p.k == K.SWITCH_STMT:
        return bool(p.ch) and p.ch[0] is x
    if bop(p) in (BO.EQ, BO.NE, BO.LT, BO.GT, BO.LE, BO.GE) and len(p.ch) == 2:
        other = p.ch[1] if p.ch[0] is x else p.ch[0]
        return const(strip(other)) is not None
    return False


def check_B_ast(fs, f, x):
    """Explicit truncation `(u32)(uptr)p` and addresses rebuilt from 32-bit values."""
    if x.k == K.CSTYLE_CAST_EXPR:
        if int_bits(x.t) == 32 and x.ch:
            o = strip(operand(x))
            if o is not None and int_bits(o.t) == 64:
                e = None if f.addr_diff(o) else f.ptr_evidence(o)
                if e:
                    fs.add("B", x, f.name, f"explicit cast to `{x.t.spelling}` of a pointer value ({e})",
                           cls="pointer", how="explicit")
                elif f.uptr_typed(o):
                    note = " (integer origin)" if f.int_origin(o) else \
                        " (only compared with constants)" if compared_with_constant(x) else ""
                    cls = "uptr-int" if note else "uptr"
                    fs.add("B", x, f.name, f"explicit cast to `{x.t.spelling}` of a `{f.uptr_typed(o)}` value"
                           + note, cls=cls, how="explicit")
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


# rows that are not defects: same offset and width on both targets, integer values, widening that
# AArch64 zero-extends, views the tool cannot verify; kept in the JSON, never counted as defects
INFO_BUCKETS = {"A-same", "I-same", "I-ambiguous", "A-untyped", "A-beyond", "I-beyond", "B:integer",
                "B:uptr-int", "B:unresolved", "P-count-info", "P-int64", "P-struct-reg", "P-unread",
                "X-copy-const"}

PAD_RE = re.compile(r"(?i)^_?pad|^reserved|^unused|^filler")
DIAG_SHORTEN = re.compile(r"implicit conversion loses integer precision")
DIAG_P2I = re.compile(r"incompatible pointer to integer conversion|cast to smaller integer type")
DIAG_I2P = re.compile(r"cast to '.*' from smaller integer type|incompatible integer to pointer conversion")


# ---------------------------------------------------------------------------------------------
# X: cross-object views (an address of a global reaching past that object)

def sizes2(lay, t):
    """(PowerPC, AArch64) size of an AArch64-parsed type; -1 when unknown or incomplete."""
    return psize(lay, t), canon(t).get_size()


def psize(lay, t):
    t = canon(t)
    k = t.kind
    if k in (TK.POINTER, TK.BLOCKPOINTER, TK.LONG, TK.ULONG):
        return 4
    if k == TK.RECORD:
        key = tkey(t)
        return lay.ppc[key]["size"] if key in lay.ppc else -1
    if k == TK.CONSTANTARRAY:
        e = psize(lay, t.get_array_element_type())
        return e * t.get_array_size() if e >= 0 else -1
    return t.get_size()


def up(n):
    """The parent of n through parentheses, with the child it was reached from."""
    p = n.p
    while p is not None and p.k == K.PAREN_EXPR:
        n, p = p, p.p
    return n, p


def is_array(t):
    return canon(t).kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY)


def is_sizeof(n):
    return n is not None and n.k.name in ("CXX_UNARY_EXPR", "UNARY_EXPR")


def unevaluated(n):
    """n sits in a sizeof operand or in the type of a cast (`(__typeof__(e) *)p`: libclang lists e
    among the cast's children before its operand), so it is never loaded or stored."""
    c, p = n, n.p
    while p is not None:
        if p.k == K.CXX_UNARY_EXPR:
            return True
        if p.k == K.CSTYLE_CAST_EXPR and p.ch and c is not p.ch[-1]:
            return True
        if p.k == K.CONDITIONAL_OPERATOR and len(p.ch) == 3 and c is not p.ch[0]:
            v = const(p.ch[0])      # the arm a constant condition never takes
            if v is not None and c is p.ch[2 if v else 1]:
                return True
        c, p = p, p.p
    return False


def asm_label(c):
    for x in c.get_children():
        if x.kind == K.ASM_LABEL_ATTR:
            return x.spelling
    return None


class XScan:
    """Addresses of globals in one function: `gref` resolves a pointer (or integer address)
    expression to (global, PowerPC offset, AArch64 offset); `access` lists every read or write
    through such an address with its extent on both targets."""

    def __init__(self, f, lay):
        self.f, self.lay = f, lay
        self._memo, self._busy = {}, set()
        self.decl = {}   # global -> (PowerPC, AArch64) size of the declaration in scope

    def gvar(self, n):
        n = strip(n)
        if n is None or n.k != K.DECL_REF_EXPR:
            return None
        r = n.c.referenced
        if r is None or r.kind != K.VAR_DECL or r.semantic_parent is None:
            return None
        if r.semantic_parent.kind != K.TRANSLATION_UNIT and r.storage_class != ci.StorageClass.EXTERN:
            return None
        if r.spelling.endswith("__fzgx_owner"):
            return None     # FZGX_OWNER byte views of an owner: intentional
        name = asm_label(r) or r.spelling
        if name not in self.decl:
            self.decl[name] = sizes2(self.lay, r.type)
        return name

    def scale(self, x):
        t = canon(x.t)
        if t.kind != TK.POINTER:
            return (1, 1) if t.kind in INT_KINDS else (None, None)
        e = canon(t.get_pointee())
        if e.kind == TK.VOID:
            return 1, 1
        sp, sa = sizes2(self.lay, e)
        return (sp, sa) if sp > 0 and sa > 0 else (None, None)

    def field(self, n):
        fd = n.c.referenced
        if fd is None or fd.kind != K.FIELD_DECL:
            return None
        oa = fd.get_field_offsetof()
        key = tkey(fd.semantic_parent.type) if fd.semantic_parent is not None else None
        if oa is None or oa < 0 or key not in self.lay.ppc:
            return None
        for fp in self.lay.ppc[key]["fields"]:
            if fp["name"] == fd.spelling:
                return fp["off"] // 8, oa // 8
        return None

    def local(self, v, n):
        rows = self.f.assigns.get(v)
        if not rows:
            return None
        got = set()
        for i in self.f.reaching(v, n.c.extent.start.offset):
            key = (v, i)
            if key in self._busy:
                return None
            if key not in self._memo:
                self._busy.add(key)
                self._memo[key] = self.gref(rows[i][1])
                self._busy.discard(key)
            got.add(self._memo[key])
        return got.pop() if len(got) == 1 else None

    def gref(self, n, depth=0):
        n = strip(n)
        if n is None or depth > 16:
            return None
        k = n.k
        if k == K.CSTYLE_CAST_EXPR:
            o = strip(operand(n))
            if o is None:
                return None
            ot = canon(o.t)
            if is_ptr(ot) or is_array(ot) or (ot.kind in INT_KINDS and int_bits(ot) >= 32):
                return self.gref(o, depth + 1)
            return None
        if k == K.UNARY_OPERATOR:
            u = uop(n)
            if u == UO_ADDROF and n.ch:
                return self.lval(n.ch[0], depth + 1)
            if u == UO_DEREF and n.ch and is_array(n.t):
                return self.gref(n.ch[0], depth + 1)
            return None
        if k == K.DECL_REF_EXPR:
            if is_array(n.t):
                g = self.gvar(n)
                return (g, 0, 0) if g else None
            v = var_of(n)
            if v and v in self.f.locals:
                return self.local(v, n)
            return None
        if k in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) and is_array(n.t):
            return self.lval(n, depth + 1)
        b = bop(n)
        if b in (BO.Add, BO.Sub) and len(n.ch) == 2:
            pairs = [(n.ch[0], n.ch[1])] + ([(n.ch[1], n.ch[0])] if b == BO.Add else [])
            for x, y in pairs:
                c = const(y)
                if c is None:
                    continue
                r = self.gref(x, depth + 1)
                if r is None:
                    return None
                sp, sa = self.scale(x)
                if sp is None:
                    return None
                s = 1 if b == BO.Add else -1
                return r[0], r[1] + s * c * sp, r[2] + s * c * sa
        return None

    def lval(self, n, depth=0):
        """Address of an lvalue expression."""
        n = strip(n)
        if n is None or depth > 16:
            return None
        k = n.k
        if k == K.DECL_REF_EXPR:
            g = self.gvar(n)
            return (g, 0, 0) if g else None
        if k == K.UNARY_OPERATOR and uop(n) == UO_DEREF and n.ch:
            return self.gref(n.ch[0], depth + 1)
        if k == K.MEMBER_REF_EXPR and n.ch:
            fo = self.field(n)
            if fo is None:
                return None
            base = n.ch[0]
            r = self.gref(base, depth + 1) if is_ptr(base.t) else self.lval(base, depth + 1)
            return (r[0], r[1] + fo[0], r[2] + fo[1]) if r else None
        if k == K.ARRAY_SUBSCRIPT_EXPR and len(n.ch) == 2:
            c = const(n.ch[1])
            if c is None:
                return None
            r = self.gref(n.ch[0], depth + 1)
            sp, sa = sizes2(self.lay, n.t)
            if r is None or sp < 0 or sa < 0:
                return None
            return r[0], r[1] + c * sp, r[2] + c * sa
        return None

    def not_accessed(self, x):
        """x is only an address computation or a sub-object of a larger access (never a load/store
        of its own extent): operand of &, base of `.`/subscript, an array, sizeof."""
        if is_array(x.t):
            return True
        if unevaluated(x):
            return True
        n, p = up(x)
        if p is None:
            return False
        if p.k == K.UNARY_OPERATOR and uop(p) == UO_ADDROF:
            return True
        if is_sizeof(p):
            return True
        if p.k == K.MEMBER_REF_EXPR and p.ch and p.ch[0] is n and not is_ptr(n.t):
            return True
        return False

    def accesses(self, fn):
        """(node, how, view, ref, (PowerPC width, AArch64 width)) for every access through an
        address of a global."""
        lay = self.lay
        for x in walk(fn):
            k = x.k
            if k == K.UNARY_OPERATOR and uop(x) == UO_DEREF and x.ch:
                if self.not_accessed(x):
                    continue
                r = self.gref(x.ch[0])
                if r:
                    yield x, "deref", strip(x.ch[0]).t.spelling, r, sizes2(lay, x.t)
            elif k == K.ARRAY_SUBSCRIPT_EXPR:
                if self.not_accessed(x):
                    continue
                r = self.lval(x)
                if r:
                    yield x, "subscript", x.ch[0].t.spelling if x.ch else "", r, sizes2(lay, x.t)
            elif k == K.MEMBER_REF_EXPR and x.ch:
                if self.not_accessed(x):
                    continue
                r = self.lval(x)
                if r:
                    yield x, "member", f"{x.ch[0].t.spelling} .{x.c.spelling}", r, sizes2(lay, x.t)
            elif k == K.DECL_REF_EXPR:
                if self.not_accessed(x):
                    continue
                n, p = up(x)
                if p is not None and p.k == K.UNEXPOSED_EXPR and is_ptr(p.t) and not is_ptr(x.t):
                    continue    # function designator / array decay
                g = self.gvar(x)
                if g:
                    yield x, "whole", x.t.spelling, (g, 0, 0), sizes2(lay, x.t)
            elif k == K.CSTYLE_CAST_EXPR and is_ptr(x.t):
                to = canon(canon(x.t).get_pointee())
                if to.kind != TK.RECORD:
                    continue
                p = x.p
                while p is not None and p.k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
                    p = p.p
                if p is None or p.k in (K.UNARY_OPERATOR, K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR,
                                        K.CSTYLE_CAST_EXPR, K.VAR_DECL) or bop(p) in (BO.Add, BO.Sub):
                    continue
                if bop(p) == BO.Assign and p.ch and var_of(p.ch[0]) in self.f.locals:
                    continue
                r = self.gref(x)
                if r:
                    yield x, "view passed on", x.t.spelling, r, sizes2(lay, to)
            elif k == K.CALL_EXPR:
                name = callee_name(x)
                # An address `&g + C` handed to any callee has no known access width (strcmp,
                # OSPanic, sprintf...), but C >= the object's size is already past it: a width
                # of 1 makes the extent C + 1 and lets eval_X compare it with the definition.
                for a in x.ch[1:]:
                    r = self.gref(a)
                    if r and (r[1] != 0 or r[2] != 0):
                        yield x, "address passed", f"{name or 'call'} argument `{a.t.spelling}`", r, (1, 1)
                if name not in MEMFUNCS:
                    continue
                args = x.ch[1:]
                i = MEMFUNCS[name]
                c = const(args[i]) if i < len(args) else None
                if not c or c <= 0:
                    continue
                for a in args[:2 if name in COPYFUNCS else 1]:
                    r = self.gref(a)
                    if r:
                        yield x, f"{name} size", f"{c:#x} bytes", r, (c, c)


XCOPY_RE = re.compile(r"__(?:\w*?fzgx_obj_)?((?:lbl|gap)_\w+|[A-Za-z]\w*)$")


def scan_X(fs, pairs, a64_tu, ppc_tu, lay, path):
    """Per-file X material: definitions of globals, `<function>__<retail object>` copies, and per
    (function, global) the accesses that reach farthest on each target."""
    ppc_sizes = {}
    for c in ppc_tu.cursor.get_children():
        if c.kind == K.VAR_DECL and c.location.file is not None and c.location.file.name == path:
            ppc_sizes[c.spelling] = c.type.get_size()
    used = set()     # globals a function body names (a copy later #defined to its owner is dead)
    for fn, _ in pairs:
        for x in walk(fn):
            if x.k == K.DECL_REF_EXPR and x.c.referenced is not None and x.c.referenced.kind == K.VAR_DECL:
                used.add(x.c.referenced.spelling)
    defs, copies = {}, []
    ppc_types = None   # type name -> PowerPC size, read lazily for the asm-label definitions below
    for c in a64_tu.cursor.get_children():
        if c.kind != K.VAR_DECL or c.location.file is None or c.location.file.name != path:
            continue
        lab = asm_label(c)
        if lab:
            # `T obj __asm__("retail_name");` that defines (not an extern alias such as X__fzgx_offset_N): the
            # host-branch object that owns the retail symbol `retail_name` whole (load.c's LoadStream & co.)
            if c.storage_class == ci.StorageClass.EXTERN or "__fzgx_" in c.spelling or lab in defs:
                continue
            if ppc_types is None:
                ppc_types = {}
                for t in ppc_tu.cursor.get_children():
                    if t.kind in (K.STRUCT_DECL, K.UNION_DECL, K.TYPEDEF_DECL) and t.spelling:
                        sz = t.type.get_size()
                        if sz > 0:
                            ppc_types.setdefault(t.spelling, sz)
            tn = c.type.spelling.replace("struct ", "").replace("union ", "").strip()
            sp = ppc_types.get(tn, -1)
            defs[lab] = {"file": fs.report_as, "line": c.location.line, "ppc": sp, "a64": c.type.get_size(),
                         "static": c.storage_class == ci.StorageClass.STATIC, "type": c.type.spelling}
            continue
        if not (c.is_definition() or c.storage_class != ci.StorageClass.EXTERN):
            continue
        sp, sa = ppc_sizes.get(c.spelling, -1), c.type.get_size()
        defs[c.spelling] = {"file": fs.report_as, "line": c.location.line, "ppc": sp, "a64": sa,
                            "static": c.storage_class == ci.StorageClass.STATIC, "type": c.type.spelling}
        m = XCOPY_RE.search(c.spelling)
        if m and "__" in c.spelling and not c.spelling.endswith("__fzgx_owner") and c.spelling in used:
            t = c.type.spelling
            const = (t.startswith("const ") and "*" not in t) or t.rstrip("[]0-9x ").endswith("* const")
            copies.append({"name": c.spelling, "file": fs.report_as, "line": c.location.line,
                           "code": fs.text(path, c.location.line),
                           "suffix": m.group(1), "ppc": sp, "a64": sa, "const": const})
    uses = {}
    for fn, f in pairs:
        xs = XScan(f, lay)
        for x, how, view, (g, op, oa), (wp, wa) in xs.accesses(fn):
            if wp < 0 or wa < 0:
                continue
            fname, shown, line = fs.where(x)
            key = (shown, f.name, g)
            u = uses.get(key)
            ep, ea = op + wp, oa + wa
            site = {"line": line, "code": fs.text(fname, line), "how": how, "view": view,
                    "off_ppc": op, "off_a64": oa, "end_ppc": ep, "end_a64": ea}
            if u is None:
                u = uses[key] = {"file": shown, "function": f.name, "global": g, "sites": 0,
                                 "decl": xs.decl.get(g, (-1, -1)), "min_off": op, "far_ppc": site, "far_a64": site}
            u["sites"] += 1
            u["min_off"] = min(u["min_off"], op)
            if ep > u["far_ppc"]["end_ppc"]:
                u["far_ppc"] = site
            if ea > u["far_a64"]["end_a64"]:
                u["far_a64"] = site
    return defs, copies, list(uses.values())


# ---------------------------------------------------------------------------------------------
# P: call/definition ABI mismatches (AArch64 argument classes)

def pcls(t, promote=False):
    """AArch64 argument class: ptr, i4 (w register), i8, f4, f8, rec<size>, void."""
    t = canon(t)
    k = t.kind
    if k in (TK.POINTER, TK.BLOCKPOINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY,
             TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO):
        return "ptr"
    if k in INT_KINDS:
        return "i8" if t.get_size() == 8 else "i4"
    if k == TK.FLOAT:
        return "f8" if promote else "f4"
    if k == TK.DOUBLE:
        return "f8"
    if k == TK.LONGDOUBLE:
        return "f16"
    if k == TK.RECORD:
        h = hfa(t)
        if h:
            return f"hfa{h[0]}x{h[1]}"
        size = t.get_size()
        return "rec4" if size <= 4 else "rec8" if size <= 8 else "rec16" if size <= 16 else "recmem"
    if k == TK.VOID:
        return "void"
    return k.name.lower()


def hfa(t, depth=0):
    """AAPCS64 homogeneous floating-point aggregate: ("f4"|"f8", members) or None."""
    kinds, n = set(), 0
    for f in canon(t).get_fields():
        ft = canon(f.type)
        count = 1
        while ft.kind == TK.CONSTANTARRAY:
            count *= ft.get_array_size()
            ft = canon(ft.get_array_element_type())
        if ft.kind in (TK.FLOAT, TK.DOUBLE):
            kinds.add("f4" if ft.kind == TK.FLOAT else "f8")
            n += count
        elif ft.kind == TK.RECORD and depth < 4:
            sub = hfa(ft, depth + 1)
            if not sub:
                return None
            kinds.add(sub[0])
            n += sub[1] * count
        else:
            return None
    return (kinds.pop(), n) if len(kinds) == 1 and 0 < n <= 4 else None


def p_record(a, b, ret):
    """Check id for two classes of which at least one is an aggregate, else None (compatible)."""
    regs = {"rec4": "i4", "rec8": "i8"}
    for x, y in ((a, b), (b, a)):
        if x.startswith("hfa") and x.endswith("x1") and x[3:5] == y:
            return None     # one-member HFA = the scalar
        if x == "recmem" and y == "ptr" and not ret:
            return None     # > 16 bytes: passed by reference either way
    if a in regs and b in regs:
        return None if regs[a] == regs[b] or not ret else "P-struct-reg"
    if regs.get(a) == b or regs.get(b) == a or (a in regs and b in ("i4", "i8")) or (b in regs and a in ("i4", "i8")):
        return "P-struct-reg"   # same register, the bits are reinterpreted (byte order of members)
    return "P-struct"


def fsig(c, node=None, shown=""):
    """Signature of a function definition: parameter classes (K&R parameters promoted), the
    parameters its body reads, return class."""
    proto = canon(c.type).kind == TK.FUNCTIONPROTO
    params = list(c.get_arguments())
    knr = bool(params) and (not proto or knr_definition(c))
    read, seen = set(), set()
    if node is not None:
        # a parameter whose first reference (in source order) is the target of `=` is not read
        for x in walk(node):
            if x.k == K.DECL_REF_EXPR and x.c.referenced is not None and x.c.referenced.kind == K.PARM_DECL:
                key = (x.c.referenced.location.line, x.c.referenced.location.column)
                if key in seen:
                    continue
                seen.add(key)
                n, p = up(x)
                if not (p is not None and bop(p) == BO.Assign and p.ch and p.ch[0] is n):
                    read.add(key)
    rt = canon(c.type).get_result()
    return {"name": c.spelling, "file": shown, "line": c.location.line,
            "params": [pcls(p.type, promote=knr) for p in params],
            "ptypes": [p.type.spelling for p in params],
            "reads": [(p.location.line, p.location.column) in read for p in params] if node is not None else None,
            "variadic": proto and canon(c.type).is_function_variadic(), "knr": knr,
            "ret": pcls(rt), "rtype": c.result_type.spelling, "static": c.storage_class == ci.StorageClass.STATIC}


def knr_definition(c):
    """libclang types a K&R definition `f(a, b) T a; ... {` as prototyped: read its tokens."""
    toks = []
    for t in c.get_tokens():
        if t.spelling == "{":
            break
        toks.append(t.spelling)
    try:
        i = toks.index("(", toks.index(c.spelling))
        j = toks.index(")", i)
    except ValueError:
        return False
    inner = toks[i + 1:j]
    names = [t for t in inner if t != ","]
    return j + 1 < len(toks) and bool(names) and all(re.fullmatch(r"[A-Za-z_]\w*", t) for t in names) \
        and len(names) == len(list(c.get_arguments()))


def value_used(x):
    n, p = x, x.p
    while p is not None and p.k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
        n, p = p, p.p
    if p is None:
        return False
    k = p.k
    if k in (K.COMPOUND_STMT, K.LABEL_STMT, K.DEFAULT_STMT, K.FOR_STMT):
        return False
    if k == K.CSTYLE_CAST_EXPR and canon(p.t).kind == TK.VOID:
        return False
    if k == K.CASE_STMT:
        return bool(p.ch) and p.ch[-1] is not n
    if k in (K.IF_STMT, K.WHILE_STMT, K.SWITCH_STMT):
        return bool(p.ch) and p.ch[0] is n
    if k == K.DO_STMT:
        return len(p.ch) > 1 and p.ch[1] is n
    if bop(p) == BO.Comma:
        return len(p.ch) > 1 and p.ch[1] is n and value_used(p)
    return True


def scan_P(fs, pairs, a64_tu, path):
    """Per-file P material: this file's external function definitions, and every direct call with
    the classes of its arguments as passed (after the declaration in scope converted them)."""
    defs = {}
    nodes = {}
    for fn, _ in pairs:
        nodes[(fn.c.location.line, fn.c.location.column, fn.c.spelling)] = fn
    for c in a64_tu.cursor.get_children():
        if c.kind != K.FUNCTION_DECL or not c.is_definition() or c.location.file is None:
            continue
        if c.location.file.name != path or c.storage_class == ci.StorageClass.STATIC:
            continue
        node = nodes.get((c.location.line, c.location.column, c.spelling))
        defs[c.spelling] = fsig(c, node, fs.report_as)
    decls = scan_P_decl(fs, a64_tu, path)
    calls = []
    for fn, f in pairs:
        for x in walk(fn):
            if x.k != K.CALL_EXPR or not x.ch:
                continue
            s, via = strip(x.ch[0]), None
            while s is not None and s.k == K.CSTYLE_CAST_EXPR:
                via = via or s
                s = strip(operand(s))
            if s is None or s.k != K.DECL_REF_EXPR:
                continue
            r = s.c.referenced
            if r is None or r.kind != K.FUNCTION_DECL or r.spelling.startswith("__builtin"):
                continue
            dt = canon(r.type)
            if via is not None:
                vt = canon(via.t)
                if vt.kind != TK.POINTER:
                    continue
                dt = canon(vt.get_pointee())
            proto = dt.kind == TK.FUNCTIONPROTO
            mode = "cast" if via is not None else "proto" if proto else "unproto"
            local = None
            d = r.get_definition()
            if d is not None and d.location.file is not None:
                dfile = d.location.file.name
                dshown = fs.report_as if dfile == path else (_clang.rel(dfile) or dfile)
                local = fsig(d, nodes.get((d.location.line, d.location.column, d.spelling)), dshown)
            args = []
            for a in x.ch[1:]:
                sa = strip_all(a)
                ev = f.ptr_evidence(a) or (f"a `{f.uptr_typed(a)}` value" if f.uptr_typed(a) else "")
                args.append({"cls": pcls(a.t), "type": (sa.t.spelling if sa is not None else a.t.spelling),
                             "ptr": ev})
            fname, shown, line = fs.where(x)
            dl = r.location
            dfn = dl.file.name if dl.file else ""
            dshown = fs.report_as if dfn == path else (_clang.rel(dfn) or dfn)
            calls.append({"callee": r.spelling, "mode": mode, "file": shown, "line": line, "function": f.name,
                          "code": fs.text(fname, line), "args": args,
                          "dparams": [pcls(t) for t in dt.argument_types()] if proto else None,
                          "dvariadic": proto and dt.is_function_variadic(),
                          "dret": pcls(dt.get_result()), "drtype": dt.get_result().spelling,
                          "decl_at": f"{dshown}:{dl.line}" if dfn else "",
                          "used": value_used(x), "local_def": local})
    return defs, calls, decls


def decl_cls(t, promote=False):
    return pcls(t, promote)


def pointerish(cls, tname):
    return cls == "ptr" or any(re.search(rf"\b{n}\b", tname) for n in POINTERISH_TYPEDEFS)


def decl_differs(a, ta, b, tb):
    """Why declared class `a` (type spelling ta) disagrees with defined class `b` (tb), or ''.
    32-bit against 64-bit integers only counts when an address travels (a size or a count is
    zero-extended and fits)."""
    if a == b:
        return ""
    wide = ("ptr", "i8")
    if a in wide and b in wide:
        return ""
    if a.startswith(("rec", "hfa")) or b.startswith(("rec", "hfa")):
        return "struct by value against another class" if p_record(a, b, False) else ""
    if a.startswith("f") or b.startswith("f"):
        return "floating class or width differs"
    if {a in wide, b in wide} == {True, False}:
        return "an address is carried in 32 bits" if pointerish(a, ta) or pointerish(b, tb) else ""
    return ""


def scan_P_decl(fs, a64_tu, path):
    """P-decl material: every function declaration (extern / prototype, not a definition) written in
    this repository, with the classes of its return and parameters. Compared in eval_P_decl with the
    definition of the same name (M-078: `extern u32 f(u32)` kept while the definition became uptr)."""
    out, seen = [], set()
    root = str(_clang.ROOT)
    for c in a64_tu.cursor.get_children():
        if c.kind != K.FUNCTION_DECL or c.is_definition() or c.location.file is None:
            continue
        fname = c.location.file.name
        if not (fname == path or fname.startswith(root)) or c.spelling.startswith("__builtin"):
            continue
        key = (fname, c.location.line, c.spelling)
        if key in seen:
            continue
        seen.add(key)
        t = canon(c.type)
        proto = t.kind == TK.FUNCTIONPROTO
        params = list(c.get_arguments()) if proto else []
        rt = t.get_result()
        shown = fs.report_as if fname == path else (_clang.rel(fname) or fname)
        out.append({"name": c.spelling, "file": shown, "line": c.location.line,
                    "code": fs.text(fname, c.location.line), "proto": proto,
                    "params": [decl_cls(p.type) for p in params], "ptypes": [p.type.spelling for p in params],
                    "ret": decl_cls(rt), "rtype": c.result_type.spelling,
                    "variadic": proto and t.is_function_variadic()})
    return out


def definition_for(cands, user, module, picker):
    """The definition that a call or a declaration in the file `user` meets: one of its module, else of the DOL, else of the only
    module that has one; within that, the definition of its own version (declpick), not the first one read."""
    here = module(user)
    for scope in (here, "main(dol)"):
        hit = [x for x in cands if module(x["file"]) == scope]
        if hit:
            return picker.best(hit, user, lambda x: x["file"])[0]
    best = picker.best(cands, user, lambda x: x["file"])
    return best[0] if len({module(x["file"]) for x in best}) == 1 else None


def eval_P_decl(decls, pdefs, report_module, picker):
    out = []
    for dc in decls:
        cands = pdefs.get(dc["name"]) or []
        if not cands:
            continue
        d = definition_for(cands, dc["file"], report_module, picker)
        if d is None or (d["file"], d["line"]) == (dc["file"], dc["line"]):
            continue
        why = []
        if dc["ret"] != "void" and d["ret"] != "void":
            r = decl_differs(dc["ret"], dc["rtype"], d["ret"], d["rtype"])
            if r:
                why.append(f"returns `{dc['rtype']}` ({dc['ret']}) here, `{d['rtype']}` ({d['ret']}) in the "
                           f"definition: {r}")
        if dc["proto"] and not d["knr"] and not dc["variadic"] and not d["variadic"]:
            for i, (a, b) in enumerate(zip(dc["params"], d["params"])):
                r = decl_differs(a, dc["ptypes"][i], b, d["ptypes"][i])
                if r and not (d["reads"] is not None and not d["reads"][i]):
                    why.append(f"parameter {i + 1} is `{dc['ptypes'][i]}` ({a}) here, `{d['ptypes'][i]}` ({b}) "
                               f"in the definition: {r}")
        if why:
            out.append({"check": "P-decl", "file": dc["file"], "line": dc["line"], "function": dc["name"],
                        "code": dc["code"], "mode": "decl", "callee": dc["name"],
                        "definition": f"{d['file']}:{d['line']}",
                        "why": f"declaration of `{dc['name']}` disagrees with its definition at "
                               f"{d['file']}:{d['line']}: " + "; ".join(why)})
    return out


def p_arg(eff, d, ptr, dtype=""):
    """Check id when a value of class eff reaches a parameter of class d, else None."""
    if eff == d:
        return None
    if eff.startswith(("rec", "hfa")) or d.startswith(("rec", "hfa")):
        return p_record(eff, d, False)
    if d == "ptr":
        return "P-widen" if eff == "i4" else None if eff == "i8" else \
            "P-float" if eff.startswith("f") else "P-struct" if eff.startswith("rec") else None
    if d == "i4":
        if eff == "ptr" or (eff == "i8" and ptr):
            return "P-trunc"
        return None if eff == "i8" else "P-float" if eff.startswith("f") else \
            "P-struct" if eff.startswith("rec") else None
    if d == "i8":
        if eff == "i4":
            # a W-register write zero-extends: only an address carried in the 64-bit parameter is lost
            return "P-widen" if ptr or dtype in POINTERISH_TYPEDEFS else "P-int64"
        return None if eff == "ptr" else \
            "P-float" if eff.startswith("f") else "P-struct" if eff.startswith("rec") else None
    if d.startswith("f") or eff.startswith("f"):
        return "P-float"
    if d.startswith("rec") or eff.startswith("rec"):
        return "P-struct"
    return None


def p_ret(decl, d):
    if decl == d or decl == "void":
        return None
    if d == "void":
        return "the definition returns nothing: x0 holds whatever the callee left there"
    pair = {decl, d}
    if pair == {"ptr", "i4"}:
        return "a pointer read through a 32-bit return" if d == "ptr" else "a 32-bit return read as a pointer"
    if decl.startswith(("rec", "hfa")) or d.startswith(("rec", "hfa")):
        chk = p_record(decl, d, True)
        if chk == "P-struct-reg":
            return "INFO:a small struct and an integer share x0: only the member byte order differs"
        return "struct return differs (x8 indirect result / x0-x1 / v0-v3)" if chk else None
    if decl.startswith("f") != d.startswith("f"):
        return "integer and floating returns use different registers (x0 / v0)"
    if decl.startswith("f") and decl != d:
        return "float/double return width differs (s0 / d0)"
    return None


def eval_P(calls, pdefs, report_module, picker):
    out = []
    for c in calls:
        d = c["local_def"]
        if d is None:
            cands = pdefs.get(c["callee"]) or []
            if not cands:
                continue
            d = definition_for(cands, c["file"], report_module, picker)
            if d is None:
                continue
        if c["mode"] == "proto" and c["dparams"] == d["params"] and c["dret"] == d["ret"] and \
                len(c["args"]) == len(d["params"]):
            continue
        where = f"{d['file']}:{d['line']}"
        sig = f"`{d['rtype']} {d['name']}({', '.join(d['ptypes']) or ('...' if d['variadic'] else 'void')})`"
        mode = "knr" if d["knr"] and c["decl_at"] == f"{d['file']}:{d['line']}" else c["mode"]
        via = {"knr": "through its K&R definition (no prototype)",
               "unproto": f"through the unprototyped declaration at {c['decl_at']}",
               "proto": f"through a prototype at {c['decl_at']} that disagrees with the definition",
               "cast": "through a cast of the function"}[mode]
        base = {"check": None, "file": c["file"], "line": c["line"], "function": c["function"], "code": c["code"],
                "mode": mode, "callee": c["callee"], "definition": where, "decl_at": c["decl_at"]}
        fixed = len(d["params"])
        for i, a in enumerate(c["args"][:fixed]):
            chk = p_arg(a["cls"], d["params"][i], a["ptr"], d["ptypes"][i])
            if chk and chk not in ("P-int64", "P-struct-reg") and d["reads"] is not None and not d["reads"][i]:
                chk = "P-unread"
            if chk:
                why = (f"argument {i + 1} ({a['type']}, passed as {a['cls']}) reaches parameter {i + 1} "
                       f"`{d['ptypes'][i]}` ({d['params'][i]}) of {sig} ({where}) {via}")
                if a["ptr"]:
                    why += f"; the value is pointer-derived ({a['ptr']})"
                out.append(dict(base, check=chk, why=why, arg=i + 1))
        n = len(c["args"])
        if n < fixed:
            missing = list(range(n, fixed))
            reads = d["reads"]
            read = [i + 1 for i in missing if reads is None or reads[i]]
            chk = "P-count" if read else "P-count-info"
            why = (f"{n} argument(s) for {fixed} parameter(s) of {sig} ({where}) {via}; "
                   + (f"the definition reads parameter(s) {read}, which hold garbage"
                      if read else "the missing parameters are never read"))
            out.append(dict(base, check=chk, why=why))
        elif n > fixed and not d["variadic"]:
            out.append(dict(base, check="P-count-info",
                            why=f"{n} argument(s) for {fixed} parameter(s) of {sig} ({where}) {via}; "
                                "extra arguments ignored"))
        if c["used"]:
            why = p_ret(c["dret"], d["ret"])
            if why:
                info = why.startswith("INFO:")
                why = why[5:] if info else why
                out.append(dict(base, check="P-struct-reg" if info else "P-ret",
                                why=f"the caller uses the result as `{c['drtype']}` ({c['dret']}); {sig} "
                                    f"({where}) returns {d['ret']}: {why}; {via}"))
    return out


def read_symbols():
    """Retail objects of every module: name -> [(module, section, address, size)], and per
    (module, section) the sorted (address, size, name) list."""
    by_name, by_sec = collections.defaultdict(list), collections.defaultdict(list)
    rx = re.compile(r"^(\S+) = (\.[\w.]+):0x([0-9A-Fa-f]+);\s*//(.*)$")
    base = ROOT / "config/GFZE01"
    for p in [base / "symbols.txt"] + sorted(base.glob("*/symbols.txt")):
        mod = "main(dol)" if p.parent == base else p.parent.name
        for line in p.read_text(errors="replace").splitlines():
            m = rx.match(line)
            if not m or "type:function" in m.group(4):
                continue
            sm = re.search(r"size:0x([0-9A-Fa-f]+)", m.group(4))
            size = int(sm.group(1), 16) if sm else 0
            row = (mod, m.group(2), int(m.group(3), 16), size)
            by_name[m.group(1)].append(row)
            by_sec[(mod, m.group(2))].append((row[2], size, m.group(1)))
    for v in by_sec.values():
        v.sort()
    return by_name, by_sec


def eval_X(uses, copies, xdefs, report_module, picker):
    import bisect
    by_name, by_sec = read_symbols()
    out = []

    def retail(g, file):
        rows = by_name.get(g) or []
        if len(rows) > 1:
            mod = report_module(file)
            rows = [r for r in rows if r[0] == mod] or rows
        return rows[0] if rows else None

    def defn(g, file):
        cands = xdefs.get(g) or []
        shared = [d for d in cands if not d["static"]]
        return next((d for d in cands if d["file"] == file), None) or \
            (picker.best(shared, file, lambda d: d["file"])[0] if shared else None)

    def lands_on(rs, g, lo, hi):
        """Other retail objects inside [lo, hi) of g's address."""
        if rs is None:
            return []
        mod, sec, addr, _ = rs
        rows = by_sec[(mod, sec)]
        i = bisect.bisect_left(rows, (addr + min(lo, 0),))
        hit = []
        while i < len(rows) and rows[i][0] < addr + hi:
            if rows[i][2] != g:
                hit.append(f"{rows[i][2]}(+{rows[i][0] - addr:#x})" if rows[i][0] >= addr
                           else f"{rows[i][2]}(-{addr - rows[i][0]:#x})")
            i += 1
        return hit

    for u in uses:
        g = u["global"]
        rs = retail(g, u["file"])
        d = defn(g, u["file"])
        rsize = rs[3] if rs and rs[3] else None
        cp, ca = (d["ppc"], d["a64"]) if d else u["decl"]
        cp = cp if cp is not None and cp > 0 else None
        ca = ca if ca is not None and ca > 0 else None
        fp, fa = u["far_ppc"], u["far_a64"]
        ep, ea = fp["end_ppc"], fa["end_a64"]
        # `&g + sizeof g` handed to a call is the end pointer (a thread's stack top): not an access
        if fp["how"] == "address passed" and ep - 1 == fp["off_ppc"] and fp["off_ppc"] in (cp, rsize):
            ep -= 1
        if fa["how"] == "address passed" and ea - 1 == fa["off_a64"] and fa["off_a64"] == ca:
            ea -= 1
        covered = d is not None and cp is not None and u["min_off"] >= 0 and ep <= cp
        if rsize is not None and (ep > rsize or u["min_off"] < 0) and not covered:
            chk, site = "X-retail", fp
        elif cp is not None and (ep > cp or u["min_off"] < 0):
            chk, site = "X-def", fp
        elif ca is not None and ea > ca:
            chk, site = "X-lp64", fa
        else:
            continue
        on = lands_on(rs, g, u["min_off"], ep) if chk != "X-lp64" else []
        hx = lambda v: "?" if v is None else hex(v)  # noqa: E731
        what = (f"C definition {hx(cp)}/{hx(ca)} bytes (PowerPC/AArch64, {d['file']}:{d['line']})" if d else
                f"no C definition found, declared {hx(cp)}/{hx(ca)} bytes (PowerPC/AArch64)")
        why = (f"`{g}`: {what}, "
               f"retail {hex(rsize) if rsize else '?'} bytes; {site['how']} through `{site['view']}` at "
               f"+{site['off_ppc']:#x}/+{site['off_a64']:#x} reaches {site['end_ppc']:#x}/{site['end_a64']:#x}")
        if chk == "X-def":
            why += "; the C definition is smaller than the object the code expects on PowerPC too"
        if on:
            why += f"; lands on {', '.join(on[:6])}" + (f" (+{len(on) - 6} more)" if len(on) > 6 else "")
        if u["sites"] > 1:
            why += f"; {u['sites']} accesses in this function"
        out.append({"check": chk, "file": u["file"], "line": site["line"], "function": u["function"],
                    "code": site["code"], "why": why, "global": g, "c_size_ppc": cp, "c_size_a64": ca,
                    "decl_size": list(u["decl"]), "retail_size": rsize, "extent_ppc": ep, "extent_a64": ea,
                    "view": site["view"], "offset": site["off_ppc"], "lands_on": on,
                    "definition": f"{d['file']}:{d['line']}" if d else None})
    for c in copies:
        name, suffix = c["name"], c["suffix"]
        cands = [suffix] + ([suffix[len("fzgx_obj_"):]] if suffix.startswith("fzgx_obj_") else [])
        target = next((s for s in cands if s in by_name or (s in xdefs and not s.startswith("fzgx_"))), None)
        if target is None:
            continue
        d = defn(target, c["file"])
        rs = retail(target, c["file"])
        own = next((x for x in xdefs.get(name) or [] if x["file"] == c["file"]), None)
        t = own["type"] if own else ""
        const = c.get("const") or (t.startswith("const ") and "*" not in t)
        out.append({"check": "X-copy-const" if const else "X-copy", "file": c["file"], "line": c["line"],
                    "function": "", "code": c["code"],
                    "global": target,
                    "why": f"`{name}` is a storage of its own for the retail object `{target}` "
                           f"(retail {hex(rs[3]) if rs and rs[3] else '?'} bytes"
                           + (f", also defined at {d['file']}:{d['line']}" if d else "") +
                           "): writes through one name are not seen through the other outside MWCC",
                    "definition": f"{d['file']}:{d['line']}" if d else None})
    return out


def per_file(job):
    path, report_as, a64_args, ppc_args, inc = job[:5]
    defs_only = len(job) > 5 and job[5]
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
    if defs_only:
        # data unit (src/**/data/*.c): only the definitions it holds outside MWCC, which own the
        # retail objects other files reach through #define aliases and views
        xdefs, _, _ = scan_X(fs, [], a64_tu, ppc_tu, lay, path)
        return {"path": report_as, "errors": [], "findings": [], "types": {}, "globals": [],
                "xdefs": xdefs, "defs_only": True}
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
    owner, pairs = {}, []
    for fn in funcs:
        f = Func(fn, lay)
        pairs.append((fn, f))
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
                if not (p is not None and bop(p) in (BO.Add, BO.Sub)) and not unevaluated(x):
                    check_A(fs, f, x)
            elif x.k == K.CSTYLE_CAST_EXPR:
                if not unevaluated(x):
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
                e = None if f.addr_diff(x.ch[0]) else f.ptr_evidence(x.ch[0])
                sink = sink_kind(x)
                if e:
                    cls, why = "pointer", e
                elif f.uptr_typed(x.ch[0]):
                    cls, why = "uptr", f"`{f.uptr_typed(x.ch[0])}`-typed value"
                    if f.int_origin(x.ch[0]):
                        cls, why = "uptr-int", why + " of integer origin"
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
    xdefs, xcopies, xuses = scan_X(fs, pairs, a64_tu, ppc_tu, lay, path)
    pdefs, pcalls, pdecls = scan_P(fs, pairs, a64_tu, path)
    ires = scan_I(fs, pairs, a64_tu, lay)
    ires.update(scan_C_infer(fs, pairs, lay))
    return dict({"path": report_as, "errors": errors[:5], "findings": fs.findings, "types": types,
                 "globals": variant_globals, "xdefs": xdefs, "xcopies": xcopies, "xuses": xuses,
                 "pdefs": pdefs, "pcalls": pcalls, "pdecls": pdecls, "iacc": fs.iacc}, **ires)


per_file = _clang.job_cached(per_file)


_worker = {}


def per_header(job):
    """Check I evidence from a header no scanned file may include (generated module headers declare
    the real record type of globals that sources only view through one-field locals)."""
    path, a64_args, ppc_args = job
    if "index" not in _worker:
        _worker["index"] = ci.Index.create()
    idx = _worker["index"]
    try:
        ppc_tu = idx.parse(path, args=ppc_args + ["-x", "c"])
        a64_tu = idx.parse(path, args=a64_args + ["-x", "c"])
    except ci.TranslationUnitLoadError:
        return {}
    lay = Layouts(record_layouts(a64_tu, path), record_layouts(ppc_tu, path))
    globs, recs = {}, {}
    for c in a64_tu.cursor.get_children():
        if c.kind != K.VAR_DECL or c.location.file is None or c.location.file.name != path:
            continue
        t = canon(c.type)
        if t.kind == TK.POINTER and canon(t.get_pointee()).kind == TK.RECORD:
            k = tkey(canon(t.get_pointee()))
            if k and lay.both(k):
                globs[c.spelling] = k
                _rec_closure(lay, k, recs)
    return {"path": path, "iglobs": globs, "irecs": recs, "header": True}


per_header = _clang.job_cached(per_header)


# ---------------------------------------------------------------------------------------------

def module_of(rel):
    parts = rel.split("/")
    if parts[0] == "rel" and len(parts) > 2:
        return parts[1]
    if parts[0] == "src" and len(parts) > 3 and parts[1] == "rel":
        return parts[2]
    return "main(dol)" if "dol/" in rel else parts[0]


def selftest(script=__file__):
    """A function and a global defined by the USA, PAL and JP files, each its own way: the cross-file rows (P, X) judge a file against
    its own version's definition (r940). Only the PAL call of `k`, which really disagrees with the PAL `k`, must be reported."""
    usa = {"rel/m/def_usa.c": "void g(int a) { (void)a; }\nvoid k(int a) { (void)a; }\nint v[4];\n",
           "rel/m/use_usa.c": "void g(int);\nextern int v[];\nvoid f_usa(void) { g(1); v[3] = 1; }\n"}
    pal = {"rel/m/aa_pal.c": "void g(char *a) { (void)a; }\nvoid k(char *a) { (void)a; }\nint v[2];\n",
           "rel/m/use_pal.c": "void g(char *);\nvoid k(int);\nextern int v[];\nvoid h_pal(char *p) { g(p); k(1); v[1] = 1; }\n"}
    jp = {"rel/m/aa_japan.c": "void g(double a) { (void)a; }\n"}
    port = Path(__file__).resolve().parents[2] / ".fzgx/portable/port"
    with tempfile.TemporaryDirectory(prefix="lp64_selftest_") as tmp:
        declpick.mini_tree(tmp, usa, pal, jp)
        rows = declpick.run_on_tree(script, tmp, "--regional", *(["--port", str(port)] if port.exists() else []))
    cross = [r for r in rows["findings"] if r["check"][0] in "PX"]
    want = [r for r in cross if r["file"] == "src/rel/m/use_pal.c" and ("`k`" in r["why"] or "void k(char *)" in r["why"])]
    failed = [f"unexpected row {r['check']} {r['file']}:{r['line']}: {r['why'][:160]}" for r in cross if r not in want]
    if not any(r["check"] == "P-decl" for r in want):
        failed.append("no P-decl row for the PAL declaration of k")
    return declpick.report("lp64_audit", 2, failed)


def main():
    if "--selftest" in sys.argv:
        return selftest()
    port = Path(opt("--port", str(Path.home() / "dev/claude/fzero-gx-port")))
    root = Path(opt("--root", str(ROOT))).resolve()
    cg = opt("--compile-game")
    port_inc = opt("--port-include")
    if port_inc is None:
        port_inc = str(Path(cg).parent / "include") if cg else str(port / "build/probe/include")
    common = portflags.clang_front(port) + ["-I", str(root / "include"), "-I", port_inc,
              *portflags.version_defines("GFZE01"),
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
            if not opt("--index"):
                print("lp64_audit: --only narrows the parse; X, P and C-infer rows join the definitions of every file, so without --index "
                      "(the x_defs/p_defs of a whole-tree report) the rows can be fewer than the whole tree's", file=sys.stderr)
        files = [(str(ROOT / r), r, None) for r in rels if (ROOT / r).exists()]
    jobs = []
    for path, as_, incdir in files:
        add = ["-I", incdir] if incdir else []
        jobs.append((path, as_, ["--target=aarch64-none-elf"] + common + add,
                     ["--target=powerpc-none-eabi"] + common + add, str(root / "include")))
    if "--no-data-units" not in sys.argv and not extra:
        have = {a for _, a, _ in files}
        for r in _clang.source_files([], data=True):
            if r not in have and "/data/" in r:
                jobs.append((str(ROOT / r), r, ["--target=aarch64-none-elf"] + common,
                             ["--target=powerpc-none-eabi"] + common, str(root / "include"), True))
    if opt("--from-raw"):
        import pickle
        report(pickle.loads(Path(opt("--from-raw")).read_bytes()))
        return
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
    if "--no-headers" not in sys.argv and not extra:
        hjobs = [(str(h), ["--target=aarch64-none-elf"] + common, ["--target=powerpc-none-eabi"] + common)
                 for h in sorted((root / "include" / "rel").rglob("*.h"))]
        if njobs <= 1:
            hres = list(map(per_header, hjobs))
        else:
            with multiprocessing.get_context("fork").Pool(njobs) as hp:
                hres = hp.map(per_header, hjobs, chunksize=4)
        results.extend(h for h in hres if h)
    if opt("--raw"):
        import pickle
        Path(opt("--raw")).write_bytes(pickle.dumps(results))
    report(results)


def report(results):
    headers = [r for r in results if r.get("header")]
    results = [r for r in results if not r.get("header")]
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
    # X and P join every file's definitions; `--index` adds those of an earlier whole-tree report
    xdefs, pdefs = collections.defaultdict(list), collections.defaultdict(list)
    scanned = {r["path"] for r in results}
    if opt("--index"):
        old = json.loads(Path(opt("--index")).read_text())
        for src, dst in (("x_defs", xdefs), ("p_defs", pdefs)):
            for name, rows in (old.get(src) or {}).items():
                dst[name].extend(d for d in rows if d["file"] not in scanned)
    for r in results:
        for name, d in (r.get("xdefs") or {}).items():
            xdefs[name].append(d)
        for name, d in (r.get("pdefs") or {}).items():
            pdefs[name].append(d)
    # r940: each cross-file row judges a file against its own version's definition (declpick)
    picker = declpick.Picker(ROOT)
    module = lambda f: module_of(_clang.rel(str(ROOT / f)) or f)  # noqa: E731  (a fragment unit: its TU's module)
    xp = eval_X([u for r in results for u in r.get("xuses") or []],
                [c for r in results for c in r.get("xcopies") or []], xdefs, module_of, picker)
    xp += eval_P([c for r in results for c in r.get("pcalls") or []], pdefs, module, picker)
    xp += eval_P_decl([d for r in results for d in r.get("pdecls") or []], pdefs, module, picker)
    xp += eval_I(results + headers)
    xp += eval_C_infer(results)
    for row in xp:
        k = (row["check"], row["file"], row["line"], row["why"])
        if k in seen:
            continue
        seen.add(k)
        row["module"] = module_of(row["file"])
        findings.append(row)
    errs = {r["path"]: r.get("errors") or r.get("error") for r in results if r.get("errors") or r.get("error")}

    def bucket(row):
        if row["check"] == "B":
            return f"B:{row.get('class')}"
        return row["check"]

    for r in findings:
        r["severity"] = "info" if bucket(r) in INFO_BUCKETS else "defect"
    if "--defects-only" in sys.argv:
        shown = [r for r in findings if r["severity"] == "defect"]
    else:
        shown = findings
    counts = collections.Counter(bucket(r) for r in findings)
    per_mod = collections.defaultdict(collections.Counter)
    per_file_ = collections.defaultdict(collections.Counter)
    for r in findings:
        per_mod[r["module"]][bucket(r)] += 1
        per_file_[r["file"]][bucket(r)] += 1
    rep = {"files": sum(1 for r in results if not r.get("defs_only")), "counts": dict(counts),
           "defects": sum(v for k, v in counts.items() if k not in INFO_BUCKETS),
           "info": sum(v for k, v in counts.items() if k in INFO_BUCKETS),
           "per_module": {m: dict(c) for m, c in per_mod.items()},
           "variant_types": types, "variant_globals": globs, "parse_errors": errs, "findings": shown,
           "x_defs": xdefs, "p_defs": pdefs}
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(rep, indent=1) + "\n")
    xp_checks = ["X-retail", "X-def", "X-lp64", "X-copy", "P-trunc", "P-widen", "P-float", "P-struct", "P-count",
                 "P-ret", "P-decl"]
    order = ["A", "I", "C-infer", "A-view", "A-stride", "A-beyond", "I-beyond", "C", "B:pointer", "B-widen", "B:uptr", "D", "A-same", "A-untyped",
             "B:uptr-int", "B:integer", "B:unresolved", "I-same", "I-ambiguous"] + xp_checks + ["X-copy-const", "P-count-info", "P-int64", "P-struct-reg",
                                                          "P-unread"]
    main_checks = ["A", "I", "C-infer", "A-view", "A-stride", "C", "B:pointer", "B-widen"]
    print(f"{sum(1 for r in results if not r.get('defs_only'))} files, {len(types)} layout-variant types, {len(globs)} variant globals")
    print(f"defects: {rep['defects']}   (informational rows, JSON only: {rep['info']})")
    for k in order:
        if counts.get(k) and k not in INFO_BUCKETS:
            print(f"  {k:12} {counts[k]}")
    print("informational (same offset on both targets, integer values, ABI-neutral widening, unverifiable views):")
    for k in order:
        if counts.get(k) and k in INFO_BUCKETS:
            print(f"  {k:12} {counts[k]}")
    if opt("--md"):
        md = ["# LP64 audit (tools/portable/lp64_audit.py)", "",
              f"{sum(1 for r in results if not r.get('defs_only'))} files scanned; {len(types)} layout-variant record types; "
              f"{len(globs)} file-scope objects of a variant type; {len(errs)} files with libclang errors.", "",
              "| check | count | meaning |", "|---|---|---|"]
        meaning = {"A": "raw PowerPC offset/stride into a layout-variant object: moved field or wrong width",
                   "I": "raw PowerPC offset from an untyped base (void * parameter, view of a global) whose "
                        "type is inferred from the callers / the global's declaration: moved field or wrong width",
                   "C-infer": "allocation of a PowerPC-sized constant whose buffer a callee uses as a "
                              "layout-variant record (task pools, track-query records: M-054, M-066, M-068)",
                   "I-beyond": "inferred-type raw offset past the inferred record (partial view; JSON only)",
                   "I-same": "inferred-type raw offset landing on the same field on LP64 (harmless; JSON only)",
                   "I-ambiguous": "untyped base whose callers pass different record types (JSON only)",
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
                   "B:uptr-int": "uptr/sptr-typed value truncated, every value reaching it is an integer of "
                                 "at most 32 bits, a masked value or an address difference, or an explicit cast only compared with constants (JSON only)",
                   "B:integer": "64->32 truncation of a non-pointer value (JSON only)",
                   "B:unresolved": "diagnostic not mapped to the AST (JSON only)",
                   "X-retail": "address of a global reaching past its retail symbol (spans other retail objects: R2)",
                   "X-def": "reaches past the C definition on PowerPC too (definition smaller than retail)",
                   "X-lp64": "only the AArch64 extent passes the C definition (pointer/long members in the view)",
                   "X-copy": "`<function>__<retail object>` defined as a storage of its own (not aliased)",
                   "P-trunc": "pointer (or pointer-derived value) reaches a parameter narrower than 64 bits",
                   "P-widen": "32-bit value reaches a pointer/64-bit parameter (upper half undefined)",
                   "P-float": "float/double or integer/floating class differs between call and definition",
                   "P-struct": "struct by value against pointer/scalar (or another struct size)",
                   "P-count": "fewer arguments than parameters, and the definition reads a missing one",
                   "P-ret": "result used with a class the definition does not return (void, int/pointer...)",
                   "P-decl": "extern/prototype of a function disagreeing with its definition in return or "
                             "parameter class/width (pointer vs 32-bit, float vs double, struct vs scalar: M-078)",
                   "P-count-info": "argument count differs, missing parameters unread or extras (JSON only)",
                   "P-int64": "32-bit integer into a 64-bit integer parameter (zero-extended: sizes; JSON only)",
                   "P-struct-reg": "struct of <= 8 bytes against an integer in the same register "
                                   "(member byte order; JSON only)",
                   "P-unread": "argument class mismatch on a parameter the definition never reads (JSON only)",
                   "X-copy-const": "const copy of a retail object (same bytes, read-only: harmless; JSON only)"}
        md[4:4] = [f"{rep['defects']} defect rows (checks below); {rep['info']} informational rows "
                   "(marked `info`, JSON `severity`), not counted as defects.", ""]
        for k in order:
            if counts.get(k):
                md.append(f"| {k}{' (info)' if k in INFO_BUCKETS else ''} | {counts[k]} | {meaning[k]} |")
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
            rows = [r for r in shown if bucket(r) == k]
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
        md += ["", "## X and P per module", "", "| module | " + " | ".join(xp_checks) + " |",
               "|---|" + "---|" * len(xp_checks)]
        for m, c in sorted(per_mod.items(), key=lambda kv: -sum(kv[1][k] for k in xp_checks)):
            if sum(c[k] for k in xp_checks):
                md.append(f"| {m} | " + " | ".join(str(c.get(k, 0)) for k in xp_checks) + " |")
        md += ["", "## Top 20 files (X and P)", "", "| file | total | " + " | ".join(xp_checks) + " |",
               "|---|---|" + "---|" * len(xp_checks)]
        top = sorted(per_file_.items(), key=lambda kv: -sum(kv[1][k] for k in xp_checks))[:20]
        for fl, c in top:
            md.append(f"| {fl} | {sum(c[k] for k in xp_checks)} | "
                      + " | ".join(str(c.get(k, 0)) for k in xp_checks) + " |")
        for k in xp_checks:
            rows = [r for r in findings if r["check"] == k]
            if not rows:
                continue
            md += ["", f"## {k} ({len(rows)})", "", "| file:line | function | mode | code | why |",
                   "|---|---|---|---|---|"]
            for r in sorted(rows, key=lambda r: (r["file"], r["line"])):
                code = r["code"].replace("|", "\\|")
                why = r["why"].replace("|", "\\|")
                md.append(f"| {r['file']}:{r['line']} | {r['function']} | {r.get('mode', '')} | `{code}` | {why} |")
        if errs:
            md += ["", "## Files with libclang errors", ""] + [f"- {p}: {e if isinstance(e, str) else e[0]}" for p, e in sorted(errs.items())]
        Path(opt("--md")).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    sys.exit(main())
