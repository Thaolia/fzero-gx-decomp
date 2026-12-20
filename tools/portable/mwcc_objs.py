#!/usr/bin/env python3
"""Prove a source-only change leaves every GFZE01 object byte-identical, without a USA disc image.

  python3 tools/portable/mwcc_objs.py compile OUT [JOBS]   compile every matching C unit into OUT
  python3 tools/portable/mwcc_objs.py compare BEFORE AFTER byte-compare two such trees
  python3 tools/portable/mwcc_objs.py -h | --help          this text (any other argument starting with `-` is a usage error, nothing is created)

`compile` runs MWCC with the flags configure.py gives each unit: the library cflags (main: base +
GC/1.2.5n, RELs: base + -sdata 0 -sdata2 0 + GC/1.3.2), a unit's -O override replacing the -O,
then -lang=c, then the unit's extra_cflags and mw_version. TU blocks compile from
build/GFZE01/gen, so run `python3 configure.py --version GFZE01` first (it regenerates them; it
needs no disc image). Failures go to OUT/failures.json. Compile once before the change and once
after, then `compare`: 0 differing objects means the change cannot alter retail codegen.
"""
import concurrent.futures
import json
import shlex
import subprocess
import sys
from pathlib import Path

BASE = ["-nodefaults", "-proc gekko", "-align powerpc", "-enum int", "-fp hardware",
        "-Cpp_exceptions off", "-O4,p", "-inline auto", '-pragma "cats off"',
        '-pragma "warn_notinlined off"', "-maxerrors 1", "-nosyspath", "-RTTI off",
        "-fp_contract on", "-str reuse", "-multibyte", "-i include", "-i build/GFZE01/include",
        "-DBUILD_VERSION=0", "-DVERSION_GFZE01", "-DNDEBUG=1"]
REL = BASE + ["-sdata 0", "-sdata2 0"]


def flags_for(u):
    base = BASE if u["module"] == "main" else REL
    extra = list(u.get("extra_cflags") or [])
    olevel = [f for f in extra if f.startswith("-O")]
    if olevel:
        base = [olevel[-1] if f.startswith("-O") else f for f in base]
    out = []
    for f in base + ["-lang=c"] + [f for f in extra if not f.startswith("-O")]:
        out += shlex.split(f)
    return out


def source_for(u):
    if u.get("compile_source"):
        return Path("src") / u["compile_source"]
    if u.get("tu"):
        return Path("build/GFZE01/gen") / u["source"]
    return Path("src") / u["source"]


def compile_unit(u, out):
    mw = u.get("mw_version") or ("GC/1.2.5n" if u["module"] == "main" else "GC/1.3.2")
    src = source_for(u)
    outdir = out / u["module"] / Path(u["source"]).parent
    outdir.mkdir(parents=True, exist_ok=True)
    cmd = ["build/tools/wibo", f"build/compilers/{mw}/mwcceppc.exe", *flags_for(u),
           "-c", str(src), "-o", str(outdir)]
    p = subprocess.run(cmd, capture_output=True, text=True, errors="replace")
    ok = p.returncode == 0 and (outdir / (src.stem + ".o")).exists()
    return u["module"] + "/" + u["source"], ok, (p.stdout + p.stderr)[-2000:]


def compile_all(out, jobs):
    units = [u for u in json.loads(Path("config/GFZE01/units.json").read_text())
             if not u.get("asm") and u.get("status") == "matching"
             and "GFZE01" in u.get("matching_for", ["GFZE01"])]
    failures = {}
    with concurrent.futures.ThreadPoolExecutor(jobs) as pool:
        for n, (name, ok, log) in enumerate(pool.map(lambda u: compile_unit(u, out), units), 1):
            if not ok:
                failures[name] = log
            if n % 500 == 0:
                print(f"{n}/{len(units)}", file=sys.stderr)
    (out / "failures.json").write_text(json.dumps(failures, indent=1))
    print(f"{len(units)} units, {len(failures)} failed")
    for name in sorted(failures):
        print("failed:", name)


def compare(before, after):
    a = {p.relative_to(before) for p in before.rglob("*.o")}
    b = {p.relative_to(after) for p in after.rglob("*.o")}
    diff = sorted(p for p in a & b if (before / p).read_bytes() != (after / p).read_bytes())
    print(f"before {len(a)}  after {len(b)}  common {len(a & b)}  differing {len(diff)}")
    for p in sorted(a - b)[:20]:
        print("only before:", p)
    for p in sorted(b - a)[:20]:
        print("only after:", p)
    for p in diff[:40]:
        print("differs:", p)
    return 1 if diff or a != b else 0


def main():
    args = sys.argv[1:]
    if any(x in ("-h", "--help") for x in args):
        print(__doc__)
        return
    # a directory argument that starts with `-` is a mistyped option (`compile --help` once created a directory of that name)
    bad = [x for x in args if x.startswith("-")]
    if bad:
        raise SystemExit("mwcc_objs: unknown option %s (directories may not start with '-'; -h prints the usage)" % bad[0])
    if not Path("config/GFZE01/units.json").exists():
        raise SystemExit("run from the decomp root")
    if len(args) >= 2 and args[0] == "compile":
        jobs = int(args[2]) if len(args) > 2 else 16
        compile_all(Path(args[1]).resolve(), jobs)
    elif len(args) == 3 and args[0] == "compare":
        sys.exit(compare(Path(args[1]), Path(args[2])))
    else:
        raise SystemExit(__doc__)


if __name__ == "__main__":
    main()
