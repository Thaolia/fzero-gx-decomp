#!/usr/bin/env python3
"""Which definition of a name a file of the tree goes with, version by version (decl_audit, hdr_audit, lp64_audit), and the
small tree their `--selftest` cases run on.

The audits parse USA, PAL and JP files together (`--regional`), so a name with a definition per region has several. A file is
judged against the definition of a version that builds it: its own region's first, then the USA one (what the port links for a
name the region does not redefine), another region's only when nothing else defines it (no row disappears for lack of a
candidate). The version of a file comes from config/GFZE01/regional_fragments.json, not from its name (most JP files have no
`_jp`). PAL counts before JP for a file both build: the port ships PAL.

    pick = declpick.Picker()
    best = pick.best(candidates, ref_path, path_of)      # the candidates of the lowest rank, in their order
"""
import filecmp
import json
import os
import subprocess
import sys
import tempfile
from pathlib import Path

ORDER = ("GFZP01", "GFZJ01")
REGFRAG = ".fzgx/portable/regfrag/"


class Picker:
    """Paths are those the audits parse, relative to `root` or absolute: a generated fragment unit keeps its version directory
    (`_clang.rel` would turn it into the TU it was cut from, and lose it)."""

    def __init__(self, root=None):
        self.root = Path(root or os.getcwd()).resolve()
        config = self.root / "config/GFZE01"
        units = json.loads((config / "units.json").read_text()) if (config / "units.json").is_file() else []
        frags = config / "regional_fragments.json"
        self.usa = {"src/" + (u.get("tu") or u["source"]) for u in units if not u.get("asm")}
        self.listed = {}
        for e in json.loads(frags.read_text()) if frags.is_file() else []:
            # `source` of an entry with a `tu` is the name of a generated unit, not a file of the tree
            source = e.get("compile_source") or (None if e.get("tu") else e.get("source"))
            if source:
                self.listed.setdefault("src/" + source, set()).update(e.get("matching_for") or ORDER)
        self.memo = {}

    def versions(self, path):
        """The regions whose text `path` is, or None for a file of the USA build."""
        if path not in self.memo:
            p = str(path).replace("\\", "/")
            if p.startswith(str(self.root) + "/"):
                p = p[len(str(self.root)) + 1:]
            if p.startswith(REGFRAG):
                version, name = p[len(REGFRAG):].split("/", 1)
                here = self.root / p
                # a unit both regions compile with the same text is parsed once (regunits.dedupe_units)
                self.memo[path] = frozenset([version] + [v for v in ORDER if v != version and (self.root / REGFRAG / v / name).is_file()
                                                        and filecmp.cmp(here, self.root / REGFRAG / v / name, shallow=False)])
            else:
                found = None if p in self.usa else self.listed.get(p)
                self.memo[path] = frozenset(found) if found else None
        return self.memo[path]

    def rank(self, definition, reference):
        """0 for the definition a build of `reference` links, higher for a stand-in."""
        ref, d = self.versions(reference), self.versions(definition)
        if ref is None:                                             # a USA file
            return 0 if d is None else 1 + min(ORDER.index(v) for v in d if v in ORDER)
        mine = next((v for v in ORDER if v in ref), None)
        if d is not None and mine in d:
            return 0
        return 1 if d is None else 2

    def best(self, candidates, reference, path_of=lambda c: c):
        ranked = [(self.rank(path_of(c), reference), c) for c in candidates]
        low = min((r for r, _ in ranked), default=0)
        return [c for r, c in ranked if r == low]


# ---- the selftest tree ----------------------------------------------------------------------------------------------------

def mini_tree(root, usa, pal=None, jp=None, headers=None):
    """A decomp tree of a few files: `usa` / `pal` / `jp` are {path under src/: C text}, `headers` {path under include/: text}."""
    root = Path(root)
    (root / "config/GFZE01").mkdir(parents=True)
    (root / "include").mkdir()
    units = [dict(source=s, module="m", symbols=[], data="/data/" in s) for s in usa]
    frags = [dict(source=s, compile_source=s, module="m", symbols=[], matching_for=[v])
             for v, files in (("GFZP01", pal or {}), ("GFZJ01", jp or {})) for s in files]
    (root / "config/GFZE01/units.json").write_text(json.dumps(units))
    (root / "config/GFZE01/regional_fragments.json").write_text(json.dumps(frags))
    (root / "config/GFZE01/symbols.txt").write_text("")
    for base, files in (("src", {**usa, **(pal or {}), **(jp or {})}), ("include", headers or {})):
        for path, text in files.items():
            (root / base / path).parent.mkdir(parents=True, exist_ok=True)
            (root / base / path).write_text(text)


def run_on_tree(script, tree, *args):
    """The JSON rows of the audit `script` run on `tree` (its root is the working directory), with its own cache off."""
    env = dict(os.environ, FZGX_SCAN_CACHE="0", PYTHONDONTWRITEBYTECODE="1")
    env.pop("FZGX_SCAN_STATS", None)
    with tempfile.TemporaryDirectory(prefix="declpick_") as tmp:
        out = Path(tmp) / "rows.json"
        p = subprocess.run([sys.executable, str(script), *args, "--jobs", "1", "--json", str(out)], cwd=tree, env=env,
                           capture_output=True, text=True)
        if p.returncode or not out.is_file():
            raise SystemExit(f"selftest: {Path(script).name} failed on the mini tree (exit {p.returncode}):\n{p.stdout}{p.stderr}")
        return json.loads(out.read_text())


def report(tool, checks, failed):
    """Print the outcome of a selftest; checks: how many, failed: the messages."""
    for f in failed:
        print("FAIL " + f)
    print(f"{tool}: --selftest: {checks} checks, {len(failed)} failed")
    return 1 if failed else 0
