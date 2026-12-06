#!/usr/bin/env python3
"""Give a block-format REL TU file ONE unit that owns its code and its data (the "hoist" step of the TU collapse).

  rel_hoist.py rel/MODULE/TU.c [--symbols] [--apply]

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
  3. .rodata/.data/.bss: start = lowest retail symbol of the section that only this TU's functions reference, end = start +
     the object's section size rounded up to a retail symbol boundary; .rodata/.data bytes must equal retail's outside
     relocated words;
  4. every other unit that overlaps a new range must be a data-import unit: inside the range it is deleted (source,
     units.json, splits, state/dataimports records, hand_owned/hashes entries), at the edge it is trimmed (the definitions of
     the symbols that leave are cut from its source);
  5. units.json: one record `source: <TU>`, `collapsed: true`, no `pool`; splits.txt: one block at the place of the first unit;
  6. --symbols: symbols.txt gets the objects the TU defines (sizes of the dtk symbols that were too large, new names for the
     objects dtk could not see);
  7. configure + `ninja build/<v>/ok` under the build lock; on failure every touched file is put back.
The link hash is the proof; run tools/consolidate/gate.sh (three regions) and `fzgx lint` afterwards.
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
from fzgx import collapse, oracle, poolfix, tufile, tutrial  # noqa: E402
from fzgx.project import Project, dump_units, unit_matches, VERSIONS  # noqa: E402

DATA = (".rodata", ".data", ".bss")
ORDER = (".text", ".ctors", ".dtors", ".rodata", ".data", ".bss")
SCAFFOLD = re.compile(r"__fzgx_|fzgx_obj_|fzgx_pool|fzgx_pad_|fzgx_bss")
IMPORTS = ROOT / "state/dataimports/GFZE01.json"
HAND = ROOT / "state/dataimports/hand_owned.json"
HASHES = ROOT / "state/dataimports/GFZE01.hashes.json"
FRAGMENTS = ROOT / "config/GFZE01/regional_fragments.json"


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


def plan(p, tu, text=None):
    """`text` replaces the file (rel_hoist_src.py --check compiles its proposal this way)."""
    require(tu.startswith("rel/"), "REL TUs only")
    module = tu.split("/")[1]
    units = [u for u in p.load_units() if u.get("tu") == tu]
    require(units, f"{tu}: no block units (a TU that is already one unit has nothing to hoist)")
    require(all(u["status"] == "matching" and not u.get("asm") for u in units), "every unit must be matching C")
    profiles = {(u.get("mw_version") or "GC/1.3.2", tuple(u.get("extra_cflags") or [])) for u in units}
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
    require(elf.section(".text")["size"] - sum(s["size"] for s in stripped) == hi - lo,
            f".text: object {elf.section('.text')['size']:#x} - stripped {sum(s['size'] for s in stripped):#x} != {hi - lo:#x}")
    ranges = [(".text", lo, hi, 4)]
    excl = collapse._exclusive_symbols(p, module, sorted(names))
    rsyms = p.symbols(module)
    for name in DATA:
        sec = elf.section(name)
        if not sec or not sec["size"]:
            continue
        cands = excl.get(name, [])
        require(cands, f"{name}: no retail symbol that only this TU uses")
        start = min(s.addr for s in cands)
        align = max(sec["addralign"], 1)
        require(start % align == 0, f"{name}: start {start:#x} violates alignment {align}")
        bounds = {s.addr for s in rsyms.values() if s.section == name} | {s.end for s in rsyms.values() if s.section == name}
        end = next((start + ((sec["size"] + a - 1) // a) * a for a in (1, 4, 8, 16, 32)
                    if start + ((sec["size"] + a - 1) // a) * a in bounds), None)
        require(end is not None, f"{name}: end {start + sec['size']:#x} is not a retail symbol boundary")
        if name != ".bss":
            raw = p._raw_section(module, name)
            require(raw is not None, f"{name}: no retail bytes")
            want = bytearray(raw[start:start + sec["size"]])
            have = masked(elf, sec)
            for off in relocated(elf, sec):
                want[off:off + 4] = b"\0\0\0\0"
            require(bytes(want) == have, f"{name}: object differs from retail at {start:#x}")
        ranges.append((name, start, end, max(align, 8) if name != ".bss" else 32))
    return dict(module=module, tu=tu, units=units, regions=regions, mixed=mixed, obj=obj, elf=elf, syms=syms, ranges=ranges, stripped=sorted(s["name"] for s in stripped),
                names=sorted(names, key=lambda n: rsyms[n].addr if n in rsyms else 0))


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
                                 f"{lo:#x} and at {hi:#x} first (object boundaries; the part between becomes the TU's), then re-run")
            else:
                raise ValueError(f"{s.unit} straddles the range {name} {lo:#x}..{hi:#x}: an object of the unit crosses the boundary "
                                 f"(a dtk symbol that merges objects of two TUs): cut its definition at the boundary by hand")
    return out


def snapshot_reader(rev):
    """A `git show REV:path`-like reader of the pre-hoist state: REV is a git revision or a directory laid out like the repository."""
    root = Path(rev)
    if root.is_dir():
        return lambda path: (root / path).read_text()
    return lambda path: subprocess.run(["git", "show", f"{rev}:{path}"], cwd=ROOT, capture_output=True, text=True, check=True).stdout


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


def cut_definition(text, name):
    """Remove `extern ... name ...;` and the plain importer block that defines `name`."""
    text = re.sub(rf"^extern [^;\n]*\b{name}\b[^;\n]*;\n", "", text, flags=re.M)
    text, n = re.subn(rf'\n\n#pragma explicit_zero_data on\n__declspec\(section "[^"]+"\)[^\n]*\b{name}\b.*?#pragma explicit_zero_data reset\n',
                      "", text, count=1, flags=re.S)
    require(n == 1, f"cannot find the plain definition of {name}: trim by hand")
    return text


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
        elif old.name == s["name"] and old.size != s["size"]:
            text, n = re.subn(rf"^({re.escape(old.name)} = [^\n]*?size:)0x[0-9A-Fa-f]+", rf"\g<1>0x{s['size']:X}", text, count=1, flags=re.M)
            require(n == 1, f"{old.name}: size not found in symbols.txt")
            done.append(f"~ {old.name} size {old.size:#x} -> {s['size']:#x}")
        elif old.name != s["name"]:
            done.append(f"! {s['name']} at {addr:#x} is {old.name} in symbols.txt: rename by hand")
    return text, done


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("tu")
    ap.add_argument("--symbols", action="store_true")
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--regional-from", default="HEAD", metavar="REV|DIR",
                    help="the pre-hoist state the PAL/JP fragments are cut from (git revision or directory; default HEAD)")
    a = ap.parse_args()
    require(Path.cwd() == ROOT, "run at the repository root")
    p = Project()
    pl = plan(p, a.tu)
    mod, tu = pl["module"], pl["tu"]
    ov = overlaps(p, pl)
    print(f"{tu}: ranges " + ", ".join(f"{n} {lo:#x}..{hi:#x}" for n, lo, hi, _ in pl["ranges"]))
    print("stripped by the link:", pl["stripped"] or "-")
    for u, s, kind in ov:
        print(f"  {kind:5} {s.unit} {s.section} {s.start:#x}..{s.end:#x}")
    frags, regional_text = [], ""
    if pl["mixed"]:
        import relmerge  # scoped: the one definition of the fragment rule (its module code only creates .fzgx/tu_collapse/tmp)
        relmerge.git_show = snapshot_reader(a.regional_from)
        _, frags, regional_text = relmerge.regional(tu, {s for u in pl["units"] for s in u["symbols"]}, set())
        print(f"regions: GFZE01 only; retained for PAL/JP in {tu[:-2]}_regional.c:")
        for f in frags:
            print(f"  {f['source']} {f['matching_for']} {len(f['symbols'])} symbols, split " + "; ".join(x.strip() for x in f["regional_split"]))
    else:
        print("regions: " + ", ".join(pl["regions"]) + " (every unit builds them; the hoisted unit keeps them: run gate.sh)")
    cfg = p.module_config_dir(mod)
    files = {cfg / "splits.txt": None, p.units_path: None, IMPORTS: None, HAND: None, HASHES: None,
             cfg / "strip_allow.txt": None, cfg / "symbols.txt": None}
    if frags:
        files[FRAGMENTS] = None
        files[ROOT / "src" / frags[0]["tu"]] = None
    for u, s, kind in ov:
        files[ROOT / "src" / u["source"]] = None
    for k in files:
        files[k] = k.read_bytes() if k.exists() else None
    if not a.apply and not a.symbols:
        return
    units = p.load_units()
    imports = json.loads(IMPORTS.read_text())
    splits = (cfg / "splits.txt").read_text()
    new_units, drop_src, trims = [], set(), {}
    first = True
    for u in units:
        if u.get("tu") == tu:
            if first:
                rec = {"module": mod, "source": tu, "symbols": [s for x in pl["units"] for s in x["symbols"]],
                       "status": "matching", "mw_version": pl["units"][0].get("mw_version"),
                       "extra_cflags": list(pl["units"][0].get("extra_cflags") or []), "collapsed": True}
                if "matching_for" in pl["units"][0]:  # absent = every region, as the units it replaces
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
            strip = strip.rstrip("\n") + f"\n{n}  # {Path(tu).name}, inlined everywhere (rel_hoist.py)\n"
    sym_text, sym_done = symbol_edits(p, pl, (cfg / "symbols.txt").read_text()) if a.symbols else (None, [])
    for line in sym_done:
        print("  symbols.txt", line)
    if not a.apply:
        return
    with oracle.build_lock():
        try:
            before = render_regions() if frags else None
            for src, (u, s, kind) in trims.items():
                path = ROOT / "src" / src
                text = path.read_text()
                for n in gone_syms.get(src, []):
                    text = cut_definition(text, n)
                path.write_text(text)
            (cfg / "splits.txt").write_text(splits)
            p.units_path.write_text(dump_units(out_units))
            if frags:
                FRAGMENTS.write_text(json.dumps(json.loads(FRAGMENTS.read_text()) + frags, indent=2) + "\n")
                (ROOT / "src" / frags[0]["tu"]).write_text(regional_text)
            IMPORTS.write_text(json.dumps(imports, indent=2, sort_keys=True) + "\n")
            if drop_src:
                alt = "|".join(re.escape(s) for s in sorted(drop_src))
                HASHES.write_text(re.sub(r'^"src/(%s)": "[0-9a-f]+",?\n' % alt, "", HASHES.read_text(), flags=re.M))
                HAND.write_text(re.sub(r'^  "(%s)",?\n' % alt, "", HAND.read_text(), flags=re.M))
            if strip or strip_path.exists():
                strip_path.write_text(strip)
            if sym_text is not None:
                (cfg / "symbols.txt").write_text(sym_text)
            for src in drop_src:
                (ROOT / "src" / src).unlink(missing_ok=True)
            for u in pl["units"]:
                tufile.gen_path(p, u["source"]).unlink(missing_ok=True)
            if frags:
                after = render_regions()
                changed = sorted(k for k in set(before) | set(after) if before.get(k) != after.get(k))
                require(not changed, "the PAL/JP split files changed: " + ", ".join(changed[:4]))
                print(f"PAL/JP configure: {len(after)} split files identical to the state before the hoist")
            ok = oracle.configure(p).returncode == 0 and oracle.relink(p).returncode == 0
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
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    try:
        main()
    except ValueError as exc:
        sys.exit(f"rel_hoist: {exc}")
