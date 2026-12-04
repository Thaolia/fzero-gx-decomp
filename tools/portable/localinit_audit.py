#!/usr/bin/env python3
"""Integer initialisers read through a narrower or wider view (the SELECT MODE class, M-128).

SELECT MODE showed only GRAND PRIX because `fn_10_13ECC` (sel_b.c) held its button table in a local
`struct { u32 a[36]; } loc_C4 = {{0x00010000, 0x0000A117, ...}}` and read it through
`struct { s16 unk_0, unk_2; u32 unk_4, unk_8; s16 unk_C, unk_E; } *`: MWCC (big-endian) puts the halfword 1
of the word 0x00010000 into unk_0, the little-endian port into unk_2. blobstruct_audit sees global *objects*
defined as bytes/words; this tool sees what it cannot: a LOCAL, a function `static` or a private file-scope
object, often produced by the lifter as `*_Copy<N> x = {{...}}` or `u32 buf[N] = {...}`, whose bytes are
reinterpreted by a cast, a copy or a call argument.

Method (libclang; every file is parsed as the port (aarch64-none-elf, little-endian, the port's own flags and
`#if FZGX_RETAIL_LAYOUT`) and as the console (powerpc-none-eabi, big-endian, with -D__MWERKS__ so that host
adaptations keyed on __MWERKS__ such as INTERVIEW_TEXT_WORD read as the MWCC text; a site that exists only in
host-only text is paired with a plain big-endian parse instead). `FZGX_S16_PAIR`, `FZGX_BE32_WORD`,
`FZGX_U8_QUAD` and every host `#if` are therefore seen exactly as each target compiles them.

  1. A variable whose initialiser lists integer/float constants (an array or a struct of them, at least one
     non-zero) is laid out byte by byte: each leaf is stored in the byte order of its parse. Pointer and
     unevaluated leaves are unknown bytes. The object may be a local, a function static, a file static or a
     global defined in the .c file itself (uses before the definition are followed to it).
  2. A site is where that object's address (`&x`, `x`, `&x.m[k]`, `(u8 *)&x + K`, a local pointer assigned once
     from one of these) is converted to a pointer to another type: an explicit cast (the outermost of a chain),
     a call argument whose parameter is `T *`, an initialiser or an assignment of a `T *` variable, a
     `memcpy(dst, &x, n)` or `*(U *)dst = x` copy (the destination's own type is the view, at its offset).
     T is a struct (members flattened) or an integer/float scalar of any width.
  3. The two parses are paired by source position. Every member of the view (repeated from the site's byte offset
     to the end of the object) is read from the console bytes (big-endian) and from the host bytes (little-endian);
     members that read differently are the finding. A table already written with FZGX_S16_PAIR / FZGX_BE32_WORD /
     FZGX_U8_QUAD / FZGX_U8_PAIRS reads the same on both and produces nothing; a member that is exactly an
     initialised leaf is skipped (a difference there is a deliberate host adaptation of that leaf).

Severity:
  HIGH    members differ and one of them is read or written by name in the function (record view), or the cast
          is dereferenced / indexed right there (scalar view);
  MEDIUM  members differ but the view is handed on, stored, or used by name only in other functions of the file,
          the byte offset is not constant, the view type is unresolved, or the function also converts with FZGX_BE*;
  LOW     only padding-named members differ; a byte table copied into an integer (same memory image); whole words
          copied to another `*(T *)` word; the bytes differ only after the first NUL of a `char *` view; the cast
          fills an initialiser slot of a field no code reads by name; a write through the view (not read).
Not seen: objects filled by assignments (no initialiser list), views reached through a pointer parameter or a
pointer returned by a function, headers (objects and sites of the .c file itself only), designated initialisers
and bit-fields (the object is skipped), the `fzgx_*` scaffolding (see --scaffold).
False positives to expect: a view whose differing members are never read (the row lists which members differ:
`((u32 *)tab)[3 * i + 2]` reading one member of a u8/u32 record array), a pointer cast to `u8 *` and then handed to a
typed callee, accessors that return the address of a field, a word loaded from a byte table and stored back as
bytes (FONT_COLOR_BYTES_AT).

Validation (decomp root):
  --rev 0cc840f9^ --only sel/sel_b.c   reports fn_10_13ECC loc_C4 (HIGH: unk_0 / unk_2 / unk_C / unk_E of
                                       fn_10_13ECC_Entry); the working tree (FZGX_S16_PAIR) reports none.
  --rev 53a593dd --only main_rel/rob.c   (the tree before round r210) reports 284 byte lists (Part92554.unk_C
                                       tables stored as u32 words); the working tree reports none.

Usage (decomp root, system python3 with python3-clang):
  python3 tools/portable/localinit_audit.py [FILE.c ...] [--only SUBSTR] [--rev REV] [--all] [--jobs N]
        [--json OUT] [--md OUT] [--port PORT_ROOT]
  --only SUBSTR  scan the files whose path contains SUBSTR
  --rev REV      read include/ and the scanned files from git revision REV
  --all          also print LOW rows
  --scaffold     also report the `fzgx_*` scaffolding objects (per-function copies, layout carriers)
  --jobs N       parse N files at a time (default: every core)
Exit status: 0 (findings are a report, not a failure).
"""
import ctypes
import json
import multiprocessing
import os
import subprocess
import sys
import tempfile
from collections import defaultdict
from pathlib import Path

if __name__ == "__main__" and ("-h" in sys.argv[1:] or "--help" in sys.argv[1:]):
    print(__doc__)
    sys.exit(0)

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
lib.clang_EvalResult_getAsUnsigned.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsUnsigned.restype = ctypes.c_ulonglong
lib.clang_EvalResult_getAsDouble.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsDouble.restype = ctypes.c_double
lib.clang_EvalResult_dispose.argtypes = [ctypes.c_void_p]
lib.clang_getCursorUnaryOperatorKind.argtypes = [ci.Cursor]
UO_ADDR, UO_DEREF = 5, 6
REV_TMP = []
INTS = (TK.CHAR_S, TK.CHAR_U, TK.UCHAR, TK.SCHAR, TK.SHORT, TK.USHORT, TK.INT, TK.UINT, TK.LONG, TK.ULONG,
        TK.LONGLONG, TK.ULONGLONG, TK.BOOL, TK.ENUM)
FLOATS = (TK.FLOAT, TK.DOUBLE)
LIBC = {"memcpy", "memset", "memmove", "memcmp", "strcpy", "strncpy", "strcmp", "strncmp", "strcat", "strlen",
        "sprintf", "snprintf", "printf", "OSReport", "__memcpy", "__memset", "bzero", "DCFlushRange",
        "DCInvalidateRange", "DCStoreRange", "DCZeroRange", "memclr", "memchr", "strchr", "OSPanic", "sscanf"}
FILLER = ("pad", "_pad", "unused", "fill", "gap", "reserved", "dummy", "_")
MAX_ELEMS = 256


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


def evaluate(c):
    """('i', value) / ('f', value) / None for a constant expression."""
    r = lib.clang_Cursor_Evaluate(c)
    if not r:
        return None
    try:
        k = lib.clang_EvalResult_getKind(r)
        if k == 1:
            return ("i", lib.clang_EvalResult_getAsLongLong(r))
        if k == 2:
            return ("f", lib.clang_EvalResult_getAsDouble(r))
        return None
    finally:
        lib.clang_EvalResult_dispose(r)


def peel(c):
    while c is not None and c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
        kids = list(c.get_children())
        if len(kids) != 1:
            break
        c = kids[0]
    return c


def unop(c):
    return lib.clang_getCursorUnaryOperatorKind(c) if c.kind == K.UNARY_OPERATOR else 0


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


def pos(c):
    loc = c.location
    return (real(loc.file.name) if loc.file else None, loc.line, loc.column)


def scalar(t):
    """('i'|'f'|'p', width) of a scalar canonical type, else None."""
    t = t.get_canonical()
    if t.kind in INTS:
        return ("i", t.get_size())
    if t.kind in FLOATS:
        return ("f", t.get_size())
    if t.kind == TK.POINTER:
        return ("p", t.get_size())
    return None


def aggregate(t):
    return t.get_canonical().kind in (TK.CONSTANTARRAY, TK.RECORD)


class Nodes:
    def __init__(self, items):
        self.items, self.i = items, 0

    def peek(self):
        return self.items[self.i] if self.i < len(self.items) else None

    def pop(self):
        n = self.items[self.i]
        self.i += 1
        return n


class Layout:
    """Bytes of one object: `buf` (stored in the byte order of the parse), `known` per byte."""
    def __init__(self, size, big):
        self.size, self.big = size, big
        self.buf, self.known = bytearray(size), bytearray(b"\x01" * size)   # unnamed bytes are zero
        self.nonzero = False
        self.bad = False
        self.leaves = 0
        self.maxw = 1
        self.spans = set()      # (offset, width) of every initialised leaf

    def put(self, off, w, kind, val):
        if off < 0 or off + w > self.size:
            self.bad = True
            return
        if kind == "i":
            data = (val & ((1 << (8 * w)) - 1)).to_bytes(w, "big" if self.big else "little")
        else:
            import struct
            fmt = {4: "f", 8: "d"}.get(w)
            if fmt is None:
                self.bad = True
                return
            data = struct.pack((">" if self.big else "<") + fmt, val)
        self.buf[off:off + w] = data
        self.leaves += 1
        self.maxw = max(self.maxw, w)
        self.spans.add((off, w))
        if any(data):
            self.nonzero = True

    def opaque(self, off, w):
        if off >= 0 and off + w <= self.size:
            self.known[off:off + w] = bytes(w)


def fill(t, nodes, base, lay):
    """Consume the initialiser `nodes` for type `t` at byte `base` (brace elision handled)."""
    t = t.get_canonical()
    if t.kind == TK.CONSTANTARRAY:
        et = t.element_type.get_canonical()
        esz = et.get_size()
        n = t.element_count
        if esz <= 0:
            lay.bad = True
            return
        for i in range(n):
            if nodes.peek() is None:
                return
            leaf(et, nodes, base + i * esz, lay)
    elif t.kind == TK.RECORD:
        decl = t.get_declaration()
        is_union = decl.kind == K.UNION_DECL
        for f in t.get_fields():
            if f.is_bitfield():
                lay.bad = True
                return
            if nodes.peek() is None:
                break
            off = base + f.get_field_offsetof() // 8
            leaf(f.type, nodes, off, lay)
            if is_union:
                break
    else:
        lay.bad = True


def leaf(t, nodes, off, lay):
    ct = t.get_canonical()
    n = nodes.peek()
    if n is None:
        return
    if aggregate(ct):
        if n.kind == K.INIT_LIST_EXPR:
            fill(ct, Nodes(list(nodes.pop().get_children())), off, lay)
        else:
            fill(ct, nodes, off, lay)
        return
    nodes.pop()
    if n.kind == K.INIT_LIST_EXPR:          # a scalar in braces
        kids = list(n.get_children())
        if not kids:
            return
        n = kids[0]
    s = scalar(ct)
    if s is None:
        lay.bad = True
        return
    if s[0] == "p":
        lay.opaque(off, s[1])
        return
    v = evaluate(n)
    if v is None:
        p = peel(n)
        if not (p is not None and p.kind == K.UNEXPOSED_EXPR and not list(p.get_children())):   # not a filler
            lay.opaque(off, s[1])
        return
    if s[0] == "i" and v[0] == "f":
        v = ("i", int(v[1]))
    elif s[0] == "f" and v[0] == "i":
        v = ("f", float(v[1]))
    lay.put(off, s[1], s[0], v[1])


def init_layout(decl, big):
    """Layout of an initialised variable, or None when it is not an integer/float constant table."""
    t = decl.type.get_canonical()
    size = t.get_size()
    if size <= 0 or t.kind not in (TK.CONSTANTARRAY, TK.RECORD):
        return None
    inits = [c for c in decl.get_children() if c.kind == K.INIT_LIST_EXPR]
    if len(inits) != 1:
        return None
    lay = Layout(size, big)
    fill(t, Nodes(list(inits[0].get_children())), 0, lay)
    if lay.bad or not lay.nonzero:
        return None
    return lay


def view_members(t):
    """Flattened members of a view type: [(path, root, offset, width, kind)], size; None when unresolved."""
    ct = t.get_canonical()
    if ct.kind in (TK.RECORD, TK.CONSTANTARRAY):
        if ct.get_size() <= 0:
            return None
        out = []

        def walk(rt, base, path, root, depth):
            if depth > 6 or len(out) > MAX_ELEMS:
                return
            for f in rt.get_fields():
                if f.is_bitfield() or f.type.get_size() <= 0:
                    continue
                off = base + f.get_field_offsetof() // 8
                name = f.spelling or "?"
                p = (path + "." + name) if path else name
                r = root or (name, pos(f))
                member(f.type.get_canonical(), off, p, r, depth)

        def member(ft, off, p, r, depth):
            if ft.kind == TK.RECORD:
                walk(ft, off, p, r, depth + 1)
            elif ft.kind == TK.CONSTANTARRAY:
                et = ft.element_type.get_canonical()
                esz = et.get_size()
                n = min(ft.element_count, MAX_ELEMS)
                if esz > 0:
                    for i in range(n):
                        member(et, off + i * esz, "%s[%d]" % (p, i), r, depth + 1)
            else:
                s = scalar(ft)
                if s:
                    out.append((p, r, off, s[1], s[0]))

        if ct.kind == TK.RECORD:
            walk(ct, 0, "", None, 0)
        else:
            member(ct, 0, "", ("*", None), 0)
        return {"size": ct.get_size(), "members": out, "name": t.spelling}
    s = scalar(ct)
    if s and s[0] in "if":
        return {"size": s[1], "members": [("*", ("*", None), 0, s[1], s[0])], "name": t.spelling, "scalar": True}
    return None


class Extractor:
    def __init__(self, tu, main, big):
        self.tu, self.main, self.big = tu, main, big
        self.vars = {}      # (line, col) -> dict(name, scope, fn, layout)
        self.sites = {}     # (line, col, tag) -> payload
        self.uses = defaultdict(set)    # field declaration position -> {fn}
        self.defs = set()   # functions defined in this file
        self.slot_of = {}   # position of an initialiser leaf -> declaration position of the field it fills (None: array element)
        self.image_src = set()  # casts whose words are copied straight into another `*(T *)` word
        self.void_args = set()  # casts handed straight to a `void *` parameter
        self.converts = set()   # functions calling fzgx_be*_load/store or a bswap builtin
        self.alias = {}     # pointer variable (line, col) -> (var key, K, exact)
        self.fn = None
        self.layouts = {}

    # ----- variables
    def var_of(self, decl):
        """Key of an initialised constant-table variable declared in the main file, else None."""
        if decl is None or decl.kind != K.VAR_DECL:
            return None
        if not decl.is_definition():       # a use before the definition resolves to the header's `extern`
            decl = decl.get_definition() or decl
        key = (decl.location.line, decl.location.column)
        loc = decl.location.file
        if loc is None or real(loc.name) != self.main:
            return None
        if key in self.layouts:
            return key if self.layouts[key] is not None else None
        lay = init_layout(decl, self.big)
        self.layouts[key] = lay
        if lay is None:
            return None
        pk = decl.semantic_parent.kind if decl.semantic_parent is not None else None
        static = decl.storage_class == ci.StorageClass.STATIC
        scope = ("local-static" if static else "local") if pk == K.FUNCTION_DECL else (
            "file-static" if static else "global")
        self.vars[key] = dict(name=decl.spelling, scope=scope, layout=lay, size=lay.size)
        return key

    def layout_for(self, key):
        """The variable declared at `key` (line, column), laid out on demand: a file-scope object another parse's
        site refers to although this parse has no site of its own for it."""
        if key in self.vars:
            return self.vars[key]
        for c in self.tu.cursor.get_children():
            if c.kind == K.VAR_DECL and (c.location.line, c.location.column) == key and c.location.file is not None \
                    and real(c.location.file.name) == self.main:
                if self.var_of(c) is not None:
                    return self.vars[key]
                break
        return None

    def addr_of(self, e, depth=0):
        """(var key, K, exact) when `e` is the address of (a part of) a constant-table variable."""
        e = peel(e)
        if e is None or depth > 10:
            return None
        if e.kind == K.DECL_REF_EXPR:
            ref = e.referenced
            if ref is None or ref.kind != K.VAR_DECL:
                return None
            ct = ref.type.get_canonical()
            if ct.kind == TK.CONSTANTARRAY:
                k = self.var_of(ref)
                return (k, 0, True) if k else None
            if ct.kind == TK.POINTER:
                return self.alias.get((ref.location.line, ref.location.column))
            return None
        if unop(e) == UO_ADDR:
            return self.place(list(e.get_children())[0], 0, True, depth + 1)
        if e.kind == K.MEMBER_REF_EXPR:        # array member decays
            return self.place(e, 0, True, depth + 1) if e.type.get_canonical().kind == TK.CONSTANTARRAY else None
        if e.kind == K.CSTYLE_CAST_EXPR:
            kids = [k for k in e.get_children() if k.kind != K.TYPE_REF]
            return self.addr_of(kids[-1], depth + 1) if kids else None
        if e.kind == K.BINARY_OPERATOR and e.binary_operator in (BO.Add, BO.Sub):
            kids = list(e.get_children())
            if len(kids) != 2:
                return None
            base = self.addr_of(kids[0], depth + 1)
            if base is None:
                return None
            pt = kids[0].type.get_canonical()
            sz = (pt.get_pointee() if pt.kind == TK.POINTER else pt.element_type if pt.kind == TK.CONSTANTARRAY
                  else None)
            sz = max(sz.get_canonical().get_size(), 1) if sz is not None else 1
            n = evaluate(kids[1])
            if n is None or n[0] != "i":
                return (base[0], base[1], False)
            return (base[0], base[1] + (n[1] if e.binary_operator == BO.Add else -n[1]) * sz, base[2])
        return None

    def place(self, e, rel, exact, depth):
        """Address of the lvalue `e`: (var key, K, exact)."""
        e = peel(e)
        if e is None or depth > 10:
            return None
        if e.kind == K.DECL_REF_EXPR:
            ref = e.referenced
            k = self.var_of(ref)
            return (k, rel, exact) if k else None
        if e.kind == K.ARRAY_SUBSCRIPT_EXPR:
            kids = list(e.get_children())
            if len(kids) != 2:
                return None
            i = evaluate(kids[1])
            sz = max(e.type.get_canonical().get_size(), 1)
            return self.place(kids[0], rel + (i[1] * sz if i and i[0] == "i" else 0),
                              exact and bool(i and i[0] == "i"), depth + 1)
        if e.kind == K.MEMBER_REF_EXPR:
            ref = e.referenced
            kids = list(e.get_children())
            if ref is None or ref.kind != K.FIELD_DECL or not kids or e.type.get_canonical().kind == TK.POINTER and False:
                return None
            sub = peel(kids[0])
            if sub is None or sub.type.get_canonical().kind == TK.POINTER:
                return None     # `p->m`: through a pointer, not the object itself
            return self.place(kids[0], rel + ref.get_field_offsetof() // 8, exact, depth + 1)
        return None

    # ----- initialiser slots: which field an initialiser leaf fills (a pointer table's `u8 *at_A38` is never read by name)
    def slots(self, t, nodes, fpos):
        ct = t.get_canonical()
        if ct.kind == TK.CONSTANTARRAY:
            for _ in range(ct.element_count):
                if nodes.peek() is None:
                    return
                self.slot_leaf(ct.element_type, nodes, fpos)
        elif ct.kind == TK.RECORD:
            for f in ct.get_fields():
                if f.is_bitfield() or nodes.peek() is None:
                    return
                self.slot_leaf(f.type, nodes, pos(f))

    def slot_leaf(self, t, nodes, fpos):
        n = nodes.peek()
        if aggregate(t):
            sub = Nodes(list(nodes.pop().get_children())) if n.kind == K.INIT_LIST_EXPR else nodes
            self.slots(t, sub, fpos)
            return
        n = nodes.pop()
        if n.kind == K.INIT_LIST_EXPR:
            kids = list(n.get_children())
            if not kids:
                return
            n = kids[0]
        p = peel(n)
        if p is not None:
            self.slot_of[pos(p)] = fpos

    # ----- sites
    def view_of(self, ptype):
        pt = ptype.get_canonical()
        if pt.kind != TK.POINTER:
            return None
        return self.view_of_type(pt.get_pointee())

    def view_of_type(self, tt):
        if tt is None or tt.get_canonical().kind in (TK.VOID, TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO):
            return None
        v = view_members(tt)
        if v is None:
            return {"unresolved": True, "name": tt.spelling}
        return v

    def typed_target(self, e, depth=0):
        """(type, byte offset, exact) of the object a destination address designates, looking through casts and
        `+ n` (`(Copy88 *)&dst` -> type of dst; `(u8 *)&dst + 56` -> dst at 56); None for a `void *`."""
        e = peel(e)
        if e is None or depth > 10:
            return None
        if e.kind == K.CSTYLE_CAST_EXPR:
            kids = [x for x in e.get_children() if x.kind != K.TYPE_REF]
            return self.typed_target(kids[-1], depth + 1) if kids else None
        if e.kind == K.BINARY_OPERATOR and e.binary_operator in (BO.Add, BO.Sub):
            kids = list(e.get_children())
            base = self.typed_target(kids[0], depth + 1) if len(kids) == 2 else None
            if base is None:
                return None
            pt = kids[0].type.get_canonical()
            et = pt.get_pointee() if pt.kind == TK.POINTER else pt.element_type if pt.kind == TK.CONSTANTARRAY else None
            n = evaluate(kids[1])
            if et is None or n is None or n[0] != "i":
                return (base[0], base[1], False)
            sz = max(et.get_canonical().get_size(), 1)
            return (base[0], base[1] + (n[1] if e.binary_operator == BO.Add else -n[1]) * sz, base[2])
        if unop(e) == UO_ADDR:
            sub = list(e.get_children())
            return (sub[0].type, 0, True) if sub else None
        t = e.type.get_canonical()
        if t.kind == TK.POINTER:
            return (t.get_pointee(), 0, True)
        return (t, 0, True) if t.kind == TK.CONSTANTARRAY else None

    def table_of(self, e):
        """(var key, K, exact) of a table read as a value: `tab`, `*(T *)&tab`, `*(T *)tab`."""
        e = peel(e)
        if e is None:
            return None
        if e.kind == K.DECL_REF_EXPR and e.referenced is not None and e.referenced.kind == K.VAR_DECL:
            k = self.var_of(e.referenced)
            return (k, 0, True) if k else None
        if unop(e) == UO_DEREF:
            sub = list(e.get_children())
            return self.addr_of(sub[0]) if sub else None
        return None

    def image_copy(self, lhs, rhs):
        """`*(u32 *)dst = *(u32 *)src` / `= ((u32 *)src)[i]`: whole words of memory move unchanged, so the source's
        byte order is irrelevant (the same words are read back through the destination's own view)."""
        r = peel(rhs)
        if r is None or r.type.get_canonical().kind not in INTS or lhs.type.get_canonical().get_size() != r.type.get_canonical().get_size():
            return
        if unop(r) == UO_DEREF or r.kind == K.ARRAY_SUBSCRIPT_EXPR:
            kids = list(r.get_children())
            if kids:
                self.image_src.add(pos(peel(kids[0])))

    def copy_site(self, c, src, dst, how, callee=None):
        """`*(T *)dst = table` / `memcpy(dst, &table, n)`: the table's bytes land in `dst`'s object at its offset,
        so the destination's view starts at table byte (K - destination offset)."""
        a = self.table_of(src) if how != "memcpy" else self.addr_of(src)
        v = self.view_of_type(dst[0]) if dst else None
        key = pos(c) + (how,)
        if a is None or v is None or key[0] != self.main:
            return
        self.sites[key] = dict(var=a[0], K=a[1] - dst[1], exact=a[2] and dst[2], view=v, fn=self.fn, how=how,
                               direct=True, callee=None)

    def site(self, c, expr, ptype, how, parent=None, callee=None, store=False):
        if store and parent in ("deref", "index", "member"):
            return      # a write through the view: the initial bytes are not read through it
        a = self.addr_of(expr)
        if a is None:
            return
        v = self.view_of(ptype)
        if v is None:
            return
        key = pos(c) + (how,)
        if key[0] != self.main:
            return
        self.sites[key] = dict(var=a[0], K=a[1], exact=a[2], view=v, fn=self.fn, how=how,
                               direct=parent in ("deref", "index", "member"), callee=callee,
                               slot=("none" if pos(c) not in self.slot_of else
                                     "elem" if self.slot_of[pos(c)] is None else self.slot_of[pos(c)]))

    def walk(self, c, parent=None, store=False):
        k = c.kind
        if k == K.VAR_DECL and aggregate(c.type):
            inits = [x for x in c.get_children() if x.kind == K.INIT_LIST_EXPR]
            if len(inits) == 1:
                self.slots(c.type, Nodes(list(inits[0].get_children())), None)
        if k == K.FUNCTION_DECL and c.is_definition():
            self.fn = c.spelling
            self.defs.add(c.spelling)
        elif k == K.MEMBER_REF_EXPR and c.referenced is not None:
            self.uses[pos(c.referenced)].add(self.fn)
        elif k == K.CSTYLE_CAST_EXPR:
            kids = [x for x in c.get_children() if x.kind != K.TYPE_REF]
            if (kids and c.type.get_canonical().kind == TK.POINTER and parent != "chain"
                    and pos(c) not in self.void_args):
                self.site(c, kids[-1], c.type, "cast", parent, store=store)
        elif (k == K.BINARY_OPERATOR and c.binary_operator in (BO.Add, BO.Sub) and parent in ("deref", "index", "member")
              and c.type.get_canonical().kind == TK.POINTER):
            self.site(c, c, c.type, "ptr", parent, store=store)
        elif k == K.CALL_EXPR:
            kids = list(c.get_children())
            ref = c.referenced
            if ref is not None and ref.spelling.startswith(("fzgx_be", "__builtin_bswap")):
                self.converts.add(self.fn)
            if ref is not None and ref.spelling in ("memcpy", "memmove", "__memcpy") and len(kids) >= 3:
                self.copy_site(c, kids[2], self.typed_target(kids[1]), "memcpy")
            ft = kids[0].type.get_canonical() if kids else None
            if ft is not None and ft.kind == TK.POINTER:
                ft = ft.get_pointee().get_canonical()
            if ft is not None and ft.kind == TK.FUNCTIONPROTO and ref is not None:
                params = list(ft.argument_types())
                for i, a in enumerate(kids[1:]):
                    pa = peel(a)
                    if (i < len(params) and params[i].get_canonical().kind == TK.POINTER and pa is not None
                            and pa.kind == K.CSTYLE_CAST_EXPR
                            and params[i].get_canonical().get_pointee().get_canonical().kind == TK.VOID):
                        self.void_args.add(pos(pa))     # `f((u32 *)&x)` for `const void *`: the callee decides

                    if i < len(params) and params[i].get_canonical().kind == TK.POINTER:
                        self.site(a, a, params[i], "arg%d" % i, "call", ref.spelling)
        elif k == K.VAR_DECL and c.type.get_canonical().kind == TK.POINTER:
            init = [x for x in c.get_children() if x.kind not in (K.TYPE_REF, K.INTEGER_LITERAL)]
            if init and c.location.file is not None:
                a = self.addr_of(init[-1])
                if a is not None:
                    self.alias[(c.location.line, c.location.column)] = a
                    self.site(c, init[-1], c.type, "init")
        elif k == K.BINARY_OPERATOR and c.binary_operator == BO.Assign:
            kids = list(c.get_children())
            if len(kids) == 2 and unop(peel(kids[0])) == UO_DEREF:
                self.image_copy(kids[0], kids[1])
            if len(kids) == 2 and unop(peel(kids[0])) == UO_DEREF:
                dst = list(peel(kids[0]).get_children())
                if dst:
                    self.copy_site(c, kids[1], self.typed_target(dst[0]), "copy")
            if len(kids) == 2 and kids[0].type.get_canonical().kind == TK.POINTER:
                lhs = peel(kids[0])
                a = self.addr_of(kids[1])
                if a is not None:
                    if lhs.kind == K.DECL_REF_EXPR and lhs.referenced is not None and lhs.referenced.kind == K.VAR_DECL:
                        r = lhs.referenced
                        self.alias.setdefault((r.location.line, r.location.column), a)
                    self.site(c, kids[1], kids[0].type, "assign")
        chain = k == K.CSTYLE_CAST_EXPR or (k == K.BINARY_OPERATOR and c.binary_operator in (BO.Add, BO.Sub))
        kind_here = ("chain" if chain else "deref" if unop(c) == UO_DEREF else "index" if k == K.ARRAY_SUBSCRIPT_EXPR else
                     "member" if k == K.MEMBER_REF_EXPR else "call" if k == K.CALL_EXPR else
                     "x")
        kids = list(c.get_children())
        keep = store and k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR, K.ARRAY_SUBSCRIPT_EXPR,
                               K.MEMBER_REF_EXPR) or (store and (chain or unop(c) == UO_DEREF))
        for i, ch in enumerate(kids):
            is_store = keep or (k == K.BINARY_OPERATOR and c.binary_operator == BO.Assign and i == 0)
            self.walk(ch, kind_here if k not in (K.PAREN_EXPR, K.UNEXPOSED_EXPR) else parent, is_store)


def extract(path, args, big, main):
    index = ci.Index.create()
    tu = index.parse(path, args=args)
    fatal = [d for d in tu.diagnostics if d.severity >= 4]
    if fatal:
        return {"error": fatal[0].spelling}
    ex = Extractor(tu, main, big)
    for c in tu.cursor.get_children():
        if c.location.file is not None and real(c.location.file.name) == main:
            ex.fn = None
            ex.walk(c)
    return ex


def per_file(job):
    path, main, host_args, ppc_args = job
    host = extract(path, host_args, False, main)
    if isinstance(host, dict):
        return {"path": main, "error": host["error"], "findings": []}
    # The console's text is the MWCC branch (-D__MWERKS__: some host adaptations select on it, not on the byte
    # order, and would swap on a big-endian parse); a site that only exists in the host's branch is paired with the
    # plain big-endian parse instead.
    rets = []
    first = extract(path, ppc_args + ["-D__MWERKS__"], True, main)
    if not isinstance(first, dict):
        rets.append(first)
    if isinstance(first, dict) or any(k not in first.sites for k in host.sites):
        plain = extract(path, ppc_args, True, main)
        if isinstance(plain, dict):
            if not rets:
                return {"path": main, "error": "ppc: " + plain["error"], "findings": []}
        else:
            rets.append(plain)
    return {"path": main, "findings": compare(host, rets, main)}


per_file = _clang.job_cached(per_file)


def compare(host, rets, main):
    out = []
    for key, hs in sorted(host.sites.items()):
        rs = rv = None
        for ret in rets:
            rs = ret.sites.get(key)
            if rs is not None:
                break
        if rs is None:
            continue
        for ret in rets:        # the object's retail bytes come from the MWCC text whenever that text defines it
            rv = ret.layout_for(rs["var"])
            if rv is not None:
                break
        if rv is None:
            continue
        hv = host.vars.get(hs["var"])
        if hv is None or hv["name"] != rv["name"]:
            continue    # the two parses resolve this name to different objects (a host-only scaffold)
        hview, rview = hs["view"], rs["view"]
        if hview.get("unresolved") or rview.get("unresolved"):
            if hs["how"] == "cast" or True:
                out.append(finding(host, key[1], hs, hv, "MEDIUM", main, "view type %s is unresolved" % hview["name"], []))
            continue
        if hs["callee"] in LIBC:
            continue
        rmem = {m[0]: m for m in rview["members"]}
        diffs = []
        hl, rl = hv["layout"], rv["layout"]
        reps = 0
        while reps < 4096:
            h0 = hs["K"] + reps * hview["size"]
            r0 = rs["K"] + reps * rview["size"]
            if h0 >= hl.size or r0 >= rl.size or hview["size"] <= 0:
                break
            for (p, root, off, w, kind) in hview["members"]:
                rm = rmem.get(p)
                if rm is None or kind == "p" or rm[4] == "p":
                    continue
                ho, ro = h0 + off, r0 + rm[2]
                if (ho, w) in hl.spans and (ro, rm[3]) in rl.spans:
                    continue    # the view member is exactly an initialised leaf: any difference is a host adaptation of that leaf
                if ho < 0 or ro < 0 or ho + w > hl.size or ro + rm[3] > rl.size:
                    continue
                if not (all(hl.known[ho:ho + w]) and all(rl.known[ro:ro + rm[3]])):
                    continue
                hval = int.from_bytes(hl.buf[ho:ho + w], "little")
                rval = int.from_bytes(rl.buf[ro:ro + rm[3]], "big")
                if hval != rval:
                    diffs.append((p, root, w, rval, hval, reps))
            reps += 1
            if hview["size"] <= 0:
                break
        if not diffs:
            continue
        note = ""
        tail_only = False
        if (hview.get("scalar") and hview["size"] == 1 and rs["K"] >= 0 and "char" in hview["name"]
                and "unsigned" not in hview["name"]):
            # a `char *` walks a string up to its NUL (a `u8 *` byte list may hold zeros): bytes after the first retail NUL may never be read
            nul = rl.buf.find(b"\x00", rs["K"])
            if nul >= 0:
                kept = [d for d in diffs if d[5] <= nul - rs["K"]]
                tail_only = not kept
                diffs = kept or diffs
        roots = {d[1] for d in diffs}            # (name, declaration position)
        fn = hs["fn"]
        if hview.get("scalar"):
            rank = "HIGH" if hs["direct"] and hs["how"] not in ("copy", "memcpy") else "MEDIUM"
            if hs["how"] in ("copy", "memcpy") and hl.maxw == 1:
                rank, note = "LOW", "a byte table copied into an integer: the memory image is the same, only a numeric read differs"
        else:
            # padding-named members (at any depth of the path) are never read by name: they do not make a row
            real_roots = {d[1] for d in diffs if not any(c.split("[")[0].startswith(FILLER) for c in d[0].split("."))}
            in_fn = any(fn in host.uses.get(r[1], ()) for r in real_roots)
            anywhere = any(host.uses.get(r[1]) for r in real_roots)
            rank = "HIGH" if in_fn and real_roots else "MEDIUM" if anywhere and real_roots else "LOW"
            if hs["how"].startswith("arg") and not in_fn and hs["callee"] not in host.defs and real_roots:
                rank = "MEDIUM"
        if key[:3] in host.image_src and rank != "LOW":
            rank, note = "LOW", "whole words are copied to another word: the memory image is preserved"
        slot = hs.get("slot", "none")
        if isinstance(slot, tuple) and not host.uses.get(slot) and rank != "LOW":
            rank, note = "LOW", "an initialiser slot (a field no code reads by name): the consumer is not visible"
        if tail_only:
            rank, note = "LOW", "the bytes differ only after the first NUL (a string never reads them)"
        if not hs["exact"] and rank == "HIGH":
            rank = "MEDIUM"
        if rank == "HIGH" and fn in host.converts:
            rank = "MEDIUM"
            note = "the function also converts with FZGX_BE*/bswap"
        out.append(finding(host, key[1], hs, hv, rank, main, "", diffs, note))
    merged = {}
    for f in out:
        k = (f["fn"], f["var"], f["view"], f["rank"])
        if k in merged:
            merged[k]["lines"].append(f["line"])
        else:
            merged[k] = f
            f["lines"] = [f["line"]]
    return list(merged.values())


def finding(host, line, s, v, rank, main, note, diffs, extra=""):
    view = s["view"]
    shown = ["%s(%d): retail 0x%X host 0x%X%s" % (p, w * 8, r, h, "" if rep == 0 else " [+%d]" % rep)
             for p, root, w, r, h, rep in diffs[:4]]
    roots = sorted({d[1][0] for d in diffs})
    return dict(file=main, line=line, fn=s["fn"] or "", var=v["name"], scope=v["scope"], how=s["how"],
                K=s["K"], view=view.get("name", "?"), rank=rank, ndiff=len(diffs), members=roots[:6],
                msg=note or "%d member(s) read differently: %s%s%s" % (
                    len(diffs), "; ".join(shown), " ..." if len(diffs) > 4 else "", " (" + extra + ")" if extra else ""))


def main():
    port = Path(opt("--port") or os.environ.get("FZGX_PORT") or ROOT / ".fzgx/portable/port")
    rev = opt("--rev")
    valued = {"--only", "--jobs", "--json", "--md", "--rev", "--port"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    root = ROOT
    if rev:
        tmp = Path(tempfile.mkdtemp(prefix="localinit_rev_")).resolve()
        REV_TMP.append(tmp)
        subprocess.run("git archive %s include src | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=ROOT)
        root = tmp
    common = ["-std=gnu11", "-ffreestanding", "-nostdinc", "-fno-builtin", "-fsigned-char", "-D__SWITCH__",
              "-include", str(port / "src/compat/mwcc_intrinsics.h"), "-I", str(port / "src/compat"),
              "-I", str(root / "include"), "-I", str(ROOT / "build/GFZE01/include"),
              "-I", str(port / "build/probe/include"), "-DBUILD_VERSION=0",
              "-DVERSION_GFZE01", "-DNDEBUG=1", "-D__declspec(x)=", "-ferror-limit=0", "-w"]
    files = explicit or _clang.source_files(sys.argv, data=True)
    jobs = []
    for f in files:
        p = root / f
        if p.exists():
            inc = ["-I", str(p.parent)]
            jobs.append((str(p), f, ["--target=aarch64-none-elf"] + common + inc,
                         ["--target=powerpc-none-eabi"] + common + inc))
    njobs = int(opt("--jobs", os.cpu_count() or 1))
    if njobs <= 1 or len(jobs) <= 1:
        it, pool = map(per_file, jobs), None
    else:
        pool = multiprocessing.get_context("fork").Pool(njobs)
        it = pool.imap(per_file, jobs, chunksize=2)
    findings, errors = [], 0
    try:
        for n, r in enumerate(it, 1):
            if n % 250 == 0:
                print(f"{n}/{len(jobs)} files", file=sys.stderr)
            if r.get("error"):
                errors += 1
                print(f"parse error {r['path']}: {r['error']}", file=sys.stderr)
            findings.extend(r["findings"])
    finally:
        if pool is not None:
            pool.close()
            pool.join()
    if "--scaffold" not in sys.argv:       # per-function copies of an owner object (X-copy: copy_audit / twin_audit)
        findings = [f for f in findings if "fzgx_" not in f["var"] and "fzgx_" not in f["fn"]]
    order = {"HIGH": 0, "MEDIUM": 1, "LOW": 2}
    findings.sort(key=lambda f: (order[f["rank"]], f["file"], f["line"], f["var"]))
    shown = [f for f in findings if "--all" in sys.argv or f["rank"] != "LOW"]
    cnt = defaultdict(int)
    for f in findings:
        cnt[f["rank"]] += 1
    lines = ["# localinit_audit\n\n%d finding(s): %s; %d file(s) failed to parse\n" % (
        len(findings), ", ".join("%s %d" % (r, n) for r, n in sorted(cnt.items(), key=lambda x: order[x[0]])), errors)]
    for f in shown:
        lines.append("- [L-init %s] %s:%d %s %s (%s) K=0x%X via %s as %s%s: %s" % (
            f["rank"], f["file"], f["line"], f["fn"], f["var"], f["scope"], f["K"], f["how"], f["view"],
            " (+%d site(s))" % (len(f["lines"]) - 1) if len(f["lines"]) > 1 else "", f["msg"]))
    text = "\n".join(lines) + "\n"
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(findings, indent=1))
    if opt("--md"):
        Path(opt("--md")).write_text(text)
    print(text)


if __name__ == "__main__":
    main()
