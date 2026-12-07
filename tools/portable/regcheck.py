#!/usr/bin/env python3
"""Byte-compare the PAL/JP regional fragment objects of TUs between HEAD and the working tree.

  python3 tools/portable/regcheck.py rel/main_rel/sound.c [rel/<module>/<tu>.c ...]

Regional fragments (config/GFZE01/regional_fragments.json) are compiled only by the GFZP01/GFZJ01
builds, so tools/portable/unitcheck.py does not see them. For each fragment of the given TUs this
generates the unit source from HEAD's text and from the working tree's (as configure.py does),
compiles both with MWCC (HEAD's text against HEAD's include/ tree, extracted fresh on every run)
and compares the objects. Exit 0 only if every pair is identical.
"""
import json
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
sys.path.insert(0, str(HERE))
from fzgx import tufile  # noqa: E402
import mwcc_objs  # noqa: E402


def main():
    tus = [t.removeprefix("src/") for t in sys.argv[1:]]
    if not tus:
        sys.exit(__doc__)
    frags = json.loads(Path("config/GFZE01/regional_fragments.json").read_text())
    bad = n = 0
    with tempfile.TemporaryDirectory(prefix="regcheck_") as tmp:
        sp = Path(tmp)
        headinc = sp / "headinc"
        headinc.mkdir()
        tar = subprocess.run(["git", "archive", "HEAD", "include"], capture_output=True, check=True).stdout
        subprocess.run(["tar", "-x", "-C", str(headinc)], input=tar, check=True)
        for ver, num in (("GFZP01", 1), ("GFZJ01", 2)):
            for tu in tus:
                # HEAD's text the fragments were cut from: the regional file itself, and the TU it belongs to (a hoist moves
                # the blocks of the TU out of it into `<tu>_regional.c`, either a new file or new fragments of an existing one)
                heads = []
                for cand in dict.fromkeys([tu, tu.removesuffix("_regional.c") + ".c"]):
                    h = subprocess.run(["git", "show", "HEAD:src/" + cand], capture_output=True, text=True)
                    if h.returncode == 0:
                        heads.append(tufile.parse(h.stdout))
                texts = {"work": Path("src/" + tu).read_text()}
                if heads:
                    texts["head"] = ""
                units = [u for u in frags if u.get("tu") == tu and ver in u["matching_for"]]
                objs = {}
                for tag, text in texts.items():
                    tf_work = tufile.parse(text)
                    for u in units:
                        tf = tf_work
                        if tag == "head":
                            tf = next((t for t in heads if all(t.get(n) is not None for n in u["symbols"])), None)
                            if tf is None:
                                continue
                        d = sp / f"reg_{ver}_{tag}" / Path(u["source"]).parent
                        d.mkdir(parents=True, exist_ok=True)
                        src = d / Path(u["source"]).name
                        src.write_text(tufile.units_gen_text(tf, u["symbols"]))
                        mw = u.get("mw_version") or "GC/1.3.2"
                        flags = [(str(headinc / "include") if (tag == "head" and f == "include") else f)
                                 .replace("VERSION_GFZE01", "VERSION_" + ver)
                                 .replace("BUILD_VERSION=0", f"BUILD_VERSION={num}")
                                 .replace("build/GFZE01/include", f"build/{ver}/include")
                                 for f in mwcc_objs.flags_for(u)]
                        p = subprocess.run(["build/tools/wibo", f"build/compilers/{mw}/mwcceppc.exe", *flags,
                                            "-c", str(src), "-o", str(d)],
                                           capture_output=True, text=True, errors="replace")
                        o = d / (src.stem + ".o")
                        if p.returncode or not o.exists():
                            print("FAIL", ver, tag, u["source"], (p.stdout + p.stderr)[-600:])
                            bad += 1
                            continue
                        objs.setdefault(u["source"], {})[tag] = o.read_bytes()
                for s, v in objs.items():
                    n += 1
                    if v.get("head") != v.get("work"):
                        print("DIFF", ver, s)
                        bad += 1
    print(f"{n} regional objects compared, {bad} differ or fail")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
