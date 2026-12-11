#!/usr/bin/env python3
"""Library types placed in storage sized for PowerPC (the M-126 class).

M-126 (9739a3b3): `SndVoice` embedded the AXART articulators of the sound library in byte slots
(`u8 unk_70[8]; s32 unk_78; u8 unk_7C[8]; ... u8 unk_C8[0x20]`), each sized for the 32-bit layout and
passed to the library (`AXARTInitArtPitch(voice.unk_70)`, an implicit `u8 *` -> `AXART_PITCH *`
conversion). On LP64 `AXART_ART` is 16 bytes (next pointer + type) and `AXART_LFO` 40: every
AXARTInit* call wrote over the neighbouring articulator, the last one over the next voice, and the
console crashed in AXARTRemoveSound. No other audit saw it: padview_audit looks at private padded views,
overlay_audit O-size at explicit casts over a byte member (and lets the slot run to the end of the
record), stack_audit at stack sizes, hdr_audit at generated headers.

Every file is parsed twice with libclang (powerpc-none-eabi = retail layout, aarch64-none-elf = host; the
port's flags, `#if FZGX_RETAIL_LAYOUT` follows pointer width) and the two parses are paired by source
position. Only types whose size differs between the ABIs matter (a type of equal size cannot overrun a
slot that holds it on the console).

  (a) E-slot   An address of a member (`s->unk_70`, `&s->unk_70`, `&s->u[2]`, `(u8 *)s + ...` chains,
               a global or local array) reaches a record type T by an explicit cast `(T *)x`, by a call
               argument whose parameter is `T *` (implicit conversion, `void *` is skipped), or by an
               initialiser / assignment of a `T *` variable. Retail layout: T covers
               [off_r + rel, + sizeof_r(T)); the members that start inside that range are ABSORBED
               (the library writes them: `unk_78` is `AXART_PITCH::cents`), the first member at or past
               its end is the GUARD (the record end when none). Host layout: the write ends at
               off_h + rel + sizeof_h(T); it must not pass the host offset of the same guard.
                 HIGH    the write reaches the guard and overlaps a real member or the end of the record
                 MEDIUM  it overlaps only filler (`pad_*`, `unused`, ...), or the retail extent itself ends
                         inside a member (the console overlaps too: a wrong type)
  (a-tail) E-tail  Same, but the members of T end before the guard: only T's trailing alignment padding
               reaches the neighbour (a whole-object memset/copy/assignment does the damage); MEDIUM.
               Past-the-record-end overruns with no named member hit are MEDIUM (the record may be a partial
               view of a bigger object: AXOut.c `State`).
  (a') E-field An absorbed member whose offset inside T differs from the host offset of the library field
               at that retail offset (`unk_78` is read at 0x78 but the library writes cents elsewhere):
               HIGH when the sizes agree, else MEDIUM. This is what the `SND_ART_AT` checks of
               sasnd_core.c assert by hand.
  (a'') E-var  The slot is a global/static/local array whose host size is smaller than sizeof_h(T) while
               the retail array holds sizeof_r(T): HIGH.
  (b) E-embed  A record of game code (src/, include/ outside the library directories) embeds a library
               record by value (member or array) whose host size differs and the following members move
               on the host: INFO by default; MEDIUM when a following member is a filler or is named with
               its retail offset (`unk_78`, `pad_90`: a reader that goes by the number is wrong on the
               host) and the record has no CHECK_OFFSET / LAYOUT_OFFSETOF / CHECK_SIZE anywhere.
               Whether a reader really uses the retail offset is rawoff_audit / padview_audit's job.
  (c) E-stride `x * C`, `x / C`, `x % C` where C == sizeof_r(L) of a library record L named in the same
               function and sizeof_h(L) differs (stride_audit keys every record by its PowerPC size
               across the tree; this one is tied to a library type in the function). LOW: the whole tree
               measured 13 rows, all coincidences with 16/32/48-byte alignments (`/ 32` DMA granularity,
               MPEG macroblock rows); stride_audit is the tool for this class.

Library records are derived: declared under include/dolphin, include/sofdec, include/adx, include/msl,
include/runtime or include/sasnd (+ include/platform), with sizeof_r != sizeof_h; game types that widen
are reported too, tagged `game` (their layout is the project's own: typically a view or a pad that M-0xx
rows already handle).

What this adds over overlay_audit O-size: implicit conversions (call arguments, initialisers), the
absorbed/guard span (rather than the end of the record), the field-for-field check and the library-type
focus. Known false positives: a slot that is only handed to a library routine that never touches the
widened part (an AXART header slot never linked), a record viewed from a pointer that is checked elsewhere
(CHECK_OFFSET present: E-slot rows are still shown), `T *` parameters that receive a byte buffer that is
reallocated at run time by an allocation sized with sizeof(T) (E-var), code under `#ifdef __MWERKS__`.
Not seen: slot addresses reached through a local pointer variable, non-constant `+ k`, macros that
spell a raw byte offset (rawoff_audit / lp64_audit A).

Validation: `--rev 9739a3b3^ --only sasnd` reports unk_70, unk_7C, unk_88, unk_94, unk_A0, unk_AC, unk_C0,
unk_C8, unk_EC, unk_F4 of SndVoice (HIGH); the working tree reports none of them.

Usage (decomp root, system python3 with python3-clang):
  python3 tools/portable/libembed_audit.py [FILE.c ...] [--only SUBSTR] [--rev REV] [--all] [--jobs N]
        [--json OUT] [--md OUT] [--port PORT_ROOT]
  --only SUBSTR  report the rows whose file, symbol or type contains SUBSTR (the whole tree is still read, r790); FILE.c arguments report their file's rows
  --rev REV      read include/ and the listed (or selected) files from git revision REV
  --all          also print INFO and LOW rows
Exit status: 0 (findings are a report, not a failure).
"""
import ctypes
import json
import multiprocessing
import os
import re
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
import _only  # noqa: E402
import portflags  # noqa: E402

ci, K, ROOT = _clang.ci, _clang.K, _clang.ROOT
TK = ci.TypeKind
BO = ci.BinaryOperator
lib = ci.conf.lib
lib.clang_Cursor_Evaluate.argtypes = [ci.Cursor]
lib.clang_Cursor_Evaluate.restype = ctypes.c_void_p
lib.clang_EvalResult_getKind.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsLongLong.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsLongLong.restype = ctypes.c_longlong
lib.clang_EvalResult_dispose.argtypes = [ctypes.c_void_p]
lib.clang_getCursorUnaryOperatorKind.argtypes = [ci.Cursor]
UO_ADDR = 5
REV_TMP = []
FILLER = re.compile(r"^(pad|_pad|unused|fill|gap|reserved|dummy|_)", re.I)
HEXNAME = re.compile(r"^(?:unk|pad|_pad|field|data)_([0-9A-Fa-f]+)$")
LIBDIRS = ("include/dolphin/", "include/dolphin.h", "include/sofdec/", "include/adx/", "include/msl/",
           "include/runtime/", "include/sasnd/", "include/platform/")
SLOT_ELEMS = (TK.CHAR_S, TK.CHAR_U, TK.UCHAR, TK.SCHAR, TK.SHORT, TK.USHORT, TK.INT, TK.UINT, TK.LONG, TK.ULONG,
              TK.FLOAT, TK.DOUBLE, TK.LONGLONG, TK.ULONGLONG)


LIBC = {"memcpy", "memset", "memmove", "memcmp", "strcpy", "strncpy", "strcmp", "strncmp", "strcat", "strlen",
        "sprintf", "snprintf", "printf", "OSReport", "__memcpy", "__memset", "bzero", "DCFlushRange", "DCInvalidateRange",
        "DCStoreRange", "DCZeroRange", "memclr", "memchr", "strchr", "OSPanic", "sscanf"}


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


def const(c):
    r = lib.clang_Cursor_Evaluate(c)
    if not r:
        return None
    try:
        return lib.clang_EvalResult_getAsLongLong(r) if lib.clang_EvalResult_getKind(r) == 1 else None
    finally:
        lib.clang_EvalResult_dispose(r)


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


def is_lib(path):
    return bool(path) and path.startswith(LIBDIRS)


def unop(c):
    return lib.clang_getCursorUnaryOperatorKind(c) if c.kind == K.UNARY_OPERATOR else 0


def peel(c):
    """Skip parentheses and implicit conversions."""
    while c is not None and c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
        kids = list(c.get_children())
        if len(kids) != 1:
            break
        c = kids[0]
    return c


def pos(c):
    loc = c.location
    return (real(loc.file.name) if loc.file else None, loc.line, loc.column)


def rid_of(decl, t=None):
    """Stable id of a record across the two ABIs: file + name (typedef name for an anonymous struct)."""
    f = real(decl.location.file.name) if decl.location.file else None
    name = decl.spelling
    if not name or name.startswith(("struct (", "union (")):
        name = ""
        if t is not None:
            sp = t.spelling
            if sp and not sp.startswith(("struct", "union", "(")):
                name = sp.replace("const ", "").replace("volatile ", "").strip()
        if not name:
            name = "anon@%d" % decl.location.line
    return "%s:%s" % (f, name)


def members(t):
    out = []
    for f in t.get_fields():
        if f.is_bitfield():
            continue
        ft = f.type.get_canonical()
        out.append((f.spelling, f.get_field_offsetof() // 8, max(ft.get_size(), 0)))
    return out


def leaves(t, base=0, path="", depth=0, out=None):
    """[(offset, size, path)] of the scalar/array/pointer leaves of a record, nested records flattened."""
    out = [] if out is None else out
    if depth > 5:
        return out
    for f in t.get_fields():
        if f.is_bitfield():
            continue
        ft = f.type.get_canonical()
        off = base + f.get_field_offsetof() // 8
        name = (path + "." + f.spelling if path else f.spelling) if f.spelling else path
        if ft.kind == TK.RECORD:
            leaves(ft, off, name, depth + 1, out)
        elif ft.get_size() > 0:
            out.append((off, ft.get_size(), name))
    return out


class Extractor:
    def __init__(self, tu, main):
        self.tu, self.main = tu, main
        self.sites = {}     # (file, line, col, kind) -> payload
        self.sizes = {}     # rid -> (size, lib, file)
        self.types = {}     # rid -> (size, leaves) of the records a site or a prototype names
        self.owners = {}    # rid -> (size, members) of the records that own a slot
        self.protos = {}    # function name -> [rid | None per parameter] (definitions)
        self.embeds = {}    # rid -> payload
        self.defs = {}      # external array definitions: name -> size
        self.strides = {}   # (file, line, col) -> payload
        self.fn_types = None
        self.fn = None

    # ----- records
    def rec_info(self, ct, d):
        rid = rid_of(d, ct)
        if rid not in self.sizes:
            f = real(d.location.file.name) if d.location.file else None
            self.sizes[rid] = (ct.get_size(), is_lib(f), f)
        return rid

    def type_info(self, ct, d):
        rid = self.rec_info(ct, d)
        if rid not in self.types:
            self.types[rid] = (ct.get_size(), leaves(ct))
        return rid

    # ----- slots
    def slot_of(self, e, rel=0, depth=0):
        """(kind, decl, rel) when `e` evaluates to the address of a member / array variable."""
        e = peel(e)
        if e is None or depth > 8:
            return None
        if e.kind == K.MEMBER_REF_EXPR:
            ref = e.referenced
            if ref is None or ref.kind != K.FIELD_DECL:
                return None
            if e.type.get_canonical().kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
                return ("field", ref, rel)
            return None
        if e.kind == K.DECL_REF_EXPR:
            ref = e.referenced
            if ref is not None and ref.kind == K.VAR_DECL and ref.type.get_canonical().kind == TK.CONSTANTARRAY:
                et = ref.type.get_canonical().element_type.get_canonical()
                if et.kind in SLOT_ELEMS:
                    return ("var", ref, rel)
            return None
        if unop(e) == UO_ADDR:
            sub = peel(list(e.get_children())[0])
            if sub is None:
                return None
            if sub.kind == K.MEMBER_REF_EXPR:
                ref = sub.referenced
                if ref is not None and ref.kind == K.FIELD_DECL:
                    ft = ref.type.get_canonical()
                    if ft.kind == TK.POINTER:
                        return None
                    return ("field", ref, rel)
                return None
            if sub.kind == K.ARRAY_SUBSCRIPT_EXPR:
                kids = list(sub.get_children())
                i = const(kids[1]) if len(kids) == 2 else None
                if i is None:
                    return None
                return self.slot_of(kids[0], rel + i * max(sub.type.get_canonical().get_size(), 1), depth + 1)
            if sub.kind == K.DECL_REF_EXPR:
                return self.slot_of(sub, rel, depth + 1)
            return None
        if e.kind == K.CSTYLE_CAST_EXPR:
            t = e.type.get_canonical()
            kids = list(e.get_children())
            if t.kind == TK.POINTER and kids and t.get_pointee().get_canonical().kind != TK.RECORD:
                return self.slot_of(kids[-1], rel, depth + 1)
            return None
        if e.kind == K.BINARY_OPERATOR and e.binary_operator in (BO.Add, BO.Sub):
            kids = list(e.get_children())
            if len(kids) != 2:
                return None
            n = const(kids[1])
            if n is None:
                return None
            pt = kids[0].type.get_canonical()
            if pt.kind == TK.CONSTANTARRAY:
                sz = pt.element_type.get_canonical().get_size()
            elif pt.kind == TK.POINTER:
                sz = pt.get_pointee().get_canonical().get_size()
            else:
                return None
            return self.slot_of(kids[0], rel + (n if e.binary_operator == BO.Add else -n) * max(sz, 1), depth + 1)
        return None

    def site(self, c, expr, ptype, pending=None):
        """Record the conversion of `expr` (a slot address) to pointer type `ptype` (a record pointer), or,
        with `pending=(callee, argument index)`, to an opaque parameter whose real type a definition gives."""
        pt = ptype.get_canonical()
        if pt.kind != TK.POINTER:
            return
        tt = pt.get_pointee().get_canonical()
        td = None
        if pending is None:
            if tt.kind != TK.RECORD or tt.get_size() <= 0:
                return
            td = tt.get_declaration()
        s = self.slot_of(expr)
        if s is None:
            return
        kind, decl, rel = s
        key = pos(c) + (kind,)
        if key[0] is None:
            return
        payload = dict(kind=kind, rel=rel, fn=self.fn, pending=pending)
        if td is not None:
            payload["trid"] = self.type_info(tt, td)
            payload["tname"] = td.spelling or payload["trid"].split(":", 1)[1]
        ft = decl.type.get_canonical()
        et = ft
        while et.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            et = et.element_type.get_canonical()
        if kind == "field":
            par = decl.semantic_parent
            if par is None or par.kind != K.STRUCT_DECL:
                return
            pty = par.type.get_canonical()
            orid = rid_of(par, par.type)
            if orid not in self.owners:
                self.owners[orid] = (pty.get_size(), members(pty))
            payload.update(owner=orid, fname=decl.spelling, foff=decl.get_field_offsetof() // 8,
                           fsize=max(ft.get_size(), 0))
            # a record-typed member (or array of them) viewed as the same record: not a slot problem
            if td is not None and et.kind == TK.RECORD and et.get_declaration() == td:
                return
        else:
            payload.update(vname=decl.spelling, vsize=ft.get_size(),
                           local=decl.semantic_parent is not None and decl.semantic_parent.kind != K.TRANSLATION_UNIT,
                           ext=decl.linkage == ci.LinkageKind.EXTERNAL,
                           isdef=decl.storage_class != ci.StorageClass.EXTERN)
        self.sites[key] = payload

    # ----- walk
    def visit(self, c):
        k = c.kind
        if k == K.CSTYLE_CAST_EXPR:
            kids = list(c.get_children())
            if kids:
                self.site(c, kids[-1], c.type)
        elif k == K.CALL_EXPR:
            callee = c.referenced
            if callee is not None and callee.kind == K.FUNCTION_DECL:
                params = list(callee.get_arguments())
                for i, (p, a) in enumerate(zip(params, c.get_arguments())):
                    pa = peel(a)
                    if pa is None or pa.kind == K.CSTYLE_CAST_EXPR:
                        continue
                    pp = p.type.get_canonical()
                    if pp.kind != TK.POINTER:
                        continue
                    if pp.get_pointee().get_canonical().kind == TK.RECORD:
                        self.site(a, a, p.type)
                    elif callee.spelling not in LIBC:
                        self.site(a, a, p.type, pending=(callee.spelling, i))
        elif k == K.VAR_DECL:
            kids = list(c.get_children())
            init = kids[-1] if kids and kids[-1].kind not in (K.TYPE_REF, K.PARM_DECL) else None
            if init is not None and c.type.get_canonical().kind == TK.POINTER and peel(init) is not None \
                    and peel(init).kind != K.CSTYLE_CAST_EXPR:
                self.site(c, init, c.type)
        elif k == K.BINARY_OPERATOR and c.binary_operator == BO.Assign:
            kids = list(c.get_children())
            if len(kids) == 2 and kids[0].type.get_canonical().kind == TK.POINTER and peel(kids[1]) is not None \
                    and peel(kids[1]).kind != K.CSTYLE_CAST_EXPR:
                self.site(kids[1], kids[1], kids[0].type)
        elif k == K.BINARY_OPERATOR and c.binary_operator in (BO.Mul, BO.Div, BO.Rem):
            kids = list(c.get_children())
            if len(kids) == 2:
                v = const(kids[1])
                if v is not None and v >= 0x10 and const(kids[0]) is None:
                    self.strides[pos(c)] = dict(c=v, fn=self.fn, types=self.fn_types)
        if k in (K.MEMBER_REF_EXPR, K.DECL_REF_EXPR, K.CSTYLE_CAST_EXPR, K.CALL_EXPR) and self.fn_types is not None:
            self.note_type(c.type)
        for ch in c.get_children():
            self.visit(ch)

    def note_type(self, t):
        t = t.get_canonical()
        while t.kind in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            t = (t.get_pointee() if t.kind == TK.POINTER else t.element_type).get_canonical()
        if t.kind == TK.RECORD and t.get_size() > 0:
            d = t.get_declaration()
            self.fn_types.add(self.rec_info(t, d))

    def proto(self, fn):
        """Record-pointer parameters of a definition: the library's own prototype of a function that other
        files declare with `void *` (extern void AXARTInitArtPitch(void *);)."""
        rids = []
        for p in fn.get_arguments():
            pp = p.type.get_canonical()
            rid = None
            if pp.kind == TK.POINTER:
                tt = pp.get_pointee().get_canonical()
                if tt.kind == TK.RECORD and tt.get_size() > 0:
                    rid = self.type_info(tt, tt.get_declaration())
            rids.append(rid)
        if any(rids):
            self.protos[fn.spelling] = rids

    def embed(self, c):
        """Game records that embed another record by value."""
        d = c
        f = real(d.location.file.name) if d.location.file else None
        if f is None or is_lib(f) or not d.is_definition():
            return
        t = d.type.get_canonical()
        got = []
        for fl in t.get_fields():
            if fl.is_bitfield():
                continue
            ft = fl.type.get_canonical()
            et, n = ft, 1
            while et.kind == TK.CONSTANTARRAY:
                n *= max(et.element_count, 1)
                et = et.element_type.get_canonical()
            if et.kind == TK.RECORD and et.get_size() > 0:
                ed = et.get_declaration()
                got.append(dict(erid=self.rec_info(et, ed), esize=et.get_size(), n=n))
            else:
                got.append(None)
        if not any(got):
            return
        rid = rid_of(d, d.type)
        self.embeds[rid] = dict(file=f, line=d.location.line, size=t.get_size(), members=members(t),
                                kinds=got, name=d.spelling or rid.split(":", 1)[1])

    def run(self):
        for ch in self.tu.cursor.get_children():
            f = ch.location.file
            if f is None:
                continue
            if ch.kind == K.STRUCT_DECL:
                self.embed(ch)
            elif ch.kind == K.TYPEDEF_DECL:
                for g in ch.get_children():
                    if g.kind == K.STRUCT_DECL:
                        self.embed(g)
            elif ch.kind == K.FUNCTION_DECL and self.main.endswith("libembed_all.c") and real(f.name):
                self.proto(ch)
            elif ch.kind == K.FUNCTION_DECL and ch.is_definition():
                if f.name == self.main or (real(f.name) and not is_lib(real(f.name))):
                    self.proto(ch)
                    self.fn, self.fn_types = ch.spelling, set()
                    self.visit(ch)
                    self.fn = self.fn_types = None
            elif ch.kind == K.VAR_DECL and f.name == self.main:
                if ch.storage_class != ci.StorageClass.EXTERN and ch.linkage == ci.LinkageKind.EXTERNAL:
                    self.defs[ch.spelling] = ch.type.get_canonical().get_size()
                self.visit(ch)


def per_file(job):
    path, name, argsa, argsp = job
    idx = ci.Index.create()
    res = {}
    for abi, args in (("h", argsa), ("r", argsp)):
        tu = idx.parse(path, args=args, options=0)
        ex = Extractor(tu, path)
        try:
            ex.run()
        except Exception as e:  # noqa: BLE001 - one odd construct must not drop the file
            return {"path": name, "error": "%s: %r" % (abi, e)}
        res[abi] = ex
    h, r = res["h"], res["r"]
    out = dict(path=name, sites={}, sizes={}, embeds={}, strides={}, types={}, owners={}, protos={},
               defs={k: (v, r.defs.get(k)) for k, v in h.defs.items()})
    widen = {rid for rid, (sz, lb, f) in h.sizes.items() if rid in r.sizes and r.sizes[rid][0] != sz}
    for k, v in h.sites.items():
        rv = r.sites.get(k)
        if rv is None:
            continue
        if v.get("trid") and v["trid"] not in widen:
            continue            # a type of equal size cannot overrun a slot that holds it on the console
        out["sites"][k] = (v, rv)
        for ex_ in (h, r):
            if v["kind"] == "field":
                out["owners"][(v["owner"], "h" if ex_ is h else "r")] = ex_.owners.get(v["owner"])
    for rid, (sz, lb, f) in h.sizes.items():
        rr = r.sizes.get(rid)
        out["sizes"][rid] = (sz, rr[0] if rr else None, lb, f)
    for rid in {v["trid"] for v, _ in out["sites"].values() if v.get("trid")} | \
            {x for ids in h.protos.values() for x in ids if x in widen}:
        if rid in h.types and rid in r.types:
            out["types"][rid] = (h.types[rid], r.types[rid])
    for fn, ids in h.protos.items():
        if any(x in widen for x in ids if x):
            out["protos"][fn] = [x if x in widen else None for x in ids]
    for rid, v in h.embeds.items():
        out["embeds"][rid] = (v, r.embeds.get(rid))
    for k, v in h.strides.items():
        out["strides"][k] = dict(v, types=sorted(x for x in (v["types"] or ()) if x in widen))
    return out


per_file = _clang.job_cached(per_file)


# --------------------------------------------------------------------------- evaluation


def offset_of(members_, name):
    for n, o, s in members_:
        if n == name:
            return o, s
    return None


def judge_field(h, r, ho, ro, th, tr):
    """Findings of one member-slot site: list of (class, rank, message). `ho`/`ro`: (size, members) of the
    owner record on the host / on PowerPC, `th`/`tr`: (size, leaves) of the converted-to type."""
    out = []
    tsize_h, tsize_r = th[0], tr[0]
    if tsize_h == tsize_r:
        return out
    f_name = h["fname"]
    owner = h["owner"].split(":", 1)[1]
    tname = h.get("tname") or "?"
    start_r, end_r = r["foff"] + r["rel"], r["foff"] + r["rel"] + tsize_r
    start_h, end_h = h["foff"] + h["rel"], h["foff"] + h["rel"] + tsize_h
    r_mem = [m for m in ro[1] if m[0] != f_name]
    absorbed = [m for m in r_mem if r["foff"] < m[1] < end_r and m[0]]
    guard = None
    for m in sorted(r_mem, key=lambda m: m[1]):
        if m[1] >= end_r and m[1] >= r["foff"] + r["fsize"]:
            guard = m
            break
    # slot too small on the console too: the type is wrong, or the slot's tail belongs to the neighbour
    mid = [m for m in r_mem if r["foff"] < m[1] < end_r < m[1] + m[2] and not FILLER.match(m[0] or "_")]
    if mid:
        out.append(("E-slot", "MEDIUM", "%s over %s.%s: retail extent ends inside %s (0x%X..0x%X) already on PowerPC" % (
            tname, owner, f_name, mid[0][0] or "?", mid[0][1], mid[0][1] + mid[0][2])))
        return out
    absorbed_names = {m[0] for m in absorbed}
    if guard is not None:
        gh = offset_of(ho[1], guard[0])
        g_h = gh[0] if gh else ho[0]
        gname = guard[0]
    else:
        g_h, gname = ho[0], "<end of %s>" % owner
    if end_h > g_h:
        hit = [m for m in ho[1] if m[0] != f_name and m[0] not in absorbed_names
               and m[1] < end_h and m[1] + m[2] > start_h and m[1] >= h["foff"]]
        beyond = guard is None and end_h > ho[0]
        names = [m[0] for m in hit]
        real_hit = [n for n in names if not FILLER.match(n or "_")]
        content_h = max((o + z for o, z, _ in th[1]), default=tsize_h)
        cls, rank = "E-slot", "HIGH" if real_hit else "MEDIUM"
        if real_hit and h["foff"] + h["rel"] + content_h <= g_h:
            cls, rank = "E-tail", "MEDIUM"      # only T's trailing alignment padding reaches the neighbour
        out.append((cls, rank, "%s (host 0x%X, PPC 0x%X) written over %s.%s at 0x%X%s..0x%X; guard %s at 0x%X "
                    "(PPC 0x%X); overwrites %s%s" % (
                        tname, tsize_h, tsize_r, owner, f_name, h["foff"], "+%d" % h["rel"] if h["rel"] else "", end_h,
                        gname, g_h, guard[1] if guard else ro[0],
                        ", ".join(names) or "nothing named", " and past the record end" if beyond else "")))
    # absorbed members vs the library field at the same retail offset
    ht = {n: (o, s) for o, s, n in th[1]}
    for m in absorbed:
        rl = m[1] - start_r
        leaf = [(o, s, n) for o, s, n in tr[1] if o == rl]
        if not leaf:
            continue
        lo, ls, ln = leaf[0]
        if ln not in ht:
            continue
        want = start_h + ht[ln][0]
        got = offset_of(ho[1], m[0])
        if got is None or got[0] == want:
            continue
        out.append(("E-field", "HIGH" if m[2] == ls else "MEDIUM",
                    "%s.%s is read at host 0x%X but %s::%s lives at 0x%X (PPC: both at 0x%X)" % (
                        owner, m[0], got[0], tname, ln, want, m[1])))
    return out


def judge_var(h, r, th, tr, defs):
    if th[0] == tr[0]:
        return []
    vh, vr, note = h["vsize"], r["vsize"], ""
    if h["ext"] and not h["isdef"]:
        d = defs.get(h["vname"])
        if d is not None and d[1] is not None:
            vh, vr, note = d[0], d[1], " (definition)"
        else:
            note = " (declared size; definition not scanned)"
    ah = vh - h["rel"]
    ar = vr - r["rel"]
    if ar >= tr[0] and 0 < ah < th[0]:
        return [("E-var", "HIGH", "%s %s[%d bytes%s] holds %s on PowerPC (0x%X) but %s is 0x%X on the host" % (
            "local" if h["local"] else "global", h["vname"], vh, note, h.get("tname"), tr[0], h.get("tname"), th[0]))]
    return []


def evaluate(results, sizes_all):
    findings = []
    seen = set()
    types, owners, protos, defs = {}, {}, {}, {}
    for res in results:
        defs.update(res["defs"])
        types.update(res["types"])
        owners.update(res["owners"])
        for fn, ids in res["protos"].items():
            old = protos.get(fn)
            protos[fn] = ids if old is None or old == ids else [a if a == b else None for a, b in zip(old, ids)]
    for res in results:
        for key, (h, r) in res["sites"].items():
            if key in seen:
                continue
            seen.add(key)
            hh, rr = dict(h), dict(r)
            if h.get("pending"):
                fn, i = h["pending"]
                ids = protos.get(fn)
                trid = ids[i] if ids and i < len(ids) else None
                if trid is None or trid not in types:
                    continue
                hh["trid"] = rr["trid"] = trid
                hh["tname"] = trid.split(":", 1)[1]
            tr_id = hh.get("trid")
            if tr_id is None or tr_id not in types:
                continue
            th, tr = types[tr_id]
            if hh["kind"] == "field":
                ho, ro = owners.get((hh["owner"], "h")), owners.get((hh["owner"], "r"))
                if not ho or not ro:
                    continue
                rows = judge_field(hh, rr, ho, ro, th, tr)
            else:
                rows = judge_var(hh, rr, th, tr, defs)
            lib_t = sizes_all.get(tr_id, (0, 0, False, None))[2]
            for cls, rank, msg in rows:
                findings.append(dict(cls=cls, rank=rank, file=key[0], line=key[1], fn=hh["fn"] or "", sym=(
                    hh.get("fname") and hh["owner"].split(":", 1)[1] + "." + hh["fname"]) or hh.get("vname", ""),
                    type=hh["tname"], lib=bool(lib_t), msg=msg))
    # (b) embeds
    emb = {}
    for res in results:
        for rid, (v, rv) in res["embeds"].items():
            emb[rid] = (v, rv)
    check_text = None
    for rid, (v, rv) in sorted(emb.items()):
        if rv is None:
            continue
        for i, kd in enumerate(v["kinds"]):
            if not kd:
                continue
            sz = sizes_all.get(kd["erid"])
            if not sz or sz[1] is None or sz[0] == sz[1] or not sz[2]:
                continue
            name = v["members"][i][0] if i < len(v["members"]) else "?"
            mh, mr = v["members"], rv["members"]
            if len(mh) != len(mr) or i >= len(mr):
                continue
            moved = []
            for j in range(i + 1, len(mh)):
                dh, dr = mh[j][1] - mh[i][1], mr[j][1] - mr[i][1]
                if mh[j][0] == mr[j][0] and dh != dr:
                    moved.append(mh[j])
            if not moved:
                continue
            tagged = [m for m in moved if FILLER.match(m[0] or "_") or (
                HEXNAME.match(m[0] or "") and int(HEXNAME.match(m[0]).group(1), 16) == mr[mh.index(m)][1])]
            if check_text is None:
                check_text = tree_text()
            sname = v["name"]
            checked = re.search(r"(?:CHECK_OFFSET|CHECK_SIZE|LAYOUT_OFFSETOF|LAYOUT_SIZEOF|CHECK_OFFSET_FIXED)\(\s*"
                                + re.escape(sname) + r"\b", check_text) is not None
            rank = "MEDIUM" if tagged and not checked else "INFO"
            findings.append(dict(cls="E-embed", rank=rank, file=v["file"], line=v["line"], fn="", sym=sname + "." + name,
                                 type=kd["erid"].split(":", 1)[1], lib=True,
                                 msg="%s embeds %s%s (host 0x%X, PPC 0x%X); %d later member(s) move on the host (%s)%s%s" % (
                                     sname, kd["erid"].split(":", 1)[1], "[%d]" % kd["n"] if kd["n"] > 1 else "", sz[0],
                                     sz[1], len(moved), ", ".join(m[0] for m in moved[:4]),
                                     "; retail-offset named: " + ", ".join(m[0] for m in tagged[:3]) if tagged else "",
                                     "; layout checked" if checked else "")))
    # (c) strides
    for res in results:
        for key, st in res["strides"].items():
            if key in seen or key[0] is None:
                continue
            seen.add(key)
            for rid in st["types"]:
                sz = sizes_all.get(rid)
                if sz and sz[2] and sz[1] is not None and sz[0] != sz[1] and sz[1] == st["c"]:
                    findings.append(dict(cls="E-stride", rank="LOW", file=key[0], line=key[1], fn=st["fn"] or "",
                                         sym=rid.split(":", 1)[1], type=rid.split(":", 1)[1], lib=True,
                                         msg="literal 0x%X is sizeof(%s) on PowerPC; the host size is 0x%X" % (
                                             st["c"], rid.split(":", 1)[1], sz[0])))
                    break
    return findings


_TREE = {}


def tree_text():
    if "t" not in _TREE:
        parts = []
        for base in ("src", "include"):
            for p in (ROOT_TREE / base).rglob("*"):
                if p.suffix in (".c", ".h"):
                    try:
                        parts.append(p.read_text("utf-8", "replace"))
                    except OSError:
                        pass
        _TREE["t"] = "\n".join(parts)
    return _TREE["t"]


ROOT_TREE = ROOT


def main():
    global ROOT_TREE
    port = Path(opt("--port") or os.environ.get("FZGX_PORT") or ROOT / ".fzgx/portable/port")
    rev = opt("--rev")
    valued = {"--only", "--jobs", "--json", "--md", "--rev", "--port"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    root = ROOT
    if rev:
        tmp = Path(tempfile.mkdtemp(prefix="libembed_rev_")).resolve()
        REV_TMP.append(tmp)
        subprocess.run("git archive %s include src | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=ROOT)
        root = ROOT_TREE = tmp
    common = portflags.clang_front(port) + ["-I", str(root / "include"), "-I", str(port / "build/probe/include"), *portflags.version_defines("GFZE01"), "-ferror-limit=0", "-w"]
    # --only narrows the rows, not the parse: the sizes of the game's own records come from the files that define them (r790);
    # explicit files are reported on, the rest of the tree is still read
    files = _clang.source_files(_only.read_all(sys.argv), data=True)
    files += [f for f in explicit if f not in files]
    jobs = []
    for f in files:
        p = root / f
        if p.exists():
            inc = ["-I", str(p.parent)]
            jobs.append((str(p), f, ["--target=aarch64-none-elf"] + common + inc,
                         ["--target=powerpc-none-eabi"] + common + inc))
    all_inc = Path(tempfile.mkdtemp(prefix="libembed_all_")).resolve() / "libembed_all.c"
    heads = sorted(str(p.relative_to(root / "include")) for d in LIBDIRS if d.endswith("/")
                   for p in (root / d[:-1]).rglob("*.h"))
    all_inc.write_text("".join('#include "%s"\n' % h for h in heads))
    lib_job = (str(all_inc), "libembed_all.c", jobs[0][2] if jobs else [], jobs[0][3] if jobs else [])
    njobs = int(opt("--jobs", os.cpu_count() or 1))
    if njobs <= 1 or len(jobs) <= 1:
        it, pool = map(per_file, jobs), None
    else:
        pool = multiprocessing.get_context("fork").Pool(njobs)
        it = pool.imap(per_file, jobs, chunksize=2)
    results, sizes_all = [], {}
    try:
        first = per_file(lib_job)
        results.append(first)
        sizes_all.update(first["sizes"])
        for n, r in enumerate(it, 1):
            if n % 250 == 0:
                print(f"{n}/{len(jobs)} files", file=sys.stderr)
            if r.get("error"):
                print(f"extract error {r['path']}: {r['error']}", file=sys.stderr)
                continue
            results.append(r)
            for rid, v in r["sizes"].items():
                sizes_all[rid] = v
    finally:
        if pool is not None:
            pool.close()
            pool.join()
    findings = evaluate(results, sizes_all)
    only = opt("--only")
    show_all = "--all" in sys.argv
    order = {"HIGH": 0, "MEDIUM": 1, "LOW": 2, "INFO": 3}
    findings = sorted(findings, key=lambda f: (order[f["rank"]], f["cls"], f["file"], f["line"], f["sym"]))
    if explicit:
        findings = [f for f in findings if f["file"] in explicit]
    if only:
        findings = [f for f in findings if only in f["file"] or only in f["sym"] or only in f["fn"] or only in f["type"]]
    shown = [f for f in findings if show_all or f["rank"] in ("HIGH", "MEDIUM")]
    cnt = defaultdict(int)
    for f in findings:
        cnt[(f["cls"], f["rank"])] += 1
    head = "# libembed_audit\n\n%d finding(s): %s\n" % (
        len(findings), ", ".join("%s %s %d" % (c, r, n) for (c, r), n in sorted(cnt.items())))
    lines = [head]
    for f in shown:
        lines.append("- [%s %s%s] %s:%d %s%s: %s" % (f["cls"], f["rank"], "" if f["lib"] else " game", f["file"], f["line"],
                                                  (f["fn"] + " ") if f["fn"] else "", f["sym"], f["msg"]))
    text = "\n".join(lines) + "\n"
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(findings, indent=1))
    if opt("--md"):
        Path(opt("--md")).write_text(text)
    print(text)


if __name__ == "__main__":
    main()
