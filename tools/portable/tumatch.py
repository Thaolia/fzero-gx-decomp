#!/usr/bin/env python3
"""Function-level match of the block TUs compiled as ONE unit against the retail objects.

  python3 tools/portable/tumatch.py [--only SUBSTR] [--jobs N] [--json OUT.json] [--md OUT.md] [--csv OUT.csv]
                                    [--write-baseline] [--no-cache] [--no-variants] [--base-majority] [--head-compare] [--calibrate]
                                    [--rename OLD:NEW[,NEW2]] [--prune-triage] [--check-triage] [--prune-baseline]

Run from anywhere (it moves to the repository root). Exit 0 when no function that matched in
state/portable/tumatch_baseline.json stops matching, 1 when one does (or its TU stops compiling) or when tumatch_triage.json holds a DEAD
entry (a function that is not a symbol of its TU's units any more; in a run without --only also a file that is not a TU of the census, e.g.
a hoisted one: r720; `--check-triage` does only that check, without compiling; `--prune-triage` removes the dead entries), or when the baseline holds the rows of a TU that left the
census WITHOUT a hoist (`LEFT-CENSUS`, r730: renamed, cut or deleted without --rename: nothing measures it any more, and `compare` only reads the rows of the TUs
it measured, so it cannot say so; a hoisted TU, one `collapsed` unit of units.json, keeps its rows on purpose), 2 on a tool error.

tools/portable/tucensus.py proves that the 158 TUs made of fzgx:begin/end blocks COMPILE as one unit; it says nothing
about the code. This tool compiles each TU file the way `fzgx tu-check` does (compiler version and flags of the first
block's unit, or of the unit marked `"tu_base": true` in units.json: units.json keeps the order its tools left (a saved list is no longer re-sorted, but a hoist or a split
puts a record anywhere), so the order cannot say which compiler a TU has) and diffs the object with objdiff against the retail split object of every unit of that TU, in two-object
mode as oracle._diff does for an uncarved function. Per function:

  exact      objdiff 100 %
  pool       the code words are identical and the rows that differ are only literal-pool / data / bss bindings that the
             oracle accepts (oracle._diff matched / matched_pool): what the per-function pipeline calls a match
  reloc      the code words are identical (relocations masked) but relocation rows differ and the oracle does not
             accept them: the TU's own .rodata/.data/.bss layout is not retail's
  diff       the code differs (percent = objdiff match_percent)
  missing    the symbol is not in our object (inlined away, renamed, gone)
  nocompile  the TU does not compile

"match" = exact + pool. Single-config TU compiles, the function takes the best of the two:
  tu   the tu-check command as is (first block's flags, `-inline auto` in every REL module)
  on   the same with `-inline on,noauto` (the spelling of the collapsed units: `-inline auto` auto-inlines same-TU
       callees that retail calls, CLAUDE.md "TU truth")
and `cfg` records which one matched. Two more compiles are used only to find causes: `own` / `ownon`, the TU compiled
with the flags of the function's OWN unit (34 of 158 TUs mix several flag sets: -fp_contract off, -use_lmw_stmw on,
-inline on,noauto, another mw version; one TU compile carries only one).

Cause (non-matching function; `bucket` in the reports):
  nocompile, missing
  flags      matches under its own unit's flags (the original used #pragma or another TU); `flagdelta` in the JSON and the report says
             what differs from the TU's flags: a lmw / inline / opt delta is carried by a pragma in the unit's blocks, a `mw` delta
             (compiler version) cannot be, `sdata` is a flag to normalise in units.json
  pool       only literal-pool relocations differ (shared literal pool, @N / .rodata / .sdata2)
  layout     only .data/.bss/.sdata/.sbss relocations differ (the TU's section layout is not retail's)
  bound      the code words are identical and every relocation that differs maps to the same retail address by ONE constant
             per section (retail address - offset in our section), the constant being the start of a retail split range of
             that section: the accessed objects sit at retail's relative positions and only their names differ (a TU that
             defines the per-function section scaffolding of several functions, each named after its own owner, which the
             oracle binds one function at a time). Counted apart: st stays `reloc`, so the baseline and the totals are unchanged, except in
             a TU that is ONE unit (it owns the data it defines and the link resolves by address): st is `pool` there.
  (in a TU that is one unit a `mapped` function counts as `pool`: ninja's `mwcc_pool` step builds it so)
  mapped     the code words are identical and the diff is accepted by the oracle once the unit's own `pool` map (units.json, the
             retargeting the link applies with poolfix after every compile of that unit) is applied to a copy of our object:
             what the link does today, so the TU is only short of its collapse (the per-function copies and the section base
             of the unit pipeline still stand in for the retail objects). Counted apart like `bound`, st stays `reloc`, and
             the function is reported as triaged (cls `unit-pool-map`) without an entry in tumatch_triage.json.
  (a `flags` function whose own unit uses another compiler version than the TU compile, `own_mw` in the JSON, is reported as triaged
             with cls `mixed-compiler`: one TU compile has one version and no pragma changes it)
  view       the block names a *_PROLOGUE view macro (r480: `#define x (*(T *)&x)`) and its code differs
  decl       a `noprologue` block (compiled alone, with its own declarations) whose code differs: contested declarations
  codegen    size / opcode / regalloc: the code itself differs (inline choice, scheduling, register allocation)
  (the raw cause size / opcode / regalloc / reloc-pool / reloc-data is kept in the JSON and CSV)

--calibrate compiles the generated per-function unit of every selected unit (the exact text the link builds) with its
own flags and scores it the same way: every function must come out exact or pool (they pass the hash gate). That is
the validation of the comparison itself.
--head-compare also compiles the text of the TU at git HEAD (a scratch copy) and lists the functions whose status
changed: the effect of an uncommitted edit of the TU.

Cache: .fzgx/portable/tumatch/cache.json, key = sha256(tool, oracle.py, poolfix.py, regflow.py, command lines, text of
the TU and of every included file, the retail unit objects, the module's symbols.txt/splits.txt). A second run takes
a few seconds. Compiles and objdiff run in --jobs threads (default 4) under `nice -n 15`; the oracle pass (pool
binding of the code-identical functions) is serial.

Two classes are decided by the measurement and need no entry: `mixed-compiler` (bucket flags, the unit's mw_version is not the TU's) and
`scaffold-copy` for the bucket `bound` (the code is identical and only the names of the per-function copies differ).

Triage tools/portable/tumatch_triage.json ([{file, fn (name or list), cls, why}], same shape as staleobj_triage.json): a function
that does not match at TU level for a reason that is expected while the unit pipeline's scaffolding lives in the TU (per-function
copies, anonymous section bases, shared-pool primers) is reported as `triaged` (cls and why) and stays out of the OPEN count; it still
counts as not matching, and a triaged function that matches now is reported STALE so the entry gets removed.

Baseline state/portable/tumatch_baseline.json: `matched` = {file|function: exact|pool} (no line numbers), `summary` =
{file: [matched, functions]}. --write-baseline replaces it (with --only, only the selected files).

--rename OLD:NEW[,NEW2] (repeatable): a TU was renamed or cut (functions moved from OLD to NEW). The baseline and the triage are read
with the rows of OLD re-filed under the file that holds the function now (tools/portable/_rekey.py), so the move is not a LOST
and a NEW; --write-baseline writes the baseline and the triage file in that form. Rows that cannot be placed are listed (AMBIG).
"""
import argparse
import csv
import hashlib
import json
import os
import re
import shlex
import shutil
import struct
import subprocess
import sys
import time
from bisect import bisect_left
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(Path(__file__).resolve().parent))
import _rekey  # noqa: E402  (--rename)
TOOL_VERSION = 2
STATE = ROOT / ".fzgx/portable/tumatch"
CACHE = STATE / "cache.json"
BASELINE = ROOT / "state/portable/tumatch_baseline.json"
TRIAGE = ROOT / "tools/portable/tumatch_triage.json"
OBJDIFF = ROOT / "build/tools/objdiff-cli"
INLINE_ON = "-inline on,noauto"
MATCHED = ("exact", "pool")
RANK = {"exact": 0, "pool": 1, "reloc": 2, "codeeq": 2, "diff": 3, "missing": 4, "nocompile": 5}
OBJDIFF_TIMEOUT = 120  # one unit of interview.c (fn_17_50F0 against a 6 MB TU object) takes more than ten minutes
OP_KINDS = {"DIFF_OP_MISMATCH", "DIFF_REPLACE", "DIFF_DELETE", "DIFF_INSERT"}


def sha(data):
    return hashlib.sha256(data if isinstance(data, bytes) else data.encode()).hexdigest()


def file_sha(path):
    try:
        return sha(Path(path).read_bytes())
    except OSError:
        return "-"


TOOL_HASH = file_sha(__file__)


def load_json(path, default):
    try:
        return json.loads(Path(path).read_text())
    except (OSError, ValueError):
        return default


# --------------------------------------------------------------------------------------------------------------------
# enumeration and commands
# --------------------------------------------------------------------------------------------------------------------


def inline_on(flags):
    if re.search(r"-inline\s+\S+", flags):
        return re.sub(r"-inline\s+\S+", INLINE_ON, flags)
    return flags + " " + INLINE_ON


def enumerate_tus(p, only, majority=False):
    """{tu: {path, module, units: [{source, gen, symbols, mw, flags, target}], base: (mw, flags)}}.
    The flags of a unit are objdiff's c_flags (module flags + the unit's extra_cflags) as tufile.tu_check builds them."""
    by_tu = defaultdict(list)
    for u in p.load_units():
        if u.get("tu"):
            by_tu[u["tu"]].append(u)
    objd = p.objdiff_units()
    out = {}
    for tu, units in sorted(by_tu.items()):
        if only and not any(o in tu for o in only):
            continue
        module = tu.split("/")[1] if tu.startswith("rel/") else "main"
        rows = []
        for u in units:
            meta = objd.get(p.objdiff_unit_name(u["module"], u["source"]), {})
            if not meta:
                raise RuntimeError(f"objdiff.json has no unit {p.objdiff_unit_name(u['module'], u['source'])} (TU {tu}): it was generated for another "
                                   f"units.json or another version (configure.py --version V rewrites it; build/{p.version}/objdiff.json is the one of {p.version}). "
                                   "The flags and the target would be empty and every function `nocompile`")
            flags = meta.get("scratch", {}).get("c_flags", "").replace(" -lang=c", "")
            flags += f" -i include -i build/{p.version}/include"
            mw = u.get("mw_version") or ("GC/1.2.5n" if u["module"] == "main" else "GC/1.3.2")
            rows.append({"source": u["source"], "gen": meta.get("metadata", {}).get("source_path"),
                         "symbols": list(u["symbols"]), "pool": dict(u.get("pool") or {}), "mw": mw, "flags": flags.strip(), "target": meta.get("target_path"),
                         "module": u["module"], "tu_base": bool(u.get("tu_base"))})
        lead = next((r for r in rows if r["tu_base"]), rows[0])  # units.json `tu_base`: the unit whose compiler the one TU compile takes
        base = (lead["mw"], lead["flags"])
        if majority:  # the flag set of most of the TU's functions instead of the first unit's (units.json order is not file order)
            count = Counter()
            for r in rows:
                count[(r["mw"], r["flags"])] += len(r["symbols"])
            top = max(count.values())
            base = next((r["mw"], r["flags"]) for r in rows if count[(r["mw"], r["flags"])] == top)
        out[tu] = {"path": str(ROOT / "src" / tu), "module": module, "units": rows, "base": base}
    return out


def command(mw, flags, path, obj):
    cmd = [str(ROOT / "build/tools/wibo"), str(ROOT / "build/compilers" / mw / "mwcceppc.exe")]
    return cmd + shlex.split(flags) + ["-maxerrors", "2000", "-c", str(path), "-o", str(obj)]


def configs_of(info):
    """{name: (mw, flags)}: tu / on for the first block's group, own<i> / own<i>on for every group."""
    groups = []
    for u in info["units"]:
        g = (u["mw"], u["flags"])
        if g not in groups:
            groups.append(g)
    cfgs = {"tu": info["base"], "on": (info["base"][0], inline_on(info["base"][1]))}
    for i, g in enumerate(groups):
        cfgs[f"own{i}"] = g
        cfgs[f"own{i}on"] = (g[0], inline_on(g[1]))
    return cfgs, {g: i for i, g in enumerate(groups)}


# --------------------------------------------------------------------------------------------------------------------
# cache key (same idea as tucensus: text of every file the TU includes, `#if` ignored)
# --------------------------------------------------------------------------------------------------------------------

INC_RE = re.compile(r'^\s*#\s*include\s*([<"])([^">]+)[">]', re.M)


def include_closure(path, search, memo):
    seen = {}
    stack = [Path(path)]
    sk = tuple(map(str, search))
    while stack:
        f = stack.pop()
        if f in seen:
            continue
        ent = memo.get((f, sk))
        if ent is None:
            try:
                data = f.read_bytes()
            except OSError:
                memo[(f, sk)] = ent = (None, [])
            else:
                incs = []
                for m in INC_RE.finditer(data.decode("latin-1")):
                    for d in ([f.parent] if m.group(1) == '"' else []) + search:
                        cand = d / m.group(2)
                        if cand.is_file():
                            incs.append(cand.resolve())
                            break
                memo[(f, sk)] = ent = (sha(data), incs)
        if ent[0] is None:
            continue
        seen[f] = ent[0]
        stack.extend(ent[1])
    return seen


def search_dirs(flags):
    toks = shlex.split(flags)
    return [ROOT / toks[i + 1] for i, t in enumerate(toks) if t in ("-i", "-I", "-ir") and i + 1 < len(toks)]


def cache_key(info, memo, salt):
    h = hashlib.sha256()
    h.update(f"v{TOOL_VERSION}\0{TOOL_HASH}\0{salt}\0".encode())
    for name in ("tools/fzgx/oracle.py", "tools/fzgx/poolfix.py", "tools/fzgx/regflow.py"):
        h.update(file_sha(ROOT / name).encode())
    cfgs, _ = configs_of(info)
    for name, (mw, flags) in sorted(cfgs.items()):
        h.update(" ".join(command(mw, flags, info["path"], "OBJ")).encode())
    closure = include_closure(info["path"], search_dirs(info["base"][1]), memo)
    for f in sorted(closure, key=str):
        h.update(f"{f}\0{closure[f]}\0".encode())
    for u in info["units"]:
        h.update(f"{u['source']}\0{','.join(u['symbols'])}\0{file_sha(ROOT / u['target']) if u['target'] else '-'}\0".encode())
        h.update(json.dumps(u.get("pool") or {}, sort_keys=True).encode())  # the `mapped` bucket reads the unit's pool map
    cfg = ROOT / "config/GFZE01" / info["module"]
    for n in ("symbols.txt", "splits.txt"):
        h.update(file_sha(cfg / n).encode())
    return h.hexdigest()


# --------------------------------------------------------------------------------------------------------------------
# compile + objdiff (parallel part)
# --------------------------------------------------------------------------------------------------------------------


def compile_obj(mw, flags, path, obj):
    obj.parent.mkdir(parents=True, exist_ok=True)
    obj.unlink(missing_ok=True)
    try:
        cp = subprocess.run(["nice", "-n", "15"] + command(mw, flags, path, obj), cwd=ROOT, text=True,
                            errors="replace", capture_output=True, timeout=600)
    except (subprocess.TimeoutExpired, OSError) as e:
        return False, str(e)
    text = "\n".join(l for l in (cp.stdout + cp.stderr).splitlines() if "Usage Warning" not in l and "MWCIncludes" not in l)
    return cp.returncode == 0 and obj.is_file(), text[-600:]


class Diff:
    """objdiff's JSON of one unit against our TU object. The `left` side (the retail unit) is small and decoded at once;
    the `right` side holds every function of our TU (megabytes) and is decoded only when a function is not exact."""

    def __init__(self, text):
        self.text = text
        dec = json.JSONDecoder()
        i = text.index("{", text.index('"left"'))
        self.left, self._rpos = dec.raw_decode(text, i)
        self._right = None

    @property
    def right(self):
        if self._right is None:
            dec = json.JSONDecoder()
            self._right, _ = dec.raw_decode(self.text, self.text.index("{", self.text.index('"right"', self._rpos)))
        return self._right


def objdiff_unit(target, obj):
    try:
        cp = subprocess.run(["nice", "-n", "15", str(OBJDIFF), "diff", "-1", str(target), "-2", str(obj), "-o", "-",
                             "--format", "json"], cwd=ROOT, text=True, capture_output=True, timeout=OBJDIFF_TIMEOUT)
    except subprocess.TimeoutExpired:
        return "timeout"
    if cp.returncode != 0:
        return None
    return Diff(cp.stdout)


def kind(row):
    return row.get("diff_kind") or "DIFF_NONE"


def reloc_name(row, syms):
    r = row.get("instruction", {}).get("relocation")
    if not r:
        return None
    i = r.get("target_symbol")
    return syms[i].get("name", "") if isinstance(i, int) and 0 <= i < len(syms) else ""


def reloc_kind(row, syms):
    """objdiff's kind of the relocation target (SYMBOL_FUNCTION / SYMBOL_OBJECT / None when it is undefined)."""
    r = row.get("instruction", {}).get("relocation")
    i = r.get("target_symbol") if r else None
    return syms[i].get("kind") if isinstance(i, int) and 0 <= i < len(syms) else None


POOL_SECTIONS = (".rodata", ".sdata2", ".sbss2")


def reloc_bucket(names, section_of=None):
    """reloc-pool when only literals / strings (@N, .rodata, .sdata2, jump tables) are involved, else reloc-data (a
    .data/.bss/.sdata/.sbss base or a lbl_ object of the DOL). `section_of(name)` gives the section of a symbol our object
    defines (a primed literal table of ours is a literal, a `_gap_` filler of the layout scaffolding is data, and only the
    section tells them apart)."""
    def pool(n):
        sec = section_of(n) if section_of else None
        if sec:
            return sec in POOL_SECTIONS
        return bool(re.match(r"@\d+$", n)) or "rodata" in n or "sdata2" in n or "sbss2" in n or n.startswith("jumptable_")
    return "reloc-pool" if names and all(pool(n) or not n for n in names) else "reloc-data"


def same_callee(a, b, kinds):
    """Both sides of a differing row name the same function: a call whose callee our TU defines (SYMBOL_FUNCTION) and
    retail's unit object leaves undefined. It says nothing about the data layout, so it must not turn a literal-pool
    difference into reloc-data. Decided by the symbol kind, not by the name: data globals are named too."""
    return bool(a) and a == b and "SYMBOL_FUNCTION" in kinds


REG_RE = re.compile(r"\b[rf]\d+\b")
SPR_RE = re.compile(r"\bcr\d\b")


def classify(lrows, rrows, lsyms, rsyms, section_of=None):
    """Raw cause of a function whose code words differ, from objdiff's aligned rows:
    size / opcode (structure), regalloc (a register differs), reloc-data / reloc-pool (only immediates and relocation
    targets differ: a data/bss base or a literal pool that is not retail's: the displacement words follow the base),
    imm (immediates differ with no relocation in sight)."""
    if len(lrows) != len(rrows):
        return "size"
    names, reg, imm, op = [], False, False, False
    for l, r in zip(lrows, rrows):
        if kind(l) == "DIFF_NONE" and kind(r) == "DIFF_NONE":
            continue
        if kind(l) in OP_KINDS or kind(r) in OP_KINDS:
            op = True
            continue
        fl, fr = l.get("instruction", {}).get("formatted", ""), r.get("instruction", {}).get("formatted", "")
        if fl.split(" ")[0] != fr.split(" ")[0]:
            op = True
        elif REG_RE.findall(fl) != REG_RE.findall(fr):
            reg = True
        else:
            imm = True
        nl, nr = reloc_name(l, lsyms), reloc_name(r, rsyms)
        if not same_callee(nl, nr, (reloc_kind(l, lsyms), reloc_kind(r, rsyms))):
            names += [n for n in (nl, nr) if n]
    if op:
        return "opcode"
    if reg:
        return "regalloc"
    if imm or names:
        return reloc_bucket(names, section_of) if names else "imm"
    return "regalloc"


class ObjIndex:
    """What objdiff would compare, without objdiff: per function the code words (relocation fields masked) and the
    relocations (offset in the function, type, target symbol name, addend). Equal signatures = objdiff 100 %."""

    def __init__(self, path):
        from fzgx import poolfix
        self.elf = poolfix.Elf(Path(path).read_bytes())
        self.syms = self.elf.symbols()
        self.exec = {sec["index"]: sec for sec in self.elf.sections if sec["flags"] & 4}
        self.funcs = {}
        for sym in self.syms:
            if sym["shndx"] in self.exec and sym["name"] not in self.funcs:
                self.funcs[sym["name"]] = sym
        self.rel = {}
        for rsec in self.elf.sections:
            if rsec["type"] == 4:
                ents = sorted(struct.unpack_from(">IIi", self.elf.data, pos)
                              for pos in range(rsec["offset"], rsec["offset"] + rsec["size"], 12))
                self.rel[rsec["info"]] = ([e[0] for e in ents], ents)
        self._poolfix = poolfix

    def locate(self, name):
        """(section name, offset) of a symbol this object defines, or None."""
        if not hasattr(self, "_loc"):
            secs = {s["index"]: s["name"] for s in self.elf.sections}
            self._loc = {}
            for sym in self.syms:
                if sym["shndx"] and sym["shndx"] in secs and sym["name"] not in self._loc:
                    self._loc[sym["name"]] = (secs[sym["shndx"]], sym["value"])
        return self._loc.get(name)

    def sig(self, name):
        sym = self.funcs.get(name)
        if sym is None:
            return None
        text = self.exec[sym["shndx"]]
        lo, hi = sym["value"], sym["value"] + sym["size"]
        buf = self._poolfix.masked_code(self.elf, text, lo, hi - lo)
        n = len(buf) // 4
        words = struct.unpack(f">{n}I", bytes(buf[:n * 4]))
        offs, ents = self.rel.get(sym["shndx"], ([], []))
        # `defined`: objdiff also looks at a target that this object defines (retail's unit object has it undefined)
        rels = tuple((o - lo, i & 255, self.syms[i >> 8]["name"], a, self.syms[i >> 8]["shndx"] != 0)
                     for o, i, a in ents[bisect_left(offs, lo):bisect_left(offs, hi)])
        return words, rels


def anonymous(name):
    """A compiler/splitter local (@N literal, ...rodata.N section base, $N static): objdiff compares what it holds,
    not its name, so equal names prove nothing."""
    return name.startswith(("@", "...")) or "$" in name or not name


def quick_verdict(tsig, osig):
    """exact only when the words and the relocations agree and no relocation goes to an anonymous local (the signatures
    would call `@12` against `@12` equal while objdiff looks at the bytes of both). A target defined on one side only
    (`lbl_1_data_2A0C0` defined by our TU, undefined in retail's unit object) already differs in the signature."""
    if tsig is None or osig is None:
        return "missing"
    if tsig[0] != osig[0]:
        return "diff"
    if tsig[1] != osig[1]:
        return "codeeq"
    # a target defined by either object (a data symbol of retail's unit that our TU defines too): objdiff compares its bytes
    return "codeeq" if any(anonymous(r[2]) or r[4] for r in tsig[1]) else "exact"


def approx_entry(tsig, osig, verdict):
    """Entry from the signatures alone (objdiff failed or timed out): positional word score, structure from the words."""
    if verdict == "exact":
        return {"st": "exact", "pct": 100.0}
    if verdict == "missing":
        return {"st": "missing", "pct": 0.0}
    tw, ow = tsig[0], osig[0]
    n = max(len(tw), len(ow), 1)
    bad = sum(1 for a, b in zip(tw, ow) if a != b) + abs(len(tw) - len(ow))
    pct = round(100.0 * (n - bad) / n, 2)
    if verdict == "codeeq":
        names = [r[2] for r in tsig[1] if r not in osig[1]] + [r[2] for r in osig[1] if r not in tsig[1]]
        return {"st": "codeeq", "pct": pct, "cause": reloc_bucket(names) if names else "unverified", "approx": True}
    if len(tw) != len(ow):
        cause = "size"
    elif any((a >> 26) != (b >> 26) for a, b in zip(tw, ow)):
        cause = "opcode"
    else:
        cause = "regalloc"
    return {"st": "diff", "pct": pct, "cause": cause, "approx": True}


def score_unit(unit, obj, oidx, stats):
    """{function: {st, pct, cause}} of one retail unit against our object. st: exact | codeeq | diff | missing.
    codeeq = code words equal, relocations differ (the oracle pass decides pool / reloc). The signatures decide exact
    without objdiff; objdiff runs only for a unit with a function that is not exact (percent, rows)."""
    target = ROOT / unit["target"]
    tidx = ObjIndex(target)
    section_of = lambda n: (oidx.locate(n) or (None,))[0]  # noqa: E731
    sigs = {n: (tidx.sig(n), oidx.sig(n)) for n in unit["symbols"]}
    verdict = {n: quick_verdict(*sigs[n]) for n in unit["symbols"]}
    out = {n: {"st": "exact", "pct": 100.0} for n in unit["symbols"] if verdict[n] == "exact"}
    if len(out) == len(unit["symbols"]):
        stats["quick"] += len(out)
        return out
    data = objdiff_unit(target, oidx.path)
    if not isinstance(data, Diff):
        stats["approx" if data == "timeout" else "objdiff_fail"] += len(unit["symbols"]) - len(out)
        return {n: out.get(n) or approx_entry(*sigs[n], verdict[n]) for n in unit["symbols"]}
    left = {x["name"]: x for x in data.left["symbols"] if x.get("kind") == "SYMBOL_FUNCTION"}
    right = None
    for name in unit["symbols"]:
        l = left.get(name)
        if l is None:
            out[name] = approx_entry(*sigs[name], verdict[name])
            continue
        pct = float(l.get("match_percent", 0.0))
        if name in out:  # the signatures said exact: objdiff must agree
            stats["agree" if pct >= 100.0 else "DISAGREE"] += 1
            continue
        if pct >= 100.0:
            stats["objdiff_only_exact"] += 1
            out[name] = {"st": "exact", "pct": 100.0}
            continue
        if right is None:
            right = {x["name"]: x for x in data.right["symbols"] if x.get("kind") == "SYMBOL_FUNCTION"}
        r = right.get(name)
        if r is None:
            out[name] = {"st": "missing", "pct": 0.0}
            continue
        lrows, rrows = l.get("instructions", []), r.get("instructions", [])
        if verdict[name] == "codeeq":
            pairs = [(reloc_name(a, data.left["symbols"]) or "", reloc_name(b, data.right["symbols"]) or "", kind(a) != "DIFF_NONE",
                      kind(b) != "DIFF_NONE", (reloc_kind(a, data.left["symbols"]), reloc_kind(b, data.right["symbols"])))
                     for a, b in zip(lrows, rrows)]
            names = [nl for nl, nr, da, db, ks in pairs if da and not same_callee(nl, nr, ks)]
            names += [nr for nl, nr, da, db, ks in pairs if db and not same_callee(nl, nr, ks)]
            out[name] = {"st": "codeeq", "pct": round(pct, 2), "cause": reloc_bucket(names, section_of)}
        else:
            out[name] = {"st": "diff", "pct": round(pct, 2),
                         "cause": classify(lrows, rrows, data.left["symbols"], data.right["symbols"], section_of)}
    return out


def phase1(tu, info, variants):
    """Compile the configs of the TU and score the units under each, lazily: `tu` for every unit, `on` for the units that
    have a function that is not exact under `tu`, the own-flags compiles for the units that still have one.
    Returns {scores: {cfg: {function: ent}}, objs: {cfg: obj}, err, cfgs}."""
    cfgs, _ = configs_of(info)
    stem = tu.replace("/", "__")
    objs, scored, compiled, oidxs = {}, {}, {}, {}
    stats = Counter()

    def obj_of(name):
        key = cfgs[name]
        if key not in compiled:
            obj = STATE / "obj" / f"{stem}.{name}.o"
            ok, text = compile_obj(key[0], key[1], info["path"], obj)
            compiled[key] = (obj if ok else None, text)
        objs[name] = compiled[key][0]
        return objs[name]

    def score(name, units):
        key = cfgs[name]
        scores.setdefault(name, {})
        obj = obj_of(name)
        for u in units:
            ck = (key, u["source"])
            if ck not in scored:
                if obj and key not in oidxs:
                    oidxs[key] = ObjIndex(obj)
                    oidxs[key].path = obj
                scored[ck] = score_unit(u, obj, oidxs[key], stats) if obj else {
                    s: {"st": "nocompile", "pct": 0.0, "cause": "nocompile"} for s in u["symbols"]}
            scores[name].update(scored[ck])

    scores = {}
    score("tu", info["units"])
    err = compiled[cfgs["tu"]][1] if objs["tu"] is None else None
    if err is None:
        gidx = {g: i for i, g in enumerate(dict.fromkeys((u["mw"], u["flags"]) for u in info["units"]))}
        needy = [u for u in info["units"] if any(scores["tu"][s]["st"] != "exact" for s in u["symbols"])]
        if needy:
            score("on", needy)
            needy = [u for u in needy if any(scores["tu"][s]["st"] != "exact" and scores["on"][s]["st"] != "exact"
                                             for s in u["symbols"])]
        if variants:
            for u in needy:
                g = gidx[(u["mw"], u["flags"])]
                for name in (f"own{g}", f"own{g}on"):
                    if cfgs[name] not in (cfgs["tu"], cfgs["on"]):
                        score(name, [u])
    return {"scores": scores, "objs": objs, "err": err, "cfgs": cfgs, "stats": dict(stats)}


# --------------------------------------------------------------------------------------------------------------------
# oracle pass (serial) and assembly of the result
# --------------------------------------------------------------------------------------------------------------------


SPLIT_START_RE = re.compile(r"^\s+(\.\w+)\s+start:0x([0-9A-Fa-f]+)")
_RANGE_STARTS = {}


def range_starts(module):
    """{section: {start of a retail split range}} of a module (config splits.txt)."""
    if module not in _RANGE_STARTS:
        out = defaultdict(set)
        path = ROOT / "config/GFZE01" / module / "splits.txt"
        for ln in (path.read_text().splitlines() if path.is_file() else []):
            m = SPLIT_START_RE.match(ln)
            if m:
                out[m.group(1)].add(int(m.group(2), 16))
        _RANGE_STARTS[module] = out
    return _RANGE_STARTS[module]


_OBJ_MEMO = {}


def obj_index(path):
    key = str(path)
    if key not in _OBJ_MEMO:
        _OBJ_MEMO[key] = ObjIndex(path)
    return _OBJ_MEMO[key]


def bound_layout(project, module, target, obj, fn):
    """True when the code of `fn` is identical and every relocation that differs from the retail unit object resolves to
    the same retail address through one constant per section (see `bound` in the module doc). A literal of ours (@N)
    or an unknown symbol is not decided here: the function stays a plain reloc."""
    tsig, osig = obj_index(target).sig(fn), obj_index(obj).sig(fn)
    if tsig is None or osig is None or tsig[0] != osig[0] or len(tsig[1]) != len(osig[1]):
        return False
    syms, ours = project.symbols(module), obj_index(obj)
    shift = defaultdict(set)
    for a, b in zip(tsig[1], osig[1]):
        if a[:2] != b[:2]:
            return False
        if a[2] == b[2] and a[3] == b[3]:
            continue
        s = syms.get(a[2])
        if s is None:
            m = re.fullmatch(r"(.+)_([0-9A-Fa-f]{8})", a[2])
            s = syms.get(m[1]) if m else None
        where = None if b[2].startswith("@") else ours.locate(b[2])
        if s is None or where is None or where[0] != s.section:
            return False
        shift[where[0]].add(s.addr + a[3] - (where[1] + b[3]))
    starts = range_starts(module)
    return bool(shift) and all(len(k) == 1 and next(iter(k)) in starts[sec] for sec, k in shift.items())


def mapped_by_unit_pool(project, u, obj, fn):
    """True when the oracle accepts `fn` in a copy of `obj` after the unit's units.json `pool` map is applied (poolfix.apply,
    the retargeting of the link). Only for code-identical functions (`codeeq`); the copy is a scratch file."""
    from fzgx import oracle, poolfix
    mapping = dict(u.get("pool") or {})
    if not mapping:
        return False
    tmp = STATE / "obj" / f"mapped.{os.getpid()}.o"
    try:
        shutil.copyfile(obj, tmp)
        poolfix.apply(tmp, mapping)
        d = oracle._diff(project, u["module"], fn, "", 0, target=ROOT / u["target"], base=tmp)
        return bool(d.ok and (d.matched or d.matched_pool))
    except Exception:  # a unit the map cannot be applied to is simply not mapped
        return False
    finally:
        tmp.unlink(missing_ok=True)


def resolve(project, info, module, unit_of, objs, ent, cfg, fn):
    """codeeq -> pool | reloc through oracle._diff (pool / interior / bss binding rules of the per-function check)."""
    from fzgx import oracle
    if ent["st"] != "codeeq":
        return ent
    if ent.get("approx"):  # objdiff timed out on this unit: the oracle would run the same objdiff again
        return dict(ent, st="reloc")
    u = unit_of[fn]
    d = oracle._diff(project, u["module"], fn, "", 0, target=ROOT / u["target"], base=objs[cfg])
    if d.ok and (d.matched or d.matched_pool):
        return dict(ent, st="pool", pct=round(d.percent_adjusted, 2))
    if mapped_by_unit_pool(project, u, objs[cfg], fn):
        # a TU that is ONE unit owns the data its object defines and links through ninja's `mwcc_pool` step: scored as the link builds it
        return dict(ent, st="pool" if len(info["units"]) == 1 else "reloc", mapped=True)
    if bound_layout(project, module, ROOT / u["target"], objs[cfg], fn):
        if len(info["units"]) == 1:  # the one unit owns the data its object defines: the link resolves by address, names do not matter
            return dict(ent, st="pool", bound=True)
        return dict(ent, st="reloc", bound=True)
    return dict(ent, st="reloc")


def block_info(path):
    """{block: (flags, text)} of a TU file."""
    out, cur, buf = {}, None, []
    for ln in Path(path).read_text(errors="replace").splitlines():
        m = re.match(r"^/\* fzgx:begin (\w+)((?: [a-z]+)*) \*/\s*$", ln)
        if m and cur is None:
            cur, buf = (m.group(1), set(m.group(2).split())), []
            continue
        m = re.match(r"^/\* fzgx:end (\w+) \*/\s*$", ln)
        if m and cur is not None:
            out[cur[0]] = (cur[1], "\n".join(buf))
            cur = None
            continue
        if cur is not None:
            buf.append(ln)
    return out


VIEW_RE = re.compile(r"\b\w+_PROLOGUE\b")


def bucket(f):
    c = f.get("cause", "")
    if f["st"] in MATCHED:
        return "match"
    if f.get("approx"):
        return "timeout"  # objdiff did not finish on its unit: word comparison only
    if f["st"] == "missing":
        return "missing"
    if c in ("nocompile", "missing", "flags"):
        return c
    if f.get("mapped"):
        return "mapped"
    if f.get("bound"):
        return "bound"
    if c == "reloc-pool":
        return "pool"
    if c == "reloc-data":
        return "layout"
    if f.get("view"):
        return "view"
    if f.get("np"):
        return "decl"
    return "codegen"  # size / opcode / regalloc / imm


def flag_delta(base, unit):
    """What separates a unit's own compile from the TU's (first unit's): `mw` (a pragma cannot select the compiler: the TU mixes
    compiler versions), `lmw` (#pragma use_lmw_stmw), `inline` (#pragma auto_inline), `opt` (optimization_level / optimize_for_size /
    scheduling), `sdata` (no pragma: the unit's flag has to be normalised in units.json), `other`."""
    (bmw, bfl), (umw, ufl) = base, unit
    out = []
    if umw != bmw:
        out.append(f"mw {umw} (TU {bmw})")

    def state(fl):
        inl = re.findall(r"-inline\s+(\S+)", fl)
        o = re.findall(r"-O(\S+)", fl)
        opt = re.findall(r"-opt\s+(\S+)", fl)
        return {"lmw": "on" if re.search(r"-use_lmw_stmw\s+on", fl) else "off", "inline": inl[-1] if inl else "auto",
                "opt": (opt[-1] if opt else (o[-1] if o else "4,p")), "sdata": "".join(re.findall(r"-sdata2?\s+(\d+)", fl)[-2:])}
    b, u = state(bfl), state(ufl)
    out += [f"{k} {b[k]}->{u[k]}" for k in b if b[k] != u[k]]
    return ", ".join(out) or "other"


def finish_tu(project, tu, info, p1):
    """Serial pass: pool binding through the oracle, best config per function, causes."""
    module = info["module"]
    cfgs, gidx = p1["cfgs"], {g: i for i, g in enumerate(dict.fromkeys((u["mw"], u["flags"]) for u in info["units"]))}
    unit_of = {s: u for u in info["units"] for s in u["symbols"]}
    blocks = block_info(info["path"])
    res = {"module": module, "nunits": len(info["units"]), "ngroups": len(gidx), "base_mw": info["base"][0], "mixed": len(gidx) > 1,
           "compile": "ok" if p1["err"] is None else "fail", "error": p1["err"], "stats": p1.get("stats", {}), "funcs": {}}
    for u in info["units"]:
        g = gidx[(u["mw"], u["flags"])]
        for fn in u["symbols"]:
            sc = p1["scores"]
            cand = []
            for cfg in ("tu", "on"):
                if fn in sc.get(cfg, {}):
                    e = resolve(project, info, module, unit_of, p1["objs"], sc[cfg][fn], cfg, fn)
                    cand.append((RANK[e["st"]], -e["pct"], cfg, e))
            cand.sort(key=lambda x: x[:2])
            _, _, cfg, e = cand[0]
            f = dict(e, unit=Path(u["source"]).stem, cfg=cfg)
            if f["st"] not in MATCHED and p1["err"] is None:
                f["tu_pct"] = sc["tu"][fn]["pct"]
                for own in (f"own{g}", f"own{g}on"):
                    if fn in sc.get(own, {}) and p1["objs"].get(own):
                        oe = resolve(project, info, module, unit_of, p1["objs"], sc[own][fn], own, fn)
                        if oe["st"] in MATCHED:
                            f["cause"] = "flags"
                            f["own"] = own[len(f"own{g}"):] or "as-is"
                            f["flagdelta"] = flag_delta(info["base"], (u["mw"], u["flags"]))
                            if cfgs[own][0] != cfgs["tu"][0]:
                                f["own_mw"] = cfgs[own][0]  # another compiler version: no pragma of one TU compile reaches it
                            break
            bl = blocks.get(fn)
            if bl:
                if "noprologue" in bl[0]:
                    f["np"] = True
                if VIEW_RE.search(bl[1]):
                    f["view"] = True
            f["bucket"] = bucket(f)
            res["funcs"][fn] = f
    return res


# --------------------------------------------------------------------------------------------------------------------
# calibration and HEAD comparison
# --------------------------------------------------------------------------------------------------------------------


def calibrate(project, tu, info):
    """Every unit's generated source (what the link compiles) under its own flags: all functions must match."""
    res = {}
    for i, u in enumerate(info["units"]):
        src = ROOT / u["gen"] if u.get("gen") else None
        if src is None or not src.is_file():
            res.update({s: {"st": "missing", "pct": 0.0, "why": "no generated source"} for s in u["symbols"]})
            continue
        obj = STATE / "calib" / (tu.replace("/", "__") + f".{i}.o")
        ok, text = compile_obj(u["mw"], u["flags"], src, obj)
        if not ok:
            res.update({s: {"st": "nocompile", "pct": 0.0, "why": text[-200:]} for s in u["symbols"]})
            continue
        if u["pool"]:  # what ninja's mwcc_pool rule does after the compile: the unit's literal/bss bases take retail names
            from fzgx import poolfix
            poolfix.apply(obj, u["pool"])
        oi = ObjIndex(obj)
        oi.path = obj
        sc = score_unit(u, obj, oi, Counter())
        unit_of = {s: u for s in u["symbols"]}
        for fn, e in sc.items():
            res[fn] = resolve(project, info, info["module"], unit_of, {"c": obj}, e, "c", fn)
    return res


def head_text(tu):
    cp = subprocess.run(["git", "show", f"HEAD:src/{tu}"], cwd=ROOT, capture_output=True)
    return cp.stdout.decode("latin-1") if cp.returncode == 0 else None


def head_compare(project, tu, info):
    """Compile the HEAD text of the TU (scratch copy, same flags, the TU's directory added for quoted includes) and
    score it under the `tu` and `on` configs. None when the file is unchanged."""
    cur = Path(info["path"]).read_text(errors="replace")
    old = head_text(tu)
    if old is None or old == cur:
        return None
    scratch = STATE / "head" / (tu.replace("/", "__"))
    scratch.parent.mkdir(parents=True, exist_ok=True)
    src = scratch.with_suffix(".c")
    src.write_text(old, encoding="latin-1")
    extra = " -i " + os.path.relpath(Path(info["path"]).parent, ROOT)
    hinfo = dict(info, path=str(src), base=(info["base"][0], info["base"][1] + extra),
                 units=[dict(u, flags=u["flags"] + extra) for u in info["units"]])
    p1 = phase1(tu + ".head", hinfo, variants=False)
    return finish_tu(project, tu, hinfo, p1)


# --------------------------------------------------------------------------------------------------------------------
# run / baseline / reports
# --------------------------------------------------------------------------------------------------------------------


def run(args):
    from fzgx.project import Project
    project = Project()
    tus = enumerate_tus(project, args.only, args.base_majority)
    if args.only and not tus:
        print(f"tumatch: WARNING no block TU matches --only {args.only}: a hoisted (collapsed) TU is one unit and is not in this census", file=sys.stderr)
    from fzgx import tufile
    for tu, info in tus.items():
        try:
            note = tufile.trailers_note(tu, tufile.parse(Path(info["path"]).read_text(errors="replace")))
        except (OSError, ValueError):  # an unterminated block is another tool's finding, not a reason to stop the census
            note = None
        if note:
            print("tumatch: NOTE " + note, file=sys.stderr)
    salt = "variants" if not args.no_variants else "novariants"
    cache = {} if args.no_cache else load_json(CACHE, {})
    memo = {}
    t0 = time.time()
    keys = {tu: cache_key(info, memo, salt) for tu, info in tus.items()}
    result = {"tus": {}, "tool": TOOL_VERSION}
    todo = []
    for tu in tus:
        e = cache.get(tu)
        if e and e.get("key") == keys[tu]:
            result["tus"][tu] = dict(e["res"], cached=True)
        else:
            todo.append(tu)
    if todo:
        project.symbols(tus[todo[0]]["module"])  # warm the lazy indexes before anything shares them
        with ThreadPoolExecutor(max_workers=max(1, args.jobs)) as ex:
            raws = list(ex.map(lambda tu: (tu, phase1(tu, tus[tu], not args.no_variants)), todo))
        result["secs_compile_diff"] = round(time.time() - t0, 1)
        for tu, p1 in raws:
            res = finish_tu(project, tu, tus[tu], p1)
            result["tus"][tu] = dict(res, cached=False)
            if cache_key(tus[tu], {}, salt) == keys[tu]:  # sources unchanged while we measured
                cache[tu] = {"key": keys[tu], "res": res}
        if not args.no_cache:
            STATE.mkdir(parents=True, exist_ok=True)
            tmp = CACHE.with_suffix(f".{os.getpid()}.tmp")
            tmp.write_text(json.dumps(cache))
            tmp.replace(CACHE)
    if args.head_compare:
        result["head"] = {}
        for tu, info in tus.items():
            h = head_compare(project, tu, info)
            if h is not None:
                result["head"][tu] = h
    if args.calibrate:
        result["calibration"] = {}
        for tu, info in tus.items():
            result["calibration"][tu] = calibrate(project, tu, info)
    result["secs"] = round(time.time() - t0, 1)
    return result, tus


def load_triage(entries=None):
    """{(src/<tu>, function): entry} from tools/portable/tumatch_triage.json (or from `entries`, the same file re-filed by --rename)."""
    out = {}
    for e in (load_json(TRIAGE, []) if entries is None else entries):
        fns = e["fn"] if isinstance(e["fn"], list) else [e["fn"]]
        for fn in fns:
            out[(e["file"], fn)] = e
    return out


def auto_triage(r, f):
    """Class of a function that needs no entry in tumatch_triage.json: the verdict is decided by the measurement itself.
    mixed-compiler: the code matches under the unit's own flags and that unit is compiled with another MWCC version than the
    TU's first block (one TU compile carries one version). scaffold-copy: bucket `bound` (code identical, every differing
    relocation maps to the same retail address by one constant per section: only the names of the per-function copies differ)."""
    if f.get("bucket") == "flags" and f.get("own_mw") and f["own_mw"] != r.get("base_mw"):
        return "mixed-compiler"
    if f.get("bucket") == "bound":
        return "scaffold-copy"
    return None


def apply_triage(result, triage):
    """Marks the non-matching functions of `result` that the triage lists (or `auto_triage` decides); returns the STALE keys
    (listed, but matching or gone)."""
    seen = set()
    for tu, r in result["tus"].items():
        for fn, f in r["funcs"].items():
            e = triage.get((f"src/{tu}", fn))
            if e is None:
                if f["st"] not in MATCHED and (c := auto_triage(r, f)):
                    f["triaged"] = c
                    f["triaged_auto"] = True
                continue
            seen.add((f"src/{tu}", fn))
            if f["st"] not in MATCHED:
                f["triaged"] = e["cls"]
    for r in result["tus"].values():
        for f in r["funcs"].values():
            if f["st"] not in MATCHED and "triaged" not in f:
                if f.get("bucket") == "mapped":
                    f["triaged"] = "unit-pool-map"
                elif f.get("bucket") == "flags" and f.get("own_mw"):
                    f["triaged"] = "compiler-version"
    selected = {f"src/{tu}" for tu in result["tus"]}
    return sorted(f"{k[0]}|{k[1]}" for k in triage if k[0] in selected and (k not in seen or
                  result["tus"][k[0][4:]]["funcs"][k[1]]["st"] in MATCHED))


def dead_triage(tus, triage, full):
    """[(`file|function`, why)]: entries of tumatch_triage.json that name nothing the census measures. `tus` is enumerate_tus' result.
    A function that is no symbol of any unit of its TU (moved to another TU by a recut: d67699c1 moved fn_1_A8FA0 from driver.c to
    print.c and left its entry), and, in a run over every TU (`full`: no --only), a file that is not a TU of the census (hoisted or
    collapsed, renamed, cut or gone: an entry of a hoisted TU can never apply, the apply_triage below only sees measured functions)."""
    out = []
    for (file, fn), _e in sorted(triage.items()):
        info = tus.get(file[4:]) if file.startswith("src/") else None
        if info is not None:
            if not any(fn in u["symbols"] for u in info["units"]):
                out.append((f"{file}|{fn}", "the function is not a symbol of any unit of this TU any more (moved by a recut, renamed): re-file the entry with --rename OLD:NEW or remove it"))
        elif full:
            out.append((f"{file}|{fn}", "the file is not a TU of the census (hoisted or collapsed, renamed, cut or gone): remove the entry (--prune-triage) or re-file it with --rename OLD:NEW"))
    return out


def census_units(project, only=()):
    """{tu: {"units": [{"symbols": [...]}]}}: the TUs of the census (units.json records that carry a `tu`) and their symbols, as
    enumerate_tus lists them but without objdiff.json: the triage check must still judge right after a recut or a hoist, before
    configure.py has rewritten it."""
    out = {}
    for u in project.load_units():
        if u.get("tu") and (not only or any(o in u["tu"] for o in only)):
            out.setdefault(u["tu"], {"units": []})["units"].append({"symbols": list(u["symbols"])})
    return out


def baseline_gaps(baseline, units):
    """(hoisted, left): the TUs whose rows the baseline holds and that are not in the census any more ({file: rows}, r730).
    `hoisted`: a `collapsed` unit of units.json has that file as its source (the hoist made it one unit: the link, `ninja` and the MWCC
    gate compare it with retail byte for byte, so nothing escapes); the rows stay on purpose (they guard a TU that is cut into blocks
    again). `left`: no such unit (the file was renamed, cut or deleted, or its units lost their `tu` without a collapse): its functions
    are checked by nobody, and `compare` cannot say so (it only reads the rows of the TUs it measured): re-file with --rename OLD:NEW, or --prune-baseline when the TU is deleted."""
    census = {u["tu"] for u in units if u.get("tu")}
    collapsed = {u["source"] for u in units if u.get("collapsed") and u.get("source")}
    rows = Counter(k.split("|")[0] for k in baseline.get("matched", {}))
    hoisted, left = {}, {}
    for f, n in sorted(rows.items()):
        rel = f[4:] if f.startswith("src/") else f
        if rel in census:
            continue
        (hoisted if rel in collapsed else left)[f] = n
    return hoisted, left


def report_baseline_gaps(baseline, units):
    """Prints the verdict of baseline_gaps; True when a TU left the census without a hoist."""
    hoisted, left = baseline_gaps(baseline, units)
    for f, n in left.items():
        print(f"LEFT-CENSUS {f}: {n} baseline row(s), not a TU of the census and no collapsed unit: nothing measures it any more "
              f"(renamed or cut: --rename OLD:NEW; deleted: --prune-baseline)")
    print(f"tumatch: baseline: {len(hoisted)} hoisted TU(s) keep {sum(hoisted.values())} row(s) (harmless: the link checks them, "
          f"and they guard a TU cut into blocks again), {len(left)} left the census without a hoist")
    return bool(left)


def prune_triage(entries, dead):
    """`entries` (tumatch_triage.json as a list) without the functions of `dead` ({`file|function`}); an entry left with no function goes."""
    out = []
    for e in entries:
        fns = e["fn"] if isinstance(e["fn"], list) else [e["fn"]]
        keep = [f for f in fns if f"{e['file']}|{f}" not in dead]
        if not keep:
            continue
        out.append(e if len(keep) == len(fns) else dict(e, fn=keep if isinstance(e["fn"], list) else keep[0]))
    return out


def totals(res):
    c = Counter(f["st"] for f in res["funcs"].values())
    return {"n": len(res["funcs"]), "exact": c["exact"], "pool": c["pool"], "reloc": c["reloc"], "diff": c["diff"],
            "missing": c["missing"], "nocompile": c["nocompile"]}


def nmatch(res):
    t = totals(res)
    return t["exact"] + t["pool"]


def matched_keys(result):
    return {f"src/{tu}|{fn}": f["st"] for tu, r in result["tus"].items() for fn, f in r["funcs"].items()
            if f["st"] in MATCHED}


def compare(result, baseline, tus):
    sel = {f"src/{t}" for t in tus}
    base = {k: v for k, v in baseline.get("matched", {}).items() if k.split("|")[0] in sel}
    now = matched_keys(result)
    allnow = {f"src/{tu}|{fn}": f["st"] for tu, r in result["tus"].items() for fn, f in r["funcs"].items()}
    return sorted(k for k in base if k not in now), sorted(k for k in now if k not in base), allnow


def write_baseline(result, tus, rekey=None):
    old = load_json(BASELINE, {})
    if rekey:
        old = rekey.tumatch_baseline(old)
    sel = {f"src/{t}" for t in tus}
    matched = {k: v for k, v in old.get("matched", {}).items() if k.split("|")[0] not in sel}
    matched.update(matched_keys(result))
    summary = {k: v for k, v in old.get("summary", {}).items() if k not in sel}
    for tu, r in result["tus"].items():
        summary[f"src/{tu}"] = [nmatch(r), len(r["funcs"])]
    BASELINE.parent.mkdir(parents=True, exist_ok=True)
    BASELINE.write_text(baseline_text(summary, matched))


def baseline_text(summary, matched):
    """The text of tumatch_baseline.json (the format --write-baseline always wrote)."""
    lines = ["{", ' "about": "tools/portable/tumatch.py: functions of the block TUs that match the retail object when the TU is '
                   'compiled as one unit. matched: file|function -> exact|pool (no line numbers); summary: file -> [matched, functions].",',
             ' "summary": {', ",\n".join(f"  {json.dumps(k)}: {json.dumps(v)}" for k, v in sorted(summary.items())), " },",
             ' "matched": {', ",\n".join(f"  {json.dumps(k)}: {json.dumps(v)}" for k, v in sorted(matched.items())), " }", "}"]
    return "\n".join(lines) + "\n"


def pct(a, b):
    return f"{100.0 * a / b:.1f}" if b else "-"


def gap_rank(result):
    rows = [(len(r["funcs"]) - nmatch(r), tu, r) for tu, r in result["tus"].items()]
    rows.sort(key=lambda x: (-x[0], x[1]))
    return rows


def dominant(r, k=3):
    c = Counter(f["bucket"] for f in r["funcs"].values() if f["st"] not in MATCHED)
    return ", ".join(f"{n} {name}" for name, n in c.most_common(k))


def md_report(result, lost, gained):
    tus = result["tus"]
    tot = Counter()
    for r in tus.values():
        tot.update(totals(r))
    n, m = tot["n"], tot["exact"] + tot["pool"]
    full = sum(1 for r in tus.values() if r["funcs"] and nmatch(r) == len(r["funcs"]))
    near = sum(1 for r in tus.values() if r["funcs"] and nmatch(r) / len(r["funcs"]) >= 0.95)
    o = [f"# tumatch: {m} / {n} functions match the retail object when their TU is compiled as one unit ({pct(m, n)} %), "
         f"{result['secs']} s", "",
         f"exact {tot['exact']}, pool {tot['pool']}, reloc {tot['reloc']}, diff {tot['diff']}, missing {tot['missing']}, "
         f"nocompile {tot['nocompile']}. TUs {len(tus)}: {full} fully matching, {near} at >= 95 %. "
         f"Matching under `-inline auto` (tu-check as is) {sum(1 for r in tus.values() for f in r['funcs'].values() if f['st'] in MATCHED and f['cfg'] == 'tu')}, "
         f"only under `-inline on,noauto` {sum(1 for r in tus.values() for f in r['funcs'].values() if f['st'] in MATCHED and f['cfg'] == 'on')}.", ""]
    causes = Counter(f["bucket"] for r in tus.values() for f in r["funcs"].values() if f["st"] not in MATCHED)
    o += [f"Matching, or differing only by data/bss layout or literal pool relocations: {m + causes['layout'] + causes['pool'] + causes['bound'] + causes['mapped']} / {n} "
          f"({pct(m + causes['layout'] + causes['pool'] + causes['bound'] + causes['mapped'], n)} %) (the displacement words follow the TU's own section layout). "
          f"`bound` ({causes['bound']}): identical code whose relocations map to retail by one constant per section (names only); "
          f"`mapped` ({causes['mapped']}): identical code that the unit's own pool map binds to retail (what the link does).", ""]
    o += ["## causes of the non-matching functions", "", "| bucket | functions |", "|---|---|"]
    o += [f"| {c} | {k} |" for c, k in causes.most_common()]
    o.append("")
    tri = Counter(f["triaged"] for r in tus.values() for f in r["funcs"].values() if f.get("triaged"))
    nopen = sum(1 for r in tus.values() for f in r["funcs"].values() if f["st"] not in MATCHED and not f.get("triaged"))
    o += [f"Triaged (expected while the TU carries the unit pipeline's scaffolding, tumatch_triage.json): {sum(tri.values())} "
          f"({', '.join(f'{c} {k}' for c, k in tri.most_common())}); OPEN (not triaged): {nopen}.", ""]
    views = [(tu, fn) for tu, r in sorted(tus.items()) for fn, f in r["funcs"].items() if f["bucket"] == "view"]
    o += [f"view bucket ({len(views)}): " + ", ".join(f"{tu.split('/')[-1]}:{fn}" for tu, fn in views), ""]
    o += ["## top 10 TUs by non-matching functions", "",
          "| TU | matched / functions | % | buckets | note |", "|---|---|---|---|---|"]
    for gap, tu, r in gap_rank(result)[:10]:
        note = [f"{r['ngroups']} flag sets"] if r["mixed"] else []
        o.append(f"| {tu} | {nmatch(r)} / {len(r['funcs'])} | {pct(nmatch(r), len(r['funcs']))} | {dominant(r)} | {', '.join(note)} |")
    o.append("")
    o += ["## per module", "", "| module | TUs | functions | matched | % | exact | pool |", "|---|---|---|---|---|---|---|"]
    mods, ntu = defaultdict(Counter), Counter()
    for tu, r in tus.items():
        mods[r["module"]].update(totals(r))
        ntu[r["module"]] += 1
    for mod in sorted(mods):
        t = mods[mod]
        mm = t["exact"] + t["pool"]
        o.append(f"| {mod} | {ntu[mod]} | {t['n']} | {mm} | {pct(mm, t['n'])} | {t['exact']} | {t['pool']} |")
    o.append("")
    o += ["## per TU", "", "| TU | functions | matched | % | exact | pool | reloc | diff | missing | buckets |",
          "|---|---|---|---|---|---|---|---|---|---|"]
    for tu in sorted(tus):
        r = tus[tu]
        t = totals(r)
        o.append(f"| {tu}{' (does not compile)' if r['compile'] != 'ok' else ''} | {t['n']} | {nmatch(r)} | "
                 f"{pct(nmatch(r), t['n'])} | {t['exact']} | {t['pool']} | {t['reloc']} | {t['diff']} | {t['missing']} | {dominant(r)} |")
    o.append("")
    fl = [(tu, fn, f["flagdelta"]) for tu, r in sorted(tus.items()) for fn, f in r["funcs"].items() if f.get("flagdelta")]
    if fl:
        o += [f"## flags bucket ({len(fl)}): what separates the unit's own compile from the TU's", ""]
        o += [f"- {tu.split('/')[-1]}:{fn}: {d}" for tu, fn, d in fl]
        o.append("")
    o += ["## almost there (>= 95 % and not 100 %)", ""]
    any_near = False
    for gap, tu, r in gap_rank(result):
        if gap and nmatch(r) / len(r["funcs"]) >= 0.95:
            any_near = True
            o.append(f"- {tu}: " + ", ".join(f"{fn} {f['pct']} % ({f['bucket']}/{f.get('cause', '?')})"
                                              for fn, f in r["funcs"].items() if f["st"] not in MATCHED))
    if not any_near:
        o.append("none")
    o.append("")
    if "calibration" in result:
        bad = [(tu, fn, e) for tu, r in result["calibration"].items() for fn, e in r.items() if e["st"] not in MATCHED]
        total = sum(len(r) for r in result["calibration"].values())
        o += ["## calibration (generated per-function units under their own flags; must all match)", "",
              f"{total - len(bad)} / {total} match" + "".join(f"\n- {tu} {fn}: {e['st']} {e['pct']} %" for tu, fn, e in bad[:40]), ""]
    if result.get("head"):
        o += ["## git HEAD text of the TU against the working tree", ""]
        for tu, h in sorted(result["head"].items()):
            cur = result["tus"][tu]
            if h["compile"] != "ok":
                o.append(f"- {tu}: the HEAD text does not compile as one unit; working tree {nmatch(cur)} / {len(cur['funcs'])} match")
                continue
            ch = [(fn, h["funcs"][fn], f) for fn, f in cur["funcs"].items()
                  if fn in h["funcs"] and (h["funcs"][fn]["st"] != f["st"] or h["funcs"][fn]["pct"] != f["pct"])]
            o.append(f"- {tu}: HEAD {nmatch(h)} / {len(h['funcs'])}, working tree {nmatch(cur)} / {len(cur['funcs'])}; "
                     f"{len(ch)} function(s) changed" + "".join(f"; {fn} {a['st']} {a['pct']} % -> {b['st']} {b['pct']} %" for fn, a, b in ch))
        o.append("")
    o.append(f"baseline: {len(lost)} function(s) no longer matching, {len(gained)} newly matching")
    return "\n".join(o) + "\n"


def write_csv(result, path):
    with open(path, "w", newline="") as fh:
        w = csv.writer(fh)
        w.writerow(["module", "tu", "function", "unit", "status", "percent", "bucket", "cause", "cfg", "own_flags", "noprologue", "view", "triaged"])
        for tu in sorted(result["tus"]):
            r = result["tus"][tu]
            for fn, f in r["funcs"].items():
                w.writerow([tu.split("/")[1] if tu.startswith("rel/") else "main", f"src/{tu}", fn, f.get("unit", ""), f["st"],
                            f["pct"], f["bucket"], f.get("cause", ""), f.get("cfg", ""), f.get("own", ""),
                            int(bool(f.get("np"))), int(bool(f.get("view"))), f.get("triaged", "")])


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--only", action="append", default=[], help="TU path substring (repeatable)")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--json")
    ap.add_argument("--md")
    ap.add_argument("--csv")
    ap.add_argument("--write-baseline", action="store_true")
    ap.add_argument("--no-cache", action="store_true")
    ap.add_argument("--no-variants", action="store_true", help="skip the own-flags compiles (no `flags` cause)")
    ap.add_argument("--base-majority", action="store_true", help="compile the TU with the flags of most of its functions, not those of the first unit of units.json")
    ap.add_argument("--head-compare", action="store_true")
    ap.add_argument("--calibrate", action="store_true")
    ap.add_argument("--prune-triage", action="store_true", help="--check-triage, and rewrite tumatch_triage.json without the DEAD entries (functions that are gone from their TU, files that are not TUs of the census)")
    ap.add_argument("--prune-baseline", action="store_true", help="drop from tumatch_baseline.json the rows of the TUs that left the census WITHOUT a hoist (a TU that was deleted: no `--rename` re-files them; LEFT-CENSUS); the rows of hoisted TUs stay")
    ap.add_argument("--check-triage", action="store_true", help="only check tumatch_triage.json for DEAD entries (no compile, a few seconds): exit 1 when there is one")
    _rekey.add_args(ap)
    args = ap.parse_args()
    os.chdir(ROOT)
    if args.prune_baseline:
        from fzgx.project import Project
        rk = _rekey.Rekey(args.rename, ROOT)
        base = rk.tumatch_baseline(load_json(BASELINE, {}))
        _hoisted, left = baseline_gaps(base, Project().load_units())
        drop = set(left)
        matched = {k: v for k, v in base.get("matched", {}).items() if k.split("|")[0] not in drop}
        summary = {k: v for k, v in base.get("summary", {}).items() if k not in drop}
        BASELINE.write_text(baseline_text(summary, matched))
        print(f"tumatch: --prune-baseline removed {len(base.get('matched', {})) - len(matched)} row(s) of {len(drop)} TU(s): {', '.join(sorted(drop)) or '-'}")
        return 0
    if args.check_triage or args.prune_triage:
        from fzgx.project import Project
        try:
            rk = _rekey.Rekey(args.rename, ROOT)
            entries = rk.triage(load_json(TRIAGE, []))
            project = Project()
            dead = dead_triage(census_units(project, args.only), load_triage(entries), not args.only)
            left = False if args.only else report_baseline_gaps(rk.tumatch_baseline(load_json(BASELINE, {})), project.load_units())
        except Exception as e:  # never silent: a census that cannot be read is not "no dead entry" (triagecheck reads exit 2 as skipped)
            print(f"tumatch: ERROR {type(e).__name__}: {e}", file=sys.stderr)
            return 2
        for k, why in dead:
            print(f"DEAD triage {k}: {why}")
        print(f"tumatch: {len(dead)} dead function entr{'y' if len(dead) == 1 else 'ies'} in {os.path.relpath(TRIAGE, ROOT)}")
        if args.prune_triage and dead:
            TRIAGE.write_text(_rekey.write_triage(prune_triage(entries, {k for k, _ in dead}), TRIAGE.read_text()))
            print(f"tumatch: --prune-triage rewrote {os.path.relpath(TRIAGE, ROOT)} without them")
            return 1 if left else 0
        return 1 if dead or left else 0
    try:
        result, tus = run(args)
    except Exception as e:  # never silent
        import traceback
        traceback.print_exc()
        print(f"tumatch: ERROR {type(e).__name__}: {e}", file=sys.stderr)
        return 2
    rekey = _rekey.Rekey(args.rename, ROOT)
    baseline = rekey.tumatch_baseline(load_json(BASELINE, {}))
    lost, gained, allnow = compare(result, baseline, tus)
    tri_entries = rekey.triage(load_json(TRIAGE, []))
    triage = load_triage(tri_entries)
    stale = apply_triage(result, triage)
    dead = dead_triage(tus, triage, not args.only)
    rekey.report("tumatch --rename")
    if args.write_baseline:
        write_baseline(result, tus, rekey)
        if rekey:
            TRIAGE.write_text(_rekey.write_triage(tri_entries, TRIAGE.read_text()))
    if args.json:
        Path(args.json).write_text(json.dumps({**result, "lost": lost, "gained": gained}, indent=1))
    if args.md:
        Path(args.md).write_text(md_report(result, lost, gained))
    if args.csv:
        write_csv(result, args.csv)
    tot = Counter()
    for r in result["tus"].values():
        tot.update(totals(r))
    m = tot["exact"] + tot["pool"]
    ncache = sum(1 for r in result["tus"].values() if r.get("cached"))
    fail = [t for t, r in result["tus"].items() if r["compile"] != "ok"]
    print(f"tumatch: {len(result['tus'])} TU ({ncache} cached, {len(fail)} do not compile), {m} / {tot['n']} functions match "
          f"({pct(m, tot['n'])} %: exact {tot['exact']}, pool {tot['pool']}; reloc {tot['reloc']}, diff {tot['diff']}, "
          f"missing {tot['missing']}), {result['secs']} s"
          + (f" (compile + objdiff {result['secs_compile_diff']} s, oracle pass the rest)" if "secs_compile_diff" in result else ""))
    tri = Counter(f["triaged"] for r in result["tus"].values() for f in r["funcs"].values() if f.get("triaged"))
    nopen = sum(1 for r in result["tus"].values() for f in r["funcs"].values() if f["st"] not in MATCHED and not f.get("triaged"))
    print(f"triaged {sum(tri.values())} ({', '.join(f'{c} {k}' for c, k in tri.most_common())}), OPEN {nopen}")
    for k, why in dead:
        print(f"DEAD triage {k}: {why}")
    for k in stale:
        if k not in {d for d, _ in dead}:
            print(f"STALE triage {k}  (matches now: remove it from tumatch_triage.json)")
    st = Counter()
    for r in result["tus"].values():
        st.update(r.get("stats", {}))
    if st:
        print("self-check: " + ", ".join(f"{k} {v}" for k, v in sorted(st.items())) +
              "  (agree = signature-exact and objdiff 100 %; DISAGREE must be 0; approx = objdiff timed out)")
    if "calibration" in result:
        bad = [(tu, fn) for tu, r in result["calibration"].items() for fn, e in r.items() if e["st"] not in MATCHED]
        total = sum(len(r) for r in result["calibration"].values())
        print(f"calibration: {total - len(bad)} / {total} generated-unit functions match" + "".join(f"\n  {t} {f}" for t, f in bad[:20]))
    for k in lost:
        print(f"LOST {k}  was {baseline['matched'][k]}, now {allnow.get(k, 'gone')}")
    if gained and baseline.get("matched"):
        print(f"{len(gained)} function(s) newly matching (record with --write-baseline)")
    left = False
    if not args.only:
        from fzgx.project import Project
        left = report_baseline_gaps(baseline, Project().load_units())
    if args.write_baseline:
        print(f"baseline written: {os.path.relpath(BASELINE, ROOT)}")
        return 0
    return 1 if lost or dead or left else 0


if __name__ == "__main__":
    sys.exit(main())
