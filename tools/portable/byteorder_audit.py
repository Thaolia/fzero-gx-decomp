#!/usr/bin/env python3
"""Audit: retail big-endian bytes read by the host with another width or type (little-endian AArch64 port).

The sources are also compiled for a little-endian host. Retail data that was copied into the sources as
numbers (`0x57494E4E`, `0x000000FF`, a pair of s16 packed in a word, the halves of a double) keeps the
*numeric* value on the host, so any read that sees the same storage as bytes, halfwords, a byte-colour
structure, a double, or any other width, gets different values than the console did (M-081, M-084, M-090,
colour sweeps 737fdcc/4db292c, title curve tables, f64 pool pairs, CreditRecord s16 pairs). The opposite
direction exists too: data already written in retail byte order (`FZGX_BE32_WORD(0x..)`) read as a number.

One libclang parse per file (aarch64 host flags, no `__MWERKS__`, like the other tools), then a merge by
USR over every file scanned (definitions, views and reads live in different files). Findings:

  B-text      a 4-byte integer object initialised by plain numbers, at least one of which decodes as text
              (printable ASCII + NUL), read through a narrower view (`(char *)obj`, `*(u8 *)&obj`, an argument
              converted to `char *`/`u8 *`, a union member of a narrower element type, a byte-colour struct)
  B-text-def  the definition alone: two or more words of text kept as numbers in a 4-byte integer object, with no
              narrow view found (read by offset arithmetic or another route; M-084's `lbl_1_data_2CC30`)
  B-word      the same with words that are not text (colours 0xRRGGBBAA, packed s16 pairs, ...). Words equal to
              their byte reversal (0, 0x01010101, 0xAABBBBAA) are harmless and ignored
  B-wrapped   an object initialised with `FZGX_BE32_WORD` (retail byte order) used as a number: `*(u32 *)&x`
              (deref), arithmetic/comparison/shift (arith), also through a local copy (`c = rodata_word; ...
              *(u32 *)&c`: the ghost.c regression of 4db292c); plain copies are fine and a by-value call
              argument is `info`
  B-int-view  a 4-byte integer object viewed as bytes or as a byte structure (`*(FontColor *)&flags`, font.c
              fn_1_49B70): `high` when the object is assigned a number built with shifts/or (0xRRGGBBAA made
              by arithmetic), `info` otherwise (buffers, words copied from bytes: the byte order is kept)
  B-bytes     an initialised u8/char/s16 object read through a wider type (`*(f32 *)&u8tbl[4]`,
              `(u32 *)bytes`); FZGX_BE*_LOAD expands to a `const void *` call on the host and is not a view
  B-f64pair   a double read from 4-byte words (`*(f64 *)&tbl[k]`, `(f64 *)words`) without FZGX_F64_PAIR
  B-f64split  the words of a double read through `int`/`u32`/`s16` views (`*(int *)&d`, `((u32 *)&d)[1]`)
              without FZGX_F64_HI/LO/TOP16
  B-argview   the address of a 4-byte integer object (or of byte data) passed to a function whose *definition* takes
              a byte-colour/narrow pointer (or the reverse), the call site's declaration saying otherwise
              (alloc_b.c: `extern void fn_8006CDFC(u32 *)` against `fn_8006CDFC(GXColor *)`)
  B-f64union  a union of a double and a word array/struct (`.hi/.lo`, `u32 w[2]`) other than FzgxF64Words
  D-model     big-endian GMA model data used natively (a1646b47/7e955c43: accessory.c, bg_cas_d.c, bg_san.c, cloth.c).
              Model pointers are the results of fn_80077B14/fn_80077B64 (MODEL_SEEDS), the variables passed to them,
              and what is derived from those (flow-insensitive, per function). Reported: reads (`high`) and stores
              (`medium`) of 2+ byte numbers through them, copies of records holding numbers (`medium`), and the
              pointer handed to a vector/matrix helper (`mathutil_*`, `fn_8006E*`, any callee taking a Vec3/f32
              pointer; `high`) without FZGX_BE*/a `*_model` wrapper. False-positive classes: a model pointer
              the loader already converted (host-order copy in a scratch buffer), callees not defined here that
              convert inside (not visible), model buffers reached by another route (missed).
              Sources added in r140 (e59eb311: objput.c, bg_common.c, burner.c): the results of fn_80071268,
              fn_1_D3768, fn_1_D3A4C (MODEL_RESULTS: full D-model checks), and weaker GCMF sources: the result
              of FZGX_MMU_ADDR over a 32-bit handle load (`FZGX_MMU_ADDR(*(u32 *)(table + k))`, a model-table
              entry or handle) and any pointer to a record shaped like a GCMF header (3 floats at +8 and a
              float at +0x14 and 16-bit counts at +0x1A/+0x1C: objput.c's ObjPutObject). For the weak sources only the header
              fields are judged: for a shaped record view +4 (flags), +8/+0xC/+0x10 (centre), +0x14 (radius),
              +0x18/+0x1A/+0x1C (counts); for an MMU handle only the float centre (+8) and radius (+0x14), since a
              handle's target is not known to be a model (CarBody, ColiSub54 have their own fields at +4..+0x1C):
              native reads (`high`) or stores (`medium`), whether through
              `*(f32 *)(m + 0x14)`, a typed member (`obj->radius`) or a record copy of the centre, and the
              centre address (`&obj->pos`, `m + 8`) passed to a callee not wrapped by FZGX_BE*/GCMF_*/*_model.
              Weak-source false positives: a handle load whose target is not a GCMF model (a texture object,
              car data) accessed at an offset that happens to be a header offset; a header-shaped record that is
              not a model; a callee defined elsewhere that converts the centre itself.

  D-file      multi-byte numbers (2- and 4-byte integers, floats) read natively through pointers into buffers filled
              from the disc (M-111's sasnd banks, r140's MPEG streams). Sources: the destination argument of
              DVDRead*/ARStartDMA (DISC_LOADERS) and of every function that passes a byte/void pointer parameter on
              to one (found by the merge: avfile.c's readers, fn_80006354...), followed through assignments (both
              ways for the buffer itself, forwards for what is derived from it), struct members and globals, returns
              of functions, `memcpy`-like copies and, `--disc-hops` (one) call deep, into callee parameters. A read
              is `p[i]`, `*p`, `p->f`, `s.f` or a cast view through such a pointer, not under FZGX_BE*/swap helpers
              and not its address taken. `high`: the buffer is reached without crossing a call; `medium`: one call
              deep, or a weak source: a byte/void pointer parameter or a pointer cast `(u32 *)bytes` that the
              function walks (`*p++`, `p += 4`) and reads through (bit-stream readers: mpv_dec.c, mps_dec.c, whose
              stream comes from the Sofdec chunk interface, not from a visible disc read). Suppressed: buffers that a
              host pass converts in place (a store whose value is a call/shift over a read of the same buffer, a
              call to a swap/endian helper on it, or a callee that does so to its parameter), 8-byte integers
              (pointer slots), the boot FST read (DVDReadAbsAsyncForBS). False positives: flow-insensitive reuse of
              one variable for a buffer and an unrelated record (load.c's `file`), loaders whose data is already
              host order (memory-card data written by the port), retail-only code (OSReboot.c, OSLink.c), weak
              sources that are plain struct views of `void *` (offsets from an untyped base: lp64_audit's
              A/C-infer classes). Missed: reads through a pointer loaded from raw offsets (`*(u8 **)(base + k)`),
              through the result of a call (`*fn(...)`), two-level pointers (`(*words)[0]`), and 2+ calls deep.

  D-blob      (r780) the compile-time twin of D-file: a table of 1- or 2-byte integers initialised in disc byte order (`const u8
              t[] = {0x12, 0x34, ...}`, a retail `.rodata`/`.data` object: the blobword_audit.py byte-array objects whose aligned
              groups change value when byte-swapped) read natively as 2/4-byte integers or floats through a pointer that
              W-cast / B-bytes cannot follow because the view is not in the expression: a pointer variable (local, global, record
              member; `const void *p = t; ((u32 *)p)[i]`), an element of a pointer table (`{t_a, t_b}`, `(uptr)t_a`), a returned
              pointer, a `const void *` parameter the callee reads wider (`--disc-hops`, default one call deep), a cast to a record
              with f32 members (`r->x`). The flow is D-file's (assignments, initialisers, returns, memcpy-like copies, parameters),
              forwards from the tables only. Silent: the table converted in place (a call to a `*to_host*` / `bswap*` function or an
              in-place `p[i] = f(p[i])` store on it, on a pointer derived from it, or on a callee's parameter it reaches), reads
              through FZGX_BE*_LOAD (a function call on the host), byte reads, `memcpy` into a byte buffer, tables whose groups are
              palindromes, tables of host numbers (`u32` initialisers), and a read that names the table itself (W-cast / B-bytes).
              `high` = no call crossed, `medium` = one call deep. The message names the reader's side (`w <- p`), the evidence the table.
              False positives: one pointer variable reused for a table and for an unrelated buffer (flow-insensitive), a callee that
              takes the table through a `void *` it only forwards, a table the host converts through a route the audit does not see
              (a conversion function not named like one). Missed: records with byte members (`{u32 a; u8 pad[N];}` objects:
              a typed read of their own members cannot be told from a native read of bytes; W-cast sees the direct casts), a record
              copied by value out of the table (`FxRec v = *r;` then `v.x`), pointers loaded from raw offsets, two calls deep.
              `--no-blob` skips it. Fixture: tools/portable/byteshapes_fixture.c, `byteshapes_check.py`.
              An object defined in several files (the USA unit and each PAL fragment) is the LONGEST definition, not their concatenation (r820: a 3x table
              made a read at 0xB8 of the 0xA8-byte customize `lbl_3_data_0` fall "inside" it).

Disc data read natively through pointers into loaded files is also the D check of lp64_audit.py (not repeated).
Each finding carries `sev`: `high` (initialiser evidence for the object, or a double split read), `medium`
(plausible, weaker evidence) or `info` (a store through the view, copies of unknown data). `--min-sev` filters.
Sites whose source line mentions FZGX_F64_/FzgxF64Words/FZGX_BE*/FONT_COLOR_* (or a macro defined over them,
`#define __HI(x) FZGX_F64_HI(x)`) are skipped, as are raw `*(T *)a = *(T *)b;` copies, and
anything under `#ifdef __MWERKS__` (the host never sees it). Initialiser words are the plain numbers of
the definitions the host compiles; a 4-byte word read narrow through a pointer variable follows
`p = obj` / `p = &obj[k]` assignments, and a local copy follows `local = obj` (flow-insensitive). A view that
starts at the object's address judges only its first initialiser word. Initialisers over 256 KB (scaffold
copies of whole data sections) are skipped and counted; at most 4096 leaves per object are read.

  python3 tools/portable/byteorder_audit.py [--only SUBSTR] [--files F.c ...] [--include-dir D] [--jobs N]
        [--min-sev high|medium|info] [--list] [--json OUT.json] [--md OUT.md]
        (D-file, D-blob: `--disc-hops N` calls followed into parameters, default 1; `--no-disc` skips D-file, `--no-blob` D-blob)

`--files` scans exactly those files (scratch copies of old sources) instead of the units of the build;
`--include-dir` puts a directory ahead of include/ (old copies of headers, quoted includes).
`--only` keeps the findings whose file or symbol contains SUBSTR. Exit status is 0.
"""
import collections
import json
import math
import linecache
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import _clang as C  # noqa: E402

ci = C.ci
K = C.K
TK = ci.TypeKind
INTKINDS = {TK.INT, TK.UINT, TK.SHORT, TK.USHORT, TK.CHAR_S, TK.SCHAR, TK.UCHAR, TK.CHAR_U, TK.LONG, TK.ULONG,
            TK.LONGLONG, TK.ULONGLONG, TK.ENUM, TK.BOOL}
FLOATKINDS = {TK.FLOAT, TK.DOUBLE, TK.LONGDOUBLE}
ARRKINDS = (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY)
MAX_VAR_BYTES = 262144      # larger initialisers (scaffold copies of whole data sections) are skipped
LEAF_CAP = 4096
HOSTADJ = ("FZGX_U8_", "FZGX_S16_", "FZGX_BE")      # an initialiser leaf spelt with one of these is already in host order for its reader
BVAL_CAP = 4096             # initialiser values kept per 1/2-byte integer object (D-blob: is the table disc-order data)
SAFE_BODY = re.compile(r"FZGX_F64_|FzgxF64Words|FZGX_BE\d*_|FZGX_BE_F32|FONT_COLOR_")
SKIP_LINE = re.compile(SAFE_BODY.pattern)      # rebuilt by safe_macros() with the macros defined over those helpers
ASSIGN = ci.BinaryOperator.Assign
SAFE_NAMES = set()            # macros defined over the host-correct helpers (set by main before the scan)


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


def canon(t):
    return t.get_canonical()


def size(t):
    try:
        s = canon(t).get_size()
    except Exception:
        return -1
    return s if s > 0 else -1


def strip_arr(t):
    t = canon(t)
    while t.kind in ARRKINDS:
        t = canon(t.element_type)
    return t


def byteish(t):
    """A 1-byte integer, or a record made only of those (GXColor, FontColor, Color)."""
    t = strip_arr(t)
    if t.kind in INTKINDS:
        return size(t) == 1
    if t.kind == TK.RECORD:
        flds = list(t.get_fields())
        return bool(flds) and all(byteish(f.type) for f in flds)
    return False


def has_subword(t):
    t = strip_arr(t)
    if t.kind == TK.RECORD:
        return any(has_subword(f.type) for f in t.get_fields())
    return t.kind in INTKINDS and size(t) in (1, 2)


def unit(t):
    """(size, class) of a scalar view/element; class in int, float, bytes, ptr, other."""
    t = strip_arr(t)
    if t.kind in INTKINDS:
        return size(t), "int"
    if t.kind in FLOATKINDS:
        return size(t), "float"
    if t.kind == TK.POINTER:
        return size(t), "ptr"
    if t.kind == TK.RECORD and byteish(t):
        return 1, "bytes"
    return size(t), "other"


def key_of_decl(d):
    usr = d.get_usr() or f"{d.location.file}:{d.location.line}:{d.spelling}"
    return ("f:" if d.kind == K.FIELD_DECL else "v:") + usr


def kids(c):
    return [k for k in c.get_children() if k.kind != K.TYPE_REF]


def strip_all(c):
    """Parentheses, implicit casts and C casts down to the operand."""
    while c is not None and c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
        k = kids(c)
        if len(k) != 1:
            break
        c = k[0]
    return c


def is_addr(n):
    k = kids(n)
    return len(k) == 1 and canon(n.type).kind == TK.POINTER and canon(n.type).get_pointee() == canon(k[0].type)


def is_deref(n):
    k = kids(n)
    if len(k) != 1:
        return False
    ct = canon(k[0].type)
    if ct.kind == TK.POINTER:
        return ct.get_pointee() == canon(n.type)
    return ct.kind in ARRKINDS and canon(ct.element_type) == canon(n.type)


def root_key(e):
    """(key, name, is_local) of the object an lvalue expression names, else None."""
    e = strip_all(e)
    if e is None:
        return None
    if e.kind == K.DECL_REF_EXPR:
        r = e.referenced
        if r is not None and r.kind in (K.VAR_DECL, K.PARM_DECL):
            loc = r.kind == K.PARM_DECL or (r.semantic_parent is not None and
                                            r.semantic_parent.kind in (K.FUNCTION_DECL, K.COMPOUND_STMT) and
                                            r.storage_class != ci.StorageClass.STATIC)
            return key_of_decl(r), r.spelling, loc
        return None
    if e.kind == K.MEMBER_REF_EXPR:
        r = e.referenced
        if r is None or r.kind != K.FIELD_DECL:
            return None
        if r.semantic_parent is not None and r.semantic_parent.kind == K.UNION_DECL:
            k = kids(e)
            if k and canon(k[0].type).kind == TK.RECORD:
                base = root_key(k[0])      # the members of a union overlay one object: name the object
                if base:
                    return base
        return key_of_decl(r), r.spelling, False
    if e.kind == K.ARRAY_SUBSCRIPT_EXPR:
        k = kids(e)
        return root_key(k[0]) if k else None
    if e.kind == K.UNARY_OPERATOR and is_deref(e):
        k = kids(e)
        return root_key(k[0]) if k else None
    return None


def ptr_base(e):
    """Origin of a pointer expression: (key, name, local, element type, via pointer variable, at first element)
    or None. The last item is False once arithmetic or an index may have moved the pointer."""
    e = strip_all(e)
    if e is None:
        return None
    if e.kind == K.UNARY_OPERATOR and is_addr(e):
        o = strip_all(kids(e)[0])
        rk = root_key(o)
        if not rk:
            return None
        return rk + (o.type, False, o.kind != K.ARRAY_SUBSCRIPT_EXPR)
    if e.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR):
        t = canon(e.type)
        rk = root_key(e)
        if rk is None:
            return None
        if t.kind in ARRKINDS:
            return rk + (t.element_type, False, True)
        if t.kind == TK.POINTER and e.kind == K.DECL_REF_EXPR:
            return rk + (t.get_pointee(), True, False)
        return None
    if e.kind == K.BINARY_OPERATOR:
        for a in kids(e):
            if canon(a.type).kind in (TK.POINTER,) + ARRKINDS:
                r = ptr_base(a)
                return r[:5] + (False,) if r else None
    return None


def int4(t):
    t = canon(t)
    return t.kind in INTKINDS and t.kind != TK.ENUM and size(t) == 4


_src = {}


def leaf_tokens(leaf):
    """Token spellings of a leaf, from its source text (libclang tokenising per leaf is quadratic)."""
    f = leaf.extent.start.file
    if f is None:
        return []
    if f.name not in _src:
        _src[f.name] = Path(f.name).read_bytes()
    txt = _src[f.name][leaf.extent.start.offset:leaf.extent.end.offset].decode("latin-1")
    return re.findall(r"[A-Za-z_]\w*|0[xX][0-9a-fA-F]+[uUlL]*|\d+[uUlL]*|\S", txt)


def macro_head(leaf):
    """[name] of the macro whose expansion made this leaf (libclang gives such a leaf an empty extent at the macro call), else []."""
    f = leaf.extent.start.file
    if f is None:
        return []
    if f.name not in _src:
        _src[f.name] = Path(f.name).read_bytes()
    m = re.match(rb"[A-Za-z_]\w*", _src[f.name][leaf.extent.start.offset:leaf.extent.start.offset + 64])
    return [m.group(0).decode("latin-1")] if m else []


def literal_value(leaf):
    """(wrapped, value or None) of an initialiser leaf, read from its tokens."""
    toks = leaf_tokens(leaf)
    if "FZGX_BE32_WORD" in toks or any(t in SAFE_NAMES for t in toks):    # TITLE_TEXT_WORD(0x..) and the like
        return True, None
    s = [t for t in toks if t not in ("(", ")")]
    neg = False
    if s and s[0] == "-":
        neg, s = True, s[1:]
    if len(s) == 1:
        m = re.fullmatch(r"(0[xX][0-9a-fA-F]+|\d+)[uUlL]*", s[0])
        if m:
            txt = m.group(1)
            v = int(txt, 16) if txt[:2].lower() == "0x" else int(txt, 10)
            return False, ((-v) if neg else v) & 0xFFFFFFFF
    return False, None


class Defs:
    """Initialiser leaves of the definitions of one file, keyed by object."""

    def __init__(self):
        self.o = {}
        self.n = 0
        self.owner = ""
        self.var = ""
        self.vars = {}

    def leaf(self, key, name, fl, esz, cls, wrapped, value, nonzero, bval=None, hostadj=False):
        self.n += 1
        if self.var:
            v = self.vars.setdefault(self.var, {"key": self.var, "name": self.owner, "file": fl[0], "line": fl[1],
                                                "words": [], "wrapped": False})
            if cls == "int" and esz == 4:
                if wrapped:
                    v["wrapped"] = True
                elif value is not None and len(v["words"]) < 256:
                    v["words"].append(value)
        d = self.o.setdefault(key, {"name": name, "file": fl[0], "line": fl[1], "esz": esz, "cls": cls,
                                    "words": [], "wrapped": False, "data": False, "owner": self.owner,
                                    "first": (wrapped, value), "bvals": [], "hostadj": False})
        d["hostadj"] |= hostadj
        if esz in (1, 2) and cls == "int" and len(d["bvals"]) < BVAL_CAP:
            d["bvals"].append(bval)
        if cls == "int" and esz == 4:
            if wrapped:
                d["wrapped"] = True
            elif value is not None and len(d["words"]) < 64:
                d["words"].append(value)
        if nonzero:
            d["data"] = True


def field_key(f, key, name):
    """Leaves under a union stay on the variable: its members overlay one storage."""
    if f.semantic_parent is not None and f.semantic_parent.kind == K.UNION_DECL and key.startswith("v:"):
        return key, name
    return key_of_decl(f), f.spelling


def consume(defs, src, t, key, name, fl):
    """Take the initialiser(s) of one object of type `t` from `src` (a list used as a queue, brace elision)."""
    t = canon(t)
    if not src or defs.n > LEAF_CAP:
        return False
    node = src[0]
    nd = node if node.kind == K.INIT_LIST_EXPR else strip_all(node)
    if t.kind in ARRKINDS + (TK.RECORD,):
        et = t.element_type if t.kind in ARRKINDS else None
        if et is not None and nd is not None and nd.kind == K.STRING_LITERAL:
            src.pop(0)
            u = unit(et)
            defs.leaf(key, name, fl, u[0], u[1], False, None, True)
            return True
        if nd is not None and nd.kind == K.INIT_LIST_EXPR:
            src.pop(0)
            sub = kids(nd)
        else:
            sub = src                                    # brace elision: members come from the same list
        if t.kind == TK.RECORD:
            for f in t.get_fields():
                fk, fn = field_key(f, key, name)
                if not consume(defs, sub, f.type, fk, fn, fl):
                    break
        else:
            n = t.element_count if t.kind == TK.CONSTANTARRAY else 1 << 30
            i = 0
            while i < n and consume(defs, sub, et, key, name, fl):
                i += 1
        return True
    src.pop(0)
    if nd is not None and nd.kind == K.INIT_LIST_EXPR:
        k = kids(nd)
        nd = strip_all(k[0]) if k else None
        if nd is None:
            return True
    u = unit(t)
    wrapped, val = (False, None)
    bval, hostadj = None, False
    if u[1] == "int" and u[0] == 4:
        wrapped, val = literal_value(nd)
    elif u[1] == "int" and u[0] in (1, 2):
        bval = literal_value(nd)[1]
        if bval is not None:
            bval &= (1 << (8 * u[0])) - 1
        hostadj = any(t.startswith(HOSTADJ) for t in (leaf_tokens(nd) or macro_head(nd)))      # FZGX_U8_PAIR(S)/QUAD, FZGX_S16_PAIR: written for the typed read
    defs.leaf(key, name, fl, u[0], u[1], wrapped, val, not (val == 0 and not wrapped), bval, hostadj)
    return True


def primer_lines(path):
    """Lines of functions placed in the `.fzgxpool` section: layout primers that never run."""
    cur, out = False, set()
    for n, ln in enumerate(Path(path).read_text(errors="replace").split("\n"), 1):
        m = re.match(r'\s*#\s*pragma\s+section\s+code_type\s+"([^"]*)"', ln)
        if m:
            cur = m.group(1) == ".fzgxpool"
        if cur or ".fzgxpool" in ln:
            out.add(n)
    return out


MODEL_SEEDS = {"fn_80077B14", "fn_80077B64"}     # GMA model: vertex array / vertex count pointer (the callers' `model`)
# Calls whose result is a GCMF/GMA model address (r135: mdlload's loaders and the model-table lookup).
MODEL_RESULTS = {"fn_80071268", "fn_1_D3768", "fn_1_D3A4C"}
MMU_CALL = "fzgx_platform_mmu_address"          # what FZGX_MMU_ADDR expands to outside MWCC
# GCMF header fields read natively by culling/order-table code: +4 flags, +8 centre (3 floats), +0x14 radius,
# +0x18/+0x1A/+0x1C counts (include/gcmf_be.h, FZGX_BE*_LOAD).
GCMF_HDR = {4: "flags", 8: "centre.x", 0xC: "centre.y", 0x10: "centre.z", 0x14: "radius",
            0x18: "count_18", 0x1A: "count_1A", 0x1C: "count_1C"}
MODEL_HELPER = re.compile(r"^(mathutil_\w+|fn_8006E\w*|lbl_8006E\w*|PSVEC\w*|PSMTX\w*|VEC\w*|MTX\w*)$")
ARITH = {ci.BinaryOperator.Add, ci.BinaryOperator.Sub}
ASSIGNS = {ci.BinaryOperator.Assign, ci.BinaryOperator.AddAssign, ci.BinaryOperator.SubAssign,
           ci.BinaryOperator.OrAssign, ci.BinaryOperator.AndAssign, ci.BinaryOperator.XorAssign,
           ci.BinaryOperator.ShlAssign, ci.BinaryOperator.ShrAssign, ci.BinaryOperator.MulAssign,
           ci.BinaryOperator.DivAssign}


def wide_record(t):
    """A record with a float or a 2+ byte integer member (a copy of it moves host-order numbers)."""
    t = strip_arr(t)
    if t.kind == TK.RECORD:
        return any(wide_record(f.type) for f in t.get_fields())
    return (t.kind in INTKINDS and size(t) >= 2) or t.kind in FLOATKINDS


def model_scan(tu, path, pool_lines):
    """D-model: per function, a flow-insensitive taint of the pointers that reach a GMA model buffer
    (the result of fn_80077B14/fn_80077B64, a variable passed to them as the model handle, and what is
    derived from those by assignment, `+`/`-`, casts, `&p->m`, `p[i]`). Findings are reads and stores of
    2+ byte numbers through such a pointer, copies of records holding numbers, and calls that hand the
    model pointer to a vector/matrix helper (read host-order floats) -- all without FZGX_BE*."""
    found = []
    ctx = {}
    shape_cache = {}

    def line_of(n):
        l = n.location
        return (str(l.file) if l.file else "?", l.line)

    def text_at(f, ln):
        ls = linecache.getlines(f)
        return ls[ln - 1] if 0 < ln <= len(ls) else ""

    def fieldoff(f):
        try:
            return f.get_field_offsetof() // 8
        except Exception:
            return None

    def shaped(t):
        """A pointer to a record laid out like a GCMF header: floats at +8/+0xC/+0x10, a float at +0x14
        and 16-bit counts at +0x1A/+0x1C (leaf offsets, nested members and arrays included)."""
        t = canon(t)
        if t.kind != TK.POINTER:
            return False
        r = canon(t.get_pointee())
        if r.kind != TK.RECORD:
            return False
        if r.spelling not in shape_cache:
            leaves = {}

            def flat(rt, base):
                for f in rt.get_fields():
                    o = fieldoff(f)
                    ft = canon(f.type)
                    if o is None:
                        continue
                    if ft.kind == TK.RECORD:
                        flat(ft, base + o)
                    elif ft.kind in ARRKINDS and canon(ft.element_type).kind in FLOATKINDS:
                        es = size(ft.element_type)
                        for i in range(max(ft.get_array_size(), 0)):
                            leaves[base + o + i * es] = ft.element_type
                    else:
                        leaves[base + o] = ft
            flat(r, 0)
            vec = all(leaves.get(o) is not None and canon(leaves[o]).kind == TK.FLOAT for o in (8, 0xC, 0x10))
            more = 0x14 in leaves and canon(leaves[0x14]).kind == TK.FLOAT and \
                all(o in leaves and size(leaves[o]) == 2 for o in (0x1A, 0x1C))
            shape_cache[r.spelling] = vec and more
        return shape_cache[r.spelling]

    def handle_load(e):
        """`*(u32 *)(table + k)` / `tbl->handle` / `tbl[i]`: a 32-bit value read from memory (a handle)."""
        e = strip_all(e)
        if e is None or not int4(e.type):
            return False
        return e.kind in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) or (e.kind == K.UNARY_OPERATOR and is_deref(e))

    def lit(e):
        e = strip_all(e)
        if e is not None and e.kind == K.INTEGER_LITERAL:
            for t in e.get_tokens():
                try:
                    return int(t.spelling.rstrip("uUlL"), 0)
                except ValueError:
                    return None
        return None

    def pinfo(e, T):
        """(strength, offset) of pointer expression e from a model start: strength 2 = known model
        (fn_80077B14/B64, MODEL_RESULTS), 1 = FZGX_MMU_ADDR of a handle load, 3 = pointer to a GCMF-shaped record,
        0 = no."""
        e = strip_all(e)
        if e is None:
            return 0, None
        k = e.kind
        if k == K.DECL_REF_EXPR:
            r = e.referenced
            if r is None or r.kind not in (K.VAR_DECL, K.PARM_DECL):
                return 0, None
            if key_of_decl(r) in T:
                return T[key_of_decl(r)], 0
            return (3, 0) if shaped(r.type) else (0, None)
        if k == K.CALL_EXPR:
            if e.spelling in MODEL_SEEDS or e.spelling in MODEL_RESULTS:
                return 2, 0
            if e.spelling == MMU_CALL:
                a = list(e.get_arguments())
                if a and handle_load(a[0]):
                    return 1, 0
            return 0, None
        if k == K.BINARY_OPERATOR and e.binary_operator in ARITH:
            c = kids(e)
            for i in (0, 1):
                st, off = pinfo(c[i], T)
                if st:
                    ot = canon(c[i].type)
                    sc = 1
                    if ot.kind == TK.POINTER:
                        pe = canon(ot.get_pointee())
                        sc = size(pe) if pe.kind != TK.VOID and size(pe) > 0 else 1
                    v = lit(c[1 - i])
                    if v is None or off is None or (e.binary_operator == ci.BinaryOperator.Sub and i == 1):
                        return st, None
                    return st, off + (v * sc if e.binary_operator == ci.BinaryOperator.Add else -v * sc)
            return 0, None
        if k == K.UNARY_OPERATOR and is_addr(e):
            c = kids(e)
            return linfo(c[0], T) if c else (0, None)
        if k in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) and canon(e.type).kind in ARRKINDS:
            return linfo(e, T)
        return 0, None

    def linfo(e, T):
        """(strength, offset) of the storage an lvalue reaches inside a model."""
        e = strip_all(e)
        if e is None:
            return 0, None
        k = e.kind
        c = kids(e)
        if k == K.MEMBER_REF_EXPR and c:
            f = e.referenced
            fo = fieldoff(f) if f is not None else None
            if canon(c[0].type).kind == TK.POINTER:
                st, off = pinfo(c[0], T)
            else:
                st, off = linfo(c[0], T)
            return st, (off + fo if off is not None and fo is not None else None)
        if k == K.ARRAY_SUBSCRIPT_EXPR and c:
            if canon(c[0].type).kind in ARRKINDS:
                st, off = linfo(c[0], T)
            else:
                st, off = pinfo(c[0], T)
            v = lit(c[1])
            es = size(e.type)
            return st, (off + v * es if off is not None and v is not None and es > 0 else None)
        if k == K.UNARY_OPERATOR and is_deref(e) and c:
            return pinfo(c[0], T)
        return 0, None

    def tp(e, T):
        return pinfo(e, T)[0] > 0

    def lbase(e, T):
        return linfo(e, T)[0] > 0

    def taint(fn):
        """Variables holding model pointers. A variable counts only if every assignment to it is model-derived
        (flow-insensitive, so a register-like local reused for other data is not tainted), or, for a model
        handle (an argument of fn_80077B14/fn_80077B64), if it is assigned at most once."""
        assigns, handles = {}, set()
        for n in fn.walk_preorder():
            if n.kind == K.VAR_DECL:
                c = kids(n)
                if c and canon(n.type).kind != TK.RECORD:
                    assigns.setdefault(key_of_decl(n), []).append(c[-1])
            elif n.kind == K.PARM_DECL:
                assigns.setdefault(key_of_decl(n), []).append(None)
            elif n.kind == K.BINARY_OPERATOR and n.binary_operator == ci.BinaryOperator.Assign:
                c = kids(n)
                l = strip_all(c[0]) if len(c) == 2 else None
                if l is not None and l.kind == K.DECL_REF_EXPR and l.referenced is not None and \
                        l.referenced.kind in (K.VAR_DECL, K.PARM_DECL):
                    assigns.setdefault(key_of_decl(l.referenced), []).append(c[1])
            elif n.kind == K.CALL_EXPR and n.spelling in MODEL_SEEDS:
                a = list(n.get_arguments())
                r = strip_all(a[0]) if a else None
                if r is not None and r.kind == K.DECL_REF_EXPR and r.referenced is not None and \
                        r.referenced.kind in (K.VAR_DECL, K.PARM_DECL):
                    handles.add(key_of_decl(r.referenced))
        T = {h: 2 for h in handles if len(assigns.get(h, [])) <= 1}
        for _ in range(6):
            grown = False
            for k, rhs in assigns.items():
                if k in T:
                    continue
                real = [r for r in rhs if r is not None]
                if real and len(real) == len(rhs):
                    sts = []
                    for r in real:
                        st, off = pinfo(r, {**T, k: 2})
                        # a weak base moved by a constant (`v1 = v0 + 580`) is another object's member, and
                        # a variable carries no offset: only strong (whole-model) sources survive arithmetic
                        sts.append(st if st == 2 or off == 0 else 0)
                    if any(pinfo(r, T)[0] for r in real) and all(sts):
                        T[k] = min(sts)
                        grown = True
            if not grown:
                break
        return T

    def safe_callee(n):
        d = n.referenced.get_definition() if n.referenced is not None else None
        if d is None or d.extent.start.file is None:
            return False
        a, b = d.extent.start, d.extent.end
        txt = "".join(linecache.getlines(a.file.name)[a.line - 1:b.line])
        return bool(SAFE_BODY.search(txt) or SKIP_LINE.search(txt) or re.search(r"\w_model\s*\(", txt))

    def emit(n, kind, sev, fn, what):
        f, ln = line_of(n)
        if SKIP_LINE.search(text_at(f, ln)) or (f == path and ln in pool_lines):
            return
        found.append({"sev": sev, "file": f, "line": ln, "sym": fn.spelling, "kind": kind, "what": what})

    def visit(n, parents, T, fn):
        k = n.kind
        ty = canon(n.type)
        if k in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) or (k == K.UNARY_OPERATOR and is_deref(n)):
            st, hoff = linfo(n, T)
            if ty.kind != TK.POINTER and st:
                i = len(parents) - 1
                while i >= 0 and parents[i].kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
                    i -= 1
                p = parents[i] if i >= 0 else None
                pc = kids(p) if p is not None else []
                strip_p = [strip_all(x) for x in pc]
                lhs = p is not None and p.kind == K.BINARY_OPERATOR and p.binary_operator == ci.BinaryOperator.Assign \
                    and strip_p and strip_p[0] is not None and strip_p[0].hash == n.hash
                addr = p is not None and p.kind == K.UNARY_OPERATOR and is_addr(p)
                nested = p is not None and (p.kind in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) or
                                            (p.kind == K.UNARY_OPERATOR and is_deref(p)))
                if not addr and not nested and st in (1, 3):
                    # a weak source (shaped view / MMU handle): only the GCMF header fields are judged. For an
                    # MMU-handle pointer only the float centre (+8) and radius (+0x14) count: a record with its
                    # own fields at +4..+0x1C is another kind of object (CarBody, ColiSub54).
                    fld = GCMF_HDR.get(hoff)
                    if st == 1 and (hoff not in (8, 0x14) or ty.kind in INTKINDS):
                        fld = None      # a handle's target is not known to be a model: float centre/radius only
                    if fld and ((ty.kind in INTKINDS and size(ty) >= 2) or ty.kind in FLOATKINDS or
                                (ty.kind == TK.RECORD and wide_record(ty))):
                        kind = "store" if lhs else "read"
                        emit(n, "hdr-" + kind, "medium" if lhs else "high", fn,
                             f"{'store to' if lhs else 'read of'} GCMF header +{hoff:#x} ({fld}) as a {ty.spelling}, "
                             "big-endian in memory, without FZGX_BE*/GCMF_*")
                elif not addr and not nested:
                    if (ty.kind in INTKINDS and size(ty) >= 2) or ty.kind in FLOATKINDS:
                        emit(n, "store" if lhs else "read", "medium" if lhs else "high", fn,
                             f"{'store to' if lhs else 'read of'} a {ty.spelling} in a GMA model buffer without FZGX_BE*")
                    elif ty.kind == TK.RECORD and wide_record(ty):
                        other = [x for x in strip_p if x is not None and x.hash != n.hash]
                        both = p is not None and p.kind == K.BINARY_OPERATOR and p.binary_operator == \
                            ci.BinaryOperator.Assign and other and lbase(other[0], T)
                        if not both and (p is not None and (p.kind == K.BINARY_OPERATOR and
                                                            p.binary_operator == ci.BinaryOperator.Assign
                                                            or p.kind in (K.VAR_DECL, K.CALL_EXPR))):
                            emit(n, "copy", "medium", fn, f"copy of a {ty.spelling} to/from a GMA model buffer "
                                 "(host-order members) without FZGX_BE_*")
        elif k == K.CALL_EXPR and n.spelling not in MODEL_SEEDS and not n.spelling.endswith("_model") \
                and n.spelling not in SAFE_NAMES:
            args = list(n.get_arguments())
            hit = [a for a in args if canon(a.type).kind in (TK.POINTER,) + ARRKINDS and pinfo(a, T)[0] == 2]
            weak = [a for a in args if canon(a.type).kind == TK.POINTER and pinfo(a, T)[0] in (1, 3) and
                    pinfo(a, T)[1] == 8]
            if weak and not safe_callee(n) and not MODEL_HELPER.match(n.spelling):
                emit(n, "hdr-centre", "high", fn, f"GCMF centre (+8) address passed to {n.spelling}: the floats are "
                     "big-endian in memory (use GCMF_CENTER / a scratch copy)")
            if hit and not safe_callee(n):
                helper = bool(MODEL_HELPER.match(n.spelling))
                if not helper and n.referenced is not None:
                    for i, a in enumerate(args):
                        if a in hit and i < len(list(n.referenced.get_arguments())):
                            pt = canon(list(n.referenced.get_arguments())[i].type)
                            if pt.kind == TK.POINTER:
                                q = canon(pt.get_pointee())
                                if q.kind in FLOATKINDS or (q.kind == TK.RECORD and wide_record(q)):
                                    helper = True
                if helper:
                    emit(n, "helper", "high", fn,
                         f"model pointer passed to {n.spelling} (reads/writes host-order numbers; use a *_model wrapper)")
        for c in n.get_children():
            if c.kind != K.TYPE_REF:
                visit(c, parents + [n], T, fn)

    for fn in tu.cursor.get_children():
        if fn.kind == K.FUNCTION_DECL and fn.is_definition() and fn.location.file is not None \
                and str(fn.location.file) == path:
            T = taint(fn)
            if not T and not any((n.kind == K.CALL_EXPR and (n.spelling in MODEL_SEEDS or n.spelling in MODEL_RESULTS
                                                              or n.spelling == MMU_CALL)) or
                                 (n.kind in (K.PARM_DECL, K.VAR_DECL) and shaped(n.type))
                                 for n in fn.walk_preorder()):
                continue
            for b in kids(fn):
                if b.kind == K.COMPOUND_STMT:
                    visit(b, [fn], T, fn)
    return found


# ---------------------------------------------------------------------------------------------------------
# D-file: native reads through buffers loaded from the disc.
# ---------------------------------------------------------------------------------------------------------
# Callees that fill a buffer with disc bytes: name -> index of the destination argument. The functions that
# pass their own parameter on to one of these are found by the merge (wrappers: fn_80006B4C, avload's readers).
DISC_LOADERS = {"DVDRead": 1, "DVDReadPrio": 1, "DVDReadAsync": 1, "DVDReadAsyncPrio": 1, "DVDReadAbsAsync": 1,
                "DVDReadAbsAsyncPrio": 1, "ARStartDMA": 1}      # not the boot-time DVDReadAbsAsyncForBS (the FST)
DISC_COPIERS = {"memcpy": (0, 1), "memmove": (0, 1), "fn_80008BA8": (0, 1)}      # (destination, source)
LIBC_CALLEES = {"memcpy", "memmove", "memset", "memcmp", "strcpy", "strncpy", "strcat", "strncat", "strcmp", "strncmp",
                "strlen", "strchr", "strrchr", "strstr", "sprintf", "snprintf", "vsprintf", "printf", "OSReport", "memchr"}
# D-blob: a call that converts its buffer argument in place (the AHX_TABLE_TO_HOST shape); a load/store helper does not
CONVERT_RE = re.compile(r"to_host|bswap|byteswap|swap_in_place|convert_be", re.I)
SWAPPISH = re.compile(r"swap|bswap|byteswap|endian|fzgx_be\w*_(?:load|store)", re.I)
DISC_HOPS = 1                     # how many calls an argument may be followed into a parameter


def disc_scan(tu, path, pool_lines):
    """Per-file facts of the D-file check: pointer-root keys of assignments, calls, returns, native reads of
    2+ byte numbers and in-place swaps. The merge (disc_merge) joins them across files."""
    out = {"assign": [], "calls": [], "reads": [], "swaps": [], "rets": [], "wparams": [], "adv": [], "casts": [],
           "iassign": [], "cvt": [], "breads": []}      # iassign / cvt / breads: used by the D-blob check only (blob_merge)
    pidx = {}

    def pkey(r):
        """Key of a variable: parameters are named by function and position so that calls can reach them."""
        if r.kind == K.PARM_DECL:
            f = r.semantic_parent
            if f is not None and f.kind == K.FUNCTION_DECL:
                if f.hash not in pidx:
                    pidx[f.hash] = {p.hash: i for i, p in enumerate(f.get_arguments())}
                i = pidx[f.hash].get(r.hash)
                if i is not None:
                    return f"P:{f.spelling}:{i}"
        return key_of_decl(r)

    def addrish(t):
        t = canon(t)
        return t.kind in (TK.POINTER,) + ARRKINDS or (t.kind in INTKINDS and size(t) == 8)

    def roots(e, d=0):
        """Keys of the objects a pointer value may point into (not the pointee's contents)."""
        e = strip_all(e)
        if e is None or d > 8:
            return set()
        k = e.kind
        if k == K.DECL_REF_EXPR:
            r = e.referenced
            if r is not None and r.kind in (K.VAR_DECL, K.PARM_DECL) and addrish(e.type):
                return {pkey(r)}
            return set()
        if k == K.MEMBER_REF_EXPR:
            if canon(e.type).kind in ARRKINDS:
                return lvbase(e, d + 1)
            r = e.referenced
            return {key_of_decl(r)} if r is not None and r.kind == K.FIELD_DECL and addrish(e.type) else set()
        if k == K.ARRAY_SUBSCRIPT_EXPR:
            c = kids(e)
            a = strip_all(c[0]) if c else None       # (r780) the base is an implicit array-to-pointer cast: its own type is the pointer
            if a is not None and canon(a.type).kind in ARRKINDS and addrish(e.type):
                if a.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR):          # a table of pointers: the table itself is the key
                    r = a.referenced
                    if r is not None and r.kind in (K.VAR_DECL, K.PARM_DECL, K.FIELD_DECL):
                        return {pkey(r)}
                return lvbase(c[0], d + 1)
            return set()
        if k == K.UNARY_OPERATOR:
            c = kids(e)
            if c and is_addr(e):
                return lvbase(c[0], d + 1)
            if c and not is_deref(e) and canon(e.type).kind == TK.POINTER:      # p++ / ++p
                return roots(c[0], d + 1)
            return set()
        if k == K.BINARY_OPERATOR:
            c = kids(e)
            if e.binary_operator in ARITH or e.binary_operator in (ci.BinaryOperator.And, ci.BinaryOperator.Or):
                return set().union(*[roots(x, d + 1) for x in c if addrish(x.type)]) if c else set()
            if e.binary_operator in (ci.BinaryOperator.Assign, ci.BinaryOperator.Comma) and len(c) == 2:
                return roots(c[1], d + 1)
            return set()
        if k == K.CONDITIONAL_OPERATOR:
            return set().union(*[roots(x, d + 1) for x in kids(e)[1:]]) if kids(e) else set()
        if k == K.CALL_EXPR:
            return {"R:" + e.spelling} if e.spelling else set()
        return set()

    def lvbase(e, d=0):
        """Keys of the storage an lvalue chain (`p->a[i].b`, `*(T *)q`, `x.f`) lives in."""
        e = strip_all(e)
        if e is None or d > 10:
            return set()
        k = e.kind
        c = kids(e)
        if k == K.DECL_REF_EXPR:
            r = e.referenced
            return {pkey(r)} if r is not None and r.kind in (K.VAR_DECL, K.PARM_DECL) else set()
        if k == K.MEMBER_REF_EXPR and c:
            return roots(c[0], d + 1) if canon(c[0].type).kind == TK.POINTER else lvbase(c[0], d + 1)
        if k == K.ARRAY_SUBSCRIPT_EXPR and c:
            return lvbase(c[0], d + 1) if canon(c[0].type).kind in ARRKINDS else roots(c[0], d + 1)
        if k == K.UNARY_OPERATOR and is_deref(e) and c:
            return roots(c[0], d + 1)
        return set()

    def scalar_wide(t):
        """2- and 4-byte numbers and floats (an 8-byte integer is a host pointer slot, not disc data)."""
        t = canon(t)
        return (t.kind in INTKINDS and t.kind != TK.BOOL and size(t) in (2, 4)) or t.kind in FLOATKINDS

    def is_lv_chain(n):
        return n.kind in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) or (n.kind == K.UNARY_OPERATOR and is_deref(n))

    def contains_call_with(e, S):
        for x in e.walk_preorder():
            if x.kind == K.CALL_EXPR:
                for a in x.get_arguments():
                    if roots(a) & S or lvbase(a) & S:
                        return True
        return False

    def narrow_cast(e):
        """`(u32 *)p` where p is a void/byte pointer or an address held in an integer: a byte stream seen as words."""
        while e is not None and e.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
            c = kids(e)
            e = c[0] if len(c) == 1 else None
        if e is None or e.kind != K.CSTYLE_CAST_EXPR or canon(e.type).kind != TK.POINTER:
            return False
        c = kids(e)
        tp = canon(canon(e.type).get_pointee())
        if not c or not ((tp.kind in INTKINDS or tp.kind in FLOATKINDS) and size(tp) in (2, 4)):
            return False
        st = canon(c[0].type)
        if st.kind == TK.POINTER:
            q = canon(st.get_pointee())
            return q.kind == TK.VOID or (q.kind in INTKINDS and size(q) == 1)
        return st.kind in INTKINDS and size(st) == 8

    def init_walk(node, t, key, d=0):
        """D-blob: the addresses stored by an initialiser (`{a, b}`, `(uptr)a`, `{.data = a}` members) are assignments
        to the object, to the member for a record, to the table for an array."""
        t = canon(t)
        if d > 6:
            return
        if node.kind == K.INIT_LIST_EXPR:
            sub = kids(node)
            if t.kind == TK.RECORD:
                for f, ch in zip(t.get_fields(), sub):
                    init_walk(ch, f.type, key_of_decl(f), d + 1)
            elif t.kind in ARRKINDS:
                et = canon(t.element_type)
                if et.kind in INTKINDS and size(et) < 8:
                    return                            # a table of numbers holds no address (a large data table costs time here)
                for ch in sub:
                    init_walk(ch, t.element_type, key, d + 1)
        elif addrish(t):
            src = roots(node)
            if src:
                out["iassign"].append((key, sorted(src)))

    def blob_init(var):
        ch = kids(var)
        if ch:
            init_walk(ch[-1], var.type, key_of_decl(var))

    def lit(e):
        """Value of a small non-negative integer literal, else None."""
        e = strip_all(e)
        if e is None or e.kind != K.INTEGER_LITERAL:
            return None
        t = next(iter(e.get_tokens()), None)
        m = re.fullmatch(r"(0[xX][0-9a-fA-F]+|\d+)[uUlL]*", t.spelling) if t is not None else None
        return int(m.group(1), 0) if m else None

    def addoff(x, y):
        """(constant, stride) offsets added: the stride is the gcd of the element sizes of the non-literal indexes (None: exact)."""
        if x is None or y is None:
            return None
        st = x[1] if y[1] is None else y[1] if x[1] is None else math.gcd(x[1], y[1])
        return (x[0] + y[0], st)

    def ptr_off(e, d=0):
        """(constant, stride) byte offset of the pointer expression `e` from the start of the storage its root names (`p + 0xCC`,
        `&p->f`, `(u8 *)p + 8`, `p + i`); (0, None) for a bare root; None when unknown. The constant part is a lower bound of the real
        offset (the root pointer may have moved before)."""
        e = strip_all(e)
        if e is None or d > 8:
            return None
        if e.kind == K.BINARY_OPERATOR and e.binary_operator == ci.BinaryOperator.Add:
            c = kids(e)
            if len(c) != 2:
                return None
            base, idx = (c[0], c[1]) if canon(c[0].type).kind in (TK.POINTER,) + ARRKINDS else (c[1], c[0])
            bt = canon(base.type)                     # the type the sum sees: `(u8 *)p + 8` steps bytes whatever p is
            sc = size(canon(bt.get_pointee())) if bt.kind == TK.POINTER and canon(bt.get_pointee()).kind != TK.VOID else 1
            v = lit(idx)
            return addoff(ptr_off(base, d + 1), (v * max(sc, 1), None) if v is not None else (0, max(sc, 1)))
        if e.kind == K.UNARY_OPERATOR and is_addr(e):
            c = kids(e)
            return lv_off(c[0], d + 1) if c else None
        return (0, None)

    def lv_off(n, d=0):
        """(constant, stride) byte offset of the lvalue chain `n` (member, index, deref) from the start of its root's storage."""
        n = strip_all(n)
        if n is None or d > 8:
            return None
        c = kids(n)
        if n.kind == K.MEMBER_REF_EXPR and c:
            b = c[0]                                  # not stripped: `((Rec *)p)->f` names Rec through the cast
            bt = canon(b.type)
            rt = canon(bt.get_pointee()) if bt.kind == TK.POINTER else bt
            try:
                fo = rt.get_offset(n.spelling)
            except Exception:
                return None
            base = ptr_off(b, d + 1) if bt.kind == TK.POINTER else lv_off(b, d + 1)
            return None if fo is None or fo < 0 else addoff(base, (fo // 8, None))
        if n.kind == K.ARRAY_SUBSCRIPT_EXPR and c:
            v = lit(c[1]) if len(c) > 1 else None
            b = strip_all(c[0])
            base = ptr_off(b, d + 1) if canon(b.type).kind == TK.POINTER else lv_off(b, d + 1)
            es = max(size(n.type), 1)
            return addoff(base, (v * es, None) if v is not None else (0, es))
        if n.kind == K.UNARY_OPERATOR and is_deref(n) and c:
            return ptr_off(c[0], d + 1)
        return (0, None)

    def copy_temps(body):
        """Hashes of the local scalars that only receive a value and are only stored to memory (`a = src[0]; dst[0] = a;`): a
        read assigned to one is a raw copy, the byte order is kept."""
        roles = {}

        def w(n, parents):
            if n.kind == K.DECL_REF_EXPR:
                r = n.referenced
                if r is not None and r.kind == K.VAR_DECL and r.storage_class != ci.StorageClass.STATIC and \
                        r.semantic_parent is not None and r.semantic_parent.kind == K.FUNCTION_DECL:
                    i = len(parents) - 1
                    while i >= 0 and parents[i].kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
                        i -= 1
                    p = parents[i] if i >= 0 else None
                    role = "other"
                    if p is not None and p.kind == K.BINARY_OPERATOR and p.binary_operator == ASSIGN:
                        pk = kids(p)
                        if len(pk) == 2 and strip_all(pk[0]) is not None and strip_all(pk[0]).hash == n.hash:
                            role = "def"
                        elif len(pk) == 2 and strip_all(pk[1]) is not None and strip_all(pk[1]).hash == n.hash and \
                                is_lv_chain(strip_all(pk[0])):
                            role = "sink"
                    roles.setdefault(r.hash, set()).add(role)
            for c in n.get_children():
                if c.kind != K.TYPE_REF:
                    w(c, parents + [n])
        w(body, [])
        return {h for h, r in roles.items() if r <= {"def", "sink"} and "sink" in r}

    ctemps = set()

    def visit(n, parents, fn):
        k = n.kind
        if k == K.CXX_UNARY_EXPR:                  # sizeof / alignof: unevaluated
            return
        if k == K.VAR_DECL:
            blob_init(n)
            c = kids(n)
            if c and addrish(n.type) and canon(n.type).kind != TK.RECORD:
                src = roots(c[-1])
                if src:
                    out["assign"].append((key_of_decl(n), sorted(src)))
                if narrow_cast(c[-1]):
                    out["casts"].append((key_of_decl(n), fn.spelling))
        elif k == K.BINARY_OPERATOR and n.binary_operator == ci.BinaryOperator.Assign:
            c = kids(n)
            if len(c) == 2:
                l = strip_all(c[0])
                if l is not None and addrish(l.type):
                    dst, src = roots(l), roots(c[1])
                    if narrow_cast(c[1]):
                        out["casts"] += [(x, fn.spelling) for x in dst]
                    if dst and src and l.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
                        for dk in dst:
                            out["assign"].append((dk, sorted(src)))
                if l is not None and is_lv_chain(l) and scalar_wide(l.type):
                    S = lvbase(l)
                    if S:
                        shifty = any(x.kind == K.BINARY_OPERATOR and x.binary_operator in
                                     (ci.BinaryOperator.Shl, ci.BinaryOperator.Shr) for x in c[1].walk_preorder())
                        readsame = any(is_lv_chain(x) and lvbase(x) & S for x in c[1].walk_preorder())
                        if contains_call_with(c[1], S) or (shifty and readsame):
                            out["swaps"].append(sorted(S))
                            out["cvt"].append(sorted(S))
        elif k == K.UNARY_OPERATOR and addrish(n.type) and not is_deref(n) and not is_addr(n) and \
                any(t.spelling in ("++", "--") for t in n.get_tokens()):
            c = kids(n)
            if c:
                out["adv"].append((fn.spelling, sorted(roots(c[0]))))
        elif k == K.COMPOUND_ASSIGNMENT_OPERATOR and addrish(n.type):
            c = kids(n)
            if c:
                out["adv"].append((fn.spelling, sorted(roots(c[0]))))
        elif k == K.RETURN_STMT:
            c = kids(n)
            if c:
                src = roots(c[0])
                if src:
                    out["rets"].append((fn.spelling, sorted(src)))
        elif k == K.CALL_EXPR and n.spelling:
            args = list(n.get_arguments())
            rec = []
            for i, a in enumerate(args):
                r = roots(a)
                if r and canon(a.type).kind in (TK.POINTER,) + ARRKINDS + (TK.ULONG, TK.LONG):
                    rec.append((i, sorted(r)))
                if SWAPPISH.search(n.spelling) and r:
                    out["swaps"].append(sorted(r))
                if CONVERT_RE.search(n.spelling) and r:
                    out["cvt"].append(sorted(r))
            if rec:
                l = n.location
                out["calls"].append((n.spelling, rec, str(l.file) if l.file else "?", l.line))
        elif is_lv_chain(n) and scalar_wide(n.type):
            i = len(parents) - 1
            while i >= 0 and parents[i].kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
                i -= 1
            p = parents[i] if i >= 0 else None
            pk = [strip_all(x) for x in kids(p)] if p is not None else []
            addr = p is not None and p.kind == K.UNARY_OPERATOR and is_addr(p)
            store = p is not None and p.kind == K.BINARY_OPERATOR and p.binary_operator == ci.BinaryOperator.Assign \
                and pk and pk[0] is not None and pk[0].hash == n.hash
            if not addr and not store:
                S = lvbase(n)
                if S:
                    l = n.location
                    f = str(l.file) if l.file else "?"
                    if f == path and l.line not in pool_lines and not SKIP_LINE.search(linecache.getline(f, l.line)):
                        out["reads"].append((f, l.line, fn.spelling, sorted(S), n.type.spelling, size(n.type),
                                             n.kind != K.MEMBER_REF_EXPR))
                        cp = False
                        if p is not None and p.kind == K.BINARY_OPERATOR and p.binary_operator == ASSIGN and len(pk) == 2 \
                                and pk[1] is not None and pk[1].hash == n.hash and pk[0] is not None:
                            cp = is_lv_chain(pk[0]) or (pk[0].kind == K.DECL_REF_EXPR and pk[0].referenced is not None
                                                        and pk[0].referenced.hash in ctemps)
                        elif p is not None and p.kind == K.VAR_DECL and p.hash in ctemps:
                            cp = True
                        out["breads"].append((f, l.line, fn.spelling, sorted(S), n.type.spelling, size(n.type), lv_off(n), cp))
        for c in n.get_children():
            if c.kind != K.TYPE_REF:
                visit(c, parents + [n], fn)

    for v in tu.cursor.get_children():
        if v.kind == K.VAR_DECL and v.location.file is not None and str(v.location.file) == path and \
                v.extent.end.offset - v.extent.start.offset <= MAX_VAR_BYTES:
            blob_init(v)
    for fn in tu.cursor.get_children():
        if fn.kind == K.FUNCTION_DECL and fn.is_definition() and fn.location.file is not None \
                and str(fn.location.file) == path:
            for i, a in enumerate(fn.get_arguments()):
                t = canon(a.type)
                if t.kind == TK.POINTER:
                    q = canon(t.get_pointee())
                    if q.kind == TK.VOID or (q.kind in INTKINDS and size(q) == 1):
                        out["wparams"].append((f"P:{fn.spelling}:{i}", fn.spelling))
            for b in kids(fn):
                if b.kind == K.COMPOUND_STMT:
                    ctemps.clear()
                    ctemps.update(copy_temps(b))
                    visit(b, [fn], fn)
    return out


def disc_merge(results, hops=None, weak=True):
    """Join the per-file facts: find the loader wrappers, taint the buffers they fill and everything assigned
    from or to them (bidirectionally for assignments, forwards for returns and call arguments, `hops` calls
    deep), drop the buffers converted in place, and return (file, line, sym, msg, sev, evidence) rows."""
    hops = DISC_HOPS if hops is None else hops
    assign, calls, rets, swaps, reads, wparams, adv, casts = [], [], [], [], [], [], [], []
    for r in results:
        d = r["disc"]
        assign += d["assign"]
        calls += d["calls"]
        rets += d["rets"]
        swaps += d["swaps"]
        reads += d["reads"]
        wparams += d["wparams"]
        adv += d["adv"]
        casts += d["casts"]
    loaders = dict(DISC_LOADERS)
    wkeys = {k for k, _ in wparams}                          # wrappers take the buffer as a byte/void pointer
    fwd, back = collections.defaultdict(list), collections.defaultdict(list)       # key -> [(key, cost)]
    for dst, srcs in assign:
        for s in srcs:
            fwd[s].append((dst, 0))
            if not s.startswith("R:"):
                back[dst].append(s)
    for fnname, srcs in rets:
        for s in srcs:
            fwd[s].append(("R:" + fnname, 0))
    for callee, rec, f, ln in calls:
        for i, ks in rec:
            if callee in DISC_COPIERS and i == DISC_COPIERS[callee][0]:
                for ko in [x for j, x in rec if j == DISC_COPIERS[callee][1]]:
                    for a in ks:
                        for b in ko:
                            if not a.startswith("R:") and not b.startswith("R:"):
                                fwd[b].append((a, 0))
            if callee not in LIBC_CALLEES:
                for kk in ks:
                    fwd[kk].append((f"P:{callee}:{i}", 1))

    parent, backed = {}, set()

    def spread(seeds):
        """Keys holding the filled buffers: the seeds, what they were assigned from (backwards, so a table of
        buffers or a parameter is found), then everything assigned from those (forwards; cost = calls crossed)."""
        t, q = {}, collections.deque()
        parent.clear()
        for k, o in seeds:
            if k not in t:
                t[k] = (0, o)
                q.append(k)
        while q:
            k = q.popleft()
            for nk in back.get(k, []):
                if nk not in t:
                    t[nk] = (0, t[k][1])
                    parent[nk] = k
                    q.append(nk)
        backed.clear()
        backed.update(t)
        q = collections.deque(t)
        while q:
            k = q.popleft()
            c, o = t[k]
            for nk, cost in fwd.get(k, []):
                if c + cost <= hops and nk not in t:
                    t[nk] = (c + cost, o)
                    parent[nk] = k
                    q.append(nk)
        return t

    for _ in range(6):
        seeds = []
        for callee, rec, f, ln in calls:
            if callee in loaders:
                for i, ks in rec:
                    if i == loaders[callee]:
                        seeds += [(k, f"{callee} {C.rel(f) or f}:{ln}") for k in ks if not k.startswith("R:")]
        t = spread(seeds)
        grown = False
        for k in list(backed):     # a parameter the loader's buffer was assigned from: a wrapper
            if k.startswith("P:"):
                _, fnname, i = k.split(":")
                if fnname not in loaders and fnname not in DISC_COPIERS and k in wkeys:
                    loaders[fnname] = int(i)
                    grown = True
        if not grown:
            break
    taint = t
    # in-place host conversions: the buffer (and what is passed to a function that converts its parameter) is host order
    swapped = set(k for s in swaps for k in s)
    for callee, rec, f, ln in calls:
        for i, ks in rec:
            if f"P:{callee}:{i}" in swapped:
                swapped.update(ks)
    rows = {}
    parent_s = dict(parent)
    parent_w = {}
    if weak:
        taint = dict(taint)
        wt = spread([(k, f"untyped byte pointer parameter of {fn} (origin not found)") for k, fn in wparams] +
                    [(k, f"untyped byte pointer cast to a word pointer of {fn} (origin not found)")
                     for k, fn in casts])
        parent_w = dict(parent)
        for k, v in wt.items():
            # only the function's own variables: the weak source carries no evidence beyond its body
            owner = v[1].split(" of ")[1].split(" ")[0]
            if k not in taint and v[0] == 0 and (k.startswith(f"P:{owner}:") or f"@F@{owner}@" in k):
                taint[k] = v
    # a function that walks a tainted pointer (p++, p += n) is a stream reader: the weak sources need this evidence
    walkers = {fn for fn, ks in adv for k in ks if k in taint and taint[k][1].startswith("untyped")}
    for f, ln, fn, S, ty, sz, direct in reads:
        hit = [(k, taint[k]) for k in S if k in taint and not k.startswith("R:") and
               (not taint[k][1].startswith("untyped") or (direct and fn in walkers))]
        if not hit or any(k in swapped for k in S):
            continue
        k, (c, o) = min(hit, key=lambda x: x[1][0])
        pm = parent_w if o.startswith("untyped") else parent_s
        path, x = [k], k
        while x in pm and len(path) < 6:
            x = pm[x]
            path.append(x)
        k = " <- ".join(y.split("@")[-1] for y in path)
        sev = "high" if c == 0 and not o.startswith("untyped") else "medium"
        rows.setdefault((f, ln, fn), (sev, f"{sz}-byte {ty} read through {'' if o.startswith('untyped') else 'a buffer filled by '}{o} ({k}"
                                           f"{', ' + str(c) + ' call(s) deep' if c else ''}) without FZGX_BE*/swap"))
    return [(f, ln, fn, msg, sev) for (f, ln, fn), (sev, msg) in rows.items()]


def blob_swap(vals, width):
    """Some aligned group of `width` known values changes when reversed (blobword_audit.swap_changes)."""
    for k in range(0, len(vals) - width + 1, width):
        g = vals[k:k + width]
        if None not in g and g != g[::-1]:
            return True
    return False


def blob_changes(sd, sz, off):
    """Whether a `sz`-byte native read of the seed table `sd` at the offsets `off` (constant, stride: see disc_scan.lv_off; None unknown)
    gets another value than on a big-endian machine: some possible aligned group of the table's initialiser changes when reversed. An
    offset at or past the end of the table is another object (a record view laid over a section); an unknown value counts as a change."""
    if off is None:
        return bool(sd["chg"].get(sz, sd["chg"].get(4)))
    c, st = off
    vals, es = sd["vals"], sd["esz"]
    offs = range(c, sd["nbytes"], st) if st else [c]
    for o in list(offs)[:4096]:
        if o + sz > sd["nbytes"] or o % es:
            continue
        g = vals[o // es:o // es + sz // es]
        if len(g) < sz // es or None in g or g != g[::-1]:
            return True
    return False


def blob_seeds(defs):
    """D-blob sources: the keys of the variables initialised as a table of 1- or 2-byte integers (`u8 t[] = {0x12, 0x34, ...}`) in
    disc byte order. A seed records for each read width whether some aligned group changes value when byte-swapped (`chg`: a 2-byte
    read of a table whose only non-zero data is `FF FF` gets the same value either way), and its size in bytes. Not seeds: records
    with byte members (a typed read of their own members would be taken for a native read of bytes), tables with a leaf written
    with FZGX_U8_PAIR(S)/QUAD, FZGX_S16_PAIR or FZGX_BE* (host order for the typed reader by construction)."""
    seeds = {}
    for k, d in defs.items():
        if not k.startswith("v:") or d["cls"] != "int" or d["esz"] not in (1, 2) or d["wrapped"] or not d["data"] or \
                d.get("hostadj"):
            continue
        vals = list(d.get("bvals") or [])
        chg = {}
        if d["esz"] == 1:
            chg = {2: blob_swap(vals, 2), 4: blob_swap(vals, 4)}
        else:
            chg = {4: blob_swap(vals, 2)}
        if any(chg.values()):
            seeds[k] = dict(d, chg=chg, vals=vals, nbytes=len(vals) * d["esz"])
    return seeds


def readable(key):
    """Short name of a flow key for a message: `P:fn:i` is parameter i of fn, `R:fn` the result of fn, else the last USR component."""
    if key.startswith("P:"):
        _, fn, i = key.split(":")
        return f"{fn} param {i}"
    if key.startswith("R:"):
        return f"{key[2:]}()"
    return key.split("@")[-1]


def blob_merge(results, defs, hops=None):
    """D-blob (r780): disc-order byte tables read natively wider than a byte through a pointer the W-cast / B-bytes expression checks
    cannot follow. The seeds are the byte tables (blob_seeds); the taint spreads the way disc_merge's does (pointer variables,
    members and tables, initialisers, returns, `memcpy`-like copies, `hops` calls into parameters) but forwards only, one search per
    table; a read (`p[i]`, `*p`, `p->f` of 2/4-byte integers and floats, from disc_scan) through a tainted key is a row, unless
      - the read is as wide as the table's elements (an s16 table read as s16), or the table's data does not change at that width,
      - the read is a raw copy (`*dst++ = *src++`, `a = src[0]; dst[0] = a;`: the byte order is kept),
      - its constant offset from the start of the storage is at or past the end of the table (a record view laid over a section: the
        member belongs to another object),
      - the table is converted in place (a call to a `*to_host*`/`bswap*` function, or an in-place `p[i] = f(p[i])` store, on it, on a
        pointer derived from it, or on a callee's parameter it reaches).
    Reads that name the table itself (no variable in between) are W-cast / B-bytes rows already and are not repeated. `sev`: high
    without a call crossed, medium one call deep."""
    hops = DISC_HOPS if hops is None else hops
    seeds = blob_seeds(defs)
    if not seeds:
        return []
    assign, calls, rets, reads, cvt = [], [], [], [], []
    for r in results:
        d = r["disc"]
        assign += d["assign"] + d["iassign"]
        calls += d["calls"]
        rets += d["rets"]
        reads += d["breads"]
        cvt += d["cvt"]
    fwd = collections.defaultdict(list)
    for dst, srcs in assign:
        for s in srcs:
            fwd[s].append((dst, 0))
    for fnname, srcs in rets:
        for s in srcs:
            fwd[s].append(("R:" + fnname, 0))
    for callee, rec, f, ln in calls:
        for i, ks in rec:
            if callee in DISC_COPIERS and i == DISC_COPIERS[callee][0]:
                for ko in [x for j, x in rec if j == DISC_COPIERS[callee][1]]:
                    for a in ks:
                        for b in ko:
                            if not a.startswith("R:") and not b.startswith("R:"):
                                fwd[b].append((a, 0))
            if callee not in LIBC_CALLEES:
                for kk in ks:
                    fwd[kk].append((f"P:{callee}:{i}", 1))
    converted = set(k for s in cvt for k in s)
    for callee, rec, f, ln in calls:
        for i, ks in rec:
            if f"P:{callee}:{i}" in converted:
                converted.update(ks)
    reach = collections.defaultdict(dict)                  # key -> {table: (calls crossed, parent key)}
    for o in sorted(seeds):
        seen, q = {o: (0, None)}, collections.deque([o])
        while q:
            k = q.popleft()
            c = seen[k][0]
            for nk, cost in fwd.get(k, ()):
                if c + cost <= hops and nk not in seen:
                    seen[nk] = (c + cost, k)
                    q.append(nk)
        if any(k in converted for k in seen):               # converted in place somewhere along its flow
            continue
        for k, v in seen.items():
            if k != o:
                reach[k][o] = v
    rows = {}
    for f, ln, fn, S, ty, sz, off, cp in reads:
        if cp:
            continue
        best = None
        for k in S:
            for o, (c, par) in reach.get(k, {}).items():
                sd = seeds[o]
                if sz <= sd["esz"] or not blob_changes(sd, sz, off):
                    continue
                if best is None or (c, o) < (best[0], best[1]):
                    best = (c, o, k)
        if best is None:
            continue
        c, o, k = best
        origins = sorted({o2 for kk in S for o2, (c2, _) in reach.get(kk, {}).items()
                          if sz > seeds[o2]["esz"] and blob_changes(seeds[o2], sz, off)})
        path, x = [k], k
        while len(path) < 6:
            par = reach[x][o][1]
            if par is None or par == o:
                break
            path.append(par)
            x = par
        chain = " <- ".join(readable(y) for y in path)        # the message names the reader's side only: stable when a table gains an entry
        sd = seeds[o]
        rows.setdefault((f, ln, fn), ("high" if c == 0 else "medium",
                                      f"{sz}-byte {ty} read natively through {chain}"
                                      f"{' (' + str(c) + ' call(s) deep)' if c else ''}, which holds initialised {sd['esz']}-byte table data "
                                      f"without FZGX_BE*/swap",
                                      f"bytes of {sd['name']} [def {C.rel(sd['file']) or sd['file']}:{sd['line']}]"
                                      + (f" and {len(origins) - 1} more table(s)" if len(origins) > 1 else "")))
    return [(f, ln, fn, msg, sev, ev) for (f, ln, fn), (sev, msg, ev) in rows.items()]


def scan_file(tu, path):
    out = {"vars": [], "skipped": 0, "path": path, "defs": [], "views": [], "calls": [], "params": {}, "numeric": [], "edges": [], "reads": {}, "unions": [], "model": [], "disc": {},
           "errors": sum(1 for d in tu.diagnostics if d.severity >= 3)}
    defs = Defs()
    seen = set()
    reads = {}
    edge_dsts = set()
    pool_lines = primer_lines(path)

    def site(n):
        l = n.location
        return (str(l.file) if l.file else "?", l.line)

    def src_line(n):
        s, e = n.extent.start, n.extent.end
        txt = ""
        if s.file:
            lines = linecache.getlines(s.file.name)
            for ln in range(max(s.line, 1), min(e.line, len(lines)) + 1):
                txt += lines[ln - 1]
        return txt

    def context(parents):
        i = len(parents) - 1
        while i >= 0 and parents[i].kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
            i -= 1
        p = parents[i] if i >= 0 else None
        if p is not None and p.kind == K.COMPOUND_STMT:
            return "discard"
        if p is not None and p.kind == K.UNARY_OPERATOR and is_deref(p):
            j = i - 1
            while j >= 0 and parents[j].kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
                j -= 1
            if j >= 0 and parents[j].kind == K.COMPOUND_STMT:
                return "discard"
            if j >= 0 and parents[j].kind == K.UNARY_OPERATOR and is_addr(parents[j]):
                return "ptr"                              # `&*(T *)x` is an address again
            pp = parents[i - 1] if i > 0 else None
            if pp is not None and pp.kind == K.BINARY_OPERATOR and pp.binary_operator == ASSIGN and kids(pp)[0] == p:
                return "store"
            return "load"
        if p is not None and p.kind == K.ARRAY_SUBSCRIPT_EXPR:
            return "load"
        if p is not None and p.kind == K.CALL_EXPR:
            return "arg"
        return "ptr"

    def is_copy(parents):
        """The view is one side of `*(T *)a = *(T *)b;` (a raw copy keeps the byte order)."""
        i = len(parents) - 1
        while i >= 0 and parents[i].kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
            i -= 1
        if i < 1 or not ((parents[i].kind == K.UNARY_OPERATOR and is_deref(parents[i])) or
                         parents[i].kind == K.ARRAY_SUBSCRIPT_EXPR):
            return False
        j = i - 1
        while j >= 0 and parents[j].kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
            j -= 1
        if j < 0 or not (parents[j].kind == K.BINARY_OPERATOR and parents[j].binary_operator == ASSIGN):
            return False
        for side in kids(parents[j]):
            t = strip_all(side)
            if t is None or not (t.kind in (K.UNARY_OPERATOR, K.ARRAY_SUBSCRIPT_EXPR, K.MEMBER_REF_EXPR)):
                return False
        return True

    def emit(key, name, loc, via, R, Q, n, parents, union=False, first=False):
        qc = canon(Q)
        if qc.kind in (TK.VOID, TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO):
            return
        qs, qk = unit(qc)
        rs, rk = unit(R)
        if qk == "other" and has_subword(qc):
            qs, qk = 1, "bytes"
        if "other" in (rk, qk) or qs <= 0 or rs <= 0 or (qs == rs and qk == rk):
            return
        if qs == rs and {qk, rk} <= {"int", "float"}:
            return                                       # f32 <-> u32 of the same width
        fl = site(n)
        if SKIP_LINE.search(src_line(n)):
            return
        k2 = (key, fl, qs, qk, union)
        if k2 in seen:
            return
        seen.add(k2)
        out["views"].append({"key": key, "name": name, "local": loc, "via_ptr": via, "r": [rs, rk], "q": [qs, qk],
                             "qtype": canon(Q).spelling, "rtype": canon(R).spelling, "file": fl[0], "line": fl[1],
                             "ctx": context(parents), "union": union,
                             "first": first, "copy": is_copy(parents), "byteish": byteish(qc), "rtype_rec": strip_arr(Q).kind == TK.RECORD})

    def read_ctx(n, parents, deref):
        """How a numeric read is used: deref (`*(u32 *)&x`), arith (operator, test, shift...), arg, copy."""
        if deref:
            return "deref"
        chain = parents + [n]
        i = len(chain) - 2
        while i >= 0 and chain[i].kind in (K.UNEXPOSED_EXPR, K.PAREN_EXPR, K.CSTYLE_CAST_EXPR):
            i -= 1
        if i < 0:
            return "copy"
        p = chain[i]
        if p.kind == K.BINARY_OPERATOR:
            return "copy" if p.binary_operator in (ASSIGN, ci.BinaryOperator.Comma) else "arith"
        if p.kind in (K.UNARY_OPERATOR, K.CONDITIONAL_OPERATOR, K.IF_STMT, K.SWITCH_STMT, K.WHILE_STMT,
                      K.COMPOUND_ASSIGNMENT_OPERATOR, K.ARRAY_SUBSCRIPT_EXPR):
            return "arith"
        if p.kind == K.CALL_EXPR:
            return "arg"
        return "copy"

    def note_read(n, rk, parents, deref=False):
        ctx = read_ctx(n, parents, deref)
        e = reads.setdefault(rk[0], {"name": rk[1], "local": rk[2], "ctx": {}})
        c = e["ctx"].setdefault(ctx, [0, site(n)])
        c[0] += 1

    def edge_to(dst, dtype, rhs):
        dt = canon(dtype)
        if dt.kind in INTKINDS and size(dt) in (2, 4) and not (strip_all(rhs) is None):
            for x in rhs.walk_preorder():
                if x.kind == K.BINARY_OPERATOR and x.binary_operator in (ci.BinaryOperator.Shl, ci.BinaryOperator.Shr,
                                                                         ci.BinaryOperator.Or):
                    out["numeric"].append(dst[0])           # built as a number (shifted/or-ed fields)
                    break
        if dt.kind in INTKINDS and size(dt) == 4:
            r = strip_all(rhs)
            if r is not None and r.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) \
                    and size(r.type) == 4:
                src = root_key(r)
                if src is not None:
                    out["edges"].append((dst[0], src[0], "val"))
                    edge_dsts.add(dst[0])
        elif dt.kind == TK.POINTER:
            pb = ptr_base(rhs)
            if pb is not None:
                out["edges"].append((dst[0], pb[0], "ptr"))
                edge_dsts.add(dst[0])

    def union_access(n, fd, parents, elem=None):
        ut = fd.semantic_parent
        fl = site(n)
        et = strip_arr(elem if elem is not None else n.type)
        has64 = any(canon(f.type).kind == TK.DOUBLE for f in ut.type.get_fields())
        if has64:
            if canon(n.type).kind == TK.DOUBLE or "FzgxF64Words" in canon(ut.type).spelling or SKIP_LINE.search(src_line(n)):
                return
            if et.kind == TK.RECORD:
                if not any(size(f.type) == 4 for f in et.get_fields()):
                    return
            elif not (et.kind in INTKINDS and size(et) in (1, 2, 4)):
                return
            out["unions"].append({"file": fl[0], "line": fl[1], "type": canon(ut.type).spelling,
                                  "member": fd.spelling, "func": parents[0].spelling if parents else ""})
            return
        rk = root_key(n)
        if rk is None:
            return
        qs, qk = unit(et)
        if qk == "other" and has_subword(et):
            qs, qk = 1, "bytes"
        if qk == "other" or SKIP_LINE.search(src_line(n)):
            return
        k2 = (rk[0], fl, qs, qk, True)
        if k2 in seen:
            return
        seen.add(k2)
        out["views"].append({"key": rk[0], "name": rk[1], "local": rk[2], "via_ptr": False, "r": [0, "union"],
                             "q": [qs, qk], "qtype": et.spelling, "rtype": "union." + fd.spelling, "file": fl[0],
                             "line": fl[1], "ctx": "load", "union": True, "first": False, "copy": False, "byteish": True, "rtype_rec": False})

    def walk(n, parents):
        kk = n.kind
        if kk in (K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR) and canon(n.type).kind == TK.POINTER:
            ch = kids(n)
            if len(ch) == 1 and canon(ch[0].type).kind in (TK.POINTER,) + ARRKINDS:
                pb = ptr_base(ch[0])
                j = len(parents) - 1
                while j >= 0:
                    pk = parents[j]
                    if pk.kind == K.PAREN_EXPR or (pk.kind == K.BINARY_OPERATOR and canon(pk.type).kind == TK.POINTER):
                        j -= 1
                    elif pk.kind == K.ARRAY_SUBSCRIPT_EXPR and j >= 1 and parents[j - 1].kind == K.UNARY_OPERATOR \
                            and is_addr(parents[j - 1]):
                        j -= 2                            # `&((u8 *)x)[i]` is an address, not a read
                    else:
                        break
                p = parents[j] if j >= 0 else None
                outer = p is not None and p.kind in (K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR) and \
                    canon(p.type).kind == TK.POINTER and len(kids(p)) == 1
                if pb is not None and not outer:      # a cast chain is judged at its outermost pointer type
                    emit(pb[0], pb[1], pb[2], pb[4], pb[3], canon(n.type).get_pointee(), n, parents, first=pb[5])
        elif kk == K.UNARY_OPERATOR and is_deref(n) and int4(n.type):
            ch = kids(n)
            pb = ptr_base(ch[0]) if ch else None
            if pb is not None and int4(strip_arr(pb[3])):
                note_read(n, pb[:3], parents, True)
        elif kk in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) and int4(n.type):
            p = parents[-1] if parents else None
            skip = p is not None and (
                (p.kind == K.UNARY_OPERATOR and is_addr(p)) or
                (p.kind == K.BINARY_OPERATOR and p.binary_operator == ASSIGN and kids(p)[0] == n) or
                (p.kind in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) and kids(p)[0] == n))
            rk = root_key(n)
            if rk is not None and not skip:
                note_read(n, rk, parents)
        if kk == K.MEMBER_REF_EXPR:
            fd = n.referenced
            if fd is not None and fd.semantic_parent is not None and fd.semantic_parent.kind == K.UNION_DECL and \
                    canon(n.type).kind != TK.RECORD:
                p = parents[-1] if parents else None
                if p is not None and p.kind == K.ARRAY_SUBSCRIPT_EXPR and kids(p)[0] == n:
                    pass                                  # counted at the subscript
                else:
                    union_access(n, fd, parents)
        if kk == K.ARRAY_SUBSCRIPT_EXPR:
            ch = kids(n)
            b = strip_all(ch[0]) if ch else None
            if b is not None and b.kind == K.MEMBER_REF_EXPR:
                fd = b.referenced
                if fd is not None and fd.semantic_parent is not None and fd.semantic_parent.kind == K.UNION_DECL:
                    union_access(b, fd, parents + [n], elem=n.type)
        if kk == K.CALL_EXPR and n.spelling:
            ch = kids(n)
            for i, a in enumerate(ch[1:]):
                if canon(a.type).kind in (TK.POINTER,) + ARRKINDS:
                    pb = ptr_base(a)
                    if pb is not None and unit(pb[3])[1] in ("int", "bytes", "float") and not SKIP_LINE.search(src_line(n)):
                        u = unit(pb[3])
                        out["calls"].append({"callee": n.spelling, "idx": i, "key": pb[0], "name": pb[1], "r": list(u),
                                             "rtype": canon(pb[3]).spelling, "file": site(n)[0], "line": site(n)[1],
                                             "first": pb[5]})
        if kk == K.COMPOUND_ASSIGNMENT_OPERATOR:
            ch = kids(n)
            l = strip_all(ch[0]) if len(ch) == 2 else None
            if l is not None and l.kind == K.DECL_REF_EXPR and size(l.type) in (2, 4) and canon(l.type).kind in INTKINDS:
                bo = ci.BinaryOperator
                shifted = any(x.kind == K.BINARY_OPERATOR and x.binary_operator in (bo.Shl, bo.Shr)
                              for x in ch[1].walk_preorder())
                if shifted or n.binary_operator in (bo.ShlAssign, bo.ShrAssign):
                    dk = root_key(l)
                    if dk:
                        out["numeric"].append(dk[0])      # `flags |= 0xB << shift`: a number built field by field
        if kk == K.BINARY_OPERATOR and n.binary_operator == ASSIGN:
            ch = kids(n)
            if len(ch) == 2:
                l = strip_all(ch[0])
                if l is not None and l.kind == K.DECL_REF_EXPR:
                    dst = root_key(l)
                    if dst:
                        edge_to(dst, l.type, ch[1])
        if kk == K.VAR_DECL and parents and n.storage_class != ci.StorageClass.STATIC and \
                canon(n.type).kind not in ARRKINDS + (TK.RECORD,):
            ch = kids(n)
            if ch:
                edge_to((key_of_decl(n), n.spelling, True), n.type, ch[-1])
        for c in n.get_children():
            if c.kind != K.TYPE_REF:
                walk(c, parents + [n])

    def visit_var(c):
        if c.kind != K.VAR_DECL or c.storage_class == ci.StorageClass.EXTERN:
            return
        if c.extent.end.offset - c.extent.start.offset > MAX_VAR_BYTES:
            out["skipped"] += 1
            return
        f = c.extent.start.file
        if f is None:
            return
        if f.name not in _src:
            _src[f.name] = Path(f.name).read_bytes()
        head = _src[f.name][c.extent.start.offset:min(c.extent.end.offset, c.extent.start.offset + 400)].decode("latin-1")
        if "=" not in head:
            return
        ch = kids(c)
        if not ch:
            return
        l = c.location
        init = ch[-1]
        defs.n = 0
        defs.owner = c.spelling
        defs.var = key_of_decl(c)
        consume(defs, [init], c.type, key_of_decl(c), c.spelling, (str(l.file) if l.file else "?", l.line))

    for c in tu.cursor.get_children():
        if c.location.file is None:
            continue
        if c.kind == K.VAR_DECL:
            visit_var(c)
        elif c.kind == K.FUNCTION_DECL and c.is_definition() and str(c.location.file) == path \
                and c.location.line not in pool_lines:
            ps = []
            for i, a in enumerate(c.get_arguments()):
                if canon(a.type).kind == TK.POINTER:
                    q = canon(a.type).get_pointee()
                    u = unit(q)
                    if canon(q).kind == TK.RECORD and not byteish(q):
                        u = (size(q), "other")
                    ps.append((i, u[0], u[1], canon(q).spelling))
            out["params"][c.spelling] = ps
            for b in kids(c):
                if b.kind == K.COMPOUND_STMT:
                    walk(b, [c])
            for lv in c.walk_preorder():
                if lv.kind == K.VAR_DECL and lv.storage_class == ci.StorageClass.STATIC:
                    visit_var(lv)
    out["model"] = model_scan(tu, path, pool_lines)
    out["disc"] = disc_scan(tu, path, pool_lines)
    out["vars"] = [v for v in defs.vars.values() if v["words"] or v["wrapped"]]
    out["defs"] = [dict(key=k, **v) for k, v in defs.o.items() if v["words"] or v["wrapped"] or v["data"]]
    out["reads"] = {k: v for k, v in reads.items() if not v["local"] or k in edge_dsts}
    return out


def decode_text(w):
    b = [(w >> 24) & 255, (w >> 16) & 255, (w >> 8) & 255, w & 255]
    i = 0
    while i < 4 and (0x20 <= b[i] < 0x7F or b[i] in (9, 10)):
        i += 1
    if i < 2 or any(x != 0 for x in b[i:]):
        return None
    s = "".join(chr(x) if x >= 32 else " " for x in b[:i])
    if s in ("..", "%s", "%d", "%c") or sum(ch.isalpha() for ch in s) >= max(2, i - 1):
        return s
    return None                                           # digits/punctuation only: most likely a float


def looks_text(words):
    """Words (as written, big-endian bytes) that spell text: a run of six printable or NUL bytes with four letters
    in a row. Floats and RGBA colours rarely do."""
    b = b"".join(w.to_bytes(4, "big") for w in words)
    for m in re.finditer(rb"[A-Za-z0-9 %._/:,\x00-]{6,}", b):
        if re.search(r"[A-Za-z]{4}", m.group(0).decode()):
            return m.group(0).decode()
    return None


def harmless(w):
    return w == 0 or w == int.from_bytes(w.to_bytes(4, "big"), "little")


SEV = {"high": 3, "medium": 2, "info": 1}


def wordev(f, texts=None):
    if not f:
        return ""
    ws = " ".join("%08X" % w for w in f["words"][:4])
    return (f"text {texts[0]!r}; " if texts else "") + "words " + ws


def merge(results):
    defs = {}
    for r in results:
        for d in r["defs"]:
            cur = defs.get(d["key"])
            if cur is None:
                defs[d["key"]] = dict(d)
            else:
                cur["words"] = (cur["words"] + d["words"])[:64]
                # one object defined in several files (the USA unit and each PAL fragment): every definition is complete, so the table
                # is the longest one, never their concatenation (a 3x table made a read at 0xB8 of an 0xA8-byte one "inside" it, r820)
                if len(d.get("bvals", [])) > len(cur.get("bvals", [])):
                    cur["bvals"] = list(d["bvals"])
                cur["hostadj"] = cur.get("hostadj", False) or d.get("hostadj", False)
                cur["wrapped"] |= d["wrapped"]
                cur["data"] |= d["data"]
    edges = collections.defaultdict(set)
    for r in results:
        for dst, src, _ in r["edges"]:
            edges[dst].add(src)

    numeric = set()
    for r in results:
        numeric.update(r["numeric"])
    cache = {}

    def facts(key, depth=0, seen=None):
        seen = seen if seen is not None else set()
        if key in seen or depth > 4:
            return None
        seen.add(key)
        d = defs.get(key)
        out = {"words": list(d["words"]) if d else [], "wrapped": bool(d and d["wrapped"]),
               "data": bool(d and d["data"]), "esz": d["esz"] if d else None, "cls": d["cls"] if d else None,
               "src": d, "first": d["first"] if d else None}
        for s in edges.get(key, ()):
            f = facts(s, depth + 1, seen)
            if f:
                out["words"] += f["words"]
                out["wrapped"] |= f["wrapped"]
                out["data"] |= f["data"]
                if out["src"] is None:
                    out["esz"], out["cls"], out["src"], out["first"] = f["esz"], f["cls"], f["src"], f["first"]
        return out

    def at_first(f, first):
        """Facts restricted to the first initialiser word when the view starts at the object's address."""
        if not (first and f and f["first"] is not None):
            return f
        wrapped, val = f["first"]
        g = dict(f)
        g["wrapped"] = bool(wrapped)
        g["words"] = [] if (wrapped or val is None) else [val]
        return g

    findings, seen = [], set()
    text_defs = set()

    def add(check, sev, file, line, sym, msg, ev=""):
        k = (check, file, line, sym)
        if k in seen:
            return
        seen.add(k)
        findings.append({"check": check, "sev": sev, "file": C.rel(file) or file, "line": line, "symbol": sym,
                         "msg": msg, "evidence": ev})

    for r in results:
        for v in r["views"]:
            if v["key"] not in cache:
                cache[v["key"]] = facts(v["key"])
            f = at_first(cache[v["key"]], v["first"])
            rs, rk = v["r"]
            qs, qk = v["q"]
            sym = v["name"]
            where = f"{v['rtype']} -> {v['qtype']} ({v['ctx']})"
            fsrc = f["src"] if f else None
            defloc = f" [def {C.rel(fsrc['file']) or fsrc['file']}:{fsrc['line']}]" if fsrc else ""
            store = "info" if v["ctx"] == "store" else None
            if v["ctx"] == "discard":
                continue                                  # `*(volatile u32 *)&x;` probes
            if rk == "float" and rs == 8 and qs < 8 and qk in ("int", "bytes"):
                if qs < 2 or v["copy"]:
                    continue                              # byte views of a double are copies/hashes
                add("B-f64split", store or ("high" if v["ctx"] in ("load", "arg") else "medium"), v["file"], v["line"], sym,
                    f"words of a double read through {where}")
            elif qk == "float" and qs == 8 and rs in (1, 2, 4) and rk in ("int", "float", "bytes"):
                ev = bool(f and (f["words"] or f["wrapped"] or f["data"]))
                if v["copy"]:
                    continue                              # 8-byte copy through a double lvalue
                add("B-f64pair", store or ("high" if ev else ("medium" if rs == 4 else "info")), v["file"], v["line"], sym,
                    f"double read from {rs}-byte units: {where}{defloc}", wordev(f))
            elif rk == "union" or (rs == 4 and rk == "int"):
                if qs >= 4 and qk != "bytes":
                    continue
                wrapped_only = f and f["wrapped"] and not [w for w in f["words"] if not harmless(w)]
                words = [w for w in (f["words"] if f else []) if not harmless(w)]
                if rk == "union" and not (f and (f["words"] or f["wrapped"])):
                    continue                              # a union without word initialiser evidence
                if wrapped_only:
                    continue                              # retail byte order already: a byte read is right
                texts = [looks_text(words)]
                texts = [t for t in texts if t]
                if words and texts:
                    if fsrc:
                        text_defs.add((fsrc["file"], fsrc["line"]))
                    add("B-text", store or ("medium" if v["ctx"] == "ptr" else "high"), v["file"], v["line"], sym,
                        f"text kept as numbers read through {where}{defloc}", wordev(f, texts))
                elif words:
                    add("B-word", store or ("medium" if v["ctx"] == "ptr" else "high"), v["file"], v["line"], sym,
                        f"words kept as numbers read through {where}{defloc}", wordev(f))
                elif f and f["words"]:
                    continue                              # only harmless words (0, palindromes)
                elif rk == "int" and v["ctx"] != "ptr" and v["byteish"] and not (f and f["esz"] in (1, 2)):
                    # a byte structure (colour) is the retail-order suspect; a char/u8 view of a word buffer is
                    # usually a buffer (info)
                    add("B-int-view", store or ("high" if v["key"] in numeric else "info"), v["file"], v["line"], sym,
                        f"integer object viewed as bytes: {where}" +
                        (" (assigned a number built with shifts/or)" if v["key"] in numeric else ""))
            elif rs in (1, 2) and rk in ("int", "bytes") and qs > rs and qk in ("int", "float"):
                if f and f["data"] and f["cls"] in ("int", "bytes") and not v["copy"]:
                    add("B-bytes", store or ("info" if v["ctx"] == "ptr" else "high"), v["file"], v["line"], sym,
                        f"initialised {rs}-byte data read through {where}{defloc}", wordev(f))
            elif rs == 2 and rk == "int" and qs == 1 and f and (f["data"]):
                add("B-int-view", store or "info", v["file"], v["line"], sym,
                    f"halfword object viewed as bytes: {where}{defloc}")
    vars_ = {}
    for r in results:
        for v in r["vars"]:
            cur = vars_.setdefault(v["key"], dict(v))
            if cur is not v:
                cur["wrapped"] |= v["wrapped"]
    for v in vars_.values():
        if v["wrapped"] or "fzgx_" in v["name"] or (v["file"], v["line"]) in text_defs:
            continue
        words = [w for w in v["words"] if not harmless(w)]
        t = looks_text(words)
        if t and sum(1 for w in words if decode_text(w)) >= 2:
            add("B-text-def", "medium", v["file"], v["line"], v["name"],
                "text kept as numbers in 4-byte integer members, no narrow view seen "
                "(other routes: offsets, FZGX_OWNER views)", "text " + repr(t))
    params = {}
    for r in results:
        params.update(r["params"])
    for r in results:
        for c in r["calls"]:
            for (i, qs, qk, qt) in params.get(c["callee"], ()):
                if i != c["idx"] or qk == "other":
                    continue
                rs, rk = c["r"]
                if rs == qs and rk == qk:
                    break
                if rk == "float" and qk == "int" and rs == qs:
                    break
                if rk == "int" and rs == 4 and qk in ("bytes",) or (rk == "int" and rs == 4 and qk == "int" and qs < 4):
                    kind = "narrow"
                elif rk in ("int", "bytes") and rs < 4 and qs > rs and qk in ("int", "float"):
                    kind = "wide"
                else:
                    break
                f = at_first(cache.setdefault(c["key"], facts(c["key"])), c["first"])
                hasdata = bool(f and (f["words"] or f["wrapped"] or f["data"]))
                words = [w for w in (f["words"] if f else []) if not harmless(w)]
                if kind == "narrow" and f and f["wrapped"] and not words:
                    break
                if f and f["esz"] in (1, 2) and kind == "narrow":
                    break                                 # the definition already holds bytes
                sev = "high" if (words and kind == "narrow") else ("medium" if (words or hasdata) else "info")
                add("B-argview", sev, c["file"], c["line"], c["name"],
                    f"{c['rtype']} object passed to {c['callee']} arg {i}, whose definition takes {qt} *"
                    + (" [" + wordev(f) + "]" if words else ""))
                break
    for r in results:
        for u in r["unions"]:
            add("B-f64union", "high", u["file"], u["line"], u["type"],
                f"union of a double and a word view `{u['member']}` (use FzgxF64Words) in {u['func']}")
    for r in results:
        for m in r["model"]:
            add("D-model", m["sev"], m["file"], m["line"], m["sym"], f"{m['what']} [{m['kind']}]")
    if "--no-disc" not in sys.argv:
        for f, ln, fn, msg, sev in disc_merge(results, int(opt("--disc-hops", DISC_HOPS))):
            add("D-file", sev, f, ln, fn, msg)
    if "--no-blob" not in sys.argv:
        bb = {(f["file"], f["line"]) for f in findings if f["check"] == "B-bytes"}
        for f, ln, fn, msg, sev, ev in blob_merge(results, defs, int(opt("--disc-hops", DISC_HOPS))):
            if ((C.rel(f) or f), ln) not in bb:       # a read B-bytes already reports is not a second row
                add("D-blob", sev, f, ln, fn, msg, ev)
    reads = {}
    for r in results:
        for k, v in r["reads"].items():
            e = reads.setdefault(k, {"name": v["name"], "ctx": {}})
            for c, (n, st) in v["ctx"].items():
                cur = e["ctx"].setdefault(c, [0, st])
                cur[0] += n
    for k, e in reads.items():
        f = facts(k)
        if not (f and f["wrapped"] and f["cls"] == "int" and f["esz"] == 4 and f["src"]):
            continue
        d = f["src"]
        direct = k in defs and defs[k]["wrapped"]
        for c, (n, st) in e["ctx"].items():
            if c == "copy":
                continue
            sev = "info" if c == "arg" else ("high" if direct or c == "deref" else "medium")
            add("B-wrapped", sev, st[0], st[1], e["name"],
                f"retail-byte-order word (FZGX_BE32_WORD, {C.rel(d['file']) or d['file']}:{d['line']}) "
                f"read as a number ({c}), {n} site(s)")
    return findings


def safe_macros(files, extra_dirs=()):
    """Names of macros whose body is one of the host-correct helpers (`#define __HI(x) FZGX_F64_HI(x)`), found
    in the scanned files and the include directories (followed through macros that expand to them)."""
    texts = []
    for f in files:
        texts.append(Path(f).read_text(errors="replace"))
    for d in list(extra_dirs) + [str(C.ROOT / "include")]:
        for h in Path(d).rglob("*.h"):
            texts.append(h.read_text(errors="replace"))
    defs = {}
    for t in texts:
        for m in re.finditer(r"(?m)^[ \t]*#[ \t]*define[ \t]+(\w+)(?:\([^)]*\))?[ \t]+((?:[^\n\\]|\\\n)*)", t):
            defs.setdefault(m.group(1), []).append(m.group(2))
    safe = set()
    for n, bodies in defs.items():                         # `(w)` under MWCC, a byte swap elsewhere
        if len(bodies) >= 2 and any(re.fullmatch(r"\(?\s*\w+\s*\)?\s*", b.strip()) for b in bodies) and \
                any("<< 24" in b or "<<24" in b or "<< 16" in b or "bswap" in b for b in bodies):
            safe.add(n)
    words = {n: [set(re.findall(r"\w+", b)) for b in bodies] for n, bodies in defs.items()}   # once: a search per (body, name) was 7 s
    for _ in range(3):
        for n, bodies in defs.items():
            if n not in safe and any(SAFE_BODY.search(b) or not safe.isdisjoint(w) for b, w in zip(bodies, words[n])):
                safe.add(n)
    return safe


def main():
    if "--files" in sys.argv:
        i = sys.argv.index("--files") + 1
        files = []
        while i < len(sys.argv) and not sys.argv[i].startswith("--"):
            files.append(sys.argv[i])
            i += 1
    else:
        files = C.source_files([], data=True)
    if opt("--include-dir"):
        C.ARGS[0:0] = ["-I", str(Path(opt("--include-dir")).resolve())]   # ahead of the tree: overrides headers
    global SKIP_LINE
    names = safe_macros(files, [opt("--include-dir")] if opt("--include-dir") else [])
    SAFE_NAMES.update(names)
    SKIP_LINE = re.compile(SAFE_BODY.pattern + "".join("|\\b%s\\b" % re.escape(n) for n in sorted(names)))
    results = list(C.scan([str(Path(f).resolve()) for f in files], scan_file, label="files", cache=True,
                          salt=(SKIP_LINE.pattern, sorted(SAFE_NAMES))))
    findings = merge(results)
    only = opt("--only")
    if only:
        findings = [f for f in findings if only in f["file"] or only in f["symbol"]]
    ms = SEV[opt("--min-sev", "info")]
    findings = [f for f in findings if SEV[f["sev"]] >= ms]
    findings.sort(key=lambda f: (f["check"], -SEV[f["sev"]], f["file"], f["line"]))
    counts = collections.Counter((f["check"], f["sev"]) for f in findings)
    errs = sum(r["errors"] for r in results)
    print(f"{len(results)} files, {len(findings)} findings ({errs} parse errors, "
          f"{sum(r['skipped'] for r in results)} initialisers over {MAX_VAR_BYTES} bytes skipped)")
    for (c, s), n in sorted(counts.items()):
        print(f"  {c:12} {s:7} {n}")
    if "--list" in sys.argv:
        for f in findings:
            print(f"{f['check']} {f['sev']} {f['file']}:{f['line']} {f['symbol']}: {f['msg']} {f['evidence']}")
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps({"counts": {f"{c}/{s}": n for (c, s), n in counts.items()},
                                                    "findings": findings}, indent=1) + "\n")
    if opt("--md"):
        md = ["# Byte-order audit (tools/portable/byteorder_audit.py)", "", f"{len(results)} files, {len(findings)} findings", ""]
        md += [f"- {c} / {s}: {n}" for (c, s), n in sorted(counts.items())]
        for chk in sorted({f["check"] for f in findings}):
            md += ["", f"## {chk}", "", "| sev | file:line | symbol | what | evidence |", "|---|---|---|---|---|"]
            md += [f"| {f['sev']} | {f['file']}:{f['line']} | {f['symbol']} | {f['msg']} | {f['evidence']} |"
                   for f in findings if f["check"] == chk]
        Path(opt("--md")).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__)
        sys.exit(0)
    main()
