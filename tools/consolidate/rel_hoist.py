#!/usr/bin/env python3
"""Give a block-format REL TU file ONE unit that owns its code and its data (the "hoist" step of the TU collapse).

  rel_hoist.py rel/MODULE/TU.c [--text FILE] [--force] [--prune-regional] [--symbols] [--apply]
               [--patch OUT.patch [--patch-base REV|DIR] [--patch-also PATH...]]

Precondition (done by hand, see docs/TU_COLLAPSE.md "Hoist"): the TU's source defines each owned object ONCE, under its
retail name, and has no unit-pipeline scaffolding left (no `<fn>__fzgx_obj_*`, `__fzgx_offset_*`, `fzgx_pool_*`, `.fzgxpool`
primer). The units of the TU (units.json `tu` key) must share one compiler profile. They may cover different regions:
see "Regions" below.

Regions: `matching_for` of a unit lists the versions that build it (absent = all three). When the units of the TU
agree, the hoisted unit keeps that set (the key is dropped for all three; --apply then also links PAL and configures JP
under the same lock and puts everything back on failure). When they disagree,
the hoisted unit is USA-only and every unit that also built PAL/JP is retained for those regions as a regional fragment
(regional_fragments.json: the old unit's source name and split lines in USA addresses, its blocks in `<tu>_regional.c`,
written by relmerge.regional): the PAL/JP builds then keep exactly the objects they had. The scaffolding the hoist
removes from the USA file therefore stays in the regional copy, which is cut from the PRE-HOIST text: --regional-from
REV|DIR names it (default HEAD: run before committing the hoisted source; DIR is a directory with src/<tu>,
config/GFZE01/units.json and config/GFZE01/<module>/splits.txt of the state before the hoist). A data import that
also builds PAL/JP cannot be deleted or trimmed by a USA-only unit: the tool refuses. With fragments, --apply renders
the PAL and JP configurations before and after (configure.py --version) and refuses a change of their splits.

What it does, in this order (nothing is written without --apply):
  1. compiles the whole TU file (tutrial.compile_tu: the profile of its units) and refuses scaffolding in the object;
  2. .text: the units' ranges must be contiguous; the object's local functions that no unit lists (static helpers that
     MWCC inlined everywhere) are taken out of the size, because the dead-stripping link removes them (strip_allow.txt);
  3. .rodata/.data/.bss: start = lowest retail symbol of the section that only this TU's functions reference AND that the object
     defines by name (a symbol another unit owns is not the start, even when only this TU reads it); for .rodata/.data the start
     moves down to the lowest such symbol from which the object's bytes equal retail's (string literals and local initialiser
     images have no name in the object); end = start + the object's section size rounded up to a retail symbol boundary;
     .rodata/.data bytes must equal retail's outside relocated words; a literal that a removed unit's `pool` table binds to a retail
     `.rodata` symbol OUTSIDE the final range and that the object pools once, inside it (a restarted literal pool: retail has the
     constant twice, one per TU, MWCC once for the whole file), is refused: the link would read the object's copy (`pool_escapes`);
  4. every other unit that overlaps a new range must be a data-import unit: inside the range it is deleted (source,
     units.json, splits, state/dataimports records, hand_owned/hashes entries), at the edge it is trimmed (the definitions of
     the symbols that leave are cut from its source);
  5. units.json: one record `source: <TU>`, `collapsed: true`, no `pool`; splits.txt: one block at the place of the first unit;
  6. --symbols: symbols.txt gets the objects the TU defines (sizes of the dtk symbols that were too large, new names for the
     objects dtk could not see);
  7. configure + `ninja build/<v>/ok` under the build lock; on failure every touched file is put back.
The link hash is the proof; run tools/consolidate/gate.sh (three regions) and `fzgx lint` afterwards.

--patch OUT writes everything the run changes (configuration files, trimmed/deleted data units, the TU source itself, --patch-also
files such as typedefs.json) as ONE patch against the pristine state (--patch-base: a git revision or a directory laid out like
the repository, default HEAD), one line of context, additions placed next to stable neighbours: the patches of two TUs of one
module apply independently (`tools/fzgx/tu_patch.py check A.patch B.patch` proves it). Without --apply the patch is written from the plan
(nothing linked: use --symbols so it carries the object sizes); with --apply it is written once the link verified.

A refusal says what to fix: the first differing word of a data section with the retail object it falls in, the earlier literal it
repeats and the function that begins the second pool (a restarted literal pool: cut the TU in tus.json), the neighbour functions
that read a symbol inside a range, and the exact rel_data_split.py command for an import unit that straddles a range.
"""
import argparse
import json
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools/consolidate"))
import datatext  # noqa: E402
from fzgx import collapse, oracle, poolfix, tu_patch, tufile, tuboundary, tutrial  # noqa: E402
from fzgx.project import Project, dump_units, unit_matches, VERSIONS  # noqa: E402

DATA = (".rodata", ".data", ".bss")
ORDER = (".text", ".ctors", ".dtors", ".rodata", ".data", ".bss")
SCAFFOLD = re.compile(r"__fzgx_|fzgx_obj_|fzgx_pool|fzgx_pad_|fzgx_bss")
IMPORTS = ROOT / "state/dataimports/GFZE01.json"
HAND = ROOT / "state/dataimports/hand_owned.json"
HASHES = ROOT / "state/dataimports/GFZE01.hashes.json"
FRAGMENTS = ROOT / "config/GFZE01/regional_fragments.json"


def profile_of(units, u):
    """(compiler, flags) of `u` as the hoist sees it. A TU with a `tu_base` unit is compiled by that unit's compiler (units.json `tu_base`,
    tumatch/tucensus/tutrial): the other units' `mw_version` is the first version that matched THEM alone, not a second compiler."""
    lead = tutrial.lead_unit(units)
    mw = (lead if any(x.get("tu_base") for x in units) else u).get("mw_version")
    return (mw or "GC/1.3.2", tuple(u.get("extra_cflags") or []))


def require(cond, msg):
    if not cond:
        raise ValueError(msg)


def relocated(elf, sec):
    """Offsets of the 4-byte words that a relocation of `sec` rewrites."""
    rela = elf.section(".rela" + sec["name"])
    out = set()
    if rela:
        for i in range(rela["size"] // 12):
            out.add(struct.unpack_from(">I", elf.data, rela["offset"] + 12 * i)[0] & ~3)
    return out


def masked(elf, sec):
    data = bytearray(elf.data[sec["offset"]:sec["offset"] + sec["size"]])
    for off in relocated(elf, sec):
        data[off:off + 4] = b"\0\0\0\0"
    return bytes(data)


def _shared_hint(p, module, names, section):
    """The retail symbols of `section` that the TU's functions read, with the other TUs that read them (why none is the TU's own)."""
    syms = p.symbols(module)
    where = tuboundary.tu_of_function(p, module)
    mine = set(names)
    seen = {}
    for fn in p.function_asm(module).values():
        for r in fn.refs:
            s = syms.get(r)
            if s is not None and s.section == section and s.kind == "object":
                seen.setdefault(r, set()).add(fn.symbol.name)
    shared = sorted((r for r, u in seen.items() if u & mine), key=lambda r: syms[r].addr)
    out = [f"{r} also read by {', '.join(sorted({where.get(f, '?') for f in seen[r] - mine})[:3])}" for r in shared if seen[r] - mine]
    return ("(" + "; ".join(out[:4]) + ")") if out else ""


def _tu_cluster(p, module, names, section, cands, notes):
    """The exclusive symbols of `section` that lie in the data range the TU map gives the TU. A table another TU owns can be read by this TU
    only (driver.c reads lbl_1_data_26B60/26C14 of rob.c): it is "exclusive" but not part of the range, and the lowest symbol would then
    start the range far below the TU. Symbols are grouped in runs (a gap of more than 0x1000 B starts a new one) and the run that overlaps
    the TU's `data` range of tus.json is kept; without such a range (or without overlap) every candidate stays."""
    if len(cands) < 2 or section != ".data":
        return cands
    path = p.module_config_dir(module) / "tus.json"
    if not path.exists():
        return cands
    tus = json.loads(path.read_text())["tus"]
    mine = next((t for t in tus if names and set(names) <= set(t["functions"])), None)
    if not mine or not mine.get("data") or mine["data"][1] <= mine["data"][0]:
        return cands
    lo, hi = mine["data"]
    runs, cur = [], []
    for s in sorted(cands, key=lambda s: s.addr):
        if cur and s.addr - (cur[-1].addr + cur[-1].size) > 0x1000:
            runs.append(cur)
            cur = []
        cur.append(s)
    runs.append(cur)
    keep = [r for r in runs if r[0].addr < hi and r[-1].addr + r[-1].size > lo]
    if len(runs) < 2 or not keep:
        return cands
    for r in runs:
        if r not in keep:
            notes.append(f"{section} {', '.join(s.name for s in r)} ({r[0].addr:#x}) is read only by this TU but lies outside its data range "
                         f"{lo:#x}..{hi:#x}: another TU owns it")
    return [s for r in keep for s in r]


def data_ranges(p, module, elf, names, force=False):
    """([(section, start, end, align)], problems, notes) of the data sections of the whole-TU object `elf`: where each lands in retail, and
    for each section that does not (bytes differ, end not on a symbol, no exclusive symbol) the measured reason.
    `force` (rel_hoist.py --force, a measurement aid, never delivered): the two refusals an INCOMPLETE text raises, bytes that differ from retail
    and an end that is not a symbol boundary, become `FORCED:` notes, and the range is taken on retail extents (the end rounds up to the next
    retail boundary; a .bss end is the end of the last object the text defines under a retail name)."""
    excl = collapse._exclusive_symbols(p, module, sorted(names))
    rsyms = p.symbols(module)
    ranges, problems, notes = [], [], []
    owner = tuboundary.tu_of_function(p, module)
    here = next((owner[n] for n in sorted(names) if n in owner), None)
    if here:
        # the TU's tail (head) may belong to its neighbour even when the TU owns no range of the section at all (r660: motasglist_b's
        # fn_1_4502C/fn_1_451D4 address load.c's `.bss`): tuboundary.neighbour_sharing names the cut
        notes += ["boundary: " + h for h in tuboundary.neighbour_sharing(p, module, only=here)]
    for name in DATA:
        sec = elf.section(name)
        if not sec or not sec["size"]:
            continue
        cands = _tu_cluster(p, module, names, name, excl.get(name, []), notes)
        if name == ".data" and cands:
            # r800: objects no function of the module reads (a dead string, a table read through the section base) lie inside the TU's
            # `data` window of tus.json but are no "exclusive symbol": without them the range starts at the first object a function names
            # (replay_mode: 0x18 instead of 0, the object 0xb0 B against 0x98 B of retail)
            tus = json.loads((p.module_config_dir(module) / "tus.json").read_text())["tus"]
            mine = next((t for t in tus if names and set(names) <= set(t["functions"])), None)
            if mine and mine.get("data") and mine["data"][1] > mine["data"][0]:
                refs = {r for fn in p.function_asm(module).values() for r in fn.refs}
                dead = [s for s in rsyms.values() if s.section == name and s.kind == "object" and s.name not in refs
                        and mine["data"][0] <= s.addr < mine["data"][1]]
                cands = cands + [s for s in dead if s not in cands]
        if not cands:
            problems.append(f"{name}: the object has {sec['size']:#x} B but no retail symbol of that section is read only by this TU's functions: "
                            "its objects sit in symbols other TUs read too (the TU map is wrong at that end, or the objects are one shared symbol). "
                            + _shared_hint(p, module, names, name))
            continue
        # a symbol the whole-TU object does not define belongs to another unit even when only this TU's functions read it
        # (toolkit_b.c: lbl_3_bss_18, read by one of its functions, is another unit's 8 bytes): the start is the lowest one the object defines
        defined = {y["name"] for y in elf.symbols() if y["shndx"] == sec["index"] and y["name"] and not y["name"].startswith(("@", "..."))}
        allc = sorted(cands, key=lambda c: c.addr)
        cands = [c for c in cands if c.name in defined] or cands
        start = min(s.addr for s in cands)
        if name != ".bss":
            # a string literal or a local initialiser image has no retail name in the object: the start is the lowest exclusive symbol
            # from which the object's bytes (relocated words masked) equal retail's
            raw0 = p._raw_section(module, name)
            if raw0 is not None:
                base0, have0 = p._section_base(module, name), masked(elf, sec)
                for c in allc:
                    if c.addr >= start:
                        break
                    want0 = bytearray(raw0[c.addr - base0:c.addr - base0 + sec["size"]])
                    for off in relocated(elf, sec):
                        want0[off:off + 4] = b"\0\0\0\0"
                    if bytes(want0) == have0:
                        start = c.addr
                        break
        align = max(sec["addralign"], 1)
        if start % align:
            problems.append(f"{name}: start {start:#x} violates alignment {align}")
            continue
        bounds = {s.addr for s in rsyms.values() if s.section == name} | {s.end for s in rsyms.values() if s.section == name}
        end = next((start + ((sec["size"] + a - 1) // a) * a for a in (1, 4, 8, 16, 32)
                    if start + ((sec["size"] + a - 1) // a) * a in bounds), None)
        if end is not None and end % align:
            # the section ends inside a retail symbol's padding: when the next aligned address is a boundary and no retail symbol starts in
            # between, the padding belongs to the TU (a data unit trimmed to the unaligned end would start misaligned)
            up = -(-end // align) * align
            if up in bounds and not any(end <= s.addr < up for s in rsyms.values() if s.section == name):
                end = up
        if end is None and force:
            want_end = start + sec["size"]
            if name == ".bss":
                # a mistyped object (a 0x30 view of a 4-byte symbol) must not push the end over the next TU's objects
                defined_ends = [s.addr + s.size for s in rsyms.values() if s.section == name and s.name in defined and start <= s.addr < want_end]
                if defined_ends and max(defined_ends) < want_end:
                    notes.append(f"FORCED: .bss object end {want_end:#x} -> retail end of its last defined symbol {max(defined_ends):#x}")
                    want_end = max(defined_ends)
            end = min((b for b in bounds if b >= want_end), default=want_end)
            notes.append(f"FORCED: {name} end {want_end:#x} is not a retail symbol boundary: rounded up to {end:#x}")
        if end is None:
            want_end = start + sec["size"]
            below = max((b for b in bounds if b <= want_end), default=None)
            above = min((b for b in bounds if b >= want_end), default=None)
            problems.append(f"{name}: the object ends at {want_end:#x}, which is not a retail symbol boundary (nearest {below:#x} and {above:#x}): the TU "
                            f"defines {want_end - below:#x} B more than the objects up to {below:#x} or {above - want_end:#x} B fewer than up to {above:#x}"
                            if below is not None and above is not None else f"{name}: end {want_end:#x} is not a retail symbol boundary")
            end = max(want_end, start)
        notes += tuboundary.foreign_users(p, module, names, name, start, end)
        if name != ".bss":
            raw = p._raw_section(module, name)
            if raw is None:
                problems.append(f"{name}: no retail bytes")
                continue
            want = bytearray(raw[start - p._section_base(module, name):start - p._section_base(module, name) + sec["size"]])
            have = masked(elf, sec)
            for off in relocated(elf, sec):
                want[off:off + 4] = b"\0\0\0\0"
            if bytes(want) != have:
                why = tuboundary.rodata_restart(p, module, elf, sorted(names), name, start)
                if force:
                    notes.append(f"FORCED: {name}: object differs from retail at {start:#x}" + "".join("\n    " + w for w in why))
                else:
                    problems.append(f"{name}: object differs from retail at {start:#x}" + "".join("\n    " + w for w in why))
                    continue
        ranges.append((name, start, end, max(align, 8) if name != ".bss" else (32 if start % 32 == 0 else align)))
    notes += tuboundary.leading_foreign(p, module, sorted(names), [(n, lo, hi) for n, lo, hi, _ in ranges])
    return ranges, problems, notes


_POOL_REF = re.compile(r"^(\w+)(?:\+(0[xX][0-9A-Fa-f]+|\d+))?$")


def pool_escapes(p, module, units, elf, ranges):
    """[str]: the `pool` bindings of the TU's units (units.json `pool`: private `@N` literal of the unit -> retail symbol[+offset]) that the hoist
    would silently re-route. The hoisted unit owns one `.rodata` range, which `data_ranges` sizes to the whole-TU object; a unit that read
    its literal from a retail symbol OUTSIDE that range (the second pool of a TU that retail built twice, whose tail stays in the import unit)
    now reads the object's copy of the same constant, when the object has one (MWCC pools a value once per file): the bytes compare equal and
    the link is built, but the instruction reads another address. Measured on the single-TU spline_d of r700: `fn_1_FA1D8` (`@39` ->
    `lbl_1_rodata_7478`) would have read its 2^52 at 0x6E30, a plan that strict `rel_hoist` accepted. A binding whose target is outside the
    range and whose constant the object does not pool is not reported (the reader keeps naming the retail symbol)."""
    sec = elf.section(".rodata")
    if not sec or not sec["size"]:
        return []
    rsyms = p.symbols(module)
    raw, base = p._raw_section(module, ".rodata"), p._section_base(module, ".rodata")
    if raw is None:
        return []
    mine = [(lo, hi) for name, lo, hi, _ in ranges if name == ".rodata"]
    start = min((lo for lo, _ in mine), default=None)
    if start is None:
        return []
    have = bytes(elf.data[sec["offset"]:sec["offset"] + sec["size"]])
    out = []
    for u in units:
        for key, ref in sorted((u.get("pool") or {}).items()):
            m = _POOL_REF.match(str(ref))
            sym = rsyms.get(m[1]) if m else None
            if not key.startswith("@") or sym is None or sym.section != ".rodata":
                continue
            addr = sym.addr + (int(m[2], 0) if m[2] else 0)
            if any(lo <= addr < hi for lo, hi in mine):
                continue
            # a double (an 8-byte retail object, 8-aligned) is compared whole, anything else is a 4-byte word
            w = 8 if sym.end - addr == 8 and addr % 8 == 0 else 4
            val = bytes(raw[addr - base:addr - base + w])
            at = next((o for o in range(0, len(have) - w + 1, w) if have[o:o + w] == val), None) if len(val) == w else None
            if at is None:
                continue
            out.append(f"{u['source']}: pool `{key}` -> {ref} ({addr:#x}, {val.hex()}) lies outside the .rodata range "
                       f"{', '.join(f'{lo:#x}..{hi:#x}' for lo, hi in mine)}, but the object pools the same constant at {start + at:#x}: "
                       f"the link would read it there. Retail has the constant twice (one pool per TU): cut the TU in tus.json "
                       f"at the function that begins the second pool (tuboundary.rodata_restart names it) and hoist the parts alone")
    return out


def plan(p, tu, text=None, force=False):
    """`text` replaces the file (rel_hoist_src.py --check compiles its proposal this way). `force`: see data_ranges, plus the `.text` size
    refusal becomes a `FORCED:` note (the result is a measurement aid: `--apply` refuses it)."""
    require(tu.startswith("rel/"), "REL TUs only")
    module = tu.split("/")[1]
    units = [u for u in p.load_units() if u.get("tu") == tu]
    require(units, f"{tu}: no block units (a TU that is already one unit has nothing to hoist)")
    require(all(u["status"] == "matching" and not u.get("asm") for u in units), "every unit must be matching C")
    profiles = {profile_of(units, u) for u in units}
    require(len(profiles) == 1, f"units use {len(profiles)} compiler profiles: one pragma-able profile first (flagpragma.py)")
    sets = {tuple(v for v in VERSIONS if unit_matches(u, v)) for u in units}
    require(all("GFZE01" in r for r in sets), "a unit does not build for GFZE01")
    mixed = len(sets) > 1
    regions = ["GFZE01"] if mixed else sorted(sets.pop())
    require(not any(u.get("pool_for") or u.get("own") for u in units), "regional pool bindings need a manual look")
    obj, msg = tutrial.compile_tu(p, tu, text=text)
    require(obj is not None, "whole-TU compile failed: " + msg[-400:])
    elf = poolfix.Elf(obj.read_bytes())
    syms = elf.symbols()
    bad = sorted({s["name"] for s in syms if SCAFFOLD.search(s["name"])})
    require(not bad and not (elf.section(".fzgxpool") or {"size": 0})["size"],
            f"scaffolding left in the object: {bad[:6]} (hoist the owner objects and drop the primers first)")
    names = {s for u in units for s in u["symbols"]}
    sp = p.splits(module)
    own_units = {u["source"] for u in units}
    text = sorted((s.start, s.end) for s in sp if s.unit in own_units and s.section == ".text")
    require(text and all(a[1] == b[0] for a, b in zip(text, text[1:])), ".text ranges of the units are not contiguous")
    lo, hi = text[0][0], text[-1][1]
    text_idx = elf.section(".text")["index"]
    stripped = [s for s in syms if s["shndx"] == text_idx and s["info"] >> 4 == 0 and s["info"] & 15 == 2
                and s["name"] not in names]
    forced = []
    text_ok = elf.section(".text")["size"] - sum(s["size"] for s in stripped) == hi - lo
    if force and not text_ok:
        forced.append(f"FORCED: .text: object {elf.section('.text')['size'] - sum(s['size'] for s in stripped):#x} B of the units' functions, retail range {hi - lo:#x} B")
    require(text_ok or force,
            f".text: object {elf.section('.text')['size']:#x} - stripped {sum(s['size'] for s in stripped):#x} != {hi - lo:#x} (the units' range); "
            f"local functions of the object that no unit lists (taken as link-stripped): {[s['name'] for s in stripped][:6] or 'none'}: "
            "a callee MWCC inlined here that retail calls needs `#pragma auto_inline off` or `-inline on,noauto`, a missing helper a definition")
    ranges = [(".text", lo, hi, 4)]
    rsyms = p.symbols(module)
    dranges, problems, notes = data_ranges(p, module, elf, names, force=force)
    for esc in pool_escapes(p, module, units, elf, dranges):
        (notes.append("FORCED: " + esc) if force else problems.append(esc))
    if problems:
        raise ValueError("\n  ".join(problems + (["notes:"] + notes if notes else [])))
    ranges += dranges
    forced += [n for n in notes if n.startswith("FORCED:")]
    notes = [n for n in notes if not n.startswith("FORCED:")]
    return dict(module=module, tu=tu, units=units, regions=regions, mixed=mixed, obj=obj, elf=elf, syms=syms, ranges=ranges, notes=notes, forced=forced, stripped=sorted(s["name"] for s in stripped),
                names=sorted(names, key=lambda n: rsyms[n].addr if n in rsyms else 0))


def diagnose(p, tu, text=None):
    """[str]: everything that keeps `tu` from being hoisted, measured on its whole-TU object (`text` replaces the file). Unlike plan()
    it does not stop at the first refusal and does not mind scaffolding: rel_hoist_src.py --check prints it."""
    module = tu.split("/")[1]
    units = [u for u in p.load_units() if u.get("tu") == tu]
    if not units:
        return [f"{tu}: no block units (already one unit, or not a block TU)"]
    obj, msg = tutrial.compile_tu(p, tu, text=text)
    if obj is None:
        return ["whole-TU compile failed: " + msg[-400:]]
    elf = poolfix.Elf(obj.read_bytes())
    names = {s for u in units for s in u["symbols"]}
    out = []
    owner = tuboundary.tu_of_function(p, module)
    here = next((owner[n] for n in sorted(names) if n in owner), None)
    if here:  # first: with scaffolding in the object the data ranges are not measured, and this is what a scaffolded TU of a wrong cut needs
        out += ["boundary: " + h for h in tuboundary.neighbour_sharing(p, module, only=here)]
    bad = sorted({s["name"] for s in elf.symbols() if SCAFFOLD.search(s["name"])})
    if bad or (elf.section(".fzgxpool") or {"size": 0})["size"]:
        out.append(f"scaffolding left in the object: {bad[:6]}: hoist those objects (one definition under the retail name) and drop the primers")
    sets = {tuple(v for v in VERSIONS if unit_matches(u, v)) for u in units}
    if len({profile_of(units, u) for u in units}) > 1:
        out.append("the units use more than one compiler profile: one pragma-able profile first (flagpragma.py)")
    if len(sets) > 1:
        out.append("units differ by region: the hoisted unit is USA-only and the PAL/JP ones become regional fragments (rel_hoist.py handles it)")
    sp = p.splits(module)
    text_ranges = sorted((s.start, s.end) for s in sp if s.unit in {u["source"] for u in units} and s.section == ".text")
    if text_ranges:
        lo, hi = text_ranges[0][0], text_ranges[-1][1]
        # a hole between two units (an asm unit or another TU's unit inside the TU) is not a callee MWCC inlined: name it
        holes = [(a[1], b[0]) for a, b in zip(text_ranges, text_ranges[1:]) if a[1] != b[0]]
        for h0, h1 in holes:
            inside = sorted({s.unit for s in sp if s.section == ".text" and s.start >= h0 and s.end <= h1})
            out.append(f".text: the units' ranges are not contiguous: hole {h0:#x}..{h1:#x} ({h1 - h0:#x} B) holds {', '.join(inside) or 'no unit'}: an asm unit "
                       "or another TU's unit inside this TU; make the asm unit a function of the TU (docs/TU_COLLAPSE.md, mpv_umc r720) or cut the TU there")
        hi = lo + sum(b - a for a, b in text_ranges)  # the units' bytes, holes excluded
        local = [s for s in elf.symbols() if s["shndx"] == elf.section(".text")["index"] and s["info"] >> 4 == 0 and s["info"] & 15 == 2 and s["name"] not in names]
        have = elf.section(".text")["size"] - sum(s["size"] for s in local)
        if have != hi - lo:
            out.append(f".text: the object holds {have:#x} B of the units' functions, their range is {hi - lo:#x} B "
                       f"({'a callee MWCC inlined that retail calls: #pragma auto_inline off or -inline on,noauto' if have < hi - lo else 'a function is missing or one is larger'})")
    if bad or (elf.section(".fzgxpool") or {"size": 0})["size"]:
        out.append("(the data sections are not compared with retail while scaffolding is in the object: its copies change their size)")
        return out
    dranges, problems, notes = data_ranges(p, module, elf, names)
    out += problems
    out += pool_escapes(p, module, units, elf, dranges)
    out += ["note: " + n for n in notes if not n.startswith("boundary: ")]
    return out


def overlaps(p, pl):
    """[(unit record, split, kind)] of the other units' splits that touch a new range; kind drop | tail | head."""
    module = pl["module"]
    by_src = {u["source"]: u for u in p.load_units()}
    own = {u["source"] for u in pl["units"]}
    out = []
    for s in p.splits(module):
        if s.unit in own:
            continue
        for name, lo, hi, _ in pl["ranges"]:
            if s.section != name or s.end <= lo or s.start >= hi:
                continue
            u = by_src.get(s.unit)
            require(u is not None and u.get("data"), f"{name} {lo:#x}..{hi:#x} overlaps {s.unit}, which is not a data-import unit")
            lost = [v for v in VERSIONS if unit_matches(u, v) and v not in pl["regions"]]
            require(not lost, f"{s.unit} also builds {lost}: the hoisted unit does not (a regional fragment of the import, "
                              "compile_source, has to keep it by hand)")
            if lo <= s.start and s.end <= hi:
                out.append((u, s, "drop"))
            elif s.start < lo < s.end <= hi:
                out.append((u, s, "tail"))
            elif lo <= s.start < hi < s.end:
                out.append((u, s, "head"))
            elif s.start < lo and hi < s.end:
                raise ValueError(f"{name} {lo:#x}..{hi:#x} lies inside the data unit {s.unit} ({s.start:#x}..{s.end:#x}): split the unit at "
                                 f"{lo:#x} and at {hi:#x} first (object boundaries; the part between becomes the TU's), then re-run:\n    "
                                 + tuboundary.split_hint(p, module, s.unit, name, lo, hi))
            else:
                raise ValueError(f"{s.unit} ({s.start:#x}..{s.end:#x}) straddles the range {name} {lo:#x}..{hi:#x}: an object of the unit crosses the boundary "
                                 f"(a dtk symbol that merges objects of two TUs): cut it at the boundary by hand or in symbols.txt\n    "
                                 + tuboundary.split_hint(p, module, s.unit, name, max(lo, s.start), min(hi, s.end)))
    return out


def snapshot_reader(rev):
    """A `git show REV:path`-like reader of the pre-hoist state: REV is a git revision or a directory laid out like the repository."""
    root = Path(rev)
    if root.is_dir():
        return lambda path: (root / path).read_text()
    return lambda path: subprocess.run(["git", "show", f"{rev}:{path}"], cwd=ROOT, capture_output=True, text=True, check=True).stdout


def drop_unused_devices(text):
    """(new text, [names]) The `#ifdef __MWERKS__ /* WARNING: compiler-diff device ... */ ... #endif` groups of the PROLOGUE of a regional fragment
    (the text before the first block) whose `#define`d names appear nowhere else in the file are removed, with the one-line comment right above
    them. The fragment is cut from the pre-hoist prologue, which carries the devices of the whole TU: the regional blocks use few of them."""
    first = text.find("/* fzgx:begin")
    lines = (text[:first] if first >= 0 else text).splitlines(keepends=True)
    rest = text[first:] if first >= 0 else ""
    dropped, i = [], 0
    while i < len(lines):
        marked = lines[i].startswith("#ifdef __MWERKS__ /* WARNING: compiler-diff device") or (
            lines[i].rstrip() == "#ifdef __MWERKS__" and i + 1 < len(lines) and lines[i + 1].startswith("/* WARNING: compiler-diff device"))
        if not marked:
            i += 1
            continue
        depth, j = 0, i
        while j < len(lines):
            d = re.match(r"\s*#\s*(if|ifdef|ifndef|endif)\b", lines[j])
            if d:
                depth += -1 if d.group(1) == "endif" else 1
            if depth == 0:
                break
            j += 1
        group = "".join(lines[i:j + 1])
        names = re.findall(r"^#define\s+(\w+)", group, re.M)
        others = "".join(lines[:i] + lines[j + 1:]) + rest
        if j < len(lines) and names and not any(re.search(rf"\b{re.escape(n)}\b", others) for n in names):
            a = i - 1 if i and re.match(r"/\*.*\*/\s*$", lines[i - 1]) and not lines[i - 1].startswith("/* WARNING") else i
            b = j + 2 if j + 1 < len(lines) and not lines[j + 1].strip() else j + 1
            del lines[a:b]
            dropped += names
            i = a
        else:
            i = j + 1
    return "".join(lines) + rest, dropped


def drop_unused_devices_everywhere(text):
    """(new text, [names]) Every marked device group of a regional fragment, the copies a `noprologue` block carries of its unit's prologue included,
    whose `#define`d names appear nowhere in the fragment outside the marked groups (a name used by any block keeps every copy of its group: a unit
    spans several blocks and only the first one holds the copy the others compile against). relmerge keeps the whole prologue in each regional
    unit, so a device nothing in the regional blocks names would otherwise be copied once per unit."""
    lines = text.splitlines(keepends=True)
    groups, i = [], 0
    while i < len(lines):
        marked = lines[i].startswith("#ifdef __MWERKS__ /* WARNING: compiler-diff device") or (
            lines[i].rstrip() == "#ifdef __MWERKS__" and i + 1 < len(lines) and lines[i + 1].startswith("/* WARNING: compiler-diff device"))
        if not marked:
            i += 1
            continue
        depth, j = 0, i
        while j < len(lines):
            d = re.match(r"\s*#\s*(if|ifdef|ifndef|endif)\b", lines[j])
            if d:
                depth += -1 if d.group(1) == "endif" else 1
            if depth == 0:
                break
            j += 1
        if j >= len(lines):
            break
        groups.append((i, j))
        i = j + 1
    inside = {k for a, b in groups for k in range(a, b + 1)}
    outside = "".join(l for k, l in enumerate(lines) if k not in inside)
    drop, dropped = set(), []
    for a, b in groups:
        names = re.findall(r"^#define\s+(\w+)", "".join(lines[a:b + 1]), re.M)
        if names and not any(re.search(rf"\b{re.escape(n)}\b", outside) for n in names):
            drop.update(range(a, b + 2 if b + 1 < len(lines) and not lines[b + 1].strip() else b + 1))
            dropped += names
    return "".join(l for k, l in enumerate(lines) if k not in drop), dropped


def prune_regional(text):
    """The regional fragment is cut from the PRE-hoist prologue, which carries the scaffolding of the whole TU. What no regional block names goes:
    the devices nothing uses (`drop_unused_devices`), then decl_prune's closure over the declarations and the `#if`/`#ifdef` pairs that end up
    empty. regcheck.py (PAL/JP objects, HEAD against the work copy) is the proof."""
    import decl_prune
    text, devs = drop_unused_devices(text)
    text, bdevs = drop_unused_devices_everywhere(text)
    devs += bdevs
    if devs:
        print(f"regional: unused device macros dropped: {', '.join(devs)}")
    new, n = decl_prune.prune(text)
    new = re.sub(r"#if(?:def)? [^\n]*\n\s*#endif\n", "", new)
    new = re.sub(r"\n{3,}", "\n\n", new)
    print(f"regional: decl_prune dropped {n} declarations ({len(text.splitlines())} -> {len(new.splitlines())} lines)")
    return new


def render_regions():
    """{file: text} of the PAL and JP split files configure.py renders from the canonical units (their configure must succeed:
    a range that `cannot be placed` exits here). Leaves the tree configured for the last version: the caller reconfigures USA."""
    out = {}
    for v in ("GFZP01", "GFZJ01"):
        cp = oracle.run([sys.executable, "configure.py", "--version", v])
        require(cp.returncode == 0, f"configure.py --version {v}: " + (cp.stdout + cp.stderr).strip()[-300:])
        base = ROOT / "build" / v / "splits"
        for f in sorted(base.rglob("splits.txt")):
            out[f"{v}/{f.relative_to(base)}"] = f.read_text()
    return out


def link_other_regions(regions):
    """An all-region hoisted unit replaces PAL/JP units too: link PAL (JP has no disc image here, so it is configured only:
    its split ranges must `be placed`). Prints what it proved; True when nothing failed."""
    ok = True
    for v in regions:
        if v == "GFZE01":
            continue
        cp = oracle.run([sys.executable, "configure.py", "--version", v])
        ok = ok and cp.returncode == 0
        print(f"{v}: configure {'ok' if cp.returncode == 0 else 'FAILED ' + (cp.stdout + cp.stderr).strip()[-200:]}")
        if v == "GFZP01" and cp.returncode == 0:
            cp = oracle.run(["ninja", "build/GFZP01/ok"], timeout=1800)
            ok = ok and cp.returncode == 0
            print(f"{v}: link {'verified' if cp.returncode == 0 else 'FAILED ' + (cp.stdout + cp.stderr).strip()[-300:]}")
    return ok


def cut_definitions(text, names, unit_symbols, boundary):
    """Remove the definitions (and `extern` lines) of `names` from a data-import unit text, whatever form they have."""
    try:
        return datatext.cut_definitions(text, names, unit_symbols, boundary)
    except ValueError as exc:
        raise ValueError(f"cannot trim the import unit: {exc}") from exc


def symbol_edits(p, pl, text):
    """symbols.txt text with the TU's data objects: sizes fixed, missing names added."""
    module, elf = pl["module"], pl["elf"]
    rsyms = p.symbols(module)
    starts = {n: lo for n, lo, _, _ in pl["ranges"]}
    done = []
    for s in pl["syms"]:
        sec = elf.sections[s["shndx"]] if 0 < s["shndx"] < len(elf.sections) else None
        if not sec or sec["name"] not in (".data", ".bss") or not s["size"] or s["name"].startswith(("@", ".")) or not s["name"]:
            continue
        addr = starts[sec["name"]] + s["value"]
        old = next((x for x in rsyms.values() if x.section == sec["name"] and x.addr == addr), None)
        kind = {1: "byte", 2: "2byte"}.get(s["size"])  # a 4-byte object may be a float: its `data:` is for the librarian
        attr = f" data:{kind}" if kind else ""
        if old is None:
            line = f"{s['name']} = {sec['name']}:0x{addr:08X}; // type:object size:0x{s['size']:X}{attr}\n"
            prev = [m for m in re.finditer(rf"^(\S+) = {re.escape(sec['name'])}:0x([0-9A-Fa-f]+);.*\n", text, re.M)
                    if int(m[2], 16) < addr]
            require(prev, f"{s['name']}: nowhere to insert")
            text = text[:prev[-1].end()] + line + text[prev[-1].end():]
            done.append(f"+ {s['name']} {sec['name']}:{addr:#x} size {s['size']:#x}")
            # a dtk symbol that spans the new object (a run of string literals and statics) ends where the object starts
            enc = next((x for x in rsyms.values() if x.section == sec["name"] and x.addr < addr < x.addr + x.size), None)
            cur = re.search(rf"^{re.escape(enc.name)} = [^\n]*?size:0x([0-9A-Fa-f]+)", text, re.M) if enc is not None else None
            if enc is not None and int(cur[1], 16) > addr - enc.addr:  # the first object of the run cuts it; later ones leave it
                text, n = re.subn(rf"^({re.escape(enc.name)} = [^\n]*?size:)0x[0-9A-Fa-f]+", rf"\g<1>0x{addr - enc.addr:X}", text, count=1, flags=re.M)
                require(n == 1, f"{enc.name}: size not found in symbols.txt")
                done.append(f"~ {enc.name} size {enc.size:#x} -> {addr - enc.addr:#x} (cut where {s['name']} starts)")
        elif old.name == s["name"] and old.size != s["size"]:
            text, n = re.subn(rf"^({re.escape(old.name)} = [^\n]*?size:)0x[0-9A-Fa-f]+", rf"\g<1>0x{s['size']:X}", text, count=1, flags=re.M)
            require(n == 1, f"{old.name}: size not found in symbols.txt")
            done.append(f"~ {old.name} size {old.size:#x} -> {s['size']:#x}")
            kind = {1: "byte", 2: "2byte"}.get(s["size"])
            if kind:  # a `data:4byte` left over from the larger object would contradict the new size
                line = re.search(rf"^{re.escape(old.name)} = [^\n]*$", text, re.M)
                fixed = re.sub(r"\bdata:\w+", f"data:{kind}", line[0]) if "data:" in line[0] else line[0] + f" data:{kind}"
                if fixed != line[0]:
                    text = text[:line.start()] + fixed + text[line.end():]
                    done.append(f"~ {old.name} data:{kind}")
        elif old.name != s["name"]:
            done.append(f"! {s['name']} at {addr:#x} is {old.name} in symbols.txt: rename by hand")
    return text, done


def stable_strip_line(text, name, tu):
    """strip_allow.txt text with the line of `name`: after the last line that names the same TU file, else before the first line whose
    TU file name sorts after ours (never at the end: two TUs of one module would share the last line as context)."""
    line = f"{name}  # {Path(tu).name}, inlined everywhere (rel_hoist.py)"

    def tu_name(s):
        m = re.search(r"#\s*([\w.]+\.c)\b", s)
        return m[1] if m else ""
    return tu_patch.insert_line(text, line, after_pred=lambda ln: tu_name(ln) == Path(tu).name, key=tu_name)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("tu")
    ap.add_argument("--symbols", action="store_true")
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--regional-from", default="HEAD", metavar="REV|DIR",
                    help="the pre-hoist state the PAL/JP fragments are cut from (git revision or directory; default HEAD)")
    ap.add_argument("--patch", metavar="OUT.patch", help="write the changes as one patch against --patch-base (see above)")
    ap.add_argument("--patch-base", default="HEAD", metavar="REV|DIR", help="the pristine state the patch is made against (default HEAD)")
    ap.add_argument("--patch-also", nargs="*", default=[], metavar="PATH", help="more files (repository-relative) whose current text goes into the patch")
    ap.add_argument("--text", metavar="FILE", help="the hoisted text of the TU: planned and written into the patch (or by --apply) in place of src/<tu>, "
                    "which is never touched without --apply (the file as it stands is the default)")
    ap.add_argument("--force", action="store_true", help="plan on RETAIL extents when the text is still incomplete (object size, section bytes and ends "
                    "refused otherwise): the refusals print as FORCED lines, the patch is a measurement aid and --apply is refused")
    ap.add_argument("--prune-regional", action="store_true", help="prune the regional fragment of the declarations nothing in it names (decl_prune) and of the "
                    "`#if` pairs left empty; the proof is regcheck.py (PAL/JP objects, HEAD against the work copy)")
    a = ap.parse_args()
    require(Path.cwd() == ROOT, "run at the repository root")
    require(not (a.force and a.apply), "--force is a measurement aid: the text must pass the strict plan before --apply")
    p = Project()
    hoist_text = Path(a.text).read_text() if a.text else None  # not `text`: the splits code below reuses that name
    pl = plan(p, a.tu, hoist_text, force=a.force)
    mod, tu = pl["module"], pl["tu"]
    for line in pl["forced"]:
        print(line)
    note = tufile.trailers_note(tu, tufile.parse(hoist_text if hoist_text is not None else (ROOT / "src" / tu).read_text()))
    if note:
        print("  note:", note)
    ov = overlaps(p, pl)
    print(f"{tu}: ranges " + ", ".join(f"{n} {lo:#x}..{hi:#x}" for n, lo, hi, _ in pl["ranges"]))
    print("stripped by the link:", pl["stripped"] or "-")
    for n in pl["notes"]:
        print("  note:", n)
    for u, s, kind in ov:
        print(f"  {kind:5} {s.unit} {s.section} {s.start:#x}..{s.end:#x}")
    frags, regional_text = [], ""
    if pl["mixed"]:
        import relmerge  # scoped: the one definition of the fragment rule (its module code only creates .fzgx/tu_collapse/tmp)
        relmerge.git_show = snapshot_reader(a.regional_from)
        _, frags, regional_text = relmerge.regional(tu, {s for u in pl["units"] for s in u["symbols"]}, set())
        if a.prune_regional and regional_text:
            regional_text = prune_regional(regional_text)
        print(f"regions: GFZE01 only; retained for PAL/JP in {tu[:-2]}_regional.c:")
        for f in frags:
            print(f"  {f['source']} {f['matching_for']} {len(f['symbols'])} symbols, split " + "; ".join(x.strip() for x in f["regional_split"]))
    else:
        print("regions: " + ", ".join(pl["regions"]) + " (every unit builds them; the hoisted unit keeps them: run gate.sh)")
    if not (a.apply or a.symbols or a.patch):
        return
    cfg = p.module_config_dir(mod)
    st = tu_patch.Staged(ROOT)
    units = p.load_units()
    imports = json.loads(IMPORTS.read_text())
    splits = (cfg / "splits.txt").read_text()
    new_units, drop_src, trims = [], set(), {}
    first = True
    for u in units:
        if u.get("tu") == tu:
            if first:
                rec = {"module": mod, "source": tu, "symbols": [s for x in pl["units"] for s in x["symbols"]],
                       "status": "matching", "mw_version": tutrial.lead_unit(pl["units"]).get("mw_version"),
                       "extra_cflags": list(tutrial.lead_unit(pl["units"]).get("extra_cflags") or []), "collapsed": True}
                if pl["mixed"]:  # the units disagree on regions: the hoisted unit is USA-only, the fragments keep PAL/JP
                    rec["matching_for"] = ["GFZE01"]
                elif "matching_for" in pl["units"][0]:  # absent = every region, as the units it replaces
                    rec["matching_for"] = pl["units"][0]["matching_for"]
                new_units.append(rec)
                first = False
            continue
        new_units.append(u)
    for u, s, kind in ov:
        if kind == "drop":
            drop_src.add(u["source"])
        else:
            trims[u["source"]] = (u, s, kind)
    gone_syms = {}
    for u, s, kind in ov:
        lo, hi = next((l, h) for n, l, h, _ in pl["ranges"] if n == s.section)
        for sym in p.symbols(mod).values():
            if sym.section == s.section and s.start <= sym.addr < s.end and lo <= sym.addr < hi and sym.name in u["symbols"]:
                gone_syms.setdefault(u["source"], []).append(sym.name)
    out_units = []
    for u in new_units:
        if u["source"] in drop_src:
            continue
        if u["source"] in trims:
            u = dict(u, symbols=[x for x in u["symbols"] if x not in gone_syms.get(u["source"], [])])
        out_units.append(u)
    # splits
    blk = lambda name: re.search(rf"^{re.escape(name)}:\n((?:\t.*\n)*)\n?", splits, re.M)
    body = f"{tu}:\n" + "".join(f"\t{n:<11} start:0x{lo:08X} end:0x{hi:08X} align:{al}\n" for n, lo, hi, al in
                                sorted(pl["ranges"], key=lambda r: ORDER.index(r[0]))) + "\n"
    firstu = True
    for u in pl["units"]:
        m = blk(u["source"])
        splits = splits[:m.start()] + (body if firstu else "") + splits[m.end():]
        firstu = False
    for src in drop_src:
        m = blk(src)
        splits = splits[:m.start()] + splits[m.end():]
    for src, (u, s, kind) in trims.items():
        lo, hi = next((l, h) for n, l, h, _ in pl["ranges"] if n == s.section)
        m = blk(src)
        text = m[1]
        text = re.sub(r"end:0x[0-9A-Fa-f]+", f"end:0x{lo:08X}", text) if kind == "tail" else re.sub(r"start:0x[0-9A-Fa-f]+", f"start:0x{hi:08X}", text)
        if kind == "head":
            # the part that stays now starts at `hi`: its alignment cannot exceed that address's (a 4-byte object after the TU's section)
            al = int(re.search(r"align:(\d+)", text)[1])
            while hi % al:
                al //= 2
            text = re.sub(r"align:\d+", f"align:{al}", text)
        splits = splits[:m.start(1)] + text + splits[m.end(1):]
    # data imports
    for src in drop_src:
        for k in [k for k, v in imports.items() if v.get("source") == src]:
            del imports[k]
    for src, names in gone_syms.items():
        for n in names:
            imports.pop(f"{mod}:{n}", None)
    strip_path = cfg / "strip_allow.txt"
    strip = strip_path.read_text() if strip_path.exists() else ""  # a module without inlined static helpers has none
    for n in pl["stripped"]:
        if not re.search(rf"^{re.escape(n)}\b", strip, re.M):
            strip = stable_strip_line(strip, n, tu) if strip else f"{n}  # {Path(tu).name}, inlined everywhere (rel_hoist.py)\n"
    sym_text, sym_done = symbol_edits(p, pl, (cfg / "symbols.txt").read_text()) if a.symbols else (None, [])
    for line in sym_done:
        print("  symbols.txt", line)
    # everything this run writes, staged: --patch needs no more, --apply writes it
    for src, (u, s, kind) in trims.items():
        path = ROOT / "src" / src
        lo, hi = next((l, h) for n, l, h, _ in pl["ranges"] if n == s.section)
        st.put(path, cut_definitions(path.read_text(), gone_syms.get(src, []), u["symbols"], lo if kind == "tail" else hi))
    if hoist_text is not None:
        st.put(ROOT / "src" / tu, hoist_text)
    st.put(cfg / "splits.txt", splits)
    st.put(p.units_path, dump_units(out_units))
    if frags:
        cur = FRAGMENTS.read_text()
        for f in frags:
            cur = tu_patch.insert_record(cur, f, lambda r: (r.get("module", ""), r.get("source", "")))
        st.put(FRAGMENTS, cur)
        st.put(ROOT / "src" / frags[0]["tu"], regional_text)
    st.put(IMPORTS, json.dumps(imports, indent=2, sort_keys=True) + "\n")
    if drop_src:
        alt = "|".join(re.escape(s) for s in sorted(drop_src))
        st.put(HASHES, re.sub(r'^"src/(%s)": "[0-9a-f]+",?\n' % alt, "", HASHES.read_text(), flags=re.M))
        st.put(HAND, re.sub(r'^  "(%s)",?\n' % alt, "", HAND.read_text(), flags=re.M))
    if strip or strip_path.exists():
        st.put(strip_path, strip)
    if sym_text is not None:
        st.put(cfg / "symbols.txt", sym_text)
    for src in drop_src:
        st.delete(ROOT / "src" / src)

    def write_patch():
        if a.patch:
            read = tu_patch.reader(a.patch_base)
            # data units this copy created or edited before the hoist (rel_data_split.py) belong to the TU's patch too
            data = [q for q in tu_patch.changed_files(a.patch_base, f"src/rel/{mod}/data", ROOT) if q not in st.new]
            text = st.patch(read, also=[ROOT / "src" / tu] + [ROOT / x for x in a.patch_also] + data)
            Path(a.patch).write_text(text)
            print(f"patch: {a.patch} ({len(re.findall(r'^@@', text, re.M))} hunks, {len(re.findall(r'^--- ', text, re.M))} files)"
                  + ("  FORCED PLAN: a measurement aid, not deliverable until the strict plan accepts the text" if a.force else ""))
    if not a.apply:
        write_patch()
        return
    files = st.snapshot()
    with oracle.build_lock():
        try:
            before = render_regions() if frags else None
            st.apply()
            for u in pl["units"]:
                tufile.gen_path(p, u["source"]).unlink(missing_ok=True)
            if frags:
                after = render_regions()
                changed = sorted(k for k in set(before) | set(after) if before.get(k) != after.get(k))
                require(not changed, "the PAL/JP split files changed: " + ", ".join(changed[:4]))
                print(f"PAL/JP configure: {len(after)} split files identical to the state before the hoist")
            cfg_r = oracle.configure(p)
            ok = cfg_r.returncode == 0
            if not ok:
                print("configure failed:", (cfg_r.stdout + cfg_r.stderr)[-1500:])
            if ok:
                rl = oracle.relink(p)
                ok = rl.returncode == 0
                if not ok:
                    print("relink failed:", (rl.stdout + rl.stderr)[-3000:])
            if ok and not pl["mixed"] and len(pl["regions"]) > 1:
                ok = link_other_regions(pl["regions"])
                oracle.configure(p)
        except BaseException:
            ok = False
            raise
        finally:
            if not ok:
                for path, data in files.items():
                    if data is None:
                        path.unlink(missing_ok=True)
                    else:
                        path.write_bytes(data)
                tufile.regenerate(p)
                oracle.configure(p)
                print("link failed: every touched file put back")
    print("linked, build.sha1 verified" if ok else "FAILED")
    if ok:
        write_patch()
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    try:
        main()
    except ValueError as exc:
        sys.exit(f"rel_hoist: {exc}")
