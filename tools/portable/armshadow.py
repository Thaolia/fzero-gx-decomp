#!/usr/bin/env python3
"""armshadow.py: a PAL/JP host build keeps a regional copy that only ANOTHER version builds, instead of its own `#ifdef VERSION_` arm.

  python3 tools/portable/armshadow.py [--check] [--all]

The port compiles a regional TU file whole and also the USA files that carry version arms (version_manifest.py, `arm_files`).
When both define a function and no unit of the version lists it, the port's game_archive.py keeps the fragment file and weakens the
arm: a block that exists only for JP (its matching_for) then silently replaces the PAL text of the USA file. Found twice (r920):
fn_1_138144 (PAL panel drawn with other constants) and fn_1_4B1D4 (PAL accented letters lost).

A row is printed when the two host bodies differ. --all also prints the identical ones; --check exits 1 when a row is left that
KNOWN does not clear. The fix is a guard in the regional copy (`#if !defined(VERSION_<V>) || defined(__MWERKS__)`).
"""
import argparse
import collections
import importlib.util
import json
import re
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent
sys.path.insert(0, str(HERE))
import twin_audit as T  # noqa: E402

VERSIONS = ("GFZP01", "GFZJ01")
# (version, function): why the two bodies, though different as text, do the same thing
KNOWN = {
    ("GFZP01", "fn_1_4DC20"): "font.c calls font_set_saved(v), which is `lbl_1_bss_4BB3C = v`: the fragment's statement",
    ("GFZP01", "fn_1_4DC6C"): "font.c calls font_set_saved(v), which is `lbl_1_bss_4BB3C = v`: the fragment's statement",
}


def manifest():
    spec = importlib.util.spec_from_file_location("version_manifest", HERE / "version_manifest.py")
    vm = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(vm)
    return vm


def arm_files(version):
    """The USA files with arms of `version` that the port compiles next to the regional ones: version_manifest.py's own list."""
    with tempfile.TemporaryDirectory() as tmp:
        out = Path(tmp) / "manifest.json"
        subprocess.run([sys.executable, str(HERE / "version_manifest.py"), "--version", version, "--out", str(out)], check=True,
                       capture_output=True)
        return {f["file"] for f in json.loads(out.read_text())["versions"][version].get("arm_files", [])}


def scan(version, vm, loaded):
    """[(function, kept files, weakened files, bodies differ)] of one version."""
    versions, units, frags = loaded
    owners = set()
    per_tu_all = collections.Counter(u["tu"] for u in units if u.get("tu"))
    files, arm = set(), arm_files(version)
    for u, frag in vm.selected(version, versions, units, frags):
        per_tu = collections.Counter({u["tu"]: 1}) if frag and u.get("tu") else per_tu_all
        files.add(vm.compile_file(u, per_tu)[0])
        owners.update(u.get("symbols", []))
    built = collections.defaultdict(set)         # (file, symbol) -> the versions whose fragments list it
    for fr in frags:
        for s in fr.get("symbols", []):
            built[(fr.get("tu") or fr["source"], s)].update(fr.get("matching_for") or VERSIONS + ("GFZE01",))
    defs = collections.defaultdict(dict)
    for rel in files | arm:
        p = ROOT / "src" / rel
        if not rel.endswith(".c") or not p.is_file():
            continue
        for u in T.top_level(T.host_view(T.strip_comments(p.read_text(errors="replace")), version)):
            if T.is_function_def(u) and not re.match(r"\s*(?:\w+\s+)*?static\b", u):
                body = [re.sub(r"\s+", " ", ln).strip() for ln in u.split("\n")]
                defs[T.unit_name(u)][rel] = [ln for ln in body if ln and ln != "FZGX_SC"]
    rows = []
    for name, by_file in sorted(defs.items()):
        if name in owners or len(by_file) < 2:
            continue
        keep = sorted(f for f in by_file if f not in arm and (f, name) in built and version not in built[(f, name)])
        lose = sorted(f for f in by_file if f in arm)
        if keep and lose:
            rows.append((name, keep, lose, any(by_file[k] != by_file[a] for k in keep for a in lose)))
    return rows


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--check", action="store_true", help="exit 1 when a differing row is left")
    ap.add_argument("--all", action="store_true", help="also print the rows whose bodies are identical or cleared")
    args = ap.parse_args()
    vm = manifest()
    loaded = vm.load()
    left = 0
    for version in VERSIONS:
        for name, keep, lose, differ in scan(version, vm, loaded):
            why = KNOWN.get((version, name)) if differ else "identical bodies"
            left += why is None
            if why is None or args.all:
                print(f"{version} {name}: keeps {', '.join(keep)} over {', '.join(lose)}" + (f"  [{why}]" if why else ""))
    print(f"armshadow: {left} row(s) where the version loses its own text")
    return 1 if args.check and left else 0


if __name__ == "__main__":
    sys.exit(main())
