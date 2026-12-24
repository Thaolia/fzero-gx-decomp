#!/usr/bin/env python3
"""regioncc.py: does every PAL / JP file of the decomp compile for the host and the PowerPC probe? (r900)

  python3 tools/portable/regioncc.py [--version GFZP01 GFZJ01] [--changed | --files F ...] [--all-units] [--jobs N]
                                     [--only gcc|ppc] [--codegen] [--tree DIR] [--list] [--json OUT] [--write-known] [--known FILE]

A PAL or JP source is often not a file the build compiles under that version's name: it is a fragment unit cut out of a
`*_regional.c` (or of a USA TU) by config/GFZE01/regional_fragments.json, a whole-file fragment, or a USA file with a
`VERSION_GFZJ01` arm. `gccone.sh src/x_jp.c` compiles with GFZE01's defines, `portcheck.py` compiles only what the change
reaches, so a Japanese-only error surfaced at the gate, after the MWCC compile and three builds (JP second pass: three
errors after 14 minutes). This compiles only the front ends, with no build: minutes, and it can run on its own.

Compiled, per version (GFZP01 and GFZJ01 by default):
  frag    every fragment unit selected for the version: generated units, `compile_source` and whole-file fragments
  whole   every TU that has a fragment of the version (`*_regional.c` or a USA TU), as ONE file: the way the port compiles
          it, all its blocks and prologues together
  unit    the files units.json selects for the version and the USA files with an arm for it (version_manifest.arm_files),
          but only those whose text, or a header they include, tests the version (--all-units: all of them)
with
  gcc     the port's AArch64 GCC flags (portflags.json), `-fsyntax-only` (--codegen: `-c -O2` as compile_game.py of the port, about
          15 times the CPU; only an error GCC finds while generating code needs it, and linkcheck.py compiles every file so)
  ppc     the 32-bit PowerPC clang probe (retail layout), as the ppc step of portcheck.py
Include path: include/, then build/<version>/include (the version's sdk_addresses.h: configure.py --version V first).

--changed     only what a source or header that differs from HEAD (or a new / edited fragment entry) reaches
--files F...  only what these sources / headers reach
--tree DIR    compile DIR/src with DIR/include (DIR/config/GFZE01 for the unit lists), e.g. `git archive REV src include
              config | tar -x -C DIR`; the port's headers and build/<version>/include stay this checkout's
  python3 tools/portable/regioncc.py --versions-of src/<file>.c    the versions gccone.sh compiles that file for

A failure listed in tools/portable/regioncc_known.json (version, compiler, source, message without line numbers) is
reported as `known` and does not fail; --write-known rewrites that file from this (whole, unfiltered) run, keeping the
`why` of a row already there. Exit status: 0 no new failure, 1 a new failure, 2 the check could not run.
"""
import argparse
import collections
import concurrent.futures
import importlib.util
import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parent))
import portflags  # noqa: E402
from fzgx import tufile  # noqa: E402

VERSIONS = ["GFZE01", "GFZP01", "GFZJ01"]
VERSION_TEST = re.compile(r"^\s*#\s*(?:el)?if.*\b(?:VERSION_(?:GFZ[EPJ]01|USA|PAL|JPN)|BUILD_VERSION)\b|\b(?:PAL|JP)_VALUE\s*\(", re.M)
INCLUDE = re.compile(r'^\s*#\s*include\s*["<]([^">]+)[">]', re.M)
DEVKITPRO = Path(os.environ.get("DEVKITPRO", "/opt/devkitpro"))
GCC = str(DEVKITPRO / "devkitA64/bin/aarch64-none-elf-gcc")
ERROR = re.compile(r"^(?P<file>[^\s:][^:]*):(?P<line>\d+):(?:\d+:)? (?:fatal )?error: (?P<msg>.*)$")


def manifest_module():
    spec = importlib.util.spec_from_file_location("fzgx_version_manifest", HERE / "version_manifest.py")
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


class Tree:
    """the sources of one tree: fragment entries, include graph"""

    def __init__(self, top):
        self.top = top
        self.frags = json.loads((top / "config/GFZE01/regional_fragments.json").read_text())
        self.units = json.loads((top / "config/GFZE01/units.json").read_text())
        self._text, self._reach, self._tu = {}, {}, {}

    def text(self, rel):
        if rel not in self._text:
            p = self.top / rel
            self._text[rel] = p.read_text(errors="replace") if p.is_file() else None
        return self._text[rel]

    def reach(self, rel):
        """rel and every file of the tree it includes, transitively (a text scan: the include's directory, include/, src/)"""
        if rel not in self._reach:
            seen, todo = set(), [rel]
            while todo:
                f = todo.pop()
                t = self.text(f)
                if f in seen or t is None:
                    continue
                seen.add(f)
                for inc in INCLUDE.findall(t):
                    for base in (os.path.dirname(f), "include", "src"):
                        p = os.path.normpath(os.path.join(base, inc))
                        if self.text(p) is not None:
                            todo.append(p)
                            break
            self._reach[rel] = seen
        return self._reach[rel]

    def versioned(self, rel):
        return any(VERSION_TEST.search(self.text(f)) for f in self.reach(rel))

    def tu(self, rel):
        if rel not in self._tu:
            self._tu[rel] = tufile.parse(self.text(rel))
        return self._tu[rel]


def items_of(tree, version, all_units, scratch):
    """[(kind, source relative to the tree, unit path to compile, label)] of one version"""
    mine = [u for u in tree.frags if version in u.get("matching_for", [])]
    out, seen = [], set()

    def add(kind, source, path=None, label=None):
        key = (kind, source, label)
        if key not in seen:
            seen.add(key)
            out.append((kind, source, path or str(tree.top / source), label or source))

    gen = scratch / version
    gen.mkdir(parents=True, exist_ok=True)
    for u in mine:
        if u.get("compile_source"):
            add("frag", "src/" + u["compile_source"])
        elif not u.get("tu"):
            add("frag", "src/" + u["source"])
        else:
            tu = "src/" + u["tu"]
            name = Path(u["tu"]).stem + "__" + Path(u["source"]).name
            dst = gen / name
            dst.write_text(tufile.units_gen_text(tree.tu(tu), u["symbols"]))
            add("frag", tu, str(dst), f"{tu} [{name}]")
            add("whole", tu)        # the port compiles the TU as one file, whatever its name
    vm = manifest_module()
    versions = vm.versions_of_configure()
    per_tu = collections.Counter(u["tu"] for u in tree.units if u.get("tu"))
    base = []
    for u in tree.units:
        if not u.get("asm") and vm.unit_matches(u, version, versions):
            base.append("src/" + vm.compile_file(u, per_tu)[0])
    # the USA files the port compiles with this version's defines because they carry an arm for it
    vm.ROOT = tree.top
    built = {u.get("compile_source") or u.get("tu") or u["source"] for u, _f in vm.selected(version, versions, tree.units, tree.frags)}
    base += ["src/" + r["file"] for r in vm.arm_files(version, versions, tree.units, tree.frags, per_tu, built)]
    have = {s for k, s, _p, _l in out}
    for source in base:
        if source.endswith(".c") and tree.text(source) is not None and source not in have and (all_units or tree.versioned(source)):
            add("unit", source)
    return out


def head_file(rel):
    r = subprocess.run(["git", "show", "HEAD:" + rel], cwd=ROOT, capture_output=True, text=True, errors="replace")
    return r.stdout if r.returncode == 0 else None


def changed_files():
    out = []
    for cmd in (["git", "diff", "--name-only", "HEAD", "--", "src", "include"],
                ["git", "ls-files", "-o", "--exclude-standard", "--", "src", "include"]):
        out += subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, check=True).stdout.split()
    return sorted(set(out))


def new_entries(tree):
    """the fragment entries that HEAD does not have (new, or edited): a change that touches no .c file"""
    old = head_file("config/GFZE01/regional_fragments.json")
    old = {json.dumps(u, sort_keys=True) for u in json.loads(old)} if old else set()
    out = set()
    for u in tree.frags:
        if json.dumps(u, sort_keys=True) not in old:
            out.add("src/" + (u.get("compile_source") or u.get("tu") or u["source"]))
    return out


def norm(msg):
    return re.sub(r"\s+", " ", re.sub(r"\b[\w./+-]+\.[ch]:\d+(:\d+)?", "<loc>", msg)).strip()


def compile_item(job):
    tree, version, comp, item, flags = job
    kind, source, path, label = item
    cmd = [*flags, path]
    r = subprocess.run(cmd, cwd=tree.top, capture_output=True, text=True, errors="replace")
    if not r.returncode:
        return None
    errs = [m for m in map(ERROR.match, r.stderr.splitlines()) if m]
    msg = errs[0]["msg"] if errs else (r.stderr.strip().splitlines() or ["?"])[0]
    where = "?"
    if errs:
        f = errs[0]["file"]
        f = os.path.basename(f) if "/regioncc_" in f else os.path.relpath(f, tree.top) if os.path.isabs(f) else f
        where = f"{f}:{errs[0]['line']}"
    return dict(version=version, compiler=comp, kind=kind, source=source, unit=label, where=where, msg=norm(msg))


def key_of(f):
    return (f["version"], f["compiler"], f["source"], f["msg"])


def versions_of(rel):
    """the versions whose defines a plain (not `*_regional.c`) source is compiled with: GFZE01 when units.json builds it, and every version
    of a whole-file or `compile_source` fragment that names it; GFZE01 when nothing does (a header's includer, a new file)"""
    frags = json.loads((ROOT / "config/GFZE01/regional_fragments.json").read_text())
    units = json.loads((ROOT / "config/GFZE01/units.json").read_text())
    out = set()
    for u in frags:
        if rel == u.get("compile_source") or (not u.get("tu") and rel == u["source"]):
            out.update(u.get("matching_for", []))
    if any(rel == (u.get("tu") or u["source"]) for u in units):
        out.add("GFZE01")
    return sorted(out or {"GFZE01"}, key=VERSIONS.index)


def main():
    if sys.argv[1:2] == ["--versions-of"] and len(sys.argv) == 3:        # what gccone.sh asks
        print(" ".join(versions_of(sys.argv[2].removeprefix("src/"))))
        return 0
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--version", nargs="+", default=["GFZP01", "GFZJ01"], choices=VERSIONS[1:])
    ap.add_argument("--changed", action="store_true")
    ap.add_argument("--files", nargs="+")
    ap.add_argument("--all-units", action="store_true")
    ap.add_argument("--only", choices=["gcc", "ppc"])
    ap.add_argument("--codegen", action="store_true")
    ap.add_argument("--jobs", type=int, default=min(8, os.cpu_count() or 4))
    ap.add_argument("--tree")
    ap.add_argument("--list", action="store_true", help="print what would be compiled and stop")
    ap.add_argument("--json")
    ap.add_argument("--known", default=str(HERE / "regioncc_known.json"))
    ap.add_argument("--write-known", action="store_true")
    a = ap.parse_args()
    top = Path(a.tree).resolve() if a.tree else ROOT
    port = Path(os.environ.get("FZGX_PORT") or ROOT / ".fzgx/portable/port").resolve()
    if not (port / "src/compat/mwcc_intrinsics.h").exists():
        print("regioncc: the port checkout is missing (.fzgx/portable/port or FZGX_PORT)", file=sys.stderr)
        return 2
    for v in a.version:
        if not (ROOT / "build" / v / "include/sdk_addresses.h").exists():
            print(f"regioncc: build/{v}/include/sdk_addresses.h is missing: run configure.py --version {v} first", file=sys.stderr)
            return 2
    missing = [t for t in (GCC, "clang") if not (Path(t).exists() or any((Path(d) / t).exists() for d in os.environ["PATH"].split(":")))]
    if missing:
        print("regioncc: missing compiler " + ", ".join(missing), file=sys.stderr)
        return 2
    if a.write_known and (a.changed or a.files or a.only or a.tree):
        print("regioncc: --write-known needs a whole run (no --changed / --files / --only / --tree)", file=sys.stderr)
        return 2
    tree = Tree(top)
    want = None
    if a.changed or a.files:
        files = [os.path.relpath(os.path.abspath(f), ROOT) for f in a.files] if a.files else changed_files()
        want = set(files)
        entries = new_entries(tree) if a.changed else set()
    with tempfile.TemporaryDirectory(prefix="regioncc_") as td:
        jobs, counts = [], {}
        for v in a.version:
            items = items_of(tree, v, a.all_units, Path(td))
            if want is not None:
                items = [i for i in items if i[1] in entries or want & tree.reach(i[1])]
            counts[v] = {k: sum(i[0] == k for i in items) for k in ("frag", "whole", "unit")}
            if a.list:
                for kind, _s, _p, label in items:
                    print(v, kind, label)
                continue
            inc = ["-I", "include", "-I", str(ROOT / "build" / v / "include")]
            gcc = [GCC, *portflags.gcc_flags("aarch64", v, port=port), *inc,
                   *(["-c", "-o", os.devnull] if a.codegen else ["-fsyntax-only"])]
            ppc = ["clang", *portflags.probe32(), *inc, "-I", str(port / "build/probe/include"),
                   *portflags.version_defines(v, declspec=False)]
            for comp, flags in (("gcc", gcc), ("ppc", ppc)):
                if a.only in (None, comp):
                    jobs += [(tree, v, comp, i, flags) for i in items]
        if a.list:
            return 0
        with concurrent.futures.ThreadPoolExecutor(max_workers=a.jobs) as ex:
            fails = []
            for n, f in enumerate(ex.map(compile_item, jobs), 1):
                if f:
                    fails.append(f)
                if n % 500 == 0:
                    print(f"regioncc: {n}/{len(jobs)} compiles", file=sys.stderr, flush=True)
    known = json.loads(Path(a.known).read_text())["rows"] if Path(a.known).exists() else []
    why = {(k["version"], k["compiler"], k["source"], k["msg"]): k.get("why", "") for k in known}
    fails.sort(key=lambda f: (key_of(f), f["unit"]))
    new = [f for f in fails if key_of(f) not in why]
    shown = set()
    for f in fails:
        if key_of(f) in shown:
            continue
        shown.add(key_of(f))
        n = sum(key_of(g) == key_of(f) for g in fails)
        tag = "FAIL " if key_of(f) not in why else "known"
        print(f"{tag} {f['version']} {f['compiler']} {f['unit']}: {f['where']}: {f['msg']}" + (f"  (+{n - 1} more unit(s))" if n > 1 else ""))
    if a.write_known:
        rows = [dict(version=k[0], compiler=k[1], source=k[2], msg=k[3], why=why.get(k, "")) for k in sorted({key_of(f) for f in fails})]
        Path(a.known).write_text(json.dumps({"_doc": "regioncc.py failures accepted: (version, compiler, source, message); `why` says why each stays",
                                             "rows": rows}, indent=1) + "\n")
    if a.json:
        Path(a.json).write_text(json.dumps(fails, indent=1) + "\n")
    for v, c in counts.items():
        print(f"regioncc: {v}: {c['frag']} fragment unit(s), {c['whole']} whole TU(s), {c['unit']} unit file(s)")
    newkeys = {key_of(f) for f in new}
    print(f"regioncc: {len(jobs)} compile(s), {len(newkeys)} new failure(s), {len(shown) - len(newkeys)} known")
    return 1 if new else 0


if __name__ == "__main__":
    sys.exit(main())
