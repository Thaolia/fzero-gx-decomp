#!/usr/bin/env python3
"""Census of retail data objects that the port links as more than one storage (M-043, R2).

The matching build gives every split function its own copy of the retail object it touches
(`fn_X__fzgx_obj_lbl_M_SEC_ADDR`, `lbl_M_SEC_ADDR__fzgx_offset_N`, `fn_X__lbl_M_SEC_ADDR`) and binds the copy to the retail
address in the object (the unit's `pool` mapping). Any other compiler links each copy as storage of its own, so state written
through one copy is not seen through another. `scaffold_alias.py` turns safe copies into views of their owner outside MWCC;
this tool measures what is left, from the objects GCC really produces (`nm` of the port's compile of every source, the
linkcheck cache), so it also sees copies that the name pattern or the source scan cannot (a retail object renamed in
symbols.txt, a copy produced by a macro):

  storage   a defined data symbol (global, local, or -fcommon: one per name) of a source that is
              - the retail object itself (its name in symbols.txt),
              - a name `scaffold_alias.is_copy` accepts, or
              - bound to a retail object by a unit's `pool` mapping in units.json.
  split     a retail object with two or more storages once the sources are linked together.

Run from the decomp root (the tree to measure; a work copy for a patched tree):

  python3 tools/portable/splitobj_census.py [--jobs N] [--json OUT.json] [--md OUT.md] [--rows] [--aliasjson dry.json]

--aliasjson joins a `scaffold_alias.py --json` report: every remaining copy storage then carries the verdict and refusal
reason of its definition. First run compiles the sources not in .fzgx/portable/linkcheck_cache (that cache is shared with
linkcheck.py and keyed by content); a warm cache takes a minute.
"""
import collections
import json
import os
import re
import subprocess
import sys
if __name__ == "__main__":      # r10: an audit that ignored --help ran in full (a __main__ block: not in the cache digest)
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__ or "usage: see the header of %s" % sys.argv[0])
        sys.exit(0)
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
import linkcheck  # noqa: E402
import scaffold_alias as sa  # noqa: E402

DATA_TYPES = set("bBdDrRsSgGC")
COMMON = "C"


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


def object_data(path):
    """[(name, nm type, size)] of the defined data symbols of one object, locals included."""
    out = subprocess.run([linkcheck.NM, "-P", "-S", str(path)], capture_output=True, text=True).stdout
    rows = []
    for line in out.splitlines():
        p = line.split()
        if len(p) >= 3 and p[1] in DATA_TYPES and not p[0].startswith(("$", ".")):
            rows.append((p[0], p[1], int(p[3], 16) if len(p) >= 4 else 0))
    return rows


def main():
    root = linkcheck.ROOT
    port = linkcheck.port_dir(opt("--port"))
    if port is None:
        raise SystemExit("splitobj_census: the port checkout is missing (.fzgx/portable/port, FZGX_PORT or --port)")
    probe = linkcheck.load_probe_build(port)
    nproc = int(opt("--jobs", "2"))
    scan = linkcheck.Scan(root, "GFZE01", port, probe, nproc, linkcheck.gcc_identity())
    table = sa.retail_symbols()
    names, _sections = sa.pool_bindings()
    retail = {}                       # retail name -> (module, section, start, size, config directory)
    for (mod, sec), objs in table.items():
        for start, size, name, cfg in objs:
            retail[name] = (mod, sec, start, size, cfg)

    storages = collections.defaultdict(dict)    # retail object -> {(name, file or ""): record}
    for f, res in scan.res.items():
        if not res["ok"] or f.startswith("frag/"):
            continue
        src = "src/" + f
        obj = linkcheck.cache_obj(scan.keys[f])
        if not obj.exists():
            continue
        for name, kind, size in object_data(obj):
            owner, via = None, None
            if name in retail:
                owner, via = name, "retail"
            elif (src, name) in names and names[(src, name)][0] in retail:
                owner, via = names[(src, name)][0], "pool"
            elif sa.is_copy(name):
                mod, sec, addr = sa.copy_address(name)
                hits = sa.owner_of(table, mod, sec, addr)
                if len(hits) == 1:
                    owner, via = hits[0][2], "name"
            if owner is None:
                continue
            local = kind.islower()
            key = (name, "" if (kind == COMMON or not local) else src)
            storages[owner].setdefault(key, {"name": name, "file": src, "via": via, "kind": kind, "size": size})

    alias = {}
    if opt("--aliasjson"):
        for r in json.loads(Path(opt("--aliasjson")).read_text())["rows"]:
            alias[(r["file"], r["name"])] = (r["verdict"], r["reason"])

    split = {}
    for owner, st in storages.items():
        if len(st) < 2:
            continue
        mod, sec, start, size, cfg = retail[owner]
        rows = []
        for rec in sorted(st.values(), key=lambda r: (r["via"] != "retail", r["file"], r["name"])):
            v = alias.get((rec["file"], rec["name"]))
            rows.append({**rec, "verdict": v[0] if v else None, "reason": v[1] if v else None})
        split[owner] = {"module": mod, "section": sec, "address": f"0x{start:X}", "size": f"0x{size:X}",
                        "dir": cfg,
                        "storages": rows}

    by_dir = collections.Counter(s["dir"] for s in split.values())
    by_file = collections.Counter(r["file"] for s in split.values() for r in s["storages"] if r["via"] != "retail")
    extra = sum(len(s["storages"]) - 1 for s in split.values())
    print(f"splitobj_census: {len(scan.res)} sources, {len(split)} retail objects with 2+ storages, {extra} storages beyond the first; "
          f"by module {dict(sorted(by_dir.items()))}")
    if "--rows" in sys.argv:
        for owner, s in sorted(split.items(), key=lambda kv: (kv[1]["dir"], kv[1]["section"], int(kv[1]["address"], 16))):
            print(f"{s['dir']} {owner} ({s['section']} {s['size']}): " + ", ".join(
                f"{r['name']}@{Path(r['file']).name}" + (f"[{r['reason'] or r['verdict']}]" if r["verdict"] else "")
                for r in s["storages"]))
    report = {"sources": len(scan.res), "split_objects": len(split), "extra_storages": extra, "by_module": dict(by_dir),
              "by_file": dict(by_file), "objects": split}
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(report, indent=1) + "\n")
    if opt("--md"):
        md = [f"# splitobj_census: {len(split)} retail objects with 2+ storages", "",
              "| module | retail object | section | size | storages (name @ file) |", "|---|---|---|---|---|"]
        for owner, s in sorted(split.items(), key=lambda kv: (kv[1]["dir"], kv[1]["section"], int(kv[1]["address"], 16))):
            md.append(f"| {s['dir']} | `{owner}` | {s['section']} | {s['size']} | " + "; ".join(
                f"`{r['name']}` @ {r['file']}" + (f" ({r['reason'] or r['verdict']})" if r["verdict"] else "")
                for r in s["storages"]) + " |")
        Path(opt("--md")).write_text("\n".join(md) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
