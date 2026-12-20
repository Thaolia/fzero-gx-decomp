#!/usr/bin/env python3
"""palsym.py: resolve a PAL symbol name or a PAL address (the name-suffix trap of config/GFZP01).

  python3 tools/portable/palsym.py NAME|ADDR [--module M] [--section .rodata] [--version GFZP01] [--build build/GFZP01] [--json]

The PAL symbols.txt files (config/GFZP01/<module>/symbols.txt) reuse the USA names at the PAL addresses: `lbl_1_rodata_2788` is
at 0x2A70 in PAL (0x2788 is its USA address), and `lbl_1_rodata_2A70` is at PAL 0x2D60, so the name suffix is NOT the address
and a reader who looks for 0x2A70 under the suffix finds another object (r850: three agents). This prints, for a name:

  PAL        section, address, size (PAL lines carry none: the distance to the next symbol is given as `~`), scope, type
  suffix     the address the name suffix suggests, WARN when it differs from the PAL address (and by how much), and the PAL
             symbol that lives at the suffix address (the decoy)
  USA        the address of the same name in config/GFZE01 (symbols of the USA build), its size, scope and data type
  dtk unit   the split unit that holds the address: an explicit unit of build/GFZP01/splits/<module>/splits.txt (a source file:
             the pal_split ones are `.c` units at explicit PAL addresses), else the auto unit auto_NN_ADDR_<sec> (the file of
             build/GFZP01/<module>/obj or asm whose start is the greatest at or before the address)
  fragment   the entries of config/GFZE01/regional_fragments.json that cover it: a `pal_split` range (PAL addresses) that holds
             the address, and the entries (pal_split or regional_split) that list the name in `symbols` (a regional_split range
             is in USA addresses)

An ADDR (hex, `0x` optional, a DOL address 0x80xxxxxx too) is resolved in every module (or --module, and --section) to the symbol
that starts at or covers it, and to the decoys: the symbols whose NAME suffix is that number, with the address they really have.
A token that is also a symbol name is a name (`--addr` / `--name` force the reading). --module takes a REL name or `dol`; without
it every module is searched. Exit status: 0 when something was found, 1 when nothing, 2 for a bad argument."""
import argparse
import bisect
import collections
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import _elfmini  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
LINE = re.compile(r"^(?P<name>\S+)\s*=\s*(?P<sec>\.\w+):0x(?P<addr>[0-9A-Fa-f]+);\s*//(?P<attrs>.*)$")
# the generated names that carry an address: lbl_<id>_<section>_<ADDR>, fn_<id>_<ADDR>, jumptable_<id>_<section>_<ADDR>, lbl_<DOL address>
SUFFIX = re.compile(r"^(?:lbl|fn|jumptable)_(?:\d+_)?(?:(?:rodata|data|bss|ctors|dtors|sdata2?|sbss2?)_)?([0-9A-F]{1,8})$")
SPLIT_SEC = re.compile(r"^\s+(?P<sec>\.\w+)\s+start:0x(?P<lo>[0-9A-Fa-f]+)\s+end:0x(?P<hi>[0-9A-Fa-f]+)")
SECTION_WORDS = {"rodata": ".rodata", "data": ".data", "bss": ".bss", "sdata": ".sdata", "sbss": ".sbss", "sdata2": ".sdata2",
                 "sbss2": ".sbss2", "ctors": ".ctors", "dtors": ".dtors", "text": ".text", "init": ".init", "extab": "extab",
                 "extabindex": "extabindex"}


class Sym:
    __slots__ = ("name", "sec", "addr", "size", "attrs", "est", "dtk")

    def __init__(self, name, sec, addr, attrs):
        self.name, self.sec, self.addr, self.attrs = name, sec, addr, attrs
        m = re.search(r"\bsize:0x([0-9A-Fa-f]+)", attrs)
        self.size = int(m[1], 16) if m else None
        self.est = None
        self.dtk = False

    def attr(self, key):
        m = re.search(r"\b%s:(\S+)" % key, self.attrs)
        return m[1] if m else None


class Table:
    """the symbols of one symbols.txt: by name, by (section, address)"""

    def __init__(self, path):
        self.path = path
        self.by_name = {}
        self.by_sec = collections.defaultdict(list)
        if not path.exists():
            return
        for line in path.read_text().splitlines():
            m = LINE.match(line)
            if not m:
                continue
            s = Sym(m["name"], m["sec"], int(m["addr"], 16), m["attrs"])
            self.by_name.setdefault(s.name, []).append(s)
            self.by_sec[s.sec].append(s)
        for sec, syms in self.by_sec.items():
            syms.sort(key=lambda s: s.addr)
            for a, b in zip(syms, syms[1:]):
                if b.addr > a.addr:
                    a.est = b.addr - a.addr

    def covering(self, sec, addr, exact=False):
        """the symbol of the section that starts at addr; unless `exact`, else the one whose size reaches it. The PAL lines have
        no size, so a symbol without one covers up to the next symbol only as an estimate (callers use the dtk object first)"""
        syms = self.by_sec.get(sec, [])
        i = bisect.bisect_right([s.addr for s in syms], addr) - 1
        if i < 0:
            return None
        s = syms[i]
        if s.addr == addr:
            return s
        size = s.size if s.size is not None else s.est
        return s if not exact and size is not None and addr < s.addr + size else None


def modules(version):
    """{module name: symbols.txt path}; `dol` is config/<version>/symbols.txt"""
    base = ROOT / "config" / version
    out = {"dol": base / "symbols.txt"}
    for d in sorted(p for p in base.iterdir() if p.is_dir()):
        if (d / "symbols.txt").exists():
            out[d.name] = d / "symbols.txt"
    return out


def hexs(v):
    return "0x%X" % v


def fmt_size(s):
    if s.size is not None:
        return "size 0x%X" % s.size
    return "size ~0x%X (to the next symbol; the PAL line has none)" % s.est if s.est is not None else "size unknown"


def name_section(name):
    """the section the name says (`lbl_1_rodata_2A70` -> .rodata), None when it says none (a function name)"""
    for w in re.split(r"_", name)[1:-1]:
        if w in SECTION_WORDS:
            return SECTION_WORDS[w]
    return None


def splits_units(version, module):
    """[(unit path, section, lo, hi)] of the explicit units of the module's split file (the one the build uses)"""
    cands = [ROOT / "build" / version / "splits" / module / "splits.txt", ROOT / "config" / version / module / "splits.txt"]
    if module == "dol":
        cands = [ROOT / "build" / version / "splits" / "dol" / "splits.txt", ROOT / "config" / version / "splits.txt"]
    for p in cands:
        if p.exists():
            out, unit = [], None
            for line in p.read_text().splitlines():
                if line and not line[0].isspace() and line.endswith(":"):
                    unit = line[:-1]
                    continue
                m = SPLIT_SEC.match(line)
                if m and unit:
                    out.append((unit, m["sec"], int(m["lo"], 16), int(m["hi"], 16)))
            return p, out
    return None, []


def auto_unit(build, module, sec, addr):
    """the auto_NN_ADDR_<sec> unit of build/<version>/<module>/obj (asm) with the greatest start <= addr"""
    d = build / ("obj" if module == "dol" else module + "/obj")
    word = sec.lstrip(".")
    best = None
    if not d.exists():
        return None
    for f in d.glob("auto_*_%s.o" % word):
        m = re.match(r"auto_(\d+)_([0-9A-F]+)_" + re.escape(word) + r"\.o$", f.name)
        if m and int(m[2], 16) <= addr and (best is None or int(m[2], 16) > best[0]):
            best = (int(m[2], 16), f.name[:-2])
    return best[1] if best else None


_UNIT_CACHE = {}


def unit_symbols(build, module, sec, unit):
    """[(name, absolute address, size)] of the OBJECT / FUNC symbols of the dtk object build/<module>/obj/<unit>.o (the real sizes:
    the PAL symbols.txt lines carry none); [] when the file is missing"""
    d = build / ("obj" if module == "dol" else module + "/obj")
    key = (str(d), unit)
    if key not in _UNIT_CACHE:
        out = []
        f = d / (unit + ".o")
        m = re.match(r"auto_\d+_([0-9A-F]+)_", unit or "")
        if f.exists() and m:
            e = _elfmini.Elf(f)
            base = int(m[1], 16)
            out = [(y.name, base + y.value, y.size) for y in e.symbols if y.type in (1, 2) and y.name and y.size]
        _UNIT_CACHE[key] = out
    return _UNIT_CACHE[key]


def dtk_size(build, module, s):
    """the size the dtk object gives the symbol at its PAL address (None: no auto unit file, or no symbol there)"""
    unit = auto_unit(build, module, s.sec, s.addr)
    return next((z for n, a, z in unit_symbols(build, module, s.sec, unit) if a == s.addr and n == s.name), None) if unit else None


def resolve_in_unit(build, module, table, sec, addr):
    """the symbol of the dtk object (auto unit) that contains addr, as a Sym of the module's table when symbols.txt has the name
    (its size then comes from the object); None when there is no object or no symbol reaches the address"""
    unit = auto_unit(build, module, sec, addr)
    for n, a, z in unit_symbols(build, module, sec, unit) if unit else []:
        if a <= addr < a + z:
            hit = next((x for x in table.by_name.get(n, []) if x.sec == sec and x.addr == a), None)
            if hit is not None:
                hit.size, hit.dtk = z, True
                return hit
    return None


def fragments(frags, version, module, name, sec, addr):
    """the regional_fragments.json entries of the module that cover the symbol: a pal_split range holding the PAL address, and
    every entry listing the name in `symbols`"""
    hit = []
    for u in frags:
        if u.get("module") != module or version not in u.get("matching_for", []):
            continue
        why = []
        for line in u.get("pal_split", []):
            m = SPLIT_SEC.match(line)
            if m and addr is not None and m["sec"] == sec and int(m["lo"], 16) <= addr < int(m["hi"], 16):
                why.append("pal_split range %s 0x%s..0x%s holds the PAL address" % (sec, m["lo"], m["hi"]))
        if name in u.get("symbols", []):
            key = "pal_split" if u.get("pal_split") else "regional_split" if u.get("regional_split") else "-"
            why.append("lists the name in symbols (%s%s)" % (key, ", USA addresses" if key == "regional_split" else ""))
        if why:
            hit.append((u["source"], u.get("tu") or "", why))
    return hit


def describe(version, module, tables, usa, frags, build, s):
    lines = [f"{s.name}  [{module}]"]
    if s.size is None and (z := dtk_size(build, module, s)) is not None:
        s.size, s.dtk = z, True
    lines.append(f"  PAL        {s.sec}:{hexs(s.addr)}  {fmt_size(s)}{' (from the dtk object)' if s.dtk else ''}  scope {s.attr('scope') or '-'}  type {s.attr('type') or '-'}"
                 + (f"  data {s.attr('data')}" if s.attr('data') else ""))
    m = SUFFIX.match(s.name)
    suffix = int(m[1], 16) if m else None
    nsec = name_section(s.name)
    if nsec and nsec != s.sec:
        lines.append(f"  WARN       the name says {nsec}, the PAL symbol is in {s.sec}")
    if suffix is not None:
        if suffix != s.addr:
            lines.append(f"  suffix     0x{m[1]}  !! WARN: the name suffix is not the PAL address (PAL {hexs(s.addr)} = suffix "
                         f"{'+' if s.addr >= suffix else '-'} {hexs(abs(s.addr - suffix))}); the suffix is a USA address (see the USA row), not a PAL one")
            decoy = next((d for d in tables.by_sec.get(s.sec, []) if d.addr == suffix), None)
            if decoy is not None:
                lines.append(f"             the PAL symbol that starts at {s.sec}:{hexs(suffix)} is {decoy.name}, not this one")
            else:
                lines.append(f"             no PAL symbol starts at {s.sec}:{hexs(suffix)}")
        else:
            lines.append(f"  suffix     0x{m[1]} = the PAL address")
    us = usa.by_name.get(s.name, [])
    if us:
        for u in us:
            lines.append(f"  USA        {u.sec}:{hexs(u.addr)}  {fmt_size(u)}  scope {u.attr('scope') or '-'}"
                         + (f"  data {u.attr('data')}" if u.attr('data') else "")
                         + ("" if u.addr == s.addr else f"  (PAL is {'+' if s.addr > u.addr else '-'}{hexs(abs(s.addr - u.addr))})"))
    else:
        lines.append("  USA        none: the name is PAL-only")
    p, units = splits_units(version, module)
    expl = [u for u in units if u[1] == s.sec and u[2] <= s.addr < u[3]]
    au = auto_unit(build, module, s.sec, s.addr)
    if expl:
        lines.append(f"  dtk unit   explicit {expl[0][0]}  ({expl[0][1]} {hexs(expl[0][2])}..{hexs(expl[0][3])} of {p.relative_to(ROOT) if p and p.is_relative_to(ROOT) else p})")
    elif au:
        lines.append(f"  dtk unit   {au}  (auto unit: the obj file with the greatest start at or before the address)")
    else:
        lines.append("  dtk unit   not found (no explicit split holds it and no obj/auto file: configure.py + ninja not run for this version?)")
    fr = fragments(frags, version, module, s.name, s.sec, s.addr)
    if fr:
        for src, tu, why in fr:
            lines.append(f"  fragment   src/{src}" + (f"  (tu {tu})" if tu else "") + "  -- " + "; ".join(why))
    else:
        lines.append("  fragment   none: no regional_fragments.json entry lists the name or holds the address")
    return lines


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("what")
    ap.add_argument("--module")
    ap.add_argument("--section")
    ap.add_argument("--version", default="GFZP01")
    ap.add_argument("--build", help="build/<version> directory (default build/<version> of the repository)")
    ap.add_argument("--addr", action="store_true")
    ap.add_argument("--name", action="store_true")
    ap.add_argument("--json", action="store_true", help="the rows as JSON instead of text")
    a = ap.parse_args()
    build = Path(a.build) if a.build else ROOT / "build" / a.version
    mods = modules(a.version)
    if a.module:
        if a.module not in mods:
            print(f"palsym: no module {a.module} (have: {', '.join(mods)})", file=sys.stderr)
            return 2
        mods = {a.module: mods[a.module]}
    usa_tables = {m: Table(ROOT / "config" / "GFZE01" / ("symbols.txt" if m == "dol" else m + "/symbols.txt")) for m in mods}
    tables = {m: Table(p) for m, p in mods.items()}
    frags = json.loads((ROOT / "config/GFZE01/regional_fragments.json").read_text())
    tok = a.what.strip()
    sec = None
    if a.section:
        sec = a.section if a.section.startswith(".") else "." + a.section
    is_name = a.name or (not a.addr and any(tok in t.by_name for t in tables.values()))
    if not is_name and not re.fullmatch(r"(0[xX])?[0-9A-Fa-f]{1,8}", tok):
        is_name = True
    out, found = [], 0
    if is_name:
        for m, t in tables.items():
            for s in t.by_name.get(tok, []):
                if sec and s.sec != sec:
                    continue
                found += 1
                out.append(describe(a.version, m, t, usa_tables[m], frags, build, s))
        if not found:
            out.append([f"{tok}: no such name in config/{a.version} (module {a.module or 'any'}); "
                        "a PAL-only name exists only in the PAL file, a USA name only in config/GFZE01"])
    else:
        addr = int(tok, 16)
        for m, t in tables.items():
            for sc in sorted(t.by_sec):
                if sec and sc != sec:
                    continue
                s = t.covering(sc, addr, exact=True) or resolve_in_unit(build, m, t, sc, addr)
                if s is not None:
                    found += 1
                    block = describe(a.version, m, t, usa_tables[m], frags, build, s)
                    if s.addr != addr:
                        block.insert(1, f"  address    {sc}:{hexs(addr)} is inside {s.name} (+{hexs(addr - s.addr)})")
                    out.append(block)
            decoys = [s for sc, syms in t.by_sec.items() if not sec or sc == sec for s in syms
                      if (mm := SUFFIX.match(s.name)) and int(mm[1], 16) == addr and s.addr != addr]
            for s in decoys:
                out.append([f"decoy      [{m}] {s.name} has the suffix 0x{addr:X} but lives at {s.sec}:{hexs(s.addr)} in PAL (the name is not the address)"])
        if not found:
            out.append([f"{hexs(addr)}: no PAL symbol starts at or covers it (module {a.module or 'any'}, section {sec or 'any'})"])
    if a.json:
        print(json.dumps([{"text": b} for b in out], indent=1))
    else:
        for b in out:
            print("\n".join(b))
    return 0 if found else 1


if __name__ == "__main__":
    sys.exit(main())
