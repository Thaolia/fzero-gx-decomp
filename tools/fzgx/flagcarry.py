"""Compiler flags that a block pragma carries, and the edit of a TU file that carries them.

A TU compiles as one unit with one set of command-line flags; the original wrote every other
setting of a function as a pragma (`use_lmw_stmw`, `auto_inline`, `optimization_level` +
`scheduling`, `optimize_for_size`, `fp_contract`, `pool_data`), each closed by its `reset`.
The units of a TU in units.json still carry those settings as `extra_cflags`; this module
decides whether the differences between the units of one TU can all be carried by pragmas
(`carry`), picks the TU's base flags (`plan`), and writes the missing pragmas around the blocks
of the units that differ (`apply`). Only the mappings measured on MWCC 1.3.2 are encoded
(tools/portable/flagpragma.py is the stand-alone proposer/prover of the same table):

  unit differs from the TU base            pragma around the unit's blocks (reset after its last block)
  -use_lmw_stmw on / off                   use_lmw_stmw on / off
  -inline auto  vs  -inline on,noauto      auto_inline on / off
  -O4,s           (base -O4,p)             optimize_for_size on
  -O2             (base -O4,p)             optimization_level 2 + scheduling off (-O2 has no scheduler)
  no -opt         (base -opt ...)          optimization_level 4
  -fp_contract on / off                    fp_contract on / off
  -pool on / off                           pool_data on / off

Measured equivalence: a unit whose object does not change when it is compiled with the base
unit's compiler and flags (a spurious `-sdata 8`, an `-inline` or `-use_lmw_stmw` no function of
the unit is sensitive to, `GC/1.3` giving the bytes of `GC/1.3.2`) needs no pragma and is counted
as the base's. The caller measures it (`collapse._equiv_fn`) and hands it to `plan` as `equiv`.

Not carried (reported as a note, the TU is refused): another compiler version, `-sdata`, any
other flag, an `-inline` or `-O` form outside the table, unless the unit is equivalent to the
base as above. A compiler version that changes bytes is a property of the retail TU, not of a
block (class mixed-compiler).
"""

from __future__ import annotations

import re
import shlex
from collections import Counter
from typing import Callable, Dict, List, Optional, Tuple

from . import tufile

# pragma names written by `carry`; a block of a unit that already holds one of them is not edited blindly
HANDLED = ("use_lmw_stmw", "auto_inline", "optimization_level", "scheduling", "optimize_for_size",
           "fp_contract", "pool_data")
PRAGMA_RE = re.compile(r"^\s*#\s*pragma\s+(\w+)\b")
# options that carry no value on the command line
_NOVALUE = {"-nodefaults", "-multibyte", "-nosyspath"}
# options `carry` understands (their value is compared by `state`); every other option is "other"
_CARRIED = {"-use_lmw_stmw", "-inline", "-opt", "-fp_contract", "-pool", "-sdata", "-sdata2", "-i"}


def default_mw(module: str) -> str:
    return "GC/1.2.5n" if module == "main" else "GC/1.3.2"


def tokens(flags: str) -> List[Tuple[str, Optional[str]]]:
    """(option, value) pairs of a flag string, in order; an option takes the next token as its value when that does not start with `-`."""
    t = shlex.split(flags)
    out: List[Tuple[str, Optional[str]]] = []
    i = 0
    while i < len(t):
        a = t[i]
        if a not in _NOVALUE and not a.startswith("-O") and i + 1 < len(t) and not t[i + 1].startswith("-") and not a.startswith("-D"):
            out.append((a, t[i + 1]))
            i += 2
        else:
            out.append((a, None))
            i += 1
    return out


def state(flags: str) -> Dict[str, object]:
    """The carried flag settings of a flag string (the last occurrence of an option wins, as in mwcc) and the rest, compared as a multiset."""
    tk = tokens(flags)
    last: Dict[str, Optional[str]] = {}
    for k, v in tk:
        last[k] = v
    inline = [v for k, v in tk if k == "-inline"]
    levels = [k[2:] for k, _ in tk if k.startswith("-O") and len(k) > 2]
    other = Counter((k, v) for k, v in tk if k not in _CARRIED and not (k.startswith("-O") and len(k) > 2))
    return {"lmw": "on" if last.get("-use_lmw_stmw") == "on" else "off",
            "inline": inline[-1] if inline else "auto",
            "opt": "opt" if "-opt" in last else (levels[-1] if levels else "4,p"),
            "fp": last.get("-fp_contract") or "on",
            "pool": last.get("-pool") or "on",
            "sdata": (last.get("-sdata"), last.get("-sdata2")),
            "other": other}


def carry(base: str, unit: str) -> Tuple[List[str], List[str], List[str]]:
    """(before, after, notes): the pragma lines around the blocks of a unit whose flags are `unit` in a TU compiled with `base`;
    `notes` lists what no pragma carries (the unit cannot join the TU)."""
    b, u = state(base), state(unit)
    before: List[str] = []
    after: List[str] = []
    notes: List[str] = []
    if u["lmw"] != b["lmw"]:
        before.append(f"#pragma use_lmw_stmw {u['lmw']}")
        after.insert(0, "#pragma use_lmw_stmw reset")
    if u["inline"] != b["inline"]:
        if "noauto" in b["inline"] and u["inline"] == "auto":
            before.append("#pragma auto_inline on")
            after.insert(0, "#pragma auto_inline reset")
        elif b["inline"] == "auto" and "noauto" in u["inline"]:
            before.append("#pragma auto_inline off")
            after.insert(0, "#pragma auto_inline reset")
        else:
            notes.append(f"inline {b['inline']}->{u['inline']}: not encoded")
    if u["opt"] != b["opt"]:
        if u["opt"] == "4,s" and b["opt"] == "4,p":
            before.append("#pragma optimize_for_size on")
            after.insert(0, "#pragma optimize_for_size reset")
        elif u["opt"] == "2" and b["opt"] == "4,p":
            before += ["/* the unit's own flag is -O2: level 2 without the instruction scheduler */",
                       "#pragma optimization_level 2", "#pragma scheduling off"]
            after = ["#pragma scheduling reset", "#pragma optimization_level reset"] + after
        elif u["opt"] == "4,p" and b["opt"] == "opt":
            before.append("#pragma optimization_level 4")
            after.insert(0, "#pragma optimization_level reset")
        else:
            notes.append(f"opt {b['opt']}->{u['opt']}: not encoded")
    if u["fp"] != b["fp"]:
        if {u["fp"], b["fp"]} <= {"on", "off"}:
            before.append(f"#pragma fp_contract {u['fp']}")
            after.insert(0, "#pragma fp_contract reset")
        else:
            notes.append(f"fp_contract {b['fp']}->{u['fp']}: not encoded")
    if u["pool"] != b["pool"]:
        if {u["pool"], b["pool"]} <= {"on", "off"}:
            before.append(f"#pragma pool_data {u['pool']}")
            after.insert(0, "#pragma pool_data reset")
        else:
            notes.append(f"pool {b['pool']}->{u['pool']}: not encoded")
    if u["sdata"] != b["sdata"]:
        notes.append("sdata differs: not a pragma (normalise the unit's extra_cflags once the objects are proven equal)")
    if u["other"] != b["other"]:
        diff = sorted(str(k) for k in ((u["other"] - b["other"]) + (b["other"] - u["other"])))
        notes.append("other flags differ: " + ", ".join(diff[:4]))
    return before, after, notes


def effective_flags(project, module: str, extra: List[str]) -> str:
    """The command line oracle.compile_source builds for a unit: the module's flags, a unit `-O` replacing the module's, then the other extras."""
    from . import oracle  # scoped: the pure helpers above need no project
    flags, _mw = oracle.module_flags(project, module)
    extra = list(extra or [])
    olevel = [f for f in extra if f.startswith("-O")]
    if olevel:
        flags = " ".join(shlex.quote(olevel[-1] if f.startswith("-O") else f) for f in shlex.split(flags))
    return " ".join([flags] + [shlex.quote(f) for f in extra if not f.startswith("-O")])


def _pragma_lines(body: str, names: set) -> List[str]:
    """The `#pragma NAME ...` lines of a block body whose NAME is one of `names`."""
    return [ln.strip() for ln in body.splitlines() if PRAGMA_RE.match(ln) and PRAGMA_RE.match(ln).group(1) in names]


def _runs(tf: "tufile.TuFile", symbols: List[str]) -> List[Tuple[int, int]]:
    """(first, last) block indices of every maximal run of consecutive blocks of one unit, in file order."""
    pos = sorted(i for i, b in enumerate(tf.blocks) if b.name in set(symbols))
    runs: List[Tuple[int, int]] = []
    for i in pos:
        if runs and runs[-1][1] == i - 1:
            runs[-1] = (runs[-1][0], i)
        else:
            runs.append((i, i))
    return runs


def _edits_for(tf: "tufile.TuFile", units: List[dict], base: int, covered: set, base_flags: Optional[str] = None) -> Tuple[List[tuple], List[str], int]:
    """(edits, problems, already): for every unit (not in `covered`) whose flags differ from units[base]'s, one entry per run of its
    blocks that still needs its pragmas: (first, last, before, after, unit symbols[0]). `already` counts the runs whose pragmas are in the file."""
    edits: List[tuple] = []
    problems: List[str] = []
    already = 0
    for i, u in enumerate(units):
        if i in covered:
            continue
        before, after, _notes = carry(base_flags if base_flags is not None else units[base]["flags"], u["flags"])
        if not before:
            continue
        need = [ln for ln in before + after if PRAGMA_RE.match(ln)]
        # only the pragmas this unit's flags are carried by: a block may hold others of the original code (`pool_data on` ...)
        names = {PRAGMA_RE.match(ln).group(1) for ln in need}
        for first, last in _runs(tf, u["symbols"]):
            have = [ln for k in range(first, last + 1) for ln in _pragma_lines(tf.blocks[k].body, names)]
            lead = _pragma_lines(tf.blocks[first].body, names)
            tail = _pragma_lines(tf.blocks[last].body, names)
            if not have:
                edits.append((first, last, before, after, u["symbols"][0]))
            elif all(ln in lead for ln in before if PRAGMA_RE.match(ln)) and all(ln in tail for ln in after):
                already += 1
            else:
                problems.append(f"{u['symbols'][0]}: the file already carries {sorted(set(have))} where {need} are needed")
    return edits, problems, already


def carried_by_file(tf: "tufile.TuFile", units: List[dict], base: int, i: int, base_flags: Optional[str] = None) -> bool:
    """True when the blocks of unit i already hold the pragmas `carry(base, unit i)` writes: the unit is joined by text, and a measured
    equivalence of it says nothing about its flags (the pragma forces the setting under any command line)."""
    before, after, notes = carry(base_flags if base_flags is not None else units[base]["flags"], units[i]["flags"])
    need = [ln for ln in before + after if PRAGMA_RE.match(ln)]
    if notes or not need:
        return False
    names = {PRAGMA_RE.match(ln).group(1) for ln in need}
    runs = _runs(tf, units[i]["symbols"])
    return bool(runs) and all(all(ln in _pragma_lines(tf.blocks[f].body, names) for ln in before if PRAGMA_RE.match(ln))
                              and all(ln in _pragma_lines(tf.blocks[l].body, names) for ln in after) for f, l in runs)


def plan(tf: "tufile.TuFile", units: List[dict], base: str = "auto", equiv: Optional[Callable[[int, int], bool]] = None,
         base_extra: str = "") -> Dict[str, object]:
    """Decide whether the units of a TU (`units`: symbols, mw, flags) can share one command line.

    `base` is "first" (the `tu_base` unit, else units[0]: what tu-check / tutrial / tumatch compile), "majority" (the flag set of most functions) or "auto":
    every distinct flag set is a candidate, the one needing the fewest pragma insertions first, then the most functions, then the first unit.
    `equiv(i, b)` tells whether unit i compiles to the same object under unit b's compiler and flags as under its own (measured by the
    caller): such a unit needs nothing, whatever its flags say (a spurious `-sdata 8`, an `-inline` or `-use_lmw_stmw` that changes no
    byte of its object, a compiler version that gives the same bytes).
    Returns {"ok", "kind", "error", "base", "edits", "problems", "carried", "notes", "candidates", "covered"} (the best candidate's
    fields at the top, every conflict-free candidate in `candidates`, best first: the caller may measure them); `kind` is "uniform",
    "carry", "mixed-compiler", "unencodable" or "pragma-conflict"; `covered_by_file` is the part of `covered` that the file's own pragmas
    carry (not a flag without effect)."""
    equiv = equiv or (lambda i, b: False)
    if not base_extra and len({(u["mw"], u["flags"]) for u in units}) == 1:
        return {"ok": True, "kind": "uniform", "base": 0, "edits": [], "problems": [], "carried": 0, "notes": [], "covered": [], "covered_by_file": []}
    weight: Dict[tuple, int] = {}
    for u in units:
        weight[(u["mw"], u["flags"])] = weight.get((u["mw"], u["flags"]), 0) + len(u["symbols"])
    lead = next((i for i, u in enumerate(units) if (u.get("unit") or {}).get("tu_base")), 0)  # tutrial.lead_unit: units.json `tu_base`, else units[0]
    first = {"first": [lead], "majority": [max(range(len(units)), key=lambda i: (weight[(units[i]["mw"], units[i]["flags"])], -i))]}
    candidates = first.get(base) or list(range(len(units)))
    seen: set = set()
    cands: List[tuple] = []
    refused: List[str] = []
    for c in candidates:
        bflags = (units[c]["flags"] + " " + base_extra).strip() if base_extra else units[c]["flags"]
        key = (units[c]["mw"], bflags)
        if key in seen:
            continue
        seen.add(key)
        covered = {i for i, u in enumerate(units) if (u["mw"], u["flags"]) != key and equiv(i, c)}
        notes = []
        for i, u in enumerate(units):
            if i in covered:
                continue
            if u["mw"] != units[c]["mw"]:
                notes.append(f"compiler {u['mw']} (base {units[c]['mw']})")
            else:
                notes += carry(bflags, u["flags"])[2]
        if notes:
            refused += notes
            continue
        edits, problems, already = _edits_for(tf, units, c, covered, bflags)
        size = sum(len(u["symbols"]) for i, u in enumerate(units) if i in covered or (u["mw"], u["flags"]) == key)
        cands.append(((len(problems), len(edits), -size, c), c, edits, problems, already, sorted(covered)))
    if not cands:
        kind = "mixed-compiler" if any(n.startswith("compiler ") for n in refused) else "unencodable"
        return {"ok": False, "kind": kind, "error": "; ".join(sorted(set(refused))[:4]), "base": 0}
    cands.sort(key=lambda x: x[0])
    out = [{"base": c, "edits": edits, "problems": problems, "already": already, "carried": already + len(edits), "covered": covered,
            "covered_by_file": [i for i in covered if carried_by_file(tf, units, c, i, (units[c]["flags"] + " " + base_extra).strip() if base_extra else None)]}
           for _score, c, edits, problems, already, covered in cands]
    best = out[0]
    if best["problems"]:
        return {"ok": False, "kind": "pragma-conflict", "error": "; ".join(best["problems"][:3]), "base": best["base"],
                "problems": best["problems"]}
    return {"ok": True, "kind": "carry", "candidates": [c for c in out if not c["problems"]], "problems": [], "notes": [], **best}


def apply(text: str, tf: "tufile.TuFile", edits: List[tuple]) -> str:
    """The TU file text with the pragmas of `edits` written right after the begin marker of the first block and right before the end
    marker of the last block of each run (the lines of the file are otherwise kept as they are)."""
    first_at: Dict[str, List[str]] = {}
    last_at: Dict[str, List[str]] = {}
    for first, last, before, after, _sym in edits:
        first_at.setdefault(tf.blocks[first].name, []).extend(before)
        last_at.setdefault(tf.blocks[last].name, []).extend(after)
    out: List[str] = []
    for ln in text.split("\n"):
        m = tufile.END_RE.match(ln)
        if m and m.group("name") in last_at:
            out += last_at[m.group("name")]
        out.append(ln)
        m = tufile.BEGIN_RE.match(ln)
        if m and m.group("name") in first_at:
            out += first_at[m.group("name")]
    return "\n".join(out)
