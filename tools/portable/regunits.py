#!/usr/bin/env python3
"""Write the PAL/JP fragment units of a regional TU as standalone C files (what configure.py compiles).

  python3 tools/portable/regunits.py OUTDIR VERSION src/rel/<module>/<tu>_regional.c

A *_regional.c file is a collection of blocks that each carry their own prologue (`noprologue`), so
it is not one compilable file: the build compiles each fragment of config/GFZE01/regional_fragments.json
(the blocks of one retail split range) as its own object. This prints one OUTDIR path per fragment
whose `matching_for` contains VERSION (GFZP01 or GFZJ01).
"""
import functools
import hashlib
import json
import re
import sys
if __name__ == "__main__":      # r10: an audit that ignored --help ran in full (a __main__ block: not in the cache digest)
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__ or "usage: see the header of %s" % sys.argv[0])
        sys.exit(0)
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
from fzgx import tufile  # noqa: E402


ROOT = Path(__file__).resolve().parents[2]
# the directories the tools write fragment units to (this module, gccsweep.py, linkcheck.py): <dir>/<VERSION>/<tu stem>__<source>.c
UNIT_PATH = re.compile(r"(?:^|/)\.fzgx/portable/(?:regfrag|gccsweep_frag|linkcheck_frag)/GFZ[PJ]01/(?P<name>[^/]+\.c)$")


@functools.lru_cache(maxsize=1)
def _names():
    """{(VERSION, unit file name): (tu path under src/, symbols)} of every fragment unit that regunits writes (`compile_source` ones are
    plain files of src/ and need no mapping). The units of a version are written under <dir>/<VERSION>/, so the name
    `<tu stem>__<source basename>` must be unique within a version only (asserted here): a PAL and a JP fragment of one TU share it
    with different symbols (18 names since the JP second pass, when a name-only table stopped every regional audit). A name never
    belongs to two TUs, in any versions (asserted too: unit_tu relies on it)."""
    out, tus = {}, {}
    for u in json.loads((ROOT / "config/GFZE01/regional_fragments.json").read_text()):
        if u.get("compile_source") or not u.get("tu"):
            continue
        name = Path(u["tu"]).stem + "__" + Path(u["source"]).name
        if tus.setdefault(name, u["tu"]) != u["tu"]:
            raise SystemExit(f"regunits: the unit file name {name} belongs to two TUs")
        for ver in u["matching_for"]:
            if out.setdefault((ver, name), (u["tu"], tuple(u["symbols"]))) != (u["tu"], tuple(u["symbols"])):
                raise SystemExit(f"regunits: two {ver} fragments write the unit file name {name}")
    return out


def unit_entry(path):
    """(tu path under src/, symbols) of the fragment unit file `path` (<dir>/<VERSION>/<name>), or None."""
    p = Path(path)
    return _names().get((p.parent.name, p.name))


def unit_tu(path):
    """The `*_regional.c` file (relative to the repository, `src/rel/...`) a generated fragment unit was cut from, or None when
    `path` is not such a unit. This is the stable name of a row found in a unit: the line numbers are the unit's, the file, the
    function and the finding identify it the same way on every run and for both regions (a triage file names the TU). The version
    of the path does not have to be the fragment's: linkcheck.regional_name asks for a JP unit under GFZP01."""
    path = str(path).replace("\\", "/")
    if not UNIT_PATH.search(path):
        return None
    hit = unit_entry(path)
    if hit is None:
        hit = next((v for (_, name), v in _names().items() if name == Path(path).name), None)
    return "src/" + hit[0] if hit else None


def dedupe_units(paths):
    """The units of `paths` without a later one whose text equals an earlier one's (a block both PAL and JP compile): a row of
    the audits depends on the text only (they parse under GFZE01's defines), so the second copy would repeat every row."""
    seen, out = set(), []
    for p in paths:
        h = hashlib.sha1(Path(p).read_bytes()).hexdigest()
        if h not in seen:
            seen.add(h)
            out.append(p)
    return out


def all_units(ver, root=Path(".fzgx/portable/regfrag")):
    """Every fragment unit of VERSION written under root/VERSION (r330: the audits' `--regional`, tools/portable/_clang.py), plus the
    `compile_source` files (rel/<module>/regional/*.c, plain compilable C). Returns paths relative to the working directory."""
    frags = json.loads(Path("config/GFZE01/regional_fragments.json").read_text())
    out = root / ver
    out.mkdir(parents=True, exist_ok=True)
    made, parsed = [], {}
    for u in frags:
        if ver not in u["matching_for"]:
            continue
        if u.get("compile_source"):
            made.append("src/" + u["compile_source"])
            continue
        tu = u.get("tu")
        if tu is None:
            made.append("src/" + u["source"])   # a whole-file fragment (src/<dir>/regional/*.c), plain compilable C
            continue
        if tu not in parsed:
            parsed[tu] = tufile.parse(Path("src", tu).read_text())
        dst = out / (Path(tu).stem + "__" + Path(u["source"]).name)
        text = tufile.units_gen_text(parsed[tu], u["symbols"])
        if not dst.exists() or dst.read_text() != text:
            dst.write_text(text)
        made.append(str(dst))
    return made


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
