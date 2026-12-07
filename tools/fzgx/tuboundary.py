"""Where does a TU's data range really end? Diagnostics for hoist/collapse refusals, measured on retail and on the whole-TU object.

A TU is hoisted or collapsed as one compile unit that owns a retail range of `.rodata/.data/.bss`. It fails for a few recurring
reasons that the byte comparison alone reports as "object differs from retail at 0x...":

  * the literal pool RESTARTS: retail built two TUs where the map says one, so a constant (20.0f, 0.5f) that the second one
    pools again is deduplicated by the whole-TU compile (`rodata_restart`: first differing word, the earlier copy it repeats,
    the function that begins the second pool);
  * a neighbour's function reads a symbol inside the range (`foreign_users`: the TU map puts the boundary too early or late);
  * a data-import unit straddles the range (`split_hint`: the exact rel_data_split.py command, or why none exists).

Every function returns plain text lines (empty = nothing to report); nothing here writes a file.
"""
from __future__ import annotations

import json
import struct
from collections import defaultdict
from typing import Dict, List, Sequence, Tuple

R_ADDR = {1, 4, 5, 6, 109}  # PPC relocations that put a symbol address in a word or halfword (ADDR32, ADDR16_LO/HI/HA, EMB_SDA21)


def tu_of_function(p, module: str) -> Dict[str, str]:
    """function -> tus.json file name of the module."""
    out: Dict[str, str] = {}
    path = p.module_config_dir(module) / "tus.json"
    if path.exists():
        for t in json.loads(path.read_text())["tus"]:
            for f in t["functions"]:
                out[f] = t["file"]
    return out


def foreign_users(p, module: str, funcs: Sequence[str], section: str, lo: int, hi: int, limit: int = 6) -> List[str]:
    """Retail symbols of `section` inside [lo, hi) that functions OUTSIDE the TU read: those objects belong to a neighbour, so the
    range (or the TU map) is wrong at that end."""
    inside = set(funcs)
    syms = p.symbols(module)
    where = tu_of_function(p, module)
    users: Dict[str, set] = defaultdict(set)
    for fn in p.function_asm(module).values():
        for r in fn.refs:
            s = syms.get(r)
            if s is not None and s.kind == "object" and s.section == section and lo <= s.addr < hi:
                users[r].add(fn.symbol.name)
    out = []
    for name in sorted(users, key=lambda n: syms[n].addr):
        outside = sorted(users[name] - inside, key=lambda f: p.symbols(module)[f].addr if f in syms else 0)
        if outside:
            tus = sorted({where.get(f, "?") for f in outside})
            out.append(f"{section} {name} ({syms[name].addr:#x}) is read by {', '.join(outside[:3])}{'...' if len(outside) > 3 else ''} "
                       f"of {', '.join(tus)}, outside this TU: the TU map and the range disagree about who owns it")
    return out[:limit]


def _reads(elf, section: str) -> List[Tuple[int, int, str]]:
    """[(text offset, offset into `section`, function name)] of the relocations of `.text` that point into `section`."""
    text, sec = elf.section(".text"), elf.section(section)
    rela = elf.section(".rela.text")
    if not text or not sec or not rela:
        return []
    syms = elf.symbols()
    funcs = sorted((s["value"], s["size"], s["name"]) for s in syms if s["shndx"] == text["index"] and s["info"] & 15 == 2)
    out = []
    for i in range(rela["size"] // 12):
        off, info, add = struct.unpack_from(">IIi", elf.data, rela["offset"] + 12 * i)
        if (info & 0xFF) not in R_ADDR:
            continue
        s = syms[info >> 8]
        if s["shndx"] != sec["index"]:
            continue
        fn = next((n for a, z, n in funcs if a <= off < a + z), None)
        if fn:
            out.append((off, s["value"] + add, fn))
    return sorted(out)


def rodata_restart(p, module: str, elf, funcs: Sequence[str], section: str, start: int, symbols=None) -> List[str]:
    """Compare the object's `section` with retail from `start` and explain the first differing word: which retail object it is, the
    earlier copy it repeats (a restarted literal pool), the function that begins the second pool. [] when the bytes agree."""
    sec = elf.section(section)
    raw = p._raw_section(module, section)
    if not sec or raw is None or not sec["size"]:
        return []
    base = p._section_base(module, section)
    have = bytes(elf.data[sec["offset"]:sec["offset"] + sec["size"]])
    reloc = set()  # words of the section that a relocation fills in: not compared
    rela = elf.section(".rela" + section)
    if rela:
        for i in range(rela["size"] // 12):
            reloc.add(struct.unpack_from(">I", elf.data, rela["offset"] + 12 * i)[0] & ~3)
    want = raw[start - base:start - base + len(have)]
    if len(want) < len(have):
        return [f"{section}: the object is {len(have):#x} B, retail has only {len(want):#x} B after {start:#x}"]
    first = next((i for i in range(0, len(have) - len(have) % 4, 4) if i not in reloc and have[i:i + 4] != want[i:i + 4]), None)
    if first is None:
        return []
    syms = symbols or p.symbols(module)
    addr = start + first
    here = next((s for s in syms.values() if s.section == section and s.addr <= addr < s.addr + max(s.size, 1)), None)
    out = [f"{section} +{first:#x} ({addr:#x}{', inside ' + here.name + '+' + hex(addr - here.addr) if here else ''}): retail {want[first:first + 4].hex()}, "
           f"object {have[first:first + 4].hex()}"]
    word = want[first:first + 4]
    earlier = [i for i in range(0, first, 4) if want[i:i + 4] == word and have[i:i + 4] == word and i not in reloc]
    if not earlier:
        return out + ["the retail word is not a repeat of an earlier literal: the objects differ here (type/size of an object, a string, "
                      "a table the source defines differently), not a pool restart"]
    o1 = earlier[-1]
    reads = [(off, o, fn) for off, o, fn in _reads(elf, section) if fn in set(funcs)]
    out.append(f"retail repeats the word {word.hex()} first seen at +{o1:#x}: a literal that a second pool of retail pools again")
    if here is not None:
        # who reads the retail object this word falls in (function order): the second pool belongs to the first of them after the first copy's readers
        mine = sorted((fn.symbol.addr, fn.symbol.name) for fn in p.function_asm(module).values() if fn.symbol.name in set(funcs) and here.name in fn.refs)
        if mine:
            out.append(f"{here.name} is read by {', '.join(n for _, n in mine[:6])}{'...' if len(mine) > 6 else ''} of this TU: the second pool starts at or "
                       f"before {mine[0][1]} (the first of them in address order); cut the TU there in {module}/tus.json if retail built two TUs")
    if not reads:
        return out
    order = []
    for off, o, fn in reads:
        if fn not in order:
            order.append(fn)
    by_fn: Dict[str, List[int]] = defaultdict(list)
    for _, o, fn in reads:
        by_fn[fn].append(o)
    after = next((fn for fn in order if any(o >= first for o in by_fn[fn])), None)
    rereads = [fn for fn in order if o1 in by_fn[fn]]
    if rereads:
        out.append(f"the whole-TU compile pools {word.hex()} once (read at +{o1:#x} by {', '.join(rereads[:4])}); retail built a second pool here")
    if after:
        out.append(f"the second pool starts at {after} (the first function that reads at or past +{first:#x}; an earlier function that reads only "
                   f"repeated literals could begin it): cut the TU there in {module}/tus.json (retail is two TUs), then collapse/hoist both halves")
    return out


def split_hint(p, module: str, unit: str, section: str, lo: int, hi: int) -> str:
    """How to cut data-import unit `unit` so that [lo, hi) of `section` is its own unit, as a command (or the reason none exists)."""
    syms = p.symbols(module)
    ends = {n: s for n, s in syms.items() if s.section == section}
    cuts, why = [], []
    for addr in (lo, hi):
        hit = next((n for n, s in ends.items() if s.addr == addr), None)
        if hit:
            cuts.append(hit)
            continue
        wrap = next((s for s in ends.values() if s.addr < addr < s.end), None)
        why.append(f"no symbol starts at {addr:#x}" + (f" ({wrap.name} {wrap.addr:#x}..{wrap.end:#x} spans it: add the missing symbol lines "
                                                       f"to {module}/symbols.txt first, or the range does not end on an object)" if wrap else ""))
    if why:
        return "; ".join(why)
    return f"python3 tools/consolidate/rel_data_split.py {unit} {' '.join(cuts)} --apply   (then re-run: the middle unit is dropped)"


def explain_range_failure(p, module: str, funcs: Sequence[str], section: str, lo: int, hi: int) -> List[str]:
    """What is wrong with the range [lo, hi) of `section` as the TU's own, from retail alone (users outside the TU)."""
    return foreign_users(p, module, funcs, section, lo, hi)


def private_data(p, module: str, elf, funcs: Sequence[str], limit: int = 6) -> List[str]:
    """What the object still holds in private data after the pool retarget, with its readers and the retail symbols that hold the
    same bytes: a literal that retail pools elsewhere has a retail twin (bind it), one with none is a literal the retail TU
    pooled under a symbol other TUs own, or a string the retail TU does not have (a typo in the source)."""
    out = []
    names = set(funcs)
    for secname in (".rodata", ".data"):
        sec = elf.section(secname)
        if not sec or not sec["size"]:
            continue
        reads = [r for r in _reads(elf, secname) if r[2] in names]
        raw = p._raw_section(module, secname)
        base = p._section_base(module, secname) if raw is not None else 0
        retail = [s for s in p.symbols(module).values() if s.section == secname and s.size] if raw is not None else []
        for s in sorted((s for s in elf.symbols() if s["shndx"] == sec["index"] and s["name"] and s["size"]), key=lambda s: s["value"])[:limit]:
            data = bytes(elf.data[sec["offset"] + s["value"]:sec["offset"] + s["value"] + s["size"]])
            who = sorted({fn for _, o, fn in reads if s["value"] <= o < s["value"] + s["size"]})
            twins = [x.name for x in retail if x.size == len(data) and raw[x.addr - base:x.addr - base + x.size] == data][:3] if raw is not None else []
            out.append(f"{secname} {s['name']} ({len(data):#x} B {data[:8].hex()}) read by {', '.join(who[:3]) or '?'}; retail symbols with the same bytes: "
                       f"{', '.join(twins) or 'none'}")
    return out


def leading_foreign(p, module: str, funcs: Sequence[str], ranges: Sequence[Tuple[str, int, int]]) -> List[str]:
    """The TU's functions, in address order, that read a data symbol OUTSIDE the ranges the TU owns and that another TU reads too: when they
    lead (or trail) the TU, the retail boundary is probably after (before) them, so the TU map starts (ends) too early (late)."""
    syms = p.symbols(module)
    idx = p.function_asm(module)
    inside = set(funcs)
    where = tu_of_function(p, module)
    readers: Dict[str, set] = defaultdict(set)
    for fn in idx.values():
        for r in fn.refs:
            if r in syms and syms[r].kind == "object":
                readers[r].add(fn.symbol.name)

    def owned(s) -> bool:
        """In a range of the TU, or far from every range edge / read by many TUs (a global, not a boundary neighbour)."""
        if any(sec == s.section and lo <= s.addr < hi for sec, lo, hi in ranges):
            return True
        near = any(sec == s.section and (lo - 0x800 <= s.addr < lo or hi <= s.addr < hi + 0x800) for sec, lo, hi in ranges)
        return not near or len({where.get(g, "?") for g in readers[s.name] - inside}) > 2
    order = sorted((f for f in funcs if f in idx), key=lambda f: idx[f].symbol.addr)
    flag = {}
    for f in order:
        for r in idx[f].refs:
            s = syms.get(r)
            if s is not None and s.kind == "object" and s.section in (".rodata", ".data", ".bss") and not owned(s) and readers[r] - inside:
                flag[f] = (r, sorted(readers[r] - inside, key=lambda g: idx[g].symbol.addr if g in idx else 0))
                break
    out = []
    for name, seq in (("first", order), ("last", order[::-1])):
        run = []
        for f in seq:
            if f not in flag:
                break
            run.append(f)
        if run:
            sym, others = flag[run[-1]]
            tus = sorted({where.get(g, "?") for g in others})
            edge = seq[len(run)] if len(run) < len(seq) else None
            out.append(f"the {name} {len(run)} function(s) of the TU ({run[0]}..{run[-1]}) read {sym}, outside the TU's ranges, which {', '.join(others[:3])} of "
                       f"{', '.join(tus)} read too: the retail boundary is probably {'after' if name == 'first' else 'before'} them"
                       + (f", the TU would {'start' if name == 'first' else 'end'} at or after {edge}" if edge else "") + " (tus.json)")
    return out
