#!/usr/bin/env python3
"""Audit: big-endian disc/stream bytes read natively by the little-endian host (the r245 mpvabdec.c class).

The console reads its disc files, Sofdec/ADX stream chunks and memory-card images with plain 16/32-bit
loads; the host must go through FZGX_BE*_LOAD (or assemble the bytes). This class bit GCMF models, .skl/.mta
files, mpvabdec.c (`next_buffer = *stream++` read the MPEG video bitstream natively for every DCT block), SFD
start codes, button byte tables read as u32, AIFF and the save CRC. byteorder_audit.py's D-file check follows a
disc read only through a few shapes and rates every untyped-pointer reader `medium` ("origin not found"): the
real defect hid among 430 such rows. This audit models the sources and the propagation explicitly, adds the
reader shapes, and ranks each native access.

  python3 tools/portable/stream_audit.py [--only SUBSTR] [--scope SUBSTR] [--rev REV] [--files F.c ...] [--all]
        [--hops N] [--jobs N] [--list] [--json OUT] [--md OUT] [--triage FILE] [--no-triage]

Ranks (one row per read, deduplicated by file/line/function; a row's `check` is S-<rank>):
  proved     a pointer reaching the read is traced to a known disc/stream source (below) through assignments, members,
             returns and views, without crossing a call argument (`--hops` bounds the calls a `likely` trace may
             cross, default 2) and without a heuristic link; the read is a native 2/4/8-byte number (an integer, a
             float, a field of a record) with no FZGX_BE*/swap/__lwbrx/byte-wise assembly.
  likely     either the same trace through a heuristic link (a field matched by name, a function pointer member,
             the retail-offset link of two views of one context), or a source of weaker provenance (ARAM DMA,
             memory-card data: the port writes card data in host order) , or no origin but the SHAPE of a
             stream reader: a pointer that the function walks (`*p++`, `p += n`) read through `u32 *`/`u16 *` or a
             cast from a byte/void pointer, whose value is shifted/masked (bit reader), compared with a magic
             (MPEG start code 0x000001xx, a printable four-character code, 'GCMF'), or the pointer is named like a
             stream (stream, bits, words, buf, src...).
  n/a        already host-correct: FZGX_BE*_LOAD/STORE, fzgx_be*, __lwbrx/__lhbrx intrinsics over a stream
             pointer (counted; listed with --all), a buffer converted in place by the host.
  triaged    a proved/likely row read by a person and cleared (tools/portable/stream_triage.json, a list of
             {file, fn, why}, why mandatory). Listed with --all.

Sources (`SOURCES`, `MEMBER_SOURCES`): the buffer argument of DVDRead/DVDReadAsync/DVDReadPrio/DVDReadAsyncPrio/
DVDReadAbsAsync[Prio] and of main_rel's file loader fn_1_458A0/fn_1_45964; the destination of ARStartDMA/
ARQPostRequest when the transfer is ARAM -> main memory (type 1 or not a constant; ranked likely: ARAM holds
whatever the game uploaded); CARDRead/CARDReadAsync/__CARDRead (likely); every function that passes a byte/void
pointer parameter on to one of these (found by the merge: avfile.c's readers, fn_80006354, load.c); and the
`data` member of every SJCK chunk (the Sofdec/ADX stream interface: `->get_chunk(sj, ch, n, &chunk)` is an
indirect call, so the chunk record is the source, wherever it is copied). fn_1_45D0 is a heap allocator and
fn_8004A550 an ADX stream setter: neither is a source.

Propagation (flow-insensitive, per variable): assignments in both directions for the buffer itself and forwards for
what is derived from it (p + n, p++, (uptr)p & ~3, &p[i]), struct members and globals by USR, returns of
functions, call arguments into parameters (`P:fn:i`), `memcpy`-like copies, a two-level pointer (`(*stream)++`,
`&local` passed to a parameter), function pointer members (`ctx->cb = fn; ctx->cb(a, b)`: the arguments reach
fn's parameters), and fields linked across views: two records that share three or more named slots at the same
retail (PowerPC) offset, two of them under the same name, link their pointer members at the same offset
(MPVABDECContext.stream / MPVContext_u1.bit_reader.words), plus a link by identical non-generic member name
between records of one module. The link edges are heuristic: a read reached through one is `likely`.

Skipped: reads of 1-byte data, 8-byte integers that are address slots (`long`, `uptr`), stores, address-of,
sizeof, lines under FZGX_BE*/FZGX_F64_ spellings, buffers a host pass converts in place (a store whose value is
a shift over a read of the same buffer, a call to a swap helper on it, a callee that does it to its parameter),
the boot FST read and retail-only code (OSReboot.c, OSLink.c: the disc image is not host data there).

Pools and handles are not followed: variables with 5+ distinct assigned sources or 40+ uses, names containing
`Arena`, OSAlloc*/OSInitAlloc*/OSFree*, fn_1_45D0, fn_1_4630 and fn_80070CF8 (allocators hold host and disc data
alike; without this cut the arena bounds made every allocation a disc buffer). A buffer that a host pass converts in
place is dropped: a store whose value is a BE load or a shift over a read of the same object, a `memcpy` back over
the object a BE load read, a call to a swap/endian helper, a callee that does one to its parameter; the
conversion covers what is assigned from/to the object (three steps, returns included).

Validation (r250), `--rev REV` (extracts `git archive REV include src` to a scratch directory; `--scope SUBSTR`
narrows the files):
  c0d81a39^   (a3d98353 only touched docs/, a3d98353^ already has the fix) mpvabdec.c: `next_buffer = *stream++`
              proved in MPVABDEC_IntraBlock and MPVABDEC_IntraBlockDc11 (SJCK.data -> `ptr` -> bit_reader.words ->
              MPVABDECContext.stream, the last step a retail-offset view link), likely in mpvabdec_DecodeNonIntraAC
              and mpvabdec_AdvanceFirst (`*(*stream)++` through a parameter);
  0bafe3fc^   rob.c .skl/.mta words read natively after fn_1_12A8A4: proved in fn_1_9012C, fn_1_9012C_cycle,
              fn_1_913FC, fn_1_95950; likely in game_b.c/motasglist*.c readers;
  HEAD        1 proved row (rob.c fn_1_95950 line 7675, `*v16->unk_208[0].unk_4`: a native u16 of a loaded .skl next
              to FZGX_BE16_LOAD at 7607), the rest triaged or `likely`.
"""
import collections
import ctypes
import json
import linecache
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

if __name__ == "__main__" and ("-h" in sys.argv[1:] or "--help" in sys.argv[1:]):
    print(__doc__)
    sys.exit(0)

sys.path.insert(0, str(Path(__file__).resolve().parent))
import _clang as C  # noqa: E402
import byteorder_audit as B  # noqa: E402

ci = C.ci
K = C.K
TK = ci.TypeKind
INTKINDS, FLOATKINDS, ARRKINDS = B.INTKINDS, B.FLOATKINDS, B.ARRKINDS
canon, size, kids, strip_all, is_addr, is_deref, key_of_decl = B.canon, B.size, B.kids, B.strip_all, B.is_addr, \
    B.is_deref, B.key_of_decl
BO = ci.BinaryOperator
REV_TMP = []
HERE = Path(__file__).resolve().parent

# --- sources ---------------------------------------------------------------------------------------------------
# name -> (buffer argument index, grade, direction argument index or None). grade: "disc" proved,
# "aram" / "card" likely. ARStartDMA(type, mram, aram, len): type 1 = ARAM -> MRAM;
# ARQPostRequest(req, owner, type, prio, source, dest, len, cb): type 1 = ARAM -> MRAM, destination = argument 5.
SOURCES = {
    "DVDRead": (1, "disc", None), "DVDReadPrio": (1, "disc", None), "DVDReadAsync": (1, "disc", None),
    "DVDReadAsyncPrio": (1, "disc", None), "DVDReadAbsAsync": (1, "disc", None),
    "DVDReadAbsAsyncPrio": (1, "disc", None),
    "fn_1_458A0": (1, "disc", None), "fn_1_45964": (1, "disc", None),      # main_rel file loader (load.c)
    "ARStartDMA": (1, "aram", 0), "ARQPostRequest": (5, "aram", 2),
    "CARDRead": (1, "card", None), "CARDReadAsync": (1, "card", None),
}
# (struct name regex, member) of records that hold stream chunks handed out by an indirect interface call
MEMBER_SOURCES = [(re.compile(r"SJCK$"), "data", "disc")]
SWAP_CALL = re.compile(r"swap|bswap|byteswap|endian", re.I)
BE_SAFE = re.compile(r"^(fzgx_be\w*_(load|store|xor)|fzgx_be_f32_\w+|__lwbrx|__lhbrx|__stwbrx|__sthbrx|"
                     r"FZGX_BE\w*|MPV_WORD_AT\w*)$")
COPIERS = {"memcpy": (0, 1), "memmove": (0, 1), "fn_80008BA8": (0, 1)}      # (destination, source)
LIBC = B.LIBC_CALLEES
HUB_IN, HUB_OUT, BACK_DEPTH, CHAIN_MAX = 5, 40, 2, 6
# allocators and arena bounds hold host and disc data alike: a pointer that went through one is not a buffer origin
BARRIER = re.compile(r"Arena|(?:^|:)(?:OS(?:Alloc|Free|Init|Create|Destroy)\w*|fn_1_45D0|fn_1_4630|fn_80070CF8)(?::|$)")
RETAIL_ONLY = re.compile(r"(OSReboot|OSLink)\.c$")
STREAMISH = re.compile(r"(stream|bits?\b|bit_|words?\b|buf\b|buffer|src\b|source|chunk|packet|hdr|header|blob|"
                       r"bytes|input|bs\b|data\b|ptr\b|cur\b|read)", re.I)
GENERIC_NAMES = re.compile(r"^(data|buf|buffer|ptr|p|next|prev|src|dst|dest|cur|base|value|arg\d*|"
                           r"unk\w*|field\w*|pad\w*|lab\w*|index|count|size|len|length|flags|type|id|mode|top|"
                           r"head|tail|start|end|pos|offset|obj|self|parent|child|list|node|entry|table|array)$", re.I)
CMP_OPS = {BO.EQ, BO.NE, BO.LT, BO.GT, BO.LE, BO.GE}
SHIFTMASK = {BO.Shl, BO.Shr, BO.And, BO.Or, BO.Xor}
ARITH = {BO.Add, BO.Sub}
SEV = {"proved": "high", "likely": "med", "n/a": "info", "triaged": "info"}
RANKORDER = {"proved": 0, "likely": 1, "triaged": 2, "n/a": 3}

# --- libclang constant evaluation ---------------------------------------------------------------------------------
_lib = ci.conf.lib
_lib.clang_Cursor_Evaluate.argtypes = [ci.Cursor]
_lib.clang_Cursor_Evaluate.restype = ctypes.c_void_p
_lib.clang_EvalResult_getKind.argtypes = [ctypes.c_void_p]
_lib.clang_EvalResult_getKind.restype = ctypes.c_int
_lib.clang_EvalResult_getAsLongLong.argtypes = [ctypes.c_void_p]
_lib.clang_EvalResult_getAsLongLong.restype = ctypes.c_longlong
_lib.clang_EvalResult_dispose.argtypes = [ctypes.c_void_p]


def evalconst(c):
    """The integer value of a constant expression, else None."""
    try:
        r = _lib.clang_Cursor_Evaluate(c)
    except Exception:  # noqa: BLE001
        return None
    if not r:
        return None
    try:
        return _lib.clang_EvalResult_getAsLongLong(r) if _lib.clang_EvalResult_getKind(r) == 1 else None
    finally:
        _lib.clang_EvalResult_dispose(r)


def magic(v):
    """A start code or a magic number: MPEG 0x000001xx, a printable four-character code ('GCMF', 'RIFF')."""
    if v is None:
        return False
    v &= 0xFFFFFFFF
    if (v & 0xFFFFFF00) == 0x00000100 and v >= 0x100:
        return True
    bs = [(v >> s) & 0xFF for s in (24, 16, 8, 0)]
    return v > 0xFFFF and all(0x20 <= b < 0x7F for b in bs) and sum(chr(b).isalnum() for b in bs) >= 3


def relname(f):
    r = C.rel(f)
    if r:
        return r
    for tmp in REV_TMP:
        try:
            return str(Path(f).resolve().relative_to(tmp))
        except ValueError:
            pass
    return str(f)


# --- PowerPC layout (retail offsets of the members of a record) ------------------------------------------------------

def ppc_layout(t, memo):
    """(size, align) of a type under the console ABI (pointers and long 4 bytes), None when unknown."""
    t = canon(t)
    k = t.kind
    if k == TK.POINTER:
        return 4, 4
    if k in (TK.LONG, TK.ULONG):
        return 4, 4
    if k in INTKINDS or k in FLOATKINDS:
        s = size(t)
        return (s, min(s, 8)) if s > 0 else None
    if k in ARRKINDS:
        e = ppc_layout(t.element_type, memo)
        n = t.element_count if k == TK.CONSTANTARRAY else 0
        return None if e is None else (e[0] * max(n, 0), e[1])
    if k == TK.RECORD:
        d = t.get_declaration()
        key = d.get_usr() or str(d.location)
        if key in memo:
            return memo[key]
        memo[key] = None
        is_union = d.kind == K.UNION_DECL
        off, al = 0, 1
        for f in t.get_fields():
            if f.is_bitfield():
                return None
            e = ppc_layout(f.type, memo)
            if e is None:
                return None
            s, a = e
            al = max(al, a)
            if is_union:
                off = max(off, s)
            else:
                off = (off + a - 1) // a * a + s
        r = ((off + al - 1) // al * al, al)
        memo[key] = r
        return r
    return None


def ppc_leaves(t, memo, base=0, path="", out=None, depth=0):
    """path -> (retail offset, retail size, field key, is pointer) of the named scalar members of a record."""
    out = {} if out is None else out
    if depth > 5:
        return out
    off = 0
    is_union = t.get_declaration().kind == K.UNION_DECL
    for f in t.get_fields():
        if f.is_bitfield():
            return {}
        ft = canon(f.type)
        e = ppc_layout(ft, memo)
        if e is None:
            return {}
        s, a = e
        o = 0 if is_union else (off + a - 1) // a * a
        nm = (path + "." + f.spelling) if path and f.spelling else (f.spelling or path)
        if ft.kind == TK.RECORD:
            ppc_leaves(ft, memo, base + o, nm, out, depth + 1)
        elif ft.kind not in ARRKINDS and f.spelling:
            out[nm] = (base + o, s, key_of_decl(f), ft.kind == TK.POINTER)
        if not is_union:
            off = o + s
    return out


# --- per-file facts -----------------------------------------------------------------------------------------------------

def per_file(tu, path):
    """Facts of one file: pointer-root keys of assignments, calls, returns, function-pointer stores, native reads of
    2/4/8-byte numbers with their context, host-correct loads, in-place swaps, walked pointers, record tables."""
    out = {"assign": [], "calls": [], "reads": [], "swaps": [], "rets": [], "adv": [], "fnassign": [], "safe": [],
           "fields": {}, "recs": {}, "cmpv": [], "bytewise": [], "wparams": []}
    fnload, fnwrite = collections.defaultdict(set), collections.defaultdict(set)
    pidx = {}
    memo = {}
    recdone = set()

    def pkey(r):
        if r.kind == K.PARM_DECL:
            f = r.semantic_parent
            if f is not None and f.kind == K.FUNCTION_DECL:
                if f.hash not in pidx:
                    pidx[f.hash] = {p.hash: i for i, p in enumerate(f.get_arguments())}
                i = pidx[f.hash].get(r.hash)
                if i is not None:
                    return f"P:{f.spelling}:{i}"
        return key_of_decl(r)

    def fieldkey(r):
        """Key of a member; the record it belongs to is tabulated once (retail offsets for the view links)."""
        k = key_of_decl(r)
        if k not in out["fields"]:
            p = r.semantic_parent
            pn = ""
            if p is not None:
                pn = p.spelling or ""
                if not pn or pn.startswith(("struct (", "union (", "(unnamed", "(anonymous")):
                    pn = ""
                    t = p.type.spelling if p.type is not None else ""
                    if t and "(" not in t:
                        pn = t.split(" ", 1)[-1]
            out["fields"][k] = (pn, r.spelling)
            if p is not None and p.kind in (K.STRUCT_DECL, K.UNION_DECL) and p.hash not in recdone:
                recdone.add(p.hash)
                try:
                    pt = canon(p.type)
                    if pt.kind == TK.RECORD and any(canon(f.type).kind == TK.POINTER for f in pt.get_fields()):
                        lv = ppc_leaves(pt, memo)
                        if lv:
                            l = p.location
                            out["recs"][p.get_usr() or f"{l.file}:{l.line}"] = (
                                pn, relname(str(l.file)) if l.file else "?", lv)
                except Exception:  # noqa: BLE001 - one odd record must not drop the file
                    pass
        return k

    def addrish(t):
        t = canon(t)
        return t.kind in (TK.POINTER,) + ARRKINDS or (t.kind in INTKINDS and size(t) == 8)

    def roots(e, d=0):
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
                r = e.referenced
                et = canon(canon(e.type).element_type)
                if r is not None and r.kind == K.FIELD_DECL and (et.kind == TK.POINTER or (
                        et.kind in INTKINDS and size(et) == 8)):
                    return {fieldkey(r)}       # a table of pointers: the member is the object, not its record
                return lvbase(e, d + 1)
            r = e.referenced
            return {fieldkey(r)} if r is not None and r.kind == K.FIELD_DECL and addrish(e.type) else set()
        if k == K.ARRAY_SUBSCRIPT_EXPR:
            c = kids(e)
            a0 = strip_all(c[0]) if c else None
            if c and a0 is not None and canon(a0.type).kind in ARRKINDS and addrish(e.type):
                a = a0
                if a is not None and a.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR):
                    r = a.referenced
                    if r is not None and r.kind in (K.VAR_DECL, K.PARM_DECL):
                        return {pkey(r)}
                    if r is not None and r.kind == K.FIELD_DECL:
                        return {fieldkey(r)}
                return lvbase(c[0], d + 1)
            if c and canon(c[0].type).kind == TK.POINTER and addrish(e.type):
                return roots(c[0], d + 1)         # pp[i]: a pointer loaded from the cells pp points to
            return set()
        if k == K.UNARY_OPERATOR:
            c = kids(e)
            if c and is_addr(e):
                m = strip_all(c[0])
                if m is not None and m.kind == K.ARRAY_SUBSCRIPT_EXPR and kids(m):
                    b = strip_all(kids(m)[0])
                    if b is not None and b.kind == K.MEMBER_REF_EXPR and b.referenced is not None and \
                            b.referenced.kind == K.FIELD_DECL:
                        return {fieldkey(b.referenced)}
                if m is not None and m.kind == K.MEMBER_REF_EXPR and m.referenced is not None and \
                        m.referenced.kind == K.FIELD_DECL:
                    return {fieldkey(m.referenced)}      # `&p->f`: the member, not the whole record
                return lvbase(c[0], d + 1)
            if c and is_deref(e) and addrish(e.type):
                return roots(c[0], d + 1)         # `*stream`: the cell the two-level pointer names
            if c and not is_deref(e) and canon(e.type).kind == TK.POINTER:
                return roots(c[0], d + 1)
            return set()
        if k == K.BINARY_OPERATOR:
            c = kids(e)
            if e.binary_operator in ARITH or e.binary_operator in (BO.And, BO.Or):
                return set().union(*[roots(x, d + 1) for x in c if addrish(x.type)]) if c else set()
            if e.binary_operator in (BO.Assign, BO.Comma) and len(c) == 2:
                return roots(c[1], d + 1)
            return set()
        if k == K.CONDITIONAL_OPERATOR:
            return set().union(*[roots(x, d + 1) for x in kids(e)[1:]]) if kids(e) else set()
        if k == K.CALL_EXPR:
            n = callee_name(e)
            return {"R:" + n} if n else set()
        return set()

    def lvbase(e, d=0):
        e = strip_all(e)
        if e is None or d > 10:
            return set()
        k = e.kind
        c = kids(e)
        if k == K.DECL_REF_EXPR:
            r = e.referenced
            return {pkey(r)} if r is not None and r.kind in (K.VAR_DECL, K.PARM_DECL) else set()
        if k == K.MEMBER_REF_EXPR and c:
            if canon(c[0].type).kind == TK.POINTER:
                return roots(c[0], d + 1)
            r = e.referenced
            s = lvbase(c[0], d + 1)
            if r is not None and r.kind == K.FIELD_DECL and canon(e.type).kind in ARRKINDS:
                s = s | {fieldkey(r)}           # an array member is its own object (SJCK payload, tables)
            return s
        if k == K.ARRAY_SUBSCRIPT_EXPR and c:
            return lvbase(c[0], d + 1) if canon(c[0].type).kind in ARRKINDS else roots(c[0], d + 1)
        if k == K.UNARY_OPERATOR and is_deref(e) and c:
            return roots(c[0], d + 1)
        return set()

    def callee_name(e):
        """Name of the callee of a CALL_EXPR: the function, or `->member` of an indirect call (FP:<field key>)."""
        if e.spelling:
            return e.spelling
        c = kids(e)
        f = strip_all(c[0]) if c else None
        if f is not None and f.kind == K.MEMBER_REF_EXPR and f.referenced is not None:
            return "FP:" + fieldkey(f.referenced) + " " + f.spelling
        return ""

    def scalar_wide(t):
        t = canon(t)
        if t.kind in FLOATKINDS:
            return True
        if t.kind in INTKINDS and t.kind != TK.BOOL:
            s = size(t)
            return s in (2, 4) or (s == 8 and t.kind in (TK.LONGLONG, TK.ULONGLONG))
        return False

    def is_lv_chain(n):
        return n.kind in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) or (n.kind == K.UNARY_OPERATOR and is_deref(n))

    def argkeys(a):
        """Objects an argument names: the pointer's roots, and the record `&p->f` lies in."""
        s = roots(a) | lvbase(a)
        x = strip_all(a)
        if x is not None and x.kind == K.UNARY_OPERATOR and is_addr(x) and kids(x):
            s |= lvbase(kids(x)[0])
        return s

    def contains_call_with(e, S):
        for x in e.walk_preorder():
            if x.kind == K.CALL_EXPR:
                for a in x.get_arguments():
                    if argkeys(a) & S:
                        return True
        return False

    def fn_ref(e):
        """The function an expression names (`fn`, `(T)fn`, `&fn`), else None."""
        e = strip_all(e)
        while e is not None and e.kind == K.UNARY_OPERATOR and is_addr(e):
            e = strip_all(kids(e)[0])
        if e is not None and e.kind == K.DECL_REF_EXPR and e.referenced is not None and \
                e.referenced.kind == K.FUNCTION_DECL:
            return e.referenced.spelling
        return None

    def cast_view(e):
        """True when the access derefs a cast of a byte/void pointer (or an address integer) to a wide type."""
        x = strip_all(e)
        if x is None:
            return False
        for n in x.walk_preorder():
            if n.kind == K.CSTYLE_CAST_EXPR and canon(n.type).kind == TK.POINTER:
                c = kids(n)
                if not c:
                    continue
                tp = canon(canon(n.type).get_pointee())
                if not ((tp.kind in INTKINDS or tp.kind in FLOATKINDS) and size(tp) in (2, 4, 8)):
                    continue
                st = canon(c[0].type)
                if st.kind == TK.POINTER:
                    q = canon(st.get_pointee())
                    if q.kind == TK.VOID or (q.kind in INTKINDS and size(q) == 1):
                        return True
                elif st.kind in INTKINDS and size(st) == 8:
                    return True
        return False

    def read_context(n, parents):
        """What the value of a read is used for: shifted/masked, compared with a constant, stored in a variable."""
        flags, const, dst = set(), None, None
        i = len(parents) - 1
        cur = n
        while i >= 0:
            p = parents[i]
            pk = p.kind
            if pk in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
                pass
            elif pk == K.BINARY_OPERATOR:
                op = p.binary_operator
                ch = kids(p)
                if op in SHIFTMASK:
                    flags.add("sh")
                    if op in (BO.And, BO.Or, BO.Xor):
                        for x in ch:
                            v = evalconst(x)
                            if v is not None and magic(v):
                                flags.add("mc")
                                const = v
                elif op in CMP_OPS:
                    for x in ch:
                        v = evalconst(x)
                        if v is not None:
                            flags.add("cmp")
                            if magic(v):
                                flags.add("mc")
                                const = v
                    break
                elif op == BO.Assign:
                    l = strip_all(ch[0]) if ch else None
                    if l is not None and l.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR) and ch and \
                            strip_all(ch[1]) is not None and cur.hash != (l.hash if l is not None else 0):
                        r = l.referenced
                        if r is not None and r.kind in (K.VAR_DECL, K.PARM_DECL):
                            dst = pkey(r)
                            flags.add("tovar")
                        elif r is not None and r.kind == K.FIELD_DECL:
                            dst = fieldkey(r)
                            flags.add("tovar")
                    elif l is not None and l.kind == K.MEMBER_REF_EXPR:
                        flags.add("tofield")
                    elif l is not None and l.kind == K.ARRAY_SUBSCRIPT_EXPR or (
                            l is not None and is_lv_chain(l) and any(
                                x.kind == K.UNARY_OPERATOR and any(t.spelling in ("++", "--") for t in x.get_tokens())
                                for x in l.walk_preorder())):
                        flags.add("tomem")         # `d[i] = s[i]`, `*d++ = *s++`: a copy keeps the byte order
                    break
                elif op in ARITH or op in (BO.Mul, BO.Div, BO.Rem):
                    pass
                else:
                    break
            elif pk == K.UNARY_OPERATOR:
                if is_deref(p) or is_addr(p):
                    break
            elif pk == K.VAR_DECL:
                dst = key_of_decl(p)
                flags.add("tovar")
                break
            elif pk == K.CONDITIONAL_OPERATOR:
                pass
            else:
                break
            cur = p
            i -= 1
        return sorted(flags), const, dst

    def visit(n, parents, fn):
        k = n.kind
        if k == K.CXX_UNARY_EXPR:
            return
        if k == K.VAR_DECL:
            c = kids(n)
            if c and addrish(n.type) and canon(n.type).kind != TK.RECORD:
                src = roots(c[-1])
                if src:
                    out["assign"].append((key_of_decl(n), sorted(src)))
                f = fn_ref(c[-1])
                if f:
                    out["fnassign"].append((key_of_decl(n), f))
        elif k == K.BINARY_OPERATOR and n.binary_operator == BO.Assign:
            c = kids(n)
            if len(c) == 2:
                l = strip_all(c[0])
                if l is not None and addrish(l.type):
                    dst, src = roots(l), roots(c[1])
                    if dst and src and l.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
                        for dk in dst:
                            out["assign"].append((dk, sorted(src)))
                    f = fn_ref(c[1])
                    if f and dst:
                        for dk in dst:
                            out["fnassign"].append((dk, f))
                if l is not None and is_lv_chain(l) and canon(l.type).kind == TK.RECORD:
                    fnwrite[fn.spelling] |= lvbase(l)       # `lip->track[i] = entry`: a record rebuilt from loaded words
                if l is not None and is_lv_chain(l) and scalar_wide(l.type):
                    S = lvbase(l)
                    fnwrite[fn.spelling] |= S
                    if S:
                        shifty = any(x.kind == K.BINARY_OPERATOR and x.binary_operator in (BO.Shl, BO.Shr)
                                     for x in c[1].walk_preorder())
                        readsame = any(is_lv_chain(x) and lvbase(x) & S for x in c[1].walk_preorder())
                        if contains_call_with(c[1], S) or (shifty and readsame):
                            out["swaps"].append(sorted(S))
        elif k == K.BINARY_OPERATOR and n.binary_operator in CMP_OPS:
            c = kids(n)
            if len(c) == 2:
                for a, b in ((c[0], c[1]), (c[1], c[0])):
                    v = evalconst(b)
                    sa = strip_all(a)
                    if v is not None and magic(v) and sa is not None and sa.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR):
                        r = sa.referenced
                        if r is not None and r.kind in (K.VAR_DECL, K.PARM_DECL):
                            out["cmpv"].append((fn.spelling, pkey(r), v))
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
        elif k == K.CALL_EXPR:
            name = callee_name(n)
            args = list(n.get_arguments())
            if name and BE_SAFE.match(name.split(" ")[0]):
                S = set()
                for a in args:
                    S |= argkeys(a)
                if re.search(r"load", name):
                    fnload[fn.spelling] |= S
                l = n.location
                if S and l.file is not None:
                    out["safe"].append((relname(str(l.file)), l.line, fn.spelling, sorted(S), name))
            if name:
                rec = []
                for i, a in enumerate(args):
                    r = roots(a)
                    if r and canon(a.type).kind in (TK.POINTER,) + ARRKINDS + (TK.ULONG, TK.LONG, TK.UINT, TK.INT):
                        rec.append((i, sorted(r)))
                    if SWAP_CALL.search(name) and r:
                        out["swaps"].append(sorted(argkeys(a)))
                arec = [(i, sorted(argkeys(a))) for i, a in enumerate(args)
                        if canon(a.type).kind in (TK.POINTER,) + ARRKINDS]
                if name in ("memcpy", "memmove", "__builtin_memcpy") and args:
                    fnwrite[fn.spelling] |= argkeys(args[0])
                consts = {}
                spec = SOURCES.get(name)
                if spec and spec[2] is not None and spec[2] < len(args):
                    consts[spec[2]] = evalconst(args[spec[2]])
                if rec or consts or arec:
                    l = n.location
                    out["calls"].append((name, rec, relname(str(l.file)) if l.file else "?", l.line, consts, arec))
        if is_lv_chain(n) and scalar_wide(n.type):
            i = len(parents) - 1
            while i >= 0 and parents[i].kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
                i -= 1
            p = parents[i] if i >= 0 else None
            pk = [strip_all(x) for x in kids(p)] if p is not None else []
            addr = p is not None and p.kind == K.UNARY_OPERATOR and is_addr(p)
            store = p is not None and ((p.kind == K.BINARY_OPERATOR and p.binary_operator == BO.Assign and pk and
                                        pk[0] is not None and pk[0].hash == n.hash) or
                                       p.kind == K.COMPOUND_ASSIGNMENT_OPERATOR and pk and pk[0] is not None
                                       and pk[0].hash == n.hash)
            if not addr and not store:
                S = lvbase(n)
                if S:
                    l = n.location
                    f = relname(str(l.file)) if l.file else "?"
                    if f == relname(path) or f.endswith(".h"):
                        flags, const, dst = read_context(n, parents)
                        base_e = kids(n)[0] if kids(n) else None
                        inc = any(x.kind == K.UNARY_OPERATOR and any(t.spelling in ("++", "--") for t in x.get_tokens())
                                  and not is_deref(x) for x in (base_e.walk_preorder() if base_e is not None else []))
                        if inc:
                            flags.append("incdec")
                        if base_e is not None and cast_view(base_e):
                            flags.append("cast")
                        if n.kind == K.MEMBER_REF_EXPR:
                            flags.append("member")
                        out["reads"].append((f, l.line, fn.spelling, sorted(S), n.type.spelling, size(n.type), flags,
                                             const, dst))
        for c in n.get_children():
            if c.kind != K.TYPE_REF:
                visit(c, parents + [n], fn)

    for fn in tu.cursor.get_children():
        if fn.kind == K.FUNCTION_DECL and fn.is_definition() and fn.location.file is not None:
            f = relname(str(fn.location.file))
            if f != relname(path) and not f.endswith(".h"):
                continue
            for i, a in enumerate(fn.get_arguments()):
                t = canon(a.type)
                if t.kind == TK.POINTER:
                    q = canon(t.get_pointee())
                    if q.kind == TK.VOID or (q.kind in INTKINDS and size(q) in (1, 2, 4)):
                        out["wparams"].append((f"P:{fn.spelling}:{i}", fn.spelling, f, a.spelling))
            for b in kids(fn):
                if b.kind == K.COMPOUND_STMT:
                    visit(b, [fn], fn)
            # a BE load of a buffer written back natively (`v = be32(p); memcpy(p, &v, 4)`): converted in place
            both = fnload.get(fn.spelling, set()) & fnwrite.get(fn.spelling, set())
            if both:
                out["swaps"].append(sorted(both))
    # initialisers `T tbl[] = { fnA, fnB }` / `.cb = fn` are function-pointer stores too
    for d in tu.cursor.get_children():
        if d.kind == K.VAR_DECL and d.location.file is not None and relname(str(d.location.file)) == relname(path):
            for x in d.walk_preorder():
                if x.kind == K.INIT_LIST_EXPR:
                    for e in kids(x):
                        f = fn_ref(e)
                        if f:
                            out["fnassign"].append((key_of_decl(d), f))
    return out


# --- merge -----------------------------------------------------------------------------------------------------------------------

def link_fields(recs):
    """Heuristic links between member keys: [(a, b, how)]. Two records share a retail slot (offset, size); three or
    more shared slots with two of the same member name make them views of one context, and the pointer members at
    one slot are linked (MPVABDECContext.stream / MPVContext_u1.bit_reader.words)."""
    rl = {}
    for ru, (name, file, leaves) in recs.items():
        rl[ru] = (name, file, {(o, s): [] for (o, s, k, p) in leaves.values()})
        for lp, (o, s, k, p) in leaves.items():
            rl[ru][2][(o, s)].append((lp, k, p))
    byslot = collections.defaultdict(list)       # (member name, offset, size) -> records
    for ru, (name, file, sl) in rl.items():
        for (o, s), lst in sl.items():
            for lp, k, p in lst:
                nm = lp.rsplit(".", 1)[-1]
                if not GENERIC_NAMES.match(nm):
                    byslot[(nm, o, s)].append(ru)
    pair = collections.Counter()
    for key, lst in byslot.items():
        if 1 < len(lst) <= 12:
            for i, a in enumerate(lst):
                for b in lst[i + 1:]:
                    pair[(a, b) if a < b else (b, a)] += 1
    out = []
    for (a, b), n in pair.items():
        if n < 2 or rl[a][1] == rl[b][1] and rl[a][0] == rl[b][0]:
            continue
        sa, sb = rl[a][2], rl[b][2]
        shared = len([s for s in sa if s in sb])
        if shared < 3:
            continue
        for s in sa:
            if s in sb:
                for lp1, k1, p1 in sa[s]:
                    for lp2, k2, p2 in sb[s]:
                        if p1 and p2 and k1 != k2:
                            out.append((k1, k2, f"view {rl[a][0]}.{lp1} / {rl[b][0]}.{lp2}",
                                        0 if n >= 3 and shared >= 4 else 1))
    return out


def merge(results, hops, triage, weak_shapes=True):
    assign, calls, rets, swaps, reads, adv, fnassign, safe, wparams, cmpv = [], [], [], [], [], [], [], [], [], []
    fields, recs = {}, {}
    for r in results:
        assign += r["assign"]
        calls += r["calls"]
        rets += r["rets"]
        swaps += r["swaps"]
        reads += r["reads"]
        adv += r["adv"]
        fnassign += r["fnassign"]
        safe += r["safe"]
        wparams += r["wparams"]
        cmpv += r["cmpv"]
        fields.update(r["fields"])
        recs.update(r["recs"])
    # edges: key -> [(key, calls, weak)]
    fwd, back = collections.defaultdict(list), collections.defaultdict(list)
    for dst, srcs in assign:
        for s in srcs:
            fwd[s].append((dst, 0, 0))
            if not s.startswith("R:"):
                back[dst].append(s)
    for fnname, srcs in rets:
        for s in srcs:
            fwd[s].append(("R:" + fnname, 0, 0))
    fpfns = collections.defaultdict(set)       # field key -> functions stored into it
    for dk, f in fnassign:
        fpfns[dk].add(f)
    # heuristic links: views of one context and identical non-generic member names within a module
    for a, b, how, weak in link_fields(recs):
        fwd[a].append((b, 0, weak))
        fwd[b].append((a, 0, weak))
    byname = collections.defaultdict(list)
    for k, (sn, nm) in fields.items():
        if nm and not GENERIC_NAMES.match(nm) and not re.match(r"^(unk|field|pad)", nm):
            byname[nm].append(k)
    for nm, ks in byname.items():
        if 1 < len(ks) <= 6 and len({fields[k][0] for k in ks}) > 1 and len(nm) >= 5:
            for i, a in enumerate(ks):
                for b in ks[i + 1:]:
                    fwd[a].append((b, 0, 1))
                    fwd[b].append((a, 0, 1))
    loaders = {k: v for k, v in SOURCES.items()}
    wkeys = {k for k, *_ in wparams}
    for callee, rec, f, ln, consts, arec in calls:
        base = callee.split(" ")[0]
        if base.startswith("FP:"):
            fk = base[3:]
            for fnn in fpfns.get(fk, ()):
                for i, ks in rec:
                    for kk in ks:
                        fwd[kk].append((f"P:{fnn}:{i}", 1, 1))
            continue
        for i, ks in rec:
            if base in COPIERS and i == COPIERS[base][0]:
                for ko in [x for j, x in rec if j == COPIERS[base][1]]:
                    for a in ks:
                        for b in ko:
                            if not a.startswith("R:") and not b.startswith("R:"):
                                fwd[b].append((a, 0, 0))
            if base not in LIBC and base not in COPIERS:
                for kk in ks:
                    fwd[kk].append((f"P:{base}:{i}", 1, 0))
    for k in list(fwd):
        if BARRIER.search(k):
            del fwd[k]
        else:
            fwd[k] = [e for e in fwd[k] if not BARRIER.search(e[0])]
    for k in list(back):
        back[k] = [x for x in back[k] if not BARRIER.search(x)] if not BARRIER.search(k) else []
    # member sources: the SJCK `data` member (keys of fields named in MEMBER_SOURCES)
    msrc = [(k, f"{sn}.{nm}") for k, (sn, nm) in fields.items()
            if any(rx.search(sn) and nm == mem for rx, mem, _g in MEMBER_SOURCES)]

    parent = {}
    # pools and handles: a variable that many things are assigned to, or that feeds very many, mixes host and disc
    # data (heap bases, allocator returns, shared scratch pointers): the trace does not go through it
    fanin = collections.defaultdict(set)
    for dst, srcs in assign:
        fanin[dst].update(srcs)
    for fnname, srcs in rets:
        fanin["R:" + fnname].update(srcs)
    hub = {k for k, v in fanin.items() if len(v) >= HUB_IN and not k.startswith("P:")}
    hub |= {k for k, v in fwd.items() if len(v) >= HUB_OUT and not k.startswith("P:")}

    def spread(seeds):
        t, q = {}, collections.deque()
        parent.clear()
        depth = {}
        for k, o, g in seeds:
            if k not in t:
                t[k] = (0, 0, o, g)
                depth[k] = 0
                if not o.endswith(" member"):          # a chunk member is read, not filled: no backward phase
                    q.append(k)
        while q:                     # backwards: what the buffer was assigned from is the same buffer
            k = q.popleft()
            if depth[k] >= BACK_DEPTH:
                continue
            for nk in back.get(k, []):
                if nk not in t and nk not in hub:
                    t[nk] = (0, t[k][1], t[k][2], t[k][3])
                    depth[nk] = depth[k] + 1
                    parent[nk] = k
                    q.append(nk)
        q = collections.deque(sorted(t))
        while q:
            k = q.popleft()
            c, w, o, g = t[k]
            if k in hub and parent.get(k) is not None:
                continue
            for nk, cost, weak in fwd.get(k, []):
                nc, nw = c + cost, w or weak
                if nc <= hops and (nk not in t or (nw, nc) < (t[nk][1], t[nk][0])):
                    t[nk] = (nc, nw, o, g)
                    parent[nk] = k
                    q.append(nk)
        return t

    for _ in range(6):
        seeds = []
        for callee, rec, f, ln, consts, arec in calls:
            spec = loaders.get(callee)
            if spec:
                idx, grade, dirarg = spec
                if dirarg is not None:
                    dv = consts.get(dirarg)
                    if dv == 0 and callee == "ARStartDMA":
                        continue                     # main memory -> ARAM: an upload
                    if callee == "ARQPostRequest" and dv == 0:
                        continue
                    if dv is None:
                        grade = "aram"
                for i, ks in rec:
                    if i == idx:
                        seeds += [(k, f"{callee} {f}:{ln}", grade) for k in ks if not k.startswith("R:")]
        seeds += [(k, f"{lab} member", "disc") for k, lab in msrc]
        t = spread(seeds)
        grown = False
        for k in list(t):          # a parameter the loader's buffer was assigned from: a wrapper
            if k.startswith("P:") and t[k][0] == 0 and not t[k][2].endswith(" member"):
                _, fnname, i = k.split(":")
                if fnname not in loaders and fnname not in COPIERS and k in wkeys:
                    loaders[fnname] = (int(i), t[k][3], None)
                    grown = True
        if not grown:
            break
    taint = t
    swapped = set(k for s in swaps for k in s)
    for callee, rec, f, ln, consts, arec in calls:
        for i, ks in arec:
            if f"P:{callee.split(' ')[0]}:{i}" in swapped:
                swapped.update(ks)
    # the host conversion of a buffer covers what is assigned from/to it (a record array in place, then read through
    # `dst->info`): three assignment steps in both directions, not through pools
    nbr = collections.defaultdict(set)
    for dst, srcs in assign:
        for x in srcs:
            nbr[dst].add(x)
            nbr[x].add(dst)
    for fnname, srcs in rets:
        for x in srcs:
            nbr["R:" + fnname].add(x)
            nbr[x].add("R:" + fnname)
    frontier = set(swapped)
    for _ in range(3):
        nxt = set()
        for k in frontier:
            for x in nbr.get(k, ()):
                if x not in swapped and x not in hub:
                    swapped.add(x)
                    nxt.add(x)
        frontier = nxt
    walked = {(fn, k) for fn, ks in adv for k in ks}
    cmpset = {(fn, k): v for fn, k, v in cmpv}
    rows = {}

    def chain(k):
        path, x = [k], k
        while x in parent and len(path) < CHAIN_MAX:
            x = parent[x]
            path.append(x)
        return " <- ".join(y.split("@")[-1] if not y.startswith(("P:", "R:", "f:", "v:")) else
                           (y if y.startswith(("P:", "R:")) else y.split("@")[-1]) for y in path)

    for f, ln, fn, S, ty, sz, flags, const, dst in reads:
        if RETAIL_ONLY.search(f):
            continue
        fl = set(flags)
        if "tomem" in fl:
            continue
        if any(k in swapped for k in S):
            continue
        hit = [(k, taint[k]) for k in S if k in taint and not k.startswith("R:")]
        shape = 0
        walk = any((fn, k) in walked for k in S) or "incdec" in fl
        mc = "mc" in fl or (dst is not None and magic(cmpset.get((fn, dst))))
        if hit:
            k, (c, w, o, g) = min(hit, key=lambda x: (x[1][1], x[1][0], x[1][3] != "disc"))
            rank = "proved" if (w == 0 and c == 0 and g == "disc") else "likely"
            why = f"{sz}-byte {ty} read through a buffer from {o} ({chain(k)}" + \
                  (f", {c} call(s) deep" if c else "") + (", heuristic link" if w else "") + \
                  (f", {g} data" if g != "disc" else "") + ")"
            ev = f"origin {o}"
        elif weak_shapes:
            sname = [x for x in S if not x.startswith(("R:",))]
            nm = " ".join(y.split("@")[-1] for y in sname)
            streamy = bool(STREAMISH.search(nm))
            sh, cmp_ = "sh" in fl, mc
            score = (2 if cmp_ and "cmp" in fl else 0) + (1 if cmp_ else 0) + (1 if walk else 0) + \
                    (1 if sh else 0) + (1 if streamy else 0) + (1 if "cast" in fl else 0)
            tovar = "tovar" in fl
            if "member" in fl and "cast" not in fl:
                continue               # a field of a record (or a local window struct) is not a stream cursor
            if (mc and ("cast" in fl or walk or streamy)) or (walk and (sh or ("tovar" in fl and streamy)) and
                                                                (streamy or "cast" in fl) and sz in (2, 4, 8)):
                rank = "likely"
                why = (f"{sz}-byte {ty} read through a walked/cast stream-shaped pointer "
                       f"({nm.strip()[:60]}); origin not found")
                ev = "shape " + ",".join(sorted(fl)) + (" magic" if mc else "")
            else:
                continue
        else:
            continue
        sym = fn
        rows.setdefault((f, ln, sym), dict(check="S-" + rank, rank=rank, file=f, line=ln, symbol=sym, msg=why + " without FZGX_BE*/swap",
                                          sev=SEV[rank], evidence=ev, flags=sorted(fl)))
    # host-correct accesses over a stream pointer: n/a
    for f, ln, fn, S, name in safe:
        hit = [k for k in S if k in taint and not k.startswith("R:")]
        if hit:
            rows.setdefault((f, ln, fn), dict(check="S-n/a", rank="n/a", file=f, line=ln, symbol=fn,
                                              msg=f"{name.split(' ')[0]} over a buffer from {taint[hit[0]][2]} (host-correct)",
                                              sev="info", evidence=chain(hit[0]), flags=[]))
    out = list(rows.values())
    for r in out:
        t = triage.get((r["file"], r["symbol"])) or triage.get((r["file"], "*"))
        if t and r["rank"] in ("proved", "likely"):
            r["rank"], r["check"], r["sev"] = "triaged", "S-triaged", "info"
            r["evidence"] += " | triaged: " + t
    return out


def load_triage(path):
    p = Path(path)
    if not p.exists():
        return {}
    d = json.loads(p.read_text())
    out = {}
    for r in d:
        if not r.get("why"):
            raise SystemExit("stream_triage: every row needs a `why`: %r" % (r,))
        out[(r["file"], r.get("fn", "*"))] = r["why"]
    return out


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


def main():
    rev = opt("--rev")
    if rev:
        tmp = Path(tempfile.mkdtemp(prefix="stream_rev_")).resolve()
        REV_TMP.append(tmp)
        subprocess.run("git archive %s include src | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=C.ROOT)
        C.ARGS[0:0] = ["-I", str(tmp / "include")]
    valued = {"--only", "--jobs", "--json", "--md", "--rev", "--scope", "--triage", "--hops", "--raw", "--from-raw"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    if "--files" in sys.argv:
        i = sys.argv.index("--files") + 1
        while i < len(sys.argv) and not sys.argv[i].startswith("--"):
            explicit.append(sys.argv[i])
            i += 1
    files = explicit or C.source_files([], data=True)
    if opt("--scope") and not explicit:
        files = [f for f in files if opt("--scope") in f]
    base = REV_TMP[0] if REV_TMP else C.ROOT
    files = [str((base / f).resolve()) if not Path(f).is_absolute() else f for f in files]
    files = [f for f in files if Path(f).exists()]
    hops = int(opt("--hops", 2))
    triage = {} if "--no-triage" in sys.argv else load_triage(opt("--triage", HERE / "stream_triage.json"))
    if opt("--from-raw"):
        import pickle
        results = pickle.loads(Path(opt("--from-raw")).read_bytes())
    else:
        results = list(C.scan(files, per_file, label="files", cache=not rev, salt=""))
    if opt("--raw"):
        import pickle
        Path(opt("--raw")).write_bytes(pickle.dumps(results))
    rows = merge(results, hops, triage)
    only = opt("--only")
    if only:
        rows = [r for r in rows if only in r["file"] or only in r["symbol"]]
    show_all = "--all" in sys.argv
    rows.sort(key=lambda r: (RANKORDER[r["rank"]], r["file"], r["line"]))
    counts = collections.Counter(r["rank"] for r in rows)
    print(f"{len(files)} files: " + ", ".join(f"{k} {counts.get(k, 0)}" for k in ("proved", "likely", "triaged", "n/a")))
    if "--list" in sys.argv or show_all:
        groups = collections.OrderedDict()
        for r in rows:
            if show_all or r["rank"] in ("proved", "likely"):
                groups.setdefault((r["rank"], r["file"], r["symbol"]), []).append(r)
        for (rk, f, sym), rs in groups.items():
            lines = ",".join(str(x["line"]) for x in rs[:6]) + (f",+{len(rs) - 6}" if len(rs) > 6 else "")
            print(f"{rk:8} {f}:{sym} [{lines}] {rs[0]['msg']} [{rs[0]['evidence']}]")
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps({"counts": dict(counts), "findings": rows}, indent=1) + "\n")
    if opt("--md"):
        md = ["# Stream audit (tools/portable/stream_audit.py)", "", f"{len(files)} files", ""]
        md += [f"- {k}: {counts.get(k, 0)}" for k in ("proved", "likely", "triaged", "n/a")]
        for rk in ("proved", "likely", "triaged"):
            md += ["", f"## {rk}", "", "| file:line | function | what | evidence |", "|---|---|---|---|"]
            md += [f"| {r['file']}:{r['line']} | {r['symbol']} | {r['msg']} | {r['evidence']} |"
                   for r in rows if r["rank"] == rk]
        Path(opt("--md")).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    main()
