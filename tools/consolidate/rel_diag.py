#!/usr/bin/env python3
"""One report per REL TU: which devices a hoist would remove, what blocks it, and the next tool to run (read-only).

  rel_diag.py [rel/MODULE/TU.c ...] [--module M] [--all] [--measure] [--json OUT] [--md OUT] [--min-devices N]

Without a TU the whole module is scanned (default `--module main_rel`): the TUs with more than one block unit (the ones `rel_hoist.py`
can still hoist) and, with `--all`, the ones that are already one unit but still carry scaffolding or devices. Per candidate:

  * devices: the `compiler-diff device` markers of the TU file (and of its `_regional` companion) by kind. `removable` is an UPPER BOUND: the
    markers a hoist (one unit that owns its data) takes away with the scaffolding they sit on: `alias` (a `#ifdef __MWERKS__` group of
    `__fzgx_obj_/__fzgx_offset_` copies, `FZGX_OWNER`), `primer` (`.fzgxpool` functions), `placeholder` (a layout/literal-order function), `strbase`
    (a `(base) + (off)` string macro: format strings that have no owner; they go only when `rel_pool_literals.py --strings` turns the reads into
    literals). `#pragma opt_*`, volatile / carrier / rlwnm / by-value-colour devices (`steer`, `pragma`, `other`) do NOT go with a hoist.
    A hoist may also need a bss-order placeholder (a device): `rel_bss_order.py` adds it only when the repository total falls.
    `regional+N` (r710) is the other side of the ledger: a TU whose units differ by region is hoisted for USA only, and every unit that also
    built PAL/JP is kept in `<tu>_regional.c`, cut from the pre-hoist text with its prologue (`relmerge.regional`, then `rel_hoist.prune_regional`):
    the marked devices that fragment still carries, minus those the regional file already has, are COPIED, not removed (spline_d: +13).
    `net<=` is `regional - removable`: the best the hoist can do to the repository's device total (negative = it can only lower it). The fragment is
    measured as `rel_hoist.py --prune-regional` writes it (without that option the copy is larger: the whole pre-hoist prologue stays).
  * blockers, each with the measured cause and the tool that clears it (the classes met in r650/r660):
      scaffold   `__fzgx_obj_/pad_/offset_` aliases, FZGX_OWNER, primers          -> rel_hoist_src.py --check
      pool       `fzgx_pool_*` objects (gap/table/init/native/strings)           -> rel_pool_literals.py --retire, rel_import_defs.py
      views      one retail object declared with contradictory types, or a block-local view type defined twice -> typedefs.json + `fzgx headers --only`
      headertype a header's `extern T NAME` against the scaffold's definition type (MWCC: "redeclared")  -> typedefs.json + `fzgx headers --only`
      aggregate  `.data`/`.bss` objects with no known type or initialiser         -> rel_import_defs.py --range
      strings    format strings read as `(base) + (off)`, `FZGX_DATA_STR`        -> rel_pool_literals.py --strings
      window     the TU has no `.data` window in tus.json while its functions read `.data`, or the window leaves out the objects only it reads
                 -> tus.json recut (tu_split_file.py)
      bounds     a window that overlaps the neighbour's, a retail object straddling a window edge, objects another TU owns
                 (`--extern`), neighbour functions sharing a cluster (`tuboundary.neighbour_sharing`)
      profile    units with more than one compiler profile / region sets         -> flagpragma.py, tuversion.py
  * `--measure` also compiles the rewrite of `rel_hoist_src.py --extern` as one unit (about 5 s per TU) and prints what `rel_hoist.diagnose`
    says of it: sections that differ from retail, a restarted literal pool, straddling imports.

The ranking puts first the TUs that would remove devices and have the fewest blockers. Nothing is written except `--json` / `--md`.
"""
import argparse
import json
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools/consolidate"))

MARK = "compiler-diff device"
REMOVABLE = ("alias", "primer", "placeholder", "strbase")
RE_ALIAS = re.compile(r"__fzgx_(?:obj|pad|offset)_|FZGX_OWNER\(|fzgx_pool_|fzgx_bss|__fzgx_owner")
RE_PRIMER = re.compile(r"\.fzgxpool|fzgx_pool_primer|primer filler|fzgx_pool_prime")
RE_PLACE = re.compile(r"placeholder|literal order|bss[_ ]order|\.bss as one block|layout primer", re.I)
RE_STRBASE = re.compile(r"\(\s*base\s*\)\s*\+\s*\(\s*off\s*\)|_STR_BASE|FZGX_DATA_STR|\(\(void\)\s*\(\s*base\s*\)")
RE_POOLKIND = re.compile(r"\bfzgx_pool_(gap|table|init|native|strings|rodata|data|color|prime|keep|offset|dir|ofs)\w*|\bfzgx_pool_\w+")
LOCAL_TYPE = re.compile(r"\b(?:struct|union|enum)\s+(fn_\d+_[0-9A-Fa-f]+_\w+|Sig_\w+)|\}\s*(fn_\d+_[0-9A-Fa-f]+_\w+|Sig_\w+)\s*;")


def strip_comments(t):
    return re.sub(r"/\*.*?\*/|//[^\n]*", lambda m: re.sub(r"[^\n]", " ", m.group(0)), t, flags=re.S)


def device_kinds(text):
    """Counter of marker kinds. The context of a marker is its comment, the `#ifdef __MWERKS__` group it opens or the ten lines after it."""
    lines = text.splitlines()
    out = Counter()
    for i, l in enumerate(lines):
        if MARK not in l:
            continue
        # the comment may continue on the next lines; the code that follows is what the device steers
        j = i
        while j < len(lines) - 1 and "*/" not in lines[j] and "/*" in "".join(lines[i:j + 1]):
            j += 1
        after = "\n".join(lines[j + 1:j + 11])
        comment = "\n".join(lines[i:j + 1])
        group = ""
        if "#ifdef __MWERKS__" in l or (i and lines[i - 1].strip() == "#ifdef __MWERKS__"):
            k = i
            while k < len(lines) and not lines[k].startswith("#endif"):
                k += 1
            group = "\n".join(lines[i:k + 1])
        ctx = group or (comment + "\n" + after)
        if group and RE_STRBASE.search(group):
            out["strbase"] += 1
        elif RE_PRIMER.search(comment + "\n" + after[:300]):
            out["primer"] += 1
        elif RE_ALIAS.search(group or after[:400]):
            out["alias"] += 1
        elif RE_PLACE.search(comment):
            out["placeholder"] += 1
        elif re.match(r"\s*#\s*pragma\b", after.lstrip("\n").splitlines()[0] if after.strip() else ""):
            out["pragma"] += 1
        elif re.search(r"volatile|carrier|copy carriers|rlwnm|by value|by-value", ctx):
            out["steer"] += 1
        else:
            out["other"] += 1
    return out


def hs_included_decls(text):
    import rel_hoist_src as hs
    return hs.included_decls(text)


def norm_type(t):
    return re.sub(r"\s+", "", re.sub(r"\b(?:static|extern)\b", "", t or ""))


def scan_text(text, analysis):
    """Static findings of one TU file. `analysis` is rel_hoist_src.analyse(...) of the text."""
    objs, defs, aliases, unsupported, views = analysis
    code = strip_comments(text)
    f = {}
    kinds = Counter()
    for m in re.finditer(r"\b\w*?__fzgx_(obj|pad|offset)_", code):
        kinds[m.group(1)] += 1
    f["alias_names"] = len(set(re.findall(r"\b\w+__fzgx_(?:obj|pad|offset)_\w+", code)))
    f["owner_macros"] = len(re.findall(r"\bFZGX_OWNER\(", code))
    f["primers"] = len(re.findall(r"#pragma\s+section\s+code_type\s+\"\.fzgxpool\"", code))
    pools = Counter(RE_POOLKIND.match(m.group(0)).group(1) or "other" for m in re.finditer(r"\bfzgx_pool_\w+", code)
                    if RE_POOLKIND.match(m.group(0)))
    f["pool_names"] = len(set(re.findall(r"\bfzgx_pool_\w+", code)))
    f["pool_kinds"] = dict(sorted(pools.items()))
    f["strbase_macros"] = len(re.findall(RE_STRBASE, code))
    f["pool_strings"] = len(set(re.findall(r"\bfzgx_pool_strings_\w+", code)))
    f["unsupported"] = unsupported
    # contradictory types for one retail object: the scaffold's copy, a view declaration, the file's extern line
    file_ext = defaultdict(set)
    for m in re.finditer(r"^extern\s+((?:const\s+)?\w+(?:\s*\*+)?)\s*\b(\w+)\b\s*(\[[^\]]*\])?;", code, re.M):
        file_ext[m.group(2)].add(norm_type(m.group(1) + (m.group(3) or "")))
    conflicts = []
    for o in objs.values():
        ts = set(file_ext.get(o.name, ()))
        if o.type and not o.name.endswith("__"):
            ts.add(norm_type(o.type + o.arr))
        if o.extern_type:
            ts.add(norm_type(o.extern_type[0] + o.extern_type[1]))
        ts.discard("")
        if len(ts) > 1:
            conflicts.append((o.name, sorted(ts)))
    f["view_conflicts"] = sorted(conflicts)
    # the type a header (reached by the file's includes) declares against the type the scaffold's definition would carry: a hoisted
    # definition must take the header's type or the header changes (typedefs.json); MWCC says "redeclared" otherwise
    hdecl = hs_included_decls(text)
    f["header_conflicts"] = sorted((o.name, hdecl[o.name], (o.type or "").replace("static ", "").strip() + o.arr) for o in objs.values()
                                   if o.type and o.name in hdecl and norm_type(hdecl[o.name]) != norm_type(o.type + o.arr))
    locs = {a or b for a, b in LOCAL_TYPE.findall(code)}
    # a local view type defined more than once (a block's private copy of a shared type)
    dups = Counter(m.group(1) for m in re.finditer(r"\}\s*(\w+)\s*;", code) if m.group(1) in locs)
    f["local_types"] = len(locs)
    f["local_types_dup"] = sorted(n for n, c in dups.items() if c > 1)
    typeless = sorted(o.name for o in objs.values() if o.type is None and not o.extern_type and (o.sec == ".data" or o.arr == ""))
    f["objects"] = len(objs)
    f["objects_by_sec"] = dict(sorted(Counter(o.sec for o in objs.values()).items()))
    f["aggregate_unknown"] = typeless
    f["view_only_types"] = sorted(o.name for o in objs.values() if o.type is None and o.extern_type)
    return f


def window_findings(p, module, tu, own):
    """tus.json `.data` window checks and the divergent bounds against the neighbours."""
    out = {"window": None, "problems": [], "foreign": []}
    me = own.file
    tus = own.tus
    i = next((k for k, t in enumerate(tus) if t["file"] == me), None)
    if i is None:
        out["problems"].append("window: the file is not in tus.json")
        return out
    w = tus[i].get("data")
    out["window"] = [hex(w[0]), hex(w[1])] if w else None
    # data symbols the TU's functions read
    reads = defaultdict(set)
    for name in own.funcs:
        fn = p.function_asm(module).get(name)
        if fn is None:
            continue
        for r in fn.refs:
            s = own.syms.get(r)
            if s is not None and s.kind == "object" and s.section == ".data":
                reads[r].add(name)
    empty = not w or w[1] <= w[0]
    if empty and reads:
        ex = sorted((r for r in reads if own.users.get(r) and own.users[r] <= own.funcs), key=lambda r: own.syms[r].addr)
        out["problems"].append(f"window: tus.json gives the TU no `.data` window but its functions read {len(reads)} `.data` symbol(s)"
                               + (f" ({len(ex)} only this TU: {ex[0]}..{ex[-1]})" if ex else ""))
    elif not empty:
        lo, hi = w
        outside = sorted((r for r in reads if own.users.get(r) and own.users[r] <= own.funcs and not (lo <= own.syms[r].addr < hi)),
                         key=lambda r: own.syms[r].addr)
        if outside:
            out["problems"].append(f"window: {len(outside)} `.data` symbol(s) only this TU reads lie outside its window {lo:#x}..{hi:#x} "
                                   f"({', '.join(outside[:3])}): recut the window")
        for nb, side in ((tus[i - 1] if i else None, "previous"), (tus[i + 1] if i + 1 < len(tus) else None, "next")):
            nw = nb.get("data") if nb else None
            if nw and nw[1] > nw[0] and nw[0] < hi and lo < nw[1]:
                out["problems"].append(f"bounds: the `.data` window {lo:#x}..{hi:#x} overlaps {nb['file']}'s {nw[0]:#x}..{nw[1]:#x}")
        for edge in (lo, hi):
            for s in own.by_sec.get(".data", []):
                if s.addr < edge < s.end:
                    out["problems"].append(f"bounds: retail object {s.name} ({s.addr:#x}+{s.size:#x}) straddles the window edge {edge:#x}")
    return out


def foreign_objects(own, objs):
    res = []
    for o in sorted(objs.values(), key=lambda o: (o.sec, o.addr)):
        v, why = own.classify(o.sec, o.addr)
        if v in ("foreign", "foreign?"):
            res.append((o.name, o.sec, v, why, bool(o.real_use)))
    return res


MEASURE_NEXT = (
    (r"literal pool|restart", "python3 tools/consolidate/rel_pool_order.py {tu} --score   # the pool restarts: cut tus.json where it does (tuboundary.rodata_restart)"),
    (r"differs from retail", "python3 tools/consolidate/rel_pool_order.py {tu} --try --score   # then rel_pool_literals.py"),
    (r"no retail symbol of that section is read only", "python3 tools/fzgx/tuboundary.py --module {module} --tu {name}   # the TU map is wrong at that end: neighbour_sharing"),
    (r"^boundary:", "python3 tools/consolidate/tu_split_file.py {tu} FIRST NEW.c   # the cut tuboundary names"),
    (r"straddl|rel_data_split", "python3 tools/consolidate/rel_data_split.py ...   # the command in the finding"),
    (r"ranges are not contiguous", "an asm unit sits inside the TU: make it an `asm` function of the TU (units.json symbol + splits range, `.s` removed, original_assembly.json entry; docs/TU_COLLAPSE.md mpv_umc r720), then rel_hoist_check.py"),
    (r"callee MWCC inlined", "#pragma auto_inline off / -inline on,noauto on the unit, then rel_hoist.py"),
    (r"compiler profile", "python3 tools/consolidate/flagpragma.py / tuversion.py {tu}"),
)


def measured_next(tu, found):
    out = []
    for f in found:
        for rx, cmd in MEASURE_NEXT:
            if re.search(rx, f):
                c = cmd.format(tu=tu, module=tu.split("/")[1], name=Path(tu).name)
                if c not in out:
                    out.append(c)
                break
    return out


def next_tools(tu, r):
    """The commands for the blockers found, in the order to run them."""
    mod_tu = tu
    cmds = []
    b = r["blockers"]
    if "bounds" in b and r.get("neighbour"):
        cmds.append(f"python3 tools/fzgx/tuboundary.py --module {tu.split('/')[1]} --tu {Path(tu).name}   # then tools/consolidate/tu_split_file.py")
    if "window" in b:
        cmds.append(f"tus.json recut of {Path(tu).name} (python3 tools/consolidate/tu_split_file.py {mod_tu} FIRST NEW.c, or edit the window by address)")
    if "profile" in b:
        cmds.append(f"python3 tools/consolidate/flagpragma.py / tuversion.py {mod_tu}   # one profile for all units first")
    if "pool" in b or "strings" in b:
        cmds.append(f"python3 tools/consolidate/rel_pool_literals.py {mod_tu} --retire{' --strings' if 'strings' in b else ''} --check --score --out NEW.c")
    if "scaffold" in b or "aggregate" in b or "views" in b or "foreign" in b or "headertype" in b:
        cmds.append(f"python3 tools/consolidate/rel_hoist_src.py {mod_tu} --extern --static-helpers --check --out NEW.c")
    if "aggregate" in b:
        cmds.append(f"python3 tools/consolidate/rel_import_defs.py {mod_tu} --range SEC:LO-HI --check   # per aggregate listed")
    if "views" in b or "headertype" in b:
        cmds.append(f"config/GFZE01/{tu.split('/')[1]}/typedefs.json + `fzgx headers --module {tu.split('/')[1]} --tu {Path(tu).name} --only SYM --write` (inside flock .fzgx/portable/headers.lock)")
    if not b or set(b) <= {"scaffold"}:
        cmds.append(f"python3 tools/consolidate/rel_bss_order.py {mod_tu} --file NEW.c ; python3 tools/consolidate/rel_hoist.py {mod_tu} --symbols --patch OUT.patch")
    return cmds


def regional_cost(tu, units, reg_text):
    """(markers copied, detail) a hoist of `tu` would add to `<tu>_regional.c`: the device markers of the fragment `rel_hoist.py --prune-regional`
    writes, minus those the existing regional file already carries. (0, '') when the units agree on their regions (nothing is retained)."""
    import contextlib
    import io
    import relmerge
    import rel_hoist
    own = {s for u in units for s in u["symbols"]}
    try:
        with contextlib.redirect_stdout(io.StringIO()):
            _, frags, rtext = relmerge.regional(tu, own, set())
            if frags and rtext:
                rtext = rel_hoist.prune_regional(rtext)
    except SystemExit as exc:      # relmerge exits on a kept function that shares a committed unit, or a partial regional file
        return None, f"relmerge.regional refused: {exc}"
    if not frags:
        return 0, ""
    new, old = device_kinds(rtext), device_kinds(reg_text) if reg_text else Counter()
    added = sum(new.values()) - sum(old.values())
    return max(added, 0), f"{len(frags)} regional unit(s), {sum(new.values())} marker(s) in the fragment, {sum(old.values())} already in the regional file: {dict(new)}"


def analyse_tu(p, tu, args, shared):
    import rel_hoist
    import rel_hoist_src as hs
    from fzgx import tuboundary
    module = tu.split("/")[1]
    path = ROOT / "src" / tu
    text = path.read_text()
    units = [u for u in p.load_units() if u.get("tu") == tu]
    reg = ROOT / "src" / (tu[:-2] + "_regional.c")
    reg_text = reg.read_text() if reg.exists() else ""
    r = {"tu": tu, "units": len(units), "devices": dict(device_kinds(text)), "regional_devices": dict(device_kinds(reg_text)) if reg_text else {}, "blockers": {}}
    r["devices_total"] = sum(r["devices"].values())
    r["removable"] = sum(r["devices"].get(k, 0) for k in REMOVABLE)
    r["steer"] = r["devices_total"] - r["removable"]
    r["status"] = "candidate" if len(units) > 1 else ("one unit" if units else "no block units")
    r["regional_cost"], r["regional_detail"] = 0, ""
    # scaffolding & objects
    t2 = re.sub(r"\b(fn_\d+_[0-9A-Fa-f]+)__\1_(?=\w)", r"\1__", text)
    t2 = re.sub(r"\b(fn_\d+_[0-9A-Fa-f]+)_fzgx_(obj|pad)_", r"\1__fzgx_\2_", t2)
    syms = hs.load_symbols(ROOT / "config/GFZE01" / module / "symbols.txt")
    analysis = hs.analyse(t2, syms, module)
    f = scan_text(text, analysis)
    own = tuboundary.Ownership(p, module, tu)
    bl = r["blockers"]
    if f["alias_names"] or f["owner_macros"] or f["primers"]:
        bl["scaffold"] = f"{f['alias_names']} alias names, {f['owner_macros']} FZGX_OWNER, {f['primers']} `.fzgxpool` primer(s)"
    if f["pool_names"]:
        bl["pool"] = f"{f['pool_names']} `fzgx_pool_*` names " + str(f["pool_kinds"])
    if f["view_conflicts"]:
        bl["views"] = f"{len(f['view_conflicts'])} object(s) with contradictory types, e.g. " + "; ".join(f"{n}: {' vs '.join(t)}" for n, t in f["view_conflicts"][:3])
    if f["header_conflicts"]:
        bl["headertype"] = (f"{len(f['header_conflicts'])} object(s) whose header type differs from the scaffold's, e.g. "
                            + "; ".join(f"{n}: header `{h}` vs `{m}`" for n, h, m in f["header_conflicts"][:3]))
    if f["local_types_dup"]:
        bl["views"] = (bl.get("views", "") + f"; {len(f['local_types_dup'])} block-local view type(s) defined more than once ({', '.join(f['local_types_dup'][:3])})").lstrip("; ")
    if f["aggregate_unknown"] or f["view_only_types"]:
        bl["aggregate"] = (f"{len(f['aggregate_unknown'])} object(s) with no type or initialiser ({', '.join(f['aggregate_unknown'][:3])}), "
                           f"{len(f['view_only_types'])} typed by a view only ({', '.join(f['view_only_types'][:3])})")
    if f["strbase_macros"] or f["pool_strings"]:
        bl["strings"] = f"{f['strbase_macros']} `(base)+(off)` / FZGX_DATA_STR uses, {f['pool_strings']} pool string copies"
    wf = window_findings(p, module, tu, own)
    r["window"] = wf["window"]
    for pr in wf["problems"]:
        kind = pr.split(":", 1)[0]
        bl[kind] = (bl.get(kind, "") + "; " + pr.split(":", 1)[1].strip()).lstrip("; ")
    fo = foreign_objects(own, analysis[0])
    cfg = [x for x in fo if x[2] == "foreign"]
    refs = [x for x in fo if x[2] == "foreign?" and not x[4]]
    r["foreign"] = [list(x) for x in cfg + refs]
    if cfg or refs:
        bl["foreign"] = f"{len(cfg)} object(s) owned by another TU by configuration, {len(refs)} read only by others and not named by this TU's code (rel_hoist_src.py --extern)"
    nb = shared["neighbour"].get(Path(tu).name, [])
    r["neighbour"] = nb
    if nb:
        bl["bounds"] = (bl.get("bounds", "") + "; " + f"{len(nb)} neighbour sharing hit(s): " + nb[0][:160]).lstrip("; ")
    profiles = {rel_hoist.profile_of(units, u) for u in units}
    regions = {tuple(v for v in ("GFZE01", "GFZP01", "GFZJ01") if _matches(u, v)) for u in units}
    if len(profiles) > 1:
        bl["profile"] = f"{len(profiles)} compiler profiles in {len(units)} units"
    elif len(regions) > 1:
        r["regions"] = "units differ by region (a regional fragment is written by rel_hoist.py)"
        r["regional_cost"], r["regional_detail"] = regional_cost(tu, units, reg_text)
    if any(u.get("pool_for") or u.get("own") for u in units):
        bl["profile"] = (bl.get("profile", "") + "; regional pool bindings (`pool_for`/`own`)").lstrip("; ")
    r["net_best"] = None if r["regional_cost"] is None else r["regional_cost"] - r["removable"]
    r["facts"] = {k: f[k] for k in ("objects", "objects_by_sec", "pool_kinds")}
    r["next"] = next_tools(tu, r)
    r["score"] = (len(bl), -r["removable"])
    if args.measure and r["status"] == "candidate":
        r["measure"] = measure(p, tu, module, text)
        r["measured_blockers"] = len([d for d in r["measure"].get("diagnose", []) if not d.startswith(("units differ by region", "(the data"))])
        r["next"] += measured_next(tu, r["measure"].get("diagnose", []))
    return r


def _matches(u, v):
    from fzgx.project import unit_matches
    return unit_matches(u, v)


def measure(p, tu, module, text):
    """The rewrite of rel_hoist_src.py (--extern) compiled as one unit, then rel_hoist.diagnose on it: what the hoist would still report."""
    import rel_hoist
    import rel_hoist_src as hs
    from fzgx import tutrial
    t = re.sub(r"\b(fn_\d+_[0-9A-Fa-f]+)__\1_(?=\w)", r"\1__", text)
    t = re.sub(r"\b(fn_\d+_[0-9A-Fa-f]+)_fzgx_(obj|pad)_", r"\1__fzgx_\2_", t)
    syms = hs.load_symbols(ROOT / "config/GFZE01" / module / "symbols.txt")
    t, _ = hs.pool_strings(t)
    objs, defs, aliases, unsupported, views = hs.analyse(t, syms, module)
    hs.mark_foreign(objs, views, module, tu, auto=True, forced=set(), own=set())
    new, notes, bad = hs.rewrite(t, objs, defs, aliases, syms, True, module, views)
    obj, msg = tutrial.compile_tu(p, tu, text=new)
    if obj is None:
        lines = [l.strip("# ").strip() for l in msg.splitlines()]
        k = next((i for i, l in enumerate(lines) if l.startswith("Error:") or l == "Error:"), None)
        why = []
        if k is not None:
            for l in lines[k + 1:k + 5]:
                if not l or l.startswith(("Too many", "User break")):
                    break
                why.append(l)
        src = next((l for l in lines[(k or 0) - 1::-1] if re.match(r"\d+:", l)), "") if k else ""
        return {"compiles": False, "error": (" ".join(why) or msg.strip()[-120:])[:160] + (f"  [{src[:70]}]" if src else "")}
    try:
        found = rel_hoist.diagnose(p, tu, text=new)
    except ValueError as exc:
        found = [str(exc)]
    return {"compiles": True, "diagnose": [s.split("\n")[0][:220] for s in found]}


def module_tus(p, module, a):
    units = defaultdict(list)
    for u in p.load_units():
        if u.get("tu", "").startswith(f"rel/{module}/"):
            units[u["tu"]].append(u)
    srcdir = ROOT / "src" / "rel" / module
    out = []
    for tu in sorted(units):
        path = srcdir / Path(tu).name
        if not path.exists():
            continue
        t = path.read_text()
        has_dev = MARK in t
        has_scaf = bool(re.search(r"__fzgx_|fzgx_pool_|\.fzgxpool", t))
        if len(units[tu]) > 1 and (has_dev or has_scaf or a.all):
            out.append(tu)
        elif a.all and (has_dev or has_scaf):
            out.append(tu)
    return out


def _n(v, signed=False):
    return "?" if v is None else (f"{v:+d}" if signed else str(v))


def render_md(rows, totals):
    L = ["# rel_diag: hoist candidates", ""]
    L.append(f"{totals['tus']} TU(s), {totals['devices']} device marker(s) in them, {totals['removable']} removable at most by a hoist "
             f"(markers on scaffolding: alias, primer, placeholder, strbase), {totals['steer']} that a hoist does not touch.")
    L.append("")
    L.append("| rank | TU | units | devices | removable (UB) | regional + | net (best) | blockers | first command |")
    L.append("|---|---|---|---|---|---|---|---|---|")
    for n, r in enumerate(rows, 1):
        L.append(f"| {n} | {Path(r['tu']).name} | {r['units']} | {r['devices_total']} | {r['removable']} | "
                 f"{_n(r['regional_cost'])} | {_n(r['net_best'], True)} | {', '.join(r['blockers']) or 'none'} | `{(r['next'] or [''])[0][:90]}` |")
    L.append("")
    for r in rows:
        L.append(f"## {r['tu']}  ({r['status']}, {r['units']} units, window {r.get('window')})")
        L.append(f"- devices {r['devices_total']}: {r['devices']}; removable (upper bound) {r['removable']}; regional file: {r['regional_devices'] or 'none'}")
        if r.get("regional_detail"):
            L.append(f"- a hoist copies {_n(r['regional_cost'])} marker(s) into the regional fragment ({r['regional_detail']}): net at best {_n(r['net_best'], True)}")
        for k, v in r["blockers"].items():
            L.append(f"- blocker `{k}`: {v}")
        for c in r["next"]:
            L.append(f"- next: `{c}`")
        if "measure" in r:
            m = r["measure"]
            L.append(f"- measured: {'compiles' if m['compiles'] else 'does not compile: ' + m['error']}")
            for d in m.get("diagnose", [])[:6]:
                L.append(f"  - {d}")
        L.append("")
    return "\n".join(L) + "\n"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("tus", nargs="*")
    ap.add_argument("--module", default="main_rel")
    ap.add_argument("--all", action="store_true", help="also the TUs that are already one unit but keep scaffolding or devices")
    ap.add_argument("--measure", action="store_true")
    ap.add_argument("--min-devices", type=int, default=0, help="skip the TUs with fewer device markers")
    ap.add_argument("--json")
    ap.add_argument("--md")
    a = ap.parse_args()
    from fzgx import tuboundary
    from fzgx.project import Project
    p = Project()
    tus = a.tus or module_tus(p, a.module, a)
    hits = tuboundary.neighbour_sharing(p, a.module)
    shared = {"neighbour": defaultdict(list)}
    for h in hits:
        for part in h.split(":", 1)[0].split("|"):
            shared["neighbour"][part.strip()].append(h)
    rows = []
    for tu in tus:
        try:
            r = analyse_tu(p, tu, a, shared)
        except Exception as exc:  # one bad TU must not hide the others
            r = {"tu": tu, "units": 0, "devices": {}, "regional_devices": {}, "devices_total": 0, "removable": 0, "steer": 0, "regional_cost": 0, "net_best": 0, "blockers": {"error": repr(exc)[:160]},
                 "next": [], "score": (99, 0), "status": "error"}
        if r["devices_total"] >= a.min_devices:
            rows.append(r)
    rows.sort(key=lambda r: (0 if r["removable"] else 1, len(r["blockers"]) + r.get("measured_blockers", 0), -r["removable"], r["tu"]))
    totals = {"tus": len(rows), "devices": sum(r["devices_total"] for r in rows), "removable": sum(r["removable"] for r in rows), "steer": sum(r["steer"] for r in rows)}
    for n, r in enumerate(rows, 1):
        print(f"{n:2}. {Path(r['tu']).name:24} units {r['units']:2} devices {r['devices_total']:3} removable<= {r['removable']:2} regional+{_n(r['regional_cost'])} net<= {_n(r['net_best'], True)} blockers {len(r['blockers'])}: "
              f"{', '.join(r['blockers']) or 'none'}")
        if "measure" in r:
            m = r["measure"]
            print(f"      measured: {'compiles' if m['compiles'] else 'DOES NOT COMPILE: ' + m['error']}" + (f"; {len(m.get('diagnose', []))} finding(s)" if m["compiles"] else ""))
    print(f"{totals['tus']} TU(s); devices {totals['devices']}, removable at most {totals['removable']}, untouched by a hoist {totals['steer']}")
    if a.json:
        Path(a.json).write_text(json.dumps({"totals": totals, "tus": rows}, indent=1, sort_keys=True, default=str) + "\n")
    if a.md:
        Path(a.md).write_text(render_md(rows, totals))
    return 0


if __name__ == "__main__":
    sys.exit(main())
