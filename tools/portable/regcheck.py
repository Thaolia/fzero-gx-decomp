#!/usr/bin/env python3
"""Byte-compare the PAL/JP regional fragment objects of files between HEAD and the working tree.

  python3 tools/portable/regcheck.py FILE [FILE ...] [--jobs N] [--keep DIR] [--json OUT]
  python3 tools/portable/regcheck.py --selftest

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
proves it. For a fragment compiled as a file (`tu` is null) only a HEAD compile of that same file counts: the object
of a whole file is no reference when HEAD built its symbols from other files. Two objects that differ are `SAME`, with a
`NOTE` line, when what the fragment links is equal: the sections its split claims (size, bytes, relocations by target,
symbols defined there); the rest of the object is dropped at link time. A regional TU fragment that takes more functions
than HEAD built is compared function by function on those HEAD built (bytes, relocations at their offset in the function,
private literals by content): the new ones have no HEAD object, `dtk shasum` proves them. Prints
`DIFF/FAIL/NEW ver source` per exception and `N regional objects compared, M differ or fail`; exit 0
only if every pair is identical. `--keep DIR` writes `DIR/<ver>/{head,work}/<source>.o`, `--json OUT`
the per-fragment result (used by editcheck.py).

`--selftest` (postmerge.py runs it, about 10 s; it needs build/tools and build/compilers of this checkout) builds a throw-away
repository under $TMPDIR and pins, with real MWCC compiles: a unit without `matching_for` counts as built for every version (the
defect e918c15a repaired); a fragment HEAD never builds for a version is `NEW`, not `DIFF`; a unit that is not "matching" does not
count as built; a changed object that HEAD builds is `DIFF` (a fragment file, a regional TU and a header of include/) and the exit
status is 1, 0 when the only exceptions are `NEW`. It never writes in the checkout.
"""
import json
import os
import re
import struct
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
sys.path.insert(0, str(HERE))
from fzgx import poolfix, tufile  # noqa: E402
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
    {(module, symbol, ver)} of the units and fragments, {(module, file, ver)} of those compiled as a file). As
    configure.py's unit_matches: status "matching", and a unit without `matching_for` is built for every version"""
    every = ("GFZE01",) + tuple(v for v, _ in VERSIONS)
    sources, symbols, files = set(), set(), set()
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
                if not u.get("tu"):
                    files.add((u["module"], u.get("compile_source") or u["source"], ver))
    return sources, symbols, files


def built_by_head(u, ver, head):
    """True when HEAD builds code of fragment `u` for `ver` (`head`: head_builds()); a fragment without symbols counts
    as built, so it is still compared. A fragment compiled as a file needs HEAD to compile that file"""
    sources, symbols, files = head
    if not u["symbols"]:
        return True
    if not u.get("tu"):
        return (u["module"], fragment_file(u), ver) in files
    return ((u["module"], u["source"], ver) in sources
            or any((u["module"], s, ver) in symbols for s in u["symbols"]))


def claimed_sections(u):
    """The section names the split of fragment `u` takes from its object"""
    return [m.group(1) for line in u.get("regional_split") or u.get("pal_split") or ()
            for m in [re.match(r"\s*(\.[\w.$]+)\s+start:", line)] if m]


def linked_view(data, name):
    """Everything of section(s) `name` of object `data` that reaches the link: size, bytes, relocations by target and the
    symbols defined there. Compiler-numbered names (`@N`, `name$N`) are not compared: a private target is identified by
    its section, offset and, outside code, its bytes"""
    elf = poolfix.Elf(data)
    syms = elf.symbols()
    body = lambda s: bytes(elf.data[s["offset"]:s["offset"] + s["size"]]) if s["type"] == 1 else b""  # SHT_PROGBITS

    def anonymous(n):
        return not n or n.startswith(("@", "..."))

    def target(i, addend):
        s = syms[i]
        base = s["name"].split("$")[0]
        if not 0 < s["shndx"] < len(elf.sections):
            return "external", base, s["value"], addend
        if not anonymous(base):
            return "named", base, addend
        sec = elf.sections[s["shndx"]]
        content = b"" if sec["name"].startswith(".text") else body(sec)[s["value"]:s["value"] + s["size"]]
        return "private", sec["name"], s["value"] + addend, content

    view = []
    for sec in (s for s in elf.sections if s["name"] == name):
        relocs = []
        for r in (x for x in elf.sections if x["type"] == 4 and x["info"] == sec["index"]):       # SHT_RELA
            for off in range(r["offset"], r["offset"] + r["size"], 12):
                where, info, addend = struct.unpack(">IIi", elf.data[off:off + 12])
                relocs.append((where, info & 0xFF, target(info >> 8, addend)))
        defined = sorted((s["value"], s["size"], s["info"] >> 4, s["name"].split("$")[0]) for s in syms
                         if s["shndx"] == sec["index"] and not anonymous(s["name"]))
        view.append((sec["size"], body(sec), sorted(relocs), defined))
    return view


def function_view(data, name):
    """(bytes, relocations) of function `name` of object `data`, both relative to its start; None if it defines no such
    function. A private target is identified by its section and bytes, not its offset: more functions move the pools"""
    elf = poolfix.Elf(data)
    syms = elf.symbols()
    body = lambda s: bytes(elf.data[s["offset"]:s["offset"] + s["size"]]) if s["type"] == 1 else b""  # SHT_PROGBITS
    fn = next((s for s in syms if s["name"].split("$")[0] == name and 0 < s["shndx"] < len(elf.sections) and s["size"]), None)
    if fn is None:
        return None
    sec = elf.sections[fn["shndx"]]
    lo, hi = fn["value"], fn["value"] + fn["size"]
    relocs = []
    for r in (x for x in elf.sections if x["type"] == 4 and x["info"] == sec["index"]):           # SHT_RELA
        for off in range(r["offset"], r["offset"] + r["size"], 12):
            where, info, addend = struct.unpack(">IIi", elf.data[off:off + 12])
            if not lo <= where < hi:
                continue
            s = syms[info >> 8]
            base = s["name"].split("$")[0]
            if s["shndx"] >= len(elf.sections):
                what = "absolute", base, s["value"], addend
            elif base and not base.startswith(("@", "...")):
                what = "named", base, addend                     # defined here or elsewhere: the link resolves the name
            else:
                at = elf.sections[s["shndx"]]
                start = s["value"] if s["size"] else s["value"] + addend
                what = "private", at["name"], addend if s["size"] else 0, \
                    b"" if at["name"].startswith(".text") else body(at)[start:start + (s["size"] or 8)]
            relocs.append((where - lo, info & 0xFF, what))
    return body(sec)[lo:hi], sorted(relocs)


def function_diff(head, work, names):
    """None when the functions `names` are the same in objects `head` and `work`, else which differ"""
    bad = [n for n in names for h in [function_view(head, n)] if h is None or h != function_view(work, n)]
    return "function(s) HEAD built differ: " + ", ".join(bad[:8]) if bad else None


def linked_diff(head, work, u):
    """None when objects `head` and `work` of fragment `u` link the same thing, else what differs. Without a split the
    whole object is the reference"""
    names = claimed_sections(u)
    if not names:
        return "the objects differ (no split to restrict the comparison)"
    bad = [n for n in names if linked_view(head, n) != linked_view(work, n)]
    return "linked section(s) differ: " + ", ".join(bad) if bad else None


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
        head, unbuilt, grown = head_builds(), set(), {}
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
                names = u["symbols"]
                if u.get("tu") and key not in unbuilt:
                    old = [s for s in names if (u["module"], s, ver) in head[1]]
                    if old and len(old) < len(names):
                        names, grown[key] = old, old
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
                        if all(tf.get(n) is not None for n in names):
                            tags["head"] = tufile.units_gen_text(tf, names)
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
                elif key in grown:
                    why = function_diff(o["head"], o["work"], grown[key])
                    st["status"] = "DIFF" if why else "SAME"
                    st["detail"] = why or ("the %d function(s) HEAD built are identical, %d more in this fragment"
                                           % (len(grown[key]), len(sel[key[0]][0]["symbols"]) - len(grown[key])))
                elif o["head"] == o["work"]:
                    st["status"] = "SAME"
                else:
                    u = sel[key[0]][0]
                    why = linked_diff(o["head"], o["work"], u)
                    st["status"] = "DIFF" if why else "SAME"
                    st["detail"] = why or ("linked sections identical (%s); the object differs outside them"
                                           % ", ".join(claimed_sections(u)))
            if keep:
                for tag, data in st["objs"].items():
                    out = Path(keep) / st["ver"] / tag / (st["source"] + ".o")
                    out.parent.mkdir(parents=True, exist_ok=True)
                    out.write_bytes(data)
            st.pop("objs")
            results.append(st)
    return results, nofrag


# --selftest: the throw-away repository. Module "main" (mwcc GC/1.2.5n, main flags), one block or file per rule pinned.
_ST_BLOCK = "/* fzgx:begin {name} */\n{body}\n/* fzgx:end {name} */\n"


def _st_unit(source, symbol, tu=None, versions=None, status="matching", claims=(".text",), **more):
    u = {"module": "main", "source": source, "symbols": [symbol], "status": status, "tu": tu, **more}
    if versions is not None:
        u["regional_split"] = ["\t%s start:0x0 end:0x10 align:4" % c for c in claims]
    if versions is not None:
        u["matching_for"] = versions
    return u


def _st_write(root, files):
    for name, text in files.items():
        (root / name).parent.mkdir(parents=True, exist_ok=True)
        (root / name).write_text(text)


def _st_tree(mul_a=3, k=5, jp_b=7, ret_c=1, move_a=False, pad=16, callee="g1", word=1, whole=False, add=1, grow=False, g1=1, g2=2):
    """The files of the scratch repository; the arguments are the edits of the working tree against HEAD.
      a: a USA block unit without `matching_for` (built everywhere); `move_a` adds the regional TU and fragment that take it over
      b: a regional TU fragment HEAD builds for PAL only; `move_a` also marks it for JP (its JP arm: `jp_b`)
      c: a fragment file compiled as it is, built for PAL and JP; `ret_c` its code, `k` the header it includes
      d: a USA unit that is not "matching"; `move_a` adds a fragment for it
      e: a fragment file whose split claims .text only: `pad` sizes a .bss array that is not linked, `callee` the call
         target (same code bytes, another relocation)
      w: a fragment file whose split claims .data too: `word` its data
      big: a whole file HEAD never compiles; its symbol fn_f is built for JP from another file. `whole` adds the fragment
         that compiles big.c (`add`: its code)
      g: a regional TU whose JP fragment HEAD builds with fn_g1 alone; `grow` adds fn_g2 to it (`g1`, `g2`: their code)"""
    every = ["GFZP01", "GFZJ01"]
    a = _ST_BLOCK.format(name="fn_a", body="int fn_a(int x) { return x * %d; }" % mul_a)
    b = _ST_BLOCK.format(name="fn_b", body="#ifdef VERSION_GFZJ01\nint fn_b(void) { return %d; }\n#else\n"
                                           "int fn_b(void) { return 2; }\n#endif" % jp_b)
    d = _ST_BLOCK.format(name="fn_d", body="int fn_d(void) { return 4; }")
    units = [_st_unit("m/a/fn_a.c", "fn_a", tu="m/a.c"), _st_unit("m/d/fn_d.c", "fn_d", tu="m/d.c", status="nonmatching")]
    frags = [_st_unit("m/b_pal/fn_b.c", "fn_b", tu="m/b_regional.c", versions=every if move_a else ["GFZP01"]),
             _st_unit("m/regional/c_r1.c", "fn_c", versions=every),
             _st_unit("m/regional/e_r1.c", "fn_e", versions=every),
             _st_unit("m/regional/w_r1.c", "fn_w", versions=every, claims=(".text", ".data")),
             _st_unit("m/f_jp/fn_f.c", "fn_f", tu="m/f_regional.c", versions=["GFZJ01"])]
    files = {"src/m/a.c": a, "src/m/d.c": d, "src/m/b_regional.c": b, "include/k.h": "#define K %d\n" % k,
             "src/m/regional/c_r1.c": '#include "k.h"\nint fn_c(void) { return K + %d; }\n' % ret_c,
             "src/m/regional/e_r1.c": "int e_pad[%d];\nint %s(int);\nint fn_e(int x) { return %s(x) + 1; }\n"
                                      % (pad, callee, callee),
             "src/m/regional/w_r1.c": "int w_tab[4] = {%d, 2, 3, 4};\nint fn_w(int i) { return w_tab[i]; }\n" % word,
             "src/m/f_regional.c": _ST_BLOCK.format(name="fn_f", body="int fn_f(int x) { return x + 1; }"),
             "src/m/big.c": "int fn_f(int x) { return x + %d; }\nint big_other(void) { return 3; }\n" % add}
    frags.append(_st_unit("m/g_jp/g.c", "fn_g1", tu="m/g_regional.c", versions=["GFZJ01"],
                          **({"symbols": ["fn_g1", "fn_g2"]} if grow else {})))
    files["src/m/g_regional.c"] = (_ST_BLOCK.format(name="fn_g1", body="int fn_g2(int);\nint fn_g1(int x) { return fn_g2(x) + %d; }" % g1)
                                   + _ST_BLOCK.format(name="fn_g2", body="int fn_g2(int x) { return x + %d; }" % g2))
    if whole:
        frags.append(_st_unit("m/big_jp/big.c", "fn_f", versions=["GFZJ01"], compile_source="m/big.c"))
    if move_a:
        frags += [_st_unit("m/a_pal/fn_a.c", "fn_a", tu="m/a_regional.c", versions=every),
                  _st_unit("m/d_pal/fn_d.c", "fn_d", tu="m/d_regional.c", versions=every)]
        files["src/m/a_regional.c"] = a
        files["src/m/d_regional.c"] = d
    files[UNITS.as_posix()] = json.dumps(units, indent=1)
    files[FRAGMENTS.as_posix()] = json.dumps(frags, indent=1)
    return files


def selftest():
    """The rules of the module on a scratch repository; 0 when every case holds."""
    build = HERE.parent.parent / "build"
    missing = [d for d in ("tools/wibo", "compilers/GC/1.2.5n/mwcceppc.exe") if not (build / d).exists()]
    if missing:
        print("regcheck selftest: FAIL (not in %s: %s)" % (build, ", ".join(missing)))
        return 1
    fails = 0

    def expect(label, got, want):
        nonlocal fails
        ok = got == want
        print("ok   %s" % label if ok else "FAIL %s: got %r, want %r" % (label, got, want))
        fails += 0 if ok else 1

    def statuses(arg):
        res, _ = check([arg], jobs=2)
        return {r["ver"]: r["status"] for r in res}

    cli = lambda *a: subprocess.run([sys.executable, str(Path(__file__).resolve()), *a], capture_output=True, text=True)  # noqa: E731
    back = os.getcwd()
    with tempfile.TemporaryDirectory(prefix="regcheck_selftest_") as tmp:
        root = Path(tmp)
        try:
            os.chdir(root)
            _st_write(root, _st_tree())
            (root / "build").mkdir()
            for d in ("tools", "compilers"):
                (root / "build" / d).symlink_to((build / d).resolve())
            git = ["git", "-c", "user.email=t@t", "-c", "user.name=t"]
            for cmd in (["init", "-q"], ["add", "src", "include", "config"], ["commit", "-qm", "base"]):
                subprocess.run(git + cmd, check=True, capture_output=True)
            same = {"GFZP01": "SAME", "GFZJ01": "SAME"}
            diff = {"GFZP01": "DIFF", "GFZJ01": "DIFF"}
            new = {"GFZP01": "NEW", "GFZJ01": "NEW"}

            expect("an unchanged fragment file HEAD builds is SAME", statuses("m/regional/c_r1.c"), same)
            _st_write(root, _st_tree(move_a=True, jp_b=8))      # the port to JP: the mark and a JP arm of its own
            expect("a unit without matching_for is built for PAL and JP: its block moved to a regional TU is SAME",
                   statuses("m/a_regional.c"), same)
            expect("a fragment HEAD never built for JP is NEW there (not DIFF), the PAL object is still compared",
                   statuses("m/b_regional.c"), {"GFZP01": "SAME", "GFZJ01": "NEW"})
            expect('a unit that is not "matching" does not count as built: its fragment is NEW', statuses("m/d_regional.c"), new)
            expect("exit status 0 when the only exceptions are NEW", cli("m/b_regional.c", "m/d_regional.c").returncode, 0)
            _st_write(root, _st_tree(move_a=True, jp_b=8, mul_a=9))
            expect("a changed block of a unit without matching_for is DIFF", statuses("m/a_regional.c"), diff)
            _st_write(root, _st_tree(ret_c=2))
            expect("a changed fragment file is DIFF", statuses("m/regional/c_r1.c"), diff)
            r = cli("m/regional/c_r1.c")
            expect("exit status 1 and a DIFF line on a changed HEAD-built object",
                   (r.returncode, "DIFF GFZJ01 m/regional/c_r1.c" in r.stdout), (1, True))
            _st_write(root, _st_tree(k=6))
            expect("a changed header of include/ is DIFF (HEAD is compiled against HEAD's include/)",
                   statuses("m/regional/c_r1.c"), diff)
            _st_write(root, _st_tree(pad=24))
            expect("a change outside the sections the split claims (.bss size) is SAME", statuses("m/regional/e_r1.c"), same)
            _st_write(root, _st_tree(callee="g2"))
            expect("the same code bytes with another call target are DIFF", statuses("m/regional/e_r1.c"), diff)
            _st_write(root, _st_tree(word=9))
            expect("a changed claimed .data is DIFF", statuses("m/regional/w_r1.c"), diff)
            _st_write(root, _st_tree(whole=True, add=2))
            expect("a whole file HEAD never compiled is NEW, though another file built its symbol",
                   statuses("m/big.c"), {"GFZJ01": "NEW"})
            _st_write(root, _st_tree(grow=True, g2=7))
            expect("a fragment that takes one more function is compared on the functions HEAD built",
                   statuses("m/g_regional.c"), {"GFZJ01": "SAME"})
            _st_write(root, _st_tree(grow=True, g1=5))
            expect("a changed function HEAD built is DIFF in a fragment that takes one more",
                   statuses("m/g_regional.c"), {"GFZJ01": "DIFF"})
            expect("exit status 1 on a changed function of a fragment that takes one more",
                   cli("m/g_regional.c").returncode, 1)
        finally:
            os.chdir(back)
    print("regcheck selftest: %s" % ("FAIL" if fails else "PASS"))
    return 1 if fails else 0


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
        elif a == "--selftest":
            sys.exit(selftest())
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
        elif r["detail"]:
            print("NOTE", r["ver"], r["source"], r["detail"])
    for a in nofrag:
        print("NOFRAG", a, "(no regional fragment is built from or twins this file)")
    if jout:
        Path(jout).write_text(json.dumps({"results": results, "nofrag": nofrag}, indent=1))
    print(f"{n} regional objects compared, {bad} differ or fail")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
