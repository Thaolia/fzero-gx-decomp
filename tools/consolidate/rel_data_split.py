#!/usr/bin/env python3
"""Split a REL data-import unit at object boundaries (the REL twin of data_split.py).

  rel_data_split.py rel/MODULE/data/UNIT.c SYMBOL [SYMBOL...] [--apply]
  rel_data_split.py rel/MODULE/data/UNIT.c --list

Each SYMBOL starts a new unit `rel/MODULE/data/SYMBOL.c` holding the definitions from it up to the next split point.
Use it before rel_hoist.py when the range a TU owns lies strictly inside one import unit (rel_hoist refuses a unit that
straddles the range: it only trims a head or a tail). Cut at the start and at the end of the range; the middle unit is
then dropped by rel_hoist. The preamble (includes, extern declarations before the first definition) is kept in every
part, the text between two definitions travels with the one that follows. The new units are hand-owned like the one
they come from (state/dataimports/hand_owned.json), their import records follow their symbols, the unit's `symbols`
list is divided by address. A unit is aligned to its most aligned object: a cut that falls on a weaker boundary is refused.

The unit text is read by datatext.py, so every form of definition is cut: plain `#pragma explicit_zero_data` blocks, bare
`.bss` definitions, `#ifdef __MWERKS__` groups and externs inside them. A cut is refused, with the reason, when it falls
inside an item that defines several symbols, or inside the range one portable `#else` struct covers (an X-retail owner view:
the cut would leave the port with half an object). --list prints the items and which symbols can start a part.
"""
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools/consolidate"))
import datatext  # noqa: E402
from fzgx.project import Project, dump_units  # noqa: E402

IMPORTS = ROOT / "state/dataimports/GFZE01.json"
HAND = ROOT / "state/dataimports/hand_owned.json"
ALIGNED = re.compile(r"__attribute__\(\(aligned\((\d+)\)\)\)")


def parts_of(text, symbols, cuts, rsyms):
    """[(text, align)] of the parts a cut list makes, in address order (the first keeps the unit's name); SystemExit with the reason
    when a cut cannot be made. A definition goes to the part its retail ADDRESS falls in, whatever the order of the text (an importer
    writes uninitialised objects in first-use order: `.bss` units list 0x184 before 0x180); inside a part the text order is kept."""
    items = datatext.scan(text, symbols)
    defs = [(n, it) for n, it in enumerate(items) if it.kind == "def" and it.defs]
    if not defs:
        raise SystemExit("no definition found in the unit text")
    lacking = sorted({s for _, it in defs for s in it.defs if s not in rsyms})
    if lacking:
        raise SystemExit(f"{lacking[:4]}: not in symbols.txt, no address to cut by")
    first_of = {}
    for k, (n, it) in enumerate(defs):
        for s in it.defs:
            first_of.setdefault(s, k)
    cut_addr = []
    for c in cuts:
        if c not in first_of:
            raise SystemExit(f"{c}: not defined by the unit text (the definitions are {[s for _, it in defs for s in it.defs][:8]}...)")
        cut_addr.append(rsyms[c].addr)
    cut_addr = sorted(set(cut_addr))
    if len(cut_addr) != len(cuts):
        raise SystemExit("a cut must be given once")
    spans = [(min(rsyms[s].addr for s in it.defs), max(rsyms[s].addr for s in it.defs)) for _, it in defs]
    for (lo, hi), (n, it) in zip(spans, defs):
        for c in cut_addr:
            if lo < c <= hi:
                raise SystemExit(f"{it.defs[0]} defines {', '.join(it.defs)} in one definition ({lo:#x}..{hi:#x}): a cut at {c:#x} falls inside it; "
                                 "give the symbols their own definitions first")
        view = datatext.owner_view(it)
        for c in cut_addr:
            if view and view[0] < c <= view[1]:
                raise SystemExit(f"cut at {c:#x} lies inside the portable view of {it.defs[0]} ({view[0]:#x}..{view[1]:#x}): outside MWCC that range is "
                                 "one struct, a cut would leave the port with half an object (X-retail owner); split the view first")
    body0 = datatext.comment_start(items, defs[0][0])  # a comment directly above a definition travels with it
    preamble = text[:body0]
    segs = [[] for _ in range(len(cut_addr) + 1)]
    for k, ((n, it), (lo, _hi)) in enumerate(zip(defs, spans)):
        a = body0 if k == 0 else items[defs[k - 1][0]].end
        b = len(text) if k == len(defs) - 1 else it.end
        segs[sum(1 for c in cut_addr if lo >= c)].append(text[a:b])
    if not all(segs):
        raise SystemExit(f"a part would be empty: no definition falls between the cuts {[hex(c) for c in cut_addr]}")
    parts = []
    for i, ss in enumerate(segs):
        body = "".join(ss)
        body = body.lstrip("\n") if i else body
        align = max([int(x) for x in ALIGNED.findall(body)] or [1])
        parts.append((preamble + body, align))
    return parts


def main():
    args = [a for a in sys.argv[1:] if a not in ("--apply", "--list")]
    if not args:
        raise SystemExit(__doc__)
    unit, cuts = args[0], args[1:]
    mod = unit.split("/")[1]
    p = Project()
    rec = next((u for u in p.load_units() if u["source"] == unit), None)
    if rec is None:
        raise SystemExit(f"{unit}: not a unit of units.json")
    text = (ROOT / "src" / unit).read_text()
    rsyms = p.symbols(mod)
    items = datatext.scan(text, rec["symbols"])
    if "--list" in sys.argv:
        for it in items:
            if it.kind == "def" and it.defs:
                view = datatext.owner_view(it)
                names = ", ".join(f"{s}@{rsyms[s].addr:#x}" if s in rsyms else s for s in it.defs)
                print(f"  def    {names}" + (f"   [portable view {view[0]:#x}..{view[1]:#x}: no cut inside]" if view else ""))
        return
    sp = [s for s in p.splits(mod) if s.unit == unit]
    if len(sp) != 1:
        raise SystemExit(f"{unit}: expected one split section, found {[s.section for s in sp]}")
    sec, lo, hi = sp[0].section, sp[0].start, sp[0].end
    parts = parts_of(text, rec["symbols"], cuts, rsyms)
    cut_syms = [c for c in sorted(cuts, key=lambda c: rsyms[c].addr)]
    bounds = [lo] + [rsyms[c].addr for c in cut_syms] + [hi]
    names = [unit] + [f"rel/{mod}/data/{c}.c" for c in cut_syms]
    for (_, align), dest, a, b in zip(parts, names, bounds, bounds[1:]):
        if a & (align - 1):
            raise SystemExit(f"{dest}: 0x{a:08X} does not satisfy its contents' alignment {align}")
        print(f"{Path(dest).stem}: {sec} 0x{a:08X}..0x{b:08X} align {align}")
    if "--apply" not in sys.argv:
        return
    units = p.load_units()
    imports = json.loads(IMPORTS.read_text())
    at = next(i for i, u in enumerate(units) if u["source"] == unit)
    old = units[at]
    entries, blk = [], ""
    for (body, align), dest, a, b in zip(parts, names, bounds, bounds[1:]):
        (ROOT / "src" / dest).write_text(body)
        mine = [s for s in old["symbols"] if s in rsyms and a <= rsyms[s].addr < b]
        entries.append(dict(old, source=dest, symbols=mine))
        blk += f"{dest}:\n\t{sec:<11} start:0x{a:08X} end:0x{b:08X} align:{align}\n\n"
        for v in imports.values():
            if v.get("source") == unit and v.get("symbol") in mine:
                v.update(source=dest, unit_start=a, unit_size=b - a, section_size=b - a, unit_align=align)
    left = {s for e in entries for s in e["symbols"]}
    lost = [s for s in old["symbols"] if s not in left]
    if lost:
        raise SystemExit(f"symbols of {unit} outside every part (not in symbols.txt?): {lost[:6]}")
    units[at:at + 1] = entries
    cfg = p.module_config_dir(mod) / "splits.txt"
    splits = cfg.read_text()
    m = re.search(rf"^{re.escape(unit)}:\n\t{re.escape(sec)}[^\n]*\n\n?", splits, re.M)
    cfg.write_text(splits[:m.start()] + blk + splits[m.end():])
    p.units_path.write_text(dump_units(units))
    IMPORTS.write_text(json.dumps(imports, indent=2, sort_keys=True) + "\n")
    hand = HAND.read_text()
    if f'"{unit}"' in hand:
        new = "".join(f'  "{e["source"]}",\n' for e in entries[1:])
        hand = hand.replace(f'  "{unit}",\n', f'  "{unit}",\n' + new, 1)
        HAND.write_text(hand)
    print("applied")


if __name__ == "__main__":
    main()
