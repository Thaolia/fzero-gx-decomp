#!/usr/bin/env python3
"""Per-version ownership table: which compile file defines each symbol of a region build, and why (M-160 request 3).

The decomp builds a region from the units that match it (`matching_for`) plus its regional fragments; the Switch port compiles
the *files* `version_manifest.py` lists for that version. A whole translation unit (a `tu_split` TU, a `*_regional.c`) defines every
block it carries, including blocks of units the version does not select, so the same symbol can be defined by several compile files.
This tool says, for every symbol, which file is the owner and why. Two layers:

  owners   config only (no compiler). (module, symbol) -> the compile file of the selected unit whose `symbols` list holds it, and
           whether that unit comes from units.json ("u") or regional_fragments.json ("f"). This is exact: configure.py selects units
           by (module, source) and dtk refuses overlapping splits, so no (module, symbol) is listed by two selected units
           (checked here: `listed_twice` is always 0). Works for any version (GFZP01, GFZJ01).
  defs     (--defs) every compile file is compiled with the port's GCC flags (linkcheck.py's compile + `nm` cache) and each strong
           definition is given a role: o owner, s shadow (listed, other file owns it), f foreign (a block that only another version's
           fragment lists), u usa_block (a block that only a USA unit lists), c copy (listed by nobody: scaffold, out-of-run copy,
           compiler local). Definitions are compared section by section (size, bytes, relocation structure, ELF read here) so the
           table says where the choice between two definitions changes the program (`equivalent: false`) and where it does not.
           For each multiply defined symbol (and every symbol whose only definition is not its owner's) `pick` is the recommended
           host definition and `basis` the rule that gave it.
           The arm files (version_manifest.py `arm_files`: USA units with arms of the version, which the port compiles with the version's
           defines) are compiled too. They are not in `files` (they build nothing for MWCC): `arm_files` lists them and `arm_defs` gives,
           for every strong name one of them defines, {name: [[arm file indexes], index the port's link keeps or null]} (`port_keeps`:
           null when a definition of `files` beats it). A name only an arm file defines has no `defs` row and is the port's definition.

    python3 tools/portable/pal_ownership.py --version GFZP01 [--defs] [--out docs/pal_ownership_GFZP01.json] [--jobs N]
    python3 tools/portable/pal_ownership.py --version GFZP01 --check docs/pal_ownership_GFZP01.json          exit 1 if stale
    python3 tools/portable/pal_ownership.py --check docs/pal_ownership_GFZJ01.json                            same, version read from the file
    python3 tools/portable/pal_ownership.py --version GFZP01 --symbol AXARTServiceSound      who owns / defines one symbol
    python3 tools/portable/pal_ownership.py --selftest                      the --check version inference on the committed JP table (config only, ~2 s)

--check regenerates in the mode of FILE itself (a table with a top-level "defs" key was made with --defs, one without was not), so no
--defs is needed to check either committed table; a stale answer says which sections differ. --defs given to --check on a table that
holds no "defs" is reported stale (the table lacks what was asked for). Without --version, --check takes the version from the file's
own top-level "version" key (the file name `pal_ownership_<VERSION>.json` is the fallback when the key is missing, GFZP01 when neither
says; the run prints which one it used); an explicit --version that disagrees with the file is a clear error, not a stale table.

--defs needs the port checkout (`.fzgx/portable/port`, FZGX_PORT or --port) and the devkitA64 compiler; run it from the decomp
root (linkcheck.py caches the objects under .fzgx/portable/linkcheck_cache, keyed by the checkout path: a work copy compiles
its own ~3,600 files once, niced). The result of a `--defs` run is what docs/PAL_OWNERSHIP.md documents. Basis of each `pick`:

  listed            the listed owner defines it
  owner_no_object   the listed owner is an asm unit or defines it only under MWCC: the other definitions stand in
  scaffold_of       a layout object `<fn>_gap_*` / `<fn>__fzgx_*`: the file that owns `<fn>` (the PAL layout is not the USA one)
  only_definer      one definition left once foreign-version blocks are dropped
  equivalent        several definitions with equal size, bytes and relocation structure: any one
  ambiguous         several definitions that differ and no rule picks: `pick` is null, the row lists them
  foreign_only      the only definition is a block another version's fragment lists (it must not stand for this version)
"""
import argparse
import collections
import hashlib
import json
import os
import re
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import version_manifest as vm  # noqa: E402

ROOT = vm.ROOT
TOOL_VERSION = 2      # 2: arm_files, arm_defs
DEFAULT_VERSION = "GFZP01"
STRONG = set("TDBRGSI")
ENTRY_POINTS = {"_prolog", "_epilog", "_unresolved", "main"}
SCAFFOLD_FN = re.compile(r"^(fn_\d+_[0-9A-F]+)(?:_gap_|__fzgx_)")
ROLE_NAMES = {"o": "owner", "s": "shadow", "f": "foreign_version", "u": "usa_block", "c": "copy"}


def link_member(f):
    """The archive member name game_archive.py gives the object of compile file `f`."""
    return f[:-2].replace("/", "__") + ".o"


def port_keeps(definers, listed, fragments, arms):
    """The compile file whose strong definition of one name the port's link keeps (src/tools/game_archive.py of the port): the listed
    owner, else a regional fragment file, else any file that is not an arm file, else an arm file; among equals the first member name.
    The others are made weak after compilation, so a body GCC already inlined into a caller of its own file stays there."""
    keep = ([f for f in definers if f in listed] or [f for f in definers if f in fragments]
            or [f for f in definers if f not in arms] or list(definers))
    return min(keep, key=link_member)


# --- layer 1: the listed owners (config only) ------------------------------------------------------------------------------

def listed_tables(version, versions, units, frags):
    """(files, unit_sources, owners, others) for `version`.
    owners   {(module, symbol): (file index, "u"|"f", unit index)} for the units selected for `version`
    others   {(module, symbol): {version: compile file}} what the regional fragments of the OTHER versions list
    usa      {(module, symbol): {compile file}} what units.json lists (every unit, whatever its status)
    """
    per_tu_all = collections.Counter(u["tu"] for u in units if u.get("tu"))
    files, findex, usrc, uindex = [], {}, [], {}
    owners, twice = {}, 0
    for u, frag in vm.selected(version, versions, units, frags):
        per_tu = collections.Counter({u["tu"]: 1}) if frag and u.get("tu") else per_tu_all
        f, kind = vm.compile_file(u, per_tu)
        if f not in findex:
            findex[f] = len(files)
            files.append({"file": f, "module": u["module"], "kind": kind, "fragment": frag})
        if u["source"] not in uindex:
            uindex[u["source"]] = len(usrc)
            usrc.append(u["source"])
        for s in u["symbols"]:
            if (u["module"], s) in owners:
                twice += 1
            owners[(u["module"], s)] = (findex[f], "f" if frag else "u", uindex[u["source"]])
    others = collections.defaultdict(dict)
    for u in frags:
        if u.get("borrows_block"):   # an entry that builds a block of another version's file: that block stays that version's own
            continue
        per_tu = collections.Counter({u["tu"]: 1}) if u.get("tu") else per_tu_all
        f, _k = vm.compile_file(u, per_tu)
        for v in u.get("matching_for", []):
            if v != version:
                for s in u["symbols"]:
                    others[(u["module"], s)][v] = f
    usa = collections.defaultdict(set)
    for u in units:
        f, _k = vm.compile_file(u, per_tu_all)
        for s in u["symbols"]:
            usa[(u["module"], s)].add(f)
    return files, usrc, owners, others, usa, twice


# --- a minimal ELF64 reader (section bytes and relocations of one symbol) -------------------------------------------------

def read_elf(path):
    b = Path(path).read_bytes()
    shoff, = struct.unpack_from("<Q", b, 0x28)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", b, 0x3A)
    secs = []
    for i in range(shnum):
        o = shoff + i * shentsize
        nameoff, typ, _fl, _addr, off, size, link, info, _al, _es = struct.unpack_from("<IIQQQQIIQQ", b, o)
        secs.append(dict(nameoff=nameoff, type=typ, off=off, size=size, link=link, info=info))

    def cstr(tab, o):
        s = tab["off"] + o
        return b[s:b.index(b"\0", s)].decode("latin1")
    for s in secs:
        s["name"] = cstr(secs[shstrndx], s["nameoff"])
    syms = []
    symtab = next((s for s in secs if s["type"] == 2), None)
    if symtab:
        strtab = secs[symtab["link"]]
        for i in range(symtab["size"] // 24):
            nm, info, _other, shndx, val, size = struct.unpack_from("<IBBHQQ", b, symtab["off"] + i * 24)
            syms.append(dict(name=cstr(strtab, nm), bind=info >> 4, type=info & 15, shndx=shndx, val=val, size=size))
    by_name = {s["name"]: s for s in syms if s["bind"] != 0 and s["shndx"] not in (0, 0xFFF1)}
    relas = collections.defaultdict(list)
    for r in secs:
        if r["type"] == 4:
            for i in range(r["size"] // 24):
                relas[r["info"]].append(struct.unpack_from("<QQq", b, r["off"] + i * 24))
    return dict(b=b, secs=secs, syms=syms, by_name=by_name, relas=relas)


WRITABLE = (".bss", ".data", ".sbss", ".sdata", ".tbss", ".tdata")


def symbol_sig(elf, name):
    """(section kind, size, bytes or None for .bss, relocations, local_state) of one global symbol, or None.
    A relocation against a global symbol is its name. Against a local symbol it is `<local>` for read-only data (anonymous literals
    differ in name between files and say nothing), `<localfn:size:sha1>` for a static function (compared by its code), and
    `<local-state>` for a writable object (`static` .bss/.data of the file): `local_state` is true then, and two copies that both
    compare equal still touch their own private state."""
    sym = elf["by_name"].get(name)
    if sym is None:
        return None
    sec = elf["secs"][sym["shndx"]]
    lo, hi = sym["val"], sym["val"] + sym["size"]
    data = None if sec["type"] == 8 else bytes(elf["b"][sec["off"] + lo:sec["off"] + hi])
    rel, state = [], False
    for roff, rinfo, addend in elf["relas"].get(sym["shndx"], ()):
        if lo <= roff < hi:
            t = elf["syms"][rinfo >> 32]
            if t["bind"] != 0 and t["name"]:
                rel.append((roff - lo, rinfo & 0xFFFFFFFF, t["name"], addend))
                continue
            tsec = elf["secs"][t["shndx"]] if 0 < t["shndx"] < 0xFF00 else None
            tname = tsec["name"] if tsec else ""
            if tsec is not None and tname.startswith(WRITABLE):
                tok, state = "<local-state>", True
            elif tsec is not None and tname.startswith(".text"):
                a, z = (t["val"], t["val"] + t["size"]) if t["type"] == 2 else (0, tsec["size"])
                tok = "<localfn:%d:%s>" % (z - a, hashlib.sha1(bytes(elf["b"][tsec["off"] + a:tsec["off"] + z])).hexdigest()[:12])
            else:
                tok = "<local>"
            rel.append((roff - lo, rinfo & 0xFFFFFFFF, tok, 0))
    kind = sec["name"].split(".")[1] if sec["name"].startswith(".") and "." in sec["name"][1:] else sec["name"]
    return (kind, sym["size"], data, tuple(sorted(rel)), state)


def inside_uses(elf, name):
    """Relocations of the object that point at global `name` from a section other than its own: the object's own code or data reads it."""
    sym = elf["by_name"].get(name)
    if sym is None:
        return 0
    n = 0
    for sec, rels in elf["relas"].items():
        if sec == sym["shndx"]:
            continue
        for _roff, rinfo, _add in rels:
            if elf["syms"][rinfo >> 32]["name"] == name:
                n += 1
    return n


# --- layer 2: the compiled definitions ------------------------------------------------------------------------------------

def compile_defs(version, files, jobs):
    """{file: {"ok", "defs": [[name, type, size]], "obj": path}} for every non-asm compile file, through linkcheck.py's cache."""
    import linkcheck as lc
    port = lc.port_dir(None)
    if port is None:
        raise SystemExit("pal_ownership: --defs needs the port checkout (.fzgx/portable/port, FZGX_PORT)")
    if not Path(lc.GCC).exists():
        raise SystemExit("pal_ownership: %s not found (DEVKITPRO)" % lc.GCC)
    gcc_id = lc.gcc_identity()
    flags = lc.compare_flags(port, version, lc.ROOT)
    todo = [f["file"] for f in files if f["kind"] != "asm" and (ROOT / "src" / f["file"]).exists()]
    jb = [dict(cwd=str(lc.ROOT), src="src/" + f, flags=flags, key_path=f, tag=version, gcc_id=gcc_id) for f in todo]
    res, _hits = lc.run_jobs(jb, jobs, "%s compile files" % version)
    out = {}
    for j in jb:
        r = res[j["key_path"]]
        out[j["key_path"]] = {"ok": r["ok"], "err": r["err"][:1], "defs": r["defs"], "undefs": r["undefs"],
                              "obj": str(lc.cache_obj(lc.job_key(j))) if r["ok"] else None}
    return out


def build(version, jobs=4, defs=False):
    versions, units, frags = vm.load()
    if version not in versions:
        raise SystemExit("unknown version %s (known: %s)" % (version, ", ".join(versions)))
    files, usrc, owners, others, usa, twice = listed_tables(version, versions, units, frags)
    out = {
        "tool": "tools/portable/pal_ownership.py", "tool_version": TOOL_VERSION, "version": version, "canonical": vm.CANONICAL,
        "reasons": {"u": "listed by a unit of units.json selected for the version (status matching, version in matching_for)",
                    "f": "listed by a regional fragment of regional_fragments.json for the version"},
        "files": [dict(f) for f in files], "units": usrc,
        "listed_twice": twice,
        "owners": {},
    }
    for (m, s), (fi, why, ui) in sorted(owners.items()):
        out["owners"].setdefault(m, {})[s] = [fi, why, ui]
    out["counts"] = {"symbols": len(owners), "files": len(files), "from_units": sum(1 for v in owners.values() if v[1] == "u"),
                     "from_fragments": sum(1 for v in owners.values() if v[1] == "f")}
    if not defs:
        return out
    fidx = {f["file"]: i for i, f in enumerate(files)}
    comp = compile_defs(version, files, jobs)
    mod_of = {f["file"]: f["module"] for f in files}
    out["gcc_failed"] = sorted(f for f, r in comp.items() if not r["ok"])
    by_sym, any_def, refs = collections.defaultdict(list), set(), collections.defaultdict(set)
    for f, r in comp.items():
        if r["ok"]:
            for u in r["undefs"]:
                refs[u].add(f)
            for name, t, size in r["defs"]:
                any_def.add(name)
                if t in STRONG:
                    by_sym[name].append(f)
    elfs = {}

    def sig(f, n):
        if f not in elfs:
            elfs[f] = read_elf(comp[f]["obj"])
        return symbol_sig(elfs[f], n)

    def role(f, n):
        key = (mod_of[f], n)
        if key in owners:
            return "o" if files[owners[key][0]]["file"] == f else "s"
        if any(v != version and ff == f for v, ff in others.get(key, {}).items()):
            return "f"
        return "u" if f in usa.get(key, ()) else "c"

    rows, counts = {}, collections.Counter()
    for n, fs in sorted(by_sym.items()):
        if n in ENTRY_POINTS:       # one per REL module: the port renames them (fzgx_rel_<module>_<name>), nothing to choose
            continue
        roles = [(f, role(f, n)) for f in sorted(fs)]
        trivial = len(roles) == 1 and roles[0][1] == "o"
        if trivial:
            counts["single_owner"] += 1
            continue
        owner_f = [f for f, r in roles if r == "o"]
        cands = [f for f, r in roles if r != "f"]
        sigs = {f: sig(f, n) for f in cands}
        equiv = len({repr(v[:4]) if v else None for v in sigs.values()}) <= 1
        state = any(v and v[4] for v in sigs.values())
        listed = any((mod_of[f], n) in owners for f, _r in roles)
        basis, pick = None, None
        if owner_f:
            pick, basis = owner_f[0], "listed"
        elif not cands:
            basis = "foreign_only"
        else:
            fm = SCAFFOLD_FN.match(n)
            fn_owner = None
            if fm:
                for f in cands:
                    o = owners.get((mod_of[f], fm.group(1)))
                    if o and files[o[0]]["file"] in cands:
                        fn_owner = files[o[0]]["file"]
                        break
            if fn_owner:
                pick, basis = fn_owner, "scaffold_of"
            elif len(cands) == 1:
                pick, basis = cands[0], "owner_no_object" if listed else "only_definer"
            elif equiv:
                pick, basis = cands[0], "equivalent"
            else:
                basis = "ambiguous"
        rows[n] = {"pick": fidx[pick] if pick else None, "basis": basis, "equivalent": equiv,
                   "definers": ["%d:%s" % (fidx[f], r) for f, r in roles], "referenced_by": len(refs.get(n, ()))}
        if not equiv:
            # a definition that differs only matters if something reads it: its own file, or another file through an undefined reference
            for f in cands:
                if f not in elfs:
                    elfs[f] = read_elf(comp[f]["obj"])
            rows[n]["read_in_definers"] = sum(inside_uses(elfs[f], n) for f in cands)
        if state:
            rows[n]["local_state"] = True
            counts["local_state"] += 1
        counts[basis] += 1
        if not equiv:
            counts["differs"] += 1
        if len(roles) > 1:
            counts["multiply_defined"] += 1
    out["defs"] = rows
    out.update(arm_table(version, versions, units, frags, files, owners, by_sym, jobs))
    out["counts"]["arm_defs"] = len(out["arm_defs"])
    out["counts"]["arm_kept"] = sum(1 for v in out["arm_defs"].values() if v[1] is not None)
    # symbols a selected unit lists that no compiled file defines at all (strong, common or weak): the port gets them from the USA
    # objects or a stand-in; a file that fails to compile (gcc_failed) or code that only MWCC builds explains most of them
    undefined = sorted("%s:%s" % ms for ms in owners if ms[1] not in any_def)
    out["listed_not_defined"] = undefined
    out["counts"].update({"defs_rows": len(rows), "defs_by_basis": dict(counts), "listed_not_defined": len(undefined)})
    return out


def arm_table(version, versions, units, frags, files, owners, by_sym, jobs):
    """{"arm_files", "arm_defs", "gcc_failed_arm"}: who defines a name besides the compile files (see the module docstring)."""
    import linkcheck as lc
    manifest, _problems = vm.build(versions, units, frags)
    replaced = set(getattr(lc.load_probe_build(lc.port_dir(None)), "PORT_REPLACED", {}))
    arm = sorted(({k: r[k] for k in ("file", "module", "kind")} for r in manifest["versions"][version].get("arm_files", [])
                  if r["file"] not in replaced), key=lambda r: r["file"])
    comp = compile_defs(version, arm, jobs) if arm else {}
    index = {r["file"]: i for i, r in enumerate(arm)}
    definers = collections.defaultdict(list)
    for f in sorted(comp):
        for name, t, _size in (comp[f]["defs"] if comp[f]["ok"] else ()):
            if t in STRONG and name not in ENTRY_POINTS:
                definers[name].append(f)
    listed = collections.defaultdict(set)
    for (_m, n), (fi, _why, _ui) in owners.items():
        listed[n].add(files[fi]["file"])
    fragments = {files[fi]["file"] for fi, why, _ui in owners.values() if why == "f"}
    out = {}
    for n, fs in sorted(definers.items()):
        kept = port_keeps(by_sym.get(n, []) + fs, listed.get(n, ()), fragments, set(index))
        out[n] = [[index[f] for f in fs], index.get(kept)]
    return {"arm_files": arm, "arm_defs": out, "gcc_failed_arm": sorted(f for f, r in comp.items() if not r["ok"])}


def dump_lines(obj, depth=3, _level=0):
    """JSON with sorted keys, one entry per line down to `depth` levels of nesting (a regeneration then diffs line by line), compact below."""
    if _level >= depth or not isinstance(obj, (dict, list)) or not obj:
        return json.dumps(obj, separators=(",", ":"), sort_keys=True, ensure_ascii=False)
    if isinstance(obj, dict):
        items = ["%s:%s" % (json.dumps(k, ensure_ascii=False), dump_lines(obj[k], depth, _level + 1)) for k in sorted(obj)]
        return "{\n" + ",\n".join(items) + "\n}"
    return "[\n" + ",\n".join(dump_lines(v, depth, _level + 1) for v in obj) + "\n]"


def dump(obj):
    return dump_lines(obj, 3) + "\n"


def stale_sections(old, new):
    """What differs between two tables: the top-level sections, and for owners / defs the number of differing symbol rows."""
    def rows(k, t):
        if k == "owners":
            return {(m, s): v for m, d in t[k].items() for s, v in d.items()}
        return {("", s): v for s, v in t[k].items()}
    out = []
    for k in sorted(set(old) | set(new)):
        if k not in new:
            out.append("%s: only in the file" % k)
        elif k not in old:
            out.append("%s: only in the regenerated table" % k)
        elif old[k] != new[k]:
            if k in ("owners", "defs"):
                a, b = rows(k, old), rows(k, new)
                bad = sorted(x for x in set(a) | set(b) if a.get(x) != b.get(x))
                out.append("%s: %d symbol row(s) differ (first: %s)" % (k, len(bad), ":".join(p for p in bad[0] if p)))
            else:
                out.append("%s differs" % k)
    return out


def infer_version(path, table):
    """(version, where it came from) for --check without --version: the file's "version" key, else its name, else the default."""
    v = table.get("version")
    if isinstance(v, str) and v:
        return v, "the \"version\" key of the file"
    m = re.search(r"pal_ownership_([A-Z0-9]+)\.json$", Path(path).name)
    if m:
        return m.group(1), "the file name"
    return DEFAULT_VERSION, "the default (no version key, no pal_ownership_<VERSION>.json name)"


def check_table(a):
    """--check: regenerate in the mode the file was made in (it carries a top-level "defs" key iff it came from a --defs run)."""
    try:
        old_text = Path(a.check).read_text()
        old = json.loads(old_text)
    except (OSError, ValueError) as e:
        print("pal_ownership: cannot read %s: %s" % (a.check, e))
        return 1
    if not isinstance(old, dict):
        print("pal_ownership: %s is not a pal_ownership table (a JSON object was expected)" % a.check)
        return 1
    with_defs = "defs" in old
    if a.version is None:
        a.version, src = infer_version(a.check, old)
        print("pal_ownership: --version not given, using %s from %s" % (a.version, src))
    elif old.get("version") not in (None, a.version):
        print("pal_ownership: %s is the table of %s but --version says %s (leave --version out to take it from the file)" % (
            a.check, old["version"], a.version))
        return 1
    if a.defs and not with_defs:
        print("pal_ownership: %s is stale: --defs was given but the file holds no \"defs\" section (generated without --defs)" % a.check)
        return 1
    new_text = dump(build(a.version, a.jobs, with_defs))
    if old_text != new_text:
        why = stale_sections(old, json.loads(new_text)) or ["same data, different text layout"]
        print("pal_ownership: %s is stale (regenerate it%s); differs in: %s" % (
            a.check, " with --defs" if with_defs else "", "; ".join(why)))
        return 1
    print("pal_ownership: %s is current (checked %s --defs)" % (a.check, "with" if with_defs else "without"))
    return 0


def selftest():
    """Regression test of --check's version handling. PAL_OWNERSHIP_UNDER_TEST=SCRIPT runs the same cases on another copy of the tool
    (the old one: it called the JP table stale when --version GFZJ01 was left out, and its usage error did not name the FILE)."""
    import subprocess
    import tempfile
    tool = os.environ.get("PAL_OWNERSHIP_UNDER_TEST") or __file__
    jp = ROOT / "docs" / "pal_ownership_GFZJ01.json"
    if not jp.exists():
        print("pal_ownership selftest: %s is missing" % jp)
        return 2
    scratch = tempfile.mkdtemp(prefix="pal_ownership_selftest.")
    keyless = Path(scratch) / "pal_ownership_GFZJ01.json"
    table = json.loads(jp.read_text())
    del table["version"]
    keyless.write_text(dump(table))
    fails = []

    def run(label, args, want_rc, want_text):
        r = subprocess.run([sys.executable, tool] + args, cwd=ROOT, capture_output=True, text=True)
        out = r.stdout + r.stderr
        ok = r.returncode == want_rc and all(t in out for t in want_text)
        print("%s %s" % ("ok  " if ok else "FAIL", label))
        if not ok:
            fails.append(label)
            print("     rc %d (wanted %d), wanted text %s, got: %s" % (r.returncode, want_rc, want_text, out.strip().splitlines()[-1:] or ""))
    # the port's link rule (game_archive.py) for a name several files define, and the arm files as definers of the committed PAL table
    def rule(label, definers, listed, fragments, arms, want):
        try:
            got = port_keeps(definers, listed, fragments, arms)
        except NameError as e:
            got = repr(e)
        print("%s link rule: %s" % ("ok  " if got == want else "FAIL", label))
        if got != want:
            fails.append(label)
            print("     wanted %s, got %s" % (want, got))
    rule("only an arm file defines it: the arm file", ["rel/m/font.c"], set(), set(), {"rel/m/font.c"}, "rel/m/font.c")
    rule("arm file and a fragment block nobody lists: the fragment", ["rel/m/a.c", "rel/m/z_pal_regional.c"], set(), {"rel/m/z_pal_regional.c"},
         {"rel/m/a.c"}, "rel/m/z_pal_regional.c")
    rule("the listed owner beats both", ["rel/m/a.c", "rel/m/o.c", "rel/m/b_regional.c"], {"rel/m/o.c"}, {"rel/m/b_regional.c"}, {"rel/m/a.c"}, "rel/m/o.c")
    rule("a plain file beats an arm file", ["rel/m/a.c", "rel/m/z.c"], set(), set(), {"rel/m/a.c"}, "rel/m/z.c")
    rule("two of a kind: the first member name", ["rel/m/z.c", "rel/m/b.c"], set(), set(), set(), "rel/m/b.c")
    pal = json.loads((ROOT / "docs" / "pal_ownership_GFZP01.json").read_text())
    hit = pal.get("arm_defs", {}).get("fn_1_4B1D4")
    got = pal["arm_files"][hit[1]]["file"] if hit and hit[1] is not None else None
    print("%s committed PAL table: fn_1_4B1D4 (only font.c defines it, an arm file) is the port's link's definition" % ("ok  " if got == "rel/main_rel/font.c" else "FAIL"))
    if got != "rel/main_rel/font.c":
        fails.append("fn_1_4B1D4")
        print("     arm_defs gives %r" % (hit,))
    run("--check JP table, no --version: current (version read from the file)", ["--check", str(jp)], 0, ["is current", "GFZJ01"])
    run("--check JP table with --version GFZJ01: current", ["--version", "GFZJ01", "--check", str(jp)], 0, ["is current"])
    run("--check JP table with --version GFZP01: names the mismatch, not a stale table", ["--version", "GFZP01", "--check", str(jp)], 1,
        ["is the table of GFZJ01", "--version says GFZP01"])
    run("--check without FILE: the usage error names FILE", ["--check", "--version", "GFZJ01"], 2, ["FILE is missing"])
    run("--check a file without a version key: the file name gives GFZJ01", ["--check", str(keyless)], 1, ["from the file name", "GFZJ01"])
    print("pal_ownership selftest: %s (scratch %s, delete it with your own tools)" % ("FAIL" if fails else "PASS", scratch))
    return 1 if fails else 0


def main():
    if "--selftest" in sys.argv[1:]:
        return selftest()
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--version", default=None, help="region build (default GFZP01; with --check: the version of FILE)")
    ap.add_argument("--defs", action="store_true", help="also compile the files and classify every definition (needs the port checkout)")
    ap.add_argument("--out", help="write the table as JSON")
    ap.add_argument("--check", metavar="FILE", nargs="?", const="",
                    help="regenerate (in the mode FILE was made in, for the version FILE names) and compare with FILE (exit 1 if different)")
    ap.add_argument("--symbol", help="print the owner and the definitions of one symbol")
    ap.add_argument("--selftest", action="store_true", help="regression test of --check's version handling (config only)")
    ap.add_argument("--jobs", type=int, default=max(2, (os.cpu_count() or 4) // 2))
    a = ap.parse_args()
    if a.check == "":
        ap.error("argument --check: the table FILE is missing (e.g. --check docs/pal_ownership_GFZP01.json; the version is read from it)")
    if a.check is not None and not a.symbol:
        return check_table(a)
    a.version = a.version or DEFAULT_VERSION
    table = build(a.version, a.jobs, a.defs or bool(a.symbol))
    if a.symbol:
        for m, syms in table["owners"].items():
            if a.symbol in syms:
                fi, why, ui = syms[a.symbol]
                print("%s:%s owner %s (%s, unit %s)" % (m, a.symbol, table["files"][fi]["file"], table["reasons"][why], table["units"][ui]))
        r = table.get("defs", {}).get(a.symbol)
        if r:
            print("defs: pick %s basis %s equivalent %s" % (table["files"][r["pick"]]["file"] if r["pick"] is not None else None,
                                                          r["basis"], r["equivalent"]))
            for d in r["definers"]:
                i, ro = d.split(":")
                print("  %-16s %s" % (ROLE_NAMES[ro], table["files"][int(i)]["file"]))
    if a.symbol:
        arm = table.get("arm_defs", {}).get(a.symbol)
        if arm:
            for i in arm[0]:
                print("  %-16s %s%s" % ("arm_file", table["arm_files"][i]["file"], "  <- the port's link keeps it" if i == arm[1] else ""))
        return 0
    text = dump(table)
    if a.out:
        Path(a.out).write_text(text)
    c = table["counts"]
    print("%s: %d symbols owned by %d files (%d from units.json, %d from fragments); listed twice: %d" % (
        a.version, c["symbols"], c["files"], c["from_units"], c["from_fragments"], table["listed_twice"]))
    if "defs" in table:
        print("defs: %s" % json.dumps(c["defs_by_basis"], sort_keys=True))
        print("gcc failed: %s" % ", ".join(table["gcc_failed"]))
        print("listed but defined by no compiled file: %d" % c["listed_not_defined"])
    return 1 if table["listed_twice"] else 0


if __name__ == "__main__":
    sys.exit(main())
