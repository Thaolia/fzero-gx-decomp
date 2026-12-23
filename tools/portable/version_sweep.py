#!/usr/bin/env python3
"""Sweep: how much of the USA-only code would match another version's retail bytes if it were compiled for it (r810, lot 16).

The decomp builds GFZP01 (PAL) and GFZJ01 (JP) from the USA sources, but only the units that were *verified* there
(`matching_for` of config/GFZE01/units.json, plus the regional fragments); the rest of the version links its retail objects.
A USA-only unit is "not verified for that version", not "different". This tool measures it: every USA unit that is not selected for
the version is made selected in a WORK COPY, compiled with `-DVERSION_<ID>`, and compared with the retail object of the same range.

    python3 tools/portable/version_sweep.py all      [--version GFZP01] [--out DIR] [--jobs N]   everything below, then the tables
    python3 tools/portable/version_sweep.py plan     placeable candidates          -> OUT/plan.json
    python3 tools/portable/version_sweep.py enable   units.json = base + the version on every placeable candidate [--only FILE.json]
    python3 tools/portable/version_sweep.py build    configure + dtk split + ninja -k 0 of every object   -> OUT/build.json
    python3 tools/portable/version_sweep.py report   objdiff per unit and function, causes        -> OUT/sweep.json, matching.json, renames.json
    python3 tools/portable/version_sweep.py verify   the gate of the decomp on the objdiff matches: split, link, `16 files OK`  -> OUT/verified.json
    python3 tools/portable/version_sweep.py finalize [--matching FILE.json]   units.json = base + the version on OUT/verified.json only
    python3 tools/portable/version_sweep.py tables   the tables again from the files above

Run it from the root of a WORK COPY (`tools/portable/mkworkcopy.sh DIR --link-base`, at `nice -n 15`): `enable` rewrites
config/GFZE01/units.json and `build` / `verify` run configure.py, dtk and ninja there, so the tool refuses a tree without
`.fzgx/workcopy`. `--out DIR` (default `.fzgx/portable/sweep`) keeps the stage files: `units.base.json` (units.json before `enable`; the
USA unit list every stage reads), `plan.json` / `plan.sweep.json`, `build.json`, `sweep.json` (one row per candidate), `matching.json`
(100 % by objdiff), `verified.json` (also linked: the units `finalize` writes), `split_dropped.json` / `link_dropped.json` (units dtk or the
link refused, with the message), `renames.json`, `szprobe/` (dtk's analysis of the version: symbol sizes), the logs. The tool never
writes outside OUT, units.json and the build tree of the work copy (the version's `config/` files are only read).

Stages
  plan      candidates = units with status "matching" whose `matching_for` does not name the version, minus asm units (their `.s` is the
            USA split copied into src/: USA code, not a source that can be compiled for another version). For each one, with
            configure.py's own rule (`render_version_config`, reimplemented here; configure.py is not imported): the split lines of
            the unit's source in config/GFZE01/**/splits.txt are moved by the address delta of the symbols both versions name in the
            range. PLACEABLE = every line has exactly one delta and no moved edge cuts a symbol of the version (sizes from `szprobe`,
            dtk's own analysis: config/<V>/**/symbols.txt gives the size of few functions). Otherwise the reason is `noname` (no symbol of the
            range is named in config/<V>/**/symbols.txt: nothing to anchor the move on), `size` (a function of the range has another
            size there, or an edge cuts one: the unit cannot match as a whole, it is a regional fragment), `shift` (the named symbols
            move by different amounts), `malformed` (splits.txt has two headers in one block: configure.py would exit), `nosplit`,
            `covered` (the moved range overlaps one that a selected unit or fragment owns), `asm`. Then `split` and `link` (below).
  enable    adds the version to `matching_for` of every placeable candidate in units.json (all three versions: the key is dropped).
  build     `configure.py --version V`, `ninja build/V/config.json` (the dtk split of the version's retail files with the enabled
            units; a unit whose split dtk refuses is dropped, reason `split`, and the split runs again: a range that cuts a function
            dtk detected, an 8-byte gap between two data splits, an unaligned edge), then `ninja -k 0` on every compiled object of
            objdiff.json (a compile error is a result: first error line kept).
  report    `objdiff-cli report generate` over the build's objdiff.json: per unit and per function percent. A unit MATCHES at 100 %
            when objdiff says `complete` and every section and function is 100 (relocations compared as objdiff does). Cause of a
            non-matching unit, from the rows of `objdiff-cli diff` of each of its functions below 100 %: `insn` (an opcode differs or
            a row is inserted: real code difference), `reg` (same opcode, registers / immediates / branch targets differ),
            `reloc-addend` (a relocation row whose names agree but an offset differs: the version's data layout), `reloc-name` (only
            symbol names differ: the version's symbol is named otherwise, a naming job for config/<V>, not a code difference),
            `missing` (function absent), `data` (a data section below 100 %), `compile` (no object). `renames.json` maps each of our
            symbol names to the names the version's object has at the same operand.
  verify    the decomp's own gate for the units that match by objdiff: only they are enabled, dtk splits, the version links and
            `dtk shasum` (`ninja build/V/ok`: `16 files OK`). `verified.json` is the survivors: a verified LOWER BOUND, because part
            of what is dropped is predicted, not link-tested one by one. Dropped units carry their reason in `link_dropped.json`:
              static (before the first link, `layout:` and `symbol ... is not defined by the compiled object`): a section of the
                compiled object has another size or a stricter alignment than the retail object dtk split for the range
                (conservative: a size that differs by trailing padding is flagged too), or a symbol the version has inside the
                range is not defined by the object. `--no-layout` skips the first check and lets the hash decide (slow: halving);
              nm-predicted (`undefined X (no module defines it)`): when a link error shows that a compiled object leaves a symbol
                undefined, every other enabled unit with an undefined symbol that no retail object of the version and no other
                unit defines is dropped in the same round (`nm -u` against `nm -g --defined-only`; r810 lot 18: only the targets
                of relocations outside the `.fzgxpool` primer count and the names `ldscript.tpl` defines are defined: lot 16's
                predictor dropped 144 units that link);
              link-measured: a `multiply-defined` / `undefined` linker error that names the unit (or the unit holding the address
                of the symbol), the DOL layout drift read from main.elf (`DOL layout drifts by N bytes between A and B`: mwld
                dead-stripped symbols of the unit's object), a hash that differs for a module (halving over that module's units),
                and, for an error no heuristic attributes, halving over everything enabled. Each halving step is a full split +
                link (about 20 s with the DOL): `--no-layout` over 134 units was stopped after 70 minutes, so select the candidates
                first (`--matching`) and pass `--jobs` (it caps the link and bisect ninja runs too).
            `--resume` keeps the drops of an earlier, stopped run.
  finalize  units.json = base + the version on the units of verified.json (or `--matching`): the patch of the round. Then
            `ninja build/V/ok` must print `16 files OK` (it is what `verify` last ran), `ninja build/GFZE01/ok` too.

Numbers it prints: per module placeable / unplaceable (by reason) / compile errors / match / refused by the link / no match, the
share of the game built from C for the version before and after in version_manifest.py's measure (symbols of every unit) and in
code functions only, and the functions of the near-miss code units (>= 95 %) that are regional-fragment candidates.
"""
import argparse
import bisect
import collections
import json
import re
import shutil
import struct
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
CANON = "GFZE01"
UNITS = ROOT / "config" / CANON / "units.json"
FRAGS = ROOT / "config" / CANON / "regional_fragments.json"
SPLIT_LINE = re.compile(r"(\t(\.\w+)\s+start:0x)([0-9A-F]+)( end:0x)([0-9A-F]+)(.*)")
SYM_LINE = re.compile(r"(\S+) = (\.\w+):0x([0-9A-Fa-f]+);")
FUNC_SIZE = re.compile(r"\btype:function size:0x([0-9A-Fa-f]+)\b")
ANY_SIZE = re.compile(r"\bsize:0x([0-9A-Fa-f]+)\b")
VERSIONS = ["GFZE01", "GFZP01", "GFZJ01"]


def die(msg):
    sys.exit("version_sweep: " + msg)


def mdir(version, module):
    return ROOT / "config" / version / ("" if module == "main" else module)


def split_symbols(path, any_size=False):
    """{name: (section, address, size)} of a symbols.txt (configure.py's `_split_symbols`; `any_size`: objects too)."""
    size_re = ANY_SIZE if any_size else FUNC_SIZE
    out = {}
    for line in path.read_text().splitlines():
        m = SYM_LINE.match(line)
        if m:
            size = size_re.search(line[m.end():])
            out[m.group(1)] = (m.group(2), int(m.group(3), 16), int(size[1], 16) if size else 0)
    return out


class World:
    """USA units, fragments and, per module, both versions' symbols and the USA split blocks."""

    def __init__(self, version, units_text=None, sizes_dir=None):
        self.version = version
        self.sizes_dir = sizes_dir   # config/<V> as dtk rewrote it (see `probe_sizes`): every symbol of the version with its size
        self.units = json.loads(units_text or UNITS.read_text())
        self.frags = json.loads(FRAGS.read_text()) if FRAGS.exists() else []
        self._mod = {}
        self._sz = {}

    def module(self, module):
        if module not in self._mod:
            us = split_symbols(mdir(CANON, module) / "symbols.txt")
            rg = split_symbols(mdir(self.version, module) / "symbols.txt")
            blocks = {}
            # configure.py splits on blank lines and reads the first line as the header: same here (a block that holds two
            # headers keeps the second as a split line and fails there, which `place` reports as `malformed`)
            for block in (mdir(CANON, module) / "splits.txt").read_text().split("\n\n")[1:]:
                lines = block.strip().splitlines()
                if lines and lines[0].endswith(":"):
                    blocks[lines[0][:-1]] = lines[1:]
            by_sec = collections.defaultdict(list)
            for s, (sec, a, _) in us.items():
                by_sec[sec].append((a, s))
            for v in by_sec.values():
                v.sort()
            rgs = collections.defaultdict(list)
            sized = rg
            if self.sizes_dir:
                sized = split_symbols((self.sizes_dir / self.version / ("" if module == "main" else module)) / "symbols.txt", True)
            for s, (sec, a, size) in sized.items():
                if size:
                    rgs[sec].append((a, a + size, s))
            for v in rgs.values():
                v.sort()
            self._sz[module] = sized
            self._mod[module] = (us, rg, blocks, by_sec, rgs)
        return self._mod[module]

    def selected(self, u):
        return u.get("status") == "matching" and self.version in u.get("matching_for", VERSIONS)

    def place(self, u):
        """(moved, reason, detail): moved = [(section, start, end)] in the version's addresses, or None.

        configure.py `render_version_config`, line for line, with `sys.exit` turned into a reason."""
        us, rg, blocks, by_sec, rgs = self.module(u["module"])
        if u.get("pal_split"):
            # explicit addresses of this version (configure.py moves nothing); only dtk's rule about a cut inside a symbol applies
            moved = []
            for line in u["pal_split"]:
                r = SPLIT_LINE.fullmatch(line)
                if not r or not re.fullmatch(r"( align:\d+)?", r.group(6)):
                    return None, "malformed", line.strip()
                sec, start, end = r.group(2), int(r.group(3), 16), int(r.group(5), 16)
                for x, y, name in rgs.get(sec, []):
                    if (x < start < y) or (x < end < y):
                        return None, "size", "%s %X-%X cuts %s (%X-%X) of %s" % (sec, start, end, name, x, y, self.version)
                moved.append((sec, start, end))
            return moved, "ok", ""
        lines = u.get("regional_split", blocks.get(u["source"]))
        if lines is None:
            return None, "nosplit", ""
        moved = []
        for line in lines:
            r = SPLIT_LINE.match(line)
            if not r:
                return None, "malformed", line.strip()
            sec, lo, hi = r.group(2), int(r.group(3), 16), int(r.group(5), 16)
            end_at = u.get("split_end_for", {}).get(self.version, {}).get(sec)
            if end_at is not None:
                end_sec, end, _ = us.get(end_at, (None, 0, 0))
                if end_sec != sec or not lo < end < hi or any(
                        s in rg for s, (ssec, a, _) in us.items() if ssec == sec and end <= a < hi):
                    return None, "shift", "cannot omit tail at " + end_at
                hi = end
            resizes = []
            for name in u.get("split_resize_for", {}).get(self.version, {}).get(sec, []):
                us_sec, us_addr, us_size = us.get(name, (None, 0, 0))
                rg_sec, _, rg_size = rg.get(name, (None, 0, 0))
                if (name not in u["symbols"] or us_sec != sec or rg_sec != sec or
                        not lo <= us_addr < us_addr + us_size <= hi or not rg_size or rg_size == us_size):
                    return None, "shift", "invalid resize for " + name
                resizes.append((us_addr, us_addr + us_size, rg_size - us_size))
            resizes.sort()
            if any(a[1] > b[0] for a, b in zip(resizes, resizes[1:])):
                return None, "shift", "overlapping resizes"
            lst = by_sec.get(sec, [])
            i, j = bisect.bisect_left(lst, (lo, "")), bisect.bisect_left(lst, (hi, ""))
            inside = lst[i:j]
            deltas = {rg[s][1] - a - sum(g for _, e, g in resizes if e <= a)
                      for a, s in inside if s in rg and rg[s][0] == sec}
            if len(deltas) != 1:
                if not deltas:
                    return None, "noname", "%s %X-%X: %d USA symbols, none named in %s" % (sec, lo, hi, len(inside), self.version)
                rsz = self._sz[u["module"]]
                sized = [s for a, s in inside if s in rg and rg[s][0] == sec and us[s][2] and rsz.get(s, rg[s])[2]
                         and rsz.get(s, rg[s])[2] != us[s][2]]
                if sized:
                    return None, "size", "%s %X-%X: %s is 0x%X bytes there, 0x%X here" % (
                        sec, lo, hi, sized[0], rsz[sized[0]][2], us[sized[0]][2])
                return None, "shift", "%s %X-%X: %d different deltas" % (sec, lo, hi, len(deltas))
            d = deltas.pop()
            start, end = lo + d, hi + d + sum(g for _, _, g in resizes)
            # dtk refuses a split that starts or ends inside a symbol of the version (named here, sized): a function of another size
            for x, y, name in rgs.get(sec, []):
                if (x < start < y) or (x < end < y):
                    return None, "size", "%s %X-%X cuts %s (%X-%X) of %s" % (sec, start, end, name, x, y, self.version)
            moved.append((sec, start, end))
        return moved, "ok", ""


def probe_sizes(version, out):
    """symbols.txt of the version with sizes: symbols.txt only gives the sizes of the symbols somebody wrote down, and dtk refuses a split
    that starts or ends inside a function it detected. A scratch copy of config/<V> (never the tree's) is analysed once with
    `dtk dol split` without --no-update, which rewrites the copy's symbols.txt with every detected symbol and size."""
    d = out / "szprobe"
    done = d / "config" / version / "symbols.txt"
    if not done.exists() or done.stat().st_mtime < (ROOT / "config" / version / "symbols.txt").stat().st_mtime:
        (d / "config").mkdir(parents=True, exist_ok=True)
        shutil.copytree(ROOT / "config" / version, d / "config" / version, dirs_exist_ok=True)
        if not (d / "orig").exists():
            (d / "orig").symlink_to((ROOT / "orig").resolve())
        p = subprocess.run([str(ROOT / "build/tools/dtk"), "dol", "split", "config/%s/config.yml" % version, "out"], cwd=d,
                           stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
        if p.returncode:
            die("dtk analysis of %s failed: %s" % (version, p.stdout[-800:]))
    return d / "config"


def plan(w):
    """Candidates and their placement; the result is a dict ready for JSON."""
    taken = collections.defaultdict(list)       # (module, section) -> [(start, end, source)] of units already selected
    for u in w.units + w.frags:
        if w.selected(u) and not u.get("asm"):
            moved, why, _ = w.place(u)
            for sec, a, b in moved or []:
                taken[(u["module"], sec)].append((a, b, u["source"]))
    rows = []
    claimed = collections.defaultdict(list)
    for u in w.units:
        if u.get("status") != "matching" or w.selected(u):
            continue
        row = {"source": u["source"], "module": u["module"], "data": bool(u.get("data")), "asm": bool(u.get("asm")),
               "tu": u.get("tu"), "symbols": len(u.get("symbols", [])), "matching_for": u.get("matching_for", [])}
        if u.get("asm"):
            row.update(placeable=False, reason="asm", detail="assembly unit: the .s is the USA split")
            rows.append(row)
            continue
        moved, why, detail = w.place(u)
        row.update(reason=why, detail=detail)
        if moved is None:
            row["placeable"] = False
        else:
            row["moved"] = moved
            hit = None
            for sec, a, b in moved:
                for lst in (taken[(u["module"], sec)], claimed[(u["module"], sec)]):
                    for x, y, src in lst:
                        if a < y and x < b:
                            hit = src
            if hit:
                row.update(placeable=False, reason="covered", detail="overlaps the range of " + hit)
            else:
                row["placeable"] = True
                for sec, a, b in moved:
                    claimed[(u["module"], sec)].append((a, b, u["source"]))
        rows.append(row)
    return rows


def count_functions(w):
    usa = collections.Counter()
    for u in w.units:
        if not u.get("data"):
            usa[u["module"]] += len(u.get("symbols", []))
    return usa


def sel_functions(w, extra=()):
    """Functions built from C for the version (version_manifest.py counts units' `symbols`, data units included)."""
    cnt = collections.Counter()
    for u in w.units + w.frags:
        if (w.selected(u) or u["source"] in extra) and not u.get("data"):
            cnt[u["module"]] += len(u.get("symbols", []))
    return cnt


def check_workcopy():
    if not (ROOT / ".fzgx" / "workcopy").exists():
        die("not a work copy (no .fzgx/workcopy): run tools/portable/mkworkcopy.sh DIR --link-base and work there")


def run(cmd, log=None, check=True, **kw):
    t = time.time()
    p = subprocess.run(cmd, cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, **kw)
    if log:
        Path(log).write_text(p.stdout)
    if check and p.returncode:
        print(p.stdout[-3000:])
        die("%s failed (%d)" % (" ".join(cmd[:4]), p.returncode))
    print("  %s: %.0f s, exit %d" % (" ".join(cmd[:4]), time.time() - t, p.returncode))
    return p


def dump_units(units):
    sys.path.insert(0, str(ROOT / "tools"))
    from fzgx import project
    return project.dump_units(units)


def add_version(u, version):
    have = set(u.get("matching_for", VERSIONS)) | {version}
    if have >= set(VERSIONS):
        u.pop("matching_for", None)
    else:
        u["matching_for"] = [v for v in VERSIONS if v in have]


def stage_plan(a, out):
    base = out / "units.base.json"   # after `enable`, units.json is no longer the USA unit list as committed
    w = World(a.version, base.read_text() if base.exists() else None, probe_sizes(a.version, out))
    rows = plan(w)
    (out / "plan.json").write_text(json.dumps({"version": a.version, "rows": rows}, indent=0) + "\n")
    for f in ("split_dropped.json", "link_dropped.json"):   # a new plan starts a new run
        (out / f).write_text("{}\n")
    if (out / "plan.sweep.json").exists():
        (out / "plan.sweep.json").unlink()
    by = collections.Counter((r["module"], "placeable" if r["placeable"] else r["reason"]) for r in rows)
    print("plan: %d candidates, %d placeable, %d unplaceable" % (
        len(rows), sum(r["placeable"] for r in rows), sum(not r["placeable"] for r in rows)))
    for (m, why), n in sorted(by.items()):
        print("  %-12s %-10s %5d" % (m, why, n))
    return rows


def apply_enable(a, out, only=None):
    base = out / "units.base.json"
    if not base.exists():
        shutil.copy(UNITS, base)
    units = json.loads(base.read_text())
    rows = json.loads((out / "plan.json").read_text())["rows"]
    want = {r["source"] for r in rows if r["placeable"]}
    if only:
        want &= set(json.loads(Path(only).read_text()))
    n = 0
    for u in units:
        if u["source"] in want and u.get("status") == "matching":
            add_version(u, a.version)
            n += 1
    UNITS.write_text(dump_units(units))
    return n


def stage_enable(a, out):
    check_workcopy()
    n = apply_enable(a, out, a.only)
    print("enable: %d units selected for %s (units.json rewritten; the base text is %s/units.base.json)" % (n, a.version, out))


SPLIT_ERR = re.compile(r"Split (\S+) (\.\S+) \((0x[0-9A-Fa-f]+)\.\.(0x[0-9A-Fa-f]+)\) (.*)")
ALIGN_ERR = re.compile(r"Invalid alignment for split: (\S+) (\.\S+) \d+:0x([0-9A-Fa-f]+)")
UNSPLIT_ERR = re.compile(r"Unsplit data in (\S+) from (\S+) \d+:0x([0-9A-Fa-f]+) to next split \d+:0x([0-9A-Fa-f]+)")
MODULE_ERR = re.compile(r"\(module (\S+?)(?: ID \d+)?\)")
# a moved range that runs past the end of the version's section: dtk names the REL object and the range, not the unit
RANGE_ERR = re.compile(r"object '[a-z]+\.(\w+)\.rel'.*?Section (\.\w+) \(0x[0-9A-Fa-f]+\.\.0x[0-9A-Fa-f]+\) does not contain range "
                       r"0x([0-9A-Fa-f]+)\.\.0x([0-9A-Fa-f]+)", re.S)


def culprit(rows, text):
    """(row, why) of the enabled unit that dtk's error names: the unit whose split it is, or, for an auto-generated split (the gap
    between two units), the unit that owns the edge where the cut is."""
    mod = MODULE_ERR.search(text)
    mod = mod.group(1) if mod else None
    live = [r for r in rows if r["placeable"] and (not mod or r["module"] == mod)]
    m = SPLIT_ERR.search(text)
    if m:
        own = [r for r in rows if r["source"] == m.group(1) and r["placeable"]]
        why = "%s %s %s..%s" % (m.group(2), m.group(5).strip(), m.group(3), m.group(4))
        if own:
            return own[0], why
        lo, hi = int(m.group(3), 16), int(m.group(4), 16)
        ends = "ends within" in m.group(5)
        edge = [r for r in live if any(sec == m.group(2) and ((a == hi) if ends else (b == lo)) for sec, a, b in r["moved"])]
        return (edge[0] if len(edge) == 1 else None), why + " (auto split %s)" % m.group(1)
    m = RANGE_ERR.search(text)
    if m:
        lo, hi = int(m.group(3), 16), int(m.group(4), 16)
        own = [r for r in rows if r["placeable"] and r["module"] == m.group(1) and any(s == m.group(2) and a == lo and b == hi for s, a, b in r["moved"])]
        return (own[0] if len(own) == 1 else None), "%s 0x%X..0x%X runs past the end of the section" % (m.group(2), lo, hi)
    m = ALIGN_ERR.search(text)
    if m:
        addr = int(m.group(3), 16)
        edge = [r for r in live if any(sec == m.group(2) and addr in (a, b) for sec, a, b in r["moved"])]
        return (edge[0] if len(edge) == 1 else None), "%s: invalid alignment of the split at 0x%X" % (m.group(2), addr)
    m = UNSPLIT_ERR.search(text)
    if m:
        own = [r for r in rows if r["source"] == m.group(2) and r["placeable"]]
        if own:
            return own[0], "%s: 0x%s..0x%s left unsplit between this unit and the next split" % (m.group(1), m.group(3), m.group(4))
    return None, ""


def split_version(a, out):
    """dtk splits the version's retail files with the enabled units; a unit whose split dtk refuses (a range that cuts a
    function of the version, or leaves an unaligned gap) becomes unplaceable (`split`) and the split runs again."""
    v = a.version
    dropped = []
    while True:
        run([sys.executable, "configure.py", "--version", v], out / "configure.log")
        p = run(["ninja", "build/%s/config.json" % v], out / "split.log", check=False)
        if p.returncode == 0:
            # the object list of build.ninja comes from the split's config.json: configure again so that the link sees this split
            run([sys.executable, "configure.py", "--version", v], out / "configure.log")
            return dropped
        plan_path = out / "plan.json"
        d = json.loads(plan_path.read_text())
        row, why = culprit(d["rows"], p.stdout)
        if row is None:
            print(p.stdout[-3000:])
            die("dtk split failed with an error that names no single enabled unit")
        row.update(placeable=False, reason="split", detail="dtk: " + why)
        dropped.append(row["source"])
        dp = out / "split_dropped.json"
        dd = json.loads(dp.read_text()) if dp.exists() else {}
        dd[row["source"]] = row["detail"]
        dp.write_text(json.dumps(dd, indent=0) + "\n")
        plan_path.write_text(json.dumps(d, indent=0) + "\n")
        apply_enable(a, out, a.only)
        if len(dropped) % 10 == 0:
            print("  split: %d units dropped so far" % len(dropped))


def stage_build(a, out):
    check_workcopy()
    v = a.version
    dropped = split_version(a, out)
    print("build: dtk split of %s passes (%d units dropped by it)" % (v, len(dropped)))
    # build.ninja names only the first output of a batched compile edge: the objects come from objdiff.json (every unit's base_path)
    oj = json.loads((ROOT / "objdiff.json").read_text())
    objs = sorted({x["base_path"] for x in oj["units"] if x.get("base_path", "").startswith("build/%s/src/" % v)})
    print("build: %d compiled objects of %s in objdiff.json" % (len(objs), v))
    cmd = ["ninja", "-k", "0"] + (["-j", str(a.jobs)] if a.jobs else []) + objs
    p = run(cmd, out / "ninja.log", check=False)
    failed = {}
    for blk in re.split(r"^FAILED: ", p.stdout, flags=re.M)[1:]:
        lines = blk.splitlines()
        head = lines[0].split()[0]
        err = [l for l in lines if "Error" in l or "error" in l]
        failed[head] = (err[0] if err else lines[1] if len(lines) > 1 else "").strip()[:300]
    missing = [o for o in objs if not (ROOT / o).exists()]
    (out / "build.json").write_text(json.dumps({"objects": len(objs), "failed": failed, "missing": missing,
                                                 "split_dropped": dropped, "ninja_exit": p.returncode}, indent=0) + "\n")
    print("build: ninja exit %d, %d FAILED edges, %d objects missing" % (p.returncode, len(failed), len(missing)))


def objdiff(*args, **kw):
    return subprocess.run([str(ROOT / "build/tools/objdiff-cli"), *args], cwd=ROOT, stdout=subprocess.PIPE,
                          stderr=subprocess.PIPE, text=True, **kw)


def diff_rows(unit, symbol):
    """objdiff's one-shot diff of one function: ({kind: rows}, first differing pair) with kind `insn` (another opcode, an inserted or a
    deleted row), `reg` (same opcode, operands differ, no relocation on either row: registers, immediates, branch targets) or
    `reloc` (same opcode, a relocation on a row: its target symbol or its addend differs). None when objdiff gives nothing."""
    p = objdiff("diff", "-u", unit, "--format", "json", "-o", "-", symbol)
    if p.returncode or "{" not in p.stdout:
        return None
    try:
        d = json.loads(p.stdout[p.stdout.index("{"):])
    except ValueError:
        return None
    sides = []
    for side in ("left", "right"):
        found = [x for x in (d.get(side) or {}).get("symbols", []) if x.get("name") == symbol]
        if not found:
            return {"missing": 1}, None, []
        sides.append(found[0].get("instructions", []))
    kinds = collections.Counter()
    first = None
    pairs = []
    for x, y in zip(*sides):
        if x.get("diff_kind", "DIFF_NONE") == "DIFF_NONE" and y.get("diff_kind", "DIFF_NONE") == "DIFF_NONE":
            continue
        xi, yi = x.get("instruction", {}), y.get("instruction", {})
        fx, fy = xi.get("formatted", ""), yi.get("formatted", "")
        if x.get("diff_kind") != "DIFF_ARG_MISMATCH" or y.get("diff_kind") != "DIFF_ARG_MISMATCH" or \
                fx.split()[:1] != fy.split()[:1]:
            kind = "insn"
        elif xi.get("relocation") or yi.get("relocation"):
            tl, tr = name_tokens(fx), name_tokens(fy)
            if tl != tr and len(tl) == len(tr):
                kind = "reloc-name"   # the same operand shape, another symbol name: the version's symbol is named otherwise
                pairs.extend((u, w) for u, w in zip(tl, tr) if u != w)
            else:
                kind = "reloc-addend"  # no name differs: the addend (an offset inside a section symbol, or a displacement) does
        else:
            kind = "reg"
        kinds[kind] += 1
        if first is None or (kind == "insn" and first[0] != "insn"):
            first = (kind, fx, fy)
    if len(sides[0]) != len(sides[1]):
        kinds["insn"] += abs(len(sides[0]) - len(sides[1]))
    return dict(kinds), first, pairs


REG_TOKEN = re.compile(r"^(r\d+|f\d+|cr\d|lr|ctr|sp|ha|h|l|sda21|sda2|0x[0-9a-f]+|-?\d+)$")


def name_tokens(text):
    """The symbol-like words of an instruction text (not the mnemonic, registers, numbers or relocation suffixes)."""
    # `(?<![\w$@.])`: the `x` of a hex immediate (`0x2b4`) is not a word (r810 lot 18: it made a displacement difference look like a renamed symbol)
    words = re.findall(r"(?<![\w$@.])[A-Za-z_$@.][A-Za-z0-9_$@.]*", text)[1:]
    words = [re.sub(r"@(?:ha|h|l|sda21|sda2)$", "", w) for w in words]   # `sym@ha`, `sym@sda21`: the relocation kind is not part of the name
    return [w for w in words if not REG_TOKEN.match(w)]


def stage_report(a, out):
    check_workcopy()
    v = a.version
    rep = out / "objdiff_report.json"
    p = objdiff("report", "generate", "-o", str(rep), "-f", "json")
    if p.returncode:
        die("objdiff-cli report generate failed: " + p.stderr[-500:])
    d = json.loads(rep.read_text())
    byunit = {u["name"]: u for u in d["units"]}
    rows = json.loads((out / "plan.json").read_text())["rows"]
    bj = json.loads((out / "build.json").read_text())
    failed = set(bj["failed"]) | set(bj["missing"])
    oj = json.loads((ROOT / "objdiff.json").read_text())
    by_base = {x.get("base_path"): x["name"] for x in oj["units"] if x.get("base_path")}
    res = []
    todo = []
    for r in rows:
        if not r["placeable"]:
            res.append(dict(r, status="unplaceable"))
            continue
        stem = r["source"][:-2] if r["source"].endswith(".c") else r["source"]
        obj = "build/%s/src/%s.o" % (v, stem)
        unit = by_base.get(obj)
        if obj in failed or not (ROOT / obj).exists():
            res.append(dict(r, status="compile-error", cause="compile", error=bj["failed"].get(obj, "")))
            continue
        ru = byunit.get(unit)
        if not ru:
            res.append(dict(r, status="no-report", cause="report", unit=unit))
            continue
        m = ru["measures"]
        funcs = ru.get("functions", [])
        secs = ru.get("sections", [])
        pct = m.get("fuzzy_match_percent", 0.0)
        full = (ru["metadata"].get("complete") is True and pct >= 100.0 and
                all(s.get("fuzzy_match_percent", 100.0) >= 100.0 for s in secs) and
                all(f.get("fuzzy_match_percent", 100.0) >= 100.0 for f in funcs))
        row = dict(r, unit=unit, percent=pct, functions_total=len(funcs),
                   functions_exact=sum(f.get("fuzzy_match_percent", 100.0) >= 100.0 for f in funcs),
                   sections={s["name"]: s.get("fuzzy_match_percent", 100.0) for s in secs
                             if s.get("fuzzy_match_percent", 100.0) < 100.0})
        if full:
            row["status"] = "match"
        else:
            row["status"] = "nomatch"
            bad = sorted((f for f in funcs if f.get("fuzzy_match_percent", 100.0) < 100.0),
                         key=lambda f: f.get("fuzzy_match_percent", 0.0))
            row["bad_functions"] = [(f["name"], round(f.get("fuzzy_match_percent", 0.0), 2), int(f["size"])) for f in bad[:40]]
            if bad:
                row["cause"] = "unclassified"
                todo.append((row, unit, bad[:40]))
            elif row["sections"]:
                row["cause"] = "data"
            else:
                row["cause"] = "other"
        res.append(row)
    if todo and not a.no_causes:
        from concurrent.futures import ThreadPoolExecutor
        jobs = [(row, unit, f["name"]) for row, unit, bad in todo for f in bad]
        with ThreadPoolExecutor(max_workers=6) as ex:
            got = list(ex.map(lambda j: diff_rows(j[1], j[2]), jobs))
        per = collections.defaultdict(list)
        for (row, unit, name), g in zip(jobs, got):
            per[id(row)].append((name, g))
        names = collections.defaultdict(collections.Counter)   # our symbol name -> {the version's name: rows}
        for row, unit, bad in todo:
            tot = collections.Counter()
            fn = {}
            first = None
            pairs = set()
            for name, g in per[id(row)]:
                if g is None or g[0] is None:
                    tot["diff-error"] += 1
                    continue
                tot.update(g[0])
                fn[name] = g[0]
                for u_, w_ in g[2]:
                    pairs.add((u_, w_))
                    names[u_][w_] += 1
                if g[1] and (first is None or (g[1][0] == "insn" and first[0] != "insn")):
                    first = (name,) + g[1]
            row["diff_rows"] = dict(tot)
            row["function_rows"] = fn
            row["first_diff"] = first
            row["name_pairs"] = sorted(pairs)
            row["cause"] = ("missing" if tot["missing"] else "insn" if tot["insn"] else "reg" if tot["reg"] else
                            "reloc-addend" if tot["reloc-addend"] else "reloc-name" if tot["reloc-name"] else
                            "diff-error" if tot["diff-error"] else "other")
        (out / "renames.json").write_text(json.dumps({k: dict(v_) for k, v_ in sorted(names.items())}, indent=0) + "\n")
    (out / "sweep.json").write_text(json.dumps({"version": v, "rows": res}, indent=0) + "\n")
    (out / "matching.json").write_text(json.dumps(sorted(r["source"] for r in res if r["status"] == "match"), indent=0) + "\n")
    print("report: %d candidates, %d match, %d no match, %d compile errors, %d unplaceable" % (
        len(res), sum(r["status"] == "match" for r in res), sum(r["status"] == "nomatch" for r in res),
        sum(r["status"] == "compile-error" for r in res), sum(r["status"] == "unplaceable" for r in res)))
    return res


def link_check(a, out, name="link"):
    """`ninja build/<V>/ok`: (ok, last lines). The check is dtk shasum over the version's 16 files."""
    p = run(["ninja"] + (["-j", str(a.jobs)] if a.jobs else []) + ["build/%s/ok" % a.version], out / (name + ".log"), check=False)
    # "16 files OK" is only printed when the check runs: after a relink with identical bytes ninja has no work left
    return p.returncode == 0, p.stdout[-1500:]


def dropped_of(out, name):
    f = out / name
    return json.loads(f.read_text()) if f.exists() else {}


def set_marks(out, keep):
    """plan.json = the sweep's plan (plan.sweep.json) with only the sources in `keep` placeable, minus the units dtk's split refused
    (`split_dropped.json`) and the ones the link refused (`link_dropped.json`)."""
    d = json.loads((out / "plan.sweep.json").read_text())
    sp, lk = dropped_of(out, "split_dropped.json"), dropped_of(out, "link_dropped.json")
    for r in d["rows"]:
        src = r["source"]
        if r["placeable"] and (src not in keep or src in sp or src in lk):
            r["placeable"] = False
            if src in sp:
                r["reason"], r["detail"] = "split", sp[src]
            elif src in lk:
                r["reason"], r["detail"] = "link", lk[src]
            elif r["reason"] == "ok":
                r["reason"] = "not-selected"
    (out / "plan.json").write_text(json.dumps(d, indent=0) + "\n")
    return d


def enabled_now(out):
    return [r["source"] for r in json.loads((out / "plan.json").read_text())["rows"] if r["placeable"]]


SEC_OF = {"text": ".text", "init": ".init", "data": ".data", "rodata": ".rodata", "bss": ".bss", "sdata": ".sdata", "sbss": ".sbss",
          "sdata2": ".sdata2", "sbss2": ".sbss2", "ctors": ".ctors", "dtors": ".dtors"}


def module_ids(version):
    """{module id: module name} of build/<V>/config.json (the REL module ids that dtk puts in `lbl_<id>_<section>_<offset>`)."""
    try:
        c = json.loads((ROOT / "build" / version / "config.json").read_text())
        return {m["module_id"]: m["name"] for m in c["modules"]}
    except (OSError, ValueError, KeyError):
        return {}


def locate(a, out, name, default_mod=None):
    """[(module, section or None, address)] where the version's symbol `name` is: the symbol tables (as dtk analysed them) or the
    name itself: dtk spells an anonymous symbol `lbl_<module id>_<section>_<offset>` / `fn_<id>_<offset>` (a REL) or
    `lbl_<address>` / `fn_<address>` (the DOL), a local symbol that another split references `NAME_<address>`, a literal `@N_<address>`."""
    found = []
    mods = [default_mod] if default_mod else []
    base = out / "szprobe" / "config" / a.version
    for mod in mods:
        t = split_symbols(base / ("" if mod == "main" else mod) / "symbols.txt", True)
        if name in t:
            found.append((mod, t[name][0], t[name][1]))
    if found:
        return found
    ids = module_ids(a.version)
    m = re.match(r"(?:lbl|fn)_(\d+)_(?:(\w+?)_)?([0-9A-F]+)$", name)
    if m and int(m.group(1)) in ids:
        sec = SEC_OF.get(m.group(2)) if m.group(2) else ".text"
        return [(ids[int(m.group(1))], sec, int(m.group(3), 16))]
    m = re.search(r"(?:^|_)(8[0-9A-F]{7})$", name)
    if m:
        return [("main", None, int(m.group(1), 16))]
    return []


def pal_symbol_units(a, out, rows, mod, name):
    """The enabled units whose moved range holds the version's symbol `name` (see `locate`): the unit that swallowed a symbol its
    compiled object does not define. When no unit holds it, the address is in a gap between two enabled splits that dtk cannot fill
    with an auto split (smaller than the section's alignment: no error for .bss / .sbss, the symbol simply has no object): the unit
    just below the gap is the one to drop."""
    where = [(m_, sec, addr) for m_, sec, addr in locate(a, out, name, mod)]
    inside = [r for r in rows if r["placeable"] and any(r["module"] == m_ and any((sec is None or s == sec) and x <= addr < y
              for s, x, y in r["moved"]) for m_, sec, addr in where)]
    if inside or not where:
        return inside
    best, below = None, []
    for r in rows:
        if r["placeable"]:
            for m_, sec, addr in where:
                for s, x, y in r["moved"]:
                    if r["module"] == m_ and (sec is None or s == sec) and y <= addr and 0 <= addr - y < 0x40:
                        if best is None or y > best:
                            best, below = y, [r]
                        elif y == best:
                            below.append(r)
    return below


LD_MULT = re.compile(r"multiply-defined: '([^']+)' in (\S+?)\.o\s+#\s+Previously defined in (\S+?)\.o")
LD_UNDEF_REF = re.compile(r"undefined: '([^']+)'\s+#\s+Referenced from '([^']+)' in (\S+?)\.o")
REL_FAIL = re.compile(r"While resolving relocations in 'build/\w+/(\w+)/\w+\.plf'\s+Caused by:\s+Failed to find symbol (\S+) in any module")


def elf_sections(path):
    """{section: (size, alignment)} of the non-empty code / data sections of a big-endian ELF32 object (no tool needed)."""
    d = Path(path).read_bytes()
    shoff = struct.unpack(">I", d[0x20:0x24])[0]
    shentsize, shnum, shstrndx = struct.unpack(">HHH", d[0x2E:0x34])
    secs = [struct.unpack(">IIIIIIIIII", d[shoff + i * shentsize:shoff + i * shentsize + 40]) for i in range(shnum)]
    stro = secs[shstrndx][4]
    out = {}
    for name, typ, flags, addr, off, size, link, info, align, ent in secs:
        e = d.index(b"\0", stro + name)
        n = d[stro + name:e].decode()
        if size and n.startswith((".text", ".data", ".rodata", ".bss", ".sdata", ".sbss", ".init", ".ctors", ".dtors")):
            out[n] = (size, align)
    return out


def layout_risks(a, out, rows):
    """{source: reason} of the enabled units whose object has other sections than the retail object dtk split for the same range
    (section missing, another size) or a stricter alignment than the range's start address has: objdiff compares symbols and bytes, not
    the layout the linker builds from them, so such a unit can match and still move everything after it (a header word of the DOL
    or a REL section table differs). Conservative: a size that differs only by trailing padding is flagged too."""
    res = {}
    for r in rows:
        if not r["placeable"]:
            continue
        comp = ROOT / ("build/%s/src/%s.o" % (a.version, r["source"][:-2]))
        ret = ROOT / (("build/%s/obj/%s.o" % (a.version, r["source"][:-2])) if r["module"] == "main"
                      else ("build/%s/%s/obj/%s.o" % (a.version, r["module"], r["source"][:-2])))
        if not comp.exists() or not ret.exists():
            continue
        A, B = elf_sections(comp), elf_sections(ret)
        start = {sec: x for sec, x, y in r["moved"]}
        for n in sorted(set(A) | set(B)):
            x, y = A.get(n), B.get(n)
            if x is None or y is None:
                res[r["source"]] = "layout: section %s only in the %s object" % (n, "retail" if x is None else "compiled")
            elif x[0] != y[0]:
                res[r["source"]] = "layout: %s is 0x%X bytes compiled, 0x%X in the retail object" % (n, x[0], y[0])
            elif x[1] > 1 and n in start and start[n] % x[1]:
                res[r["source"]] = "layout: %s aligned %d compiled, starts at 0x%X" % (n, x[1], start[n])
            if r["source"] in res:
                break
    return res


def drift_culprits(a, out, rows):
    """{source: reason} from a link that succeeded but whose hash differs: the DOL's symbols in main.elf against the addresses the version
    gives them (szprobe table). Every place where the shift (ours - expected) changes is a unit that came out another size
    than its range in the retail file (a symbol mwld dead-stripped because the version's symbols.txt carries no `force_active` for the
    compiled object's other symbols, a padding, an alignment): the enabled units that overlap [last symbol with the old shift, first with
    the new one] are named."""
    elf = ROOT / "build" / a.version / "main.elf"
    if not elf.exists():
        return {}
    table = split_symbols(out / "szprobe" / "config" / a.version / "symbols.txt", True)
    p = subprocess.run([str(ROOT / "build/binutils/powerpc-eabi-nm"), "-n", str(elf)], stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, text=True)
    ours = {}
    for line in p.stdout.splitlines():
        f = line.split()
        if len(f) == 3 and f[2] not in ours:
            ours[f[2]] = int(f[0], 16)
    seq = sorted((addr, n) for n, (sec, addr, size) in table.items() if n in ours)
    res, prev, last = {}, None, None
    live = [r for r in rows if r["placeable"] and r["module"] == "main"]
    for addr, n in seq:
        d = ours[n] - addr
        if prev is not None and d != prev:
            for r in live:
                if any(x < addr and y > last[0] for sec, x, y in r["moved"]):
                    res[r["source"]] = "DOL layout drifts by %+d bytes between %s (0x%X) and %s (0x%X)" % (d - prev, last[1], last[0], n, addr)
        prev, last = d, (addr, n)
    return res


def static_risks(a, out, rows):
    """{source: reason} of the enabled units whose compiled object does not define a symbol the version has inside the unit's moved
    range (names as dtk analysed them, szprobe, auto names included): dtk resolves the relocations of the other objects by that name,
    so the link (or `dtk rel make`) fails on it. Cheap and exact enough to skip most link rounds: of 65 predicted on the first sweep,
    51 were also named by the link errors."""
    nm = str(ROOT / "build/binutils/powerpc-eabi-nm")
    tabs, res = {}, {}
    for r in rows:
        if not r["placeable"]:
            continue
        obj = "build/%s/src/%s.o" % (a.version, r["source"][:-2])
        if not (ROOT / obj).exists():
            continue
        if r["module"] not in tabs:
            tabs[r["module"]] = split_symbols(out / "szprobe" / "config" / a.version /
                                              ("" if r["module"] == "main" else r["module"]) / "symbols.txt", True)
        p = subprocess.run([nm, "--defined-only", obj], stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, text=True)
        have = {l.split()[-1] for l in p.stdout.splitlines() if len(l.split()) >= 3}
        miss = [n for n, (ss, addr, _) in tabs[r["module"]].items()
                if any(ss == sec and x <= addr < y for sec, x, y in r["moved"]) and n not in have]
        if miss:
            res[r["source"]] = "symbol %s%s of %s is not defined by the compiled object" % (
                miss[0], " (+%d more)" % (len(miss) - 1) if len(miss) > 1 else "", a.version)
    return res


def link_culprits(a, out, text):
    """{source: reason} of the enabled units that the link errors name: `multiply-defined` (the retail object of the version still
    holds a symbol the compiled unit defines: a function or object whose name another PAL address already carries, or a range
    that is not the unit's), `undefined` (the unit's range holds a symbol of the version that its compiled object does not define)."""
    rows = json.loads((out / "plan.json").read_text())["rows"]
    found = {}
    stems = collections.defaultdict(list)
    for r in rows:
        if r["placeable"]:
            stems[Path(r["source"]).stem].append(r)
    for m in LD_MULT.finditer(text.replace("\n#   ", "\n#   ")):
        for obj in (m.group(2), m.group(3)):
            for r in stems.get(obj, []):
                found[r["source"]] = "multiply-defined %s (%s and %s)" % (m.group(1), m.group(2), m.group(3))
    for m in LD_UNDEF_REF.finditer(text):
        # a compiled unit refers to a symbol the link does not have: its own relocation names a USA symbol that the version lacks
        refs = [r for r in stems.get(m.group(3), [])]
        for r in refs:
            found[r["source"]] = "undefined %s, referenced from %s" % (m.group(1), m.group(2))
        if not refs:   # a retail object refers to it: the unit that holds the symbol (or the gap next to it) lost it
            for r in pal_symbol_units(a, out, rows, "main", m.group(1)):
                found.setdefault(r["source"], "undefined %s" % m.group(1))
    for m in REL_FAIL.finditer(text):
        # dtk rel make: a relocation of the module's plf names a symbol no module defines. The compiled objects of the module that
        # leave it undefined are the culprits (a USA name the version does not have); else the unit that holds the symbol's address.
        refs = undefined_in(a.version, [r for r in rows if r["placeable"] and r["module"] == m.group(1)], m.group(2))
        for r in refs:
            found[r["source"]] = "undefined %s (no module defines it)" % m.group(2)
        for src, names in unresolved(a, out, rows).items():   # dtk stops at the first one: every other unit with the same defect now
            found.setdefault(src, "undefined %s (no module defines it)" % names[0])
        if not refs:   # a retail object of the module names a symbol of the DOL or of the module that a compiled unit's range swallowed
            for mod in (m.group(1), "main"):
                for r in pal_symbol_units(a, out, rows, mod, m.group(2)):
                    found.setdefault(r["source"], "undefined %s in %s" % (m.group(2), mod))
    return found


def unresolved(a, out, rows):
    """{source: [names]} of the enabled units whose compiled object leaves a symbol undefined that nothing defines: not a global
    symbol of a retail object dtk split for the version (build/<V>/obj, minus the ranges the enabled units replace) and not defined
    by another enabled unit's object."""
    live = [r for r in rows if r["placeable"]]
    objs = {"build/%s/src/%s.o" % (a.version, r["source"][:-2]): r for r in live}
    objs = {o: r for o, r in objs.items() if (ROOT / o).exists()}
    defined, undef = set(), collections.defaultdict(list)
    # the retail objects dtk split (their global symbols, as dtk named them), except the ranges the enabled units replace
    stems = {r["source"][:-2] + ".o" for r in live}
    retail = []
    bdir = ROOT / "build" / a.version
    for root in [bdir / "obj"] + sorted(bdir.glob("*/obj")):   # the DOL's retail objects, then each REL module's
        for f in root.rglob("*.o"):
            parts = f.relative_to(root).as_posix().split("/")
            if not any("/".join(parts[i:]) in stems for i in range(len(parts))):
                retail.append(f.relative_to(ROOT).as_posix())
    nm = str(ROOT / "build/binutils/powerpc-eabi-nm")
    tpl = ROOT / "config" / a.version / "ldscript.tpl"   # the linker script defines `_stack_addr`, `__ArenaLo`... : no object does
    if tpl.exists():
        defined.update(re.findall(r"^\s*(\w+)\s*=", tpl.read_text(), re.M))
    for i in range(0, len(retail), 200):
        p = subprocess.run([nm, "-g", "--defined-only"] + retail[i:i + 200], cwd=ROOT, stdout=subprocess.PIPE,
                           stderr=subprocess.DEVNULL, text=True)
        defined.update(l.split()[-1] for l in p.stdout.splitlines() if len(l.split()) >= 3)
    retail_undef = set()
    for i in range(0, len(retail), 200):
        p = subprocess.run([nm, "-u"] + retail[i:i + 200], cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, text=True)
        retail_undef.update(l.split()[-1] for l in p.stdout.splitlines() if len(l.split()) == 2 and l.split()[0] == "U")
    names = list(objs)
    for i in range(0, len(names), 200):
        chunk = names[i:i + 200]
        for flag in ("-A -u", "-A -g --defined-only"):
            p = subprocess.run([nm] + flag.split() + chunk, cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, text=True)
            for line in p.stdout.splitlines():
                f, _, rest = line.partition(":")
                parts = rest.split()
                if len(parts) < 2 or re.match(r"^@\d+$", parts[-1]):   # the empty symbol and mwcc's anonymous pool labels
                    continue
                if "-u" in flag:
                    undef[f].append(parts[-1])
                else:
                    defined.add(parts[-1])
    out_ = {}
    for f in list(undef):   # a name that only the layout primer (`.fzgxpool`, which the linker ignores and poolfix empties) uses is no link error
        undef[f] = [u for u in undef[f] if u in reloc_targets(f)]
    for f, us in undef.items():
        bad = [u for u in us if u not in defined and not u.startswith(("_savegpr", "_restgpr", "_savefpr", "_restfpr"))]
        if bad:
            out_[objs[f]["source"]] = bad
    # a retail object of the version that names a symbol nothing defines: the unit whose range holds that symbol replaced its object
    for u in sorted(retail_undef - defined):
        if u.startswith(("_savegpr", "_restgpr", "_savefpr", "_restfpr")) or re.match(r"^@\d+$", u):
            continue
        for r in pal_symbol_units(a, out, rows, None, u):
            out_.setdefault(r["source"], []).append(u)
    return out_


def reloc_targets(obj):
    """The symbols that the relocations of `obj` (a path under ROOT) name, except those of the `.fzgxpool` primer section."""
    p = subprocess.run([str(ROOT / "build/binutils/powerpc-eabi-objdump"), "-r", obj], cwd=ROOT, stdout=subprocess.PIPE,
                       stderr=subprocess.DEVNULL, text=True)
    names, skip = set(), False
    for line in p.stdout.splitlines():
        if line.startswith("RELOCATION RECORDS FOR"):
            skip = "[.fzgxpool]" in line
        elif not skip and line[:1] in "0123456789abcdef" and len(line.split()) >= 3:
            names.add(re.sub(r"[+-]0x[0-9a-fA-F]+$", "", line.split()[2]))
    return names


def undefined_in(version, rows, name):
    """The rows whose compiled object (build/<V>/src/<source>.o) has `name` as an undefined symbol (nm -u)."""
    objs = ["build/%s/src/%s.o" % (version, r["source"][:-2]) for r in rows]
    objs = [o for o in objs if (ROOT / o).exists()]
    hit = set()
    for i in range(0, len(objs), 200):
        p = subprocess.run([str(ROOT / "build/binutils/powerpc-eabi-nm"), "-A", "-u"] + objs[i:i + 200], cwd=ROOT,
                           stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, text=True)
        for line in p.stdout.splitlines():
            f, _, rest = line.partition(":")
            if rest.split()[-1:] == [name]:
                hit.add(f)
    return [r for r in rows if "build/%s/src/%s.o" % (version, r["source"][:-2]) in hit]


def failing_files(text):
    """The files `dtk shasum` reports as FAILED (colour codes stripped): ['main.dol', 'customize/customize.rel', ...]."""
    t = re.sub(r"\x1b\[[0-9;]*m", "", text)
    return set(re.findall(r"(?m)^build/\w+/(\S+): FAILED", t))


def file_module(f):
    return "main" if f == "main.dol" else f.split("/")[0]


def hash_culprits(a, out, keep):
    """{source: reason} of the enabled units that make a linked file differ from the retail file. The DOL: the layout drift of main.elf
    (`drift_culprits`), else halving over the DOL units. Then, module by module, halving over the module's units while the others
    stay (a REL's bytes depend on the DOL, so the DOL goes first). The check of a subset is `ninja build/V/ok` and the module's file
    not being in the FAILED list."""
    rows = json.loads((out / "plan.json").read_text())["rows"]
    live = [r["source"] for r in rows if r["placeable"]]
    by_mod = collections.defaultdict(list)
    for r in rows:
        if r["placeable"]:
            by_mod[r["module"]].append(r["source"])
    bad = failing_files((out / "link.log").read_text())
    order = (["main"] if "main.dol" in bad else []) + sorted(file_module(f) for f in bad if f != "main.dol")
    found = {}
    for mod in order:
        if mod == "main":
            d = drift_culprits(a, out, rows)
            d = {k: v for k, v in d.items() if k in set(live)}
            if d:
                print("verify: the DOL drifts at %d units: %s" % (len(d), list(d)[:4]))
                return d     # relink first: a REL's result depends on the DOL's
        units = by_mod.get(mod, [])
        if not units:
            continue

        def passes(subset, mod=mod, units=units):
            drop = set(units) - set(subset)
            set_marks(out, set(live) - drop)
            apply_enable(a, out)
            split_version(a, out)
            p = run(["ninja"] + (["-j", str(a.jobs)] if a.jobs else []) + ["build/%s/ok" % a.version], out / "bisect.log", check=False)
            f = failing_files(p.stdout)
            return ("main.dol" not in f) if mod == "main" else not any(file_module(x) == mod for x in f)

        def find(subset):
            if not subset or passes(subset):
                return []
            if len(subset) == 1:
                return list(subset)
            h = len(subset) // 2
            return find(subset[:h]) + find(subset[h:])

        if not passes([]):
            print("verify: %s differs even with none of its sweep units enabled: another module's units are the cause" % mod)
            continue
        got = find(units)
        print("verify: %s: %d of %d units make %s differ" % (mod, len(got), len(units), "main.dol" if mod == "main" else mod))
        found.update({s_: "hash: the %s file differs from the retail file when this unit is enabled (halving)" % mod for s_ in got})
        if mod == "main" and got:
            break
    set_marks(out, set(live))
    return found


def stage_verify(a, out):
    """The decomp's own gate for the units that match by objdiff (see the module docstring): enable only them, dtk-split, link,
    `dtk shasum`; drop the units that the split, the link or the hash refuse (static checks first, then link errors, the DOL's
    layout drift, halving) until `16 files OK`; write `verified.json`."""
    check_workcopy()
    v = a.version
    keep = set(json.loads(Path(a.matching or out / "matching.json").read_text()))
    if not (out / "plan.sweep.json").exists():
        shutil.copy(out / "plan.json", out / "plan.sweep.json")
    if not a.resume:
        for f in ("split_dropped.json", "link_dropped.json"):
            if (out / f).exists():
                (out / f).write_text("{}\n")
    rounds = 0
    pre_done = False
    while True:
        set_marks(out, keep)
        apply_enable(a, out)
        split_version(a, out)
        if not pre_done:   # the static check needs the szprobe tables and the compiled objects, not a link
            prows = json.loads((out / "plan.json").read_text())["rows"]
            risks = {} if a.no_layout else layout_risks(a, out, prows)
            risks.update(static_risks(a, out, prows))
            pre_done = True
            if risks:
                lk = dropped_of(out, "link_dropped.json")
                lk.update(risks)
                (out / "link_dropped.json").write_text(json.dumps(lk, indent=0) + "\n")
                print("verify: %d units dropped before the first link (a symbol of the version inside their range is not defined by the object)" % len(risks))
                continue
        ok, _ = link_check(a, out, "link")
        n = len(enabled_now(out))
        print("verify: round %d: %d units enabled, link %s" % (rounds, n, "16 files OK" if ok else "FAILED"))
        if ok:
            break
        found = link_culprits(a, out, (out / "link.log").read_text())
        found = {k: v_ for k, v_ in found.items() if k in set(enabled_now(out))}
        if not found and failing_files((out / "link.log").read_text()):
            # the link works, the hash does not: the DOL first (every REL embeds addresses of the DOL), then each module that still fails
            print("verify: no link error names a unit; files that differ: %s" % sorted(failing_files((out / "link.log").read_text())))
            found = hash_culprits(a, out, keep)
        elif not found:
            # a link error that no heuristic attributes: halving over everything enabled
            print("verify: no unit named by the link errors (round %d): halving" % rounds)
            cur = enabled_now(out)

            def passes(subset):
                set_marks(out, set(subset))
                apply_enable(a, out)
                split_version(a, out)
                return link_check(a, out, "bisect")[0]

            def find(subset):
                if not subset or passes(subset):
                    return []
                if len(subset) == 1:
                    return list(subset)
                h = len(subset) // 2
                return find(subset[:h]) + find(subset[h:])

            if not passes([]):
                die("the version does not link even with no sweep unit enabled")
            found = {s_: "halving: the link fails with this unit enabled" for s_ in find(cur)}
        if not found:
            die("the link or the hash fails and no unit was found: see %s" % (out / "link.log"))
        lk = dropped_of(out, "link_dropped.json")
        lk.update(found)
        (out / "link_dropped.json").write_text(json.dumps(lk, indent=0) + "\n")
        print("verify: %d units dropped by the link errors (%d so far), e.g. %s" % (len(found), len(lk), list(found.items())[:3]))
        rounds += 1
    final = enabled_now(out)
    (out / "verified.json").write_text(json.dumps(sorted(final), indent=0) + "\n")
    sp, lk = dropped_of(out, "split_dropped.json"), dropped_of(out, "link_dropped.json")
    print("verify: %d of %d objdiff matches are verified by the link (%d refused by the dtk split, %d by the link); "
          "`finalize` writes units.json = base + %s on them" % (len(final), len(keep), len(sp), len(lk), v))
    return 0


def stage_finalize(a, out):
    check_workcopy()
    base = out / "units.base.json"
    if not base.exists():
        die("no units.base.json in %s: `enable` was never run here" % out)
    units = json.loads(base.read_text())
    ok = set(json.loads(Path(a.matching or out / "verified.json").read_text()))
    n = 0
    for u in units:
        if u["source"] in ok and u.get("status") == "matching":
            add_version(u, a.version)
            n += 1
    UNITS.write_text(dump_units(units))
    print("finalize: units.json = base + %s on %d units" % (a.version, n))


def overlay(out, res):
    """The sweep rows with the verdict of `verify` applied: an objdiff match that is not in verified.json is `match-nolink` (cause
    `split`: dtk refuses the split; `link`: the link refuses it)."""
    vf = out / "verified.json"
    if not vf.exists():
        return res
    ok = set(json.loads(vf.read_text()))
    sp, lk = dropped_of(out, "split_dropped.json"), dropped_of(out, "link_dropped.json")
    res = [dict(r) for r in res]
    for r in res:
        if r["status"] == "match" and r["source"] not in ok:
            r["status"] = "match-nolink"
            r["cause"] = "split" if r["source"] in sp else "link"
            r["detail"] = sp.get(r["source"]) or lk.get(r["source"], "not enabled in the verified run")
    return res


def manifest_share(w, extra):
    """version_manifest.py's measure: the symbols of the units built from C for the version (data units included), per module,
    plus the units of `extra`; the denominator is every unit of GFZE01."""
    usa, got = collections.Counter(), collections.Counter()
    for u in w.units:
        n = len(u.get("symbols", []))
        usa[u["module"]] += n
        if w.selected(u) or u["source"] in extra:
            got[u["module"]] += n
    for u in w.frags:
        if w.selected(u):
            got[u["module"]] += len(u.get("symbols", []))
    return usa, got


def tables(a, out):
    res = overlay(out, json.loads((out / "sweep.json").read_text())["rows"])
    w = World(a.version, (out / "units.base.json").read_text() if (out / "units.base.json").exists() else None)
    usa = count_functions(w)
    have = sel_functions(w)
    mods = sorted({r["module"] for r in res} | set(usa))
    st = ("match", "match-nolink")
    print("\nPer module (units; `match` = 100 % by objdiff; `link` = of those, refused by dtk's split or by the link; code units = not data)")
    print("%-12s %6s %7s %7s %6s %6s %6s %6s %6s" % ("module", "cands", "placeab", "unplace", "cerr", "match", "link", "nomat", "codeOK"))
    tot = collections.Counter()
    for m in mods:
        rs = [r for r in res if r["module"] == m]
        c = collections.Counter(r["status"] for r in rs)
        code_ok = sum(1 for r in rs if r["status"] == "match" and not r["data"])
        row = (len(rs), len(rs) - c["unplaceable"], c["unplaceable"], c["compile-error"], c["match"] + c["match-nolink"],
               c["match-nolink"], c["nomatch"], code_ok)
        tot.update(dict(zip("abcdefgh", row)))
        print("%-12s %6d %7d %7d %6d %6d %6d %6d %6d" % ((m,) + row))
    print("%-12s %6d %7d %7d %6d %6d %6d %6d %6d" % (("total",) + tuple(tot[k] for k in "abcdefgh")))
    print("\nUnplaceable by reason (units)")
    c = collections.Counter((r["reason"], "data" if r["data"] else "code") for r in res if r["status"] == "unplaceable")
    for (why, kind), n in sorted(c.items()):
        print("  %-10s %-5s %5d" % (why, kind, n))
    print("\nObjdiff matches refused by the link (units)")
    c = collections.Counter((r["cause"], "data" if r["data"] else "code") for r in res if r["status"] == "match-nolink")
    for (why, kind), n in sorted(c.items()):
        print("  %-10s %-5s %5d" % (why, kind, n))
    print("\nNo match by cause (units; first row of each unit's worst functions; reloc-name = only symbol names differ)")
    c = collections.Counter((r.get("cause"), "data" if r["data"] else "code") for r in res if r["status"] in ("nomatch", "compile-error"))
    for (why, kind), n in sorted(c.items(), key=lambda x: str(x)):
        print("  %-13s %-5s %5d" % (why, kind, n))
    ok = {r["source"] for r in res if r["status"] == "match"}
    gain = collections.Counter(r["module"] for r in res if r["status"] == "match" and not r["data"])
    fgain = collections.Counter()
    for r in res:
        if r["status"] == "match" and not r["data"]:
            fgain[r["module"]] += r["symbols"]
    print("\nShare of the game built from C for %s, version_manifest.py's measure (symbols of every unit, data units included)" % a.version)
    u0, g0 = manifest_share(w, set())
    u1, g1 = manifest_share(w, ok)
    for m in sorted(u0):
        print("  %-12s %5d -> %5d / %5d  %5.1f%% -> %5.1f%%" % (m, g0[m], g1[m], u0[m], 100.0 * g0[m] / u0[m], 100.0 * g1[m] / u0[m]))
    print("  %-12s %5d -> %5d / %5d  %5.1f%% -> %5.1f%%" % ("total", sum(g0.values()), sum(g1.values()), sum(u0.values()),
          100.0 * sum(g0.values()) / sum(u0.values()), 100.0 * sum(g1.values()) / sum(u0.values())))
    print("\nCode functions only (units that are not data)")
    for m in mods:
        if usa[m]:
            print("  %-12s %5d -> %5d / %5d  %5.1f%% -> %5.1f%%" % (m, have[m], have[m] + fgain[m], usa[m],
                  100.0 * have[m] / usa[m], 100.0 * (have[m] + fgain[m]) / usa[m]))
    print("  %-12s %5d -> %5d / %5d  %5.1f%% -> %5.1f%%" % ("total", sum(have.values()), sum(have.values()) + sum(fgain.values()),
          sum(usa.values()), 100.0 * sum(have.values()) / sum(usa.values()),
          100.0 * (sum(have.values()) + sum(fgain.values())) / sum(usa.values())))
    near = sorted((r for r in res if r["status"] == "nomatch" and not r["data"] and r.get("bad_functions") and
                   r.get("cause") in ("reg", "insn", "reloc-addend", "missing")),
                  key=lambda r: -r.get("percent", 0))
    print("\nFragment candidates: code units not matching because of reg / insn / reloc-addend rows: %d; their functions below 100 %% (rounded to 2 decimals: 100.00 means 99.995 and more):" % len(near))
    rows = [(n, p_, sz, r["source"], r["cause"]) for r in near for n, p_, sz in r.get("bad_functions", []) if p_ >= 95.0]
    print("  %d functions at >= 95 %%" % len(rows))
    for n, p_, sz, src, cause in sorted(rows, key=lambda x: -x[1])[:80]:
        print("  %6.2f%% %-26s 0x%X  %s  (%s)" % (p_, n, sz, src, cause))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("stage", choices=["plan", "enable", "build", "report", "all", "verify", "finalize", "tables"])
    ap.add_argument("--version", default="GFZP01", choices=VERSIONS[1:])
    ap.add_argument("--out", default=".fzgx/portable/sweep")
    ap.add_argument("--only", help="enable: JSON list of unit sources to enable (default: every placeable candidate)")
    ap.add_argument("--matching", help="finalize: JSON list of unit sources (default OUT/matching.json)")
    ap.add_argument("--resume", action="store_true", help="verify: keep the units already dropped by an earlier run (a run that was stopped)")
    ap.add_argument("--no-layout", action="store_true", help="verify: do not drop the units whose object sections differ from the retail object's before linking (let the hash decide)")
    ap.add_argument("--jobs", type=int, default=0, help="ninja -j")
    ap.add_argument("--no-causes", action="store_true", help="report: skip the objdiff diff of each non-matching unit's worst function")
    a = ap.parse_args()
    out = Path(a.out)
    out = out if out.is_absolute() else ROOT / out
    out.mkdir(parents=True, exist_ok=True)
    st = a.stage
    if st in ("plan", "all"):
        stage_plan(a, out)
    if st in ("enable", "all"):
        stage_enable(a, out)
    if st in ("build", "all"):
        stage_build(a, out)
    if st in ("report", "all"):
        stage_report(a, out)
    if st in ("verify", "all"):
        stage_verify(a, out)
    if st == "finalize":
        stage_finalize(a, out)
    if st in ("tables", "all", "report", "verify"):
        tables(a, out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
