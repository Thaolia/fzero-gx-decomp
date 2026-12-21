#!/usr/bin/env python3
"""versionsize_audit.py: data objects of dol/data whose HOST size differs between USA and PAL (M-168).

  python3 tools/portable/versionsize_audit.py [--jobs N] [--json OUT]

The Switch port links PAL from the PAL compile files plus the USA objects the PAL build does not compile (the "USA fallback" members), and it builds
those members with the USA defines. A data object whose size depends on the version (a type of a header with a VERSION_GFZP01 arm: GXData is 0xB8 bytes
longer in PAL) is then the USA size under PAL code that stores to the PAL size: the stores run past the object onto the next one (M-168: gxData, 0x500
instead of 0x5B8, put the viewport far value over lbl_801A66CC). The tool compiles every src/dol/data/*.c for GFZE01 and GFZP01 with the port's flags
(portflags.py, devkitA64) and lists each global whose size differs. A row is covered when `versionsize_known.json` names a PAL compile file that
defines the symbol under PAL (`#if defined(VERSION_GFZP01) && !defined(__MWERKS__)`); that file is compiled for PAL and must define it with PAL's size.
Exit 1 when a differing object has no covering definition. Reads only this tree; scratch files under $TMPDIR.
"""
import argparse
import concurrent.futures
import glob
import json
import os
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
KNOWN = os.path.join(HERE, "versionsize_known.json")
DEVKIT = os.environ.get("DEVKITA64", "/opt/devkitpro/devkitA64") + "/bin/aarch64-none-elf-"


def flags(version):
    r = subprocess.run([sys.executable, os.path.join(HERE, "portflags.py"), "--shell", "--version", version], capture_output=True, text=True, check=True)
    return r.stdout.strip()


def symbol_sizes(version, fl, src):
    """{symbol: size} of the global data/bss/common symbols of one compile; None when it does not compile."""
    with tempfile.TemporaryDirectory() as tmp:
        obj = os.path.join(tmp, "o.o")
        cmd = "%sgcc %s -I include -I src -I build/%s/include -c -o %s %s" % (DEVKIT, fl, version, obj, src)
        if subprocess.run(cmd, shell=True, cwd=ROOT, capture_output=True).returncode != 0:
            return None
        out = subprocess.run([DEVKIT + "nm", "-S", obj], capture_output=True, text=True).stdout
    res = {}
    for line in out.splitlines():
        p = line.split()
        if len(p) == 4 and p[2] in "BbCcDdRr":
            res[p[3]] = int(p[1], 16)
    return res


def both(args):
    src, fls = args
    return src, symbol_sizes("GFZE01", fls["GFZE01"], src), symbol_sizes("GFZP01", fls["GFZP01"], src)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0], formatter_class=argparse.RawDescriptionHelpFormatter, epilog=__doc__)
    ap.add_argument("--jobs", type=int, default=os.cpu_count() or 4)
    ap.add_argument("--json")
    a = ap.parse_args()
    fls = {v: flags(v) for v in ("GFZE01", "GFZP01")}
    known = json.load(open(KNOWN)) if os.path.exists(KNOWN) else {}
    files = sorted(os.path.relpath(f, ROOT) for f in glob.glob(os.path.join(ROOT, "src/dol/data/*.c")))
    rows, failed = [], []
    with concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
        for src, usa, pal in ex.map(both, [(f, fls) for f in files]):
            if usa is None or pal is None:
                failed.append(src)
                continue
            for sym in sorted(set(usa) & set(pal)):
                if usa[sym] != pal[sym]:
                    rows.append({"file": src, "symbol": sym, "usa": usa[sym], "pal": pal[sym]})
    bad = 0
    for r in rows:
        definer = known.get(r["symbol"])
        got = symbol_sizes("GFZP01", fls["GFZP01"], definer) if definer else None
        r["covered_by"] = definer if got and got.get(r["symbol"]) == r["pal"] else None
        if not r["covered_by"]:
            bad += 1
        print("%s  %-24s USA 0x%x  PAL 0x%x  %s" % ("ok  " if r["covered_by"] else "OPEN", r["symbol"], r["usa"], r["pal"],
                                                    ("defined for PAL in " + r["covered_by"]) if r["covered_by"] else "no PAL definition of that size (%s)" % r["file"]))
    for f in failed:
        print("does not compile: " + f)
    print("versionsize_audit: %d file(s), %d object(s) differ, %d open, %d not compiled" % (len(files), len(rows), bad, len(failed)))
    if a.json:
        json.dump({"rows": rows, "failed": failed}, open(a.json, "w"), indent=1)
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
