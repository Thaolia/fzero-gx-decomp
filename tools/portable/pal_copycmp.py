#!/usr/bin/env python3
"""Which retail is the text of a regional copy? (`summary.differs_on_copy` of pal_differs, r940)

  python3 tools/portable/pal_copycmp.py [--build-root MAIN/build] [--arms] [--json OUT] [FUNCTION ...]
  python3 tools/portable/pal_copycmp.py --selftest

A block of a regional file that no unit lists is linked by the port and was never compared with retail: MWCC does not build it. This
compiles each such file whole with MWCC and the PAL defines and counts the words that differ from the PAL and from the USA retail
function (relocation fields masked). `d_usa=0` with `d_pal>0` is USA text running on PAL. `--arms` also enables the host arms that
test a version (`__MWERKS__` is taken out of the preprocessor lines that name VERSION): `d_pal=0` then says the PAL arm IS the retail
function; a file whose arms need host-only declarations does not compile that way and prints COMPILE FAIL. Masked words say nothing
about relocation targets or data, so a 0 is a proof of the code only. Default functions: the on-copy rows of docs/pal_differs.json
without a triage verdict. Needs the retail split objects of both versions (--build-root) and the compilers. Run from the decomp root;
writes only under $TMPDIR (and one temporary source beside the file with --arms, removed again).
"""
import argparse
import difflib
import json
import os
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent
sys.path.insert(0, str(HERE.parent))
sys.path.insert(0, str(HERE))
from fzgx import poolfix  # noqa: E402
import mwcc_objs  # noqa: E402


def arm_text(text):
    """The text with its version arms on for MWCC: `__MWERKS__` is false in the preprocessor lines that test VERSION."""
    out = []
    for line in text.split("\n"):
        if re.match(r"\s*#\s*(if|elif)\b", line) and "VERSION" in line:
            line = re.sub(r"!\s*defined\s*\(\s*__MWERKS__\s*\)", "1", line)
            line = re.sub(r"defined\s*\(\s*__MWERKS__\s*\)", "0", line)
        out.append(line)
    return "\n".join(out).replace("__attribute__((weak))", "")


def differing(a, b):
    """Words that differ after alignment (an inserted or deleted word counts one)."""
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    return sum(max(i2 - i1, j2 - j1) for tag, i1, i2, j1, j2 in sm.get_opcodes() if tag != "equal")


def words(obj, name):
    elf = poolfix.Elf(Path(obj).read_bytes())
    fn = next((s for s in elf.symbols() if s["name"].split("$")[0] == name and 0 < s["shndx"] < len(elf.sections) and s["size"]), None)
    if fn is None:
        return None
    buf = bytes(poolfix.masked_code(elf, elf.sections[fn["shndx"]], fn["value"], fn["size"]))
    return list(struct.unpack(">%dI" % (len(buf) // 4), buf))


def retail_objects(build, version):
    """{(module, function): retail split object} of the live units of build/<version>/config.json."""
    cfg = json.loads((build / version / "config.json").read_text())
    out = {}
    for module, units in [("main", cfg["units"])] + [(m["name"], m["units"]) for m in cfg["modules"]]:
        for u in units:
            path = build.parent / u["object"]
            if not u.get("code_size") or not path.exists():
                continue
            for s in poolfix.Elf(path.read_bytes()).symbols():
                if 0 < s["shndx"] < 0xFF00 and s["size"] and s["info"] & 15 == 2:
                    out.setdefault((module, s["name"]), path)
    return out


def compile_file(module, rel, arms, scratch):
    frags = json.loads((ROOT / "config/GFZE01/regional_fragments.json").read_text())
    same = [u for u in frags if "GFZP01" in u.get("matching_for", []) and u["module"] == module
            and (u.get("tu") == rel or Path(u["source"]).stem.startswith(Path(rel).stem))]
    unit = same[0] if same else {"module": module}
    flags = [f.replace("VERSION_GFZE01", "VERSION_GFZP01").replace("BUILD_VERSION=0", "BUILD_VERSION=1")
             for f in mwcc_objs.flags_for({"module": module, "extra_cflags": unit.get("extra_cflags")})]
    flags = [f for i, f in enumerate(flags) if f != "-maxerrors" and (i == 0 or flags[i - 1] != "-maxerrors")]
    mw = unit.get("mw_version") or ("GC/1.2.5n" if module == "main" else "GC/1.3.2")
    source = ROOT / "src" / rel
    temp = None
    if arms:
        temp = source.with_name("zz_pal_copycmp_%d_%s" % (os.getpid(), source.name))
        temp.write_text(arm_text(source.read_text()))
        source = temp
    out = scratch / module
    out.mkdir(parents=True, exist_ok=True)
    try:
        p = subprocess.run(["build/tools/wibo", "build/compilers/%s/mwcceppc.exe" % mw, *flags, "-c", str(source.relative_to(ROOT)),
                            "-o", str(out)], cwd=ROOT, capture_output=True, text=True, errors="replace")
    finally:
        if temp:
            temp.unlink()
    obj = out / (source.stem + ".o")
    return (obj if p.returncode == 0 and obj.exists() else None), p.stdout + p.stderr


def selftest():
    text = ("#if defined(VERSION_GFZP01) && !defined(__MWERKS__)\nint a;\n#endif\n#ifndef __MWERKS__\nint b;\n#endif\n"
            "#if !defined(__MWERKS__) && !defined(VERSION_GFZE01)\n")
    want = ("#if defined(VERSION_GFZP01) && 1\nint a;\n#endif\n#ifndef __MWERKS__\nint b;\n#endif\n"
            "#if 1 && !defined(VERSION_GFZE01)\n")
    cases = [("only the version lines change", arm_text(text) == want),
             ("an inserted word counts one", differing([1, 2, 3], [1, 9, 2, 3]) == 1),
             ("a replaced word counts one", differing([1, 2, 3], [1, 9, 3]) == 1)]
    for name, good in cases:
        print("%s  %s" % ("PASS" if good else "FAIL", name))
    return 0 if all(g for _n, g in cases) else 1


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0], formatter_class=argparse.RawDescriptionHelpFormatter, epilog=__doc__)
    ap.add_argument("function", nargs="*", help="USA names of the rows to compare")
    ap.add_argument("--build-root", default=str(ROOT / "build"), help="the build directory holding GFZE01/ and GFZP01/")
    ap.add_argument("--arms", action="store_true", help="compile with the version arms on")
    ap.add_argument("--json", help="write the rows here")
    ap.add_argument("--selftest", action="store_true")
    a = ap.parse_args()
    if a.selftest:
        return selftest()
    table = json.loads((ROOT / "docs/pal_differs.json").read_text())
    rows = [r for r in table["rows"] if r["set"] == "usa_unlisted" and r["kind"] == "code" and (r.get("host") or {}).get("role") == "copy"
            and (r["usa"] in a.function if a.function else r["class"] == "differs" and "triage" not in r)]
    build = Path(a.build_root).resolve()
    retail = {v: retail_objects(build, v) for v in ("GFZE01", "GFZP01")}
    result, objects, failed = [], {}, 0
    with tempfile.TemporaryDirectory() as tmp:
        for r in rows:
            key = (r["module"], r["host"]["file"])
            if key not in objects:
                objects[key], log = compile_file(*key, a.arms, Path(tmp))
                if objects[key] is None:
                    failed += 1
                    print("COMPILE FAIL %s\n%s" % (key[1], log[-600:]))
            ours = objects[key] and (words(objects[key], r["usa"]) or words(objects[key], r["pal"] or r["usa"]))
            got = {}
            for label, version, name in (("pal", "GFZP01", r["pal"]), ("usa", "GFZE01", r["usa"])):
                path = retail[version].get((r["module"], name))
                got[label] = words(path, name) if path else None
            row = {"module": r["module"], "usa": r["usa"], "pal": r["pal"], "file": r["host"]["file"]}
            row["d_pal"] = differing(ours, got["pal"]) if ours and got["pal"] else None
            row["d_usa"] = differing(ours, got["usa"]) if ours and got["usa"] else None
            result.append(row)
            print("%-10s %-28s %-42s d_pal=%s d_usa=%s" % (row["module"], row["usa"], Path(row["file"]).name, row["d_pal"], row["d_usa"]))
    if a.json:
        Path(a.json).write_text(json.dumps(result, indent=1) + "\n")
    print("pal_copycmp: %d function(s), %d file(s) did not compile" % (len(result), failed))
    return 0


if __name__ == "__main__":
    sys.exit(main())
