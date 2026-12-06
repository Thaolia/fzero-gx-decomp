#!/usr/bin/env python3
"""A native (little-endian) store into memory that the GX decoder reads big-endian (class 40, r620).

The port decodes the display lists, the vertex data and the textures exactly as they lie on the console: big-endian
(platform/gx/gx_gp.h, gx_texture.h). The game code fills the FIFO through GX_WRITE_*, which store big-endian; a buffer that the GPU
reads LATER (a texture image, a TLUT, a display list, the vertex data of a GCMF model, the 0x40-byte output vertices of a skinned
model) has to be written big-endian too: FZGX_BE32_STORE / FZGX_BE16_STORE / FZGX_BE_F32_STORE / FZGX_BE_VEC3_STORE /
FZGX_BE_WORD3_* (include/fzgx_endian.h). A plain `*(f32 *)p = x`, `((u16 *)img)[i] = v`, `m->pos = v` or a `memcpy` of host floats is
right on the console (MWCC, big-endian) and writes the bytes in the wrong order on the host: the frame is drawn garbled, with no
fault. It is the write counterpart of what byteorder_audit.py (D-model, D-file) and swapcover_audit.py find on READS of disc data.
r120 (a1646b47: accessory, cloth, bg_san, bg_cas_d, `fn_80078538`) fixed the cases found by hand; byteorder's D-model looks at stores
through a GMA model pointer inside one function, this audit follows the buffer across functions and files and also knows buffers
that never were a model (textures, display lists).

The game does not call GXSetArray or GXCallDisplayList: the avdisp layer sends the commands itself (`fn_80078344` = CALL_DL) and
draws the vertices of a model straight from the file, so the buffers are the ones that reach `FZGX_GX_ADDRESS`, a texture or TLUT
object, `fn_8003887C` (GXBeginDisplayList), or are a model. Evidence that memory is read big-endian, derived from the tree but
SEEDS and SINK_PARAMS:
  sink    the argument of `fzgx_platform_gx_address` (FZGX_GX_ADDRESS / FZGX_GX_POINTER: what the decomp hands the GPU: the image of
          GXInitTexObj, the TLUT, the destination of a copy, the list of the CALL_DL wrapper) and the buffer argument of SINK_PARAMS
          (`fn_8003887C`). A library parameter that reaches it reaches every caller's argument
  seed    the results of `fn_80077B14` / `fn_80077B64` (GMA model: vertex array and count) and of the loaders (`fn_80071268`,
          `fn_1_D3768`, `fn_1_D3A4C`): byteorder_audit.py's list
  be      memory read or written through FZGX_BE*_LOAD/STORE/FIELD somewhere. Only a weak sign (a header converted in place and then
          used natively, a record that mixes console fields and host state): rows from it are LOW

The evidence flows over the whole tree as hops between locations (a variable, a parameter, a member `Record.member` or
`variable.member`, a global, an element of a table, the value a function returns): backwards from the evidence (the buffer behind a
pointer that reaches a sink is what the other assignments of that pointer name; a parameter the callee reads or hands to a sink is
that buffer at every call site) and then forwards from the buffers found (every alias, every use of the member). What keeps it
sharp, each measured on the tree: an address is a pointer, an array or an 8-byte integer (a `u32` is an offset or a handle);
an integer used as an index or compared with a count is not an address; a member is its own location (a record that holds a texture
and host state is not one buffer); following an interior pointer (`p + 0x80`, `&p->image`) back to its object costs 5 hops, so does
flowing into a local that is assigned from several buffers (the lifted code reuses one variable); a location with more than 40
neighbours (a generic container) is not crossed, the evidence itself is; a returned value only gets evidence from SEEDS (an
allocator that returns the buffer of GXInitTexObj in one place would make every allocation a texture). Stores that are the same
bytes in either order are not reported (0, -1, 0x8080), nor `h->n = FZGX_BE32_FIELD(h->n)` (a conversion in place, also through an
alias), a copy of the same width through a parameter, a store into a member of a record that holds a host pointer.

Rows (the check names the form of the write):
  G-store   `*(T *)p = v`, `p[i] = v`, `p->m = v` (T a float, an integer of 2+ bytes or a pointer) through a pointer into such memory
  G-rmw     the same by `+=`, `|=`, `++` (the read is native too)
  G-copy    `memcpy`/`memmove` or a struct assignment that moves host numbers into such memory (the source is typed as numbers and is
            not itself big-endian memory)
  G-call    a call that hands such memory to a parameter the callee writes host numbers through (`dst[0] = x`, a Vec member, or on to
            another such callee: `fn_8006E250(src, dst)` with `dst` a model vertex: the case r120 found by hand 23 times)
  rank      HIGH   a sink or a seed within 4 hops        MED    5 to 8 hops, or an interior pointer (a G-call is looked for up to 8)
            LOW    only a loose edge (a tainted argument into the callee's parameter), be evidence, or a stored host pointer (`--all`)
`triaged` = a row listed in tools/portable/gxstore_triage.json ([{file, fn?, root?, check?, rank, why}], `why` and the `rank` the
entry was written for are mandatory). Keys are stable (`G-store|file|fn|<type> via <root>`; G-call: `<callee>(arg i) via <root>`): the
root is the variable or object the store goes through; no line number, no evidence chain.

  python3 tools/portable/gxstore_audit.py [FILE.c ...] [--only SUBSTR] [--scope SUBSTR] [--all] [--chain] [--rev REV] [--jobs N]
        [--json OUT] [--md OUT] [--triage F | --no-triage] [--no-scan-cache] [--regional]

--scope SUBSTR   scan only the sources whose path contains SUBSTR (the evidence in other files is then not seen)
--only SUBSTR    report the rows whose file, function or root contains SUBSTR (the whole tree is still scanned)
--chain          print, per row, the locations the evidence was followed through
--rev REV        audit a git revision (`git archive` into a scratch copy, private scan cache). Recall, run on the text before the fix:
                 `--rev a1646b47~1 --no-triage src/dol/av/mathutil.c src/rel/main_rel/accessory.c src/dol/av/avdisp_mat.c` reports
                 36 of the 37 sites r120 converted in accessory.c (a `fn_8006E250(src, dst)` / `lbl_8006E1B0` call with a model
                 vertex as `dst`, or `*(Vec3 *)(base + ..) = n`): 29 on the line, 7 at the call of the helper that makes them
                 (`attach_parts`, `loop6`, `sim_upload`, `rope_skin`); the miss is `fn_1_11677C`, whose `v3` is a local the flow does
                 not link to a model. `--rev 7e955c43~1 --no-triage src/rel/main_rel/cloth.c src/rel/main_rel/bg_san.c
                 src/rel/main_rel/bg_cas_d.c` reports the 9 struct copies into model vertices that became FZGX_BE_WORD3_ASSIGN /
                 FZGX_BE_VEC3_STORE (cloth 4, bg_san 3, bg_cas_d 2): 9 of 9
Not seen: a buffer that never meets a sink or a seed (a texture handed over through a table the value flow cannot resolve, a
display list built by a callee in another module), a pointer that goes through a `u32` handle (FZGX_MMU_HANDLE) before the sink, a
store through a function-pointer slot, a pointer round-tripped through `memcpy` into a record, `u8` stores (endian-neutral),
a copy whose source is typed as bytes, the FIFO itself (every write goes through GX_WRITE_*). False positives: a host table that
shares an allocation with a texture (the sink makes the whole block a buffer: `+0x2628` of `fn_1_D4964`), a buffer reused for host
data after the GPU is done, a loose edge through a helper called with host memory in one place and a texture in another.
Exit status 0 (rows are a report).
"""
import collections
import ctypes
import fnmatch
import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
if __name__ == "__main__" and ("-h" in sys.argv[1:] or "--help" in sys.argv[1:]):
    print(__doc__)
    sys.exit(0)
sys.path.insert(0, str(HERE))


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


def _rev_reexec():
    """--rev REV: extract the revision and run this script again with the copy as the current directory."""
    rev = opt("--rev")
    if not rev or os.environ.get("GXSTORE_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="gxstore_rev_")).resolve()
    subprocess.run("git archive %s include src config | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=live)
    (tmp / "build/GFZE01").mkdir(parents=True)
    (tmp / "build/GFZE01/include").symlink_to(live / "build/GFZE01/include")
    args = []
    for i, a in enumerate(sys.argv[1:], 1):
        if a == "--rev" or sys.argv[i - 1] == "--rev":
            continue
        if sys.argv[i - 1] in ("--json", "--md", "--triage", "--port"):
            a = str((live / a).resolve())
        args.append(a)
    env = dict(os.environ, GXSTORE_REV_CHILD="1", FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args and "--no-triage" not in args:
        args += ["--triage", str(HERE / "gxstore_triage.json")]
    if "--port" not in args:
        args += ["--port", str(Path(os.environ.get("FZGX_PORT") or live / ".fzgx/portable/port").resolve())]
    r = subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env)
    sys.exit(r.returncode)


if __name__ == "__main__":
    _rev_reexec()

import _clang as C  # noqa: E402
from _clang import K, ci, scan  # noqa: E402

TK = ci.TypeKind
ROOT = C.ROOT
RANK = {"HIGH": 0, "MED": 1, "LOW": 2, "triaged": 3}
SEV = {"HIGH": "high", "MED": "med", "LOW": "low", "triaged": "info"}
sys.setrecursionlimit(20000)

lib = ci.conf.lib
lib.clang_getCursorUnaryOperatorKind.argtypes = [ci.Cursor]
lib.clang_Cursor_Evaluate.argtypes = [ci.Cursor]
lib.clang_Cursor_Evaluate.restype = ctypes.c_void_p
lib.clang_EvalResult_getKind.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsLongLong.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsLongLong.restype = ctypes.c_longlong
lib.clang_EvalResult_getAsDouble.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsDouble.restype = ctypes.c_double
lib.clang_EvalResult_dispose.argtypes = [ctypes.c_void_p]
UO_POSTINC, UO_POSTDEC, UO_PREINC, UO_PREDEC, UO_ADDR, UO_DEREF = 1, 2, 3, 4, 5, 6

# results that are a GMA/GCMF model address (byteorder_audit.py MODEL_SEEDS / MODEL_RESULTS)
SEEDS = {"fn_80077B14", "fn_80077B64", "fn_80071268", "fn_1_D3768", "fn_1_D3A4C"}
# functions whose argument i is a buffer the GPU reads: the FIFO is redirected to it (GXBeginDisplayList)
SINK_PARAMS = {"fn_8003887C": 0, "GXBeginDisplayList": 0}
ADDR_CALL = {"fzgx_platform_gx_address"}                    # FZGX_GX_ADDRESS / FZGX_GX_POINTER outside MWCC
PASS_CALL = {"fzgx_platform_mmu_address"}                   # FZGX_MMU_ADDR: the handle's value is the address
BE_LOAD = {"fzgx_be32_load", "fzgx_be16_load", "fzgx_be_f32_load"}
BE_STORE = {"fzgx_be32_store", "fzgx_be16_store", "fzgx_be_f32_store"}
COPY_CALL = {"memcpy", "memmove", "__memcpy", "bcopy"}
# locations that are never a GX buffer: the SDK's own state record (GXInit hands `gx` to GXSetArray as a dummy base)
NOT_BUFFER = {"G:gx"}
POLY_W = 5          # cost of flowing into a local that is assigned from several different buffers: the lifted code reuses one variable
INTERIOR_W = 5      # cost of following an interior pointer back to the object it points into (see Extractor.interior)
SKIP_FN = re.compile(r"^fzgx_(be|le)\w*$")

INT_SIZED = {TK.INT, TK.UINT, TK.LONG, TK.ULONG, TK.LONGLONG, TK.ULONGLONG}
INTS = INT_SIZED | {TK.SHORT, TK.USHORT, TK.CHAR_S, TK.CHAR_U, TK.SCHAR, TK.UCHAR, TK.BOOL, TK.ENUM, TK.WCHAR}
WRAP = (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR)
ARRAYS = (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY)
ASSIGN_OPS = {"Assign"}
COMPOUND_OPS = {"MulAssign", "DivAssign", "RemAssign", "AddAssign", "SubAssign", "ShlAssign", "ShrAssign", "AndAssign",
                "XorAssign", "OrAssign"}


def kids(c):
    return [k for k in c.get_children() if k.kind not in (K.TYPE_REF, K.UNEXPOSED_ATTR)]


def plain(e):
    """The expression under parentheses, implicit and explicit casts."""
    while e is not None and e.kind in WRAP:
        ks = kids(e)
        if len(ks) != 1:
            break
        e = ks[0]
    return e


def canon(t):
    return t.get_canonical()


def addr_t(t):
    """A type that can carry the address of a buffer on the host: a pointer, an array, or an 8-byte integer (`uptr`, `sptr`). A
    32-bit integer is an offset or a console handle there (FZGX_MMU_HANDLE), not an address."""
    t = canon(t)
    return t.kind == TK.POINTER or t.kind in ARRAYS or (t.kind in INT_SIZED and t.get_size() >= 8)


def wide_scalar(t):
    """A number of 2+ bytes (float, integer, enum, pointer): what a little-endian store writes in the wrong order."""
    t = canon(t)
    if t.kind in (TK.FLOAT, TK.DOUBLE, TK.LONGDOUBLE, TK.POINTER):
        return True
    return t.kind in INTS and t.get_size() >= 2


def wide_record(t, depth=0):
    """A struct/union/array with a member that is a wide scalar."""
    t = canon(t)
    if wide_scalar(t):
        return True
    if depth >= 4:
        return False
    if t.kind in ARRAYS:
        return wide_record(t.get_array_element_type(), depth + 1)
    if t.kind == TK.RECORD:
        return any(wide_record(f.type, depth + 1) for f in t.get_fields())
    return False


def tyname(t):
    t = canon(t)
    if t.kind == TK.POINTER:
        return "ptr"
    if t.kind in ARRAYS:
        return tyname(t.get_array_element_type()) + "[]"
    if t.kind == TK.RECORD:
        return "struct"
    n = t.get_size()
    if t.kind in (TK.FLOAT, TK.DOUBLE, TK.LONGDOUBLE):
        return "f%d" % (8 * n)
    signed = t.kind in (TK.INT, TK.SHORT, TK.LONG, TK.LONGLONG, TK.CHAR_S, TK.SCHAR)
    return ("s" if signed else "u") + str(8 * max(n, 0))


def binop(c):
    try:
        return c.binary_operator.name
    except Exception:   # noqa: BLE001
        return None


def unop(c):
    return lib.clang_getCursorUnaryOperatorKind(c) if c.kind == K.UNARY_OPERATOR else 0


def const_val(c):
    """('i', n) or ('f', x) for a constant expression, else None."""
    try:
        r = lib.clang_Cursor_Evaluate(c)
    except Exception:   # noqa: BLE001
        return None
    if not r:
        return None
    try:
        k = lib.clang_EvalResult_getKind(r)
        if k == 1:
            return ("i", int(lib.clang_EvalResult_getAsLongLong(r)))
        if k == 2:
            return ("f", float(lib.clang_EvalResult_getAsDouble(r)))
    finally:
        lib.clang_EvalResult_dispose(r)
    return None


def uniform_bytes(cv, n):
    """A constant whose n bytes are all equal (0, -1, 0x80808080): the same in either byte order."""
    if cv is None:
        return False
    if cv[0] == "f":
        return cv[1] == 0.0
    v = cv[1] & ((1 << (8 * n)) - 1)
    b = v & 0xFF
    return all(((v >> (8 * i)) & 0xFF) == b for i in range(n))


def text(c, n=80):
    try:
        toks = [t.spelling for t in c.get_tokens()]
    except Exception:   # noqa: BLE001
        return ""
    return " ".join(toks)[:n]


def fkey(decl, rel):
    """Identity of a function: its name, and the file for a static one."""
    try:
        if decl.storage_class == ci.StorageClass.STATIC:
            return "%s:%s" % (rel, decl.spelling)
    except Exception:   # noqa: BLE001
        pass
    return decl.spelling


class Extractor:
    """One file: the flows between locations, the stores and the evidence, as plain data (see the module doc). A location is
    `P:fn:i` (parameter), `L:fn:name@line` (local), `G:name` (global; `G:file:name` for a static), `F:Record.member`, `R:fn` (the
    value a function returns), `E:loc` (an element/pointee that is itself a pointer), `O:loc` (the storage of a scalar variable)."""

    def __init__(self, tu, path):
        self.tu = tu
        self.path = path
        self.rel = C.rel(path) or path
        self.flows = []     # (dst, (src atoms), kind) kind: l local, a argument, r return
        self.stores = []    # dict rows
        self.evid = []      # (kind, (atoms), fn, line, info)
        self.fn = ""
        self.fnparams = {}
        self.hostrec = {}
        self.idx = set()    # integer variables of the current function that are indexes or counters, not addresses
        self.nsite = 0

    # ---- locations -------------------------------------------------------------------------------------------
    def loc(self, d):
        """Location id of a variable/parameter declaration."""
        if d.kind == K.PARM_DECL:
            i = self.fnparams.get(d.hash)
            if i is not None:
                return "P:%s:%d" % (self.fn, i)
            return "P:?:%s" % d.spelling
        sc = d.storage_class
        par = d.semantic_parent
        if sc == ci.StorageClass.STATIC:
            if par is not None and par.kind == K.FUNCTION_DECL:
                return "G:%s:%s:%s" % (self.rel, par.spelling, d.spelling)
            return "G:%s:%s" % (self.rel, d.spelling)
        if sc == ci.StorageClass.EXTERN or par is None or par.kind == K.TRANSLATION_UNIT:
            return "G:" + d.spelling
        return "L:%s:%s@%d" % (self.fn, d.spelling, d.location.line)

    def field_loc(self, f):
        par = f.semantic_parent
        name = ""
        if par is not None:
            name = par.type.spelling if par.type is not None and par.type.spelling else par.spelling
            name = re.sub(r"^(struct|union) ", "", name)
            if not name or "(" in name or "anonymous" in name:     # an anonymous record is named by the place that defines it
                loc = par.location
                name = "(anon %s:%d)" % (C.rel(loc.file.name) if loc.file else "?", loc.line)
        return "F:%s.%s" % (name, f.spelling)

    def member_loc(self, e):
        """The location of member expression e: `<variable>.member` when the base is an object (a local or global record), else
        `F:Record.member` (every instance of the record shares it)."""
        ks = kids(e)
        base = plain(ks[0]) if ks else None
        r = e.referenced
        if base is not None and canon(base.type).kind == TK.RECORD:
            if base.kind == K.DECL_REF_EXPR and base.referenced is not None and base.referenced.kind in (K.VAR_DECL, K.PARM_DECL):
                return "%s.%s" % (self.loc(base.referenced), r.spelling)
            if base.kind == K.MEMBER_REF_EXPR:
                return "%s.%s" % (self.member_loc(base), r.spelling)
        return self.field_loc(r)

    def callee(self, c):
        r = c.referenced
        if r is not None and r.kind == K.FUNCTION_DECL:
            return r
        return None

    # ---- atoms -----------------------------------------------------------------------------------------------
    def atoms(self, e, depth=0):
        """The locations whose pointee (or which, for an array) the value of expression e may be an address in."""
        e = plain(e)
        if e is None or depth > 12:
            return set()
        k = e.kind
        if k == K.DECL_REF_EXPR:
            r = e.referenced
            if r is not None and r.kind in (K.VAR_DECL, K.PARM_DECL) and r.hash not in self.idx:
                t = canon(r.type)
                if addr_t(t) or t.kind == TK.RECORD:
                    return {self.loc(r)}
            return set()
        if k == K.MEMBER_REF_EXPR:
            r = e.referenced
            if r is None or r.kind != K.FIELD_DECL:
                return set()
            t = canon(e.type)
            if t.kind in ARRAYS or t.kind == TK.RECORD or addr_t(t):
                return {self.member_loc(e)}       # the member (an array or record: the object itself; a pointer: its location)
            return set()
        if k == K.ARRAY_SUBSCRIPT_EXPR:
            ks = kids(e)
            if len(ks) != 2:
                return set()
            et = canon(e.type)
            a = self.atoms(ks[0], depth + 1)
            if et.kind in ARRAYS or et.kind == TK.RECORD:
                return a
            if addr_t(et):
                return {"E:" + x for x in a}
            return set()
        if k == K.UNARY_OPERATOR:
            op = unop(e)
            ks = kids(e)
            if not ks:
                return set()
            if op == UO_ADDR:
                # the object and the member it is in: `&skin[k].v` points into skin (a flow from skin reaches it); following it
                # back to skin is an interior step (Extractor.interior) and costs more
                return self.region(ks[0], depth + 1, store=True)
            if op == UO_DEREF:
                et = canon(e.type)
                a = self.atoms(ks[0], depth + 1)
                if et.kind in ARRAYS or et.kind == TK.RECORD:
                    return a
                if addr_t(et):
                    return {"E:" + x for x in a}
            return set()
        if k == K.BINARY_OPERATOR:
            op = binop(e)
            ks = kids(e)
            if len(ks) != 2:
                return set()
            if op in ("Add", "Sub", "And", "Or", "Xor"):
                return self.atoms(ks[0], depth + 1) | self.atoms(ks[1], depth + 1)
            if op in ("Comma", "Assign"):
                return self.atoms(ks[1], depth + 1)
            return set()
        if k == K.CONDITIONAL_OPERATOR:
            ks = kids(e)
            if len(ks) == 3:
                return self.atoms(ks[1], depth + 1) | self.atoms(ks[2], depth + 1)
            return set()
        if k == K.CALL_EXPR:
            d = self.callee(e)
            if d is None:
                return set()
            name = d.spelling
            args = list(e.get_arguments())
            if (name in PASS_CALL or name in COPY_CALL) and args:
                return self.atoms(args[0], depth + 1)
            if name in BE_LOAD or name in BE_STORE or name in ADDR_CALL:
                return set()
            return {"R:" + fkey(d, self.rel)}
        if k == K.UNEXPOSED_EXPR:
            ks = kids(e)
            if len(ks) == 1:
                return self.atoms(ks[0], depth + 1)
        return set()

    def region(self, lv, depth=0, store=False):
        """The locations of the memory an lvalue designates. `store`: where a store to `lv` lands (the member and the whole record
        it is in); else what `&lv` is the address of (the member alone)."""
        lv = plain(lv)
        if lv is None or depth > 12:
            return set()
        k = lv.kind
        if k == K.DECL_REF_EXPR:
            r = lv.referenced
            if r is None or r.kind not in (K.VAR_DECL, K.PARM_DECL):
                return set()
            t = canon(r.type)
            if t.kind in ARRAYS or t.kind == TK.RECORD:
                return {self.loc(r)}
            return {"O:" + self.loc(r)}
        if k == K.MEMBER_REF_EXPR:
            ks = kids(lv)
            if not ks:
                return set()
            r = lv.referenced
            if not store:
                return {self.member_loc(lv)} if r is not None and r.kind == K.FIELD_DECL else set()
            out = self.atoms(ks[0], depth + 1) if canon(ks[0].type).kind == TK.POINTER else self.region(ks[0], depth + 1, True)
            if r is not None and r.kind == K.FIELD_DECL and (canon(lv.type).kind in ARRAYS or canon(lv.type).kind == TK.RECORD):
                out = out | {self.member_loc(lv)}     # a store through an array/record member also lands in that member
            return out
        if k == K.ARRAY_SUBSCRIPT_EXPR:
            ks = kids(lv)
            if len(ks) != 2:
                return set()
            bt = canon(ks[0].type)
            if bt.kind == TK.POINTER:
                return self.atoms(ks[0], depth + 1)
            if bt.kind in ARRAYS:
                return self.region(ks[0], depth + 1, store)
            if canon(ks[1].type).kind == TK.POINTER:       # `i[a]`
                return self.atoms(ks[1], depth + 1)
            return set()
        if k == K.UNARY_OPERATOR and unop(lv) == UO_DEREF:
            ks = kids(lv)
            return self.atoms(ks[0], depth + 1) if ks else set()
        if k == K.UNEXPOSED_EXPR:
            ks = kids(lv)
            if len(ks) == 1:
                return self.region(ks[0], depth + 1, store)
        return set()

    def root(self, lv, depth=0):
        """A stable name for the pointer or object a store goes through: the variable, the global, `callee()`."""
        lv = plain(lv)
        if lv is None or depth > 12:
            return "?"
        k = lv.kind
        if k == K.DECL_REF_EXPR:
            return lv.spelling
        if k in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR, K.UNARY_OPERATOR, K.UNEXPOSED_EXPR):
            ks = kids(lv)
            if k == K.MEMBER_REF_EXPR and not ks:
                return lv.spelling
            if k == K.UNARY_OPERATOR and unop(lv) not in (UO_ADDR, UO_DEREF):
                return "?"
            return self.root(ks[0], depth + 1) if ks else "?"
        if k == K.BINARY_OPERATOR:
            ks = kids(lv)
            for x in ks:
                if canon(x.type).kind in (TK.POINTER, *ARRAYS):
                    return self.root(x, depth + 1)
            return self.root(ks[0], depth + 1) if ks else "?"
        if k == K.CALL_EXPR:
            d = self.callee(lv)
            if d is not None and (d.spelling in PASS_CALL or d.spelling in COPY_CALL):
                args = list(lv.get_arguments())
                return self.root(args[0], depth + 1) if args else "?"
            return (d.spelling if d is not None else "?") + "()"
        if k == K.CONDITIONAL_OPERATOR:
            ks = kids(lv)
            return self.root(ks[1], depth + 1) if len(ks) == 3 else "?"
        return "?"

    # ---- walk ------------------------------------------------------------------------------------------------
    def run(self):
        for c in self.tu.cursor.get_children():
            if c.kind == K.FUNCTION_DECL and c.is_definition() and c.location.file and c.location.file.name == self.path:
                self.func(c)

    def func(self, f):
        self.fn = fkey(f, self.rel)
        if SKIP_FN.match(self.fn):
            return
        self.fnparams = {p.hash: i for i, p in enumerate(f.get_arguments())}
        self.idx = set()
        for ch in f.get_children():
            if ch.kind == K.COMPOUND_STMT:
                self.prescan(ch)
        for ch in f.get_children():
            if ch.kind == K.COMPOUND_STMT:
                self.walk(ch)

    def mark_idx(self, e, depth=0):
        """Integer variables in an index expression (`a[v + 1]`, `a[v * 4]`) are indexes."""
        e = plain(e)
        if e is None or depth > 6:
            return
        if e.kind == K.DECL_REF_EXPR:
            r = e.referenced
            if r is not None and r.kind in (K.VAR_DECL, K.PARM_DECL) and canon(r.type).kind != TK.POINTER:
                self.idx.add(r.hash)
        elif e.kind == K.BINARY_OPERATOR and binop(e) in ("Add", "Sub", "Mul", "Shl", "Shr", "And", "Or"):
            for x in kids(e):
                self.mark_idx(x, depth + 1)

    def prescan(self, c):
        """Variables that are used as an array index or compared with a count are counters: `v6 = v2 + 1; while (v6 < n)` in the
        register-reusing lifted code makes an index out of the variable that also held a model pointer elsewhere."""
        k = c.kind
        if k == K.ARRAY_SUBSCRIPT_EXPR:
            ks = kids(c)
            if len(ks) == 2:
                self.mark_idx(ks[1])
        elif k == K.BINARY_OPERATOR and binop(c) in ("LT", "LE", "GT", "GE"):
            ks = kids(c)
            if len(ks) == 2:
                for a, b in ((ks[0], ks[1]), (ks[1], ks[0])):
                    pa, pb = plain(a), plain(b)
                    if pa is not None and pa.kind == K.DECL_REF_EXPR and canon(pb.type).kind != TK.POINTER \
                            and canon(pb.type).get_size() <= 4:
                        self.mark_idx(pa)
        for ch in c.get_children():
            if ch.kind not in (K.TYPE_REF, K.UNEXPOSED_ATTR):
                self.prescan(ch)

    def flow(self, dsts, srcs, kind, expr=None):
        if srcs:
            w = (self.interior(expr) or 1) if expr is not None else 1
            for d in dsts:
                self.flows.append((d, tuple(sorted(srcs)), kind, w, self.fn, 0, ""))

    def interior(self, e, depth=0):
        """0, or what following e back to its object costs: the value of e points INTO the object its atoms name (`p + 0x80`: INTERIOR_W;
        `&buf[i].v`: INTERIOR_W, an element of an array; `&p->image`: INTERIOR_W + 1, a member of one record) rather than at its start. What the GPU reads from such an
        address is part of the object, not all of it (a header the host edits sits before the image)."""
        e = plain(e)
        if e is None or depth > 6:
            return 0
        k = e.kind
        if k == K.BINARY_OPERATOR and binop(e) in ("Add", "Sub"):
            for x in kids(e):
                cv = const_val(x)
                if cv is not None and cv == ("i", 0):
                    return 0
            return INTERIOR_W
        if k == K.CONDITIONAL_OPERATOR:
            ks = kids(e)
            return max(self.interior(ks[1], depth + 1), self.interior(ks[2], depth + 1)) if len(ks) == 3 else 0
        if k == K.UNARY_OPERATOR and unop(e) == UO_ADDR:
            ks = kids(e)
            x = plain(ks[0]) if ks else None
            elem = member = False
            while x is not None and depth < 12:
                depth += 1
                if x.kind == K.MEMBER_REF_EXPR:
                    r = x.referenced
                    try:
                        if r is not None and r.kind == K.FIELD_DECL and r.get_field_offsetof() != 0:
                            member = True
                    except Exception:   # noqa: BLE001
                        member = True
                    xs = kids(x)
                    x = plain(xs[0]) if xs else None
                    continue
                if x.kind == K.ARRAY_SUBSCRIPT_EXPR:
                    xs = kids(x)
                    cv = const_val(xs[1]) if len(xs) == 2 else None
                    if not (cv is not None and cv == ("i", 0)):
                        elem = True
                    x = plain(xs[0])
                    continue
                if x.kind == K.UNARY_OPERATOR and unop(x) == UO_DEREF:
                    xs = kids(x)
                    x = plain(xs[0]) if xs else None
                    if x is not None and x.kind == K.BINARY_OPERATOR:
                        elem = True
                    continue
                break
            if elem:
                return INTERIOR_W               # an element of an array of records: still the buffer's data (`&skin[k].v`)
            if member:
                return INTERIOR_W + 1           # a member of one record (`&obj->state`): a field, not the buffer
        return 0

    def lvalue_locs(self, lv):
        """The locations that receive a pointer value assigned to lvalue lv."""
        lv = plain(lv)
        if lv is None or not addr_t(lv.type):
            return []
        k = lv.kind
        if k == K.DECL_REF_EXPR:
            r = lv.referenced
            if r is not None and r.kind in (K.VAR_DECL, K.PARM_DECL) and r.hash not in self.idx:
                return [self.loc(r)]
            return []
        if k == K.MEMBER_REF_EXPR:
            r = lv.referenced
            return [self.member_loc(lv)] if r is not None and r.kind == K.FIELD_DECL else []
        if k == K.ARRAY_SUBSCRIPT_EXPR:
            ks = kids(lv)
            return ["E:" + x for x in self.atoms(ks[0])] if len(ks) == 2 else []
        if k == K.UNARY_OPERATOR and unop(lv) == UO_DEREF:
            ks = kids(lv)
            return ["E:" + x for x in self.atoms(ks[0])] if ks else []
        return []

    def walk(self, c):
        k = c.kind
        if k == K.VAR_DECL:
            ks = kids(c)
            if ks and addr_t(c.type) and ks[-1].kind not in (K.PARM_DECL,) and c.hash not in self.idx:
                a = self.atoms(ks[-1])
                if a:
                    self.flow([self.loc(c)], a, "l", ks[-1])
        elif k in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR):
            op = binop(c)
            ks = kids(c)
            if len(ks) == 2:
                if op in ASSIGN_OPS:
                    self.store(ks[0], "G-store", ks[1], c)
                    if addr_t(ks[0].type):
                        self.flow(self.lvalue_locs(ks[0]), self.atoms(ks[1]), "l", ks[1])
                elif op in COMPOUND_OPS:
                    self.store(ks[0], "G-rmw", None, c)
        elif k == K.UNARY_OPERATOR:
            if unop(c) in (UO_POSTINC, UO_POSTDEC, UO_PREINC, UO_PREDEC):
                ks = kids(c)
                if ks:
                    self.store(ks[0], "G-rmw", None, c)
        elif k == K.CALL_EXPR:
            self.call(c)
        elif k == K.RETURN_STMT:
            ks = kids(c)
            if ks:
                self.flow(["R:" + self.fn], self.atoms(ks[0]), "r", ks[0])
        for ch in c.get_children():
            if ch.kind not in (K.TYPE_REF, K.UNEXPOSED_ATTR):
                self.walk(ch)

    def store(self, lhs, check, rhs, node):
        lv = plain(lhs)
        if lv is None:
            return
        t = canon(lv.type)
        if t.kind == TK.RECORD:
            if not wide_record(t):
                return
            check = "G-copy"
        elif not wide_scalar(t):
            return
        if lv.kind == K.DECL_REF_EXPR:
            r = lv.referenced
            if r is None or r.kind not in (K.VAR_DECL, K.PARM_DECL):
                return
            tt = canon(r.type)
            if tt.kind not in ARRAYS and self.loc(r).startswith(("L:", "P:")):
                return          # a local scalar or record, a parameter: not a buffer (a local array can be)
        reg = self.region(lv, store=True)
        if not reg:
            return
        if rhs is not None and t.kind != TK.RECORD and uniform_bytes(const_val(rhs), max(t.get_size(), 1)):
            return              # 0, -1, 0x8080...: the same bytes in either order
        if self.host_field(lv):
            return
        if rhs is not None and self.raw_copy(rhs, t):
            return              # `d[i] = s[i]` through a parameter: a copy of whatever bytes the caller passes
        bel = self.be_loads(rhs) if rhs is not None else set()
        if bel & reg:
            return              # `h->n = FZGX_BE32_FIELD(h->n)`: the buffer is being converted to host order in place
        src = None
        if check == "G-copy" and rhs is not None:
            src = tuple(sorted(self.region(rhs, store=True)))
        self.nsite += 1
        self.stores.append({"check": check, "fn": self.fn, "file": self.rel, "line": node.location.line,
                            "atoms": tuple(sorted(reg)), "ty": tyname(t), "root": self.root(lv), "text": text(node),
                            "src": src, "bel": tuple(sorted(bel)), "dat": self.dataish(lv)})

    def peel_member(self, lv):
        """`*(T *)&p->m` is the member m: the lvalue the store is to, as a member expression when it is one."""
        lv = plain(lv)
        if lv is not None and lv.kind == K.UNARY_OPERATOR and unop(lv) == UO_DEREF:
            ks = kids(lv)
            inner = plain(ks[0]) if ks else None
            if inner is not None and inner.kind == K.UNARY_OPERATOR and unop(inner) == UO_ADDR and kids(inner):
                return plain(kids(inner)[0])
        return lv

    def dataish(self, lv):
        """The store writes data (an element, `*p`, a member of a record of floats such as Vec), not a state member of a mixed
        record (`obj->flags`, `ctx->unk_30`): only data writes make a parameter a writer."""
        lv = self.peel_member(lv)
        if lv is None or lv.kind != K.MEMBER_REF_EXPR:
            return True
        r = lv.referenced
        if r is None or r.kind != K.FIELD_DECL or r.semantic_parent is None:
            return True
        par = r.semantic_parent
        h = ("d", par.hash)
        if h not in self.hostrec:
            def fl(t, d=0):
                t = canon(t)
                if t.kind in ARRAYS:
                    return fl(t.get_array_element_type(), d + 1)
                if t.kind == TK.RECORD and d < 3:
                    return all(fl(f.type, d + 1) for f in t.get_fields())
                return t.kind in (TK.FLOAT, TK.DOUBLE) or (t.kind in (TK.UCHAR, TK.CHAR_U, TK.CHAR_S, TK.SCHAR) and d > 0)
            self.hostrec[h] = all(fl(f.type) for f in par.type.get_fields())
        return self.hostrec[h]

    def raw_copy(self, rhs, t):
        """The value is a bare load of the same width through a pointer parameter of this function: the store copies bytes."""
        x = plain(rhs)
        if x is None or x.kind not in (K.ARRAY_SUBSCRIPT_EXPR, K.UNARY_OPERATOR, K.MEMBER_REF_EXPR):
            return False
        if x.kind == K.UNARY_OPERATOR and unop(x) != UO_DEREF:
            return False
        if canon(x.type).get_size() != t.get_size():
            return False
        pre = "P:%s:" % self.fn
        return any(a.startswith(pre) for a in self.region(x, store=True))

    def host_field(self, lv):
        """`p->f = v` where the record of f holds a host pointer (a `T *` or `uptr` member): a record of the host, not a view of
        console memory (those keep their addresses in 32-bit words), so the store is not into big-endian data."""
        lv = self.peel_member(lv)
        if lv is None or lv.kind != K.MEMBER_REF_EXPR:
            return False
        r = lv.referenced
        if r is None or r.kind != K.FIELD_DECL or r.semantic_parent is None:
            return False
        par = r.semantic_parent
        h = par.hash
        if h not in self.hostrec:
            self.hostrec[h] = any(canon(f.type).kind == TK.POINTER or f.type.spelling in ("uptr", "sptr")
                                  for f in par.type.get_fields())
        return self.hostrec[h]

    def be_loads(self, e, depth=0):
        """The locations a value reads big-endian (FZGX_BE*_LOAD / FIELD) in expression e."""
        out = set()
        if e is None or depth > 8:
            return out
        if e.kind == K.CALL_EXPR:
            d = self.callee(e)
            args = list(e.get_arguments())
            if d is not None and d.spelling in BE_LOAD and args:
                a0 = plain(args[0])
                if a0 is not None and a0.kind == K.UNARY_OPERATOR and unop(a0) == UO_ADDR and kids(a0):
                    out |= self.region(kids(a0)[0], store=True)     # `&h->n`: the record h as a store to h->n would name it
                out |= self.atoms(args[0])
        for x in kids(e):
            out |= self.be_loads(x, depth + 1)
        return out

    def pointee_wide(self, e):
        """For a copy source: does the pointee type of the expression, before the casts, hold numbers (None: unknown bytes)?"""
        x = e
        while x is not None and x.kind in WRAP:
            ks = kids(x)
            if len(ks) != 1:
                break
            x = ks[0]
        if x is None:
            return None
        t = canon(x.type)
        if t.kind == TK.POINTER:
            p = canon(t.get_pointee())
            if p.kind == TK.VOID or (p.get_size() == 1 and p.kind != TK.RECORD):
                return None
            return wide_record(p)
        if t.kind in ARRAYS:
            return wide_record(t.get_array_element_type())
        return None

    def call(self, c):
        d = self.callee(c)
        if d is None:
            return
        name = d.spelling
        args = list(c.get_arguments())
        line = c.location.line
        if name in BE_LOAD or name in BE_STORE:
            if not args:
                return
            a = self.atoms(args[0])
            if name in BE_STORE and len(args) > 1:
                t0 = text(args[0], 200).replace(" ", "").lstrip("&(").rstrip(")")
                t1 = text(args[1], 200).replace(" ", "").strip("()")
                if t0 and t0 == t1:
                    return      # in-place swap of a word read natively: the buffer is host order afterwards
            if a:
                self.evid.append(("be", tuple(sorted(a)), self.fn, line, name, self.interior(args[0])))
            return
        if name in ADDR_CALL:
            if args:
                a = self.atoms(args[0])
                if a:
                    self.evid.append(("sink", tuple(sorted(a)), self.fn, line, "gx_address", self.interior(args[0])))
            return
        if name in SINK_PARAMS and len(args) > SINK_PARAMS[name]:
            a = self.atoms(args[SINK_PARAMS[name]])
            if a:
                self.evid.append(("sink", tuple(sorted(a)), self.fn, line, name, self.interior(args[SINK_PARAMS[name]])))
        if name in COPY_CALL and len(args) >= 2:
            reg = self.atoms(args[0])
            if reg and self.pointee_wide(args[1]):
                self.nsite += 1
                self.stores.append({"check": "G-copy", "fn": self.fn, "file": self.rel, "line": line,
                                    "atoms": tuple(sorted(reg)), "ty": "memcpy", "root": self.root(args[0]),
                                    "text": text(c), "src": tuple(sorted(self.atoms(args[1]))), "bel": ()})
            return
        key = fkey(d, self.rel)
        for i, a in enumerate(args):
            s = self.atoms(a)
            if s:
                self.flows.append(("P:%s:%d" % (key, i), tuple(sorted(s)), "a", self.interior(a) or 1,
                                   self.fn, line, self.root(a)))


def per_file(tu, path):
    errors = sum(1 for dg in tu.diagnostics if dg.severity >= 3)
    ex = Extractor(tu, path)
    ex.run()
    return {"file": ex.rel, "errors": errors, "flows": ex.flows, "stores": ex.stores, "evid": ex.evid, "sites": ex.nsite}


# ---------------------------------------------------------------------------------------------------------------------
# solve

BACK_HOPS = 4       # how far the evidence is followed back from a sink (assignments, arguments)
TOTAL_HOPS = 8      # and back plus forward, in all
LOOSE_HOPS = 2      # a tainted argument into the callee's parameter, onwards
HUB = 40            # a location read or assigned in more places than this is a generic container: the flow stops there
HIGH_HOPS = 4       # a sink at most this far from the store is HIGH, further MED


def closure(starts, edges, maxd, hub=HUB, exempt=()):
    """Multi-source shortest paths over `edges` {node: [(next, cost)]}: ({node: cost}, {node: parent}). `starts` maps a node to its
    initial cost (a set: 0). A node with more than `hub` neighbours is reached but not left, unless it is in `exempt` (the
    evidence itself: the result of a seed function has a use in every caller)."""
    import heapq
    dist = {n: (starts[n] if isinstance(starts, dict) else 0) for n in starts}
    par = {n: None for n in starts}
    heap = [(d, n) for n, d in dist.items()]
    heapq.heapify(heap)
    while heap:
        d, n = heapq.heappop(heap)
        if d > dist.get(n, d) or d >= maxd:
            continue
        es = edges.get(n, ())
        if len(es) > hub and n not in exempt:
            continue
        for m, w in es:
            if m not in dist or dist[m] > d + w:
                dist[m] = d + w
                par[m] = n
                heapq.heappush(heap, (d + w, m))
    return dist, par


def solve(results):
    fwd_s = collections.defaultdict(list)   # strict forward: local and return edges
    fwd_a = collections.defaultdict(list)   # loose forward: arguments into the callee's parameter
    bwd = collections.defaultdict(list)     # backward: dst -> src atoms (an interior pointer costs more to follow back)
    srcs_of = collections.defaultdict(set)  # the buffers a local is assigned from
    for r in results:
        for dst, srcs, kind, w, fn, line, root in r["flows"]:
            if kind == "l" and dst.startswith("L:"):
                srcs_of[dst].update(x for x in srcs if x != dst)
    poly = {d for d, v in srcs_of.items() if len(v) >= 2}
    for r in results:
        for dst, srcs, kind, w, fn, line, root in r["flows"]:
            for s in srcs:
                if s in NOT_BUFFER or dst in NOT_BUFFER:
                    continue
                (fwd_a if kind == "a" else fwd_s)[s].append((dst, POLY_W if dst in poly else 1))
                if kind in ("l", "a"):
                    if not s.startswith("R:"):
                        bwd[dst].append((s, w))
                elif dst[2:] in SEEDS:
                    bwd[dst].append((s, w))
    both = collections.defaultdict(list)
    for src in (fwd_s, fwd_a):
        for k, v in src.items():
            both[k].extend(v)
    out = {}
    for ev in ("sink", "be"):
        starts = {"R:" + s: ("seed", "", 0, "result of " + s, 0) for s in SEEDS} if ev == "sink" else {}
        for r in results:
            for kind, atoms, fn, line, info, inter in r["evid"]:
                if kind == ev:
                    for a in atoms:
                        if a not in NOT_BUFFER:
                            old = starts.get(a)
                            if old is None or inter < old[4]:
                                starts[a] = (info, fn, line, info, inter)
        ex = set(starts)
        bd, bp = closure({a: v[4] for a, v in starts.items()}, bwd, BACK_HOPS + INTERIOR_W, exempt=ex)   # the buffers behind the evidence
        sd, sp = closure(bd, fwd_s, TOTAL_HOPS, exempt=ex)                                              # and every alias of them
        ld, lp = closure(sd, both, TOTAL_HOPS + LOOSE_HOPS, exempt=ex)
        out[ev] = {"back": bp, "bd": bd, "sd": sd, "sp": sp, "ld": ld, "lp": lp, "starts": starts}
    return out


def chain(t, node, loose=False):
    """The locations from `node` to the evidence: up the forward parents, then up the backward ones."""
    out = [node]
    pars = [t["lp"], t["sp"], t["back"]] if loose else [t["sp"], t["back"]]
    for par in pars:
        while par.get(node) is not None and len(out) < 14:
            node = par[node]
            out.append(node)
    return out


def classify(row, tainted):
    """(rank, evidence, chain, origin, hops) of a store row, or None when no evidence reaches its memory."""
    if row["check"] == "G-copy" and row["src"]:
        for ev in ("sink", "be"):
            if any(a in tainted[ev]["sd"] for a in row["src"]):
                return None         # big-endian memory copied into big-endian memory
    best = None
    for ev in ("sink", "be"):
        t = tainted[ev]
        for a in row["atoms"]:
            if a in t["sd"]:
                d = t["sd"][a]
                rk = ("HIGH" if d <= HIGH_HOPS else "MED") if ev == "sink" else "LOW"
                cand = (rk, d, ev, a, False)
            elif a in t["ld"]:
                cand = ("LOW", t["ld"][a], ev, a, True)
            else:
                continue
            if best is None or (RANK[cand[0]], cand[1]) < (RANK[best[0]], best[1]):
                best = cand
    if best is None:
        return None
    rk, d, ev, a, loose = best
    if row["ty"] == "ptr" and RANK[rk] < RANK["LOW"]:
        rk = "LOW"              # a host pointer is not something the GPU reads
    ch = chain(tainted[ev], a, loose)
    if row.get("bel") and set(row["bel"]) & set(ch):
        return None             # a host-order copy of big-endian memory made through an alias of it (the conversion of a loader)
    return rk, ev, ch, tainted[ev]["starts"].get(ch[-1]), d


def writer_params(results):
    """{P:F:i}: the parameters a function stores a number of 2+ bytes through (`dst[0] = x`), directly or by passing them on to
    such a function. A call that hands one of them big-endian memory writes host-order numbers into it."""
    w = set()
    for r in results:
        for st in r["stores"]:
            if not st.get("dat", True):
                continue
            pre = "P:%s:" % st["fn"]
            w.update(a for a in st["atoms"] if a.startswith(pre))
    calls = [(fl, r["file"]) for r in results for fl in r["flows"] if fl[2] == "a"]
    for _ in range(6):
        n = len(w)
        for fl, f in calls:
            if fl[0] in w and fl[3] <= INTERIOR_W:          # the pointer itself or an offset into it, not `&obj->member`
                pre = "P:%s:" % fl[4]
                w.update(a for a in fl[1] if a.startswith(pre))
        if len(w) == n:
            break
    return w


def call_rows(results, tainted):
    """G-call rows: a call that passes big-endian memory (a sink or a seed within HIGH_HOPS) to a parameter the callee writes
    host numbers through."""
    writers = writer_params(results)
    t = tainted["sink"]
    out = []
    for r in results:
        for dst, srcs, kind, w, fn, line, root in r["flows"]:
            if kind != "a" or dst not in writers:
                continue
            hit = [(t["sd"][a], a) for a in srcs if a in t["sd"] and t["sd"][a] <= TOTAL_HOPS]
            if not hit:
                continue
            d, a = min(hit)
            callee, _, idx = dst[2:].rpartition(":")
            ch = chain(t, a)
            out.append({"check": "G-call", "fn": fn, "file": r["file"], "line": line, "atoms": (a,), "ty": "%s(arg %s)" % (callee.split(":")[-1], idx),
                        "root": root or "?", "text": "%s(.., arg %s ..)" % (callee.split(":")[-1], idx), "src": None, "bel": (),
                        "rank": "HIGH" if d <= HIGH_HOPS else "MED", "ev": "sink", "chain": ch, "origin": t["starts"].get(ch[-1]), "hops": d})
    return out


def load_triage(path):
    p = Path(path)
    if not p.exists():
        return []
    out = json.loads(p.read_text())
    for r in out:
        if not r.get("why") or r.get("rank") not in ("HIGH", "MED", "LOW") or not r.get("file"):
            raise SystemExit("gxstore_triage: every entry needs file, `why` and the `rank` (HIGH/MED/LOW) it was written for "
                             "(a row that comes back at a higher rank is a regression the entry must not hide): %r" % (r,))
    return out


def as_list(x):
    return x if isinstance(x, list) else [x]


def main():
    valued = {"--only", "--scope", "--jobs", "--json", "--md", "--rev", "--triage", "--port"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    files = explicit or C.source_files([], data=True)
    if opt("--scope") and not explicit:
        files = [f for f in files if opt("--scope") in f]
    results = list(scan(files, per_file, label="files", cache=True))
    errors = sum(r["errors"] for r in results)
    sites = sum(r["sites"] for r in results)
    tainted = solve(results)
    rows = {}
    for r in results:
        for s in r["stores"]:
            c = classify(s, tainted)
            if c is None:
                continue
            rank, ev, ch, origin, hops = c
            key = "%s|%s|%s|%s via %s" % (s["check"], s["file"], s["fn"], s["ty"], s["root"])
            row = dict(s, rank=rank, ev=ev, chain=ch, origin=origin, hops=hops, key=key, count=1)
            old = rows.get(key)
            if old is None:
                rows[key] = row
            else:
                old["count"] += 1
                if RANK[rank] < RANK[old["rank"]]:
                    row["count"] = old["count"]
                    rows[key] = row
    for c in call_rows(results, tainted):
        key = "%s|%s|%s|%s via %s" % (c["check"], c["file"], c["fn"], c["ty"], c["root"])
        old = rows.get(key)
        if old is None:
            rows[key] = dict(c, key=key, count=1)
        else:
            old["count"] += 1
            if RANK[c["rank"]] < RANK[old["rank"]]:
                rows[key] = dict(c, key=key, count=old["count"])
    rows = list(rows.values())
    only = opt("--only")
    if only and not explicit:
        rows = [r for r in rows if only in r["file"] or only in r["fn"] or only in r["root"]]
    triage = [] if "--no-triage" in sys.argv else load_triage(opt("--triage", HERE / "gxstore_triage.json"))
    for r in rows:
        r["msg"] = "%s of %s through `%s` into memory the GX path reads big-endian (%s: %s)" % (
            r["check"], r["ty"], r["root"], {"sink": "reaches a GPU address or a seed", "be": "read big-endian elsewhere"}[r["ev"]],
            " <- ".join(r["chain"]))
        r["rank0"] = r["rank"]
        for t in triage:
            if fnmatch.fnmatchcase(r["file"], t["file"]) \
                    and any(fnmatch.fnmatchcase(r["fn"], f) for f in as_list(t.get("fn", "*"))) \
                    and any(fnmatch.fnmatchcase(r["root"], f) for f in as_list(t.get("root", "*"))) \
                    and any(fnmatch.fnmatchcase(r["check"], f) for f in as_list(t.get("check", "*"))) \
                    and r["rank"] == t["rank"]:
                r["rank"] = "triaged"
                r["msg"] += " | triaged: " + t["why"]
                break
        r["sev"] = SEV[r["rank"]]
    rows.sort(key=lambda r: (RANK[r["rank"]], r["file"], r["line"]))
    counts = collections.Counter(r["rank"] for r in rows)
    shown = tuple(RANK) if "--all" in sys.argv else ("HIGH", "MED")
    for r in rows:
        if r["rank"] in shown:
            print("%-8s %-7s %s:%d %s: %s `%s` %s%s" % (r["rank"], r["check"], r["file"], r["line"], r["fn"], r["ty"], r["root"],
                                                      r["text"][:70], " (x%d)" % r["count"] if r["count"] > 1 else ""))
            if "--chain" in sys.argv:
                print("           evidence %s %s: %s" % (r["ev"], r["origin"], " <- ".join(r["chain"])))
    print(", ".join("%s %d" % (k, counts.get(k, 0)) for k in RANK))
    print("files %d, libclang error diagnostics %d, stores into addressable memory %d" % (len(files), errors, sites))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps({"counts": dict(counts), "errors": errors, "findings": rows},
                                                  indent=1, default=list) + "\n")
    if opt("--md"):
        md = ["# gxstore_audit (tools/portable/gxstore_audit.py)", ""]
        md += ["- %s: %d" % (k, counts.get(k, 0)) for k in RANK]
        for rk in ("HIGH", "MED", "LOW", "triaged"):
            md += ["", "## " + rk, "", "| file:line | function | check | store | evidence |", "|---|---|---|---|---|"]
            md += ["| %s:%d | %s | %s | %s via `%s` | %s: %s |" % (r["file"], r["line"], r["fn"], r["check"], r["ty"], r["root"],
                                                                   r["ev"], " <- ".join(r["chain"]).replace("|", "\\|"))
                   for r in rows if r["rank"] == rk]
        Path(opt("--md")).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    main()
