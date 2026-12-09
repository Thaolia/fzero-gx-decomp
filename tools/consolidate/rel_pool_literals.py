#!/usr/bin/env python3
"""Turn the external reads of a REL TU's retail literal pool (`lbl_<m>_rodata_XXXX`) back into the literals the original wrote.

  rel_pool_literals.py rel/MODULE/TU.c [--file TEXT] [--out FILE | --apply] [--retire] [--strings | --strings-offsets] [--keep NAME,...]
                                       [--report] [--check] [--score]

A per-function unit cannot reproduce its TU's literal pool, so the lifted C reads the retail pool through the retail symbols:
`lbl_1_rodata_DD58` (a scalar), `lbl_1_rodata_7614[0]`, `p_lbl_1_rodata_78D0->unk_10` (a local pointer to the pool), `*(const f32 *)&
lbl_1_rodata_7600`, `pool[0xF8 / 4]`, `*(f32 *)((uptr)p + 0x18)`, `P32(fn_X_fzgx_pool_rodata_lbl_1_rodata_200_34)`. Once the TU is one
unit the code carries its own literals (`1.0f`, `0.5`) and MWCC pools them in first-use order, which is retail's layout: those reads
become literals, at every site (the first site decides where the pool entry lands, the others reuse it). Mechanically:

  1. libclang parses the TU with the 32-bit probe flags and `__MWERKS__` (the branch MWCC compiles; retail's layout);
  2. an expression that designates a `float`/`double` at a retail `.rodata` address is a READ. The address is evaluated through
     casts, `&`/`*`, member access (the real field offsets), constant subscripts, `ptr + k`, `(uptr)p + k`, and through local pointers
     whose every assignment is the same pool address (`p = &lbl_1_rodata_78D0;`, `const f32 *pool = &lbl_...;`). A scaffold object
     named after an address (`..._lbl_1_rodata_200_34` = 0x200 + 0x34) stands for that address; any other `fzgx_pool_*` object with
     a constant initialiser carries its own words;
  3. the value is the RETAIL bytes at that address (`f32` -> `0.5f`, `f64` -> `0.5`: the shortest text that round-trips; NaN/Inf stay);
  4. any other use of a pool address (a pointer passed on, a variable index, a structure or array copy) is an ESCAPE: the bytes it can
     reach are a real table or aggregate and no literal replaces a read that overlaps them. Integer reads of a constant address
     (colour words, counts) have no literal: they stay and are listed. `volatile` reads are devices: they stay. A name the NON-MWCC branch of an
     `#ifdef __MWERKS__` still uses (a pool pointer, an `extern`: the port compiles that branch; the result is parsed without
     `__MWERKS__` to find them) is pinned: kept, with its reads;
  5. each read is replaced by its literal (a read written in a `#define` body of the file is replaced where the macro is called, or in
     the body when it names no macro parameter); pointer aliases whose every use was a read are deleted with their declaration;
     `extern`/scaffold declarations of pool objects nothing refers to any more go; `--retire` also deletes the `.fzgxpool` primers and
     the `fzgx_pool_*` tables that only they referenced. `--strings` also turns pointers to NUL-terminated retail `.rodata` strings
     into string literals (and adds `#pragma readonly_strings on`).

`--report` lists the literals in retail address order; `--check` compiles the result as one unit and measures its `.rodata` against
retail's window (longest in-order matching: the entries that are out of order, the retail words that have no compiled literal and
why); `--score` scores every function before and after against the retail objects (tutrial). The bytes are the proof: the pool order
MWCC produces is the first-use order of the TU, so a function whose literals are reached in another order than retail's, one that now
keeps a literal in a register (retail loaded it each time) or one that now addresses the pool off a base register (retail
addressed it one literal at a time) needs its expression reordered by hand: that part is not mechanical, and `--score` shows it.
Run `rel_hoist_src.py --file OUT --check` next for the objects of the TU.
"""
import argparse
import ctypes
import os
import re
import struct
import sys
from decimal import Decimal
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools/portable"))

import clang.cindex as ci  # noqa: E402
import portflags  # noqa: E402
from fzgx.project import Project  # noqa: E402

CK, TK = ci.CursorKind, ci.TypeKind
PRIVATE = 0x80000000  # pseudo addresses of scaffold objects that carry their own words
POOL_NAME = re.compile(r"lbl_(\d+)_rodata_([0-9A-Fa-f]+)(?:_([0-9A-Fa-f]+))?$")
FLOATS = {TK.FLOAT: (4, ">f"), TK.DOUBLE: (8, ">d")}
EXPR = {CK.UNEXPOSED_EXPR, CK.PAREN_EXPR, CK.DECL_REF_EXPR, CK.MEMBER_REF_EXPR, CK.ARRAY_SUBSCRIPT_EXPR, CK.UNARY_OPERATOR,
        CK.BINARY_OPERATOR, CK.CSTYLE_CAST_EXPR, CK.INTEGER_LITERAL}
PASS = {CK.UNEXPOSED_EXPR, CK.PAREN_EXPR}
INTS = {TK.INT, TK.UINT, TK.LONG, TK.ULONG, TK.SHORT, TK.USHORT, TK.UCHAR, TK.SCHAR, TK.CHAR_S, TK.CHAR_U}
INT_OPS = {"Add": lambda x, y: x + y, "Sub": lambda x, y: x - y, "Mul": lambda x, y: x * y, "Shl": lambda x, y: x << y,
           "Shr": lambda x, y: x >> y, "And": lambda x, y: x & y, "Or": lambda x, y: x | y, "Div": lambda x, y: int(x / y) if y else None}


def front_args(mwerks=True):
    port = Path(os.environ.get("FZGX_PORT") or ROOT / ".fzgx/portable/port")
    if not port.exists():
        port = Path(os.environ.get("FZGX_PORT") or "/nonexistent")
    args = portflags.probe32(diag="errors") + ["-I", str(ROOT / "include"), "-I", str(ROOT / "build/GFZE01/include")]
    if (port / "build/probe/include").exists():
        args += ["-I", str(port / "build/probe/include")]
    # __MWERKS__: the branch MWCC compiles (`P64(s)` is a dereference there, a helper call in the portable branch); the few
    # parse errors it brings are the `asm` helpers of the headers
    return args + portflags.version_defines("GFZE01") + (["-D__MWERKS__=1"] if mwerks else []) + ["-ferror-limit=0", "-w"]


def float_text(raw, width):
    """Shortest C literal that round-trips the big-endian `raw` (4 bytes: `0.5f`, 8 bytes: `0.5`); None for NaN/Inf."""
    code = ">f" if width == 4 else ">d"
    if len(raw) != width:  # an aggregate image or a read past the section end is not a float literal
        return None
    (x,) = struct.unpack(code, raw)
    if x != x or x in (float("inf"), float("-inf")):
        return None
    if width == 4:
        for prec in range(1, 10):
            s = "%.*g" % (prec, x)
            if struct.pack(code, float(s)) == raw:
                break
    else:
        s = repr(x)
    if struct.pack(code, float(s)) != raw:
        return None
    if "e" in s or "E" in s:
        d = Decimal(s)
        if -6 <= d.adjusted() < 15:
            s = format(d, "f")  # `2e+01` -> `20`
    if not re.search(r"[.eE]", s):
        s += ".0"
    return s + ("f" if width == 4 else "")


_lib = ci.conf.lib
_spell = _lib.clang_getSpellingLocation
_spell.argtypes = [ci.SourceLocation, ctypes.POINTER(ctypes.c_void_p), ctypes.POINTER(ctypes.c_uint),
                   ctypes.POINTER(ctypes.c_uint), ctypes.POINTER(ctypes.c_uint)]
_spell.restype = None


def spelling_loc(loc):
    """(file handle, byte offset) where the tokens of `loc` were written: inside a macro argument that is the argument's own
    text (the cursor extents of libclang name the macro call)."""
    fl, ln, col, off = ctypes.c_void_p(), ctypes.c_uint(), ctypes.c_uint(), ctypes.c_uint()
    _spell(loc, ctypes.byref(fl), ctypes.byref(ln), ctypes.byref(col), ctypes.byref(off))
    return fl.value, off.value


class Value:
    """kind: 'int' (n), 'lv' (an lvalue at retail `addr` of C `type`), 'ptr' (a pointer to `addr`, pointee `type`)."""
    __slots__ = ("kind", "addr", "type", "n", "ext")

    def __init__(self, kind, addr=None, type=None, n=None, ext=None):
        self.kind, self.addr, self.type, self.n, self.ext = kind, addr, type, n, ext  # ext: what a pointer can reach


class Tool:
    def __init__(self, tu, text, keep=(), strings=False, pin=()):
        self.strings = strings
        self.pin = set(pin)  # names the portable (non-MWCC) branch still uses: their declarations and pointer aliases stay
        self.p = Project()
        self.tu = tu
        self.module = tu.split("/")[1]
        self.keep = set(keep)
        self.src = text.encode()
        self.syms = self.p.symbols(self.module)
        self.raw = self.p._raw_section(self.module, ".rodata") or b""
        self.base = self.p._section_base(self.module, ".rodata")
        d = self.p.build_dir / "gen" / "pool_literals"
        d.mkdir(parents=True, exist_ok=True)
        self.path = str(d / Path(tu).name)
        Path(self.path).write_bytes(self.src)
        self.tuc = ci.Index.create().parse(self.path, args=front_args() + ["-I", str(ROOT / "src" / Path(tu).parent)],
                                           options=ci.TranslationUnit.PARSE_DETAILED_PROCESSING_RECORD)
        self.main_file = None
        for c in self.tuc.cursor.get_children():
            if c.kind == CK.FUNCTION_DECL and c.is_definition() and c.location.file is not None and c.location.file.name == self.path:
                self.main_file = spelling_loc(c.extent.start)[0]
                break
        self.addr_of = {}
        self.private = {}      # pseudo base address -> (scaffold object name, bytes)
        self.kept_sinks = []   # primers that stay: they hold an aggregate initialiser
        self.alias = {}        # local VAR_DECL key -> Value (ptr)
        self.alias_defs = {}   # key -> [("decl"|"assign", cursor, parent)]
        self.alias_names = {}  # key -> the variable's name
        self.refs = {}         # object name | ("alias", key) -> [(start, end)] of every reference inside a function body / initialiser
        self.reads = []
        self.escapes = []      # (lo, hi, line) retail ranges that are real objects

    # -- helpers -----------------------------------------------------------------------------------------------------
    def directive_regions(self):
        """Byte ranges of the preprocessor lines of the file (`#define` bodies with their continuations)."""
        out, pos = [], 0
        for m in re.finditer(rb"^[ \t]*#(?:[^\n\\]|\\\n|\\.)*", self.src, re.M):
            out.append((m.start(), m.end()))
        return out

    def in_directive(self, off):
        if not hasattr(self, "_dir"):
            self._dir = self.directive_regions()
        return any(a <= off < b for a, b in self._dir)

    def macros(self):
        """{name: (body start, body end)} of the ACTIVE `#define`s of the file (the preprocessing record: an `#ifdef`ed pair counts once)."""
        if not hasattr(self, "_macros"):
            self._macros = {}
            for c in self.tuc.cursor.get_children():
                if c.kind != CK.MACRO_DEFINITION or c.location.file is None or c.location.file.name != self.path:
                    continue
                toks = list(c.get_tokens())
                if not toks:
                    continue
                name = toks[0]
                i, params = 1, []
                if i < len(toks) and toks[i].spelling == "(" and toks[i].extent.start.offset == name.extent.end.offset:
                    while i < len(toks) and toks[i].spelling != ")":
                        if toks[i].kind == ci.TokenKind.IDENTIFIER:
                            params.append(toks[i].spelling)
                        i += 1
                    i += 1
                body = toks[i:]
                if body:
                    self._macros[name.spelling] = (body[0].extent.start.offset, body[-1].extent.end.offset, params)
        return self._macros

    def macro_at(self, off):
        """(name, params) of the `#define` whose body holds byte `off`, or None."""
        for name, (bs, be, params) in self.macros().items():
            if bs <= off < be:
                return name, params
        return None

    def edit_ok(self, start, end):
        """A span inside a `#define` body may be edited only when it names none of that macro's parameters."""
        m = self.macro_at(start) if self.in_directive(start) else None
        if m is None:
            return not self.in_directive(start)
        text = self.src[start:end].decode(errors="replace")
        return not any(re.search(rf"\b{re.escape(p)}\b", text) for p in m[1])

    def call_site(self, c, a, b):
        """The text `NAME(...)` / `NAME` of the file's own macro whose WHOLE body is the node `c` (spelled in the body at a..b): the
        place the expression is written. None when the node is only a part of the body or the call cannot be located."""
        for name, (bs, be, _params) in self.macros().items():
            if not (bs <= a < be):
                continue
            body = self.src[bs:be].strip()
            bs = bs + (len(self.src[bs:be]) - len(self.src[bs:be].lstrip()))
            # the end of a macro-body node is reported at the end of the expansion, so only its start is reliable: the node is the whole
            # body when it starts there and the body is one parenthesised group (or the node's text is the body)
            def one_group(t):
                depth = 0
                for i, ch in enumerate(t):
                    depth += (ch == 0x28) - (ch == 0x29)
                    if depth == 0 and i < len(t) - 1:
                        return False
                return t.startswith(b"(") and depth == 0
            def postfix_chain(t):
                # `(p)->m`, `(p)->m[3]`, `(*(T *)(p)).m`: one parenthesised group, then only member / subscript suffixes. The pool-view macros
                # (`TOOLKIT_B_POOL768(p, m)`) are written so; the node that starts at the body's start and is a float read is the whole body.
                depth, i = 0, 0
                while i < len(t):
                    depth += (t[i] == 0x28) - (t[i] == 0x29)
                    i += 1
                    if depth == 0:
                        break
                return depth == 0 and i > 1 and re.fullmatch(rb"(?:\s*(?:->|\.)\s*\w+|\s*\[[^\]]*\])+", t[i:]) is not None
            if not (a == bs and (one_group(body) or postfix_chain(body) or (b <= be and self.src[a:b].strip() == body))):
                return None
            # a descendant written at the call site (a macro argument) locates the call
            inner = [d for d in c.walk_preorder() if d.kind == CK.DECL_REF_EXPR]
            for d in inner:
                da = spelling_loc(d.extent.start)
                if da[0] != self.main_file or (bs <= da[1] < be):
                    continue  # written inside the macro itself: a parameter use, not the call's argument
                depth, i = 0, da[1]
                while i > 0:
                    i -= 1
                    ch = self.src[i]
                    if ch == 0x29:
                        depth += 1
                    elif ch == 0x28:
                        if depth == 0:
                            m = re.search(rb"(\w+)[ \t]*\Z", self.src[max(0, i - 80):i])
                            if m and m.group(1).decode() == name:
                                j, dep = i, 0
                                while j < len(self.src):
                                    dep += (self.src[j] == 0x28) - (self.src[j] == 0x29)
                                    j += 1
                                    if dep == 0:
                                        return i - len(m.group(1)), j
                            break
                        depth -= 1
            ea, eb = c.extent.start.offset, c.extent.end.offset  # an object-like macro: the call is the macro name itself
            f = c.extent.start.file
            if f is not None and f.name == self.path and re.fullmatch(rb"\s*" + re.escape(name.encode()) + rb"\s*", self.src[ea:eb]):
                return ea, eb
            return None
        return None

    def span(self, c):
        """(start, end) of the text of `c` in the main file where it is written: a macro argument is its own text; a node that is the
        whole body of one of the file's macros is the call `NAME(...)`; None otherwise (the node is a part of a macro body)."""
        a, b = spelling_loc(c.extent.start), spelling_loc(c.extent.end)
        r = None
        if a[0] == self.main_file and self.in_directive(a[1]):
            r = self.call_site(c, a[1], b[1] if b[0] == self.main_file else a[1])
            if r is None and b[0] == self.main_file and b[1] > a[1] and self.macro_at(a[1]) == self.macro_at(b[1] - 1):
                r = a[1], b[1]  # an expression written inside a macro body that names no parameter
        elif a[0] == self.main_file and b[0] == self.main_file and b[1] > a[1]:
            r = a[1], b[1]
        return r if r is not None and self.edit_ok(*r) else None

    def line(self, off):
        return self.src.count(b"\n", 0, off) + 1

    def key(self, decl):
        loc = decl.location
        return (loc.file.name if loc.file else "", loc.offset)

    def is_local(self, ref):
        return ref is not None and ref.kind in (CK.VAR_DECL, CK.PARM_DECL) and ref.semantic_parent is not None \
            and ref.semantic_parent.kind == CK.FUNCTION_DECL

    def is_global(self, ref):
        return ref is not None and ref.kind in (CK.VAR_DECL, CK.PARM_DECL) and ref.semantic_parent is not None \
            and ref.semantic_parent.kind == CK.TRANSLATION_UNIT

    def object_addr(self, name):
        """Address of the pool object `name`: its retail .rodata address (a retail symbol, or a scaffold copy named after its address),
        or a private pseudo address (>= PRIVATE) for a scaffold object (`fzgx_pool_*`) whose constant initialiser holds the words.
        None for any other object."""
        if name in self.addr_of:
            return self.addr_of[name]
        a = None
        m = POOL_NAME.search(name)
        if m:
            sym = self.syms.get(name)
            if sym is not None and sym.section == ".rodata":
                a = sym.addr
            elif name == m.group(0) or "fzgx_pool" in name:
                a = int(m.group(2), 16) + (int(m.group(3), 16) if m.group(3) else 0)
        elif "fzgx_pool" in name:
            d = self.global_decls().get(name)
            data = self.init_bytes(d) if d is not None else None
            if data:
                a = PRIVATE + len(self.private) * 0x10000
                self.private[a] = (name, data)
        self.addr_of[name] = a
        return a

    def global_decls(self):
        if not hasattr(self, "_gd"):
            self._gd = {c.spelling: c for c in self.tuc.cursor.get_children()
                        if c.kind == CK.VAR_DECL and c.location.file is not None and c.location.file.name == self.path and c.is_definition()}
        return self._gd

    def const_value(self, c):
        """The number an initialiser expression denotes (literals, unary minus, casts, parentheses), or None."""
        k = c.kind
        if k in PASS or k == CK.CSTYLE_CAST_EXPR:
            ch = [x for x in c.get_children() if x.kind not in (CK.TYPE_REF,)]
            return self.const_value(ch[0]) if len(ch) == 1 else None
        if k in (CK.INTEGER_LITERAL, CK.FLOATING_LITERAL):
            t = "".join(x.spelling for x in c.get_tokens())
            m = re.match(r"(0[xX][0-9a-fA-F]+|[0-9.]+(?:[eE][-+]?\d+)?)[uUlLfF]*$", t)
            if not m:
                return None
            try:
                return int(m.group(1), 0) if k == CK.INTEGER_LITERAL else float(m.group(1))
            except ValueError:
                return None
        if k == CK.UNARY_OPERATOR:
            ch = list(c.get_children())
            v = self.const_value(ch[0]) if len(ch) == 1 else None
            a, b = self.span(c), self.span(ch[0]) if ch else None
            if v is not None and a and b and self.src[a[0]:b[0]].strip() == b"-":
                return -v
        return None

    def init_bytes(self, d):
        """Big-endian bytes of a constant-initialised array/scalar of numbers (the words of a scaffold pool object), or None."""
        t = d.type.get_canonical()
        et = t.element_type.get_canonical() if t.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY) else t
        code = {TK.FLOAT: ">f", TK.DOUBLE: ">d"}.get(et.kind)
        if code is None and et.kind in INTS and et.get_size() in (1, 2, 4, 8):
            code = {1: ">B", 2: ">H", 4: ">I", 8: ">Q"}[et.get_size()]
        init = [x for x in d.get_children() if x.kind in EXPR or x.kind in (CK.INIT_LIST_EXPR, CK.FLOATING_LITERAL)]
        if code is None or not init:
            return None
        flat = []

        def walk(x):
            if x.kind == CK.INIT_LIST_EXPR:
                for y in x.get_children():
                    walk(y)
            else:
                flat.append(self.const_value(x))
        walk(init[-1])
        if not flat or any(v is None for v in flat):
            return None
        try:
            out = b"".join(struct.pack(code, (float(v) if code in (">f", ">d") else int(v) & ((1 << (8 * struct.calcsize(code))) - 1))) for v in flat)
        except (struct.error, OverflowError):
            return None
        total = t.get_size() if t.kind != TK.INCOMPLETEARRAY else len(out)
        return out + b"\0" * max(0, total - len(out))

    def bytes_at(self, addr, width):
        if addr >= PRIVATE:
            base = addr - addr % 0x10000
            name, data = self.private[base]
            lo = addr - base
            return data[lo:lo + width] if lo + width <= len(data) else None
        lo = addr - self.base
        return self.raw[lo:lo + width] if 0 <= lo and lo + width <= len(self.raw) else None

    @staticmethod
    def size(t):
        s = t.get_canonical().get_size()
        return s if s and s > 0 else 1  # `void *` arithmetic is byte-sized (GNU)

    @staticmethod
    def decay(v):
        if v is not None and v.kind == "lv" and v.type.get_canonical().kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            sz = max(v.type.get_canonical().get_size(), 1)
            return Value("ptr", v.addr, v.type.get_canonical().element_type, ext=(v.addr, v.addr + sz))
        return v

    def unary_op(self, c, child):
        """'&', '*' or '' (any other prefix/postfix operator), told from the types: `*` yields the pointee of its operand, `&` a pointer to
        it. (The operator text cannot be read from the file: a macro body may hold it.)"""
        nt, ct = c.type.get_canonical(), child.type.get_canonical()
        if ct.kind in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            elem = ct.get_pointee() if ct.kind == TK.POINTER else ct.element_type
            if nt.kind != TK.POINTER or nt.get_pointee().get_canonical().spelling != elem.get_canonical().spelling or nt.spelling == ct.spelling:
                if nt.spelling == elem.get_canonical().spelling or nt.get_size() == elem.get_size() and nt.kind == elem.get_canonical().kind:
                    return "*"
                if nt.spelling == ct.spelling:
                    return ""
        if nt.kind == TK.POINTER and nt.get_pointee().get_canonical().spelling == ct.spelling:
            return "&"
        return ""

    # -- evaluation ----------------------------------------------------------------------------------------------------
    def ev(self, c, depth=0):
        """Value of an address/integer expression, or None."""
        k = c.kind
        if depth > 40:
            return None
        if k in PASS:
            ch = list(c.get_children())
            return self.ev(ch[0], depth + 1) if len(ch) == 1 else None
        if k == CK.INTEGER_LITERAL:
            t = "".join(x.spelling for x in c.get_tokens())
            m = re.match(r"(0[xX][0-9a-fA-F]+|\d+)[uUlL]*$", t)
            return Value("int", n=int(m.group(1), 0)) if m else None
        if k == CK.DECL_REF_EXPR:
            ref = c.referenced
            if ref is None:
                return None
            if ref.kind == CK.ENUM_CONSTANT_DECL:
                return Value("int", n=ref.enum_value)
            if self.is_global(ref):
                a = self.object_addr(ref.spelling)
                return Value("lv", a, ref.type) if a is not None else None
            if self.is_local(ref):
                return self.alias.get(self.key(ref))
            return None
        if k == CK.MEMBER_REF_EXPR:
            ch = list(c.get_children())
            f = c.referenced
            if len(ch) != 1 or f is None or f.kind != CK.FIELD_DECL or f.is_bitfield():
                return None
            b = self.ev(ch[0], depth + 1)
            if b is not None and b.kind == "ptr":
                b = Value("lv", b.addr, b.type)
            off = f.get_field_offsetof()
            if b is None or b.kind != "lv" or off < 0 or off % 8:
                return None
            return Value("lv", b.addr + off // 8, c.type)
        if k == CK.ARRAY_SUBSCRIPT_EXPR:
            ch = list(c.get_children())
            if len(ch) != 2:
                return None
            b, i = self.decay(self.ev(ch[0], depth + 1)), self.ev(ch[1], depth + 1)
            if b is None or i is None or b.kind != "ptr" or i.kind != "int":
                return None
            return Value("lv", b.addr + i.n * self.size(b.type), b.type)
        if k == CK.CSTYLE_CAST_EXPR:
            ch = [x for x in c.get_children() if x.kind not in (CK.TYPE_REF, CK.NAMESPACE_REF)]
            if len(ch) != 1:
                return None
            v = self.decay(self.ev(ch[0], depth + 1))
            t = c.type.get_canonical()
            if v is None:
                return None
            if v.kind in ("ptr", "pint") and t.kind == TK.POINTER:
                return Value("ptr", v.addr, t.get_pointee(), ext=v.ext)
            if v.kind == "ptr" and t.kind in INTS and t.get_size() == 4:
                return Value("pint", v.addr, v.type, ext=v.ext)  # an address kept in an integer (`(uptr)p + 0x18`)
            if v.kind in ("int", "pint") and t.kind in INTS:
                return v
            return None
        if k == CK.UNARY_OPERATOR:
            ch = list(c.get_children())
            if len(ch) != 1:
                return None
            op = self.unary_op(c, ch[0])
            v = self.ev(ch[0], depth + 1)
            if v is None:
                return None
            if op == "&" and v.kind == "lv":
                return Value("ptr", v.addr, v.type, ext=(v.addr, v.addr + max(v.type.get_canonical().get_size(), 1)))
            if op == "*":
                v = self.decay(v)
                return Value("lv", v.addr, v.type) if v.kind == "ptr" else None
            if op == "-" and v.kind == "int":
                return Value("int", n=-v.n)
            return None
        if k == CK.BINARY_OPERATOR:
            ch = list(c.get_children())
            if len(ch) != 2:
                return None
            op = c.binary_operator.name
            a, b = self.decay(self.ev(ch[0], depth + 1)), self.decay(self.ev(ch[1], depth + 1))
            if a is None or b is None:
                return None
            if a.kind == "int" and b.kind == "int":
                f = INT_OPS.get(op)
                n = f(a.n, b.n) if f else None
                return Value("int", n=n) if n is not None else None
            if op in ("Add", "Sub") and a.kind == "pint" and b.kind == "int":
                return Value("pint", a.addr + (b.n if op == "Add" else -b.n), a.type, ext=a.ext)
            if op == "Add" and a.kind == "int" and b.kind == "pint":
                return Value("pint", b.addr + a.n, b.type, ext=b.ext)
            if op == "Add" and a.kind == "ptr" and b.kind == "int":
                return Value("ptr", a.addr + b.n * self.size(a.type), a.type, ext=a.ext)
            if op == "Add" and a.kind == "int" and b.kind == "ptr":
                return Value("ptr", b.addr + a.n * self.size(b.type), b.type, ext=b.ext)
            if op == "Sub" and a.kind == "ptr" and b.kind == "int":
                return Value("ptr", a.addr - b.n * self.size(a.type), a.type, ext=a.ext)
            return None
        return None

    # -- passes ------------------------------------------------------------------------------------------------------
    def functions(self):
        for c in self.tuc.cursor.get_children():
            if c.kind == CK.FUNCTION_DECL and c.is_definition() and c.location.file is not None and c.location.file.name == self.path:
                yield c

    def collect_aliases(self, fn):
        """Local pointer variables whose every assignment is the same pool address (a fixpoint: aliases of aliases)."""
        cand, bad = {}, set()

        def target(n):
            while n is not None and n.kind in PASS:
                ch = list(n.get_children())
                n = ch[0] if ch else None
            if n is not None and n.kind == CK.DECL_REF_EXPR and self.is_local(n.referenced):
                return self.key(n.referenced)
            return None

        def walk(c, parent):
            if c.kind == CK.VAR_DECL and self.is_local(c) and c.type.get_canonical().kind == TK.POINTER:
                init = [x for x in c.get_children() if x.kind in EXPR]
                if init:
                    cand.setdefault(self.key(c), []).append(init[-1])
                    self.alias_defs.setdefault(self.key(c), []).append(("decl", c, parent))
                else:
                    self.alias_defs.setdefault(self.key(c), []).append(("declonly", c, parent))
            elif c.kind == CK.BINARY_OPERATOR and c.binary_operator.name == "Assign":
                ch = list(c.get_children())
                k = target(ch[0])
                if k is not None:
                    cand.setdefault(k, []).append(ch[1])
                    self.alias_defs.setdefault(k, []).append(("assign", c, parent))
            elif c.kind == CK.COMPOUND_ASSIGNMENT_OPERATOR:
                k = target(list(c.get_children())[0])
                if k is not None:
                    bad.add(k)
            elif c.kind == CK.UNARY_OPERATOR:
                ch = list(c.get_children())
                k = target(ch[0]) if ch else None
                if k is not None and self.unary_op(c, ch[0]) != "*":
                    bad.add(k)  # &p, p++, --p: the pointer moves or escapes
            for ch in c.get_children():
                walk(ch, c)

        walk(fn, None)
        for _ in range(4):
            for k, vals in cand.items():
                if k in self.alias or k in bad:
                    continue
                evs = [self.decay(self.ev(v)) for v in vals]
                if evs and all(e is not None and e.kind == "ptr" for e in evs) and len({e.addr for e in evs}) == 1:
                    self.alias[k] = evs[0]
        for k in list(self.alias_defs):
            if k not in self.alias:
                del self.alias_defs[k]
            else:
                for _kind, node, _parent in self.alias_defs[k]:
                    nm = node.spelling if node.kind == CK.VAR_DECL else None
                    if nm:
                        self.alias_names[k] = nm
                if k not in self.alias_names:
                    for _kind, node, _parent in self.alias_defs[k]:
                        lhs = list(node.get_children())[0] if node.kind == CK.BINARY_OPERATOR else None
                        while lhs is not None and lhs.kind in PASS:
                            lhs = list(lhs.get_children())[0]
                        if lhs is not None and lhs.kind == CK.DECL_REF_EXPR:
                            self.alias_names[k] = lhs.spelling

    def note_ref(self, d, cover=None):
        """Record one DECL_REF_EXPR `d` to a pool object or alias. `cover`: the span of the read it belongs to (a reference written in a
        macro body has no span of its own). A reference with no place in the file is recorded where no read can cover it."""
        ref = d.referenced
        sp = cover or self.span(d) or (-1, -1)
        if self.is_global(ref) and self.object_addr(ref.spelling) is not None:
            self.refs.setdefault(ref.spelling, []).append(sp)
        elif self.is_local(ref) and self.key(ref) in self.alias:
            self.refs.setdefault(("alias", self.key(ref)), []).append(sp)

    def extent(self, v):
        """[lo, hi) a pointer value can reach: the object or array it was formed from (`ext`), else its pointee, else (void/char,
        nothing known) the whole retail symbol that holds the address."""
        if v.ext is not None:
            return v.ext
        t = v.type.get_canonical() if v.type is not None else None
        size = t.get_size() if t is not None else 0
        if t is not None and size > 1:
            return v.addr, v.addr + size
        sym = next((x for x in self.syms.values() if x.section == ".rodata" and x.addr <= v.addr < x.addr + max(x.size, 1)), None)
        return (sym.addr, sym.end) if sym is not None and sym.size else (v.addr, v.addr + max(size, 1))

    def alias_def_node(self, c):
        """True for the statement/declaration that defines a pool alias (its right-hand side is not a use)."""
        if c.kind == CK.VAR_DECL and self.is_local(c) and self.key(c) in self.alias:
            return True
        if c.kind == CK.BINARY_OPERATOR and c.binary_operator.name == "Assign":
            n = list(c.get_children())[0]
            while n.kind in PASS:
                n = list(n.get_children())[0]
            return n.kind == CK.DECL_REF_EXPR and self.is_local(n.referenced) and self.key(n.referenced) in self.alias
        return False

    def scan(self, c, fn):
        """Top-down over a function body. At the first (maximal) node that denotes a pool address: a float read (a literal later),
        an integer read of a constant address (kept), or anything else (an address passed on, a structure copy, a table
        indexed by a variable), which makes its extent an escape range no literal may overlap."""
        k = c.kind
        if self.alias_def_node(c):
            return
        if k in EXPR:
            v = self.ev(c)
            if self.strings and v is not None and (v.kind in ("ptr", "pint") or v.kind == "lv" and v.type.get_canonical().kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY)) \
                    and self.add_string(c, v, fn):
                return
            if v is not None and v.kind == "lv":
                tk = v.type.get_canonical().kind
                if tk in FLOATS:
                    self.add_read(c, v, fn, "float")
                elif tk in INTS or tk in (TK.ENUM, TK.POINTER):
                    self.add_read(c, v, fn, "int")
                else:
                    sz = v.type.get_canonical().get_size()
                    self.escapes.append((v.addr, v.addr + max(sz, 1), c.location.line))
                    self.note_inner_refs(c)
                return
            if v is not None and v.kind in ("ptr", "pint"):
                lo, hi = self.extent(v)
                self.escapes.append((lo, hi, c.location.line))
                self.note_inner_refs(c)
                return
        if k == CK.DECL_REF_EXPR:
            self.note_ref(c)
            return
        for ch in c.get_children():
            self.scan(ch, fn)

    def note_inner_refs(self, c):
        for d in [c] + list(c.walk_preorder()):
            if d.kind == CK.DECL_REF_EXPR:
                self.note_ref(d)

    def string_at(self, addr):
        """The C string literal text of the NUL-terminated printable string at retail `addr`, or None."""
        lo = addr - self.base
        if addr >= PRIVATE or not 0 <= lo < len(self.raw):
            return None
        end = self.raw.find(b"\0", lo)
        if end <= lo or end - lo > 400:
            return None
        body = self.raw[lo:end]
        if any(b < 0x20 and b not in (9, 10, 13) or b >= 0x7F for b in body):
            return None
        esc = {9: "\\t", 10: "\\n", 13: "\\r", 34: '\\"', 92: "\\\\"}
        return '"' + "".join(esc.get(b, chr(b)) for b in body) + '"'

    def add_string(self, c, v, fn):
        """A pointer (or char array) value at a retail address whose bytes are a string: `lbl_12_rodata_1338`, `(char *)&lbl + 0x2C`."""
        t = v.type.get_canonical() if v.type is not None else None
        el = t.element_type.get_canonical() if t is not None and t.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY) else t
        ct = c.type.get_canonical()
        if v.kind == "pint":  # an address held as an integer (`(uptr)(u8 *)"text"`): the bytes decide
            if ct.kind not in INTS or ct.get_size() != 4:
                return False
        elif el is None or el.kind not in (TK.CHAR_S, TK.CHAR_U, TK.SCHAR, TK.UCHAR) or ct.kind not in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            return False
        lit = self.string_at(v.addr)
        if lit is None:
            return False
        # `base + 0x34`: whether the original addressed the string off an object's base (sfx_lib.c: one 0xA0-byte object holds the
        # three messages and retail adds the offsets: a literal would be pooled as a string of its own) or wrote the literal
        # (mwsfdsl.c: `lbl_12_rodata_1480 + 0xc0` is a literal of the TU's string pool) is not in the data: the retail code decides.
        # --strings leaves those alone, --strings-offsets (strings == 2) converts them.
        if self.strings != 2:
            for d in c.walk_preorder():
                if d.kind == CK.BINARY_OPERATOR and d.binary_operator.name in ("Add", "Sub"):
                    x = self.ev(d)
                    if x is not None and x.kind in ("ptr", "pint"):
                        return False
        pointee = None if ct.kind in INTS else ct.get_pointee().get_canonical() if ct.kind == TK.POINTER else ct.element_type.get_canonical()
        if pointee is None or pointee.kind not in (TK.CHAR_S, TK.CHAR_U, TK.SCHAR):
            lit = f"({c.type.spelling}){lit}"  # `(u8 *)` / `(uptr)` views of the same bytes keep their type
        self.add_read(c, Value("lv", v.addr, v.type), fn, "str", lit)
        return True

    def add_read(self, c, v, fn, kind, literal=None):
        while c.kind in PASS and self.span(c) is None and len(list(c.get_children())) == 1:
            c = list(c.get_children())[0]  # an implicit cast written by a macro: the operand is the text in the file
        t = v.type.get_canonical()
        width = FLOATS[t.kind][0] if kind == "float" else max(t.get_size(), 1) if kind == "int" else 1
        raw = self.bytes_at(v.addr, width)
        sp = self.span(c)
        text = float_text(raw, width) if raw and kind == "float" else literal
        names = set()
        for d in [c] + list(c.walk_preorder()):
            if d.kind == CK.DECL_REF_EXPR:
                self.note_ref(d, sp)
                ref = d.referenced
                if self.is_global(ref) and self.object_addr(ref.spelling) is not None:
                    names.add(ref.spelling)
                elif self.is_local(ref) and self.key(ref) in self.alias:
                    names.add(("alias", self.key(ref)))
        self.reads.append(dict(kind=kind, span=sp, addr=v.addr, width=width, raw=raw, text=text, fn=fn.spelling, objs=names, volatile=v.type.is_volatile_qualified(),
                               line=self.line(sp[0]) if sp else 0))

    def sink_regions(self):
        """Byte ranges of the `.fzgxpool` pragma regions (the primers MWCC places in a section the link ignores)."""
        out, pos = [], 0
        for m in re.finditer(rb'#pragma section (?:code_type|RX) "\.fzgxpool"', self.src):
            e = re.compile(rb'#pragma section code_type "\.text"').search(self.src, m.end())
            out.append((m.start(), e.end() if e else len(self.src)))
        return out

    def is_sink(self, fn):
        """A primer/sink function: written in the `.fzgxpool` section, never part of the game's code."""
        sp = self.span(fn)
        if sp is None:
            return False
        if not hasattr(self, "_sinks"):
            self._sinks = self.sink_regions()
        return any(a <= sp[0] < b for a, b in self._sinks) or b'".fzgxpool"' in self.src[max(0, sp[0] - 60):sp[0]]

    def run(self):
        fns = [f for f in self.functions() if not self.is_sink(f)]
        for fn in fns:
            self.collect_aliases(fn)
        for fn in fns:
            for ch in fn.get_children():
                if ch.kind == CK.COMPOUND_STMT:
                    self.scan(ch, fn)
        for c in self.tuc.cursor.get_children():  # file-scope initialisers that name a pool object keep it
            if c.kind == CK.VAR_DECL and c.location.file is not None and c.location.file.name == self.path \
                    and self.object_addr(c.spelling) is None and "fzgx_pool" not in c.spelling:
                for ch in c.get_children():
                    if ch.kind in EXPR or ch.kind == CK.INIT_LIST_EXPR:
                        self.scan(ch, c)
        return self.decide()

    # -- decisions ---------------------------------------------------------------------------------------------------
    def removable_alias_stmt(self, k):
        """[(start, end)] text of the statements that define alias `k`, or None when one of them cannot be cut out whole."""
        out = []
        for kind, c, parent in self.alias_defs.get(k, []):
            if kind in ("decl", "declonly"):
                if parent is None or parent.kind != CK.DECL_STMT or len([x for x in parent.get_children() if x.kind == CK.VAR_DECL]) != 1:
                    return None
                sp = self.span(parent)
            else:
                if parent is None or parent.kind != CK.COMPOUND_STMT:
                    return None
                sp = self.span(c)
                if sp is None:
                    return None
                m = re.match(rb"\s*;", self.src[sp[1]:sp[1] + 40])
                if not m:
                    return None
                sp = (sp[0], sp[1] + m.end())
            if sp is None:
                return None
            out.append(sp)
        return out

    def decide(self):
        """Which float reads become literals: those whose bytes do not overlap an escape range (a real table or aggregate). Which
        pointer aliases are deleted: those whose every use is a converted read."""
        keep_addr = {self.object_addr(n) for n in self.keep}
        self.ok, self.int_reads, self.skipped = [], [], []
        for r in self.reads:
            if r["kind"] == "int":
                self.int_reads.append(r)
                continue
            why = None
            if r["volatile"]:
                why = "volatile read (a device: the load order is the point)"
            elif not r["span"]:
                why = "macro-expanded site"
            elif not r["text"]:
                why = "retail bytes are NaN/Inf, -0.0 or outside .rodata"
            else:
                for lo, hi, line in self.escapes:
                    if r["addr"] < hi and r["addr"] + r["width"] > lo:
                        why = f"inside the real object {lo:#x}..{hi:#x} (line {line})"
                        break
                if why is None and (r["addr"] in keep_addr or r["objs"] & self.keep):
                    why = "--keep"
                if why is None and any(isinstance(n, tuple) and self.alias_names.get(n[1]) in self.pin for n in r["objs"]):
                    why = "through a pointer the port's `#else` branch still uses"
                if why is None and any(isinstance(n, str) and n in self.pin for n in r["objs"]):
                    why = "an object the port's `#else` branch still names"
            if why:
                self.skipped.append((r, why))
            else:
                self.ok.append(r)

        def inside(sp, rs):
            return any(r["span"][0] <= sp[0] and sp[1] <= r["span"][1] for r in rs)

        self.gone_aliases = []
        for k in self.alias:
            defs = self.removable_alias_stmt(k)
            if defs is None or self.alias_names.get(k) in self.pin:
                continue
            uses = [sp for sp in self.refs.get(("alias", k), []) if not any(d[0] <= sp[0] and sp[1] <= d[1] for d in defs)]
            if all(inside(sp, self.ok) for sp in uses):
                self.gone_aliases.append(k)
        return self

    def conflicts(self):
        """Addresses read with two widths (f32 and f64): one pool address cannot be both literals."""
        w = {}
        for r in self.ok:
            w.setdefault(r["addr"], set()).add(r["width"])
        return {a: sorted(v) for a, v in w.items() if len(v) > 1}

    # -- edits -------------------------------------------------------------------------------------------------------
    def edits(self):
        ed = []
        for r in self.ok:
            s, e = r["span"]
            text = r["text"]
            if text.startswith("-") and self.src[:s].rstrip()[-1:] in (b"-", b"+"):
                text = " " + text
            ed.append((s, e, text))
        for k in self.gone_aliases:
            for s, e in self.removable_alias_stmt(k):
                ed.append((s, e, None))
        return ed

    def apply(self, extra=()):
        ed = sorted(self.edits() + list(extra), key=lambda x: (x[0], x[1]))
        out, pos = [], 0
        for s, e, t in ed:
            if s < pos:
                raise ValueError(f"overlapping edits at {s}")
            out.append(self.src[pos:s])
            if t is None:  # a whole statement: take its line when nothing else is on it
                ls = self.src.rfind(b"\n", 0, s) + 1
                le = self.src.find(b"\n", e)
                le = len(self.src) if le < 0 else le + 1
                if not self.src[ls:s].strip() and not self.src[e:le].strip():
                    out.pop()
                    out.append(self.src[pos:ls]) if ls >= pos else None
                    pos = le
                    continue
            else:
                out.append(t.encode())
            pos = e
        out.append(self.src[pos:])
        return b"".join(out).decode()

    # -- scaffolding -------------------------------------------------------------------------------------------------
    def retire_sinks(self):
        """Edits that delete the primer/sink functions (and the comment right above them); layout primers of .bss/.data stay."""
        ed = []
        for fn in self.functions():
            if not self.is_sink(fn):
                continue
            # an aggregate initialiser inside the sink (`CasColor c = {0xFF, ...}; w = *(u32 *)&c;`) is the ONLY thing that places that
            # object in the pool: no converted literal regenerates it, so the sink stays (and the report lists the hole)
            if any(d.kind == CK.INIT_LIST_EXPR for d in fn.walk_preorder()):
                self.kept_sinks.append(fn.spelling)
                continue
            if re.search(r"(?:bss|data)_layout", fn.spelling):
                # a layout primer of .bss/.data objects stays; one that only names the pool's own scaffold objects goes with them
                names = {d.referenced.spelling for d in fn.walk_preorder() if d.kind == CK.DECL_REF_EXPR and d.referenced is not None
                         and self.is_global(d.referenced)}
                if not names or any(self.object_addr(n) is None for n in names):
                    continue
            sp = self.span(fn)
            if sp is None:
                continue
            s = sp[0]
            # `__declspec(section ".fzgxpool") static` and `static` belong to the definition
            ls = self.src.rfind(b"\n", 0, s) + 1
            pre = self.src[ls:s]
            if re.fullmatch(rb'(?:__declspec\(section "\.fzgxpool"\)\s*)?(?:static\s+)?(?:inline\s+)?', pre.strip() + b" " if pre.strip() else b""):
                s = ls
            e = sp[1]
            m = re.match(rb"[ \t]*(?:/\*.*?\*/)?[ \t]*(?:\n|$)", self.src[e:e + 400], re.S)
            e += m.end() if m else 0
            # the comment block just above
            while True:
                m = re.search(rb"^[ \t]*(?:/\*(?:(?!\*/).)*?\*/|//[^\n]*)[ \t]*\n\Z", self.src[max(0, s - 600):s], re.S | re.M)
                if m and re.search(rb"pool|primer|literal|retail", m.group(0), re.I):
                    s -= len(m.group(0))
                else:
                    break
            ed.append((s, e, None))
        return ed

    def unreferenced_decls(self):
        """Edits deleting the declarations/definitions of pool objects (retail pool symbols, `fzgx_pool_*` scaffold) nothing refers to."""
        used = set()
        for d in self.tuc.cursor.walk_preorder():
            if d.kind == CK.DECL_REF_EXPR and d.referenced is not None and self.is_global(d.referenced):
                used.add(d.referenced.spelling)
        ed, seen = [], set()
        for c in self.tuc.cursor.get_children():
            if c.kind != CK.VAR_DECL or c.location.file is None or c.location.file.name != self.path:
                continue
            n = c.spelling
            if n in used or n in self.pin or not (self.object_addr(n) is not None or "fzgx_pool" in n):
                continue
            sp = self.span(c)
            if sp is None:
                continue
            m = re.match(rb"[ \t]*;[ \t]*(?:/\*[^\n]*?\*/)?[ \t]*", self.src[sp[1]:sp[1] + 4000])
            if not m:
                continue
            e = sp[1] + m.end()
            ls = self.src.rfind(b"\n", 0, sp[0]) + 1
            if self.src[ls:sp[0]].strip(b" \t") not in (b"", b"extern ", b"static ", b"const ", b"static const ", b"extern const ") and not re.fullmatch(rb"[ \t]*(?:extern|static|const|\s)*", self.src[ls:sp[0]]):
                continue
            ed.append((ls, e, None))
        return ed


def apply_edits(src, ed):
    """`src` (bytes) with the (start, end, text|None) edits applied; None deletes the statement (and its line when nothing else is on it)."""
    out, pos = [], 0
    for s, e, t in sorted(ed, key=lambda x: (x[0], x[1])):
        if s < pos:
            continue  # nested in an earlier deletion
        out.append(src[pos:s])
        if t is None:
            ls = src.rfind(b"\n", 0, s) + 1
            le = src.find(b"\n", e)
            le = len(src) if le < 0 else le + 1
            if not src[ls:s].strip() and not src[e:le].strip() and ls >= pos:
                out[-1] = src[pos:ls]
                pos = le
                continue
        else:
            out.append(t.encode())
        pos = e
    out.append(src[pos:])
    return b"".join(out)


def portable_undeclared(tu, text):
    """Names the NON-MWCC branch of `text` uses without declaring them (libclang without __MWERKS__: the port's view of the file)."""
    p = Project()
    d = p.build_dir / "gen" / "pool_literals"
    d.mkdir(parents=True, exist_ok=True)
    f = d / ("portable_" + Path(tu).name)
    f.write_text(text)
    t = ci.Index.create().parse(str(f), args=front_args(False) + ["-I", str(ROOT / "src" / Path(tu).parent)], options=0)
    return {m.group(1) for dg in t.diagnostics if dg.severity >= 3 for m in [re.search(r"undeclared identifier '(\w+)'", dg.spelling)] if m}


def convert(tu, text, keep=(), retire=False, report=None, strings=False):
    """The converted text of `text` (str), and the Tool of the first pass (its reads). The port compiles the other branch of every
    `#ifdef __MWERKS__`: a name that branch still uses (a pool pointer, an `extern` of an object) is pinned and kept, the conversion is
    redone, until the port's view of the file has no undeclared name the original did not have."""
    base = portable_undeclared(tu, text)
    pin = set()
    for _ in range(4):
        cur, t = _convert(tu, text, keep, retire, strings, pin)
        new = portable_undeclared(tu, cur) - base - pin
        if not new:
            break
        pin |= new
    t.pinned = sorted(pin)
    return cur, t


def _convert(tu, text, keep, retire, strings, pin):
    t = Tool(tu, text, keep, strings, pin).run()
    ed = [(s, e, x) for s, e, x in t.edits()]
    cur = apply_edits(t.src, ed).decode()
    if retire:
        t2 = Tool(tu, cur, strings=strings, pin=pin)
        cur = apply_edits(t2.src, t2.retire_sinks()).decode()
    for _ in range(8):  # objects whose last reader was a deleted sink or a deleted pointer, then the externs of those
        t3 = Tool(tu, cur, strings=strings, pin=pin)
        ed = t3.unreferenced_decls()
        if not ed:
            break
        cur = apply_edits(t3.src, ed).decode()
    cur = re.sub(r'#pragma section (?:code_type|RX) "\.fzgxpool"\n\s*#pragma section code_type "\.text"\n', "", cur)
    if strings and any(r["kind"] == "str" for r in t.ok) and not re.search(r"#pragma\s+readonly_strings\s+on", cur):
        inc = list(re.finditer(r"^#include[^\n]*\n", cur, re.M))
        k = inc[-1].end() if inc else 0
        cur = cur[:k] + "#pragma readonly_strings on\n" + cur[k:]
    return cur, t


def compile_text(p, tu, text):
    """The whole-TU object of `text` under the profile of the TU's units (a hoisted TU: its single unit)."""
    from fzgx import poolfix, tutrial
    units = [u for u in p.load_units() if u.get("tu") == tu or u.get("source") == tu]
    obj, msg = tutrial.compile_tu(p, tu, text=text, base_unit=tutrial.lead_unit(units))
    if obj is None:
        raise ValueError("whole-TU compile failed:\n" + msg[-900:])
    return poolfix.Elf(obj.read_bytes())


def compiled_entries(elf):
    """[(offset, bytes, name)] of the `.rodata` objects of an object file, in layout order (literals are the `@N` ones)."""
    sec = elf.section(".rodata")
    if not sec or not sec["size"]:
        return []
    data = bytes(elf.data[sec["offset"]:sec["offset"] + sec["size"]])
    ent = {}
    for sy in elf.symbols():
        if sy["shndx"] == sec["index"] and sy["size"] and sy["name"] and not sy["name"].startswith("."):
            ent[sy["value"]] = (sy["size"], sy["name"])
    return [(o, data[o:o + z], n) for o, (z, n) in sorted(ent.items())]


def _is_text(b):
    """A string literal: a final NUL, no other NUL, no control byte (an f64 constant has zero bytes inside or does not end in NUL)."""
    return len(b) > 1 and b[-1] == 0 and all(c >= 0x20 for c in b[:-1])


def align_pool(entries, retail, lo):
    """Longest in-order matching of the compiled entries against the retail words `retail` (the bytes from address `lo`, 8-aligned
    doubles): [(entry index, retail address)].

    An entry whose size is not a multiple of 4 (a string literal: `"ABCDE\\0"` is 6 bytes) lies on whole words: it starts on a word, its
    bytes are compared with the retail bytes at the start of that span, and the span is ceil(size / 4) words (the padding the retail
    pool keeps after the string is not compared). r700 left such entries `out of order` for good: the slice of the words never
    equalled the shorter entry."""
    n, m = len(entries), len(retail) // 4
    # a doubleword is needed by a double LITERAL (`@N`, 8 bytes that are not a string): an 8-byte string (`"1234567\0"`) and a named
    # 8-byte object (`f32[2]`: retail's `align:4 data:float` objects; 19 of the 25 8-byte `.rodata` objects of the REL symbols at an odd word
    # are not strings) lie on any word
    # (r720: they were refused every place retail keeps them after an odd number of words)
    want = [(e[1], -(-len(e[1]) // 4), 2 if len(e[1]) == 8 and e[2].startswith("@") and not _is_text(e[1]) else 1) for e in entries]
    dp = [[0] * (m + 1) for _ in range(n + 1)]
    for i in range(1, n + 1):
        b, w, al = want[i - 1]
        for j in range(1, m + 1):
            best = max(dp[i - 1][j], dp[i][j - 1])
            k = j - w
            if w and k >= 0 and (lo // 4 + k) % al == 0 and retail[4 * k:4 * k + len(b)] == b:
                best = max(best, dp[i - 1][k] + 1)
            dp[i][j] = best
    out, i, j = [], n, m
    while i > 0 and j > 0:
        b, w, al = want[i - 1]
        k = j - w
        if dp[i][j] == dp[i - 1][j]:
            i -= 1
        elif dp[i][j] == dp[i][j - 1]:
            j -= 1
        elif w and k >= 0 and (lo // 4 + k) % al == 0 and retail[4 * k:4 * k + len(b)] == b and dp[i][j] == dp[i - 1][k] + 1:
            out.append((i - 1, lo + 4 * k))
            i, j = i - 1, k
        else:
            j -= 1
    return sorted(out)


def check(t, text, lo=None, hi=None):
    """Compile `text` as one unit and measure its `.rodata` against the retail window the converted reads address. Prints the
    verdict; returns True when every compiled entry sits at a retail address in order."""
    elf = compile_text(t.p, t.tu, text)
    ent = compiled_entries(elf)
    out = []
    addrs = [r["addr"] for r in t.ok if r["addr"] < PRIVATE]
    if not addrs:
        return (0, 0), ["no converted literal: nothing to measure (a TU that already writes its literals: `rel_pool_order.py` measures their creation order against retail)"]
    lo = lo if lo is not None else min(addrs) // 8 * 8
    hi = hi if hi is not None else max(r["addr"] + r["width"] for r in t.ok if r["addr"] < PRIVATE) + 0x40
    raw = t.raw
    base = t.base
    retail = bytes(raw[lo - base:hi - base])
    got = align_pool(ent, retail, lo)
    placed = {i: a for i, a in got}
    bad = [i for i in range(len(ent)) if i not in placed]
    out.append(f"compiled .rodata: {len(ent)} objects, {sum(len(e[1]) for e in ent):#x} B; {len(placed)} sit in retail order inside {lo:#x}..{hi:#x}")
    for i in bad[:10]:
        o, b, n = ent[i]
        out.append(f"  not in retail order: +{o:#x} {n} {b.hex()} (first read at line {next((r['line'] for r in t.ok if t.raw[r['addr'] - base:r['addr'] - base + len(b)] == b), '?')}): "
                   "the retail pool has it elsewhere, earlier or not at all")
    if placed:
        covered = sorted((a, a + len(ent[i][1])) for i, a in placed.items())
        pos = covered[0][0]
        gaps = []
        for a, b in covered:
            if a > pos:
                gaps.append((pos, a))
            pos = max(pos, b)
        for a, b in gaps[:12]:
            what = [f"int read line {r['line']}" for r in t.int_reads if a <= r["addr"] < b]
            esc = [f"real object (line {e[2]})" for e in t.escapes if e[0] < b and e[1] > a][:1]
            out.append(f"  retail {a:#x}..{b:#x} ({retail[a - lo:b - lo].hex()}) has no compiled literal: " + ("; ".join(what + esc) or "no read in this TU: another TU's object, a dead literal, or an aggregate the source defines in another place"))
    return (len(placed), -len(bad)), out


def score(t, text_before, text_after):
    """Per-function match (tutrial: objdiff against the retail split objects) of the TU before and after the conversion: the lines that
    say which functions the conversion moved. The pool literals sit at other offsets of the TU's own pool, so a function that stays at
    100 % reads the same literals in the same order; one that drops used another register or order for a literal it now holds."""
    from fzgx import tutrial
    units = [u for u in t.p.load_units() if u.get("tu") == t.tu or u.get("source") == t.tu]
    res = {}
    for label, text in (("before", text_before), ("after", text_after)):
        obj, msg = tutrial.compile_tu(t.p, t.tu, text=text, base_unit=tutrial.lead_unit(units))
        if obj is None:
            return [f"{label}: whole-TU compile failed: {msg[-300:]}"]
        res[label] = tutrial.score(t.p, t.tu, obj)
    full = lambda d: sum(1 for v in d.values() if v is not None and v >= 100)
    out = [f"functions at 100%: before {full(res['before'])}, after {full(res['after'])} of {len(res['after'])}"]
    for fn in res["after"]:
        b, a = res["before"].get(fn), res["after"][fn]
        if (b or 0) != (a or 0):
            out.append(f"  {fn}: {('%.1f' % b) if b is not None else '-'} -> {('%.1f' % a) if a is not None else '-'}")
    return out


def describe(t):
    lines = []
    by = {}
    for r in t.ok:
        by.setdefault((r["addr"], r["width"], r["text"]), []).append(r)
    for (addr, w, text), rs in sorted(by.items()):
        lines.append(f"  .rodata {addr:#07x} f{w * 8} {text:<22} x{len(rs)} first line {min(r['line'] for r in rs)} ({rs[0]['fn']})")
    return lines


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("tu")
    ap.add_argument("--file", help="read this text instead of src/<tu>")
    ap.add_argument("--out")
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--retire", action="store_true", help="also delete the .fzgxpool primers")
    ap.add_argument("--strings", action="store_true", help="also turn pointers to retail .rodata strings into string literals (adds `#pragma readonly_strings on`); strings reached as `base + offset` stay")
    ap.add_argument("--strings-offsets", action="store_true", help="--strings, and the `base + offset` ones too (when retail pools each string separately, as mwsfdsl.c)")
    ap.add_argument("--retire-measured", action="store_true", help="with --retire and --check: keep the primers when that places more entries in retail order")
    ap.add_argument("--keep", default="", help="pool objects that stay (comma separated)")
    ap.add_argument("--report", action="store_true", help="print the literals in retail order")
    ap.add_argument("--check", action="store_true", help="compile the result as one unit and measure its .rodata against retail")
    ap.add_argument("--score", action="store_true", help="per-function match against the retail objects before and after (tutrial)")
    a = ap.parse_args()
    path = Path(a.file) if a.file else ROOT / "src" / a.tu
    text = path.read_text()
    new, t = convert(a.tu, text, [k for k in a.keep.split(",") if k], a.retire, strings=2 if a.strings_offsets else 1 if a.strings else 0)
    nfloat = len([r for r in t.reads if r["kind"] in ("float", "str")])
    nstr = len([r for r in t.ok if r["kind"] == "str"])
    print(f"{a.tu}: {len(t.ok)} of {nfloat} pool reads become literals ({nstr} strings, {len({r['addr'] for r in t.ok})} retail addresses), "
          f"{len(t.gone_aliases)} of {len(t.alias)} pointer aliases deleted, {len(t.int_reads)} integer reads stay", file=sys.stderr)
    why_count = {}
    for r, why in t.skipped:
        why_count.setdefault(re.sub(r"\(line \d+\)", "", why), []).append(r["line"])
    for why, lines in sorted(why_count.items()):
        print(f"  kept {len(lines)} read(s), {why}: lines {sorted(set(lines))[:8]}", file=sys.stderr)
    for r in t.int_reads[:12]:
        print(f"  integer read at {r['addr']:#x} ({r['width']} B, {r['raw'].hex() if r['raw'] else '?'}) line {r['line']}: no literal exists for it", file=sys.stderr)
    for addr, ws in sorted(t.conflicts().items()):
        print(f"  CONFLICT {addr:#x} read as f32 and f64: one of the two is not that literal", file=sys.stderr)
    if t.pinned:
        print(f"  kept for the port (its `#else` branch still names them): {', '.join(t.pinned[:10])}", file=sys.stderr)
    if a.report:
        print("\n".join(describe(t)), file=sys.stderr)
    if t.kept_sinks:
        print(f"  primers kept (an aggregate initialiser places an object no literal regenerates): {', '.join(sorted(set(t.kept_sinks))[:6])}", file=sys.stderr)
    if a.check:
        ok, lines = check(t, new)
        if a.retire:  # retiring a primer can lose a placement that nothing else gives: measure it, keep the better text
            alt, _ = convert(a.tu, text, [k for k in a.keep.split(",") if k], False, strings=2 if a.strings_offsets else 1 if a.strings else 0)
            ok2, lines2 = check(t, alt)
            if ok2 > ok:
                what = "the primers stay" if a.retire_measured else "the holes below are what retiring leaves to be written natively"
                print(f"  --retire: {ok[0]} entries in retail order against {ok2[0]} with the primers kept: {what}", file=sys.stderr)
                if a.retire_measured:
                    new, ok, lines = alt, ok2, lines2
        print("\n".join(lines), file=sys.stderr)
    if a.score:
        print("\n".join(score(t, text, new)), file=sys.stderr)
    if a.apply:
        path.write_text(new)
    elif a.out:
        Path(a.out).write_text(new)
    else:
        import difflib
        sys.stdout.writelines(difflib.unified_diff(text.splitlines(True), new.splitlines(True), f"a/src/{a.tu}", f"b/src/{a.tu}"))


if __name__ == "__main__":
    main()
