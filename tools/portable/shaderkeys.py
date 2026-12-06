#!/usr/bin/env python3
"""shaderkeys: the TEV and XF specialisation keys a run of the game can ask the Switch port for, found before they are met.

The port compiles one fragment shader per TEV key (96 words of BP state) and one vertex shader per XF key (26 words);
a key it has no shader for falls back to the ubershader (60 ms for a full-screen quad). The keys are logged by a run
and merged with src/tools/tev_spec.py `collect`, so a run only ever finds the keys of the screens it visits.
This tool finds them from the game itself, in three layers:

  data   every GMA model of the disc (loose or inside .lz / U8 archives) is loaded with the game's own loaders and drawn
         with the game's own avdisp code (fn_80077F8C, src/dol/av/avdisp_*.c) on top of the decomp's own GX library;
         the FIFO goes through the port's own decoder (gx_gp.c) and its own key functions (fzgx_tev_spec_key,
         fzgx_xf_spec_key). Nothing is re-implemented: the harness (tools/portable/shaderkeys_harness.c) is compiled on
         the host from the decomp sources and the port's gx_*.c files. The display lists of the disc carry no state
         (they are draw commands only, see the report): the state comes from the material and mesh records, through
         avdisp, so this is the only faithful way to read it.
  code   the calls of the game's TEV/XF/fog/blend state setters (the avdisp wrappers, the GX SDK) with constant
         arguments in src/: each function's call sequence (with its callees', over if/else/switch paths) runs from the
         same baseline state, then one triangle is drawn and the key read.
  closure  the settings the game changes around a draw and that are not in the data: fog function, alpha compare
         (constants of the GXSetAlphaCompare calls of src/), the multiply/add colour stages, the lighting switch and the
         light mask. They multiply the data keys (upper bound, reported apart).

It then measures recall against the keys files / logs of the port (--keys-tev, --keys-xf) and writes keys files in the
format of tev_spec.py (hash, then the words), plus the `gx_dk: <kind> key` log lines `tev_spec.py collect` reads.

  python3 tools/portable/shaderkeys.py --disc DISC --out OUT [--keys-tev F --keys-xf F] [--json] [--md]

DISC: a directory with the extracted files (DISC/files/... or the files directly) or a disc image (ISO/CISO/RVZ...: read
with the repository's dtk, build/tools/dtk). Needs the port checkout (--port, $FZGX_PORT or .fzgx/portable/port) and
the host gcc. The harness is built under OUT/work (first run: a few minutes). The disc is read, never written; OUT
holds an extracted copy of the models (OUT/work/exp) which must not be committed.
"""
from __future__ import annotations

import argparse
import collections
import concurrent.futures
import hashlib
import itertools
import json
import os
import re
import shutil
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(Path(__file__).resolve().parent))
import portflags  # noqa: E402

KEY_LINE = re.compile(r"gx_dk: (tev|xf) key ([0-9a-f]{16}) (\d+)/(\d+):((?: [0-9a-f]{1,8})+)\s*$")
WORDS = {"tev": 96, "xf": 26}
PART = 24
# fog functions the port logged (GX_FOG_PERSP_LIN, _EXP, _EXP2: cfg word 54 = 4, 8, 10): the course data holds the type
FOG_TYPES = (0, 2, 4, 5)

# ---------------------------------------------------------------------------------------------------------------- keys


def fnv(words):
    h = 0xCBF29CE484222325
    for w in words:
        for b in range(4):
            h ^= (w >> (8 * b)) & 0xFF
            h = (h * 0x100000001B3) & 0xFFFFFFFFFFFFFFFF
    return h


def read_keys(path, kind):
    """{hash: words} from a keys file (hash, words per line) or from `gx_dk: <kind> key` log lines."""
    keys = {}
    if not path or not os.path.exists(path):
        return keys
    parts, counts = {}, {}
    with open(path, errors="replace") as f:
        for line in f:
            m = KEY_LINE.search(line)
            if m:
                if m.group(1) != kind:
                    continue
                h = int(m.group(2), 16)
                parts.setdefault(h, {})[int(m.group(3))] = [int(w, 16) for w in m.group(5).split()]
                counts[h] = int(m.group(4))
                continue
            line = line.strip()
            if not line or line.startswith("#"):
                continue
            fields = line.split()
            try:
                w = [int(x, 16) for x in fields[1:]]
            except ValueError:
                continue
            if len(w) == WORDS[kind]:
                keys[fnv(w)] = w
    for h, p in parts.items():
        if sorted(p) == list(range(1, counts[h] + 1)):
            w = [x for n in sorted(p) for x in p[n]]
            if len(w) == WORDS[kind]:
                keys[fnv(w)] = w
    return keys


def write_keys(path, keys, kind):
    with open(path, "w") as f:
        f.write("# %s specialisation keys (shaderkeys.py, format of src/tools/tev_spec.py): hash, then the %d key words\n"
                % (kind.upper(), WORDS[kind]))
        for h in sorted(keys):
            f.write("%016x %s\n" % (h, " ".join("%x" % w for w in keys[h])))


def write_log(path, tev, xf):
    """The lines gx_dk.c logs for an unknown key: `tev_spec.py collect --kind K --keys FILE this.log` reads them."""
    with open(path, "w") as f:
        for kind, keys in (("tev", tev), ("xf", xf)):
            for h in sorted(keys):
                w = keys[h]
                n = (len(w) + PART - 1) // PART
                for p in range(n):
                    f.write("gx_dk: %s key %016x %d/%d: %s\n" % (kind, h, p + 1, n, " ".join("%x" % x for x in w[PART * p:PART * p + PART])))


# what each tier holds (a key is in a tier when one of its classes is): the port picks how much to compile
TIERS = collections.OrderedDict([
    ("base", {"data-base"}),
    ("exact", {"data-base", "code-exact"}),
    ("closure", {"data-base", "code-exact", "data-closure", "code-partial"}),
    ("all", {"data-base", "code-exact", "data-closure", "code-partial", "closure-fog"}),
])


# -------------------------------------------------------------------------------------------------------- disc reading


def lz_decompress(data):
    import avlz
    return avlz.decompress(data)


def u8_files(d):
    root, _hsize, _doff = struct.unpack_from(">III", d, 4)
    n = struct.unpack_from(">I", d, root + 8)[0]
    strtab = root + 12 * n
    nodes = []
    for i in range(n):
        tn, a, b = struct.unpack_from(">III", d, root + 12 * i)
        no = tn & 0xFFFFFF
        e = d.index(b"\0", strtab + no)
        nodes.append((tn >> 24, d[strtab + no:e].decode("latin1"), a, b))
    out = []

    def walk(i, end, path):
        while i < end:
            typ, nm, a, b = nodes[i]
            if typ == 1:
                walk(i + 1, b, path + nm + "/")
                i = b
            else:
                out.append((path + nm, d[a:a + b]))
                i += 1

    walk(1, n, "")
    return out


def expand(path, data):
    """(virtual path, bytes) with .lz decompressed and U8 archives opened ('!' before an archive member)."""
    if path.endswith(".lz"):
        try:
            data = lz_decompress(data)
        except Exception as e:  # a damaged file is reported by its absence from the counts
            print("shaderkeys: %s: %s" % (path, e), file=sys.stderr)
            return
        path = path[:-3]
    if data[:4] == bytes.fromhex("55aa382d"):
        for p, b in u8_files(data):
            yield from expand(path + "!" + p, b)
    else:
        yield path, data


def disc_files(disc, out):
    """Directory holding the disc's files/ tree: DISC itself, DISC/files, or an image extracted with dtk."""
    disc = Path(disc)
    if disc.is_dir():
        return disc / "files" if (disc / "files").is_dir() else disc
    dst = out / "work" / "disc"
    if not (dst / "files").is_dir():
        dtk = ROOT / "build" / "tools" / "dtk"
        if not dtk.exists():
            raise SystemExit("shaderkeys: %s is an image and %s is missing (run configure.py once)" % (disc, dtk))
        dst.mkdir(parents=True, exist_ok=True)
        subprocess.run([str(dtk), "vfs", "cp", "-q", "%s:files" % disc, str(dst) + "/"], check=True)
        if not (dst / "files").is_dir():
            # dtk copies the directory's content when the destination exists
            (dst / "files").mkdir(exist_ok=True)
            for e in dst.iterdir():
                if e.name != "files":
                    e.rename(dst / "files" / e.name)
    return dst / "files"


KEEP = (".gma", ".tpl")


def expand_models(files, exp):
    """Writes every .gma/.tpl of the disc (inside archives too) under exp, once; returns [(gma, tpl or None)] unique by content."""
    marker = exp / ".done"
    if not marker.exists():
        exp.mkdir(parents=True, exist_ok=True)
        todo = []
        for dp, _dn, fn in os.walk(files):
            for f in sorted(fn):
                p = os.path.join(dp, f)
                if f.endswith((".gma", ".tpl", ".lz", ".arc")):
                    todo.append(p)
        with concurrent.futures.ProcessPoolExecutor(max(1, (os.cpu_count() or 2) // 2)) as ex:
            list(ex.map(_expand_one, [(p, str(files), str(exp)) for p in todo], chunksize=8))
        marker.write_text("ok\n")
    gm, tp = [], set()
    for dp, _dn, fn in os.walk(exp):
        for f in fn:
            p = os.path.join(dp, f)
            if f.endswith(".gma"):
                gm.append(p)
            elif f.endswith(".tpl"):
                tp.add(p)
    jobs = {}
    for g in sorted(gm):
        t = g[:-4] + ".tpl"
        t = t if t in tp else None
        h = hashlib.sha1(Path(g).read_bytes() + (Path(t).read_bytes() if t else b"")).hexdigest()
        jobs.setdefault(h, []).append((g, t))
    return jobs


def _expand_one(arg):
    p, files, exp = arg
    rel = os.path.relpath(p, files)
    try:
        data = Path(p).read_bytes()
    except OSError:
        return
    for vp, b in expand(rel, data):
        if not vp.endswith(KEEP):
            continue
        q = os.path.join(exp, vp.replace("!", "__U8__/"))
        os.makedirs(os.path.dirname(q), exist_ok=True)
        with open(q, "wb") as f:
            f.write(b)


# ------------------------------------------------------------------------------------------------------ harness build

# The port's GCC flags (portflags.json) for this x86 harness: -O1 and none of the target's code-generation flags (the "arch" group
# without -fPIE, the section flags); the language, semantic, environment and version flags are the port's own.
GAME_FLAGS = portflags.gcc_flags("aarch64", "GFZE01", exclude=("opt", "sections", "arch")) + ["-O1", *portflags.pick("-g0", "-fPIE")]
PORT_FLAGS = [*portflags.pick("-std=gnu11"), "-O1", *portflags.pick("-w", "-fno-strict-aliasing", "-fsigned-char", "-fwrapv", "-fcommon",
                                                                    "-D__SWITCH__"), *portflags.version_defines("GFZE01")]
HARNESS_FLAGS = [*portflags.pick("-std=gnu11"), "-O1", *portflags.pick("-w", "-fno-strict-aliasing", "-fsigned-char", "-fcommon")]
PORT_SRC = ["gx/gx_api.c", "gx/gx_fifo.c", "gx/gx_platform.c", "gx/gx_addr.c", "gx/gx_gp.c", "gx/gx_tev.c", "gx/gx_xf.c",
            "gx/gx_misc.c", "os/os_mmu.c", "mtx/mtx.c"]


def run(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, **kw)


def find_port(arg):
    for c in (arg, os.environ.get("FZGX_PORT"), str(ROOT / ".fzgx" / "portable" / "port")):
        if c and Path(c, "src", "platform", "gx", "gx_gp.c").exists():
            return Path(c).resolve()
    raise SystemExit("shaderkeys: the port checkout is not found (--port, $FZGX_PORT, .fzgx/portable/port)")


def libc_symbols():
    syms = set()
    for lib in ("libc.so.6", "libm.so.6"):
        p = run(["gcc", "-print-file-name=" + lib]).stdout.strip()
        if os.path.exists(p):
            for line in run(["nm", "-D", "--defined-only", p]).stdout.splitlines():
                f = line.split()
                if len(f) == 3:
                    syms.add(f[2].split("@")[0])
    return syms


def build_harness(port, work, jobs, paths_c=None):
    """Compiles the decomp's game sources and the port's gx files for the host, links the harness; returns its path.
    With paths_c (generated C of the code layer) a second binary that also runs those paths is built."""
    obj = work / "obj"
    pobj = work / "pobj"
    inc = work / "inc"
    stubinc = work / "stubinc"
    for d in (obj, pobj, inc, stubinc):
        d.mkdir(parents=True, exist_ok=True)
    sdk = ROOT / "build" / "GFZE01" / "include" / "sdk_addresses.h"
    if not sdk.exists():
        raise SystemExit("shaderkeys: %s is missing (run configure.py once)" % sdk)
    shutil.copy(sdk, inc / "sdk_addresses.h")
    (stubinc / "gx_game.h").write_text("void fzgx_gx_game_flush(void);\nvoid fzgx_gx_game_abort(void);\n")
    (stubinc / "os_port.h").write_text("#define FZGX_TRACE_ONCE(...) ((void)0)\n")
    compat = port / "src" / "compat"
    include_intr = portflags.intrinsics(port)[:2]    # -include mwcc_intrinsics.h; the -I of compat is named where the order matters
    game_fl = GAME_FLAGS + [*include_intr, "-I", str(compat), "-I", str(ROOT / "include"), "-I", str(inc)]
    plat = port / "src" / "platform"
    port_fl = PORT_FLAGS + [*include_intr, "-I", str(stubinc), "-I", str(plat / "gx"), "-I", str(plat / "os"),
                            "-I", str(compat), "-I", str(ROOT / "include"), "-I", str(inc)]

    srcs = sorted(str(p) for p in (ROOT / "src" / "dol").rglob("*.c"))

    def cc(task):
        src, dst, flags = task
        if os.path.exists(dst) and os.path.getmtime(dst) >= os.path.getmtime(src):
            return True
        r = run(["nice", "-n", "15", "gcc", *flags, "-c", src, "-o", dst])
        return r.returncode == 0

    tasks = [(s, str(obj / (os.path.relpath(s, ROOT / "src").replace("/", "_")[:-2] + ".o")), game_fl) for s in srcs]
    tasks += [(str(plat / p), str(pobj / (Path(p).stem + ".o")), port_fl) for p in PORT_SRC]
    with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
        ok = list(ex.map(cc, tasks))
    failed = [t[0] for t, o in zip(tasks, ok) if not o]
    for t, o in zip(tasks, ok):
        if not o and os.path.exists(t[1]):
            os.remove(t[1])
    # decomp objects that define a name the host C library has (the MSL replacements) must not shadow libc
    libc = libc_symbols()
    keep = []
    for o in sorted(obj.glob("*.o")):
        defs = [l.split()[2] for l in run(["nm", "--defined-only", "-g", str(o)]).stdout.splitlines()
                if len(l.split()) == 3 and l.split()[1] in "TDBRCSGV"]
        if not any(d in libc for d in defs):
            keep.append(str(o))
    lib = work / "libdol.a"
    if lib.exists():
        lib.unlink()
    for i in range(0, len(keep), 400):
        subprocess.run(["ar", "rcs", str(lib)] + keep[i:i + 400], check=True)

    hsrc = ROOT / "tools" / "portable" / "shaderkeys_harness.c"
    result = {}
    for name, defs in (("harness", []), ("harness_paths", ["-DSHADERKEYS_PATHS"])):
        if defs and not paths_c:
            continue
        extra = []
        if defs:
            (work / "paths.c").write_text(paths_c)
            r = run(["gcc", "-std=gnu11", "-O1", "-w", "-c", str(work / "paths.c"), "-o", str(work / "paths.o")])
            if r.returncode:
                raise SystemExit("shaderkeys: generated paths do not compile:\n" + r.stderr[:2000])
            extra = [str(work / "paths.o")]
        ho = work / (name + ".o")
        r = run(["gcc", *HARNESS_FLAGS, *defs, "-I", str(stubinc),
                 "-I", str(plat / "gx"), "-I", str(inc), "-I", str(work), "-c", str(hsrc), "-o", str(ho)])
        if r.returncode:
            raise SystemExit("shaderkeys: harness does not compile:\n" + r.stderr[:2000])
        stubs_c = work / "stubs.c"
        stubs_o = work / "stubs.o"
        stub_names = []
        stubs_c.write_text("void shaderkeys_stub(const char *n);\n")
        binary = work / name
        wraps = ["-Wl,--wrap=fn_800789D8", "-Wl,--wrap=fn_80078360", "-Wl,--wrap=fn_80078C28"]
        for _ in range(8):
            run(["gcc", "-O1", "-w", "-c", str(stubs_c), "-o", str(stubs_o)])
            r = run(["gcc", "-no-pie", "-o", str(binary), str(ho)] + [str(p) for p in sorted(pobj.glob("*.o"))] +
                    extra + [str(stubs_o), str(lib), "-lm", "-lpthread", "-Wl,--allow-multiple-definition"] + wraps)
            if r.returncode == 0:
                break
            und = sorted(set(re.findall(r"undefined reference to `([A-Za-z_0-9]+)'", r.stderr)))
            if not und:
                raise SystemExit("shaderkeys: harness does not link:\n" + r.stderr[:2000])
            stub_names += und
            with open(stubs_c, "a") as f:
                for s in und:
                    f.write("long %s(void) { shaderkeys_stub(\"%s\"); return 0; }\n" % (s, s))
        else:
            raise SystemExit("shaderkeys: harness does not link:\n" + r.stderr[:2000])
        result[name] = binary
    return result, failed


# --------------------------------------------------------------------------------------------------------- data layer

def scenarios(fog_types):
    """Settings the game changes around a draw, as the harness reads them: F fog type, M multiply colour, A add colour,
    P no-material mode (lbl_801A6D58), L light mask."""
    return ["F%dM%dA%dP%dL%d" % c for c in itertools.product(fog_types, (0, 1), (0, 1), (0, 1), (0, 1))]


def is_base(spec):
    return spec.startswith("F0M0A0P0")


def run_data(harness, jobs, specs, work, nproc):
    tag = hashlib.sha1(Path(harness).read_bytes() + " ".join(specs).encode()).hexdigest()[:10]
    resdir = work / ("res-" + tag)
    resdir.mkdir(exist_ok=True)

    def one(item):
        h, lst = item
        g, t = lst[0]
        o = resdir / (h + ".txt")
        if o.exists():
            return h, 0
        tmp = str(o) + ".tmp"
        try:
            r = subprocess.run(["nice", "-n", "15", str(harness), g, t or "-", tmp] + specs, capture_output=True, timeout=900)
            rc = r.returncode
        except subprocess.TimeoutExpired:
            rc = -9
        if os.path.exists(tmp):
            os.replace(tmp, str(o))
        return h, rc

    with concurrent.futures.ThreadPoolExecutor(nproc) as ex:
        rcs = dict(ex.map(one, list(jobs.items())))
    return resdir, rcs


def texture_ab(harness, jobs, specs, work, nproc):
    """Runs every GMA that has a TPL of its own again without one (the placeholder table) and compares the key sets."""
    ab = work / "res-ab"
    ab.mkdir(exist_ok=True)
    pairs = [(h, l[0][0], l[0][1]) for h, l in jobs.items() if l[0][1]]

    def one(item):
        h, g, t = item
        o = ab / (h + ".txt")
        if not o.exists():
            tmp = str(o) + ".tmp"
            subprocess.run(["nice", "-n", "15", str(harness), g, "-", tmp] + specs, capture_output=True, timeout=900)
            if os.path.exists(tmp):
                os.replace(tmp, str(o))
        return h

    with concurrent.futures.ThreadPoolExecutor(nproc) as ex:
        list(ex.map(one, pairs))
    return pairs, ab


def parse_result(path):
    tk, xk, draws, status, z = {}, {}, [], [], [0, 0, 0, 0]
    for l in open(path):
        a = l.split()
        if not a:
            continue
        if a[0] == "T":
            tk[int(a[1], 16)] = [int(x, 16) for x in a[2:]]
        elif a[0] == "X":
            xk[int(a[1], 16)] = [int(x, 16) for x in a[2:]]
        elif a[0] == "D":
            draws.append((int(a[1]), int(a[2]), int(a[3]), int(a[4], 16), int(a[5], 16)))
        elif a[0] in "CE":
            status.append(l.strip())
        elif a[0] == "Z" and len(a) == 5:
            z = [int(x) for x in a[1:]]
    return tk, xk, draws, status, z


# ---------------------------------------------------------------------------------------------------------- code layer

STATE_FILES = ["src/dol/av/avdisp_state.c", "src/dol/av/avdisp_head.c"]
GX_FILES = ["GXAttr", "GXBump", "GXLight", "GXPixel", "GXTev", "GXTransform", "GXGeometry"]
# calls that cannot be replayed from a bare state (they start a frame, a copy, a display list, or touch the OS)
API_SKIP = re.compile(r"GXInit|GXCopy|GXFlush|GXDrawDone|GXSetDrawDone|GXBegin|GXEnd|DisplayList|GXLoadTex|GXInitTex|Fifo|GXSetDisp|"
                      r"GXPoke|GXPeek|GXReadXF|GXSetCopy|GXSetViewport|GXSetScissor|GXSetArray|GXSetCPUFifo|GXSetGPFifo")
BAD_PARAM = re.compile(r"\*|f32|float|double|\.\.\.|struct|GXColor|Color|Mtx|Vec|AvDisp|Fmt")
NUM = re.compile(r"^\(?\s*(?:\((?:u8|u16|u32|s8|s16|s32|int|u|s)\)\s*)*(-?(?:0x[0-9A-Fa-f]+|\d+))[uUlL]*\s*\)?$")


def strip_comments(s):
    s = re.sub(r"/\*.*?\*/", " ", s, flags=re.S)
    return re.sub(r"//[^\n]*", " ", s)


def find_api():
    """{name: nparams} of the state setters whose parameters are all integers."""
    api = {}
    files = [ROOT / f for f in STATE_FILES] + [ROOT / "src" / "dol" / "gx" / (g + ".c") for g in GX_FILES]
    rx = re.compile(r"(?m)^(?:static\s+)?(?:inline\s+)?[A-Za-z_][\w \t\*]*?\b(fn_[0-9A-F]{8}|GX\w+|__GX\w+)\s*\(([^)]*)\)\s*\{")
    for f in files:
        if not f.exists():
            continue
        s = strip_comments(f.read_text(errors="replace"))
        for m in rx.finditer(s):
            name, params = m.group(1), m.group(2).strip()
            if API_SKIP.search(name):
                continue
            ps = [] if params in ("", "void") else [p.strip() for p in params.split(",")]
            if any(BAD_PARAM.search(p) for p in ps):
                continue
            api[name] = len(ps)
    return api


def split_functions(src):
    """[(name, body)] of the top-level function definitions of a comment-free C source."""
    out = []
    i, n, depth = 0, len(src), 0
    start = 0
    while i < n:
        c = src[i]
        if c == "{":
            if depth == 0:
                head = src[start:i].rstrip()
                m = re.search(r"([A-Za-z_]\w*)\s*\([^;{}]*\)$", head.replace("\n", " "))
                if m and not re.search(r"\b(struct|union|enum|typedef)\b[^()]*$", head) and "=" not in head.split("(")[0][-3:]:
                    # find the matching brace
                    d, j = 0, i
                    while j < n:
                        if src[j] == "{":
                            d += 1
                        elif src[j] == "}":
                            d -= 1
                            if d == 0:
                                break
                        j += 1
                    out.append((m.group(1), src[i + 1:j]))
                    i = j + 1
                    start = i
                    continue
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                start = i + 1
        elif c == ";" and depth == 0:
            start = i + 1
        i += 1
    return out


def split_args(a):
    out, d, cur = [], 0, ""
    for ch in a:
        if ch in "([":
            d += 1
        elif ch in ")]":
            d -= 1
        if ch == "," and d == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def matching(s, i, o, c):
    d = 0
    for j in range(i, len(s)):
        if s[j] == o:
            d += 1
        elif s[j] == c:
            d -= 1
            if d == 0:
                return j
    return len(s) - 1


KW_RX = re.compile(r"(if|while|for|switch)\s*\(")
DO_RX = re.compile(r"do\b")
CASE_RX = re.compile(r"(case\b[^:]*|default)\s*:")


class Parser:
    """Statement tree of a function body, reduced to what matters: the API calls and the calls to other functions."""

    def __init__(self, body, api, funcs):
        self.s, self.api, self.funcs = body, api, funcs
        self.call_rx = re.compile(r"\b([A-Za-z_]\w*)\s*\(")

    def calls_in(self, text):
        out = []
        for m in self.call_rx.finditer(text):
            name = m.group(1)
            if name in self.api or name in self.funcs:
                e = matching(text, m.end() - 1, "(", ")")
                out.append(("api" if name in self.api else "fn", name, split_args(text[m.end():e])))
        return out

    def stmt(self, i):
        s = self.s
        n = len(s)
        while i < n and s[i].isspace():
            i += 1
        if i >= n:
            return None, n
        if s[i] == "{":
            e = matching(s, i, "{", "}")
            return ("seq", self.block(i + 1, e)), e + 1
        m = KW_RX.match(s, i)
        if m:
            p = m.end() - 1
            e = matching(s, p, "(", ")")
            kind = m.group(1)
            if kind == "switch":
                j = e + 1
                while s[j].isspace():
                    j += 1
                be = matching(s, j, "{", "}")
                return ("switch", self.cases(j + 1, be)), be + 1
            body, j = self.stmt(e + 1)
            if kind == "if":
                k = j
                while k < n and s[k].isspace():
                    k += 1
                if s.startswith("else", k) and not (k + 4 < n and (s[k + 4].isalnum() or s[k + 4] == "_")):
                    other, j = self.stmt(k + 4)
                    return ("if", body, other), j
                return ("if", body, None), j
            return ("loop", body), j
        m = DO_RX.match(s, i)
        if m:
            body, j = self.stmt(i + 2)
            k = s.find(";", j)
            return ("loop", body), (k + 1 if k >= 0 else n)
        # expression statement: up to the next ';' outside parentheses
        d, j = 0, i
        while j < n:
            if s[j] in "([":
                d += 1
            elif s[j] in ")]":
                d -= 1
            elif s[j] == ";" and d == 0:
                break
            elif s[j] == "{" and d == 0:
                j = matching(s, j, "{", "}")
                break
            j += 1
        text = s[i:j]
        return ("calls", self.calls_in(text)), j + 1

    def block(self, i, end):
        out = []
        saved = self.s
        self.s = saved[:end]
        while i < end:
            st, i = self.stmt(i)
            if st is None:
                break
            out.append(st)
        self.s = saved
        return out

    def cases(self, i, end):
        groups, cur = [], []
        saved = self.s
        self.s = saved[:end]
        s = self.s
        while i < end:
            while i < end and s[i].isspace():
                i += 1
            m = CASE_RX.match(s, i)
            if m:
                if cur:
                    groups.append(("seq", cur))
                    cur = []
                i = m.end()
                continue
            st, i = self.stmt(i)
            if st is None:
                break
            cur.append(st)
        if cur:
            groups.append(("seq", cur))
        self.s = saved
        return groups


CAP = 48
GXBEGIN = "fn_8003462C"  # GXBegin: the state at this call is the state of the draw that follows


MAX_CALLS = 160  # a longer sequence is a loop unrolled by callees; it states nothing a shorter one does not


def seq_product(a, b):
    out = []
    for x in a:
        for y in b:
            if len(x) + len(y) <= MAX_CALLS:
                out.append(x + y)
            if len(out) >= CAP:
                return out
    return out or a


def uniq(paths):
    seen, out = set(), []
    for p in paths:
        k = repr(p)
        if k not in seen:
            seen.add(k)
            out.append(p)
    return out[:CAP]


def node_paths(node, funcs_paths, depth):
    kind = node[0]
    if kind == "calls":
        paths = [[]]
        for c in node[1]:
            if c[0] == "api":
                paths = [p + [c] for p in paths]
            elif depth > 0:
                sub = funcs_paths(c[1], depth - 1)
                if sub and sub != [[]]:
                    paths = seq_product(paths, sub)
        return paths
    if kind == "seq":
        paths = [[]]
        for st in node[1]:
            paths = seq_product(paths, node_paths(st, funcs_paths, depth))
        return uniq(paths)
    if kind == "if":
        a = node_paths(node[1], funcs_paths, depth)
        b = node_paths(node[2], funcs_paths, depth) if node[2] else [[]]
        return uniq(a + b)
    if kind == "loop":
        return uniq(node_paths(node[1], funcs_paths, depth) + [[]])
    if kind == "switch":
        out = [[]]
        for g in node[1]:
            out += node_paths(g, funcs_paths, depth)
        return uniq(out)
    return [[]]


def eval_const(a):
    m = NUM.match(a.strip())
    return int(m.group(1), 0) if m else None


def code_paths(api):
    """Call sequences of the game's functions: [(function, file, [(name, args)], dynamic_calls_dropped)]."""
    sources = []
    for pat in ("src/rel/**/*.c", "src/dol/**/*.c"):
        for p in sorted(ROOT.glob(pat)):
            rel = p.relative_to(ROOT).as_posix()
            if rel.startswith(("src/dol/gx/", "src/dol/data/")) or re.match(r"src/dol/av/avdisp_", rel) or p in sources:
                continue
            sources.append(p)
    funcs = {}
    bodies = {}
    for p in sources:
        s = strip_comments(p.read_text(errors="replace"))
        for name, body in split_functions(s):
            if name not in funcs:
                funcs[name] = p.relative_to(ROOT).as_posix()
                bodies[name] = body
    cache = {}
    parsers = {}

    def fpaths(name, depth):
        key = (name, depth)
        if key in cache:
            return cache[key]
        cache[key] = [[]]  # recursion guard
        if name not in bodies:
            return [[]]
        if name not in parsers:
            ps = Parser(bodies[name], api, funcs)
            parsers[name] = ("seq", ps.block(0, len(bodies[name])))
        r = node_paths(parsers[name], fpaths, depth)
        cache[key] = r
        return r

    out = []
    for name in bodies:
        direct = re.search(r"\b(" + "|".join(map(re.escape, api)) + r")\s*\(", bodies[name]) if api else None
        if not direct:
            continue
        for p in fpaths(name, 3):
            calls, dropped = [], 0
            for _k, n, args in p:
                if n == GXBEGIN:
                    calls.append(("DRAW", []))
                    continue
                if len(args) != api[n]:
                    dropped += 1
                    continue
                vals = [eval_const(a) for a in args]
                if any(v is None for v in vals):
                    dropped += 1
                    continue
                calls.append((n, vals))
            if calls:
                out.append((name, funcs[name], calls, dropped))
    # one entry per distinct call sequence, remembering the first function
    seen, res = {}, []
    for name, f, calls, dropped in out:
        k = repr(calls)
        if k in seen:
            continue
        seen[k] = 1
        res.append((name, f, calls, dropped))
    return res


def alpha_constants():
    """comp0 | comp1 << 3 of every GXSetAlphaCompare call with constant arguments in the game's sources, and the default."""
    vals = {7 | 7 << 3}
    rx = re.compile(r"GXSetAlphaCompare\s*\(([^;]*)\)\s*;")
    for p in itertools.chain((ROOT / "src").rglob("*.c")):
        rel = p.relative_to(ROOT).as_posix()
        if rel.startswith("src/dol/gx/"):
            continue
        for m in rx.finditer(strip_comments(p.read_text(errors="replace"))):
            a = [eval_const(x) for x in split_args(m.group(1))]
            if len(a) == 5 and a[0] is not None and a[3] is not None:
                vals.add((a[0] & 7) | (a[3] & 7) << 3)
    return sorted(vals)


FOG_WORD = {0: 0, 2: 4, 4: 8, 5: 10, 6: 12, 7: 14}  # cfg word 54: projection | function << 1 (GX_FOG_PERSP_*)
SEGMENT_AT = "fn_80073678"  # SetNumTevStages wrapper: the game sets a draw's counts first, then its stages


def paths_c(paths):
    """C of the code layer: one function per call sequence. A triangle is drawn at every GXBegin of the sequence; a
    sequence without one draws where a stage group ends (the game sets a draw's counts first, then its stages)."""
    names = sorted({n for _f, _p, calls, _d in paths for n, _v in calls if n != "DRAW"})
    lines = ["/* generated by shaderkeys.py */", "extern void shaderkeys_draw(void);"] + ["extern void %s();" % n for n in names]
    for i, (_name, _f, calls, _d) in enumerate(paths):
        explicit = any(n == "DRAW" for n, _v in calls)
        lines.append("static void p%d(void) {" % i)
        for j, (n, vals) in enumerate(calls):
            if n == "DRAW":
                lines.append("    shaderkeys_draw();")
                continue
            if n == SEGMENT_AT and j and not explicit:
                lines.append("    shaderkeys_draw();")
            lines.append("    %s(%s);" % (n, ", ".join(str(v) for v in vals)))
        if not explicit:
            lines.append("    shaderkeys_draw();")
        lines.append("}")
    lines.append("int shaderkeys_npaths = %d;" % len(paths))
    if paths:
        lines.append("void (*shaderkeys_path[])(void) = {%s};" % ", ".join("p%d" % i for i in range(len(paths))))
    else:
        lines.append("void (*shaderkeys_path[1])(void);")
    return "\n".join(lines) + "\n"


# ------------------------------------------------------------------------------------------------------------ analysis


def nearest_diff(known, cands, kind):
    """For each known key absent from cands: the word groups in which the closest candidate of the same shape differs."""
    groups = [("genmode", range(0, 1)), ("combiners", range(1, 33)), ("orders", range(33, 41)), ("konst/swap", range(41, 49)),
              ("alpha compare", range(49, 50)), ("fog", range(50, 56)), ("indirect", range(56, 84)), ("z texture", range(92, 94))]
    if kind == "xf":
        groups = [("colour channels", range(0, 5)), ("projection", range(5, 7)), ("texgens", range(7, 16)), ("dual texgens", range(16, 24)),
                  ("vertex colours/lights", range(24, 26))]
    by_shape = collections.defaultdict(list)
    for k in cands.values():
        by_shape[(((k[0] >> 10) & 15) if kind == "tev" else 0)].append(k)
    res = collections.Counter()
    nostage = 0
    for k in known:
        pool = by_shape.get(((k[0] >> 10) & 15) if kind == "tev" else 0, [])
        if not pool:
            nostage += 1
            continue
        best, bd = None, 10 ** 9
        for c in pool:
            d = sum(1 for a, b in zip(k, c) if a != b)
            if d < bd:
                best, bd = c, d
                if d <= 1:
                    break
        diff = tuple(g for g, r in groups if any(k[i] != best[i] for i in r))
        res[diff] += 1
    return res, nostage


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--disc", help="extracted disc directory or a disc image")
    ap.add_argument("--out", required=True, help="output directory (work files in OUT/work)")
    ap.add_argument("--keys-tev", help="known TEV keys (keys file or logs), for the recall")
    ap.add_argument("--keys-xf", help="known XF keys (keys file or logs), for the recall")
    ap.add_argument("--port", help="the port checkout (default $FZGX_PORT or .fzgx/portable/port)")
    ap.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 2) // 2))
    ap.add_argument("--fog", default=",".join(map(str, FOG_TYPES)), help="fog types of the closure (GX_FOG_*: 0 none, 2 PERSP_LIN, 4 EXP, 5 EXP2)")
    ap.add_argument("--no-data", action="store_true", help="skip the disc layer")
    ap.add_argument("--texture-check", action="store_true", help="also run the GMAs that have a TPL without it and report the key sets that differ")
    ap.add_argument("--no-code", action="store_true", help="skip the code layer")
    ap.add_argument("--json", action="store_true", help="write OUT/shaderkeys.json (the report; counts and word groups only)")
    ap.add_argument("--provenance", action="store_true", help="with --json: also write OUT/shaderkeys_provenance.json (disc path, model, mesh or function of each key: names of disc files, keep it local)")
    ap.add_argument("--md", action="store_true", help="write OUT/shaderkeys.md")
    args = ap.parse_args()

    out = Path(args.out).resolve()
    work = out / "work"
    work.mkdir(parents=True, exist_ok=True)
    port = find_port(args.port)
    fog = [int(x) for x in args.fog.split(",")]
    specs = scenarios(fog)
    alphas = alpha_constants()

    # candidate keys: {kind: {hash: words}}, with where each came from
    cand = {"tev": {}, "xf": {}}
    klass = {"tev": collections.defaultdict(set), "xf": collections.defaultdict(set)}  # hash -> classes
    origin = {"tev": {}, "xf": {}}
    stats = collections.OrderedDict()

    # code layer first: its generated source is compiled into the second harness binary
    paths = []
    if not args.no_code:
        api = find_api()
        paths = code_paths(api)
        stats["api_functions"] = len(api)
        stats["code_paths"] = len(paths)
        stats["code_paths_with_dropped_calls"] = sum(1 for p in paths if p[3])
        (work / "code_paths.txt").write_text("".join("%s %s %s\n" % (p[0], p[1], " ".join("%s(%s)" % (n, ",".join(map(str, v))) for n, v in p[2])) for p in paths))
        stats["code_paths_with_draw"] = sum(1 for p in paths if any(n == "DRAW" for n, _v in p[2]))
    bins, failed = build_harness(port, work, args.jobs, paths_c(paths) if paths else None)
    stats["decomp_sources_not_compiled_on_host"] = len(failed)

    if not args.no_data:
        if not args.disc:
            raise SystemExit("shaderkeys: --disc is required (or --no-data)")
        files = disc_files(args.disc, out)
        jobs = expand_models(files, work / "exp")
        stats["gma_files"] = sum(len(v) for v in jobs.values())
        stats["gma_unique"] = len(jobs)
        resdir, rcs = run_data(bins["harness"], jobs, specs, work, args.jobs)
        stats["gma_failed"] = sum(1 for v in rcs.values() if v)
        models = meshes = draws_n = 0
        zsum = [0, 0, 0, 0]
        for h, lst in jobs.items():
            f = resdir / (h + ".txt")
            if not f.exists():
                continue
            tk, xk, draws, status, z = parse_result(f)
            zsum = [x + y for x, y in zip(zsum, z)]
            rel = os.path.relpath(lst[0][0], work / "exp")
            seen_mesh = set()
            for sc, mo, me, th, xh in draws:
                draws_n += 1
                base = is_base(specs[sc]) if sc < len(specs) else False
                seen_mesh.add((mo, me))
                for kind, hh, tab in (("tev", th, tk), ("xf", xh, xk)):
                    cand[kind][hh] = tab[hh]
                    klass[kind][hh].add("data-base" if base else "data-closure")
                    origin[kind].setdefault(hh, (rel, mo, me))
            meshes += len(seen_mesh)
        if args.texture_check:
            pairs, abdir = texture_ab(bins["harness"], jobs, specs, work, args.jobs)
            differ = 0
            for h, _g, _t in pairs:
                a, b = resdir / (h + ".txt"), abdir / (h + ".txt")
                if a.exists() and b.exists():
                    ta, xa, _d1, _s1, _z1 = parse_result(a)
                    tb, xb, _d2, _s2, _z2 = parse_result(b)
                    if set(ta) != set(tb) or set(xa) != set(xb):
                        differ += 1
            stats["texture_check_gma_with_tpl"] = len(pairs)
            stats["texture_check_key_sets_that_differ_without_the_tpl"] = differ
        stats["gma_unique_with_own_tpl"] = sum(1 for l in jobs.values() if l[0][1])
        stats["data_draws"] = draws_n
        stats["draws_issued_by_display_lists"] = zsum[1]
        stats["bp_register_writes_inside_display_lists"] = zsum[2]
        stats["state_changes_between_draws_of_one_display_list_call"] = zsum[3]
        stats["data_meshes"] = meshes
        # the alpha compare of the frame: the data keys are drawn with the default (7, 7); the game's other constants
        # change only the alpha-compare word of the key
        for h, w in list(cand["tev"].items()):
            for a in alphas:
                if a == (w[49] >> 16) & 0xFF:
                    continue
                v = list(w)
                v[49] = a << 16
                hv = fnv(v)
                cand["tev"][hv] = v
                klass["tev"][hv].add("data-closure")
                origin["tev"].setdefault(hv, origin["tev"][h])

    if paths:
        r = run([str(bins["harness_paths"]), "-paths", str(work / "paths_res.txt")])
        tk, xk, draws, status, _z = parse_result(work / "paths_res.txt")
        stats["code_path_crashes"] = len(status)
        exact_paths = {i for i, p in enumerate(paths) if not p[3]}
        for sc, mo, me, th, xh in draws:
            exact = mo in exact_paths
            cls = "code-exact" if exact else "code-partial"
            for kind, hh, tab in (("tev", th, tk), ("xf", xh, xk)):
                cand[kind][hh] = tab[hh]
                klass[kind][hh].add(cls)
                origin[kind].setdefault(hh, (paths[mo][1], paths[mo][0], 0))
        # alpha compare on the code keys too (they run at the default of the baseline)
        for h, w in list(cand["tev"].items()):
            if "code-exact" in klass["tev"][h] or "code-partial" in klass["tev"][h]:
                for a in alphas:
                    if a == (w[49] >> 16) & 0xFF:
                        continue
                    v = list(w)
                    v[49] = a << 16
                    hv = fnv(v)
                    cand["tev"][hv] = v
                    klass["tev"][hv].add("data-closure")
                    origin["tev"].setdefault(hv, origin["tev"][h])

    # fog: the game also sets it outside the mesh flag (objput.c's hooks, course data); every key at every fog function
    fogwords = sorted({FOG_WORD[f] for f in fog})
    for h, w in list(cand["tev"].items()):
        for fv in fogwords:
            if w[54] != fv:
                v = list(w)
                v[54] = fv
                hv = fnv(v)
                if hv not in cand["tev"]:
                    cand["tev"][hv] = v
                    klass["tev"][hv].add("closure-fog")
                    origin["tev"].setdefault(hv, origin["tev"][h])

    # the projection (XF 0x1026: 0 perspective, 1 orthographic) is set by the camera code around each draw
    mask_words = [int(m) for m in re.findall(r"\{(\d+)u,", (port / "src/platform/gx/gx_xf_spec_mask.inc").read_text())]
    XF_PROJECTION = mask_words.index(736 + 0x26)
    for h, w in list(cand["xf"].items()):
        for pr in (0, 1):
            if w[XF_PROJECTION] != pr:
                v = list(w)
                v[XF_PROJECTION] = pr
                hv = fnv(v)
                cand["xf"][hv] = v
                klass["xf"][hv].add("data-closure")
                origin["xf"].setdefault(hv, origin["xf"][h])

    known = {"tev": read_keys(args.keys_tev, "tev"), "xf": read_keys(args.keys_xf, "xf")}
    report = {"stats": stats, "alpha_compare_values": alphas, "fog_types": fog, "scenarios": len(specs), "kinds": {}}
    for kind in ("tev", "xf"):
        c, k = cand[kind], known[kind]
        classes = collections.OrderedDict()
        for name in ("data-base", "data-closure", "closure-fog", "code-exact", "code-partial"):
            ks = {h for h in c if name in klass[kind][h]}
            classes[name] = {"keys": len(ks), "known_found": len(ks & set(k)) if k else None}
        exact = {h for h in c if klass[kind][h] & {"data-base", "code-exact"}}
        hit = set(c) & set(k)
        entry = {"candidates": len(c), "known": len(k), "hit": len(hit), "recall": (len(hit) / len(k)) if k else None,
                 "hit_exact_classes": len(exact & set(k)), "exact_classes_keys": len(exact),
                 "candidates_absent_from_known": len(set(c) - set(k)), "classes": classes}
        miss = [k[h] for h in k if h not in c]
        if miss:
            diff, noshape = nearest_diff(miss, c, kind)
            entry["unfound_known"] = len(miss)
            entry["unfound_without_candidate_of_same_shape"] = noshape
            entry["unfound_nearest_candidate_differs_in"] = {" + ".join(d) or "(identical?)": n for d, n in diff.most_common()}
            if kind == "tev":
                entry["unfound_by_stage_count"] = dict(sorted(collections.Counter(((w[0] >> 10) & 15) + 1 for w in miss).items()))
        report["kinds"][kind] = entry
        write_keys(out / ("shaderkeys_%s_keys.txt" % kind), c, kind)
        write_keys(out / ("shaderkeys_%s_exact.txt" % kind), {h: c[h] for h in exact}, kind)
        write_keys(out / ("shaderkeys_%s_unlogged.txt" % kind), {h: w for h, w in c.items() if h not in k and h in exact}, kind)
        tier_sizes = {}
        for tn, tc in TIERS.items():
            tk_ = {h: w for h, w in c.items() if klass[kind][h] & tc}
            tier_sizes[tn] = {"keys": len(tk_), "known_found": len(set(tk_) & set(k)) if k else None}
        entry["tiers"] = tier_sizes
        write_keys(out / ("shaderkeys_%s_new.txt" % kind), {h: w for h, w in c.items() if h not in k}, kind)
    for tn, tc in TIERS.items():
        write_log(out / ("shaderkeys_%s.log" % tn), {h: w for h, w in cand["tev"].items() if klass["tev"][h] & tc},
                  {h: w for h, w in cand["xf"].items() if klass["xf"][h] & tc})
    prov = {kind: {"%016x" % h: {"classes": sorted(klass[kind][h]), "example": list(origin[kind].get(h, ()))} for h in sorted(cand[kind])}
            for kind in ("tev", "xf")}
    if args.json:
        (out / "shaderkeys.json").write_text(json.dumps(report, indent=1) + "\n")
        if args.provenance:
            (out / "shaderkeys_provenance.json").write_text(json.dumps(prov, indent=1) + "\n")
    if args.md:
        (out / "shaderkeys.md").write_text(render_md(report))
    print(render_md(report))
    return 0


def render_md(r):
    s = r["stats"]
    lines = ["# shaderkeys", "", "Candidate TEV/XF keys, found from the game's data and code, and their recall against the keys the port logged.", ""]
    lines += ["## Inputs", ""] + ["- %s: %s" % (k.replace("_", " "), v) for k, v in s.items()]
    lines += ["- closure: fog types %s, alpha compare values %s, %d scenarios (fog x multiply colour x add colour x no-material x light mask)"
              % (r["fog_types"], ["0x%02x" % a for a in r["alpha_compare_values"]], r["scenarios"]), ""]
    for kind, e in r["kinds"].items():
        lines += ["## %s keys" % kind.upper(), "", "- candidates: %d; known: %d; found: %d%s" % (
            e["candidates"], e["known"], e["hit"], " (%.1f%%)" % (100 * e["recall"]) if e["recall"] is not None else ""),
            "- exact classes (data-base + code-exact): %d keys, %d known found" % (e["exact_classes_keys"], e["hit_exact_classes"]),
            "- candidates absent from the known keys: %d" % e["candidates_absent_from_known"],
            "- tiers (cumulative, keys / of them known): " + ", ".join("%s %d/%s" % (t, v["keys"], v["known_found"]) for t, v in e["tiers"].items())]
        for name, c in e["classes"].items():
            lines.append("  - %s: %d keys, %s of them known" % (name, c["keys"], c["known_found"]))
        if "unfound_known" in e:
            lines.append("- known keys not found: %d (%d with no candidate of the same shape)" % (e["unfound_known"], e["unfound_without_candidate_of_same_shape"]))
            if "unfound_by_stage_count" in e:
                lines.append("  - by TEV stage count: %s" % e["unfound_by_stage_count"])
            for d, n in e["unfound_nearest_candidate_differs_in"].items():
                lines.append("  - nearest candidate differs in %s: %d" % (d, n))
        lines.append("")
    lines += NOTES
    return "\n".join(lines) + "\n"


NOTES = [
    "## Reading the numbers", "",
    "- data-base is the high-confidence tier: the game's own avdisp code, drawn from the state the display library starts in "
    "(fog off, alpha compare always, no extra colour stage, one light). It is a lower bound of what the models ask for.",
    "- data-closure multiplies those keys by what the game changes around a draw: the multiply and add colour stages, the "
    "no-material mode, the light mask (0 or 1), the alpha-compare values found as constants in src/, the projection (XF "
    "0x1026, 0 or 1). closure-fog adds every fog function to every key. The fog functions (--fog) were read off the keys the port "
    "logged (4, 8, 10 in word 54), not off the course data, so the fog part of the recall is not independent of the known keys.",
    "- code-exact: the calls of a function (and of its callees, over if/else/switch paths, loops once) whose arguments are all "
    "constants, replayed from the baseline state with one triangle drawn at each GXBegin. The real state at that point also "
    "holds what the callers set, so the tier is neither complete nor strictly exact; code-partial dropped calls whose "
    "arguments are variables.",
    "- Textures are not part of the key (the TX_SETIMAGE0 words, 84-91, are masked out in gx_tev_spec_mask.inc); the texture check "
    "(--texture-check) runs the GMAs that have a TPL again with a placeholder table and compares the key sets.",
    "- Not covered: the material hooks (fn_80074A7C: car, bg_aur, objput), calls with variable arguments, more than one light, "
    "blend-factor overrides, anything the code builds out of the course data (fog type) or of the frame (EFB copies), "
    "and states the game reaches only through a caller's earlier settings.",
    "- Display lists: no BP register write happens inside any display list of the models, and the register serial does not "
    "move between two draws of one display-list call (so no XF or CP register write between draws either). The state comes from "
    "the material and mesh records through avdisp.",
    "",
]


if __name__ == "__main__":
    sys.exit(main())
