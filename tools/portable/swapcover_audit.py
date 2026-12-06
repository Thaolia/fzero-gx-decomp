#!/usr/bin/env python3
"""Coverage of the host byte-order conversions of big-endian disc images (the M-139 class, r370).

M-139: `FZGX_FMI_SWAP` (include/rel/main_rel/fmi_swap.h) converted the 14 joint positions at 0x208 of the 0x320-byte `.fmi`
image and nothing else, and its comment said that nothing in 3..0x207 is read. fn_1_983CC (burner.c) reads the engine-flame
descriptors there (an s8 count at +3, then `0x40 + 0x38 * i`: an s8 type and 13 floats): size, direction and colours were
noise on the little-endian host. byteorder_audit.py D-file follows a loaded buffer to the reads it can see in the host C;
nothing compared WHAT a conversion converts with what the retail code reads of the same bytes. This audit does.

A *zone* is a loaded big-endian region (`ZONES` below: its size, the converter, where the retail code reads it). For each:

  converted set  the set of (offset, width) units the host conversion swaps. It is MEASURED, not declared: the converter is
                 compiled for the host (gcc, the repository's include path, the audited tree) and run on buffers whose bytes are
                 distinct in a 16-byte window; every byte that moved gives the byte it came from, hence the unit (a 32-bit swap
                 moves b[u..u+3] to b[u+3..u]). The runs differ in every byte (so a count byte read by the converter takes all
                 values) and the union is the converted set. A converter that is changed is re-measured: nothing here lists what
                 it covers, so the pre-fix text of M-139 (`--rev ccc9f1f2~1`) reports its own gap.
  retail reads   the loads of the retail asm (build/GFZE01/**/asm, the USA build, always the live tree) from the zone: a forward
                 data-flow over the CFG of each function (registers hold `zone + offset` and, for a pointer that a loop advances,
                 a stride: the join of offsets o and o+s is `o, stride s`), followed into the callees that receive the pointer
                 (`bl`, r3..r10). Seeds: the functions whose C declares a parameter of a zone struct (`Car *car` -> r3), the
                 entries of ZONES[..]["asm"] (fn, register), the return value of a function (`ret`), the functions that name a zone symbol (`syms`: `lis/addi sym@ha/@l`,
                 `sym@sda21`). Reads: lbz/lhz/lha/lwz/lfs/
                 lfd/psq_l with a displacement from a tracked register (`lwzx` with a tracked base is an indexed read).
  host reads     libclang over every file (the aarch64 host parse, the scan cache of `_clang.py`): the members of the zone structs
                 (`Car`, `StaticDispRecord`: offsets inside the zone), the members of the *views* a function lays over the zone
                 (burner.c's `Fn1983CCEntry`: base and stride declared), `*(T *)(zone_pointer + K)` raw reads, and the calls of
                 `fzgx_be*_load` (FZGX_BE*_LOAD / _FIELD on the host) over a member of a zone struct.

Checks (HIGH = proved, MED = likely, LOW = coincidence, as the other audits of this directory):
  S-uncovered  a read of width >= 2 (retail asm, a view, a raw offset; a typed member: MED, the game may write it first) at an
               offset no converted unit covers. A strided read (`0x40 + 0x38 * i`) is compared as a pattern, never expanded to
               the end of the zone: the converter must hold the elements 0 and 1 (neither: HIGH; only the first: MED). A
               converter that stops after N >= 2 elements (a count clamp) is not seen. Reads of a function whose host C also reads the zone through
               FZGX_BE*_LOAD are MED (the offset may be read through the macro: look at the C).
  S-width      a read overlapping a converted unit with another offset or width (a 32-bit swap read as a halfword or a byte, a
               double over two swapped words): the bytes are in reverse order for that read. A 64-bit unit (fzgx_save_x64) read as its two
               words is correct. HIGH for the asm and the views, MED when the host C of the function also uses FZGX_BE*_LOAD.
  S-double     a member of a zone struct that a converter swaps and a host function also reads through FZGX_BE*_LOAD: converted
               twice, the value is back to the console order.
  S-harness    a zone's converter did not compile or moved no byte: nothing of that zone was checked (HIGH, never silent).
  S-asym       two converters of one record layout (`sameas`: the card's garage slots and the demo's garage record) that convert
               different units: one of them is incomplete (MED).
  S-conv       a function that converts big-endian data in place (`x = bswap(x)` / `x = FZGX_BE*_LOAD(&x)` on an element, a member
               or a dereference; a BE load of `p` and a `memcpy(p, ...)`) and that is neither in a ZONES converter file nor in
               INVENTORY_ONLY nor in swapcover_triage.json: a conversion nobody compares with its readers (MED). Functions that
               only read through a swap or only write through a BE store are not converters (listed by `--inventory --all`).
               `--inventory` prints every mechanism of the tree (zones, converters, reader-only macros) and what checks it.

Ranks: HIGH/MED/LOW; `triaged` = a row of tools/portable/swapcover_triage.json ([{check, file?, fn?, zone?, match?, rank, why}],
`why` and the `rank` it was written for are mandatory: a row that comes back higher stays visible; `match` a substring of the key);
`INFO` (--all) reserved. Keys have no line numbers: `check|zone|file|fn|detail`.

  python3 tools/portable/swapcover_audit.py [FILE.c ...] [--only SUBSTR] [--all] [--inventory] [--rev REV] [--jobs N]
        [--json OUT] [--md OUT] [--triage F | --no-triage] [--no-scan-cache] [--no-asm]

--rev REV audits the tree of a git revision (`git archive` into a scratch directory, `build/GFZE01/include` linked from the live
tree); the retail asm is always the live one (SWAPCOVER_LIVE). `--rev ccc9f1f2~1` reports the descriptor range of the .fmi image
(0x44..0x200, stride 0x38) read by fn_1_983CC and by burner.c's Fn1983CCEntry view as S-uncovered HIGH (M-139 pre-fix).
Zones: fmi (fmi_swap.h), garage (title_garage.h), rank/option/ghost/garage_save (save_image.h: the progress table lbl_1_bss_7F0C0,
the option save lbl_1_bss_718E0 without its scrambled block, a ghost, the card's garage slots), snapshot (title_snapshot.h: the
converted set only, its readers are the whole race). Everything else the tree converts or reads big-endian is listed by
`--inventory` with the audit that covers it (INVENTORY_ONLY, READER_MACROS).
Not handled: reads through a pointer loaded from memory or a global (`Car *` held in `lbl_1_bss_6D83C[i]`: the host C scan sees
those typed, the asm does not), conversions that are not byte permutations or that depend on the data (rob.c's bit-field unpack,
game_b.c's motion-file walk), data converted by a reader macro only (motasglist, GCMF models, adx: byteorder_audit D-*), a zone
struct whose fields before the zone end hold pointers (reported as S-layout), a count-clamped converter of N >= 2 elements,
callees that only copy bytes (COPY_CALLEES).
"""
import collections
import fnmatch
import json
import math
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
    if not rev or os.environ.get("SWAPCOVER_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="swapcover_rev_")).resolve()
    subprocess.run("git archive %s include src config | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=live)
    (tmp / "build/GFZE01").mkdir(parents=True)
    (tmp / "build/GFZE01/include").symlink_to(live / "build/GFZE01/include")
    args = []
    for i, a in enumerate(sys.argv[1:], 1):
        if a == "--rev" or sys.argv[i - 1] == "--rev":
            continue
        if sys.argv[i - 1] in ("--json", "--md", "--triage"):
            a = str((live / a).resolve())
        args.append(a)
    env = dict(os.environ, SWAPCOVER_REV_CHILD="1", SWAPCOVER_LIVE=str(live), FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args:
        args += ["--triage", str(HERE / "swapcover_triage.json")]
    r = subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env)
    sys.exit(r.returncode)


if __name__ == "__main__":
    _rev_reexec()

import ctypes  # noqa: E402

import _clang as C  # noqa: E402
import portflags  # noqa: E402
from _clang import K, ci, scan, source_files, strip, rel  # noqa: E402

TK = ci.TypeKind
ROOT = C.ROOT
LIVE = Path(os.environ.get("SWAPCOVER_LIVE") or ROOT)
ASM_ROOT = LIVE / "build/GFZE01"
RANKORDER = {"HIGH": 0, "MED": 1, "LOW": 2, "triaged": 3, "INFO": 4}
SEV = {"HIGH": "high", "MED": "med", "LOW": "low", "triaged": "info", "INFO": "info"}
sys.setrecursionlimit(20000)

lib = ci.conf.lib
lib.clang_Cursor_Evaluate.argtypes = [ci.Cursor]
lib.clang_Cursor_Evaluate.restype = ctypes.c_void_p
lib.clang_EvalResult_getKind.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsLongLong.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsLongLong.restype = ctypes.c_longlong
lib.clang_EvalResult_dispose.argtypes = [ctypes.c_void_p]

# ------------------------------------------------------------------------------------------------------ zones
# Everything a person must say about a zone is the part no tool can see: what the region is, where the retail code gets its
# pointer from (`asm`, `ret`), which struct types lie over it (`structs`: name -> offset of the zone inside the struct) and the
# views a function lays over it (`views`: struct, offset of element 0 of the view in the zone, stride of the view). What a
# converter converts is measured (`harness`), never listed: `manual` is for a conversion that is not a byte permutation.
ZONES = {
    "fmi": {
        "what": "the 0x320-byte machine image of a `<name>.fmi` file (Car[0..0x320), StaticDispRecord.text)",
        "size": 0x320, "runs": 256,
        "harness": {"include": "rel/main_rel/fmi_swap.h", "call": "FZGX_FMI_SWAP(buf);",
                    "owner": "include/rel/main_rel/fmi_swap.h"},
        "structs": {"Car": 0, "StaticDispRecord": 0x20},
        "views": [{"struct": "Fn1983CCEntry", "base": 0, "stride": 0x38}],
        "asm": [{"fn": "fn_1_983CC", "reg": 4, "off": 0,
                 "why": "four call sites: car.c:3621 passes the Car itself (image at 0, loaded by fn_1_80294), car.c:3619 and "
                        "ghost.c:4342 StaticDispRecord[2].text (CarPart[2] + 0x20, loaded by fn_1_14D728; both records have "
                        "the same host size, checked); ghost.c:4338 passes an entry of GHOST_BSS.unk_1794: NOT verified to "
                        "be an image pointer"}],
    },
    "garage": {
        "what": "a 0x81C0-byte garage record of fn_1_36AD0 (the demo's `.rep` stream fills it byte by byte)",
        "size": 0x81C0, "runs": 8,
        "harness": {"include": "rel/title/title_garage.h", "call": "TITLE_GARAGE_CONVERT(buf);",
                    "owner": "include/rel/title/title_garage.h"},
        "ret": [{"fn": "fn_1_36AD0", "off": 0}],
        "elem": True,       # fn_1_36AD0() + index * 0x81C0: an unknown-index read is relative to the record
    },
    "rank": {
        "what": "the 0x5360-byte progress table lbl_1_bss_7F0C0 (records, times, masks; save_image.h fzgx_save_x_rank)",
        "size": 0x5360,
        "harness": {"include": "rel/main_rel/save_image.h", "call": "fzgx_save_x_rank(buf, 0);",
                    "owner": "include/rel/main_rel/save_image.h"},
        "syms": ["lbl_1_bss_7F0C0"], "runs": 8,
    },
    "option": {
        "what": "the 0x59E0-byte option save lbl_1_bss_718E0 (controller set-up, serials, names; the progress block is `rank`)",
        "size": 0x59E0,
        "harness": {"include": "rel/main_rel/save_image.h", "call": "fzgx_save_xlate_payload(1, buf, 0x59E0, 0);",
                    "owner": "include/rel/main_rel/save_image.h"},
        "skip": [(0x1C0, 0x5360)],      # the scrambled progress block: not a byte permutation (zone `rank` is its content)
        "structs": {"SaveOptionImage": 0},
        "syms": ["lbl_1_bss_718E0"],
    },
    "ghost": {
        "what": "a ghost payload (0x3EA8 bytes: GhostHeader and 1000 records of 0x10; save_image.h fzgx_save_x_ghost)",
        "size": 0x3EA8,
        "harness": {"include": "rel/main_rel/save_image.h", "call": "fzgx_save_xlate_payload(2, buf, 0x3EA8, 0);",
                    "owner": "include/rel/main_rel/save_image.h"},
        "structs": {"SaveGhost": 0},
    },
    "garage_save": {
        "what": "the four garage slots of the card file (kind 3, 0x20700 bytes): the same slot layout as `garage`",
        "size": 0x20700, "runs": 6,
        "harness": {"include": "rel/main_rel/save_image.h", "call": "fzgx_save_xlate_payload(3, buf, 0x20700, 0);",
                    "owner": "include/rel/main_rel/save_image.h"},
        "sameas": {"zone": "garage", "stride": 0x81C0, "count": 4, "limit": 0x81C0},
        "reads": "compared with the `garage` zone (S-asym): both converters describe one record layout",
    },
    "snapshot": {
        "what": "the attract-demo machine snapshot (stage `.fzc`, 0xC30 bytes of CarBody/CarProgress/TrackQuery/ColiMotionStack)",
        "size": 0xC30, "runs": 8,
        "harness": {"include": "rel/title/title_snapshot.h", "call": "TITLE_SNAPSHOT_CONVERT(buf);",
                    "owner": "include/rel/title/title_snapshot.h"},
        "reads": "not compared: the file is copied into host records (title_*_load) whose members are read by the whole race "
                 "(a ppc32 layout of CarBody/CarProgress would be needed); the header lists what it leaves unconverted",
    },
}
HARNESS_RUNS = 96      # per zone: ZONES[..]['runs'] (a converter that reads a count byte needs the byte to take many values)

# Mechanisms that convert or read big-endian data and that this audit does not compare, with the audit that does.
INVENTORY_ONLY = [
    ("src/rel/main_rel/rob.c", "rob_track_to_host", "converter", ".ltt track words (bit-field unpack, not a permutation)",
     "every word of the file is converted or read with FZGX_BE32_LOAD; zone = whole file"),
    ("src/dol/ahx/ahx_synthobj.c", "ahx_table_to_host", "converter", "AHX window/transform tables (f32 arrays)",
     "converts the whole table it is given"),
    ("src/dol/sasnd/sasnd_core.c", "fzgx_pcm16_swap", "converter", "PCM16 sample data (read by the DSP/mixer only)",
     "audio samples; no reader of the retail game code"),
    ("src/rel/main_rel/stcoli.c", "coli_put32", "converter", "course collision file (COLI_COURSEnn): ColiDisc* records",
     "structured converter of the whole file (coli_course.h lists the blobs it leaves big-endian: byteorder_audit D-file)"),
    ("src/dol/av/avdisp_tail.c", "fn_80078F0C_host_matrices", "converter",
     "GCMF model: the 0x30-byte skinning matrices after the texture records (count byte at 0x1E)",
     "the one part of the model the game reads as host floats; everything else stays big-endian behind FZGX_BE*_LOAD (D-model)"),
    ("src/dol/av/avdisp_tail.c", "fn_80078DA8", "converter", "GCMF model table: entry words relocated in place (retail does the same)",
     "retail adds the base to both words of each entry in place; the host reads them big-endian first, stores host values"),
    ("src/rel/main_rel/bitmap.c", "fn_1_47AD4", "converter", "texture bank: the 16-byte headers (flags, offset, width, height, unk_C)",
     "all five members of BitmapImageInfo are converted (16 of 16 bytes); readers go through dst->info"),
    ("include/rel/title/title_garage.h", "title_garage_word", "converter", "garage record (zone `garage`)", "see zone"),
    ("include/rel/title/title_snapshot.h", "title_snap_swap", "converter", "attract-demo snapshot (zone `snapshot`)", "see zone"),
]
READER_MACROS = [
    ("FZGX_BE16_LOAD/FZGX_BE32_LOAD/FZGX_BE16S_LOAD/FZGX_BE_F32_LOAD", "include/fzgx_endian.h", "reads in place"),
    ("FZGX_BE16_FIELD/FZGX_BE32_FIELD/FZGX_BE16S_FIELD", "include/fzgx_endian.h", "member read in place"),
    ("FZGX_BE32_STORE/FZGX_BE16_STORE/FZGX_BE_F32_STORE/FZGX_BE32_XOR", "include/fzgx_endian.h", "writes in place"),
    ("FZGX_BE_VEC3_LOAD/STORE, FZGX_BE_WORD3_COPY/ASSIGN", "include/fzgx_endian.h", "three words in place"),
    ("GCMF_RADIUS, gcmf_be.h", "include/gcmf_be.h", "GCMF model header fields (byteorder_audit D-model)"),
    ("OBJPUT_* (objput_gcmf.h)", "include/rel/main_rel/objput_gcmf.h", "GCMF model fields (D-model)"),
    ("ADX_BE16S_LOAD", "include/adx/adx_be.h", "ADX stream"),
    ("SKL_BONE_COUNT", "include/rel/main_rel/skl_bones.h", "skeleton file bone count"),
    ("FZGX_BE32_WORD, FZGX_S16_PAIR, FZGX_U8_QUAD/PAIRS/PAIR", "include/fzgx_endian.h",
     "initialisers of retail data bytes: not a loaded buffer (byteorder_audit B-*, blobword_audit)"),
    ("WAV_SWAP16/32, WAV_LE16/32 (adx_bwav.c)", "src/dol/adx/adx_bwav.c", "little-endian disc data read on a big-endian target"),
    ("sfh_swap_word (fn_12_30930.c)", "src/rel/movie_module/fn_12_30930.c", "Sofdec stream header word"),
]

# callees that only copy bytes (memcpy and its wrappers): a copy keeps the byte order, it is not a read of the values
COPY_CALLEES = {"memcpy", "memmove", "fn_800794F0", "fn_80008BA8"}
BE_LOADS = {"fzgx_be32_load", "fzgx_be16_load", "fzgx_be_f32_load"}
BE_STORES = {"fzgx_be32_store", "fzgx_be16_store", "fzgx_be_f32_store"}


def zone_structs():
    out = {}
    for z, d in ZONES.items():
        for s, off in d.get("structs", {}).items():
            out.setdefault(s, []).append((z, off))
    return out


def zone_views():
    out = {}
    for z, d in ZONES.items():
        for v in d.get("views", []):
            out.setdefault(v["struct"], []).append((z, v))
    return out


STRUCTS = zone_structs()
VIEWS = zone_views()
WATCHED = set(STRUCTS) | set(VIEWS)

# ---------------------------------------------------------------------------------------------- libclang pass
INTS = {TK.CHAR_U, TK.UCHAR, TK.USHORT, TK.UINT, TK.CHAR_S, TK.SCHAR, TK.SHORT, TK.INT, TK.BOOL, TK.ENUM}
LONGS = {TK.ULONG, TK.LONG, TK.ULONGLONG, TK.LONGLONG}
FLOATS = {TK.FLOAT, TK.DOUBLE}


def kids(c):
    return [k for k in c.get_children() if k.kind not in (K.TYPE_REF, K.UNEXPOSED_ATTR)]


def const_of(c):
    try:
        r = lib.clang_Cursor_Evaluate(c)
    except Exception:   # noqa: BLE001
        return None
    if not r:
        return None
    try:
        if lib.clang_EvalResult_getKind(r) == 1:
            return int(lib.clang_EvalResult_getAsLongLong(r))
    finally:
        lib.clang_EvalResult_dispose(r)
    return None


def flatten(t, base=0, out=None, limit=4096):
    """Scalar leaves of a type: [(offset, width, kind)] with kind i (integer), f (float), p (pointer or 64-bit)."""
    if out is None:
        out = []
    c = t.get_canonical()
    k = c.kind
    if len(out) > limit:
        return out
    if k in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
        et = c.get_array_element_type()
        n = max(c.get_array_size(), 0)
        es = et.get_size()
        ec = et.get_canonical()
        if ec.kind in (TK.CHAR_U, TK.UCHAR, TK.CHAR_S, TK.SCHAR):
            return out
        for i in range(n):
            flatten(et, base + i * es, out, limit)
        return out
    if k == TK.RECORD:
        for f in c.get_fields():
            flatten(f.type, base + f.get_field_offsetof() // 8, out, limit)
        return out
    if k in INTS:
        out.append((base, c.get_size(), "i"))
    elif k in FLOATS:
        out.append((base, c.get_size(), "f"))
    elif k in LONGS or k == TK.POINTER:
        out.append((base, c.get_size(), "p"))
    return out


def sname(t):
    """Struct name of a (pointer to) record type as spelled (typedef name when the record is anonymous)."""
    t = t.get_canonical() if False else t
    while t.kind in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
        t = t.get_pointee() if t.kind == TK.POINTER else t.get_array_element_type()
    s = t.spelling.replace("const ", "").replace("volatile ", "").replace("struct ", "").strip()
    if re.fullmatch(r"\w+", s):
        return s
    d = t.get_canonical().get_declaration()
    return d.spelling if d is not None else ""


def text(c, limit=90):
    s = re.sub(r"\s+", " ", " ".join(t.spelling for t in c.get_tokens()))
    s = s.split(" # ")[0]
    return s if len(s) <= limit else s[:limit - 3] + "..."


def norm_lv(t):
    """a lvalue/address spelling without spaces, `&`, `(u8 *)`-like casts and parentheses: `&(lip->track[i])` -> `lip->track[i]`"""
    t = re.sub(r"\((?:const )?(?:struct )?\w+ ?\*+\)", "", t.replace(" ", ""))
    return t.replace("&", "").replace("(", "").replace(")", "")


def param_regs(fn):
    """[(register index, struct name)] of the pointer parameters of a function (PowerPC EABI: r3.. in order)."""
    out, g = [], 0
    for a in fn.get_arguments():
        c = a.type.get_canonical()
        k = c.kind
        if k == TK.POINTER or k in INTS or k in (TK.ENUM,):
            if k == TK.POINTER:
                out.append((3 + g, sname(a.type)))
            g += 1
        elif k in (TK.LONGLONG, TK.ULONGLONG):
            if g % 2:
                g += 1
            g += 2
        elif k in (TK.LONG, TK.ULONG):
            g += 1
        elif k in FLOATS:
            pass
        else:
            g += 1
        if g > 8:
            break
    return out


def addr_root(e):
    """(root cursor, constant byte offset) of a pointer expression `root + K ...` (casts and parentheses skipped), or None."""
    off = 0
    n = e
    for _ in range(12):
        n = strip(n)
        if n is None:
            return None
        if n.kind == K.CSTYLE_CAST_EXPR:
            ks = kids(n)
            n = ks[-1] if ks else None
            continue
        if n.kind == K.BINARY_OPERATOR:
            ks = kids(n)
            toks = [t.spelling for t in n.get_tokens()]
            if len(ks) == 2 and ("+" in toks or "-" in toks):
                a, b = ks
                kb = const_of(b)
                ka = const_of(a)
                sign = -1 if (len(toks) > 0 and "-" in toks and "+" not in toks) else 1
                if kb is not None and ka is None:
                    sz = 1
                    pt = strip(a).type.get_canonical()
                    if pt.kind == TK.POINTER:
                        sz = max(pt.get_pointee().get_size(), 1)
                    off += sign * kb * sz
                    n = a
                    continue
                if ka is not None and kb is None and sign == 1:
                    pt = strip(b).type.get_canonical()
                    sz = max(pt.get_pointee().get_size(), 1) if pt.kind == TK.POINTER else 1
                    off += ka * sz
                    n = b
                    continue
            return n, off
        return n, off
    return None


def zone_ref_of(root):
    """(zone struct name, field name or None, field offset) the pointer expression `root` points into, or None."""
    r = strip(root)
    while r is not None and r.kind == K.CSTYLE_CAST_EXPR:
        ks = kids(r)
        r = strip(ks[-1]) if ks else None
    if r is None:
        return None
    if r.kind == K.UNARY_OPERATOR and next((t.spelling for t in r.get_tokens()), "") == "&":
        ks = kids(r)
        r = strip(ks[0]) if ks else None
        if r is None:
            return None
    if r.kind == K.MEMBER_REF_EXPR:
        d = r.referenced
        ps = sname(d.semantic_parent.type) if d is not None and d.semantic_parent is not None else ""
        if ps in WATCHED:
            return ps, r.spelling, d.get_field_offsetof() // 8
        return None
    if r.kind == K.ARRAY_SUBSCRIPT_EXPR:
        return None
    t = r.type.get_canonical()
    if t.kind == TK.POINTER and sname(r.type) in WATCHED:
        return sname(r.type), None, 0
    return None


def per_file(tu, path):
    rows = {"members": [], "raw": [], "becalls": [], "conv": [], "fnparams": {}, "bad": [], "errors": 0}
    rows["errors"] = sum(1 for d in tu.diagnostics if d.severity >= 3)
    seen = set()

    def where_of(c):
        f = c.location.file
        return rel(f.name) if f is not None else None

    def visit(c, fn, ctx):
        k = c.kind
        if k == K.FUNCTION_DECL and c.is_definition():
            w = where_of(c)
            if w is None:
                return
            if (w, c.spelling, c.location.line) in seen:
                return
            seen.add((w, c.spelling, c.location.line))
            rows["fnparams"][(w, c.spelling)] = param_regs(c)
            summ = {"bswap": 0, "be_load": 0, "be_store": 0, "inplace": 0, "line": c.location.line,
                    "loads": set(), "stores": set()}
            for ch in c.get_children():
                visit(ch, (w, c.spelling, summ), {"lhs": False, "be": False, "addr": False})
            # `v = BE_LOAD(p); memcpy(p, &v, n)` (title_garage.h): the destination of the copy is the address that was loaded
            summ["inplace"] += len(summ["loads"] & summ["stores"])
            summ.pop("loads"), summ.pop("stores")
            if summ["bswap"] or summ["be_store"] or summ["inplace"]:
                rows["conv"].append({"file": w, "fn": c.spelling, **summ})
            return
        if fn is None:
            return      # file-scope declarations hold no code (initialisers of data units are large and uninteresting)
        w, name, summ = fn
        nctx = ctx
        if k == K.CALL_EXPR:
            cs = c.spelling
            if cs.startswith("__builtin_bswap"):
                summ["bswap"] += 1
            elif cs in BE_STORES:
                summ["be_store"] += 1
            elif cs in ("memcpy", "__builtin_memcpy"):
                ks = kids(c)
                if len(ks) > 1:
                    summ["stores"].add(norm_lv(text(ks[1], 80)))
            elif cs in BE_LOADS:
                summ["be_load"] += 1
                ks = kids(c)
                arg = ks[1] if len(ks) > 1 else None
                if arg is not None:
                    summ["loads"].add(norm_lv(text(arg, 80)))
                    rows["becalls"].append({"file": w, "fn": name, "line": c.location.line, "callee": cs,
                                            "ref": ref_of_arg(arg), "text": text(arg)})
                nctx = dict(ctx, be=True)
        elif k == K.BINARY_OPERATOR:
            try:
                is_assign = c.binary_operator.name == "Assign"
            except Exception:   # noqa: BLE001
                is_assign = False
            ks = kids(c)
            if is_assign and len(ks) == 2:
                lhs = norm_lv(text(ks[0], 80))
                if re.search(r"\[|->|\.|\*", lhs):
                    # `x = f(&x)` / `x = bswap(x)` on an element, a member or a dereference (a local variable is no buffer)
                    for n in ks[1].walk_preorder():
                        if n.kind == K.CALL_EXPR and (n.spelling in BE_LOADS or n.spelling.startswith("__builtin_bswap")):
                            a = kids(n)
                            if len(a) > 1 and norm_lv(text(a[1], 80)) == lhs:
                                summ["inplace"] += 1
                                break
                visit(ks[0], fn, dict(ctx, lhs=True))
                visit(ks[1], fn, dict(ctx, lhs=False))
                return
        elif k == K.MEMBER_REF_EXPR:
            d = c.referenced
            ps = sname(d.semantic_parent.type) if d is not None and d.semantic_parent is not None else ""
            if ps in WATCHED and d.kind == K.FIELD_DECL:
                lv = flatten(d.type)
                rows["members"].append({"file": w, "fn": name, "line": c.location.line, "struct": ps, "field": c.spelling,
                                        "off": d.get_field_offsetof() // 8, "size": d.type.get_size(), "leaves": lv,
                                        "write": ctx["lhs"], "be": ctx["be"], "addr": ctx["addr"]})
                if any(sz == 8 or kd == "p" for (_o, sz, kd) in lv):
                    rows["bad"].append({"file": w, "struct": ps, "field": c.spelling})
        elif k == K.UNARY_OPERATOR:
            ks = kids(c)
            if ks:
                ct = strip(ks[0]).type.get_canonical()
                rt = c.type.get_canonical()
                is_deref = ct.kind == TK.POINTER and ct.get_pointee().get_canonical() == rt
                is_addr = rt.kind == TK.POINTER and rt.get_pointee().get_canonical() == ct and not is_deref
                if is_deref and any(sname(n.type) in WATCHED for n in ks[0].walk_preorder()
                                    if n.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR)):
                    ar = addr_root(ks[0])
                    if ar is not None:
                        z = zone_ref_of(ar[0])
                        if z is not None:
                            rows["raw"].append({"file": w, "fn": name, "line": c.location.line, "struct": z[0], "field": z[1],
                                                "foff": z[2], "off": ar[1], "leaves": flatten(c.type), "write": ctx["lhs"],
                                                "be": ctx["be"], "text": text(c)})
                elif is_addr:
                    nctx = dict(ctx, addr=True)
        elif k == K.ARRAY_SUBSCRIPT_EXPR:
            ks = kids(c)
            if len(ks) == 2:
                z = zone_ref_of(ks[0]) if sname(ks[0].type) in WATCHED else None
                kc = const_of(ks[1]) if z is not None else None
                z = z if kc is not None else None
                if z is not None and sname(ks[0].type) in WATCHED and strip(ks[0]).type.get_canonical().kind == TK.POINTER:
                    lv = flatten(c.type)
                    es = c.type.get_size()
                    if es and z[1] is None or z[1] is not None:
                        rows["raw"].append({"file": w, "fn": name, "line": c.location.line, "struct": z[0], "field": z[1],
                                            "foff": z[2], "off": kc * max(es, 1), "leaves": lv, "write": ctx["lhs"],
                                            "be": ctx["be"], "text": text(c)})
                visit(ks[0], fn, ctx)
                visit(ks[1], fn, dict(ctx, lhs=False))
                return
        for ch in c.get_children():
            visit(ch, fn, nctx)

    def ref_of_arg(arg):
        """(struct, field) of the zone member a BE load reads (`&x->field...`), or None."""
        for n in arg.walk_preorder():
            if n.kind == K.MEMBER_REF_EXPR:
                d = n.referenced
                ps = sname(d.semantic_parent.type) if d is not None and d.semantic_parent is not None else ""
                if ps in WATCHED:
                    return (ps, n.spelling, d.get_field_offsetof() // 8, d.type.get_size(), flatten(d.type))
        return None

    for c in tu.cursor.get_children():
        visit(c, None, {"lhs": False, "be": False, "addr": False})
    return rows


# ------------------------------------------------------------------------------------------------ harness
HARNESS_MAIN = r"""
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern void swapcover_run(unsigned char *buf);
int main(int argc, char **argv) {
    int size = atoi(argv[1]), runs = atoi(argv[2]);
    unsigned char *in = malloc(size), *buf = malloc(size);
    static const int strides[4] = {37, 53, 29, 91};
    for (int r = 0; r < runs; r++) {
        int st = strides[r % 4], base = r * 13 + (r / 4) * 7;
        for (int i = 0; i < size; i++) in[i] = (unsigned char)(i * st + base);
        memcpy(buf, in, size);
        swapcover_run(buf);
        fwrite(in, 1, size, stdout);
        fwrite(buf, 1, size, stdout);
    }
    return 0;
}
"""


def measure(zone, tmpdir):
    """The converted units of a zone, by running its converter: ({(offset, width)}, notes)."""
    h = ZONES[zone]["harness"]
    size = ZONES[zone]["size"]
    d = Path(tmpdir)
    inc = "".join('#include "%s"\n' % i for i in h.get("inc2", []) + [h["include"]])
    src = '#include "types.h"\n%svoid swapcover_run(unsigned char *buf) {\n    %s\n}\n' % (inc, h["call"])
    (d / "run.c").write_text(src)
    (d / "main.c").write_text(HARNESS_MAIN)
    # -O0 and no inlining tricks: the converter runs as written
    cmd = ["gcc", *portflags.gcc_flags("host"), "-O1", "-I", str(ROOT / "include"),
           "-I", str(ROOT / "build/GFZE01/include"), "-DBUILD_VERSION=0", "-DVERSION_GFZE01", "-DNDEBUG=1",
           "-o", str(d / "h"), str(d / "run.c"), str(d / "main.c")]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        return None, "compile failed: " + "; ".join(l for l in r.stderr.splitlines() if "error" in l)[:300]
    runs = ZONES[zone].get("runs", HARNESS_RUNS)
    out = subprocess.run([str(d / "h"), str(size), str(runs)], capture_output=True).stdout
    units = set()
    other = set()
    for r_ in range(runs):
        a = out[r_ * 2 * size:r_ * 2 * size + size]
        b = out[r_ * 2 * size + size:(r_ + 1) * 2 * size]
        if len(b) < size:
            return None, "harness crashed"
        pairs = {}
        skip = ZONES[zone].get("skip", [])
        for i in [i for i in range(size) if a[i] != b[i]]:
            if not any(lo <= i < lo + n for (lo, n) in skip):
                j = next((j for j in range(max(0, i - 7), min(size, i + 8)) if j != i and a[j] == b[i]), None)
                if j is None:
                    other.add(i)
                else:
                    lo, hi = min(i, j), max(i, j)
                    pairs[(lo, hi)] = 1
        widest = {}
        for (lo, hi) in pairs:
            c = lo + hi
            if c not in widest or hi - lo > widest[c][1] - widest[c][0]:
                widest[c] = (lo, hi)
        for (lo, hi) in widest.values():       # b[u+1..u+2] of a 32-bit swap is nested in b[u..u+3]: same centre
            units.add((lo, hi - lo + 1))
    notes = "changed bytes that are no swap: %d" % len(other) if other else ""
    return units, notes


def covering(units, o, w):
    """units overlapping [o, o + w)"""
    return [(a, b) for (a, b) in units if a < o + w and o < a + b]


# --------------------------------------------------------------------------------------------- asm reads
sys.path.insert(0, str(HERE))
import regread_audit as R  # noqa: E402

R.ASM_ROOT = ASM_ROOT       # --rev runs in a copy of the tree without build/: the retail asm is the live one

LOADS = {"lbz": 1, "lbzu": 1, "lhz": 2, "lhzu": 2, "lha": 2, "lhau": 2, "lwz": 4, "lwzu": 4, "lfs": 4, "lfsu": 4, "lfd": 8,
         "lfdu": 8, "psq_l": 4, "psq_lu": 4}
INDEXED = {"lbzx": 1, "lhzx": 2, "lhax": 2, "lwzx": 4, "lfsx": 4, "lfdx": 8, "lbzux": 1, "lhzux": 2, "lwzux": 4, "lfsux": 4,
           "lfdux": 8, "psq_lx": 4}
_asm_index = {}
_asm_cache = {}


_unit_files = {}


def unit_file(fn):
    """The C file of a retail function name, from config/GFZE01/units.json (a unit lists its symbols): independent of what was scanned."""
    if not _unit_files:
        for u in json.loads((ROOT / "config/GFZE01/units.json").read_text()):
            if u.get("asm") or u.get("data"):
                continue
            f = "src/" + (u.get("tu") or u["source"])
            for sym in u.get("symbols", []):
                _unit_files.setdefault(sym, f)
        _unit_files.setdefault("", "")
    return _unit_files.get(fn, "")


def asm_index():
    if _asm_index:
        return _asm_index
    for _mod, files in R.asm_files():
        for f in files:
            for line in open(f, errors="replace"):
                if line.startswith(".fn "):
                    _asm_index.setdefault(line.split()[1].rstrip(","), f)
    return _asm_index


def asm_func(name):
    f = asm_index().get(name)
    if f is None:
        return None
    if f not in _asm_cache:
        _asm_cache[f] = R.parse_asm(f)[0]
    ent = _asm_cache[f].get(name)
    if ent is None:
        return None
    ins, labels, jt, tables = ent
    return R.Func(name, ins, labels, jt, tables)


def zjoin(a, b):
    if a == b:
        return a
    if a is None or b is None or a[0] != "z" or b[0] != "z" or a[1] != b[1]:
        return None
    if a[3] < 0 or b[3] < 0:
        return ("z", a[1], min(a[2], b[2]), -1)
    g = math.gcd(math.gcd(a[3], b[3]), abs(a[2] - b[2]))
    return ("z", a[1], min(a[2], b[2]), g)


def parse_mem(ops):
    """(displacement text, base register) of a `d(rA)` operand, or None."""
    m = re.search(r"([^,\s][^,]*)\((r\d+)\)", ops)
    if not m:
        return None
    return m.group(1), int(m.group(2)[1:])


def run_function(fn, seeds, reads, calls, retseeds=None, symmap=None):
    """Forward data-flow of one retail function: `seeds` {register: zone value}. Appends reads and callee seeds."""
    f = asm_func(fn)
    if f is None:
        return False
    nb = len(f.blocks)
    if nb == 0:
        return True

    def transfer(i, vals, record):
        mn = f.mn[i]
        ops = f.ops[i]
        base = mn.rstrip(".")
        d, u, fl = f.dec[i]
        if fl.get("call"):
            if record is not None and base == "bl":
                callee = ops.split()[0] if ops else ""
                args = {r: vals[r] for r in range(3, 11) if vals[r] is not None and vals[r][0] == "z"}
                if args:
                    record["calls"].append((callee, args, f.addr[i]))
                if retseeds and callee in retseeds:
                    pass
            for r in R.CLOBBER_G:
                vals[r] = None
            for r in range(R.GIDX, R.GIDX + 14):
                vals[r] = None
            if retseeds and base == "bl":
                callee = ops.split()[0] if ops else ""
                if callee in retseeds:
                    vals[3] = retseeds[callee]
            return
        if base in LOADS or base in INDEXED:
            mem = parse_mem(ops)
            w = LOADS.get(base) or INDEXED.get(base)
            dst = [x for x in d if x < 32 or x >= 32]
            if base in LOADS and mem is not None:
                disp_t, rA = mem
                v = vals[rA] if rA < 32 else None
                disp = R.to_int(disp_t)
                if v is not None and v[0] == "z" and disp is not None and record is not None:
                    record["reads"].append((v[1], v[2] + disp, w, v[3], base, f.addr[i], fn))
                elif disp is None and record is not None and symmap:
                    so = R.sym_operand(disp_t)
                    if so and so[0] in symmap and (so[2] in ("sda21", "sda2") or (
                            so[2] == "l" and v is not None and v[0] == "hi" and v[1] == so[0])):
                        record["reads"].append((symmap[so[0]], so[1], w, 0, base, f.addr[i], fn))
                if base.endswith("u") and v is not None and v[0] == "z" and disp is not None:
                    upd = ("z", v[1], v[2] + disp, v[3])
                else:
                    upd = None
                for x in d:
                    vals[x] = None
                if upd is not None and rA < 32:
                    vals[rA] = upd
                return
            if base in INDEXED:
                regs = [int(m.group(2)) for m in re.finditer(r"(?<![\w.])(r)(\d+)", ops)]
                for r_ in regs[1:3]:
                    v = vals[r_] if r_ < 32 else None
                    if v is not None and v[0] == "z" and record is not None:
                        record["reads"].append((v[1], v[2], w, -2, base, f.addr[i], fn))
                for x in d:
                    vals[x] = None
                return
        if base == "mr":
            m = re.match(r"(r\d+),\s*(r\d+)$", ops)
            if m:
                vals[int(m.group(1)[1:])] = vals[int(m.group(2)[1:])]
                return
        if base == "addi":
            o = R.split_ops(ops)
            if len(o) == 3 and re.fullmatch(r"r\d+", o[0]) and re.fullmatch(r"r\d+", o[1]):
                a = int(o[1][1:])
                v = vals[a] if a < 32 else None
                k = R.to_int(o[2])
                if v is not None and v[0] == "z" and k is not None:
                    vals[int(o[0][1:])] = ("z", v[1], v[2] + k, v[3])
                    return
        if base == "add":
            o = R.split_ops(ops)
            if len(o) == 3:
                try:
                    rd, ra, rb = [int(x[1:]) for x in o]
                except ValueError:
                    rd = None
                if rd is not None:
                    va, vb = vals[ra], vals[rb]
                    if va is not None and va[0] == "z" and not (vb is not None and vb[0] == "z"):
                        vals[rd] = ("z", va[1], va[2], -1)
                        return
                    if vb is not None and vb[0] == "z" and not (va is not None and va[0] == "z"):
                        vals[rd] = ("z", vb[1], vb[2], -1)
                        return
        if f.dec[i][0]:
            v = None
            if len(d) == 1 and d[0] < 32:
                try:
                    v = R.value_of(mn, ops, vals)
                except Exception:   # noqa: BLE001
                    v = None
            for x in d:
                vals[x] = None
            if v is not None and v[0] == "sym" and symmap and v[1] in symmap:
                vals[d[0]] = ("z", symmap[v[1]], v[2], 0)
            elif v is not None and v[0] in ("int", "sym", "hi", "stack"):
                vals[d[0]] = v

    ins = [None] * nb
    st = [None] * 46
    for r, v in seeds.items():
        st[r] = v
    ins[0] = st
    work = [0]
    inwork = {0}
    it = 0
    while work and it < 100000:
        it += 1
        b = work.pop(0)
        inwork.discard(b)
        vals = list(ins[b])
        s, e = f.blocks[b]
        for i in range(s, e):
            transfer(i, vals, None)
        for t in f.succ[b]:
            cur = ins[t]
            if cur is None:
                ins[t] = list(vals)
                ch = True
            else:
                ch = False
                for r in range(46):
                    nv = cur[r]
                    if nv != vals[r]:
                        if nv is not None and nv[0] == "z" and vals[r] is not None and vals[r][0] == "z":
                            j = zjoin(nv, vals[r])
                        else:
                            j = None if nv is not None else None
                        if j != nv:
                            cur[r] = j
                            ch = True
            if ch and t not in inwork:
                work.append(t)
                inwork.add(t)
    record = {"reads": reads, "calls": calls}
    for b in range(nb):
        if ins[b] is None:
            continue
        vals = list(ins[b])
        s, e = f.blocks[b]
        for i in range(s, e):
            transfer(i, vals, record)
    return True


def funcs_with(substrs):
    """names of the retail functions whose text holds one of `substrs` (a symbol, `bl callee`): files by a plain text test"""
    out = set()
    pat = re.compile(r"^\.fn (\S+),.*?^\.endfn", re.S | re.M)
    for _mod, files in R.asm_files():
        for fpath in files:
            txt = open(fpath, errors="replace").read()
            if not any(x in txt for x in substrs):
                continue
            for m in pat.finditer(txt):
                if any(x in m.group(0) for x in substrs):
                    out.add(m.group(1))
    return out


def collect_asm_reads(zone_seeds, retseeds, symmap=None):
    """zone_seeds: [(zone, fn, reg, off)]; retseeds: {callee: zone value}. -> list of reads (zone, off, width, stride, mn, addr, fn)"""
    reads = []
    done = set()
    work = [(fn, ((reg, ("z", zone, off, 0)),), 0) for (zone, fn, reg, off) in zone_seeds]
    # functions that call a `ret` seed function or name a zone symbol are scanned from their text
    texts = ["bl " + n + "\n" for n in (retseeds or {})] + [x for x in (symmap or {})]
    if texts:
        for fname in funcs_with(texts):
            work.append((fname, (), 0))
    while work:
        fn, seeds, depth = work.pop()
        if (fn, seeds) in done:
            continue
        done.add((fn, seeds))
        calls = []
        if not run_function(fn, dict(seeds), reads, calls, retseeds, symmap):
            continue
        if depth < 3:
            for callee, args, _a in calls:
                if callee in COPY_CALLEES:
                    continue
                work.append((callee, tuple(sorted(args.items())), depth + 1))
    return reads


# ------------------------------------------------------------------------------------------------ analysis
def classify_read(units, size, off, w, stride):
    """-> ('ok'|'uncovered'|'width'|'partial', detail). A strided read (stride > 0: a pointer a loop advances) is compared as a
    pattern, not expanded to the end of the zone (the elements past the last one would run into other regions): the converter
    must hold the element at `off + k * stride` for k = 0, 1 (two elements prove a loop with that stride; one is MED)."""
    ust = dict(units)
    if stride > 0:
        hit = 0
        for k in range(2):
            pos = off + k * stride
            if pos + w > size or ust.get(pos) != w:
                break
            hit += 1
        if hit == 0:
            cov = covering(units, off, w)
            if cov:
                return "width", "strided read %#x+%#x*i width %d overlaps converted %s" % (off, stride, w, ", ".join("%#x/%d" % u for u in cov))
            return "uncovered", "strided read %#x+%#x*i width %d: no element converted" % (off, stride, w)
        if hit == 1 and off + stride + w <= size:
            return "partial", "strided read %#x+%#x*i width %d: only the first element converted" % (off, stride, w)
        return "ok", ""
    if ust.get(off) == w:
        return "ok", ""
    if w == 4 and (ust.get(off) == 8 or ust.get(off - 4) == 8):
        return "ok", ""         # a 64-bit number (fzgx_save_x64) that retail reads as its two words
    cov = covering(units, off, w)
    if cov:
        return "width", "read %#x width %d overlaps converted %s" % (off, w, ", ".join("%#x/%d" % u for u in cov))
    return "uncovered", "read %#x width %d: no converted unit" % (off, w)


def group_ranges(items):
    """[(off, width)] -> compact text of the offset ranges"""
    offs = sorted(set(o for o, _w in items))
    if not offs:
        return ""
    out, lo, prev = [], offs[0], offs[0]
    wmax = max(w for _o, w in items)
    for o in offs[1:]:
        if o - prev <= 4:
            prev = o
            continue
        out.append("%#x..%#x" % (lo, prev + wmax))
        lo = prev = o
    out.append("%#x..%#x" % (lo, prev + wmax))
    return ", ".join(out)


def in_skip(d, off):
    return any(lo <= off < lo + n for (lo, n) in d.get("skip", []))


def range_text(rows):
    """offset ranges of [(off, width, stride)]: a strided read as `a..b +stride*i`"""
    plain = [(o, w) for (o, w, s_) in rows if s_ <= 0]
    strided = collections.defaultdict(list)
    for (o, w, s_) in rows:
        if s_ > 0:
            strided[s_].append((o, w))
    out = [group_ranges(plain)] if plain else []
    for s_, rs in sorted(strided.items()):
        out.append("%s +%#x*i" % (group_ranges(rs), s_))
    return ", ".join(out)


def be_files(results):
    """{(file, fn): count of BE loads}"""
    c = collections.Counter()
    for res in results:
        for b in res["becalls"]:
            c[(b["file"], b["fn"])] += 1
    return c


def analyse(results, units_of, asm_reads, findings, info):
    """Fill `findings` (list of dict rows)."""
    belds = be_files(results)
    seen = set()

    def add(row):
        key = row["key"]
        if key in seen:
            for r in findings:
                if r["key"] == key:
                    r["count"] = r.get("count", 1) + 1
                    return
        seen.add(key)
        row.setdefault("count", 1)
        findings.append(row)

    for zone, d in ZONES.items():
        units = units_of.get(zone)
        if units is None:
            continue
        size = d["size"]

        # retail asm reads
        byfn = collections.defaultdict(list)
        for (z, off, w, stride, mn, addr, fn) in asm_reads:
            if stride == -2 or (stride == -1 and not d.get("elem")):
                continue        # an unknown index: the offset is only a lower bound
            if z == zone and 0 <= off < size and not in_skip(d, off):
                byfn[fn].append((off, w, stride, mn, addr))
        for fn, rs in byfn.items():
            bad = {"uncovered": [], "width": [], "partial": []}
            for (off, w, stride, mn, addr) in sorted(set(rs)):
                if w < 2 and not covering(units, off, w):
                    continue
                kind, detail = classify_read(units, size, off, w, stride if stride > 0 else 0)
                if kind != "ok":
                    bad[kind].append((off, w, stride, mn, addr, detail))
            fnfile = unit_file(fn)
            if not fnfile:
                fnfile = min((f for (f, n) in info["fnfile"] if n == fn), default="")
            if not fnfile:
                a = asm_index().get(fn, "")
                fnfile = "asm:" + (a.split("build/GFZE01/")[-1].split("/")[0] if a else "?")
            hasbe = belds.get((fnfile, fn), 0) > 0
            for kind, rows in bad.items():
                if not rows:
                    continue
                offs = [(o, w) for (o, w, _s, _m, _a, _d) in rows]
                rtext = range_text([(o, w, s_) for (o, w, s_, _m, _a, _d) in rows])
                if kind == "width":
                    check = "S-width"
                    rank = "HIGH"
                else:
                    check = "S-uncovered"
                    rank = "HIGH" if kind == "uncovered" else "MED"
                if hasbe:
                    rank = "MED"
                det = "; ".join(sorted({r[5] for r in rows})[:4])
                add({"check": check, "zone": zone, "file": fnfile, "fn": fn, "line": 0, "rank": rank,
                     "key": "%s|%s|%s|%s|%s" % (check, zone, fnfile, fn, rtext),
                     "msg": "retail asm of %s reads %s of the %s image at %s (%s) not converted by the host: %s%s"
                            % (fn, ", ".join(sorted({"%s" % m for (_o, _w, _s, m, _a, _d) in rows})), zone,
                               rtext, "; ".join("%#x" % a for (*_x, a, _dd) in rows[:3]), det,
                               "; the host C of %s also reads through FZGX_BE*_LOAD" % fn if hasbe else ""),
                     "ranges": rtext})

        # host C reads: members of the zone structs, views, raw offsets
        for res in results:
            for m in res["members"] + res["raw"]:
                if m["write"]:
                    continue
                zs = next((o for (z, o) in STRUCTS.get(m["struct"], []) if z == zone), None)
                vs = next((v for (z, v) in VIEWS.get(m["struct"], []) if z == zone), None)
                if zs is None and vs is None:
                    continue
                if zs is not None:
                    base = (m["off"] if "size" in m else m["foff"] + m["off"]) - zs
                    stride = 0
                    kind_txt = "member" if "size" in m else "raw offset"
                else:
                    base = vs["base"] + (m["off"] if "size" in m else m["foff"] + m["off"])
                    stride = vs["stride"]
                    kind_txt = "view member" if "size" in m else "view raw offset"
                if not (-0x400 <= base < size):
                    continue
                badl = []
                for (lo, lw, lk) in m["leaves"]:
                    if lw < 2 or lk == "p":
                        continue
                    pos = base + lo
                    if pos < 0 or (stride == 0 and pos >= size) or in_skip(d, pos):
                        continue
                    kind, detail = classify_read(units, size, pos, lw, stride)
                    if kind != "ok":
                        badl.append((pos, lw, kind, detail))
                if not badl:
                    continue
                strong = vs is not None or "size" not in m
                for kind in ("uncovered", "width", "partial"):
                    rs = [(p, w_) for (p, w_, k_, _d) in badl if k_ == kind]
                    if not rs:
                        continue
                    check = "S-width" if kind == "width" else "S-uncovered"
                    rank = ("HIGH" if kind != "partial" else "MED") if strong else "MED"
                    if m["be"]:
                        rank = "LOW"
                    elif belds.get((m["file"], m["fn"]), 0) > 0 and rank == "HIGH":
                        rank = "MED"
                    field = m["field"] or "(+%#x)" % m["off"]
                    add({"check": check, "zone": zone, "file": m["file"], "fn": m["fn"], "line": m["line"], "rank": rank,
                         "key": "%s|%s|%s|%s|%s.%s %s" % (check, zone, m["file"], m["fn"], m["struct"], field, group_ranges(rs)),
                         "msg": "%s %s.%s of the %s image (%s%s): leaves at %s %s by the host converter (%s)"
                                % (kind_txt, m["struct"], field, zone, "strided %#x, " % stride if stride else "", d["what"][:40],
                                   group_ranges(rs), "not converted" if kind == "uncovered" else "converted with another width"
                                   if kind == "width" else "converted for only some elements",
                                   "FZGX_BE*_LOAD" if m["be"] else "plain read"),
                         "ranges": group_ranges(rs)})

        # S-double: a BE load of a member the converter swapped
        for res in results:
            for b in res["becalls"]:
                ref = b["ref"]
                if ref is None or ref[0] not in STRUCTS:
                    continue
                zs = next((o for (z, o) in STRUCTS[ref[0]] if z == zone), None)
                if zs is None:
                    continue
                hits = []
                for (lo, lw, lk) in ref[4]:
                    pos = ref[2] + lo - zs
                    if lw >= 2 and lk != "p" and pos < size and dict(units).get(pos) == lw:
                        hits.append((pos, lw))
                if hits:
                    add({"check": "S-double", "zone": zone, "file": b["file"], "fn": b["fn"], "line": b["line"], "rank": "HIGH",
                         "key": "S-double|%s|%s|%s|%s.%s" % (zone, b["file"], b["fn"], ref[0], ref[1]),
                         "msg": "%s reads %s.%s (%s) through %s although the host converter already swapped it in place"
                                % (b["fn"], ref[0], ref[1], group_ranges(hits), b["callee"]),
                         "ranges": group_ranges(hits)})


def asym(units_of, findings):
    """S-asym: two converters of one record layout (a card slot and a replay record) that convert different units."""
    for z, d in ZONES.items():
        sa = d.get("sameas")
        if not sa or units_of.get(z) is None or units_of.get(sa["zone"]) is None:
            continue
        ref = {(o, w) for (o, w) in units_of[sa["zone"]] if o < sa["limit"]}
        for k in range(sa["count"]):
            mine = {(o - k * sa["stride"], w) for (o, w) in units_of[z] if k * sa["stride"] <= o < (k + 1) * sa["stride"]}
            only_a, only_b = sorted(mine - ref), sorted(ref - mine)
            if only_a or only_b:
                findings.append({"check": "S-asym", "zone": z, "file": ZONES[z]["harness"]["owner"], "fn": "slot%d" % k, "line": 0,
                                 "rank": "MED", "key": "S-asym|%s|%s|slot%d|%s" % (z, ZONES[z]["harness"]["owner"], k,
                                                                              group_ranges(only_a + only_b)),
                                 "msg": "the converters of `%s` and `%s` differ at slot %d: only %s converts %s; only %s converts %s"
                                        % (z, sa["zone"], k, z, group_ranges(only_a) or "-", sa["zone"], group_ranges(only_b) or "-"),
                                 "count": 1, "ranges": group_ranges(only_a + only_b)})
                break


def sanity(results, findings):
    """A zone struct with a pointer before the zone end has a host layout that differs from retail's."""
    seen = set()
    for res in results:
        for b in res["bad"]:
            k = (b["struct"], b["field"])
            if k in seen:
                continue
            for z, off in STRUCTS.get(b["struct"], []):
                m = next((m for r in results for m in r["members"] if m["struct"] == b["struct"] and m["field"] == b["field"]), None)
                if m and off + m["off"] < ZONES[z]["size"] and any(kd == "p" for (_o, _s, kd) in m["leaves"]):
                    seen.add(k)
                    findings.append({"check": "S-layout", "zone": z, "file": b["file"], "fn": "", "line": 0, "rank": "MED",
                                     "key": "S-layout|%s|%s||%s.%s" % (z, b["file"], b["struct"], b["field"]),
                                     "msg": "%s.%s holds a pointer inside the %s zone: host offsets differ from retail's"
                                            % (b["struct"], b["field"], z), "count": 1, "ranges": ""})


# ------------------------------------------------------------------------------------------------- main
def load_triage(path):
    p = Path(path)
    if not p.exists():
        return []
    out = json.loads(p.read_text())
    for r in out:
        if not r.get("why") or r.get("rank") not in ("HIGH", "MED", "LOW", "INFO"):
            raise SystemExit("swapcover_triage: every entry needs a `why` and the `rank` it was written for: %r" % (r,))
    return out


def zone_seeds_from(results):
    """seeds for the asm pass: every C function with a zone-struct pointer parameter, plus the declared entries."""
    seeds = []
    fnfile = set()
    for res in results:
        for (w, fn), regs in res["fnparams"].items():
            fnfile.add((w, fn))
            for (reg, sn) in regs:
                for (z, off) in STRUCTS.get(sn, []):
                    seeds.append((z, fn, reg, -off))
    for z, d in ZONES.items():
        for a in d.get("asm", []):
            seeds.append((z, a["fn"], a["reg"], a.get("off", 0)))
    return sorted(set(seeds)), fnfile


def main():
    valued = {"--only", "--jobs", "--json", "--md", "--rev", "--triage"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    files = explicit if explicit else source_files([], data=True)
    # the scan cache is keyed by the command line (_clang._scan_env); per_file does not depend on the reporting flags
    argv0 = sys.argv
    keep = [a for i, a in enumerate(argv0[1:], 1) if a in ("--regional", "--no-scan-cache", "--jobs") or argv0[i - 1] == "--jobs"]
    sys.argv = [argv0[0]] + keep
    try:
        results = list(scan(files, per_file, label="files", cache=True))
    finally:
        sys.argv = argv0
    errors = sum(r["errors"] for r in results)

    # the converted sets: measured on the audited tree
    units_of, notes = {}, {}
    with tempfile.TemporaryDirectory(prefix="swapcover_") as td:
        for z, d in ZONES.items():
            if "harness" not in d:
                continue
            u, n = measure(z, td)
            units_of[z] = u
            notes[z] = n
            if u is None:
                print("zone %s: %s" % (z, n), file=sys.stderr)

    findings = []
    for z, u in units_of.items():
        if u is None or not u:
            why = notes.get(z) or "the converter moved no byte"
            findings.append({"check": "S-harness", "zone": z, "file": ZONES[z]["harness"]["owner"], "fn": "", "line": 0,
                             "rank": "HIGH", "key": "S-harness|%s|%s||%s" % (z, ZONES[z]["harness"]["owner"],
                                                                             "no converted set" if u is None else "empty converted set"),
                             "msg": "the converter of zone `%s` could not be measured (%s): nothing of the zone is checked" % (z, why),
                             "count": 1, "ranges": ""})
    info = {"fnfile": set(), "zones": {}}
    seeds, fnfile = zone_seeds_from(results)
    info["fnfile"] = fnfile
    asm_reads = []
    if "--no-asm" not in sys.argv:
        ret = {}
        for z, d in ZONES.items():
            for r_ in d.get("ret", []):
                ret[r_["fn"]] = ("z", z, r_.get("off", 0), 0)
        symmap = {}
        for z, d in ZONES.items():
            for sy in d.get("syms", []):
                symmap[sy] = z
        asm_reads = collect_asm_reads(seeds, ret, symmap)
    analyse(results, units_of, asm_reads, findings, info)
    asym(units_of, findings)
    sanity(results, findings)

    # S-conv: converters nobody described
    listed = set()
    for z, d in ZONES.items():
        h = d.get("harness")
        if h:
            listed.add(h["owner"])
    listed_fn = {(f, fn) for (f, fn, *_r) in INVENTORY_ONLY}
    conv_rows = {}
    for res in results:
        for cv in res["conv"]:
            conv_rows[(cv["file"], cv["fn"])] = cv
    for (f, fn), cv in sorted(conv_rows.items()):
        if f in listed or (f, fn) in listed_fn or f == "include/fzgx_endian.h" or not cv["inplace"]:
            continue
        findings.append({"check": "S-conv", "zone": "-", "file": f, "fn": fn, "line": cv["line"], "rank": "MED",
                         "key": "S-conv|-|%s|%s|" % (f, fn),
                         "msg": "converts big-endian data in place (%d lvalue(s) read through a swap and stored back; bswap %d, be_store %d) "
                                "and is neither a zone converter nor listed in INVENTORY_ONLY" % (cv["inplace"], cv["bswap"], cv["be_store"]), "count": 1, "ranges": ""})
    info["conv_rows"] = conv_rows

    only = opt("--only")
    if only and not explicit:
        findings = [r for r in findings if only in r["file"] or only in r["fn"] or only in r["zone"]]
    triage = [] if "--no-triage" in sys.argv else load_triage(opt("--triage", HERE / "swapcover_triage.json"))
    for r in findings:
        for t in triage:
            if t["check"] != r["check"] or not fnmatch.fnmatch(r["file"], t.get("file", "*")):
                continue
            if t.get("fn", r["fn"]) != r["fn"] or t.get("zone", r["zone"]) != r["zone"]:
                continue
            if t.get("match") and t["match"] not in r["key"]:
                continue
            if RANKORDER[r["rank"]] > RANKORDER[t["rank"]]:
                continue        # the row is lower than written for: still triaged
            if RANKORDER[r["rank"]] < RANKORDER[t["rank"]]:
                continue        # it came back higher: stays visible
            r["msg"] += " | triaged: " + t["why"]
            r["rank"] = "triaged"
            break
        r["sev"] = SEV[r["rank"]]
    findings.sort(key=lambda r: (RANKORDER[r["rank"]], r["check"], r["file"], r["fn"], r["key"]))
    counts = collections.Counter(r["rank"] for r in findings)
    shown = ("HIGH", "MED", "LOW", "triaged", "INFO") if "--all" in sys.argv else ("HIGH", "MED")

    if "--inventory" in sys.argv:
        print("== zones (converted sets are measured on this tree)")
        for z, d in ZONES.items():
            u = units_of.get(z)
            if u is None:
                print("  %-9s %s: %s" % (z, d["what"], d.get("reads", "no harness") if "harness" not in d else notes.get(z)))
                continue
            width = collections.Counter(w for _o, w in u)
            print("  %-9s size %#x, %d units (%s), covered %d of %d bytes; %s" % (
                z, d["size"], len(u), ", ".join("%d x %d bytes" % (n, w) for w, n in sorted(width.items())),
                sum(w for _o, w in u), d["size"], d["what"]))
            print("            ranges: %s" % group_ranges(sorted(u)))
            print("            reads: %s" % ("asm entries %s; seeds from C param types %s" % (
                [a["fn"] for a in d.get("asm", [])] or "none", sorted(s for s in STRUCTS if any(zz == z for zz, _o in STRUCTS[s]))
            ) if "asm" in d or "structs" in d else ("ret of %s" % [r_["fn"] for r_ in d["ret"]] if "ret" in d else d.get("reads", "-"))))
        nasm = collections.Counter(z for (z, *_r) in asm_reads)
        print("== retail asm reads found: %s" % dict(nasm))
        for z in ZONES:
            byfn = collections.defaultdict(set)
            for (zz, off, w, stride, mn, addr, fn) in asm_reads:
                if zz == z and stride != -2:
                    byfn[fn].add((off, w))
            for fn, rs in sorted(byfn.items()):
                print("  %-9s %-18s %s" % (z, fn, group_ranges(sorted(rs))))
        print("== converters in the tree (functions with bswap / be store / in-place BE load)")
        for (f, fn), cv in sorted(conv_rows.items()):
            if f == "include/fzgx_endian.h":
                continue
            kind = ("zone converter" if f in listed else "inventory-only" if (f, fn) in listed_fn else
                    "UNDESCRIBED" if cv["inplace"] else "reader/writer")
            if kind == "reader/writer" and "--all" not in sys.argv:
                continue
            print("  %-14s %s %s (bswap %d, be_store %d, in-place %d)" % (kind, f, fn, cv["bswap"], cv["be_store"], cv["inplace"]))
        print("== inventory-only mechanisms")
        for (f, fn, kind, what, why) in INVENTORY_ONLY:
            print("  %s %s %s: %s -- %s" % (f, fn, kind, what, why))
        print("== reader macros")
        for (n, f, why) in READER_MACROS:
            print("  %s (%s): %s" % (n, f, why))
        nb = collections.Counter()
        for res in results:
            for b in res["becalls"]:
                nb[b["file"]] += 1
        print("== FZGX_BE*_LOAD call sites on the host parse: %d in %d files" % (sum(nb.values()), len(nb)))
        print()

    for r in findings:
        if r["rank"] in shown:
            print("%-7s %-11s %s:%d %s [%s]: %s%s" % (r["rank"], r["check"], r["file"], r["line"], r["fn"], r["zone"], r["msg"],
                                                      " (x%d)" % r["count"] if r["count"] > 1 else ""))
    print(", ".join("%s %d" % (k, counts.get(k, 0)) for k in ("HIGH", "MED", "LOW", "triaged", "INFO")))
    bycheck = collections.Counter((r["check"], r["rank"]) for r in findings)
    print("; ".join("%s: %s" % (c, " ".join("%s %d" % (k, bycheck.get((c, k), 0)) for k in ("HIGH", "MED", "LOW", "triaged")))
                    for c in ("S-uncovered", "S-width", "S-double", "S-asym", "S-conv", "S-layout", "S-harness")))
    print("files %d, libclang error diagnostics %d, zones measured %d (%s), retail asm reads %d"
          % (len(files), errors, sum(1 for u in units_of.values() if u is not None),
             ", ".join("%s %d units" % (z, len(u)) for z, u in units_of.items() if u is not None), len(asm_reads)))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps({"counts": dict(counts), "errors": errors, "findings": findings,
                                                  "units": {z: sorted(u) for z, u in units_of.items() if u}},
                                                 indent=1, default=list) + "\n")
    if opt("--md"):
        md = ["# swapcover_audit (tools/portable/swapcover_audit.py)", ""]
        md += ["- %s: %d" % (k, counts.get(k, 0)) for k in ("HIGH", "MED", "LOW", "triaged", "INFO")]
        for rk in ("HIGH", "MED", "LOW", "triaged"):
            md += ["", "## " + rk, "", "| file:line | function | check | zone | what |", "|---|---|---|---|---|"]
            md += ["| %s:%d | %s | %s | %s | %s |" % (r["file"], r["line"], r["fn"], r["check"], r["zone"], r["msg"].replace("|", "\\|"))
                   for r in findings if r["rank"] == rk]
        Path(opt("--md")).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    main()
