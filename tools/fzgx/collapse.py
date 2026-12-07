"""Collapse a complete translation unit into one split range and one compiled unit.

Once every function of a TU is matched, the TU file is compiled as one object:
its literal pool, string pool and data then come out in the compiler's own
order, which is retail's order if the source is right. The per-function split
ranges are replaced by one unit covering the TU's .text plus the data sections
the object actually produces, sized from that object; the link's hash check is
the oracle. On failure everything is put back and the first divergent byte is
reported by function, exactly like a batch verify.

Data extents: the start of a section's chunk is the lowest address of a symbol
of that section referenced by the TU's functions and by no other TU's, aligned
down to the object's section alignment; the end is start + the object's
section size. Both must land on symbol boundaries. Shared globals defined by
the TU fall inside naturally; if the object is smaller or larger than the
retail chunk (an unmatched function's data, a string reused elsewhere), the
hash fails and the reported byte says where.

Flags: the per-function units of a TU may carry different `extra_cflags`. The collapsed unit has
one command line (the base unit's); every other flag set the units used is carried by block
pragmas with their reset (`flagcarry`: use_lmw_stmw, auto_inline, optimization_level + scheduling,
optimize_for_size, fp_contract, pool_data). The pragmas are written into the TU file first, each
unit is recompiled under its own flags to prove the object does not change, and everything the
plan wrote (the file, units.json, splits.txt) is put back if the link fails. A TU whose units
use different compilers (mixed-compiler) or flags no pragma carries (sdata, other options) is
refused with that reason.

`collapse(..., patch=OUT)` also writes what the collapse changed (units.json record by span, the TU's splits block, the TU file
when pragmas were written) as one patch against the pristine state (`patch_base`: a git revision or a directory laid out like
the repository, default HEAD), one line of context: the patches of several TUs of a module apply independently of each other
(tools/fzgx/tu_patch.py check). A refusal names what to fix: neighbour functions that read a symbol inside a range, the
exact rel_data_split.py command for a data import that overlaps one, and the function a restarted literal pool begins at.
"""

from __future__ import annotations

import json
import re
import shlex
import shutil
import struct
import subprocess
import time
from collections import defaultdict
from pathlib import Path
from typing import Dict, List, Optional, Tuple

from . import flagcarry, oracle, poolfix, tu_patch, tuboundary, tufile, tutrial
from .project import ROOT, STATE_DIR, Project, VERSIONS, unit_matches

MAX_BASES = 4  # candidate bases measured for a TU whose units differ by flags
SECTION_TYPE = {".text": "code", ".rodata": "rodata", ".data": "data", ".bss": "bss",
                ".sdata": "data", ".sbss": "bss", ".sdata2": "rodata", ".sbss2": "bss"}


def _module_of(tu_source: str) -> str:
    return tu_source.split("/")[1] if tu_source.startswith("rel/") else "main"


def _tu_entry(p: Project, module: str, tu_source: str) -> Optional[dict]:
    stem = Path(tu_source).stem
    for t in json.loads((p.module_config_dir(module) / "tus.json").read_text())["tus"]:
        if t["file"].rsplit(".", 1)[0] == stem:
            return t
    return None


def _object_sections(obj: Path) -> Dict[str, Tuple[int, int]]:
    """section name -> (size, alignment) for allocatable sections of the compiled object."""
    elf = poolfix.Elf(obj.read_bytes())
    out = {}
    for s in elf.sections:
        if s["flags"] & 2 and s["name"] in SECTION_TYPE:  # SHF_ALLOC
            out[s["name"]] = (s["size"], max(s["addralign"], 1))
    return out


def _exclusive_symbols(p: Project, module: str, funcs: List[str]) -> Dict[str, List]:
    """section -> symbols referenced by these functions and by no function outside the TU."""
    syms = p.symbols(module)
    idx = p.function_asm(module)
    inside = set(funcs)
    users: Dict[str, set] = defaultdict(set)
    for fn in idx.values():
        for r in fn.refs:
            if r in syms and syms[r].kind == "object":
                users[r].add(fn.symbol.name)
    out: Dict[str, List] = defaultdict(list)
    for name, u in users.items():
        if u and u <= inside:
            out[syms[name].section].append(syms[name])
    return out


def _pool_map(p: Project, module: str, funcs: List[str], obj: Path) -> Dict[str, str]:
    """private literal symbol -> retail pooled symbol, over every function of the TU object."""
    out: Dict[str, str] = {}
    symbols = p.symbols(module)
    for name in funcs:
        sym = p.symbols(module).get(name)
        target = p.target_object_for(sym) if sym else None
        if target is None:
            continue
        check = oracle._diff(p, module, name, '', 0, target=target, base=obj)
        if not check.ok or not (check.matched or check.matched_pool):
            continue
        for private, pooled, _desc in check._pool_pairs:
            base, offset = poolfix.binding_target(pooled)
            anchor = symbols.get(base)
            if anchor and anchor.scope == 'local':
                pooled = f'{anchor.name}_{anchor.addr:08X}' + (f'+0x{offset:X}' if offset else '')
            if private in out and out[private] != pooled:
                raise ValueError(f'{module}: inconsistent pool binding for {private}')
            out[private] = pooled
    return out


def _unit_infos(p: Project, module: str, old: List[dict]) -> List[dict]:
    """The units of a TU as flagcarry.plan reads them: normalised compiler, effective command line."""
    return [{"source": u["source"], "symbols": list(u["symbols"]), "unit": u,
             "mw": u.get("mw_version") or flagcarry.default_mw(module),
             "flags": flagcarry.effective_flags(p, module, u.get("extra_cflags") or [])} for u in old]


def _pragma_check(p: Project, module: str, tu_source: str, infos: List[dict], old_tf: tufile.TuFile, new_tf: tufile.TuFile) -> Tuple[int, List[str]]:
    """Compile the generated text of every unit whose text the pragmas changed, before and after, under the unit's own flags
    (what the per-function link builds): (units compared, units whose object differs or does not compile)."""
    work = p.build_dir / "gen" / "collapse_check" / Path(tu_source).stem
    bad: List[str] = []
    n = 0
    for u in infos:
        texts = [tufile.units_gen_text(tf, u["symbols"]) for tf in (old_tf, new_tf)]
        if texts[0] == texts[1]:
            continue
        n += 1
        objs = []
        for tag, text in zip("ab", texts):
            d = work / tag
            d.mkdir(parents=True, exist_ok=True)
            src = d / (Path(u["source"]).stem + ".c")
            src.write_text(text)
            obj = d / (src.stem + ".o")
            obj.unlink(missing_ok=True)
            cp = oracle.compile_source(p, module, src, obj, mw_version=u["unit"].get("mw_version"),
                                       extra_cflags=" ".join(shlex.quote(x) for x in u["unit"].get("extra_cflags") or []))
            objs.append(obj.read_bytes() if cp.returncode == 0 and obj.exists() else None)
        if objs[0] is None or objs[0] != objs[1]:
            bad.append(u["symbols"][0])
    return n, bad


def _equiv_fn(p: Project, module: str, tu_source: str, infos: List[dict], tf: tufile.TuFile, extra: Tuple[str, ...] = ()):
    """equiv(i, b): unit i compiles to the same object under unit b's compiler and flags (and `extra`, the flags the collapsed unit adds
    to every base) as under its own (generated text, both compiled). Such a unit joins b's TU with no pragma whatever its own flags say."""
    work = p.build_dir / "gen" / "collapse_check" / Path(tu_source).stem / ("equiv" + ("_x" if extra else ""))
    cache: Dict[Tuple[int, int, bool], Optional[bytes]] = {}

    def compiled(i: int, g: int, with_extra: bool) -> Optional[bytes]:
        if (i, g, with_extra) not in cache:
            d = work / f"{i}_{g}{'x' if with_extra else ''}"
            d.mkdir(parents=True, exist_ok=True)
            src = d / (Path(infos[i]["source"]).stem + ".c")
            src.write_text(tufile.units_gen_text(tf, infos[i]["symbols"]))
            obj = d / (src.stem + ".o")
            obj.unlink(missing_ok=True)
            under = list(infos[g]["unit"].get("extra_cflags") or []) + (list(extra) if with_extra else [])
            cp = oracle.compile_source(p, module, src, obj, mw_version=infos[g]["unit"].get("mw_version"),
                                       extra_cflags=" ".join(shlex.quote(x) for x in under))
            cache[(i, g, with_extra)] = obj.read_bytes() if cp.returncode == 0 and obj.exists() else None
        return cache[(i, g, with_extra)]

    def equiv(i: int, b: int) -> bool:
        own = compiled(i, i, False)
        return own is not None and own == compiled(i, b, bool(extra))

    def unchanged_by_extra(i: int) -> bool:
        """Unit i compiles to the same object with `extra` added to its own flags."""
        own = compiled(i, i, False)
        return own is not None and own == compiled(i, i, True)
    equiv.unchanged_by_extra = unchanged_by_extra
    return equiv


NOAUTO = ("-inline", "on,noauto")  # the collapsed unit's own inline setting when the whole TU lets MWCC inline what the retail units call


def plan(p: Project, tu_source: str, base: str = "auto", keep_tu: bool = False, measure_equiv: bool = True) -> Dict[str, object]:
    """Compute the collapsed unit's ranges without touching anything: `_plan` with the units' own command lines, then, when the whole
    TU's .text is larger than retail's range, once more with `-inline on,noauto` appended to the base (the TU is one compile, so
    `-inline auto` inlines same-TU callees that each retail unit calls; every unit must still compile to the same object under it)."""
    first = _plan(p, tu_source, base, keep_tu, measure_equiv, ())
    if not first.get("ok") or not any("TU range" in n for n in first["notes"]) or not measure_equiv:
        return first
    second = _plan(p, tu_source, base, keep_tu, measure_equiv, NOAUTO)
    if second.get("ok") and not any("TU range" in n for n in second["notes"]):
        return second
    return first


def _plan(p: Project, tu_source: str, base: str, keep_tu: bool, measure_equiv: bool, extra: Tuple[str, ...]) -> Dict[str, object]:
    """Compute the collapsed unit's ranges without touching anything.

    `base` chooses the command line of the collapsed unit when the TU's units differ (flagcarry.plan: "auto", "first", "majority");
    `keep_tu` keeps the `tu` key and the generated-unit source on the collapsed record (see collapse); `measure_equiv` lets a unit
    whose object does not change under the base's flags join without a pragma (False: every flag difference is written as a pragma)."""
    module = _module_of(tu_source)
    t = _tu_entry(p, module, tu_source)
    if t is None:
        return {"ok": False, "error": "TU not in tus.json"}
    funcs = t["functions"]
    old = [u for u in p.load_units() if u.get("tu") == tu_source]
    ledger_status = {s: u["status"] for u in old for s in u["symbols"]}
    missing = [f for f in funcs if ledger_status.get(f) != "matching"]
    if missing:
        return {"ok": False, "error": f"{len(missing)} functions not matched", "missing": missing[:12]}
    infos = _unit_infos(p, module, old)
    path = tufile.tu_path(p, tu_source)
    text = path.read_text()
    old_tf = tufile.parse(text)
    equiv = _equiv_fn(p, module, tu_source, infos, old_tf, extra) if measure_equiv else None
    if extra and equiv is not None:
        # the extra flags are the TU's own setting: a unit they do not change (measured) already has them, so only its other flags
        # (use_lmw_stmw ...) are carried by pragmas, not a `#pragma auto_inline on` that would undo the TU's setting around it
        for i, info in enumerate(infos):
            if equiv.unchanged_by_extra(i):
                info["flags"] = (info["flags"] + " " + " ".join(shlex.quote(x) for x in extra)).strip()
    fp = flagcarry.plan(old_tf, infos, base, equiv, " ".join(extra))
    if not fp["ok"]:
        return {"ok": False, "kind": fp["kind"], "error": f"{fp['kind']}: {fp['error']}"}
    # A TU that mixes flag sets can be carried from several bases; the whole-TU .text of the right one is retail's size
    # (a base with `-inline auto` lets same-TU callers inline callees the retail units call). Measure the candidates in order.
    text_lo, text_hi = t["text"]
    tried: List[str] = []
    chosen = None
    measured = 0
    for cand in (fp.get("candidates") or [fp])[:MAX_BASES]:
        base_unit = infos[cand["base"]]["unit"]
        if extra and not flagcarry.state(" ".join(base_unit.get("extra_cflags") or []))["inline"].endswith("noauto"):
            base_unit = dict(base_unit, extra_cflags=list(base_unit.get("extra_cflags") or []) + list(extra))
        new_text = flagcarry.apply(text, old_tf, cand["edits"]) if cand["edits"] else text
        new_tf = tufile.parse(new_text)
        flags_info = {"kind": fp["kind"], "base": base_unit["source"], "base_cflags": list(base_unit.get("extra_cflags") or []),
                      "runs": cand.get("carried", 0), "written": len(cand["edits"]),
                      "units": [i["symbols"][0] for k, i in enumerate(infos) if k not in cand["covered"] and i["flags"] != infos[cand["base"]]["flags"]],
                      "carried_by_file": [infos[k]["symbols"][0] for k in cand["covered_by_file"]],
                      "no_effect": [infos[k]["symbols"][0] for k in cand["covered"] if k not in cand["covered_by_file"]]}
        if cand["edits"]:
            checked, bad = _pragma_check(p, module, tu_source, infos, old_tf, new_tf)
            flags_info["units_checked"] = checked
            if bad:
                tried.append(f"{base_unit['source']}: the pragmas change the object of {bad[:4]}")
                continue
        unit_source = f"{Path(tu_source).with_suffix('')}/{funcs[0]}.c" if keep_tu else tu_source
        obj, msg = tutrial.compile_tu(p, tu_source, base_unit=base_unit,
                                      text=tufile.units_gen_text(new_tf, list(funcs)) if keep_tu else new_text)
        if obj is None:
            tried.append(f"{base_unit['source']}: whole-TU compile failed: {msg[-300:]}")
            continue
        kept = obj.with_name(f"{obj.stem}.base{measured}.o")  # the next candidate compiles over the same path
        shutil.copy(obj, kept)
        obj = kept
        measured += 1
        size = _object_sections(obj).get(".text", (0, 4))[0]
        if chosen is None or (size == text_hi - text_lo and chosen[0] != text_hi - text_lo):
            chosen = (size, cand, base_unit, new_text, new_tf, flags_info, unit_source, obj)
        if size == text_hi - text_lo:
            break
        tried.append(f"{base_unit['source']}: .text {size:#x} B, TU range {text_hi - text_lo:#x} B")
    if chosen is None:
        return {"ok": False, "kind": "pragma-changes-unit" if any("change the object" in x for x in tried) else None,
                "error": "no base compiles: " + "; ".join(tried)[-600:], "flags": {"kind": fp["kind"]}}
    _size, cand, base_unit, new_text, new_tf, flags_info, unit_source, obj = chosen
    flags_info["bases_measured"] = measured
    fp = dict(fp, edits=cand["edits"])
    # the TU's private literals that retail pooled elsewhere (the 2^52 int-to-double constant,
    # shared floats): the same retarget the per-function units get (units.json `pool`, applied
    # by the mwcc_pool rule), so the private .rodata disappears and needs no placement
    try:
        pool = _pool_map(p, module, funcs, obj)
    except ValueError as error:
        return {'ok': False, 'error': str(error)}
    # The units this one replaces already retarget the TU's section bases (`...rodata.0`, `...bss.0`) onto the retail objects that
    # data-import units own: the whole-TU object has the same anonymous bases, and the per-function oracle that fed `_pool_map` cannot
    # bind them when the TU defines the run itself. They are taken when the object has them and the retargeted object is clean.
    seen: Dict[str, set] = defaultdict(set)
    for u in old:
        for k, v in (u.get("pool") or {}).items():
            if k.startswith("...") and k not in pool:
                seen[k].add(v)
    anchors = {k: next(iter(v)) for k, v in seen.items() if len(v) == 1}  # two units naming different bases: no seed
    seed_notes: List[str] = []
    if anchors:
        elf = poolfix.Elf(obj.read_bytes())
        where = {s["name"]: elf.sections[s["shndx"]] for s in elf.symbols() if 0 < s["shndx"] < len(elf.sections)}
        for k, v in anchors.items():
            if k not in where:
                continue
            base, off = poolfix.binding_target(v)
            target = p.symbols(module).get(base)
            bad = _section_disagrees(p, module, elf, where[k], target.addr + off) if target and target.section == where[k]["name"] else "section"
            if bad is None:
                pool[k] = v
            else:
                # the TU compile lays the section out differently from the retail objects the base would bind to (per-function scaffolding
                # copies of one object, a string the original shares): offsets from the base would land on other objects
                seed_notes.append(f"{k}: the object's {where[k]['name']} ({where[k]['size']:#x} B) differs from retail's at {v}: {bad}")
    if pool:
        fixed = obj.with_name(obj.stem + ".pool.o")
        shutil.copy(obj, fixed)
        applied = poolfix.apply(fixed, pool)
        if applied["skipped"] or not applied["rodata_emptied"]:
            # the mwcc_pool rule of the link fails on exactly this (poolfix exits 1): refuse here, with the symbols
            return {"ok": False, "error": f"pool: poolfix leaves private data (skipped {applied['skipped'][:4]}, "
                                          f"rodata_emptied {applied['rodata_emptied']})",
                    "notes": notes_for_pool(fixed) + tuboundary.private_data(p, module, poolfix.Elf(fixed.read_bytes()), funcs), "object": p.rel(fixed)}
        obj = fixed
    secs = _object_sections(obj)
    syms = p.symbols(module)
    by_addr = sorted((s.addr, s.end, s.name) for s in syms.values() if s.kind == "object")
    excl = _exclusive_symbols(p, module, funcs)
    ranges: List[Tuple[str, int, int, int]] = []
    notes: List[str] = list(seed_notes)
    text_lo, text_hi = t["text"]
    tsize = secs.get(".text", (0, 4))[0]
    if tsize != text_hi - text_lo:
        notes.append(f".text: object {tsize:#x} B, TU range {text_hi - text_lo:#x} B")
    ranges.append((".text", text_lo, text_hi, 4))
    for sec, (size, align) in secs.items():
        if sec == ".text" or size == 0:
            continue
        cands = [s for s in excl.get(sec, [])]
        if not cands:
            notes.append(f"{sec}: object has {size:#x} B but no symbol of that section is exclusive to the TU")
            return {"ok": False, "error": "cannot place " + sec, "notes": notes, "object": p.rel(obj)}
        start = min(s.addr for s in cands)
        start -= start % align
        end = start + size
        # both ends must be symbol boundaries of the retail section
        starts = {a for a, _, n in by_addr if syms[n].section == sec}
        ends = {e for _, e, n in by_addr if syms[n].section == sec}
        if start not in starts:
            notes.append(f"{sec}: start {start:#x} is not a symbol boundary")
        if end not in ends and end not in starts:
            notes.append(f"{sec}: end {end:#x} is not a symbol boundary (last exclusive symbol ends {max(s.end for s in cands):#x})")
        outside = [s.name for s in cands if not (start <= s.addr < end)]
        if outside:
            notes.append(f"{sec}: exclusive symbols outside the placed range: {outside[:6]}")
        ranges.append((sec, start, end, align))
    taken = _other_blocks(p, module, [u["source"] for u in old])
    clash = [f"{sec} {lo:#x}..{hi:#x} overlaps {src} {sec} {a:#x}..{b:#x}" for sec, lo, hi, _al in ranges if sec != ".text"
             for src, sec2, a, b in taken if sec2 == sec and a < hi and lo < b]
    if clash:
        hints = [tuboundary.split_hint(p, module, src, sec, lo, hi) for sec, lo, hi, _al in ranges if sec != ".text"
                 for src, sec2, a, b in taken if sec2 == sec and a < hi and lo < b and (a < lo or hi < b)]
        foreign = [x for sec, lo, hi, _al in ranges if sec != ".text" for x in tuboundary.foreign_users(p, module, funcs, sec, lo, hi)]
        return {"ok": False, "error": "range overlaps a unit that is not part of the TU (a data import: hoist the TU first, "
                                      "tools/consolidate/rel_hoist.py names the cuts): " + "; ".join(clash[:3]),
                "notes": notes + hints[:3] + foreign[:3], "object": p.rel(obj)}
    return {"ok": True, "tu": tu_source, "module": module, "functions": funcs, "ranges": ranges,
            "notes": notes, "object": p.rel(obj), "pool": pool, "flags": flags_info, "text": new_text if fp["edits"] else None,
            "base_unit": base_unit, "unit_source": unit_source, "old_sources": [u["source"] for u in old], "source_text": text}


def _section_disagrees(p: Project, module: str, elf: "poolfix.Elf", sec: dict, addr: int) -> Optional[str]:
    """None when the object's section holds the bytes retail has at `addr` (a word that is zero in the object is a relocation to
    be filled by the link and is not compared); else where they first differ. `.bss` has no bytes and the DOL no section split: not checked."""
    name = sec["name"]
    if name in (".bss", ".sbss", ".sbss2") or module == "main":
        return None
    raw = p._raw_section(module, name)
    start = addr - p._section_base(module, name)
    ours = bytes(elf.data[sec["offset"]:sec["offset"] + sec["size"]])
    if raw is None or start < 0 or start + len(ours) > len(raw):
        return "the retail section does not hold that range"
    theirs = raw[start:start + len(ours)]
    for i in range(0, len(ours), 4):
        a, b = ours[i:i + 4], theirs[i:i + 4]
        if a != b and a != b"\0" * len(a):
            return f"+{i:#x}: {a.hex()} against {b.hex()}"
    return None


def notes_for_pool(obj: Path) -> List[str]:
    """What the object still holds in its private data sections after the pool retarget (sections and their symbols)."""
    elf = poolfix.Elf(obj.read_bytes())
    out = []
    for sec in elf.sections:
        if sec["name"] in (".rodata", ".data", ".bss", ".sdata", ".sbss", ".sdata2") and sec["size"]:
            names = [s["name"] for s in elf.symbols() if s["shndx"] == sec["index"] and s["name"]]
            out.append(f"{sec['name']} {sec['size']:#x} B: {names[:6]}")
    return out


def _other_blocks(p: Project, module: str, own_sources: List[str]) -> List[Tuple[str, str, int, int]]:
    """(source, section, start, end) of every splits.txt block of the module whose unit is not one of `own_sources`."""
    out: List[Tuple[str, str, int, int]] = []
    cur = None
    for ln in (p.module_config_dir(module) / "splits.txt").read_text().split("\n"):
        if ln.endswith(":") and not ln.startswith(("\t", " ")):
            cur = ln[:-1]
            continue
        m = re.match(r"\s+(\.\w+)\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)", ln)
        if m and cur and cur not in own_sources:
            out.append((cur, m.group(1), int(m.group(2), 16), int(m.group(3), 16)))
    return out


def _splits_without(text: str, units: List[str], replacement: Optional[str] = None) -> str:
    """splits.txt without the blocks of `units`; `replacement` (a whole block) takes the place of the first of them,
    or is appended when none was there."""
    out, skip, placed = [], False, False
    for ln in text.split("\n"):
        if ln.endswith(":") and not ln.startswith(("\t", " ")):
            skip = ln[:-1] in units
            if skip and replacement is not None and not placed:
                out += replacement.rstrip("\n").split("\n") + [""]
                placed = True
        if not skip:
            out.append(ln)
    if replacement is not None and not placed:
        out += ["", *replacement.rstrip("\n").split("\n")]
    return re.sub(r"\n{3,}", "\n\n", "\n".join(out))


def collapsed_record(p: Project, pl: Dict[str, object], old: List[dict], keep_tu: bool) -> dict:
    """The units.json record of the collapsed unit (before save_units normalises `matching_for`)."""
    base_unit = pl["base_unit"]
    mw = base_unit.get("mw_version") or next((u.get("mw_version") for u in old if u.get("mw_version")), None)
    # Flags are ordered option/value pairs, never a set of independent tokens: the base unit's own list.
    rec = {"module": pl["module"], "source": pl["unit_source"], "symbols": list(pl["functions"]),
           "status": "matching", "mw_version": mw, "extra_cflags": list(base_unit.get("extra_cflags") or []), "collapsed": True}
    if keep_tu:
        rec["tu"] = pl["tu"]
    if pl.get("pool"):
        rec["pool"] = dict(pl["pool"])  # ninja retargets the literals after compiling
    # the TU unit matches where every unit it replaces matched (save_units normalizes)
    rec["matching_for"] = [v for v in VERSIONS if all(unit_matches(u, v) for u in old)] or [p.version]
    return rec


def splits_block(pl: Dict[str, object]) -> str:
    return f"{pl['unit_source']}:\n" + "".join(f"\t{sec:<11} start:0x{lo:08X} end:0x{hi:08X} align:{align}\n" for sec, lo, hi, align in pl["ranges"])


def make_patch(p: Project, pl: Dict[str, object], old: List[dict], keep_tu: bool = True, base: str = "HEAD", context=(1, 0)) -> str:
    """The collapse of `pl` (a successful plan; `old` = the TU's units it replaces) as one patch against the pristine state `base` (a git revision or a directory laid out
    like the repository): the TU's units.json records replaced BY SPAN (the file is not re-sorted, every other record keeps its
    text), the TU's splits.txt blocks replaced by the unit's, the TU file (pragmas written, or edits made in this copy)."""
    from .project import dump_units
    module, tu_source = pl["module"], pl["tu"]
    read = tu_patch.reader(base)
    rec = collapsed_record(p, pl, old, keep_tu)
    if set(rec["matching_for"]) >= set(VERSIONS):
        del rec["matching_for"]
    cfg = f"config/{p.version}/{module}/splits.txt"
    units_rel = "config/GFZE01/units.json"
    units_old, splits_old = read(units_rel), read(cfg)
    units_new = tu_patch.units_splice(units_old, lambda r: r.get("tu") == tu_source, rec, dump_units)
    splits_new = _splits_without(splits_old, pl["old_sources"], splits_block(pl)).rstrip("\n") + splits_old[len(splits_old.rstrip("\n")):]  # the file's own ending
    src_rel = f"src/{tu_source}"
    out = [tu_patch.unified(units_rel, units_old, units_new, context), tu_patch.unified(cfg, splits_old, splits_new, context)]
    new_src = pl["text"] if pl["text"] is not None else pl["source_text"]
    out.append(tu_patch.unified(src_rel, read(src_rel), new_src, context))
    return "# apply with: git apply --unidiff-zero THIS.patch (no trailing context: a neighbour another patch changed does not matter)\n" + "".join(out)


def collapse(p: Project, tu_source: str, keep_on_failure: bool = False, base: str = "auto", keep_tu: bool = False,
             measure_equiv: bool = True, patch: Optional[str] = None, patch_base: str = "HEAD") -> Dict[str, object]:
    """Replace the TU's per-function units by one unit and verify the link. Reverts on failure.

    The collapsed record is compiled from `src/<tu>` itself. With `keep_tu` it keeps the `tu` key and a generated-unit source
    (`rel/<module>/<tu>/<first function>.c`, the shape of the consolidated units), so `fzgx tu-check`, tutrial and tumatch still
    see the TU after the collapse; `base` selects the command line when the units differ (see flagcarry.plan)."""
    pl = plan(p, tu_source, base=base, keep_tu=keep_tu, measure_equiv=measure_equiv)
    if not pl["ok"]:
        return pl
    module = pl["module"]
    cfg = p.module_config_dir(module)
    spath, upath = cfg / "splits.txt", p.units_path
    tpath = tufile.tu_path(p, tu_source)
    backup = STATE_DIR / "collapse" / f"{Path(tu_source).stem}.{int(time.time())}"
    backup.mkdir(parents=True, exist_ok=True)
    shutil.copy(spath, backup / "splits.txt")
    shutil.copy(upath, backup / "units.json")
    shutil.copy(tpath, backup / "tu.c")
    with oracle.build_lock():
        units = p.load_units()
        old = [u for u in units if u.get("tu") == tu_source]
        old_sources = [u["source"] for u in old]
        if old_sources != pl["old_sources"]:
            return {"ok": False, "error": "the TU's units changed since the plan"}
        patch_text = make_patch(p, pl, old, keep_tu, patch_base) if patch else None
        if pl["text"] is not None:
            lock = tufile._lock(tpath)  # the TU file is also edited by submit's splice
            try:
                if tpath.read_text() != pl["source_text"]:
                    return {"ok": False, "error": "the TU file changed since the plan"}
                tufile._write_atomic(tpath, pl["text"])
            finally:
                lock.close()
        block = splits_block(pl)
        spath.write_text(_splits_without(spath.read_text(), old_sources, block).rstrip("\n") + "\n")
        units = [u for u in units if u.get("tu") != tu_source]
        rec = collapsed_record(p, pl, old, keep_tu)
        units.append(rec)
        p.save_units(units)
        for src in old_sources:  # the generated per-function units are gone
            tufile.gen_path(p, src).unlink(missing_ok=True)
        cp = oracle.configure(p)
        ok = cp.returncode == 0 and oracle.relink(p).returncode == 0
        if not ok and not keep_on_failure:
            shutil.copy(backup / "splits.txt", spath)
            shutil.copy(backup / "units.json", upath)
            shutil.copy(backup / "tu.c", tpath)
            tufile.regenerate(p)
            oracle.configure(p)
            oracle.relink(p)
    if ok and patch_text is not None:
        Path(patch).write_text(patch_text)
    return {"ok": ok, "tu": tu_source, "ranges": pl["ranges"], "notes": pl["notes"], "backup": p.rel(backup), "flags": pl["flags"],
            "patch": patch if ok and patch_text is not None else None,
            "error": None if ok else "link/hash failed; splits, units and the TU file restored"}
