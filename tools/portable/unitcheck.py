#!/usr/bin/env python3
"""Compile the MWCC units of the given source files and byte-compare them with a baseline.

  python3 tools/portable/unitcheck.py src/rel/main_rel/archive.c [more.c ...]

Run from the repository root. The baseline is every MWCC object of a known-good tree
(`python3 tools/portable/mwcc_objs.py compile .fzgx/portable/mwcc_base` on a clean committed
HEAD); `--base DIR` or FZGX_MWCC_BASE selects another one. Serialised by an exclusive lock
(configure.py regenerates the shared build/GFZE01/gen tree; FZGX_UNITCHECK_LOCK overrides the
lock file). Prints DIFF/FAIL per object with the first differing disassembly lines, then
"N units checked, M differ or fail". Exit 0 only if every object is byte-identical.
A source with no unit (a header-only change, a regional-only file) checks 0 units: use
tools/portable/regcheck.py for PAL/JP fragments.
Only the checked files' generated block units are rewritten (tools/fzgx/tufile.py) and the units
compile in parallel; `--configure` runs the whole configure.py first, as it did before (needed when
units.json, splits or the build tree changed, and done anyway when build/GFZE01/include is missing).
"""
import fcntl
import json
import os
import subprocess
import sys
if __name__ == "__main__":      # r10: an audit that ignored --help ran in full (a __main__ block: not in the cache digest)
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__ or "usage: see the header of %s" % sys.argv[0])
        sys.exit(0)
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mwcc_objs  # noqa: E402

STATE = Path(".fzgx/portable")


def main():
    args = sys.argv[1:]
    base = Path(os.environ.get("FZGX_MWCC_BASE", STATE / "mwcc_base"))
    if args[:1] == ["--base"]:
        base, args = Path(args[1]), args[2:]
    configure = "--configure" in args
    args = [a for a in args if a != "--configure"]
    files = [str(Path(f).resolve().relative_to(Path.cwd().resolve()) if Path(f).is_absolute() else Path(f))
             .removeprefix("src/") for f in args]
    if not files:
        sys.exit(__doc__)
    if not base.is_dir():
        sys.exit(f"no baseline at {base}: run `python3 tools/portable/mwcc_objs.py compile {base}` "
                 "on a clean committed tree first")
    STATE.mkdir(parents=True, exist_ok=True)
    lock = Path(os.environ.get("FZGX_UNITCHECK_LOCK", STATE / "unitcheck.lock"))
    out = STATE / "unitcheck_out"
    with open(lock, "w") as lk:
        fcntl.flock(lk, fcntl.LOCK_EX)
        full = configure or not Path("build/GFZE01/include").is_dir()
        if full:
            subprocess.run(["python3", "configure.py", "--version", "GFZE01"], check=True,
                           stdout=subprocess.DEVNULL)
        units = [u for u in json.loads(Path("config/GFZE01/units.json").read_text())
                 if not u.get("asm") and u.get("status") == "matching"
                 and "GFZE01" in u.get("matching_for", ["GFZE01"])
                 and any((u.get("tu") or u.get("compile_source") or u["source"]) == f
                         or u["source"].startswith(f[:-2] + "/") or u["source"] == f
                         for f in files)]
        if not full:
            # only the checked files' block units: configure.py regenerates every unit of the
            # project (~20 s) for what is a splice of one TU file's prologue and blocks
            sys.path.insert(0, "tools")
            from fzgx.project import Project
            from fzgx import tufile
            proj, cache = Project("GFZE01"), {}
            for u in units:
                if u.get("tu"):
                    tf = cache.get(u["tu"]) or cache.setdefault(u["tu"], tufile.load(proj, u["tu"]))
                    tufile.write_gen(proj, u, tf)
        from concurrent.futures import ThreadPoolExecutor
        with ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as pool:
            compiled = list(pool.map(lambda u: (u, mwcc_objs.compile_unit(u, out)), units))
        bad = 0
        for u, (name, ok, log) in compiled:
            rel = Path(u["module"]) / Path(u["source"]).with_suffix(".o")
            if not ok:
                print("FAIL", name, log[-800:])
                bad += 1
                continue
            a, b = base / rel, out / rel
            if a.exists() and a.read_bytes() == b.read_bytes():
                continue
            bad += 1
            print("DIFF", rel)
            for o, s in ((a, "base.s"), (b, "new.s")):
                subprocess.run(["build/tools/dtk", "elf", "disasm", str(o), str(out / s)],
                               stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            d = subprocess.run(["diff", str(out / "base.s"), str(out / "new.s")],
                               capture_output=True, text=True).stdout
            print("\n".join(d.splitlines()[:30]))
        print(f"{len(units)} units checked, {bad} differ or fail")
        sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
