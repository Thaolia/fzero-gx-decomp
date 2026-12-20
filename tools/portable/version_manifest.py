#!/usr/bin/env python3
"""Per-version manifest of the game code: what a port must compile to build one region (r810).

The decomp builds three versions from one source tree (configure.py: GFZE01 USA, GFZP01 PAL, GFZJ01 JP). USA
(`config/GFZE01/units.json`) lists every unit; PAL and JP build only the units that match them (`matching_for`,
default every version) plus the regional fragments (`config/GFZE01/regional_fragments.json`), and the rest of
their code is the retail object. A port that wants one NRO for several regions needs, for each version, the
list of C files to compile, the defines, the SDK address table and the share of the game that this list covers.
This tool prints and writes exactly that, with configure.py's own selection rules (`version_units`,
`unit_matches`), so it cannot drift from what the decomp links.

    python3 tools/portable/version_manifest.py                  summary table + checks (exit 1 on a problem)
    python3 tools/portable/version_manifest.py --out FILE       also write the manifest as JSON
    python3 tools/portable/version_manifest.py --version GFZP01 only these versions (repeatable)
    python3 tools/portable/version_manifest.py --unverified GFZP01   USA files with no code for that version, by module

Manifest, per version:
  defines         ["-DBUILD_VERSION=<index>", "-DVERSION_<ID>"] as configure.py passes them
  ldscript        config/<ID>/ldscript.tpl (the SDK absolute addresses: sdk_addresses.h is generated from it)
  config          config/<ID>/config.yml; modules: name, object, hash (the dtk module list, DOL first)
  disc_here       orig/<ID> exists in this checkout (the version can be rebuilt and verified here)
  files           one row per C file the version compiles: file (relative to src/), module, kind
                  (data / unit / collapsed / tu_whole / tu_split / asm), fragment (a regional copy), units, functions
  arm_files       USA translation units that carry arms for this version (`#ifdef VERSION_<ID>`) but are not built for it: the port compiles them with
                  `defines` instead of the USA fallback object (not counted in coverage / totals)
  coverage        per module: functions the version builds from C, functions of USA, share

What it does NOT say: a USA-only unit is "not verified for that version", not "different": the decomp has not
compared it with that version's retail bytes (that is `configure.py --version V` with the unit marked
`matching_for`). The share is therefore the verified part of the game, the number that a region build is
limited by today.
"""
import argparse
import collections
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
CANONICAL = "GFZE01"


def versions_of_configure():
    """VERSIONS of configure.py (not imported: it has side effects)."""
    text = (ROOT / "configure.py").read_text()
    block = re.search(r"^VERSIONS = \[(.*?)\]", text, re.M | re.S).group(1)
    return re.findall(r'"(GFZ[A-Z0-9]+)"', block)


def unit_matches(u, version, versions):
    return u.get("status") == "matching" and version in u.get("matching_for", versions)


def load():
    versions = versions_of_configure()
    units = json.loads((ROOT / "config" / CANONICAL / "units.json").read_text())
    frags = json.loads((ROOT / "config" / CANONICAL / "regional_fragments.json").read_text())
    return versions, units, frags


def compile_file(u, per_tu):
    """The C file the port compiles for a unit (unit_sources of the port's probe_build.py, plus fragments)."""
    if u.get("asm"):
        return u["source"], "asm"
    if u.get("compile_source"):
        return u["compile_source"], "unit"
    if u.get("tu"):
        return u["tu"], ("tu_whole" if per_tu[u["tu"]] == 1 and u.get("collapsed") else "tu_split")
    return u["source"], "data" if u.get("data") else ("collapsed" if u.get("collapsed") else "unit")


def selected(version, versions, units, frags):
    if version == CANONICAL:
        return [(u, False) for u in units if u.get("status") == "matching"]
    out = [(u, False) for u in units if unit_matches(u, version, versions)]
    out += [(u, True) for u in frags if unit_matches(u, version, versions)]
    return out


VERSION_NAMES = {"GFZE01": "USA", "GFZP01": "PAL", "GFZJ01": "JPN"}


def arm_files(version, versions, units, frags, per_tu, compiled):
    """The USA translation units that are not built for `version` (the retail object is linked instead, so the port would take the USA object as
    the fallback) but whose C text carries arms for it (`VERSION_<ID>` or `VERSION_<PAL|JPN>`, e.g. the GX library or the PAL title code written
    under `#ifdef VERSION_GFZP01`). The port compiles these with the version's defines (`defines`) instead of falling back to the USA object, or
    the arms never reach its link. Not part of `files`: they are not matching for the version, so `coverage` and `totals` do not count them."""
    pat = re.compile(r"\bVERSION_(%s|%s)\b" % (version, VERSION_NAMES.get(version, version)))
    chosen = {(u["module"], compile_file(u, per_tu)[0]) for u, _ in selected(version, versions, units, frags)}
    rows = collections.OrderedDict()
    for u in units:
        if u.get("status") != "matching":
            continue
        f, kind = compile_file(u, per_tu)
        if kind == "asm" or (u["module"], f) in chosen or f in compiled:
            continue
        path = ROOT / "src" / f
        if not path.exists():
            continue
        n = len(pat.findall(path.read_text(errors="replace")))
        if n:
            rows[(u["module"], f)] = {"file": f, "module": u["module"], "kind": kind, "arms": n}
    return sorted(rows.values(), key=lambda r: (r["module"], r["file"]))


def build(versions, units, frags):
    per_tu_all = collections.Counter(u["tu"] for u in units if u.get("tu"))
    usa_funcs = collections.Counter()
    for u in units:
        usa_funcs[u["module"]] += len(u.get("symbols", []))
    manifest = {"canonical": CANONICAL, "versions": {}}
    problems = []
    for v in versions:
        rows = collections.OrderedDict()
        for u, frag in selected(v, versions, units, frags):
            per_tu = per_tu_all
            if frag and u.get("tu"):
                per_tu = collections.Counter({u["tu"]: 1})
            f, kind = compile_file(u, per_tu)
            r = rows.setdefault((u["module"], f), {"file": f, "module": u["module"], "kind": kind,
                                                    "fragment": frag, "units": 0, "functions": 0})
            r["units"] += 1
            r["functions"] += len(u.get("symbols", []))
            if kind != "asm" and not (ROOT / "src" / f).exists():
                problems.append("%s: %s (unit %s) is not under src/" % (v, f, u["source"]))
        files = sorted(rows.values(), key=lambda r: (r["module"], r["file"]))
        cov = collections.OrderedDict()
        for m in sorted(usa_funcs):
            got = sum(r["functions"] for r in files if r["module"] == m)
            cov[m] = {"functions": got, "usa_functions": usa_funcs[m],
                      "share": round(got / usa_funcs[m], 4) if usa_funcs[m] else None}
        cfg = ROOT / "config" / v / "config.yml"
        mods = []
        try:
            import yaml
            c = yaml.safe_load(cfg.read_text())
            mods = [{"name": "main", "object": c.get("object"), "hash": c.get("hash")}] + \
                   [{"name": m["name"], "object": m.get("object"), "hash": m.get("hash")} for m in c.get("modules", [])]
        except Exception as e:  # noqa: BLE001
            problems.append("%s: %s unreadable (%s)" % (v, cfg.relative_to(ROOT), e))
        if not (ROOT / "config" / v / "ldscript.tpl").exists():
            problems.append("%s: config/%s/ldscript.tpl is missing" % (v, v))
        arm_rows = arm_files(v, versions, units, frags, per_tu_all, {r["file"] for r in files}) if v != CANONICAL else []
        manifest["versions"][v] = {
            "index": versions.index(v),
            "defines": ["-DBUILD_VERSION=%d" % versions.index(v), "-DVERSION_%s" % v],
            "ldscript": "config/%s/ldscript.tpl" % v,
            "config": "config/%s/config.yml" % v,
            "modules": mods,
            "disc_here": (ROOT / "orig" / v).exists(),
            "files": files,
            "arm_files": arm_rows,
            "coverage": cov,
            "totals": {"files": len(files), "units": sum(r["units"] for r in files),
                       "functions": sum(r["functions"] for r in files),
                       "usa_functions": sum(usa_funcs.values())},
        }
    return manifest, problems


def summary(manifest):
    out = []
    for v, d in manifest["versions"].items():
        t = d["totals"]
        out.append("%s (index %d, %s, disc here: %s): %d files, %d units, %d of %d USA functions (%.1f%%)" % (
            v, d["index"], " ".join(d["defines"]), "yes" if d["disc_here"] else "NO", t["files"], t["units"],
            t["functions"], t["usa_functions"], 100.0 * t["functions"] / t["usa_functions"]))
        if d.get("arm_files"):
            out.append("  arm files (USA units with %s arms, not built for it; compile them with its defines): %d" % (v, len(d["arm_files"])))
        frag = sum(1 for r in d["files"] if r["fragment"])
        if frag:
            out.append("  regional fragment files: %d" % frag)
        for m, c in d["coverage"].items():
            if c["usa_functions"]:
                out.append("  %-13s %5d / %5d  %5.1f%%" % (m, c["functions"], c["usa_functions"], 100.0 * c["share"]))
    return "\n".join(out)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--version", action="append", help="only this version (repeatable); default all")
    ap.add_argument("--out", help="write the manifest as JSON")
    ap.add_argument("--unverified", metavar="VERSION", help="print the USA files that have no code for VERSION")
    a = ap.parse_args()
    versions, units, frags = load()
    manifest, problems = build(versions, units, frags)
    if a.version:
        for v in a.version:
            if v not in manifest["versions"]:
                sys.exit("unknown version %s (known: %s)" % (v, ", ".join(versions)))
        manifest["versions"] = {v: d for v, d in manifest["versions"].items() if v in a.version}
    if a.unverified:
        have = {(r["module"], r["file"]) for r in manifest["versions"][a.unverified]["files"]} \
            if a.unverified in manifest["versions"] else set()
        usa = collections.OrderedDict()
        per_tu = collections.Counter(u["tu"] for u in units if u.get("tu"))
        for u in units:
            f, kind = compile_file(u, per_tu)
            if (u["module"], f) in have:
                continue
            usa.setdefault((u["module"], f), 0)
            usa[(u["module"], f)] += len(u.get("symbols", []))
        by = collections.Counter()
        for (m, f), n in usa.items():
            by[m] += n
        for m, n in sorted(by.items()):
            print("%-13s %6d USA functions in files with no %s code" % (m, n, a.unverified))
        return 0
    if a.out:
        Path(a.out).write_text(json.dumps(manifest, indent=1, ensure_ascii=False) + "\n")
    print(summary(manifest))
    for p in problems:
        print("PROBLEM:", p)
    print("version_manifest: %d version(s), %d problem(s)" % (len(manifest["versions"]), len(problems)))
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
