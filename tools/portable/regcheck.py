#!/usr/bin/env python3
"""Byte-compare the PAL/JP regional fragment objects of files between HEAD and the working tree.

  python3 tools/portable/regcheck.py FILE [FILE ...] [--jobs N] [--keep DIR] [--json OUT]

Regional fragments (config/GFZE01/regional_fragments.json) are compiled only by the GFZP01/GFZJ01
builds, so tools/portable/unitcheck.py does not see them. FILE (with or without `src/`) is any of:

  * a `*_regional.c` TU of the file (its fragments carry `tu`: the unit source is generated from the blocks
    of the TU, as configure.py does);
  * a fragment file that configure.py compiles as it is (`tu` is null: `dol/gx/regional/GXTexture_pal57_r1.c`,
    `dol/sasnd/regional/sasnd_core_pal42_r5.c`, a `rel/<module>/data/regional/*.c` data unit, or the
    `compile_source` of a retained whole object);
  * the USA file those fragments are the twins of (`dol/gx/GXTexture.c`, `rel/main_rel/sound.c`): every
    fragment that defines a symbol the USA units of that file define.
A FILE with no fragment prints `NOFRAG FILE` (no PAL/JP object is compiled for it; a plain USA file has none).

For each fragment and each version it applies to (GFZP01, GFZJ01) the unit is built from HEAD's text
(compiled against HEAD's include/ tree, extracted fresh on every run) and from the working tree's, with
MWCC and the flags configure.py gives the unit (tools/portable/mwcc_objs.flags_for, version defines), and
the objects are compared. A fragment with no HEAD text (a new file) is compiled only: `NEW`. So is a fragment
HEAD does not build for that version (no HEAD fragment of the same source and no HEAD unit or fragment with one of
its symbols is built for the version, by configure.py's rule): there is no HEAD object to keep, `dtk shasum`
proves it. Prints
`DIFF/FAIL/NEW ver source` per exception and `N regional objects compared, M differ or fail`; exit 0
only if every pair is identical. `--keep DIR` writes `DIR/<ver>/{head,work}/<source>.o`, `--json OUT`
the per-fragment result (used by editcheck.py).
"""
import json
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
sys.path.insert(0, str(HERE))
from fzgx import tufile  # noqa: E402
import mwcc_objs  # noqa: E402

VERSIONS = (("GFZP01", 1), ("GFZJ01", 2))
FRAGMENTS = Path("config/GFZE01/regional_fragments.json")
UNITS = Path("config/GFZE01/units.json")


def sh(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, errors="replace", **kw)


def load_fragments():
    return json.loads(FRAGMENTS.read_text())


def head_builds():
    """What HEAD builds, from its units.json and regional_fragments.json: ({(module, source, ver)} of the fragments,
    {(module, symbol, ver)} of the units and fragments). As configure.py's unit_matches: status "matching", and a unit
    without `matching_for` is built for every version"""
    every = ("GFZE01",) + tuple(v for v, _ in VERSIONS)
    sources, symbols = set(), set()
    for path, is_fragment in ((UNITS, False), (FRAGMENTS, True)):
        p = sh(["git", "show", f"HEAD:{path.as_posix()}"])
        if p.returncode:
            raise RuntimeError(f"git show HEAD:{path}: {p.stderr.strip()}")
        for u in json.loads(p.stdout):
            if u.get("status") != "matching":
                continue
            for ver in u.get("matching_for", every):
                if is_fragment:
                    sources.add((u["module"], u["source"], ver))
                symbols.update((u["module"], s, ver) for s in u.get("symbols", ()))
    return sources, symbols


def built_by_head(u, ver, head):
    """True when HEAD builds code of fragment `u` for `ver` (`head`: head_builds()); a fragment without symbols counts
    as built, so it is still compared"""
    sources, symbols = head
    return (not u["symbols"] or (u["module"], u["source"], ver) in sources
            or any((u["module"], s, ver) in symbols for s in u["symbols"]))


def fragment_file(u):
    """The file (under src/, no prefix) that holds the text of fragment `u`: its `*_regional.c` TU, the file configure.py
    compiles as it is (`compile_source`, else `source`)"""
    return u.get("tu") or u.get("compile_source") or u["source"]


def usa_symbols():
    """{USA file (the TU of a block unit, else the unit source): {(module, symbol)}} from units.json (GFZE01 matching units)"""
    out = {}
    for u in json.loads(UNITS.read_text()):
        if u.get("asm") or "GFZE01" not in u.get("matching_for", ["GFZE01"]):
            continue
        out.setdefault(u.get("tu") or u["source"], set()).update((u["module"], s) for s in u.get("symbols", ()))
    return out


def fragments_for(arg, frags=None, usa=None):
    """The fragments `arg` (a path under src/) selects, and how: [(unit, "tu"|"file"|"usa")]"""
    frags = load_fragments() if frags is None else frags
    out, seen = [], set()

    def add(u, how):
        if id(u) not in seen:
            seen.add(id(u))
            out.append((u, how))

    for u in frags:
        if u.get("tu") == arg:
            add(u, "tu")
        elif not u.get("tu") and arg == (u.get("compile_source") or u["source"]):
            add(u, "file")
    if not out:
        usa = usa_symbols() if usa is None else usa
        syms = usa.get(arg)
        if syms:
            for u in frags:
                if any((u["module"], s) in syms for s in u["symbols"]):
                    add(u, "usa")
    return out


def usa_files_of(u, usa):
    """The USA files whose units define a symbol of fragment `u`"""
    return sorted(f for f, syms in usa.items() if any((u["module"], s) in syms for s in u["symbols"]))


def mirror(real: Path, tmp: Path, parts, text):
    """tmp mirrors real: every sibling symlinked, the file on `parts` replaced by `text` (quoted includes still resolve beside it)"""
    tmp.mkdir(parents=True, exist_ok=True)
    for e in real.iterdir():
        if e.name != parts[0]:
            (tmp / e.name).symlink_to(e.resolve())
    if len(parts) == 1:
        (tmp / parts[0]).write_text(text)
    else:
        mirror(real / parts[0], tmp / parts[0], parts[1:], text)


def head_text(path):
    h = sh(["git", "show", "HEAD:src/" + path])
    return h.stdout if h.returncode == 0 else None


def flags_of(u, ver, num, inc):
    return [(inc if f == "include" else f)
            .replace("VERSION_GFZE01", "VERSION_" + ver)
            .replace("BUILD_VERSION=0", f"BUILD_VERSION={num}")
            .replace("build/GFZE01/include", f"build/{ver}/include")
            for f in mwcc_objs.flags_for(u)]


def compiler_of(u):
    # configure.py: the unit's mw_version, else its library's (main: GC/1.2.5n, a REL: GC/1.3.2)
    return u.get("mw_version") or ("GC/1.2.5n" if u["module"] == "main" else "GC/1.3.2")


def check(args, jobs=4, keep=None, twins=True):
    """Compare the fragments `args` select. -> (results, nofrag): results = [{arg, file, source, ver, status, detail}]
    with status SAME / DIFF / FAIL / NEW, nofrag = the args with no fragment. `twins`: True (every arg also selects the
    fragments that twin it as a USA file), False (only the fragments of its own text: a `*_regional.c` TU, a fragment file),
    or the collection of the args that do."""
    args = [a.removeprefix("src/") for a in args]
    frags, usa = load_fragments(), usa_symbols()
    sel, nofrag = {}, []                 # id(unit) -> (unit, [args])
    for a in args:
        tw = twins is True or (twins and a in twins)
        hit = [h for h in fragments_for(a, frags, usa) if tw or h[1] != "usa"]
        if not hit:
            nofrag.append(a)
        for u, _ in hit:
            sel.setdefault(id(u), (u, []))[1].append(a)
    results = []
    if not sel:
        return results, nofrag
    with tempfile.TemporaryDirectory(prefix="regcheck_") as tmp:
        sp = Path(tmp)
        headinc = sp / "headinc"
        headinc.mkdir()
        tar = subprocess.run(["git", "archive", "HEAD", "include"], capture_output=True, check=True).stdout
        subprocess.run(["tar", "-x", "-C", str(headinc)], input=tar, check=True)
        headinc = headinc / "include"
        # texts of each fragment file, parsed once: HEAD's (the TU itself and, for a hoist that moved its blocks out of the USA
        # TU, that TU) and the working tree's
        htext, wtext, parsed = {}, {}, {}

        def head_of(path):
            if path not in htext:
                htext[path] = head_text(path)
            return htext[path]

        def parse(key, text):
            if (key, text) not in parsed:
                parsed[(key, text)] = tufile.parse(text)
            return parsed[(key, text)]

        jobs_l = []                      # (unit, args, ver, num, tag, src path, outdir)
        status = {}                      # (id(unit), ver) -> dict
        mirrors = {}
        head, unbuilt = head_builds(), set()
        for uid, (u, uargs) in sel.items():
            fpath = fragment_file(u)
            wsrc = Path("src") / fpath
            for ver, num in VERSIONS:
                if ver not in u["matching_for"]:
                    continue
                key = (uid, ver)
                status[key] = {"arg": uargs, "file": fpath, "source": u["source"], "ver": ver, "status": None, "detail": "",
                               "objs": {}}
                if not built_by_head(u, ver, head):
                    unbuilt.add(key)
                tags = {}
                d0 = sp / f"{ver}_{uid}"
                if u.get("tu"):
                    # the unit source is generated from the blocks of the TU (configure.py: tufile.regenerate)
                    wtext.setdefault(fpath, wsrc.read_text())
                    cands = [] if key in unbuilt else [
                        h for h in (head_of(c) for c in dict.fromkeys([fpath, fpath.removesuffix("_regional.c") + ".c"]))
                        if h is not None]
                    tags["work"] = tufile.units_gen_text(parse(fpath, wtext[fpath]), u["symbols"])
                    for c in cands:
                        tf = parse("head", c)
                        if all(tf.get(n) is not None for n in u["symbols"]):
                            tags["head"] = tufile.units_gen_text(tf, u["symbols"])
                            break
                    for tag, text in tags.items():
                        d = d0 / tag / Path(u["source"]).parent
                        d.mkdir(parents=True, exist_ok=True)
                        s = d / Path(u["source"]).name
                        s.write_text(text)
                        jobs_l.append((key, u, ver, num, tag, s, d))
                else:
                    # a file compiled as it is: the working file in place, HEAD's text in a mirror of its directory
                    h = None if key in unbuilt else head_of(fpath)
                    srcs = {"work": wsrc}
                    if h is not None:
                        if (fpath, "head") not in mirrors:
                            root = sp / f"src_head_{len(mirrors)}"
                            mirror(Path("src"), root, Path(fpath).parts, h)
                            mirrors[(fpath, "head")] = root / fpath
                        srcs["head"] = mirrors[(fpath, "head")]
                    for tag, s in srcs.items():
                        d = d0 / tag
                        d.mkdir(parents=True, exist_ok=True)
                        jobs_l.append((key, u, ver, num, tag, s, d))

        def run(j):
            key, u, ver, num, tag, s, d = j
            flags = flags_of(u, ver, num, str(headinc) if tag == "head" else "include")
            p = subprocess.run(["build/tools/wibo", f"build/compilers/{compiler_of(u)}/mwcceppc.exe", *flags,
                                "-c", str(s), "-o", str(d)], capture_output=True, text=True, errors="replace")
            o = d / (s.stem + ".o")
            if p.returncode or not o.exists():
                return j, None, (p.stdout + p.stderr)[-600:]
            return j, o.read_bytes(), ""

        with ThreadPoolExecutor(max_workers=jobs) as pool:
            for (key, u, ver, num, tag, s, d), data, err in pool.map(run, jobs_l):
                st = status[key]
                if data is None:
                    st["status"], st["detail"] = "FAIL", f"{tag}: {err}"
                else:
                    st["objs"][tag] = data
        for key, st in status.items():
            if st["status"] != "FAIL":
                o = st["objs"]
                if "head" not in o:
                    st["status"], st["detail"] = "NEW", ("HEAD does not build this code for this version: compiled only"
                                                         if key in unbuilt else
                                                         "no HEAD text (new file or block): compiled only")
                else:
                    st["status"] = "SAME" if o["head"] == o["work"] else "DIFF"
            if keep:
                for tag, data in st["objs"].items():
                    out = Path(keep) / st["ver"] / tag / (st["source"] + ".o")
                    out.parent.mkdir(parents=True, exist_ok=True)
                    out.write_bytes(data)
            st.pop("objs")
            results.append(st)
    return results, nofrag


def main():
    args = sys.argv[1:]
    jobs, keep, jout = 4, None, None
    files = []
    i = 0
    while i < len(args):
        a = args[i]
        if a == "--jobs":
            jobs, i = int(args[i + 1]), i + 2
        elif a == "--keep":
            keep, i = args[i + 1], i + 2
        elif a == "--json":
            jout, i = args[i + 1], i + 2
        elif a in ("-h", "--help"):
            print(__doc__)
            sys.exit(0)
        else:
            files.append(a)
            i += 1
    if not files:
        sys.exit(__doc__)
    if not UNITS.exists():
        sys.exit("run from the repository root")
    results, nofrag = check(files, jobs, keep)
    bad = n = 0
    for r in results:
        if r["status"] == "NEW":
            print("NEW", r["ver"], r["source"], r["detail"])
            continue
        n += 1
        if r["status"] != "SAME":
            bad += 1
            print(r["status"], r["ver"], r["source"], r["detail"])
    for a in nofrag:
        print("NOFRAG", a, "(no regional fragment is built from or twins this file)")
    if jout:
        Path(jout).write_text(json.dumps({"results": results, "nofrag": nofrag}, indent=1))
    print(f"{n} regional objects compared, {bad} differ or fail")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
