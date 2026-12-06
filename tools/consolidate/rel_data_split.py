#!/usr/bin/env python3
"""Split a REL data-import unit at object boundaries (the REL twin of data_split.py).

  rel_data_split.py rel/MODULE/data/UNIT.c SYMBOL [SYMBOL...] [--apply]

Each SYMBOL starts a new unit `rel/MODULE/data/SYMBOL.c` holding the definitions from it up to the next split point.
Use it before rel_hoist.py when the range a TU owns lies strictly inside one import unit (rel_hoist refuses a unit that
straddles the range: it only trims a head or a tail). Cut at the start and at the end of the range; the middle unit is
then dropped by rel_hoist. The preamble (includes, extern declarations before the first definition) is kept in every
part, the text between two definitions travels with the one that follows. The new units are hand-owned like the one
they come from (state/dataimports/hand_owned.json), their import records follow their symbols, the unit's `symbols`
list is divided by address. A unit is aligned to its most aligned object: a cut that falls on a weaker boundary is refused.
"""
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
from fzgx.project import Project, dump_units  # noqa: E402

IMPORTS = ROOT / "state/dataimports/GFZE01.json"
HAND = ROOT / "state/dataimports/hand_owned.json"
BLOCK = re.compile(r'#pragma explicit_zero_data on\n__declspec\(section "([^"]+)"\)[^\n]*?\b(\w+)(?:\[\w*\])? __attribute__\(\(aligned\((\d+)\)\)\).*?#pragma explicit_zero_data reset\n', re.S)


def main():
    args = [a for a in sys.argv[1:] if a != "--apply"]
    unit, cuts = args[0], args[1:]
    mod = unit.split("/")[1]
    p = Project()
    text = (ROOT / "src" / unit).read_text()
    blocks = list(BLOCK.finditer(text))
    names = [m[2] for m in blocks]
    if not blocks or any(c not in names for c in cuts):
        raise SystemExit(f"{unit}: cannot find every split symbol among the plain definitions {names[:8]}...")
    sections = {m[1] for m in blocks}
    if len(sections) != 1:
        raise SystemExit(f"{unit}: more than one section {sections}")
    sec = sections.pop()
    rsyms = p.symbols(mod)
    sp = [s for s in p.splits(mod) if s.unit == unit and s.section == sec]
    if len(sp) != 1:
        raise SystemExit(f"{unit}: expected one {sec} split")
    lo, hi = sp[0].start, sp[0].end
    preamble = text[:blocks[0].start()]
    starts = [0] + sorted(names.index(c) for c in cuts)
    if starts[1:] != sorted(set(starts[1:])) or 0 in starts[1:]:
        raise SystemExit("a cut must be a definition other than the first one, once")
    parts = []
    for i, first in enumerate(starts):
        last = starts[i + 1] if i + 1 < len(starts) else len(blocks)
        body_start = blocks[0].start() if not first else blocks[first - 1].end()
        body_end = blocks[last - 1].end() if last < len(blocks) else len(text)
        align = max(int(m[3]) for m in blocks[first:last])
        parts.append((names[first], preamble + text[body_start:body_end].lstrip("\n"), align))
    bounds = [lo] + [rsyms[c].addr for c in cuts] + [hi]
    bounds[1:-1] = sorted(bounds[1:-1])
    for (first, _, align), a, b in zip(parts, bounds, bounds[1:]):
        if a & (align - 1):
            raise SystemExit(f"{first}: 0x{a:08X} does not satisfy its contents' alignment {align}")
        print(f"{first}: {sec} 0x{a:08X}..0x{b:08X} align {align}")
    if "--apply" not in sys.argv:
        return
    units = p.load_units()
    imports = json.loads(IMPORTS.read_text())
    at = next(i for i, u in enumerate(units) if u["source"] == unit)
    old = units[at]
    entries, blk = [], ""
    for (first, body, align), a, b in zip(parts, bounds, bounds[1:]):
        dest = unit if first == parts[0][0] else f"rel/{mod}/data/{first}.c"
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
