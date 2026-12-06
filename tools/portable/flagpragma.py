#!/usr/bin/env python3
"""Carry the flags of a unit that differ from its TU's as pragmas in the unit's blocks (the `flags` bucket of tumatch.py).

  python3 tools/portable/flagpragma.py rel/<module>/<tu>.c [--json TUMATCH.json | --fn F1,F2 | --all] [--write]
  python3 tools/portable/flagpragma.py rel/<module>/<tu>.c ... --check

tumatch compiles a TU with the flags of its FIRST unit; a unit with other flags (`-use_lmw_stmw on`, `-inline`, `-O`) matches
alone but not inside the TU. The mixed flags of a TU are carried by pragmas, which the unit's own compile (the flag already
set) takes as a no-op. Only the mappings measured on MWCC 1.3.2 (movie_module, 2026-12) are encoded (the table is
tools/fzgx/flagcarry.py, shared with `fzgx tu-collapse`, which writes the same pragmas when it collapses a TU whose units differ by flags):

  unit differs from the TU base            pragma around the unit's blocks (reset at the end of its last block)
  -use_lmw_stmw on / off                   use_lmw_stmw on / off
  -fp_contract on / off                    fp_contract on / off
  -pool on / off                           pool_data on / off
  -inline auto  vs  -inline on,noauto      auto_inline on / off
  -O4,s           (base -O4,p)             optimize_for_size on
  -O2             (base -O4,p)             optimization_level 2 + scheduling off (-O2 has no instruction scheduler)
  no -opt         (base -opt level=2)      optimization_level 4
  -sdata 8 / mw_version                    NOT a pragma: reported (a spurious -sdata 8 is a units.json flag to normalise after
                                           --check proves the objects equal; a compiler version cannot be carried: the TU mixes
                                           compilers and does not belong to one retail TU as mapped)

--check compares, for every unit of the TU whose generated text differs between git HEAD and the working tree, the object of
the HEAD text with the object of the new text, both compiled with the unit's own flags (what the link builds): 0 must differ.
(--sdata0: the same for a unit compiled with and without `-sdata 8 -sdata2 8`.)
"""
import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools/portable"))
import tumatch as T  # noqa: E402
from fzgx import tufile  # noqa: E402
from fzgx.flagcarry import carry  # noqa: E402  (the table is shared with `fzgx tu-collapse`)
from fzgx.project import Project  # noqa: E402


def compile_text(text, u, flags, tag, work):
    d = work / tag
    d.mkdir(parents=True, exist_ok=True)
    src = d / Path(u["source"]).name
    src.write_text(text)
    obj = d / (src.stem + ".o")
    ok, msg = T.compile_obj(u["mw"], flags, src, obj)
    return obj.read_bytes() if ok else ("FAIL", msg)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("tu", nargs="+")
    ap.add_argument("--json", help="a tumatch --json result: the units of the functions with a `flagdelta`")
    ap.add_argument("--fn", help="comma-separated functions whose units are carried")
    ap.add_argument("--all", action="store_true", help="every unit whose flags differ from the TU's")
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--sdata0", action="store_true")
    ap.add_argument("--work", default=str(ROOT / ".fzgx/portable/flagpragma"))
    a = ap.parse_args()
    p = Project()
    tus = T.enumerate_tus(p, [])
    work = Path(a.work)
    bad = 0
    for tu in a.tu:
        tu = tu.removeprefix("src/")
        info = tus[tu]
        path = Path(info["path"])
        if a.check:
            old = subprocess.run(["git", "show", f"HEAD:src/{tu}"], cwd=ROOT, text=True, capture_output=True, check=True).stdout
            tf0, tf1 = tufile.parse(old), tufile.parse(path.read_text())
            n = 0
            for u in info["units"]:
                if a.sdata0:
                    f2 = re.sub(r"-sdata 8 -sdata2 8 ?", "", u["flags"])
                    if f2 == u["flags"]:
                        continue
                    x = compile_text(tufile.units_gen_text(tf0, u["symbols"]), u, u["flags"], "a", work)
                    y = compile_text(tufile.units_gen_text(tf0, u["symbols"]), u, f2, "b", work)
                else:
                    t0, t1 = tufile.units_gen_text(tf0, u["symbols"]), tufile.units_gen_text(tf1, u["symbols"])
                    if t0 == t1:
                        continue
                    x, y = compile_text(t0, u, u["flags"], "a", work), compile_text(t1, u, u["flags"], "b", work)
                n += 1
                same = x == y and not isinstance(x, tuple)
                bad += not same
                print(f"{tu}:{u['symbols'][0]} {'SAME' if same else 'DIFFER'}")
            print(f"{tu}: {n} units compared")
            continue
        want = set()
        if a.fn:
            want |= set(a.fn.split(","))
        if a.json:
            r = json.loads(Path(a.json).read_text())["tus"].get(tu, {})
            want |= {fn for fn, f in r.get("funcs", {}).items() if f.get("flagdelta")}
        lines = path.read_text().split("\n")
        edits = []
        for u in info["units"]:
            if not (a.all or set(u["symbols"]) & want):
                continue
            before, after, notes = carry(info["base"][1], u["flags"])
            if u["mw"] != info["base"][0]:
                notes.append(f"mw {u['mw']} (TU {info['base'][0]}): cannot be carried")
            for n in notes:
                print(f"{tu}:{u['symbols'][0]}: {n}")
            if before:
                edits.append((u["symbols"][0], u["symbols"][-1], before, after))
                print(f"{tu}:{u['symbols'][0]}..{u['symbols'][-1]}: {'; '.join(before)}")
        if a.write and edits:
            out = []
            for ln in lines:
                for _, last, _, after in edits:
                    if ln == f"/* fzgx:end {last} */":
                        out += after
                out.append(ln)
                for first, _, before, _ in edits:
                    if ln == f"/* fzgx:begin {first} */" or ln.startswith(f"/* fzgx:begin {first} "):
                        out += before
            path.write_text("\n".join(out))
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
