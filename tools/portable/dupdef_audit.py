#!/usr/bin/env python3
"""dupdef_audit.py: a global name that two or more compile files of one region define strongly (M-167 and round 18 lot M1, class 70).

  python3 tools/portable/dupdef_audit.py [--version GFZP01|GFZE01|GFZJ01] [--jobs N] [--json OUT] [--info] [--code] [--no-triage] [FILE.c ...]
  python3 tools/portable/dupdef_audit.py --rev REV FILE.c [--with OTHER.c ...]   FILE's text from git REV (a pre-fix text) against OTHER as it is
  python3 tools/portable/dupdef_audit.py --text TEXT --as REL.c [--with OTHER.c ...]   the same with a file of the scratchpad standing for src/REL.c
  python3 tools/portable/dupdef_audit.py --whole --rev REV FILE.c ...        the whole version with those files at REV (the before-state of a fix)
  python3 tools/portable/dupdef_audit.py --selftest

M-167: the PAL title scene table `lbl_8_data_318` was defined by `title.c` (a USA file the port compiles with PAL's defines: it carries PAL arms) and by
`title_pal46_regional.c` with different cells; the port keeps the fragment's definition and makes the other weak, so the table the PAL arms of `title.c`
describe was not the one the scenes read. Round 18 (M1) found the same shape for `lbl_8_data_200` / `lbl_8_data_6C4` (byte-equal at that time) and measured
about 160 more equal duplicates between the two files. Nothing listed them: `linkcheck.py` replays the link of the units that MATCH a version (it has
neither the arm files nor the whole regional files), `pal_ownership.py --defs` has no arm files.

The compile set is the manifest of `version_manifest.py` for the version (`files`, and for PAL / JP the `arm_files`: USA files with PAL arms, compiled with
the version's defines), the files the port compiles; asm units and `PORT_REPLACED` files are left out. Each file is compiled once with the port's GCC flags
(linkcheck.py's compile + nm cache), every STRONG data definition (nm type D B R G S I; `--code` adds T) is grouped by NAME, and the definers of a
name are compared the way `pal_ownership.py` does (section kind, size, bytes, relocation targets: `symbol_sig`; `.bss` against `.data` of zero bytes
is equal). Both compile with -fno-ipa-icf (`linkcheck.compare_flags`): with GCC's identical code folding, a function with an identical neighbour in its
file is `b neighbour` in every file that has the pair, and two different bodies compared equal. The REL entry points (renamed per module by the port), weak and common definitions are not duplicates.

Rows (one per name):
  differs     the definers disagree and no definer is the LISTED owner of the name (the one selected unit of the version whose `symbols` list holds it; foreign
              blocks of another version's fragment do not count): two objects under one name, the link keeps one of them. HIGH, exit 1 while open.
  owned       the definers disagree but one is the listed owner: the ownership rule of M-160 picks it. INFO.
  equal       every definer is byte-equal (and relocates to the same names). INFO, never a row of the exit status; counted per pair of files
              (`--info` prints them). A pair of equal definitions is no bug today and becomes one the day one of the two is edited (M1).
Foreign-version blocks (a block that only another version's fragment lists) are ignored for the comparison; a definer's role is o owner, s shadow,
f foreign, u usa block, c copy (`pal_ownership.py`), a for an arm file (not in the ownership table).

A scaffold object (`fn_N_ADDR_gap_X`, `fn_N_ADDR__fzgx_pool_X`: the layout the generator writes beside a function, one copy per TU) follows the owner of its function,
as `pal_ownership.py` does (`scaffold_of`).

Every row also says which file's definition the port's link keeps (`kept`, pal_ownership.py `port_keeps`): the listed owner, else a regional
fragment file, else a file that is not an arm file. That definition is the one to compare with the retail code.

A row is OPEN until `dupdef_triage.json` holds an entry with `file` (`src/` + the first definer, as the other triage files), `fn` (empty), `key` (the name):
`verdict` harmless / fixed / held and `why`. Exit 1 when a `differs` row is open, 2 on a usage or setup problem (no port checkout, no compiler, bad option),
0 otherwise. A file that does not compile with GCC (dol/av/mmu.c always; JP: eight regional files) is printed on stderr and listed in the JSON `uncompilable`; it is
not an exit status. `--json OUT` writes every row and the counts.

--rev / --text replace the text of the named FILEs by an older one (compiled from stdin with the file's directory as quote path) so that a pre-fix
state is tested without a checkout; --with adds files compiled as they are, and the compile set is narrowed to the FILEs and the --with files (pairs among
them, which is what the self-test does with title.c and title_pal46_regional.c; --whole keeps every file of the version). FILE arguments alone narrow the set the same way.
`--selftest`: in-memory comparison cases (equal, differs, bss against zero data, owner rule, weak ignored) and, with devkitA64, the real pair
title.c / title_pal46_regional.c: the pre-M1 title.c (b1272836~1) defines lbl_8_data_200 and lbl_8_data_6C4 a second time (both reported equal), HEAD does not;
the pre-M-167 fragment (22d7b12f~1) makes lbl_8_data_318 a `differs` row, HEAD does not (these fail on a tool that does not compile the arm files).
"""
import argparse
import collections
import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
if __name__ == "__main__":
    import _usage
    _usage.check_options(sys.argv, __doc__, [__file__])

os.nice(15)
sys.dont_write_bytecode = True
ROOT = HERE.parents[1]
DATA = set("DBRGSI")
CODE = set("T")
ENTRY_POINTS = {"_prolog", "_epilog", "_unresolved", "main"}
TRIAGE = HERE / "dupdef_triage.json"
SCAFFOLD_FN = re.compile(r"^(fn_\d+_[0-9A-F]+)(?:_gap_|__fzgx_)")      # layout scaffolding the generator writes beside a function
SELF_PAIR = ["rel/title/title.c", "rel/title/title_pal46_regional.c"]


def sh(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, errors="replace", **kw)


# --- the compare ------------------------------------------------------------------------------------------------------

def norm_sig(sig):
    """(kind, size, data, relocs) with a .bss definition read as zero bytes, or None."""
    if sig is None:
        return None
    kind, size, data, rel, _state = sig
    zero = data is None or not any(data)
    if kind in ("bss", "sbss", "tbss"):
        kind = "data"
    return (kind, size, bytes(size) if data is None else data, rel, zero)


def same(a, b):
    return a is not None and b is not None and a[:4] == b[:4]


def first_diff(a, b):
    if a[1] != b[1]:
        return "size %d against %d" % (a[1], b[1])
    if a[0] != b[0]:
        return "section %s against %s" % (a[0], b[0])
    if a[2] != b[2]:
        i = next(k for k in range(min(len(a[2]), len(b[2]))) if a[2][k] != b[2][k])
        return "bytes differ at +0x%X (%s against %s)" % (i, a[2][i:i + 4].hex(), b[2][i:i + 4].hex())
    return "relocations differ (%s against %s)" % (sorted(set(a[3]) - set(b[3]))[:2], sorted(set(b[3]) - set(a[3]))[:2])


def classify(name, definers, listed_owner):
    """definers: [(file, role, sig)]. -> (verdict, groups) with verdict differs | owned | equal."""
    groups = []
    for f, _role, sig in definers:
        for g in groups:
            if same(g[0][1], sig):
                g.append((f, sig))
                break
        else:
            groups.append([(f, sig)])
    if len(groups) == 1:
        return "equal", groups
    owner_in = any(f == listed_owner for f, _r, _s in definers)
    return ("owned" if owner_in else "differs"), groups


def fold(defs_by_file, roles, owners_of, only_data=True):
    """defs_by_file: {file: {name: (type, sig)}}; roles {(file, name): role}; owners_of {name: file}. -> rows"""
    by_name = collections.defaultdict(list)
    for f in sorted(defs_by_file):
        for n, (t, sig) in defs_by_file[f].items():
            if n in ENTRY_POINTS:
                continue
            by_name[n].append((f, roles.get((f, n), "c"), norm_sig(sig), t))
    rows = []
    for n, ds in sorted(by_name.items()):
        ds = [d for d in ds if d[1] != "f"]
        if len(ds) < 2:
            continue
        owner = owners_of.get(n)
        scaf = SCAFFOLD_FN.match(n)
        if owner is None and scaf:
            owner = owners_of.get(scaf.group(1))        # a scaffold object follows the file that owns its function (pal_ownership.py `scaffold_of`)
        verdict, groups = classify(n, [(f, r, s) for f, r, s, _t in ds], owner)
        files = [f for f, _r, _s, _t in ds]
        row = dict(name=n, verdict=verdict, files=files, roles={f: r for f, r, _s, _t in ds},
                   kind="code" if ds[0][3] in CODE else "data", sizes={f: s[1] if s else 0 for f, _r, s, _t in ds},
                   owner=owner, groups=[[f for f, _s in g] for g in groups])
        if verdict != "equal":
            a, b = groups[0][0][1], groups[1][0][1]
            row["diff"] = first_diff(a, b)
        rows.append(row)
    return rows


def kept_by(rows, roles_src, by_file, arms):
    """Add `kept` to every row: the definer whose definition the port's link keeps (PAL / JP; a foreign-version block is a definer too)."""
    import pal_ownership as po
    if roles_src is None:
        return
    files, own = roles_src[0], roles_src[1]
    listed = collections.defaultdict(set)
    for (_m, n), v in own.items():
        listed[n].add(files[v[0]]["file"])
    fragments = {files[v[0]]["file"] for v in own.values() if v[1] == "f"}
    for row in rows:
        definers = [f for f in by_file if row["name"] in by_file[f]]
        row["kept"] = po.port_keeps(definers, listed.get(row["name"], ()), fragments, arms)


# --- the compile set --------------------------------------------------------------------------------------------------


def compile_set(version):
    import version_manifest as vm
    import pal_ownership as po
    versions, units, frags = vm.load()
    manifest, _problems = vm.build(versions, units, frags)
    entry = manifest["versions"][version]
    rows = [(dict(r), False) for r in entry["files"]] + [(dict(r), True) for r in entry.get("arm_files", [])]
    roles_src = None
    if version != vm.CANONICAL:
        files, _usrc, own, others, usa, _twice = po.listed_tables(version, versions, units, frags)
        roles_src = (files, own, others, usa)
    return rows, roles_src


def role_of(roles_src, f, n, module, arm):
    if roles_src is None:
        return "o"
    files, own, others, usa = roles_src
    if arm:
        return "a"
    key = (module, n)
    if key in own:
        return "o" if files[own[key][0]]["file"] == f else "s"
    if any(ff == f for v, ff in others.get(key, {}).items()):
        return "f"
    return "u" if f in usa.get(key, ()) else "c"


def audit(version, jobs, only, rev, text_file, text_as, with_code, rev_files=(), whole=False, log=print):
    import linkcheck as lc
    import pal_ownership as po
    rows, roles_src = compile_set(version)
    port = lc.port_dir(None)
    if port is None:
        raise RuntimeError("the port checkout (.fzgx/portable/port, FZGX_PORT) is needed for the compile flags")
    if not Path(lc.GCC).exists():
        raise RuntimeError("%s not found (DEVKITPRO)" % lc.GCC)
    replaced = set(getattr(lc.load_probe_build(port), "PORT_REPLACED", {}))
    flags = lc.compare_flags(port, version, lc.ROOT)
    gcc_id = lc.gcc_identity()
    override = {}
    if rev:
        for f in rev_files:
            r = sh(["git", "show", "%s:src/%s" % (rev, f)], cwd=str(ROOT))
            if r.returncode:
                raise RuntimeError("git show %s:src/%s failed: %s" % (rev, f, r.stderr.strip()[:200]))
            override[f] = r.stdout
    if text_file:
        override[text_as] = Path(text_file).read_text(errors="replace")
    sel = [(r, arm) for r, arm in rows if r["kind"] != "asm" and r["file"].endswith(".c") and r["file"] not in replaced
           and (ROOT / "src" / r["file"]).exists()]
    if only and not whole:
        sel = [(r, arm) for r, arm in sel if r["file"] in only]
    have = {r["file"] for r, _a in sel}
    for f in override:
        if f not in have:
            sel.append((dict(file=f, module=(f.split("/")[1] if f.startswith("rel/") else "main"), kind="tu_whole"), False))
    plain = [(r, arm) for r, arm in sel if r["file"] not in override]
    jb = [dict(cwd=str(lc.ROOT), src="src/" + r["file"], flags=flags, key_path=r["file"], tag=version, gcc_id=gcc_id) for r, _a in plain]
    res, _hits = lc.run_jobs(jb, jobs, "%s compile files" % version)
    objs, defs, bad = {}, {}, []
    for j in jb:
        r = res[j["key_path"]]
        if not r["ok"]:
            bad.append((j["key_path"], (r["err"] or ["?"])[0][:120]))
            continue
        objs[j["key_path"]] = str(lc.cache_obj(lc.job_key(j)))
        defs[j["key_path"]] = r["defs"]
    tmp = tempfile.mkdtemp(prefix="dupdef_")
    for f, text in override.items():
        o = os.path.join(tmp, f.replace("/", "__") + ".o")
        c = sh([lc.GCC, *flags, "-iquote", str(ROOT / "src" / os.path.dirname(f)), "-x", "c", "-c", "-", "-o", o], input=text, cwd=str(lc.ROOT))
        if c.returncode:
            bad.append((f, (c.stderr.splitlines() or ["?"])[0][:120]))
            continue
        objs[f] = o
        defs[f] = lc.parse_nm(sh([lc.NM, "-P", "-g", o]).stdout)[0]
    want = DATA | (CODE if with_code else set())
    mod_of = {r["file"]: r["module"] for r, _a in sel}
    arm_of = {r["file"]: a for r, a in sel}
    by_file, roles, elfs = {}, {}, {}
    count = collections.Counter(n for f in defs for n, t, _s in defs[f] if t in want and n not in ENTRY_POINTS)
    for f in sorted(defs):
        cur = {}
        for n, t, _s in defs[f]:
            if t not in want or count[n] < 2:
                continue
            if f not in elfs:
                elfs[f] = po.read_elf(objs[f])
            cur[n] = (t, po.symbol_sig(elfs[f], n))
            roles[(f, n)] = role_of(roles_src, f, n, mod_of[f], arm_of[f])
        by_file[f] = cur
    owners_of = {}
    if roles_src is not None:
        files, own, _o, _u = roles_src
        for (m, n), (fi, _why, _ui) in own.items():
            owners_of.setdefault(n, files[fi]["file"])
    rows = fold(by_file, roles, owners_of)
    kept_by(rows, roles_src, by_file, {f for f, a in arm_of.items() if a})
    return rows, bad, len(defs)


# --- triage and output ------------------------------------------------------------------------------------------------

def row_key(row):
    return ("src/" + row["files"][0], "", row["name"])


def load_triage(path):
    try:
        return {(e["file"], e["fn"], e["key"]): e for e in json.loads(Path(path).read_text())}
    except (OSError, ValueError):
        return {}


def show(rows, with_info):
    for r in rows:
        if r["verdict"] == "equal" and not with_info:
            continue
        tag = {"differs": "HIGH  ", "owned": "INFO  ", "equal": "info  "}[r["verdict"]]
        extra = "  %s" % r["diff"] if r.get("diff") else ""
        mark = "" if not r.get("triaged") else "  [triaged: %s]" % r["triaged"]
        kept = "  link keeps %s" % r["kept"] if r.get("kept") and r["verdict"] != "equal" else ""
        print("%s%s %s  %s  owner=%s%s%s%s" % (tag, r["kind"], r["name"], ", ".join("%s(%s)" % (f, r["roles"][f]) for f in r["files"]), r["owner"] or "-", kept, extra, mark))


def counts_of(rows):
    c = collections.Counter(r["verdict"] for r in rows)
    pairs = sum(len(r["files"]) * (len(r["files"]) - 1) // 2 for r in rows)
    return dict(names=len(rows), pairs=pairs, **{k: c[k] for k in ("equal", "owned", "differs")})


# --- self-test --------------------------------------------------------------------------------------------------------

# two files whose two identical functions differ from one file to the other: GCC's identical code folding would leave `b Y` as X's body in both
ICF_BODY = "g(p[0], {k}); g(p[1] + h(p[2]), {k}); g(p[3], h({k})); g(p[4], 7); g(h(p[5]), {k});"
ICF_TU = "extern void g(int, int);\nextern int h(int);\nvoid fzgx_icf_y(int *p) {{ {body} }}\nvoid fzgx_icf_x(int *p) {{ {body} }}\n"


def icf_rows(lc, po):
    """The `--code` rows of the two ICF_TU files compiled with the flags of the audit."""
    flags = lc.compare_flags(lc.port_dir(None), "GFZP01", lc.ROOT)
    by_file = {}
    with tempfile.TemporaryDirectory(prefix="dupdef_icf_") as tmp:
        for f, k in (("x.c", 3), ("y.c", 5)):
            o = os.path.join(tmp, f + ".o")
            c = sh([lc.GCC, *flags, "-x", "c", "-c", "-", "-o", o], input=ICF_TU.format(body=ICF_BODY.format(k=k)), cwd=str(lc.ROOT))
            if c.returncode:
                raise RuntimeError(c.stderr)
            elf = po.read_elf(o)
            by_file[f] = {n: (t, po.symbol_sig(elf, n)) for n, t, _s in lc.parse_nm(sh([lc.NM, "-P", "-g", o]).stdout)[0] if t in CODE}
    return {r["name"]: r for r in fold(by_file, {}, {})}


def selftest():
    ok_all, results = True, []

    def case(name, cond, detail=""):
        nonlocal ok_all
        results.append((name, bool(cond), detail))
        ok_all &= bool(cond)

    def sig(data, size=None, kind="data", rel=()):
        return (kind, size if size is not None else len(data or b""), data, tuple(rel), False)
    a, b = sig(b"\1\2\3\4"), sig(b"\1\2\3\5")
    d = {"x.c": {"n": ("D", a)}, "y.c": {"n": ("D", a)}}
    r = fold(d, {}, {})
    case("equal definitions: one `equal` row", len(r) == 1 and r[0]["verdict"] == "equal", r)
    d = {"x.c": {"n": ("D", a)}, "y.c": {"n": ("D", b)}}
    r = fold(d, {}, {})
    case("differing bytes, nobody listed: `differs` with the offset", len(r) == 1 and r[0]["verdict"] == "differs" and "+0x3" in r[0]["diff"], r)
    r = fold(d, {("x.c", "n"): "o", ("y.c", "n"): "s"}, {"n": "x.c"})
    case("differing bytes, a definer is the listed owner: `owned`", len(r) == 1 and r[0]["verdict"] == "owned", r)
    r = fold(d, {("y.c", "n"): "f"}, {})
    case("a foreign-version block is ignored: no row", r == [], r)
    sd = {"x.c": {"fn_1_ABC_gap_4": ("D", a)}, "y.c": {"fn_1_ABC_gap_4": ("D", b)}}
    r = fold(sd, {}, {"fn_1_ABC": "y.c"})
    case("a scaffold object follows the owner of its function: `owned`", len(r) == 1 and r[0]["verdict"] == "owned" and r[0]["owner"] == "y.c", r)
    r = fold({"x.c": {"n": ("B", sig(None, 8, "bss"))}, "y.c": {"n": ("D", sig(bytes(8), 8, "data"))}}, {}, {})
    case("a .bss object against zero .data of the same size is equal", len(r) == 1 and r[0]["verdict"] == "equal", r)
    r = fold({"x.c": {"n": ("D", sig(b"\1\2\3\4"))}, "y.c": {"n": ("D", sig(b"\1\2\3\4", rel=[(0, 1, "p", 0)]))}}, {}, {})
    case("same bytes, other relocation target: `differs`", len(r) == 1 and r[0]["verdict"] == "differs" and "relocations" in r[0]["diff"], r)
    r = fold({"x.c": {"_prolog": ("T", sig(b"\1"))}, "y.c": {"_prolog": ("T", sig(b"\2"))}}, {}, {})
    case("REL entry points are renamed per module: no row", r == [], r)
    r = fold({"x.c": {"n": ("D", a)}}, {}, {})
    case("one definer: no row", r == [], r)
    try:
        import linkcheck as lc
        have_gcc = Path(lc.GCC).exists() and lc.port_dir(None) is not None
    except Exception:           # noqa: BLE001
        have_gcc = False
    if have_gcc:
        import pal_ownership as po
        icf = icf_rows(lc, po)
        case("identical functions of one file (GCC folds one into `b other`) that differ between the files: both are `differs`",
             all(icf.get(n, {}).get("verdict") == "differs" for n in ("fzgx_icf_x", "fzgx_icf_y")), {n: r["verdict"] for n, r in icf.items()})

        def names(rev, rev_files=()):
            rows, bad, _n = audit("GFZP01", 2, SELF_PAIR, rev, None, None, False, rev_files=rev_files, log=lambda *_: None)
            return {r["name"]: r for r in rows}, bad
        now, bad = names(None)
        case("HEAD: title.c and title_pal46_regional.c compile", not bad, bad)
        case("HEAD: title.c does not define lbl_8_data_200 / lbl_8_data_6C4 (M1)", "lbl_8_data_200" not in now and "lbl_8_data_6C4" not in now, sorted(now)[:5])
        case("HEAD: the pair has no `differs` row", not [n for n, r in now.items() if r["verdict"] == "differs"], [n for n, r in now.items() if r["verdict"] == "differs"])
        case("HEAD: the equal pairs are counted (the 160 M1 left)", sum(1 for r in now.values() if r["verdict"] == "equal") > 100, len(now))
        old, bad = names("b1272836~1", SELF_PAIR[:1])
        case("pre-M1 title.c: lbl_8_data_200 and lbl_8_data_6C4 are defined twice (byte-equal)",
             all(n in old and old[n]["verdict"] == "equal" and len(old[n]["files"]) == 2 for n in ("lbl_8_data_200", "lbl_8_data_6C4")), bad or sorted(old)[:5])
        r67, bad = names("22d7b12f~1", SELF_PAIR[1:])
        by = r67
        case("pre-M-167 fragment: lbl_8_data_318 is a `differs` row (12 records against 13)", "lbl_8_data_318" in by and by["lbl_8_data_318"]["verdict"] == "differs", bad or list(by)[:5])
        r18, bad = names("b1272836", SELF_PAIR[1:])
        case("round 18 fragment (b1272836): lbl_8_data_318 differs from title.c's table in the intro slot (fn_8_1394 against fn_8_1400)",
             "lbl_8_data_318" in r18 and r18["lbl_8_data_318"]["verdict"] == "differs" and "fn_8_1400" in r18["lbl_8_data_318"]["diff"], bad or r18.get("lbl_8_data_318"))
        t18, bad = names("b1272836", SELF_PAIR[:1])
        case("round 18 title.c (b1272836): lbl_8_data_62D0 is a `differs` row (USA placeholder cells against PAL's)",
             "lbl_8_data_62D0" in t18 and t18["lbl_8_data_62D0"]["verdict"] == "differs", bad or sorted(t18)[:3])
        case("HEAD: lbl_8_data_318 and lbl_8_data_62D0 are not `differs` rows (318 equal, 62D0 defined once)",
             now.get("lbl_8_data_318", {}).get("verdict") == "equal" and "lbl_8_data_62D0" not in now, (now.get("lbl_8_data_318"), "lbl_8_data_62D0" in now))
    else:
        results.append(("compile cases skipped (no devkitA64 gcc or no port checkout)", True, ""))
    for name, ok, detail in results:
        print(("ok   " if ok else "FAIL ") + name + ("" if ok else "  (%s)" % (detail,)))
    print("=== %d/%d cases pass" % (sum(ok for _, ok, _ in results), len(results)))
    return ok_all


# --- main -------------------------------------------------------------------------------------------------------------

def main(argv):
    ap = argparse.ArgumentParser(description="duplicate strong definitions between the compile files of one region", add_help=True)
    ap.add_argument("files", nargs="*")
    ap.add_argument("--version", default="GFZP01")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--json")
    ap.add_argument("--info", action="store_true")
    ap.add_argument("--code", action="store_true")
    ap.add_argument("--no-triage", action="store_true")
    ap.add_argument("--rev")
    ap.add_argument("--with", dest="with_files", action="append", default=[])
    ap.add_argument("--text")
    ap.add_argument("--as", dest="text_as")
    ap.add_argument("--whole", action="store_true")
    ap.add_argument("--selftest", action="store_true")
    a = ap.parse_args(argv)
    if a.selftest:
        return 0 if selftest() else 1
    if a.text and not a.text_as:
        print("dupdef_audit: --text needs --as REL.c (the path under src/ the text stands for)", file=sys.stderr)
        return 2
    if a.rev and not a.files:
        print("dupdef_audit: --rev needs the FILE.c whose text it replaces", file=sys.stderr)
        return 2
    strip = lambda f: f[4:] if f.startswith("src/") else f      # noqa: E731
    named = [strip(f) for f in a.files]
    only = named + [strip(f) for f in a.with_files]
    try:
        rows, bad, nfiles = audit(a.version, a.jobs, only, a.rev, a.text, a.text_as, a.code, rev_files=named, whole=a.whole)
    except (RuntimeError, OSError) as e:
        print("dupdef_audit: %s" % e, file=sys.stderr)
        return 2
    triage = {} if a.no_triage else load_triage(TRIAGE)
    for r in rows:
        t = triage.get(row_key(r))
        r["triaged"] = t["verdict"] if t else None
    show(rows, a.info)
    for f, e in bad:
        print("dupdef_audit: %s does not compile with GCC: %s" % (f, e), file=sys.stderr)
    open_rows = [r for r in rows if r["verdict"] == "differs" and not r["triaged"]]
    print("=== %s: %d compile files, %s; %d open `differs` row(s)" % (a.version, nfiles, counts_of(rows), len(open_rows)))
    if a.json:
        Path(a.json).write_text(json.dumps(dict(version=a.version, counts=counts_of(rows), rows=rows, uncompilable=bad), indent=1))
    return 1 if open_rows else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
