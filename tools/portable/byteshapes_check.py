#!/usr/bin/env python3
"""Runs blobword_audit.py and byteorder_audit.py on tools/portable/byteshapes_fixture.c and compares the rows with
tools/portable/byteshapes_expected.txt (class 13, byte tables read as words; r780).

The fixture is outside src/ and include/ and is not a unit of the build: the audits read it only through `--files`.
Expected file: one row per line, `TOOL CHECK NAME` (NAME = the function of the row, or the object when the row has none:
W-float, B-bytes); blank lines and `#` comments are ignored. The check passes when the set of rows is exactly the
expected one: a MISSING row is a shape no audit follows any more, an EXTRA row is a false positive on a negative shape
(`fx_nNN_*` / `fx_nN_*` objects).

  python3 tools/portable/byteshapes_check.py [--show]        (from the repository root; exit 0 = identical, 1 = differs)
"""
import json
import subprocess
import sys
if __name__ == "__main__":      # r10: an audit that ignored --help ran in full (a __main__ block: not in the cache digest)
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__ or "usage: see the header of %s" % sys.argv[0])
        sys.exit(0)
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
FIXTURE = "tools/portable/byteshapes_fixture.c"
EXPECTED = HERE / "byteshapes_expected.txt"


def run(cmd, out):
    r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
    if r.returncode != 0:
        sys.exit(f"{' '.join(cmd)} failed:\n{r.stdout[-2000:]}\n{r.stderr[-2000:]}")
    return json.loads(Path(out).read_text())


def rows():
    got = set()
    with tempfile.TemporaryDirectory() as d:
        bw = run([sys.executable, "tools/portable/blobword_audit.py", "--all", "--json", f"{d}/bw.json", "--files", FIXTURE],
                 f"{d}/bw.json")
        bo = run([sys.executable, "tools/portable/byteorder_audit.py", "--no-scan-cache", "--json", f"{d}/bo.json",
                  "--files", FIXTURE], f"{d}/bo.json")
    for r in bw:
        got.add(("blobword", r["check"], r.get("func") or r["object"]))
    for r in bo["findings"]:
        got.add(("byteorder", r["check"], r["symbol"]))
    return got


def main():
    want = set()
    for ln in EXPECTED.read_text().splitlines():
        ln = ln.split("#")[0].strip()
        if ln:
            t = ln.split()
            want.add((t[0], t[1], t[2]))
    got = rows()
    if "--show" in sys.argv:
        for t in sorted(got):
            print(" ".join(t))
    for t in sorted(want - got):
        print("MISSING", *t)
    for t in sorted(got - want):
        print("EXTRA  ", *t)
    print(f"{len(got)} rows, {len(want)} expected: " + ("identical" if got == want else "DIFFERENT"))
    return 0 if got == want else 1


if __name__ == "__main__":
    sys.exit(main())
