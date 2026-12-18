#!/usr/bin/env python3
"""Host link check: what `ld` would say about the decomp objects the Switch port links, without linking.

The other portability checks stop at the single file (MWCC bytes, GCC `-c`, the ppc32 probe). Nothing sees a symbol that a
committed file references and that no committed file defines (r270: rob.c, pushed in b68b6452, used `fzgx_skl_block_size`
and `fzgx_noted_block_size`, defined only in game_b.c, which stayed out of the commit: `ld: undefined reference`).
This tool compiles every C source of the build with the port's GCC flags (src/tools/compile_game.py of the port, `-O2`,
so that dead `static inline` references are gone as in the real objects), reads the global symbols of each object with
`nm` (as the port's src/tools/link_game.py does) and builds the symbol graph:

  L-undef     HIGH    a symbol referenced by a linked TU and defined by no linked TU, by nothing the port provides, by
                      nothing newlib/libm/libgcc provide, the referencing TU being one the archive link pulls (see below).
                      MEDIUM ("latent") when no pulled object uses it. `cause` says what it is (see --causes); a few causes
                      are known gaps of the retail-only world (asm unit, no C yet, linker script) and are flagged `gap`.
  L-compile   HIGH    a source that GCC cannot compile: it contributes no references, so it hides defects.
  L-dup       MEDIUM  a symbol with a strong definition in two or more linked TUs (the REL entry points the port renames
                      per module are INFO). -fcommon tentative definitions (`u32 x;`) merge and are not counted.
  L-size      MEDIUM  a common symbol larger than its strong definition, or commons of different sizes: ld keeps the
                      largest and the smaller view reads past its object (extsize_audit.py is the declaration-side audit:
                      `--extsize` appends its rows).
  L-dropped   MEDIUM  a TU the port drops from the link (it defines a symbol the port or newlib defines: the port's
                      game_archive.py leaves it out) outside dol/ : a game file silently replaced. INFO inside dol/.
  L-staged    HIGH    (--staged) a symbol the index references that is not defined in the index but is defined in the
                      working tree: the defining file is modified-unstaged or untracked.
  INFO        the symbols the port provides that the decomp references (the whitelist, built from the port's sources),
              libc references, TUs dropped inside dol/.

The whitelist is not written by hand: the port's own sources (the NX_SRC / NX_GAME_SRC lists of its Makefile) are compiled
with its Switch flags and their `nm` is the set of symbols the port provides; the C library is `nm` of the toolchain's
libc.a/libm.a/libgcc.a; the linker script names are those of the decomp's config/GFZE01/ldscript.tpl. Which TUs the port
replaces is read from probe_build.PORT_REPLACED and from the same clash rule as game_archive.py.

Real link: the port links the decomp objects as an archive (game_archive.py: members taken on demand, `--gc-sections`, so
an undefined reference in a discarded section is no error). The tool does that link with the cached objects (same
renames, the port's own objects, libnx specs) and reads ld's `undefined reference` / `multiple definition`: those are HIGH
(the real link fails). An undefined symbol of the nm graph that ld does not report is MEDIUM (latent: the day something
keeps that section it fails). `--no-ld` replays the archive selection from nm only (objects, not sections: noisier).

Cache: .fzgx/portable/linkcheck_cache/, one JSON per (tool version, GCC version, region, tree-relative path, file bytes);
valid while the sha1 of every file the compile read (gcc -MMD) is unchanged. Keyed by content, so a `git archive` export, the
index, HEAD and the working tree share their results. A first run compiles ~3,900 files (several minutes, niced); then
`--files` takes seconds.

Usage (decomp root): python3 tools/portable/linkcheck.py [--version GFZE01|GFZP01|GFZJ01] [--files F.c|F.h ...] [--staged]
                      [--rev REV | --tree DIR] [--extsize] [--all] [--jobs N] [--json OUT] [--port DIR]
  --files F...  report only the references of these sources (a header: every TU that includes it); definitions are looked
                up in the whole tree. A PAL/JP `*_regional.c` (with --version GFZP01|GFZJ01) selects its fragment units: a row of
                a fragment names the regional TU (`rel/main_rel/x_regional.c`), not the generated unit (r340)
  --staged      analyse the index (git write-tree + git archive), report what the index adds compared with HEAD, and for
                every undefined symbol say if the working tree defines it (the file to stage)
  --rev REV     analyse the tree of a revision;  --tree DIR  an exported tree (git archive REV | tar -x -C DIR)
  --fzgx        list the fzgx_* helpers the decomp references (also from the TUs the port drops): provided by the port, by the
                decomp, or by nobody
  --all         also list the INFO rows (the port-provided symbols and where they are used)
Exit status: 1 when a HIGH row is reported (--staged: when the index adds one), 0 otherwise; always 0 with --json.
"""
import argparse
import collections
import concurrent.futures
import glob
import hashlib
import importlib.util
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

os.nice(15)
sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
import portflags  # noqa: E402  the port's compiler flags, one list (portflags.json)

TOOL_VERSION = "1"
ROOT = Path.cwd().resolve()
DEVKITPRO = Path(os.environ.get("DEVKITPRO", "/opt/devkitpro"))
GCC = str(DEVKITPRO / "devkitA64/bin/aarch64-none-elf-gcc")
NM = str(DEVKITPRO / "devkitA64/bin/aarch64-none-elf-nm")
CACHE = ROOT / ".fzgx/portable/linkcheck_cache"
VERSIONS = ["GFZE01", "GFZP01", "GFZJ01"]
STRONG = set("TDBRGSI")
WEAK = set("VWu")
ENTRY_POINTS = {"_prolog", "_epilog", "_unresolved"}
GAME_MAIN = "dol/av/game_main.c"
# produced by the linker or the toolchain, never by a source
LINKER_SYMBOLS = {"_GLOBAL_OFFSET_TABLE_"}
# an undefined symbol of these causes is a known gap of a world that has no C for it (retail asm, hardware registers)
# Bounds of each REL module's writable data and bss: the port's own link script (src/tools/game_archive.py) defines them around
# the module's input sections (fzgx_reldata_<module>_start/_end, fzgx_relbss_<module>_start/_end); only the launcher references
# them, and the replay of the link here does not use that script.
PORT_SCRIPT_SYM = re.compile(r"fzgx_rel(?:data|bss)_\w+_(?:start|end)$")

GAP_CAUSES = ("asm_unit", "no_c", "unit_not_compiled", "linker_script")
CAUSES = """cause of an L-undef row:
  dropped_tu:F      defined only by F, a TU the port leaves out of the link (it replaces F's symbols and lacks this one)
  failed_source:F   its owner F does not compile with GCC (see L-compile)
  owner_lacks:F     its owner F compiles and does not define it (guarded for MWCC, or lost)
  fzgx_symbol       a decomp/port helper `fzgx_*` that nothing defines (the r270 class)
  interior_offset   an OWNER__fzgx_offset_HEX reference (resolved by the matching build only)
  asm_unit | no_c | unit_not_compiled | linker_script   known retail-only gaps (flag gap)
  unknown           nothing in the decomp config names it"""


def sh(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, errors="replace", **kw)


# --- selection of the sources, as the port's probe_build.unit_sources -------------------------------------------------

def port_dir(arg):
    p = Path(arg or os.environ.get("FZGX_PORT") or ROOT / ".fzgx/portable/port").resolve()
    return p if (p / "src/probe_build.py").exists() else None


def load_probe_build(port):
    """The port's probe_build module (read-only: no bytecode written next to it), or None."""
    if port is None:
        return None
    spec = importlib.util.spec_from_file_location("fzgx_port_probe_build", port / "src/probe_build.py")
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


def selection(tree, version, port_replaced):
    """[(source relative to src/, module)] every C file the host build compiles from `tree`, once (data units included,
    asm units and PORT_REPLACED left out) for GFZE01; for another region the units that match it, their regional
    fragments being added by `fragment_files`."""
    units = json.loads((tree / "config/GFZE01/units.json").read_text())
    seen = {}
    for u in units:
        if u.get("asm"):
            continue
        if version != "GFZE01" and not (u.get("status") == "matching" and version in u.get("matching_for", VERSIONS)):
            continue
        rel = u["tu"] if u.get("tu") else u["source"]
        if not rel.endswith(".c") or not (tree / "src" / rel).exists() or rel in port_replaced:
            continue
        seen.setdefault(rel, u["module"])
    return sorted(seen.items())


def fragment_files(tree, version, scratch):
    """The PAL/JP fragment units of the regional TUs as generated files (tools/portable/regunits.py), working tree only."""
    if version == "GFZE01":
        return []
    if tree != ROOT:
        print(f"linkcheck: regional fragments need the working tree; {version} is analysed without them", file=sys.stderr)
        return []
    frags = json.loads((tree / "config/GFZE01/regional_fragments.json").read_text())
    mine = [u for u in frags if version in u.get("matching_for", [])]
    tus = sorted({u["tu"] for u in mine if u.get("tu")})
    out = []
    for tu in tus:
        r = sh([sys.executable, str(ROOT / "tools/portable/regunits.py"), str(scratch / version), version, f"src/{tu}"],
               cwd=ROOT)
        for p in r.stdout.split():
            out.append((p, "regional"))
    # a whole-file fragment (no tu: src/<dir>/regional/*.c and the data units under data/regional/) is plain compilable C that
    # units.json does not list; regunits.all_units adds it the same way (r850: without it `game_mode_state` was undefined)
    for u in mine:
        if u.get("tu"):
            continue
        rel = "src/" + (u.get("compile_source") or u["source"])
        if (tree / rel).exists() and not any(p == rel for p, _m in out):
            out.append((rel, "regional"))
    return out


# --- compile + nm, cached by content ---------------------------------------------------------------------------------

_HASHES = {}


def file_hash(path):
    h = _HASHES.get(path)
    if h is None:
        try:
            h = hashlib.sha1(Path(path).read_bytes()).hexdigest()
        except OSError:
            h = ""
        _HASHES[path] = h
    return h


def game_flags(port, version, tree, consumer=None):
    """the port's GCC flags for a game source (portflags.json) and the decomp's include directories"""
    inc = ROOT / "build" / version / "include"
    return portflags.gcc_flags("aarch64", version, port=port, consumer=consumer) + ["-I", "include", "-I", str(inc)]


def port_flags(port, tree, version):
    """The port's NX_CFLAGS without the warnings: every directory with a header, libnx, the decomp headers."""
    dirs = sorted({str(Path(p).parent) for p in glob.glob(str(port / "src/**/*.h"), recursive=True)})
    dirs = [d for d in dirs if "/tools" not in d]
    f = portflags.nx_cflags() + ["-I", str(DEVKITPRO / "libnx/include"), "-I", str(DEVKITPRO / "portlibs/switch/include")]
    for d in dirs:
        f += ["-I", d]
    return f + ["-I", str(tree / "include"), "-I", str(ROOT / "build" / version / "include")]


def parse_nm(text):
    defs, undefs = [], []
    for line in text.splitlines():
        p = line.split()
        if len(p) < 2 or line.endswith(":"):
            continue
        if p[1] == "U":
            undefs.append(p[0])
        elif p[1] != "w" and p[1] != "v":      # an undefined weak reference does not fail the link
            size = int(p[-1], 16) if len(p) >= 4 else 0
            defs.append([p[0], p[1], size])
    return defs, undefs


def job_key(job):
    cwd, src = job["cwd"], job["src"]
    srcp = Path(src) if os.path.isabs(src) else Path(cwd) / src
    return hashlib.sha1("\0".join([TOOL_VERSION, job["gcc_id"], job["tag"], job["key_path"], " ".join(job["flags"])]).encode()
                        + b"\0" + srcp.read_bytes()).hexdigest()


def cache_entry(key):
    return CACHE / key[:2] / (key + ".json")


def cache_obj(key):
    return CACHE / key[:2] / (key + ".o")


def compile_nm(job):
    """job: dict(cwd, src (relative to cwd or absolute), flags, key_path, tag, gcc_id). Returns (result, from cache)."""
    cwd, src = job["cwd"], job["src"]
    key = job_key(job)
    entry = cache_entry(key)
    try:
        e = json.loads(entry.read_text())
        if all(file_hash(os.path.join(cwd, p)) == h for p, h in e["deps"]) and (not e["result"]["ok"] or cache_obj(key).exists()):
            return e["result"], True
    except (OSError, ValueError, KeyError):
        pass
    tmp = tempfile.mkdtemp(prefix="linkcheck_")
    try:
        o, d = os.path.join(tmp, "o.o"), os.path.join(tmp, "o.d")
        r = sh([GCC, *job["flags"], "-MMD", "-MF", d, "-c", src, "-o", o], cwd=cwd)
        if r.returncode != 0:
            errs = [ln for ln in r.stderr.splitlines() if "error" in ln][:6] or r.stderr.splitlines()[:6]
            res, deps = {"ok": False, "err": errs, "defs": [], "undefs": []}, [src]
        else:
            defs, undefs = parse_nm(sh([NM, "-P", "-g", o]).stdout)
            res = {"ok": True, "err": [], "defs": defs, "undefs": undefs}
            text = Path(d).read_text().replace("\\\n", " ")
            deps = text.split(":", 1)[1].split()
        if r.returncode == 0:
            # only a success is cached: a failure may come from a header another agent is editing, and its dependency
            # list is unknown, so nothing would ever invalidate it
            ent = {"deps": [[t, file_hash(os.path.join(cwd, t))] for t in deps], "result": res}
            entry.parent.mkdir(parents=True, exist_ok=True)
            tmp_o = cache_obj(key).with_suffix(f".{os.getpid()}.otmp")
            shutil.move(o, str(tmp_o))
            os.replace(tmp_o, cache_obj(key))
            t = entry.with_suffix(f".{os.getpid()}.tmp")
            t.write_text(json.dumps(ent))
            os.replace(t, entry)
        return res, False
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def gcc_identity():
    return sh([GCC, "--version"]).stdout.splitlines()[0]


def run_jobs(jobs, nproc, label):
    out, hits = {}, 0
    with concurrent.futures.ThreadPoolExecutor(max_workers=nproc) as ex:
        futs = {ex.submit(compile_nm, j): j["key_path"] for j in jobs}
        for n, f in enumerate(concurrent.futures.as_completed(futs), 1):
            res, hit = f.result()
            hits += hit
            out[futs[f]] = res
            if n % 500 == 0:
                print(f"linkcheck: {n}/{len(jobs)} {label}", file=sys.stderr)
    return out, hits


class Scan:
    """The compile + nm result of every source of one tree (and, for the includers, the dependency lists)."""

    def __init__(self, tree, version, port, probe, nproc, gcc_id):
        self.tree, self.version = tree, version
        replaced = set(getattr(probe, "PORT_REPLACED", {})) if probe else set()
        self.files = selection(tree, version, replaced)
        self.module = dict(self.files)
        flags = game_flags(port, version, tree)
        scratch = ROOT / ".fzgx/portable/linkcheck_frag"        # a stable path: the fragment dependencies hit the cache
        frag = fragment_files(tree, version, scratch)
        jobs = [dict(cwd=str(tree), src=f"src/{f}", flags=flags, key_path=f, tag=version, gcc_id=gcc_id)
                for f, _m in self.files]
        jobs += [dict(cwd=str(tree), src=p, flags=flags, key_path="frag/" + os.path.basename(p), tag=version, gcc_id=gcc_id)
                 for p, _m in frag]
        for p, m in frag:
            self.module["frag/" + os.path.basename(p)] = m
        self.keys = {j["key_path"]: job_key(j) for j in jobs}
        self.res, self.hits = run_jobs(jobs, nproc, f"{tree.name} sources")
        self.names = sorted(self.res)


def includers_of(scan, headers):
    """Sources whose cached dependency list holds one of `headers` (paths relative to the tree)."""
    want = {os.path.normpath(h) for h in headers}
    out = set()
    for f, _m in scan.files:
        try:
            e = json.loads(cache_entry(scan.keys[f]).read_text())
        except (OSError, ValueError):
            continue
        if any(os.path.normpath(p) in want for p, _h in e["deps"]):
            out.add(f)
    return out


# --- the port's side: whitelist from its sources ---------------------------------------------------------------------

def port_sources(port):
    """The port's NX_SRC + NX_GAME_SRC (its Makefile), or every src/{launcher,platform,compat} C file."""
    mk = (port / "Makefile").read_text() if (port / "Makefile").exists() else ""
    found = set()
    for var in ("NX_SRC", "NX_GAME_SRC"):
        m = re.search(rf"^{var}\s*:=((?:.*\\\n)*.*)$", mk, re.M)
        if m:
            body = m.group(1)
            found.update(re.findall(r"src/[\w/]+\.c", body))
            for w in re.findall(r"\$\(wildcard\s+([^)\s]+)\)", body):
                found.update(str(Path(p).relative_to(port)) for p in glob.glob(str(port / w)))
    found = {f for f in found if (port / f).exists()}
    if not found:
        for d in ("launcher", "platform", "compat"):
            found.update(str(Path(p).relative_to(port)) for p in glob.glob(str(port / "src" / d / "**/*.c"), recursive=True))
    return sorted(found)


def port_defs(port, tree, version, nproc, gcc_id):
    """(name -> port source, [sources that failed to compile], roots, objects) from nm of the port's own Switch objects: roots are
    the symbols the port's objects reference and no port object defines (what the archive link starts from)."""
    files = port_sources(port)
    flags = port_flags(port, tree, version)
    jobs = [dict(cwd=str(port), src=f, flags=flags, key_path="port:" + f, tag="port", gcc_id=gcc_id)
            for f in files]
    res, _ = run_jobs(jobs, nproc, "port sources")
    defs, failed, refs, objs = {}, [], set(), []
    for j in jobs:
        f, r = j["src"], res[j["key_path"]]
        if not r["ok"]:
            failed.append((f, r["err"][:2]))
            continue
        objs.append(str(cache_obj(job_key(j))))
        refs.update(r["undefs"])
        for name, t, _s in r["defs"]:
            if t in STRONG or t in WEAK or t == "C":
                defs.setdefault(name, f)
    return defs, failed, {n for n in refs if n not in defs}, objs


_LIBC = {}


def library_defs():
    """Symbols newlib, libm and libgcc define (the C library the Switch link pulls in)."""
    if _LIBC:
        return _LIBC
    libdir = Path(sh([GCC, "-print-file-name=libc.a"]).stdout.strip()).parent
    libgcc = Path(sh([GCC, "-print-libgcc-file-name"]).stdout.strip())
    for lib in (libdir / "libc.a", libdir / "libm.a", libgcc):
        if lib.exists():
            for line in sh([NM, "-P", "-g", "--defined-only", str(lib)]).stdout.splitlines():
                p = line.split()
                if len(p) >= 2 and not line.endswith(":") and p[1].upper() in "TDBRGSVWCI":
                    _LIBC[p[0]] = lib.name
    return _LIBC


# --- the real link ---------------------------------------------------------------------------------------------------

UNDEF_RE = re.compile(r"undefined reference to [`'](.+?)'")
MULTI_RE = re.compile(r"multiple definition of [`'](.+?)'")
MEMBER_RE = re.compile(r"\(([\w.]+__[\w.]+\.o|[\w.]+\.o)\)")


def real_link(scan, dropped, port_objs, port, scratch, res):
    """Link the port's objects and the decomp archive as the port's Makefile does (game_archive.py's selection and
    renames, libnx specs, --gc-sections) and read ld's errors: ([(kind, symbol, member or None)], log tail).
    The objects are the cached ones: nothing is compiled twice."""
    mem = scratch / "members"
    mem.mkdir()
    names, rows = [], []
    by_member = {}
    for f in sorted(res):
        r = res[f]
        if not r["ok"] or f in dropped:
            continue
        obj = cache_obj(scan.keys[f])
        member = f[:-2].replace("/", "__") + ".o"
        by_member[member] = f
        dst = mem / member
        ren = []
        used = {n for n, _t, _s in r["defs"]} | set(r["undefs"])
        if f == GAME_MAIN and "main" in used:
            ren.append("main=fzgx_game_main")
        if f.startswith("rel/"):
            ren += [f"{e}=fzgx_rel_{f.split('/')[1]}_{e}" for e in ENTRY_POINTS if e in used]
        if ren:
            cmd = [NM[:-2] + "objcopy"]
            for x in ren:
                cmd += ["--redefine-sym", x]
            sh(cmd + [str(obj), str(dst)])
        else:
            os.symlink(obj, dst)
        names.append(str(dst))
    rsp = scratch / "members.rsp"
    rsp.write_text("\n".join(names) + "\n")
    lib = scratch / "libgame.a"
    ra = sh([NM[:-2] + "ar", "rcs", str(lib), f"@{rsp}"])
    if ra.returncode:
        return [], ["ar failed: " + ra.stderr[-300:]], ra.returncode
    arch = portflags.nx_arch()
    elf = scratch / "game.elf"
    r = sh([GCC, f"-specs={DEVKITPRO}/libnx/switch.specs", "-g", *arch, *port_objs, str(lib),
            f"-L{DEVKITPRO}/libnx/lib", f"-L{DEVKITPRO}/portlibs/switch/lib", "-ldeko3d", "-lnx", "-lm", "-o", str(elf)])
    out, cur = [], None
    for line in r.stderr.splitlines():
        m = MEMBER_RE.search(line)
        if m:
            cur = m.group(1)
        elif "in function" in line and ".o" in line:
            cur = "port:" + os.path.basename(line.split(":")[0])
        u, d = UNDEF_RE.search(line), MULTI_RE.search(line)
        if u or d:
            out.append(("undef" if u else "dup", (u or d).group(1), by_member.get(cur, cur)))
    return out, [ln for ln in r.stderr.splitlines() if "undefined reference" not in ln][-12:], r.returncode


# --- the analysis ----------------------------------------------------------------------------------------------------

def config_names(tree):
    names = set()
    for p in [tree / "config/GFZE01/symbols.txt", *sorted((tree / "config/GFZE01").glob("*/symbols.txt"))]:
        for line in p.read_text(errors="replace").splitlines():
            m = re.match(r"(\S+) = ", line)
            if m:
                names.add(m.group(1))
    return names


def unit_owners(tree):
    owner = {}
    for u in json.loads((tree / "config/GFZE01/units.json").read_text()):
        src = u.get("tu") or u["source"]
        for s in u.get("symbols", []):
            owner.setdefault(s, (src, bool(u.get("asm"))))
    return owner


def analyse(scan, pdefs, roots, libc, ldnames, tree, ld=None):
    """Rows (dicts) of the link analysis of one Scan. See the module docstring for the classes."""
    res = scan.res
    rows = []

    def renamed(f, name):
        """The renames game_archive.py applies when it packs an object."""
        if f == GAME_MAIN and name == "main":
            return "fzgx_game_main"
        if f.startswith("rel/") and name in ENTRY_POINTS:
            return f"fzgx_rel_{f.split('/')[1]}_{name}"
        return name

    # port-dropped TUs: strong definitions that the port or newlib also provides
    dropped = {}
    for f, r in res.items():
        if f == GAME_MAIN or not r["ok"]:
            continue
        clash = sorted({n for n, t, _s in r["defs"] if t in STRONG and (n in pdefs or n in libc)})
        if clash:
            dropped[f] = clash
    for f, clash in sorted(dropped.items()):
        rows.append(dict(cls="L-dropped", rank="INFO" if f.startswith("dol/") else "MEDIUM", sym=clash[0], file=f,
                         cause="port_replaced", note=f"the port drops {f}: it defines " + ", ".join(clash[:6])
                         + (f" (+{len(clash) - 6})" if len(clash) > 6 else "")))
    linked = {f for f, r in res.items() if r["ok"] and f not in dropped}
    strong, common, weak = collections.defaultdict(list), collections.defaultdict(list), collections.defaultdict(list)
    undefs_of = {}
    for f in sorted(linked):
        undefs_of[f] = [renamed(f, n) for n in res[f]["undefs"]]
        for n, t, s in res[f]["defs"]:
            (strong if t in STRONG else common if t == "C" else weak)[renamed(f, n)].append((f, s))
    defined = set(strong) | set(common) | set(weak)
    dropped_defs = collections.defaultdict(list)
    for f in dropped:
        for n, t, _s in res[f]["defs"]:
            dropped_defs[n].append(f)

    # which linked TUs the archive link pulls: ld takes a member that defines a symbol still undefined, or one that
    # defines strongly a symbol that is only common so far
    pulled, seen, need = set(), set(), list(roots)
    work = []

    def pull(f):
        if f not in pulled:
            pulled.add(f)
            need.extend(undefs_of[f])
            work.append(f)
    while need or work:
        while need:
            n = need.pop()
            if n in seen:
                continue
            seen.add(n)
            if n in pdefs or n in libc:
                continue
            for f in {f for tbl in (strong, common, weak) for f, _s in tbl.get(n, [])}:
                pull(f)
        while work:
            f = work.pop()
            for n, t, _s in res[f]["defs"]:
                if t == "C":
                    for g, _z in strong.get(renamed(f, n), []) + weak.get(renamed(f, n), []):
                        pull(g)
    scan.pulled, scan.nlinked = pulled, len(linked)
    ld_undef, ld_dup = collections.defaultdict(set), collections.defaultdict(set)
    for kind, sym, f in ld or []:
        if kind == "undef" and PORT_SCRIPT_SYM.match(sym):
            continue
        (ld_undef if kind == "undef" else ld_dup)[sym].add(f)

    def reached(sym, f):
        """Does the real link (or, without it, the archive replay) hit this reference?"""
        return (f in ld_undef.get(sym, ())) if ld is not None else f in pulled

    # compile failures
    for f, r in sorted(res.items()):
        if not r["ok"]:
            # with the real link a failed source is only a risk (it hides its own references): MEDIUM unless ld misses a symbol
            rows.append(dict(cls="L-compile", rank="HIGH" if ld is None else "MEDIUM", sym="", file=f, cause="gcc_fail",
                             note=(r["err"] or ["?"])[0][:200]))
    failed = {f for f, r in res.items() if not r["ok"]}

    # undefined references
    owner, cfg = unit_owners(tree), config_names(tree)
    users = collections.defaultdict(set)
    for f in linked:
        for n in undefs_of[f]:
            if n not in defined and n not in LINKER_SYMBOLS:
                users[n].add(f)
    for n, fs in sorted(users.items()):
        if n in pdefs:
            rows.append(dict(cls="L-port", rank="INFO", sym=n, file="", cause="port", users=sorted(fs), note=pdefs[n]))
            continue
        if n in libc:
            rows.append(dict(cls="L-libc", rank="INFO", sym=n, file="", cause="libc", users=sorted(fs), note=libc[n]))
            continue
        own = owner.get(n)
        if n in dropped_defs:
            cause = "dropped_tu:" + dropped_defs[n][0]
        elif "__fzgx_offset_" in n:
            cause = "interior_offset"
        elif own and own[1]:
            cause = "asm_unit"
        elif own and own[0] in failed:
            cause = "failed_source:" + own[0]
        elif own and own[0] in res:
            cause = "owner_lacks:" + own[0]
        elif own:
            cause = "unit_not_compiled"
        elif n.startswith("fzgx_") or "fzgx_" in n and "primer" in n:
            cause = "fzgx_symbol"
        elif n in ldnames:
            cause = "linker_script"
        elif n in cfg:
            cause = "no_c"
        else:
            cause = "unknown"
        for f in sorted(fs):
            hit = reached(n, f)
            # latent inside dol/ is the SDK the port replaces on purpose: INFO; a latent game-code reference stays MEDIUM
            rows.append(dict(cls="L-undef", rank="HIGH" if hit else "INFO" if f.startswith("dol/") else "MEDIUM", sym=n, file=f, cause=cause,
                             gap=cause.split(":")[0] in GAP_CAUSES, note="" if hit else "latent: the link does not reach it"))
    if ld is not None:
        # whatever the object graph says, every symbol ld reports must show as a HIGH row (a member that does not map back to
        # a TU, a symbol the graph does not see): the raw member name is kept
        have = {r["sym"] for r in rows if r["cls"] == "L-undef" and r["rank"] == "HIGH"}
        for sym, fs in sorted(ld_undef.items()):
            if sym not in have:
                for f in sorted(x or "?" for x in fs):
                    rows.append(dict(cls="L-undef", rank="HIGH", sym=sym, file=f, cause="ld_only", gap=False,
                                     note="ld reports it; the object graph does not map it to a referencing TU"))

    # duplicate strong definitions, size conflicts
    for n, where in sorted(strong.items()):
        if len(where) > 1:
            files = sorted(f for f, _s in where)
            rank = ("HIGH" if n in ld_dup else "MEDIUM") if ld is not None else ("HIGH" if sum(f in pulled for f in files) > 1 else "MEDIUM")
            rows.append(dict(cls="L-dup", rank=rank, sym=n, file=files[0], cause="dup_pulled" if rank == "HIGH" else "dup",
                             files=files, note="defined in " + ", ".join(files[:5]) + (f" (+{len(files) - 5})" if len(files) > 5 else "")))
    if ld is not None:
        seen_dup = {r["sym"] for r in rows if r["cls"] == "L-dup" and r["rank"] == "HIGH"}
        for sym, fs in sorted(ld_dup.items()):
            if sym not in seen_dup:
                rows.append(dict(cls="L-dup", rank="HIGH", sym=sym, file=sorted(x or "?" for x in fs)[0], cause="ld_only",
                                 note="ld reports a multiple definition: " + ", ".join(sorted(x or "?" for x in fs)[:4])))
    for n, cw in sorted(common.items()):
        sizes = {s for _f, s in cw}
        sw = strong.get(n, [])
        if sw:
            big = max(sizes)
            if big > min(s for _f, s in sw):
                rows.append(dict(cls="L-size", rank="MEDIUM", sym=n, file=sorted(f for f, _s in cw)[0], cause="common_over_strong",
                                 note=f"common {big} bytes ({sorted(f for f, s in cw if s == big)[0]}) over a strong definition of "
                                      f"{min(s for _f, s in sw)} ({sorted(f for f, _s in sw)[0]})"))
        elif len(sizes) > 1:
            lo = min(sizes)
            rows.append(dict(cls="L-size", rank="MEDIUM", sym=n, file=sorted(f for f, s in cw if s == lo)[0], cause="common_sizes",
                             note="commons of " + "/".join(str(s) for s in sorted(sizes)) + " bytes in "
                             + ", ".join(sorted({f for f, _s in cw})[:4])))
    # every fzgx_* helper any decomp TU references (the dropped dol/ ones too): who provides it
    fz = collections.defaultdict(set)
    for f, r in res.items():
        for n in r["undefs"]:
            if n.startswith("fzgx_") and "__fzgx_offset_" not in n:
                fz[n].add(f)
    for n, fs in sorted(fz.items()):
        cause = "port" if n in pdefs else "decomp" if n in defined or n in dropped_defs else "not_provided"
        rows.append(dict(cls="L-fzgx", rank="INFO", sym=n, file="", cause=cause, users=sorted(fs),
                         note=(pdefs[n] if cause == "port" else "defined by no decomp TU nor the port" if cause == "not_provided"
                               else "defined by the decomp")))
    return rows


# --- output ----------------------------------------------------------------------------------------------------------

def row_key(r):
    return (r["cls"], r["sym"], r["file"])


def select_rows(rows, only_files):
    """--files: keep the rows about those sources (a referencing/defining/failing file), whole-tree otherwise."""
    if only_files is None:
        return rows
    out = []
    for r in rows:
        users = set(r.get("users", [])) | {r["file"]} | set(r.get("files", []))
        if users & only_files:
            out.append(r)
    return out


def print_rows(rows, show_all):
    by = collections.defaultdict(list)
    for r in rows:
        by[(r["rank"], r["cls"])].append(r)
    order = [("HIGH", "L-undef"), ("HIGH", "L-compile"), ("HIGH", "L-staged"), ("HIGH", "L-dup"), ("MEDIUM", "L-undef"),
             ("MEDIUM", "L-dup"), ("MEDIUM", "L-size"), ("MEDIUM", "L-dropped"), ("MEDIUM", "L-extsize")]
    for rank, cls in order:
        rs = by.get((rank, cls), [])
        if not rs:
            continue
        if cls in ("L-undef", "L-staged"):
            if rank == "MEDIUM":
                print("-- latent (referenced only by TUs the archive link does not pull today):")
            per = collections.defaultdict(list)
            for r in rs:
                per[(r["sym"], r["cause"])].append(r)
            actionable = sorted(((k, v) for k, v in per.items() if not v[0].get("gap")), key=lambda kv: kv[0])
            gaps = sorted(((k, v) for k, v in per.items() if v[0].get("gap")), key=lambda kv: kv[0])
            for title, items in (("", actionable), ("  [known retail-only gap]", gaps)):
                for (sym, cause), v in items:
                    fs = ", ".join(r["file"] for r in v[:4]) + (f" (+{len(v) - 4})" if len(v) > 4 else "")
                    extra = f" -> {v[0]['note']}" if v[0].get("note") and cls == "L-staged" else ""
                    print(f"{rank:6} {cls:9} {sym}  [{cause}]{title}  <- {fs}{extra}")
        else:
            for r in rs:
                print(f"{rank:6} {cls:9} {r['sym'] or '-'}  {r['file']}  {r['note']}")
    info = [r for r in rows if r["rank"] == "INFO"]
    if show_all:
        for r in info:
            u = r.get("users")
            print(f"INFO   {r['cls']:9} {r['sym']}  {r['note']}" + (f"  <- {len(u)} TU(s), e.g. {u[0]}" if u else ""))
    cnt = collections.Counter((r["rank"], r["cls"]) for r in rows)
    print("linkcheck: " + (", ".join(f"{k[0]} {k[1]} {v}" for k, v in sorted(cnt.items())) or "no finding"))


def json_rows(rows, show_all):
    """Stable rows for auditall.py: one per (class, symbol, file); no line numbers anywhere."""
    out = []
    for r in rows:
        if r["rank"] == "INFO" and not show_all:
            continue
        o = {k: r[k] for k in ("cls", "rank", "sym", "file", "cause") if k in r}
        o["gap"] = bool(r.get("gap"))
        o["note"] = r.get("note", "")
        if r.get("users"):
            o["users"] = r["users"]
        out.append(o)
    out.sort(key=lambda o: (o["rank"], o["cls"], o["sym"], o["file"]))
    return out


# --- trees: working tree, revision, index -----------------------------------------------------------------------------

def export_tree(rev_or_tree, scratch, name):
    """git archive of src include config into scratch/name; returns its path."""
    dst = scratch / name
    dst.mkdir(parents=True)
    p1 = subprocess.Popen(["git", "archive", rev_or_tree, "src", "include", "config"], cwd=ROOT, stdout=subprocess.PIPE)
    p2 = subprocess.run(["tar", "-x", "-C", str(dst)], stdin=p1.stdout)
    p1.stdout.close()
    if p1.wait() or p2.returncode:
        raise SystemExit(f"linkcheck: git archive {rev_or_tree} failed")
    return dst


def worktree_status():
    """path -> status letters of `git status --porcelain` (M modified, ?? untracked, A staged add...)."""
    out = {}
    for line in sh(["git", "status", "--porcelain", "-uall"], cwd=ROOT).stdout.splitlines():
        out[line[3:].strip()] = line[:2]
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0], formatter_class=argparse.RawTextHelpFormatter)
    ap.add_argument("--version", default="GFZE01", choices=VERSIONS)
    ap.add_argument("--files", nargs="*", default=None)
    ap.add_argument("positional", nargs="*", help="same as --files (auditall.py passes the files this way)")
    ap.add_argument("--staged", action="store_true")
    ap.add_argument("--rev")
    ap.add_argument("--tree")
    ap.add_argument("--extsize", action="store_true")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--fzgx", action="store_true", help="print only the fzgx_* helpers the decomp references, by provider")
    ap.add_argument("--jobs", type=int, default=max(2, (os.cpu_count() or 4) - 2))
    ap.add_argument("--json")
    ap.add_argument("--port")
    ap.add_argument("--causes", action="store_true")
    ap.add_argument("--no-ld", action="store_true", help="skip the real link: replay the archive selection from nm only")
    a = ap.parse_args()
    if a.positional:
        a.files = (a.files or []) + a.positional
    if a.causes:
        print(CAUSES)
        return 0
    port = port_dir(a.port)
    if port is None:
        raise SystemExit("linkcheck: the port checkout is missing (.fzgx/portable/port, FZGX_PORT or --port)")
    if not Path(GCC).exists():
        raise SystemExit(f"linkcheck: {GCC} not found (DEVKITPRO)")
    probe = load_probe_build(port)
    gcc_id = gcc_identity()
    scratch = Path(tempfile.mkdtemp(prefix="linkcheck_tree_"))
    try:
        return run(a, port, probe, gcc_id, scratch)
    finally:
        shutil.rmtree(scratch, ignore_errors=True)


def regional_name(f):
    """`frag/<unit>.c` (the Scan key of a generated PAL/JP fragment unit) -> the `*_regional.c` it was cut from, named as the other sources
    are (relative to src/): a row of a fragment is then a row of its TU, whatever the unit's name (r340)."""
    if not f.startswith("frag/"):
        return f
    here = str(Path(__file__).resolve().parent)
    if here not in sys.path:
        sys.path.insert(0, here)
    import regunits
    tu = regunits.unit_tu("/.fzgx/portable/linkcheck_frag/GFZP01/" + f[5:])
    return tu[4:] if tu else f


def canonical_rows(rows):
    """The rows with every fragment unit named by its TU (file, users, files), the rows that then repeat one another merged."""
    out, seen = [], set()
    for r in rows:
        r = dict(r)
        if r.get("file"):
            r["file"] = regional_name(r["file"])
        for k in ("users", "files"):
            if k in r:
                r[k] = sorted({regional_name(x) for x in r[k]})
        k = (r["cls"], r["rank"], r["sym"], r["file"], r.get("cause"), r.get("note"))
        if k not in seen:
            seen.add(k)
            out.append(r)
    return out


def tree_rows(tree, a, port, probe, gcc_id, scratch):
    """Scan one tree and analyse it. The whitelist and the linker script come from `tree` (the port's own sources are
    compiled against its headers)."""
    scan = Scan(tree, a.version, port, probe, a.jobs, gcc_id)
    pdefs, pfail, roots, pobjs = port_defs(port, tree, a.version, a.jobs, gcc_id)
    ldn = set(re.findall(r"^\s*(\w+)\s*=", (tree / "config/GFZE01/ldscript.tpl").read_text(), re.M))
    libc = library_defs()
    ld = None
    if not a.no_ld and not pfail:
        dropped = {f for f, r in scan.res.items() if f != GAME_MAIN and r["ok"] and any(
            t in STRONG and (n in pdefs or n in libc) for n, t, _s in r["defs"])}
        work = Path(tempfile.mkdtemp(prefix="link_", dir=scratch))
        ld, tail, rc = real_link(scan, dropped, pobjs, port, work, scan.res)
        if rc and not ld:
            print("linkcheck: the link failed without an undefined/duplicate symbol (see --no-ld to skip it):\n  "
                  + "\n  ".join(tail), file=sys.stderr)
            ld = None
    elif pfail and not a.no_ld:
        print("linkcheck: a port source does not compile: no real link, archive replay only", file=sys.stderr)
    rows = canonical_rows(analyse(scan, pdefs, roots, libc, ldn, tree, ld))
    scan.real_link = ld is not None
    for f, err in pfail:
        rows.append(dict(cls="L-port-compile", rank="INFO", sym="", file="port:" + f, cause="port_fail",
                         note=(err or ["?"])[0][:160]))
    return scan, rows


def run(a, port, probe, gcc_id, scratch):
    if a.tree:
        tree = Path(a.tree).resolve()
    elif a.rev:
        tree = export_tree(a.rev, scratch, "rev")
    elif a.staged:
        tid = sh(["git", "write-tree"], cwd=ROOT)
        if tid.returncode:
            raise SystemExit("linkcheck: git write-tree failed (unmerged paths?): " + tid.stderr.strip())
        tree = export_tree(tid.stdout.strip(), scratch, "index")
    else:
        tree = ROOT
    only = None
    if a.files:
        only = set()
    scan, rows = tree_rows(tree, a, port, probe, gcc_id, scratch)
    if a.files:
        heads = []
        for f in a.files:
            p = os.path.relpath(os.path.abspath(f), ROOT) if os.path.isabs(f) or os.path.exists(f) else f
            if p.endswith(".c") and p.startswith("src/"):
                only.add(p[4:])
            else:
                heads.append(p)
        if heads:
            only |= includers_of(scan, heads)
        if not only:
            print("linkcheck: 0 rows: none of the given files is a source of this build or included by one "
                  f"(version {a.version}; a *_regional.c file is not part of GFZE01)")
    rows = select_rows(rows, only)

    if a.staged:
        base = export_tree("HEAD", scratch, "head")
        _hs, hrows = tree_rows(base, a, port, probe, gcc_id, scratch)
        old = {row_key(r) for r in hrows}
        new = [r for r in rows if r["rank"] != "INFO" and row_key(r) not in old]
        wscan, wrows = tree_rows(ROOT, a, port, probe, gcc_id, scratch)
        wdef = collections.defaultdict(list)
        for f in wscan.res:
            for n, t, _s in wscan.res[f]["defs"]:
                if t in STRONG or t in WEAK or t == "C":
                    wdef[n].append(f)
        status = worktree_status()
        for r in new:
            if r["cls"] == "L-undef" and r["sym"] in wdef:
                d = wdef[r["sym"]][0]
                st = status.get("src/" + d, "")
                if st.strip():
                    r["cls"], r["cause"] = "L-staged", "defined_unstaged"
                    r["note"] = (f"defined in src/{d}, which is {'untracked' if st == '??' else 'changed in the working tree'} "
                                 f"(git status {st!r}) and not (fully) staged: stage it")
        rows = new
        print(f"linkcheck --staged: the index adds {len(new)} row(s) over HEAD ({len([r for r in hrows if r['rank'] != 'INFO'])} "
              f"already in HEAD, not listed)")
    elif a.rev or a.tree:
        print(f"linkcheck: tree {tree}")

    if a.extsize:
        j = scratch / "extsize.json"
        r = sh([sys.executable, str(ROOT / "tools/portable/extsize_audit.py"), "--json", str(j)], cwd=ROOT)
        if j.exists():
            for e in json.loads(j.read_text()):
                if a.files and not (set(e.get("tus", [])) & {"src/" + f for f in only} or e["file"] in a.files):
                    continue
                rows.append(dict(cls="L-extsize", rank="MEDIUM" if e["verdict"] in ("bad", "medium") else "INFO", sym=e["sym"],
                                 file=e["file"], cause=e["kind"], note=f"declared {e['declared']} ({e['dsize']}) defined "
                                 f"{e['defined']} ({e['defsize']}) {'; '.join(e['notes'])}"))
        else:
            print("linkcheck: extsize_audit failed: " + r.stderr[-300:], file=sys.stderr)

    if a.fzgx:
        for r in rows:
            if r["cls"] == "L-fzgx":
                print(f"{r['cause']:12} {r['sym']}  {r['note']}  <- {len(r['users'])} TU(s), e.g. {r['users'][0]}")
        return 0
    print_rows(rows, a.all)
    print(f"linkcheck: {len(scan.res)} sources ({scan.hits} from cache), {scan.nlinked} linked, "
          + ("real ld link" if scan.real_link else f"{len(scan.pulled)} pulled (archive replay, no ld)") + f", version {a.version}")
    if a.json:
        Path(a.json).write_text(json.dumps(json_rows(rows, a.all), indent=1) + "\n")
    # with --json (auditall.py) the rows are the result: a non-zero status would read as a failed audit
    return 0 if a.json else 1 if any(r["rank"] == "HIGH" for r in rows) else 0


if __name__ == "__main__":
    sys.exit(main())
