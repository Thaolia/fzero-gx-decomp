#!/usr/bin/env python3
"""A narrow view over the bytes of a wider member (or a wide view over narrower ones) of a pointer-free object (class 55, r810).

M-156: `live_camera.c` `fn_1_F3D0` casts `&lbl_1_rodata_4E0` to a view struct and reads `f32` fields at +0x80..+0x98. In the retail literal pool
those bytes are the halves of the `f64` constants `lbl_1_rodata_558[1..4]` (big-endian words 32.0 / 484.0, 424.0 / 588.0 ...); the host pool
(`data/lbl_1_rodata_4E0.c`) declares them as `f64 v_558[5]`, stored little-endian, so the `f32` at +0x80 is the LOW word (484.0) where retail reads the
HIGH one (32.0): the camera name was drawn at y 484 instead of y 32. No audit saw it: `byteorder` follows 4-byte integer objects, `u8`/`s16` tables and a
`double` object read through `int` views, `view` / `padview` / `viewshift` compare the layouts of two records on the two ABIs (a pointer-free record is
the same on both), `unionview` and `overlay` need a union or an overlay, `rodata` looks at writes. What is wrong here is the ENDIANNESS: the same bytes,
two members of different widths, and a number that was written for the retail byte order.

Byte-range arithmetic over the HOST layout (libclang, aarch64 flags like the other audits; offsets and sizes from the compile, no model of the types):
  objects   every global object a file defines (the definition's type, not the type a user declares: `extern const struct A x;` in one file and
            `const struct { ... } x = {...}` in the data unit), as a descriptor tree (integers, floats, pointers, records, arrays, unions) and its
            initialiser as numbers (clang's constant evaluator: integers, floats, casts, unary minus; a leaf it cannot evaluate is unknown)
  accesses  a scalar lvalue whose address is `object + K`: `obj.a.b[2]`, `((View *)&obj)->f`, `*(T *)((u8 *)obj + K)`, `((T *)obj)[i]`, `p->f` where `p`
            is a local / parameter / global pointer that is assigned (or passed as an argument: one call level at a time, followed to a fixed point)
            such an address, through casts, `+ K`, `- K`, `?:`, `(uptr)` integers. A load, a store (`=`, `++`, `--`) or a read-modify-write
  rule      the bytes [K, K + size) of the object are looked up in the object's own layout: the access is fine when one leaf has the same offset and
            size; else it is a VIEW
              F-split  the access is narrower than the leaf it lies in (an `f32` / `u32` / `u16` / `u8` over an `f64` / `u64` / `u32` ...): retail reads
                       the bytes at that offset of the BIG-endian leaf, the host those of the LITTLE-endian one (+4 of a `u64` is its high word on
                       retail, its low word here)
              F-join   the access covers several leaves, or part of two (an `f64` / `u64` over two `f32` / `u32`, a `u32` over two `u16`)
            The value each side reads is computed from the initialiser (the leaf numbers serialised big-endian for retail, little-endian for the host,
            read back through the access type in each byte order): `retail 32.0, host 484.0`.
Copies: an integer load that is stored unchanged into memory of the same width (`dst[0] = *(u32 *)&h[0]`), or into a local that is only ever
copied on (`a = src[0]; dst[0] = a;`), keeps the bytes whatever the byte order is: the access is a `copy`, and a row whose accesses are all copies is low.
A float load into a typed float is not a copy (the number is used: M-156's `ro->unk_80`).
Ranks (a row is one object, one function and one covering member; its message lists the accesses):
  high    a load whose initialiser is known and whose two sides read different bits, reached without a call or through a call parameter that
          resolves to ONE (object, offset) (M-156: the seven accesses of fn_1_F3D0; M-156's sibling `update_mode`, `pool + 0x70` / `+ 0x74`)
  med     the same through a parameter several callers feed with different objects; a leaf the evaluator cannot fold (an initialised object whose
          value is unknown); a store / read-modify-write through the view of an initialised object
  low     the two sides read the same bits (zero, equal halves); or the object has no initialiser (bss: written at run time, by views this audit
          does not pair)
  info    a row closed in f64view_triage.json ([{file, fn?, class?, obj?, leaf?, why}], `why` mandatory)
Left out (counted in the summary line, each is another audit's):
  - an object, or a view, with a pointer / `long` member at or before the access: the host offset is not the retail one (LP64): lp64 / view / padview /
    viewshift / rawoff
  - a view whose every covering leaf is one byte (a `u8` table read wider): blobword, byteorder B-bytes / D-blob
  - an object that is only integers (a word / halfword table or scalar, no record, no float) read through another integer width: byteorder
    B-text / B-word / B-int-view / B-bytes judge those (counted as `plain integer object`)
  - an access inside a union (the members overlay: unionview); a bit-field; the bytes of a hole
  - the host-correct spellings: a line that names FZGX_F64_HI/LO/TOP16/PAIR, FzgxF64Words, FZGX_BE*, FONT_COLOR_ or a macro defined over them
Not seen: a stack object or a record allocated at run time (no initialiser: byteorder B-f64split sees the local `double`); a pointer returned by a
function or stored in a record member (`rec->ptr = &obj`); a variable index; struct copies (`*(Vec *)&obj`); an object whose definition no source
file has (only a declaration: its declared type is the layout and the rank is low); an initialiser leaf spelt with a macro that swaps on the host and is
not named FZGX_BE* / FZGX_F64_* (title's `TITLE_TEXT_WORD`, which byteorder knows by its two definitions): it is read as retail's number (those objects are plain
integers, left to byteorder; a pool RECORD with such leaves would get a false high row).

  python3 tools/portable/f64view_audit.py [FILE.c ...] [--only SUBSTR] [--jobs N] [--all] [--check] [--json OUT]
        [--triage F | --no-triage] [--no-scan-cache] [--regional] [--scope SUBSTR[,SUBSTR]] [--raw OUT | --from-raw IN]
  --only    the rows of the files / functions / objects that match; the scan is the whole tree (a pool is defined in one file and read in another)
  --scope   NARROW parse: only the files whose path holds one of the substrings (a witness over the two files of a request; the rows of the whole
            tree may differ, a warning says so on stderr)
  --all     also the low and triaged rows
  --check   exit status 1 when an untriaged high/med row is shown
  --raw/--from-raw  write / read the facts of the scan (a pickle): a change of the rank rules or of the triage needs no new parse
Fixture: tools/portable/f64view_fixture.c (7 high, 2 low rows, 5 silent shapes) against f64view_expected.txt, see the first lines of the fixture.
Validated: HEAD's (25f0bcc5) live_camera.c + data/lbl_1_rodata_4E0.c give `F-split` high for `v_558[1]`..`v_558[4]` of `fn_1_F3D0` and for `v_548[1]` of
`update_mode` (the host pool as of r800); the M-156 fix (9466f137) gives none. tools/portable/witness.json has the entry.
"""
import json
import math
import os
import pickle
import re
import struct
import sys
from collections import defaultdict, deque
from pathlib import Path

HERE = Path(__file__).resolve().parent
if __name__ == "__main__" and ("-h" in sys.argv[1:] or "--help" in sys.argv[1:]):
    print(__doc__)
    sys.exit(0)
sys.path.insert(0, str(HERE))

import ctypes  # noqa: E402

import _clang as C  # noqa: E402
import _only  # noqa: E402
from _clang import K, ci  # noqa: E402

TK = ci.TypeKind
sys.setrecursionlimit(20000)
TRIAGE = HERE / "f64view_triage.json"
LEAF_CAP = 4096          # initialiser leaves read per object (a larger table keeps its layout, not its numbers)
INF = 1 << 60
MAXRES = 8               # (object, offset) pairs kept per pointer node
MAXOFF = 1 << 24
HOSTADJ = re.compile(r"FZGX_U8_|FZGX_S16_")
SAFE_BODY = re.compile(r"FZGX_F64_|FzgxF64Words|FZGX_BE\d*_|FZGX_BE_F32|FONT_COLOR_")

_lib = ci.conf.lib
_lib.clang_Cursor_Evaluate.argtypes = [ci.Cursor]
_lib.clang_Cursor_Evaluate.restype = ctypes.c_void_p
_lib.clang_EvalResult_getKind.argtypes = [ctypes.c_void_p]
_lib.clang_EvalResult_getKind.restype = ctypes.c_int
_lib.clang_EvalResult_getAsLongLong.argtypes = [ctypes.c_void_p]
_lib.clang_EvalResult_getAsLongLong.restype = ctypes.c_longlong
_lib.clang_EvalResult_isUnsignedInt.argtypes = [ctypes.c_void_p]
_lib.clang_EvalResult_isUnsignedInt.restype = ctypes.c_uint
_lib.clang_EvalResult_getAsUnsigned.argtypes = [ctypes.c_void_p]
_lib.clang_EvalResult_getAsUnsigned.restype = ctypes.c_ulonglong
_lib.clang_EvalResult_getAsDouble.argtypes = [ctypes.c_void_p]
_lib.clang_EvalResult_getAsDouble.restype = ctypes.c_double
_lib.clang_EvalResult_dispose.argtypes = [ctypes.c_void_p]
CXEval_Int, CXEval_Float = 1, 2

INTK = {TK.BOOL, TK.CHAR_U, TK.UCHAR, TK.CHAR_S, TK.SCHAR, TK.USHORT, TK.SHORT, TK.UINT, TK.INT, TK.ULONGLONG, TK.LONGLONG,
        TK.ULONG, TK.LONG, TK.ENUM}
FLOATK = {TK.FLOAT, TK.DOUBLE, TK.LONGDOUBLE}
ARRK = {TK.CONSTANTARRAY, TK.INCOMPLETEARRAY}
UNSIGNED = {TK.BOOL, TK.CHAR_U, TK.UCHAR, TK.USHORT, TK.UINT, TK.ULONGLONG, TK.ULONG}
ASSIGN_OPS = {"Assign"}
COMPOUND_OPS = {"MulAssign", "DivAssign", "RemAssign", "AddAssign", "SubAssign", "ShlAssign", "ShrAssign", "AndAssign", "XorAssign", "OrAssign"}

_safe_cache = {}
_line_cache = {}


def canon(t):
    return t.get_canonical()


def kids(c):
    return [k for k in c.get_children() if k.kind != K.TYPE_REF]


def strip(c):
    """Parentheses and implicit casts down to the operand (explicit casts stay: they are the views)."""
    while c is not None and c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
        k = kids(c)
        if len(k) != 1:
            break
        c = k[0]
    return c


def binop(c):
    try:
        return c.binary_operator.name
    except Exception:
        return None


def toks(c):
    try:
        return [t.spelling for t in c.get_tokens()]
    except Exception:
        return []


def size_of(t):
    try:
        s = canon(t).get_size()
    except Exception:
        return -1
    return s


# --- type descriptors ---------------------------------------------------------------------------------------------------------------------------------
# ("I", size, signed) integer; ("F", size) float; ("P", size) pointer; ("L", size, signed) a `long`-like integer (4 bytes on PowerPC, 8 here: a layout
# that moves); ("S", size, ((offset, name, desc), ...), is_union); ("A", count, element size, desc); ("X", size) opaque / bit-field
def tdesc(t, memo, depth=0):
    t = canon(t)
    k = t.kind
    s = size_of(t)
    if depth > 12 or s < 0:
        return ("X", max(s, 0))
    if k in (TK.LONG, TK.ULONG) and s == 8:
        return ("L", 8, k == TK.LONG)
    if k == TK.ENUM:
        try:
            return tdesc(t.get_declaration().enum_type, memo, depth + 1)
        except Exception:
            return ("I", s, False)
    if k in INTK:
        return ("I", s, k not in UNSIGNED)
    if k in FLOATK:
        return ("F", s)
    if k in (TK.POINTER, TK.BLOCKPOINTER, TK.MEMBERPOINTER):
        return ("P", s)
    if k in ARRK:
        et = canon(t.element_type)
        es = size_of(et)
        n = t.element_count if k == TK.CONSTANTARRAY else 0
        if es <= 0 or n <= 0:
            return ("X", max(s, 0))
        ed = tdesc(et, memo, depth + 1)
        return ("A", n, es, ed, first_ptr(ed))
    if k == TK.RECORD:
        decl = t.get_declaration()
        key = (decl.hash, s)
        if key in memo:
            return memo[key]
        memo[key] = ("X", s)               # recursion guard
        union = decl.kind == K.UNION_DECL
        fields = []
        fp = INF
        for f in t.get_fields():
            try:
                off = f.get_field_offsetof()
            except Exception:
                off = -1
            if off < 0:
                continue
            if f.is_bitfield():
                fd = ("X", max(size_of(f.type), 1))
            else:
                fd = tdesc(f.type, memo, depth + 1)
            fields.append((off // 8, f.spelling, fd))
            fp = min(fp, off // 8 + first_ptr(fd))
        d = ("S", s, tuple(fields), union, fp)
        memo[key] = d
        return d
    return ("X", max(s, 0))


def first_ptr(d):
    """Lowest byte offset of a pointer / `long` leaf in the descriptor (INF: none): past it the host offset is not the retail one."""
    k = d[0]
    if k in ("P", "L"):
        return 0
    if k in ("S", "A"):
        return d[4]
    return INF


def leaf_kind(d):
    return {"I": "i", "F": "f", "P": "p", "L": "p"}.get(d[0])


# --- constant initialisers ----------------------------------------------------------------------------------------------------------------------------
def evaluate(c):
    """The number a constant expression has (int, float), else None."""
    if c is None:
        return None
    if c.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR, K.CALL_EXPR):
        if c.kind != K.DECL_REF_EXPR or c.referenced is None or c.referenced.kind != K.ENUM_CONSTANT_DECL:
            return None
    r = _lib.clang_Cursor_Evaluate(c)
    if not r:
        return None
    try:
        kd = _lib.clang_EvalResult_getKind(r)
        if kd == CXEval_Int:
            return int(_lib.clang_EvalResult_getAsUnsigned(r)) if _lib.clang_EvalResult_isUnsignedInt(r) else int(_lib.clang_EvalResult_getAsLongLong(r))
        if kd == CXEval_Float:
            return float(_lib.clang_EvalResult_getAsDouble(r))
        return None
    finally:
        _lib.clang_EvalResult_dispose(r)


class Budget:
    def __init__(self):
        self.n = 0
        self.over = False


def consume(src, d, bud, depth=0):
    """The initialiser of one object of descriptor `d` taken from the queue `src` (brace elision as the C rules say). The result mirrors `d`: a number
    or None (unknown) for a leaf, a tuple per member / element for a record / array, "Z" for all-zero storage, "U" for a union (never read)."""
    k = d[0]
    if bud.over or depth > 10:
        bud.over = True
        return None
    if k in ("A", "S") and not src:
        return "Z"
    if not src:
        return 0
    node = src[0]
    nd = node if node.kind == K.INIT_LIST_EXPR else strip(node)
    if k == "S" and d[3]:                       # a union: the first member takes the initialiser; the members overlay, so nothing is read from it
        src.pop(0)
        return "U"
    if k in ("A", "S"):
        if nd is not None and nd.kind == K.STRING_LITERAL:
            src.pop(0)
            return None
        if nd is not None and nd.kind == K.INIT_LIST_EXPR:
            src.pop(0)
            sub = kids(nd)
        else:
            sub = src
        if k == "S":
            out = []
            for _off, _n, fd in d[2]:
                if fd[0] == "X":
                    if sub:
                        sub.pop(0)
                    out.append(None)
                    continue
                out.append(consume(sub, fd, bud, depth + 1))
            return tuple(out)
        out = []
        for _ in range(d[1]):
            bud.n += 1
            if bud.n > LEAF_CAP:
                bud.over = True
                return None
            if not sub:
                out.append("Z")
                break
            out.append(consume(sub, d[3], bud, depth + 1))
        return tuple(out)
    src.pop(0)
    if nd is not None and nd.kind == K.INIT_LIST_EXPR:
        c = kids(nd)
        nd = strip(c[0]) if c else None
    if k not in ("I", "F"):
        return None
    bud.n += 1
    if bud.n > LEAF_CAP:
        bud.over = True
        return None
    if nd is None:
        return 0
    if nd.kind not in (K.INTEGER_LITERAL, K.FLOATING_LITERAL):
        lc = nd.location
        if lc.file is not None and (safe_line(lc.file.name, lc.line) or HOSTADJ.search(line_text(lc.file.name, lc.line))):
            return None         # already written in the order its reader wants (FZGX_BE32_WORD(..), FZGX_U8_PAIR(..)): not a number of retail's member
    v = evaluate(nd)
    if v is None:
        return None
    if k == "I":
        return int(v) if not isinstance(v, float) else None
    return float(v)


def equals_between(var, init):
    """True when the source between the declarator and the expression holds `=` (the expression is an initialiser, not an array size)."""
    f = var.location.file
    if f is None or init.extent.start.file is None or init.extent.start.file.name != f.name:
        return False
    data = _line_cache.get(("bytes", f.name))
    if data is None:
        try:
            data = _line_cache[("bytes", f.name)] = Path(f.name).read_bytes()
        except OSError:
            return False
    return b"=" in data[var.location.offset:init.extent.start.offset]


def parse_init(var, d):
    """(has an initialiser, its tree or None when it cannot be read)."""
    ch = kids(var)
    if not ch or not var.is_definition():
        return False, None
    init = ch[-1]
    if init.kind != K.INIT_LIST_EXPR and init.kind != K.STRING_LITERAL and not equals_between(var, init):
        return False, None              # `u8 buf[0x10];`: the last child is the array size
    bud = Budget()
    out = consume([init], d, bud)
    return True, (None if bud.over else out)


# --- the scan of one file ---------------------------------------------------------------------------------------------------------------------------------
def safe_macros():
    """Names of macros defined over the host-correct helpers (`#define __HI(x) FZGX_F64_HI(x)`), from include/ and src/dol/ (cached per process)."""
    if "names" in _safe_cache:
        return _safe_cache["names"]
    defs = {}
    for root in (C.ROOT / "include", C.ROOT / "src/dol"):
        for p in root.rglob("*.[ch]"):
            try:
                t = p.read_text(errors="replace")
            except OSError:
                continue
            if "FZGX_F64_" not in t and "FzgxF64Words" not in t and "FZGX_BE" not in t:
                continue
            for m in re.finditer(r"(?m)^[ \t]*#[ \t]*define[ \t]+(\w+)(?:\([^)]*\))?[ \t]+((?:[^\n\\]|\\\n)*)", t):
                defs.setdefault(m.group(1), []).append(m.group(2))
    safe = set()
    for _ in range(3):
        for n, bodies in defs.items():
            if n not in safe and any(SAFE_BODY.search(b) or any(re.search(r"\b%s\b" % re.escape(x), b) for x in safe) for b in bodies):
                safe.add(n)
    _safe_cache["names"] = safe
    return safe


def primer_lines(path):
    """Lines of functions placed in the `.fzgxpool` section: layout primers that never run."""
    key = ("primer", path)
    if key not in _line_cache:
        cur, out = False, set()
        for n, ln in enumerate(Path(path).read_text(errors="replace").split("\n"), 1):
            m = re.match(r'\s*#\s*pragma\s+section\s+code_type\s+"([^"]*)"', ln)
            if m:
                cur = m.group(1) == ".fzgxpool"
            if cur or ".fzgxpool" in ln:
                out.add(n)
        _line_cache[key] = out
    return _line_cache[key]


def line_text(path, line):
    ls = _line_cache.get(path)
    if ls is None:
        try:
            ls = Path(path).read_text(errors="replace").split("\n")
        except OSError:
            ls = []
        _line_cache[path] = ls
    return ls[line - 1] if 0 < line <= len(ls) else ""


def safe_line(path, line):
    """The source line names a host-correct helper (FZGX_F64_*, FZGX_BE*, ... or a macro defined over them)."""
    key = ("safe", path, line)
    r = _line_cache.get(key)
    if r is None:
        rx = _safe_cache.get("rx")
        if rx is None:
            names = safe_macros()
            rx = _safe_cache["rx"] = re.compile(SAFE_BODY.pattern + ("|\\b(?:%s)\\b" % "|".join(sorted(map(re.escape, names))) if names else ""))
        r = _line_cache[key] = bool(rx.search(line_text(path, line)))
    return r


class Scan:
    """The facts of one file: its objects, the address flows into pointer nodes, the accesses."""

    def __init__(self, rel):
        self.rel = rel
        self.memo = {}
        self.rec = {}                   # record declaration hash -> descriptor
        self.roles = defaultdict(set)   # local scalar -> what its uses do
        self.pending = []               # integer loads assigned to a local: a copy when the local is only copied on
        self.objs = {}                  # key -> {name, file, line, desc, init, const, defn}
        self.decls = {}                 # key -> desc of a declaration a user of this file went through (the fallback layout)
        self.edges = set()              # (dst node, spec, offset, taint)
        self.moving = set()             # nodes that are stepped (`p++`, `p += n`)
        self.acc = {}                   # (node-or-obj spec, offset, size, kind, signed, ctx, fn) -> line
        self.dropped = defaultdict(int)  # why an access was not kept
        self.fn = ""
        self.fn_file = ""
        self.params = {}
        self.fn_static = False

    # naming
    def okey(self, r):
        """Key of a global object (by name; a static one by the file that defines it)."""
        if r.linkage == ci.LinkageKind.INTERNAL or r.storage_class == ci.StorageClass.STATIC:
            f = r.location.file
            return "S:%s:%s" % (C.rel(f.name) if f else self.rel, r.spelling)
        return "G:" + r.spelling

    def global_obj(self, r):
        if r is None or r.kind != K.VAR_DECL:
            return None
        p = r.semantic_parent
        if p is not None and p.kind in (K.FUNCTION_DECL, K.COMPOUND_STMT) and r.storage_class != ci.StorageClass.STATIC:
            return None
        if p is not None and p.kind in (K.FUNCTION_DECL, K.COMPOUND_STMT):
            return None                 # a function-local static: not tracked
        return self.okey(r)

    def desc(self, t):
        return tdesc(t, self.memo)

    def node_of(self, r):
        """Pointer node of a variable: a local / parameter / global pointer (or `uptr`)."""
        if r is None:
            return None
        t = canon(r.type)
        if not (t.kind == TK.POINTER or (t.kind in (TK.ULONG, TK.LONG, TK.ULONGLONG, TK.LONGLONG) and size_of(t) == 8)):
            return None
        if r.kind == K.PARM_DECL:
            idx = self.params.get((r.spelling, r.location.line, r.location.column))
            if idx is None:
                return None
            return self.pnode(self.fn, self.fn_static, idx)
        if r.kind != K.VAR_DECL:
            return None
        p = r.semantic_parent
        if p is not None and p.kind in (K.FUNCTION_DECL, K.COMPOUND_STMT):
            if r.storage_class == ci.StorageClass.STATIC:
                return None
            return "L:%s:%s:%s" % (self.rel, self.fn, r.spelling)
        return "V:" + self.okey(r)

    def pnode(self, name, static, idx):
        return "P:%s:%d" % (("%s:%s" % (self.rel, name)) if static else name, idx)

    # --- addresses ---------------------------------------------------------------------------------------------------
    def addr(self, e, depth=0):
        """[(spec, offset, taint)] the pointer expression `e` may hold; spec is ("O", object key) or ("N", node). None when unknown."""
        e = strip(e)
        if e is None or depth > 12:
            return None
        k = e.kind
        t = canon(e.type)
        if k == K.CSTYLE_CAST_EXPR:
            ch = kids(e)
            if not ch:
                return None
            if not (t.kind == TK.POINTER or (t.kind in INTK and size_of(t) == 8)):
                return None
            return self.addr(ch[-1], depth + 1)
        if k == K.UNARY_OPERATOR:
            ch = kids(e)
            if len(ch) == 1 and self.is_addrof(e, ch[0]):
                return self.lv_addr(ch[0], depth + 1)
            return None
        if k == K.BINARY_OPERATOR:
            op = binop(e)
            ch = kids(e)
            if op in ("Add", "Sub") and len(ch) == 2:
                a, b = ch
                ta, tb = canon(a.type), canon(b.type)
                ptr_a = ta.kind in (TK.POINTER,) or ta.kind in ARRK
                ptr_b = tb.kind in (TK.POINTER,) or tb.kind in ARRK
                if ptr_a and not ptr_b:
                    base, idx, bt = a, b, ta
                elif ptr_b and not ptr_a and op == "Add":
                    base, idx, bt = b, a, tb
                elif not ptr_a and not ptr_b and t.kind in INTK and size_of(t) == 8:      # `(uptr)&obj + K`
                    base, idx, bt = a, b, None
                    if self.const_int(a) is not None and self.const_int(b) is None:
                        base, idx = b, a
                else:
                    return None
                v = self.const_int(idx)
                if v is None:
                    return None
                scale, taint = 1, False
                if bt is not None:
                    pt = canon(bt.get_pointee()) if bt.kind == TK.POINTER else canon(bt.element_type)
                    if pt.kind != TK.VOID:
                        scale = size_of(pt)
                        if scale <= 0:
                            return None
                        taint = first_ptr(self.desc(pt)) < INF
                out = self.addr(base, depth + 1)
                if out is None:
                    return None
                sign = -1 if op == "Sub" else 1
                return [(s, o + sign * v * scale, tn or taint) for s, o, tn in out]
            return None
        if k == K.CONDITIONAL_OPERATOR:
            ch = kids(e)
            if len(ch) == 3:
                out = []
                for c in ch[1:]:
                    r = self.addr(c, depth + 1)
                    if r is None:
                        return None
                    out.extend(r)
                return out[:4]
            return None
        if k == K.DECL_REF_EXPR:
            r = e.referenced
            if r is None:
                return None
            if t.kind in ARRK:
                return self.lv_addr(e, depth + 1)
            n = self.node_of(r)
            return [(("N", n), 0, False)] if n else None
        if k in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) and t.kind in ARRK:
            return self.lv_addr(e, depth + 1)
        return None

    def is_addrof(self, e, child):
        t, ct = canon(e.type), canon(child.type)
        return t.kind == TK.POINTER and canon(t.get_pointee()) == ct

    def is_deref(self, e, child):
        t, ct = canon(e.type), canon(child.type)
        return ct.kind == TK.POINTER and canon(ct.get_pointee()) == t

    def const_int(self, c):
        v = evaluate(c)
        return v if isinstance(v, int) else None

    def lv_addr(self, e, depth=0):
        """[(spec, offset, taint)] of the storage the lvalue `e` designates."""
        e = strip(e)
        if e is None or depth > 12:
            return None
        k = e.kind
        if k == K.DECL_REF_EXPR:
            key = self.global_obj(e.referenced)
            if key is None:
                return None
            self.decls.setdefault(key, self.desc(e.referenced.type))
            return [(("O", key), 0, False)]
        if k == K.MEMBER_REF_EXPR:
            f = e.referenced
            ch = kids(e)
            if f is None or f.kind != K.FIELD_DECL or not ch or f.is_bitfield():
                return None
            try:
                fo = f.get_field_offsetof()
            except Exception:
                return None
            if fo < 0:
                return None
            base = strip(ch[0])
            bt = canon(base.type)
            parent = f.semantic_parent
            taint = False
            if parent is not None:
                pk = parent.hash
                pd = self.rec.get(pk)
                if pd is None:
                    pd = self.rec[pk] = self.desc(parent.type)
                taint = first_ptr(pd) <= fo // 8 and not (pd[0] == "S" and pd[3])
            out = self.addr(base, depth + 1) if bt.kind == TK.POINTER else self.lv_addr(base, depth + 1)
            if out is None:
                return None
            return [(s, o + fo // 8, tn or taint) for s, o, tn in out]
        if k == K.ARRAY_SUBSCRIPT_EXPR:
            ch = kids(e)
            if len(ch) != 2:
                return None
            idx = self.const_int(ch[1])
            if idx is None:
                return None
            base = strip(ch[0])
            bt = canon(base.type)
            es = size_of(e.type)
            if es <= 0:
                return None
            taint = first_ptr(self.desc(e.type)) < INF
            out = self.addr(base, depth + 1) if bt.kind == TK.POINTER else self.lv_addr(base, depth + 1)
            if out is None:
                return None
            return [(s, o + idx * es, tn or taint) for s, o, tn in out]
        if k == K.UNARY_OPERATOR:
            ch = kids(e)
            if len(ch) == 1 and self.is_deref(e, ch[0]):
                return self.addr(ch[0], depth + 1)
            return None
        if k == K.CSTYLE_CAST_EXPR:
            return None
        return None

    # --- the walk ----------------------------------------------------------------------------------------------------
    def add_edge(self, node, spec_list):
        if node is None or spec_list is None:
            return
        for s, o, tn in spec_list[:4]:
            if s == ("N", node):
                if o != 0:
                    self.moving.add(node)
                continue
            self.edges.add((node, s, o, tn))

    def access(self, e, ctx):
        t = canon(e.type)
        s = size_of(t)
        if t.kind in INTK and not (t.kind in (TK.LONG, TK.ULONG) and s == 8):
            kind = "i"
        elif t.kind in FLOATK:
            kind = "f"
        else:
            return
        if s <= 0 or s > 8:
            return
        out = self.lv_addr(e)
        if out is None:
            return
        loc = e.location
        if loc.file is None or safe_line(loc.file.name, loc.line):
            self.dropped["safe"] += 1
            return
        signed = t.kind not in UNSIGNED
        for spec, off, taint in out[:4]:
            if taint:
                self.dropped["layout"] += 1
                continue
            if isinstance(ctx, tuple):
                self.pending.append(((spec, off, s, kind, signed, ctx[1], self.fn, loc.line, self.fn_file), ctx[1]))
            else:
                self.acc.setdefault((spec, off, s, kind, signed, ctx, self.fn, loc.line, self.fn_file), None)

    def walk(self, c, stack):
        """`stack`: the ancestors of `c`, nearest last."""
        k = c.kind
        if k == K.CXX_UNARY_EXPR:
            tk = toks(c)
            if tk and tk[0] in ("sizeof", "_Alignof", "__alignof__", "alignof"):
                return
        if k == K.BINARY_OPERATOR:
            op = binop(c)
            ch = kids(c)
            if op in ASSIGN_OPS | COMPOUND_OPS and len(ch) == 2:
                lhs = strip(ch[0])
                n = self.node_of(lhs.referenced) if lhs is not None and lhs.kind == K.DECL_REF_EXPR else None
                if n is not None:
                    if op == "Assign":
                        self.add_edge(n, self.addr(ch[1]))
                    elif op in ("AddAssign", "SubAssign"):
                        self.moving.add(n)
        elif k == K.VAR_DECL and c.semantic_parent is not None and c.semantic_parent.kind in (K.FUNCTION_DECL, K.COMPOUND_STMT):
            n = self.node_of(c)
            ch = kids(c)
            if n is not None and ch:
                self.add_edge(n, self.addr(ch[-1]))
        elif k == K.CALL_EXPR:
            self.call(c)
        elif k == K.DECL_REF_EXPR:
            self.role(c, stack)
        elif k in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) or (k == K.UNARY_OPERATOR and self.deref_node(c)):
            t = canon(c.type)
            if (t.kind in INTK or t.kind in FLOATK) and not self.is_addr_operand(c, stack):
                self.access(c, self.ctx_of(c, stack))
        stack.append(c)
        for ch in c.get_children():
            if ch.kind != K.TYPE_REF:
                self.walk(ch, stack)
        stack.pop()

    def deref_node(self, c):
        ch = kids(c)
        return len(ch) == 1 and self.is_deref(c, ch[0])

    @staticmethod
    def real_parent(c, stack):
        """(the nearest ancestor that is not a parenthesis or an implicit cast, the child of it on the path to `c`)."""
        child = c
        for i in range(len(stack) - 1, -1, -1):
            if stack[i].kind not in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
                return stack[i], child
            child = stack[i]
        return None, child

    def is_addr_operand(self, c, stack):
        p, _ch = self.real_parent(c, stack)
        if p is None or p.kind != K.UNARY_OPERATOR:
            return False
        k = kids(p)
        return len(k) == 1 and self.is_addrof(p, k[0])

    def local_key(self, r):
        if r is None or r.kind != K.VAR_DECL or r.semantic_parent is None or r.semantic_parent.kind not in (K.FUNCTION_DECL, K.COMPOUND_STMT):
            return None
        if r.storage_class == ci.StorageClass.STATIC:
            return None
        t = canon(r.type)
        return (r.spelling, r.location.line, r.location.column) if (t.kind in INTK or t.kind in FLOATK) and not (t.kind in ARRK) else None

    def role(self, c, stack):
        """What a use of a local scalar variable does with it: def (`=` target), copy (a plain `=` source of a store into memory) or use. A local with
        no `use` only carries bytes from one place to another (`a = src[0]; dst[0] = a;`)."""
        key = self.local_key(c.referenced)
        if key is None:
            return
        p, ch = self.real_parent(c, stack)
        role = "use"
        if p is not None and p.kind == K.BINARY_OPERATOR and binop(p) == "Assign":
            k = kids(p)
            if len(k) == 2:
                if k[0] == ch or k[0].hash == ch.hash:
                    role = "def"
                elif self.memory_lvalue(k[0]):
                    role = "copy"
        self.roles[key].add(role)

    @staticmethod
    def memory_lvalue(e):
        e = strip(e)
        return e is not None and e.kind in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR, K.UNARY_OPERATOR)

    def ctx_of(self, c, stack):
        p, ch = self.real_parent(c, stack)
        if p is None:
            return "load"
        if p.kind == K.BINARY_OPERATOR:
            op = binop(p)
            k = kids(p)
            if len(k) == 2 and (k[0] == ch or k[0].hash == ch.hash):
                if op == "Assign":
                    return "store"
                if op in COMPOUND_OPS:
                    return "rmw"
            elif op == "Assign" and len(k) == 2:
                t, lt = canon(c.type), canon(k[0].type)
                if t.kind in INTK and lt.kind in INTK and size_of(t) == size_of(lt) and self.memory_lvalue(k[0]):
                    return "copy"               # a number moved to another place unchanged: the bytes are kept
                if t.kind in INTK and lt.kind in INTK and size_of(t) == size_of(lt):
                    lhs = strip(k[0])
                    key = self.local_key(lhs.referenced) if lhs is not None and lhs.kind == K.DECL_REF_EXPR else None
                    if key is not None:
                        return ("pending", key)
        if p.kind == K.VAR_DECL:
            t, lt = canon(c.type), canon(p.type)
            if t.kind in INTK and lt.kind in INTK and size_of(t) == size_of(lt):
                key = self.local_key(p)
                if key is not None:
                    return ("pending", key)
        if p.kind == K.UNARY_OPERATOR:
            tk = toks(p)
            if tk and (tk[0] in ("++", "--") or tk[-1] in ("++", "--")):
                return "rmw"
        return "load"

    def call(self, c):
        ref = c.referenced
        if ref is None or ref.kind != K.FUNCTION_DECL:
            return
        args = list(c.get_arguments())
        static = ref.storage_class == ci.StorageClass.STATIC or ref.linkage == ci.LinkageKind.INTERNAL
        n = len(list(ref.get_arguments()))
        for i, a in enumerate(args):
            if i >= n:
                break
            pt = canon(a.type)
            if pt.kind not in (TK.POINTER,) and not (pt.kind in ARRK):
                continue
            self.add_edge(self.pnode(ref.spelling, static, i) if not static else "P:%s:%s:%d" % (
                C.rel(ref.location.file.name) if ref.location.file else self.rel, ref.spelling, i), self.addr(a))

    def function(self, fd):
        if fd.location.file is None or fd.location.line in primer_lines(fd.location.file.name):
            return              # a layout primer of the `.fzgxpool` section: MWCC-only code that never runs
        self.fn = fd.spelling
        self.fn_file = C.rel(fd.location.file.name) or self.rel
        self.fn_static = fd.storage_class == ci.StorageClass.STATIC
        self.params = {(a.spelling, a.location.line, a.location.column): i for i, a in enumerate(fd.get_arguments())}
        body = [c for c in fd.get_children() if c.kind == K.COMPOUND_STMT]
        self.roles.clear()
        self.pending = []
        for b in body:
            self.walk(b, [fd])
        for (spec, off, sz, kind, signed, key, fn, line, file), _k in self.pending:
            ctx = "copy" if "use" not in self.roles.get(key, {"use"}) else "load"
            self.acc.setdefault((spec, off, sz, kind, signed, ctx, fn, line, file), None)
        self.fn = ""

    def global_decl(self, v, r):
        if not v.is_definition():
            return                  # a user's declaration is recorded when an access goes through it (`decls`)
        d = self.desc(v.type)
        key = self.okey(v)
        inited, init = (False, None)
        if d[0] != "X":
            inited, init = parse_init(v, d)
        self.objs[key] = {"name": v.spelling, "file": r, "line": v.location.line, "desc": d, "init": init, "inited": inited,
                          "const": canon(v.type).is_const_qualified(), "defn": True}
        # a global pointer initialised with an address (`static T *p = &obj;`)
        n = self.node_of(v)
        ch = kids(v)
        if n is not None and ch and v.is_definition():
            self.add_edge(n, self.addr(ch[-1]))


def file_scan(tu, path):
    me = C.rel(path)
    sc = Scan(me or path)
    if me is None:
        return sc.result()
    for k in tu.cursor.get_children():
        loc = k.location
        if loc.file is None:
            continue
        r = C.rel(loc.file.name)
        if r is None or r.startswith("build/"):
            continue
        if k.kind == K.VAR_DECL:
            if k.semantic_parent is not None and k.semantic_parent.kind == K.TRANSLATION_UNIT:
                try:
                    sc.global_decl(k, r)
                except Exception:      # noqa: BLE001 - one odd declaration must not end a 40-minute run: counted, listed in the summary line
                    sc.dropped["error"] += 1
        elif k.kind == K.FUNCTION_DECL and k.is_definition():
            try:
                sc.function(k)
            except Exception:          # noqa: BLE001
                sc.dropped["error"] += 1
                sc.fn = ""
    return sc.result()


def _result(self):
    return {"objs": self.objs, "decls": self.decls, "edges": sorted(self.edges, key=repr), "moving": sorted(self.moving),
            "acc": sorted(self.acc, key=repr), "dropped": dict(self.dropped)}


Scan.result = _result


# --- the merge -----------------------------------------------------------------------------------------------------------------------------------------
def load_triage(path):
    if not path or not Path(path).exists():
        return []
    out = json.loads(Path(path).read_text())
    for e in out:
        if not e.get("why"):
            sys.exit(f"{path}: an entry without `why`: {e}")
        if not any(k in e for k in ("file", "fn", "obj")):
            sys.exit(f"{path}: an entry that names no file, function or object: {e}")
    return out


def fmt_num(v, kind, size, signed=True):
    if v is None:
        return "?"
    if kind == "f":
        return "%.9g" % v
    return "0x%X" % (v & ((1 << (8 * size)) - 1)) if not signed or v < 0 else str(v)


def serial(v, d, big):
    """Bytes of the leaf value `v` (descriptor `d`) in one byte order, or None."""
    s = d[1]
    try:
        if d[0] == "F":
            if v is None:
                return None
            if s == 4:
                return struct.pack(">f" if big else "<f", v)
            if s == 8:
                return struct.pack(">d" if big else "<d", v)
            return None
        if v is None or isinstance(v, float):
            return None
        return (v & ((1 << (8 * s)) - 1)).to_bytes(s, "big" if big else "little")
    except (OverflowError, struct.error):
        return None


def leaves(d, init, lo, hi, base, path, out, cap=64):
    """Append (offset, descriptor, value, path) of the leaves of the object that overlap [lo, hi). A union member is reported as ("U")."""
    k = d[0]
    if base >= hi or base + max(d[1] if k != "A" else d[1] * d[2], 0) <= lo:
        return
    if len(out) > cap:
        return
    def member(i):
        if isinstance(init, tuple):
            return init[i] if i < len(init) else "Z"
        return "Z" if init == "Z" else None
    if k == "S":
        if d[3]:
            out.append((base, ("U", d[1]), None, path))
            return
        for i, (off, name, fd) in enumerate(d[2]):
            leaves(fd, member(i), lo, hi, base + off, path + ("." if path else "") + name, out, cap)
    elif k == "A":
        n, es, ed = d[1], d[2], d[3]
        first, last = max((lo - base) // es, 0), min((hi - base - 1) // es, n - 1)
        for i in range(first, last + 1):
            leaves(ed, member(i), lo, hi, base + i * es, "%s[%d]" % (path, i), out, cap)
    else:
        v = init
        if init == "Z":
            v = 0 if k == "I" else (0.0 if k == "F" else None)
        elif isinstance(init, (tuple, str)):
            v = None
        out.append((base, d, v, path))


def cover(desc, init, lo, hi):
    out = []
    leaves(desc, init, lo, hi, 0, "", out)
    return sorted(out, key=lambda x: x[0])


def judge(desc, init, off, size, kind, signed):
    """(class, covering leaves, retail value text, host value text, differ) or None when the access is fine or another audit's."""
    lv = cover(desc, init, off, off + size)
    if not lv:
        return ("hole",)
    if any(x[1][0] == "U" for x in lv):
        return ("union",)
    if any(x[1][0] in ("P", "L") for x in lv):
        return ("layout",)
    if any(x[1][0] == "X" for x in lv):
        return ("opaque",)
    if len(lv) == 1 and lv[0][0] == off and lv[0][1][1] == size:
        return None
    if all(x[1][1] == 1 for x in lv) and size > 1:
        return ("bytes",)
    cls = "F-split" if len(lv) == 1 and lv[0][0] <= off and off + size <= lv[0][0] + lv[0][1][1] else "F-join"
    # the bytes each side reads
    rb, hb = bytearray(), bytearray()
    known = True
    pos = off
    for lo_, ld, val, _p in lv:
        s0, s1 = lo_, lo_ + ld[1]
        if s0 > pos:
            rb += bytes(min(s0, off + size) - pos)
            hb += bytes(min(s0, off + size) - pos)
            pos = min(s0, off + size)
        be, le = serial(val, ld, True), serial(val, ld, False)
        if be is None or le is None:
            known = False
            pos = min(s1, off + size)
            continue
        a, b = max(pos, s0) - s0, min(off + size, s1) - s0
        rb += be[a:b]
        hb += le[a:b]
        pos = min(s1, off + size)
    if pos < off + size and known:
        rb += bytes(off + size - pos)
        hb += bytes(off + size - pos)
    if not known or len(rb) != size:
        return (cls, lv, None, None, None)
    rv, hv = bytes(rb), bytes(hb)

    def read(b, big):
        if kind == "f":
            fm = (">" if big else "<") + ("f" if size == 4 else "d")
            return "%.9g" % struct.unpack(fm, b)[0] if size in (4, 8) else None
        v = int.from_bytes(b, "big" if big else "little", signed=signed)
        return str(v) if abs(v) < 1 << 16 else "0x%X" % (v & ((1 << (8 * size)) - 1))
    same = int.from_bytes(rv, "big") == int.from_bytes(hv, "little")
    return (cls, lv, read(rv, True), read(hv, False), not same)


def plain_ints(d):
    """The object is an integer, or an array of them (no record, no float): the bytes-in-words audits of byteorder_audit.py judge these."""
    while d[0] == "A":
        d = d[3]
    return d[0] == "I"


def span_path(lv):
    a, b = lv[0][3], lv[-1][3]
    return a if a == b else "%s+%s" % (a, b)


def type_name(kind, size, signed):
    return {("f", 4): "f32", ("f", 8): "f64"}.get((kind, size)) or ("%s%d" % ("s" if signed else "u", 8 * size))


def leaf_name(d):
    return {("F", 4): "f32", ("F", 8): "f64"}.get((d[0], d[1])) or ("%s%d" % ("s" if len(d) > 2 and d[2] else "u", 8 * d[1]))


def main():
    argv = sys.argv[1:]
    pos = _only.positional(sys.argv)
    only = _only.value(argv)
    files = [str(C.ROOT / f) for f in C.source_files(_only.read_all(argv), data=True)]
    if "--scope" in argv:
        subs = argv[argv.index("--scope") + 1].split(",")
        files = [f for f in files if any(s in f for s in subs)]
        print("f64view_audit: --scope parses %d file(s) only: the rows of the whole tree may differ" % len(files), file=sys.stderr)
    if pos:
        known = [f for f in files if any(f.endswith(p) for p in pos)]
        files = known + [str((C.ROOT / p).resolve()) for p in pos if not any(f.endswith(p) for f in known)]
    if opt("--from-raw"):
        results = pickle.loads(Path(opt("--from-raw")).read_bytes())
    else:
        results = list(C.scan(files, file_scan, label="files", cache=True, salt=sorted(safe_macros())))
        if opt("--raw"):
            Path(opt("--raw")).write_bytes(pickle.dumps(results))
    objs, decls = {}, {}
    edges, moving, accs = set(), set(), set()
    dropped = defaultdict(int)
    for r in results:
        for key, o in r["objs"].items():
            old = objs.get(key)
            if old is None or (o["defn"] and (not old["defn"] or (o["init"] is not None and old["init"] is None))):
                objs[key] = o
        for key, d in r["decls"].items():
            if d is not None and (key not in decls or (d[1] if len(d) > 1 else 0) > (decls[key][1] if len(decls[key]) > 1 else 0)):
                decls[key] = d
        edges.update(tuple(e) if not isinstance(e, tuple) else e for e in r["edges"])
        moving.update(r["moving"])
        accs.update(r["acc"])
        for w, n in r["dropped"].items():
            dropped[w] += n
    # a pointer node's possible (object, offset)
    res = defaultdict(dict)        # node -> {(obj, off): (hops, taint)}
    succ = defaultdict(list)
    q = deque()
    for dst, s, off, tn in sorted(edges, key=repr):
        if s[0] == "O":
            if (s[1], off) not in res[dst]:
                res[dst][(s[1], off)] = (0, tn)
                q.append((dst, s[1], off))
        else:
            succ[s[1]].append((dst, off, tn))
    while q:
        n, o, off = q.popleft()
        if n in moving:
            continue
        hops, tn = res[n][(o, off)]
        for dst, doff, dtn in succ.get(n, ()):
            no = off + doff
            if no < 0 or no > MAXOFF or len(res[dst]) >= MAXRES or (o, no) in res[dst]:
                continue
            res[dst][(o, no)] = (hops + (1 if dst.startswith("P:") else 0), tn or dtn)
            q.append((dst, o, no))
    triage = [] if "--no-triage" in argv else load_triage(opt("--triage", str(TRIAGE)))
    rows = {}
    counts = defaultdict(int)
    n_acc = 0
    for (spec, off, size, kind, signed, ctx, fn, line, file) in accs:
        n_acc += 1
        if spec[0] == "O":
            targets = [(spec[1], off, 0, False)]
        else:
            if spec[1] in moving:
                counts["moving"] += 1
                continue
            targets = [(o, ooff + off, h, tn) for (o, ooff), (h, tn) in res.get(spec[1], {}).items()]
            if not targets:
                counts["unresolved"] += 1
                continue
        for okey_, o, hops, tn in targets:
            if tn:
                counts["layout"] += 1
                continue
            ob = objs.get(okey_)
            if ob is None:
                d0 = decls.get(okey_)
                if d0 is None:
                    counts["no layout"] += 1
                    continue
                ob = {"name": okey_.split(":")[-1], "file": "", "desc": d0, "init": None, "inited": False, "const": False, "defn": False, "line": 0}
            if first_ptr(ob["desc"]) <= o:
                counts["layout"] += 1
                continue
            if o < 0 or o + size > (ob["desc"][1] if ob["desc"][0] != "A" else ob["desc"][1] * ob["desc"][2]):
                counts["out of bounds"] += 1
                continue
            j = judge(ob["desc"], ob["init"], o, size, kind, signed)
            if j is None:
                continue
            if len(j) > 1 and plain_ints(ob["desc"]) and all(x[1][0] == "I" for x in j[1]):
                counts["plain integer object"] += 1       # a word / halfword table read through another width: byteorder B-text / B-word / B-int-view / B-bytes
                continue
            if len(j) == 1:
                counts[j[0]] += 1
                continue
            cls, lv, rv, hv, differ = j
            leaf = span_path(lv)
            key = (file, fn, ob["name"], leaf, cls)
            row = rows.get(key)
            if row is None:
                row = rows[key] = {"cls": cls, "file": file, "fn": fn, "obj": ob["name"], "leaf": leaf, "leaf_type": leaf_name(lv[0][1]), "views": {},
                                   "line": line, "hops": hops, "inited": ob["inited"] or ob["init"] is not None, "ncand": 1, "const": ob["const"], "defn": ob["defn"],
                                   "known": rv is not None, "differ": False, "stores": 0, "copies": 0, "n": 0, "why": None}
            row["views"].setdefault(type_name(kind, size, signed), []).append((o, ctx, line, rv, hv))
            row["hops"] = min(row["hops"], hops)
            row["ncand"] = max(row["ncand"], len(targets))
            row["line"] = min(row["line"], line)
            row["known"] &= rv is not None
            row["differ"] |= bool(differ)
            row["stores"] += ctx in ("store", "rmw")
            row["copies"] += ctx == "copy"
            row["n"] += 1
    out = []
    rk = {"high": 0, "med": 1, "low": 2, "triaged": 3}
    for key, r in sorted(rows.items(), key=lambda kv: (kv[0][0], kv[0][1], kv[0][2], kv[0][3])):
        if r["copies"] == r["n"]:
            rank = "low"                    # every access moves the number to another place unchanged: the bytes are kept
        elif r["known"] and not r["differ"]:
            rank = "low"                    # the two sides read the same bits
        elif not r["inited"] and not r["const"]:
            rank = "low"                    # no initialiser: written at run time, by views this audit does not pair
        elif r["known"] and not r["stores"] and (r["hops"] == 0 or r["ncand"] == 1):
            rank = "high"
        else:
            rank = "med"                    # a store, an unknown leaf, or a callee's parameter that several callers feed
        why = next((t["why"] for t in triage if t.get("file", r["file"]) == r["file"] and t.get("fn", r["fn"]) == r["fn"]
                    and t.get("class", r["cls"]) == r["cls"] and t.get("obj", r["obj"]) == r["obj"] and t.get("leaf", r["leaf"]) == r["leaf"]), None)
        r["rank"] = "triaged" if why else rank
        r["was"] = rank
        r["why"] = why
        names = sorted(r["views"])
        r["vtypes"] = names
        detail = []
        for nm in names:
            for (o, ctx, rv, hv) in sorted({(o, ctx, rv, hv) for (o, ctx, _l, rv, hv) in r["views"][nm]}, key=lambda x: (x[0], x[1])):
                detail.append("%s at +0x%X%s" % (nm, o, "" if rv is None else " retail %s, host %s" % (rv, hv)) + ("" if ctx == "load" else " (%s)" % ctx))
        r["detail"] = "; ".join(detail[:12]) + (" ..." if len(detail) > 12 else "")
        r["msg"] = "`%s` %s %s `%s`" % (r["obj"], "/".join(names), "in %s" % r["leaf_type"] if r["cls"] == "F-split" else "over", r["leaf"])
        r["views"] = {k: sorted(set(v)) for k, v in r["views"].items()}
        out.append(r)
    out.sort(key=lambda r: (rk[r["rank"]], r["file"], r["line"], r["fn"]))
    if only:
        out = [r for r in out if _only.keep(only, r["file"], r["fn"], r["obj"])]
    if pos:
        want = _only.rels(pos)
        out = [r for r in out if _only.listed(r["file"], want)]
    show = [r for r in out if r["rank"] in ("high", "med") or "--all" in argv]
    for r in show:
        print("[%s] %s %s:%d %s: %s <- %s%s%s" % (
            r["rank"].upper(), r["cls"], r["file"], r["line"], r["fn"], r["msg"], r["detail"],
            " via a call parameter" if r["hops"] else "", "\n    why: " + r["why"] if r["why"] else ""))
    cnt = {k: sum(1 for r in out if r["rank"] == k) for k in rk}
    print("%d row(s): %d high, %d med, %d low, %d triaged; %d object(s), %d access(es) with an address, %d pointer node(s) resolved; left out: %s" % (
        len(out), cnt["high"], cnt["med"], cnt["low"], cnt["triaged"], len(objs), n_acc, sum(1 for v in res.values() if v),
        ", ".join("%d %s" % (n, w) for w, n in sorted((w, counts.get(w, 0) + dropped.get(w, 0)) for w in set(counts) | set(dropped))) or "nothing"))
    if "--json" in argv:
        Path(opt("--json")).write_text(json.dumps(out, indent=1))
    return 1 if "--check" in argv and (cnt["high"] or cnt["med"]) else 0


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


if __name__ == "__main__":
    sys.exit(main())
