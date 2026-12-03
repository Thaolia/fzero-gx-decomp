#!/usr/bin/env python3
"""Write the PAL/JP fragment units of a regional TU as standalone C files (what configure.py compiles).

  python3 tools/portable/regunits.py OUTDIR VERSION src/rel/<module>/<tu>_regional.c

A *_regional.c file is a collection of blocks that each carry their own prologue (`noprologue`), so
it is not one compilable file: the build compiles each fragment of config/GFZE01/regional_fragments.json
(the blocks of one retail split range) as its own object. This prints one OUTDIR path per fragment
whose `matching_for` contains VERSION (GFZP01 or GFZJ01).
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
from fzgx import tufile  # noqa: E402


def main():
    out, ver, path = Path(sys.argv[1]), sys.argv[2], sys.argv[3]
    tu = path.removeprefix("src/")
    frags = json.loads(Path("config/GFZE01/regional_fragments.json").read_text())
    tf = tufile.parse(Path(path).read_text())
    out.mkdir(parents=True, exist_ok=True)
    for u in frags:
        if u.get("tu") != tu or ver not in u["matching_for"]:
            continue
        dst = out / (Path(path).stem + "__" + Path(u["source"]).name)
        dst.write_text(tufile.units_gen_text(tf, u["symbols"]))
        print(dst)


if __name__ == "__main__":
    main()
