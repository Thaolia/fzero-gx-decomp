#!/usr/bin/env python3
"""One command for an edit: GCC, PPC32 probe, MWCC bytes and PAL/JP fragments of every file you touched, one table.

  python3 tools/portable/editcheck.py [FILE ...] [--jobs N] [--json OUT] [--no-twins] [--link] [--lint]
                                      [--skip gcc,ppc,unit,reg,link] [--max-includers N]

Run from the repository root. Without FILE: `git diff --name-only HEAD` (staged and unstaged) plus the untracked
files, `.c` and `.h` under src/ and include/. FILE may be given with or without `src/`. Runs `os.nice(15)`.

For each file, with portcheck.py's own helpers (no second implementation of the GCC and PPC32 checks):
  gcc    `gccone.sh --warn` on the file (a `*_regional.c` file: its fragment units for GFZP01 and GFZJ01; a fragment
         file that configure.py compiles as it is, `dol/gx/regional/GXTexture_pal57_r1.c`: `--version V` for each
         version it applies to). `NEW-WARN`: a pointer/integer warning HEAD's text of the same file does not have
  ppc    the 32-bit PowerPC clang probe (retail layout); `also-HEAD` = the probe already fails on HEAD's text
  mwcc   `unitcheck.py` on all the files in ONE call (MWCC bytes against the baseline): `differ/units`; `-` = the
         file has no GFZE01 unit (a regional file, a header)
  frag   `regcheck.py`: the PAL/JP fragments the file is or is built from (a `*_regional.c` TU, a fragment file, the
         `compile_source` of a retained object), HEAD's text against the working text: `differ/compared`
  twin   a note: the twin of the file on the other side (USA file <-> regional fragments by the symbols they
         define) and whether it is edited too. A USA file edit with an unedited twin is a reminder (a host-only guard
         goes into the PAL twin as well), not a failure. The twin fragments of an edited USA file are byte-compared
         too (they differ from HEAD only when a header changed; `--no-twins` skips them)

  link   `linkcheck.py --version V --files ...` (the host link as the port does it: redefinitions, missing `static`,
         dangling externs between fragments show only here) for each PAL/JP version a touched `*_regional.c` or fragment
         file applies to; `--link` adds the GFZE01 link for every file. Minutes cold, about a minute warm

A header (include/*.h or a .h of src/) is expanded to every `.c` that includes it, transitively (portcheck.py's
text-level include graph); its row aggregates them (`k/n`). More than --max-includers (default 300) affected files stop
the run unless the option is raised: the MWCC bytes of that many units are a long compile. A file reached only through
a header whose GCC build already fails on HEAD's text is `also-HEAD` (listed, not failing).
Options: `--lint` adds `fzgx lint`; `--skip gcc,ppc,unit,reg,link` drops steps; `--no-twins` skips the twin fragments
of USA files; `--json OUT` writes the table and the details. Exit 1 on any FAIL / DIFF / NEW-WARN.
portcheck.py has a per-file mode too (`portcheck.py FILE ... --skip ...`); editcheck is its per-edit front end and adds
what portcheck did not do: fragments that are plain files (`tu: null`) get regcheck, the GCC and PPC32 defines of their
own version, and the PAL/JP link.
"""
import argparse
import json
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
sys.path.insert(0, str(HERE))
import portcheck  # noqa: E402
import regcheck  # noqa: E402

VERSIONS = (("GFZP01", 1), ("GFZJ01", 2))
PASS = ("OK", "also-HEAD", "fail (also HEAD)", "-")


def sh(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, errors="replace", **kw)


def edited_files():
    out = sh(["git", "diff", "--name-only", "HEAD", "--", "src", "include"]).stdout.split()
    out += sh(["git", "ls-files", "-o", "--exclude-standard", "--", "src", "include"]).stdout.split()
    return sorted(f for f in set(out) if f.endswith((".c", ".h")) and Path(f).is_file())


def cell(rows):
    """one table cell from the (status, detail) of the members of a row: OK, `also-HEAD`, or `FAIL k/n`"""
    sts = ["also-HEAD" if s == "fail (also HEAD)" else s for s, _ in rows]
    if not sts:
        return "-"
    bad = [s for s in sts if s not in PASS]
    if bad:
        return bad[0] if len(sts) == 1 else f"{bad[0]} {len(bad)}/{len(sts)}"
    old = sts.count("also-HEAD")
    if old == len(sts):
        return "also-HEAD" if old == 1 else f"also-HEAD {old}"
    return ("OK" if len(sts) == 1 else f"OK {len(sts) - old}") + (f" +{old} also-HEAD" if old else "")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("files", nargs="*")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--json")
    ap.add_argument("--no-twins", action="store_true")
    ap.add_argument("--link", action="store_true")
    ap.add_argument("--lint", action="store_true")
    ap.add_argument("--skip", default="")
    ap.add_argument("--max-includers", type=int, default=300)
    a = ap.parse_args()
    skip = set(a.skip.split(",")) - {""}
    cur = os.nice(0)
    if cur < 15:
        os.nice(15 - cur)
    root = Path.cwd()
    if not (root / "config/GFZE01/units.json").exists():
        sys.exit("run from the repository root")
    files = [os.path.relpath(f, root) if os.path.isabs(f) else f for f in a.files] or edited_files()
    files = [f if f.startswith(("src/", "include/")) else "src/" + f for f in files]
    missing = [f for f in files if not Path(f).is_file()]
    if missing:
        print("not a file (deleted since HEAD?):", *missing)
    files = [f for f in files if Path(f).is_file() and f.endswith((".c", ".h"))]
    if not files:
        print("editcheck: no .c/.h file under src/ or include/ differs from HEAD")
        return 0
    rev = portcheck.build_graph()
    members = {f: ([f] if f.endswith(".c") else portcheck.affected([f], rev)) for f in files}
    aff = sorted({m for ms in members.values() for m in ms})
    print(f"editcheck: {len(files)} file(s), {len(aff)} .c to check")
    if len(aff) > a.max_includers:
        sys.exit(f"{len(aff)} affected .c files exceed --max-includers {a.max_includers}: raise it to run them all")
    port = os.path.realpath(os.environ.get("FZGX_PORT") or ".fzgx/portable/port")
    frags = regcheck.load_fragments()
    usa = regcheck.usa_symbols()
    units = json.loads(Path("config/GFZE01/units.json").read_text())
    live = [u for u in units if not u.get("asm") and u.get("status") == "matching" and "GFZE01" in u.get("matching_for", ["GFZE01"])]

    def unit_names(f):    # the units unitcheck.py selects for src file f
        rel = f.removeprefix("src/")
        return sorted(u["module"] + "/" + re.sub(r"\.c$", "", u["source"]) for u in live
                      if (u.get("tu") or u.get("compile_source") or u["source"]) == rel
                      or u["source"].startswith(rel[:-2] + "/") or u["source"] == rel)

    # --- mwcc: unitcheck once, in a thread (it waits on a lock; the GCC work goes on meanwhile)
    unit_out = {}

    def run_unit():
        p = sh([sys.executable, "tools/portable/unitcheck.py", *aff])
        unit_out["rc"], unit_out["text"] = p.returncode, p.stdout + p.stderr

    unit_pool = ThreadPoolExecutor(max_workers=1)
    unit_fut = unit_pool.submit(run_unit) if aff and "unit" not in skip else None

    # --- frag: regcheck on the fragment-bearing files among the affected ones
    freg = {}
    if aff and "reg" not in skip:
        # an edited USA file also selects the fragments that twin it; a file reached only through a header does not
        edited_c = {f.removeprefix("src/") for f in files if f.endswith(".c")}
        res, _ = regcheck.check([f.removeprefix("src/") for f in aff], a.jobs, twins=False if a.no_twins else edited_c)
        for r in res:
            for arg in r["arg"]:
                freg.setdefault("src/" + arg, []).append(r)

    # --- gcc and ppc
    head_inc = None
    tmp = tempfile.TemporaryDirectory(prefix="editcheck_inc_")
    if any(f.startswith("include/") or f.endswith(".h") for f in files) and "gcc" not in skip:
        tar = subprocess.run(["git", "archive", "HEAD", "include"], capture_output=True, check=True).stdout
        subprocess.run(["tar", "-x", "-C", tmp.name], input=tar, check=True)
        head_inc = Path(tmp.name) / "include"
    frag_versions = {}                    # a fragment file configure.py compiles as it is -> the versions it applies to
    for u in frags:
        if not u.get("tu"):
            frag_versions.setdefault("src/" + (u.get("compile_source") or u["source"]), set()).update(u["matching_for"])

    def gcc_jobs(f):
        if f in frag_versions:
            return [(f, v) for v, _ in VERSIONS if v in frag_versions[f]]
        return [(f, None)]

    gjobs = [j for f in aff for j in gcc_jobs(f)]
    pjobs = []
    for f in aff:
        if f.endswith("_regional.c"):
            pjobs += [(f, v, n) for v, n in VERSIONS]
        elif f in frag_versions:
            pjobs += [(f, v, n) for v, n in VERSIONS if v in frag_versions[f]]
        else:
            pjobs.append((f, None, 0))
    direct = set(files)

    def gcc_run(j):
        f, v = j
        st, d = portcheck.gcc_check(f, port, head_inc, v)
        if st == "FAIL" and f not in direct and head_fails(f, v):    # reached through a header only: HEAD's text fails as well
            return ("also-HEAD", d)
        return st, d

    def head_fails(f, v):
        h = sh(["git", "show", "HEAD:" + f])
        if h.returncode != 0:
            return False
        with tempfile.TemporaryDirectory(prefix="editcheck_head_") as t:
            portcheck.head_mirror(Path(t), f, h.stdout, head_inc)
            r = sh([str(root / "tools/portable/gccone.sh"), "--warn", *(["--version", v] if v else []), f], cwd=t,
                   env=dict(os.environ, FZGX_PORT=port))
            return r.returncode != 0 or r.stdout.startswith("FAIL")

    def ppc_run(j):
        f, v, n = j
        if v and f.endswith("_regional.c"):
            return portcheck.ppc_check_regional(f, port, v, n)
        if v is None:
            return portcheck.ppc_check(f, port)
        # a fragment file configure.py compiles as it is: the probe with the defines of its own version
        p = sh(portcheck.ppc_cmd(port, f, v, n))
        if p.returncode == 0:
            return ("OK", "")
        h = sh(["git", "show", "HEAD:" + f])
        if h.returncode == 0:
            with tempfile.TemporaryDirectory(prefix="editcheck_ppc_") as t:
                portcheck.mirror(root / "src", Path(t) / "src", Path(f).relative_to("src").parts, h.stdout)
                if sh(portcheck.ppc_cmd(port, str(Path(t) / f), v, n, inc=str(root / "include"))).returncode != 0:
                    return ("also-HEAD", (p.stderr or p.stdout)[:600])
        return ("FAIL", (p.stderr or p.stdout)[:1500])

    gres, pres = {}, {}
    with ThreadPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        gf = [(j, pool.submit(gcc_run, j)) for j in gjobs] if "gcc" not in skip else []
        pf = [(j, pool.submit(ppc_run, j)) for j in pjobs] if "ppc" not in skip else []
        for j, fut in gf:
            try:
                gres[j] = fut.result()
            except Exception as e:                                 # a missing tool must not pass silently
                gres[j] = ("FAIL", f"{type(e).__name__}: {e}")
        for j, fut in pf:
            try:
                pres[j] = fut.result()
            except Exception as e:
                pres[j] = ("FAIL", f"{type(e).__name__}: {e}")

    if unit_fut:
        unit_fut.result()
    unit_pool.shutdown()
    differ = set()
    if unit_out:
        for m in re.finditer(r"^(?:DIFF|FAIL) (\S+)", unit_out["text"], re.M):
            differ.add(re.sub(r"\.[co]$", "", m.group(1)))
    unit_bad_unmapped = unit_out and unit_out["rc"] != 0 and not differ

    # --- rows
    table, details, bad = [], [], 0

    def twin_note(f):
        rel = f.removeprefix("src/")
        edited = set(files)
        if f.endswith(".h"):
            return ""
        hits = [u for u, how in regcheck.fragments_for(rel, frags, usa) if how in ("tu", "file")]
        if hits:                          # a fragment file: its USA twins
            names = sorted({x for u in hits for x in regcheck.usa_files_of(u, usa)} - {rel})
            names = [n for n in names if Path("src/" + n).is_file()]
            if not names:
                return ""
            ed = [n for n in names if "src/" + n in edited]
            return f"USA twin: {names[0]}{'+%d' % (len(names) - 1) if len(names) > 1 else ''} ({'edited' if ed else 'not edited'})"
        up = [u for u, how in regcheck.fragments_for(rel, frags, usa) if how == "usa"]
        if not up:
            return ""
        ffiles = sorted({regcheck.fragment_file(u) for u in up})
        un = [x for x in ffiles if "src/" + x not in edited]
        return (f"{len(ffiles)} PAL/JP twin file(s): {ffiles[0]}{'+%d' % (len(ffiles) - 1) if len(ffiles) > 1 else ''}"
                f" ({'all edited' if not un else str(len(un)) + ' not edited'})")

    for f in files:
        ms = members[f]
        g = [gres[j] for m in ms for j in gcc_jobs(m) if j in gres]
        p = [pres[j] for j in pres if j[0] in ms]
        un = sorted({n for m in ms for n in unit_names(m)})
        nd = sum(1 for n in un if n in differ)
        if not un:
            mw = "-"
        elif not unit_out:
            mw = "skipped"
        else:
            mw = f"{nd}/{len(un)}"
        fr = {(r["source"], r["ver"]): r for m in ms for r in freg.get(m, [])}
        fd = [r for r in fr.values() if r["status"] in ("DIFF", "FAIL")]
        nw = [r for r in fr.values() if r["status"] == "NEW"]
        if not fr:
            fcell = "-" if "reg" not in skip else "skipped"
        else:
            fcell = f"{len(fd)}/{len(fr) - len(nw)}" + (f" +{len(nw)} new" if nw else "")
        row = {"file": f, "gcc": cell(g), "ppc": cell(p), "mwcc": mw, "frag": fcell, "twin": twin_note(f)}
        if len(ms) > 1 or f.endswith(".h"):
            row["file"] = f"{f} (+{len(ms)} includers)"
        failing = (row["gcc"].split()[0] not in PASS and "gcc" not in skip) or (row["ppc"].split()[0] not in PASS and "ppc" not in skip) \
            or nd > 0 or bool(fd)
        row["ok"] = not failing
        bad += failing
        table.append(row)
        for st, d in g + p:
            if st not in PASS and d:
                details.append(f"--- {f}: {st}\n{d}")
        for r in fd:
            details.append(f"--- {f}: fragment {r['status']} {r['ver']} {r['source']} {r['detail']}")
        for n in un:
            if n in differ:
                details.append(f"--- {f}: MWCC object differs: {n} (see the unitcheck output below)")
    if unit_bad_unmapped:
        bad += 1
        details.append("--- unitcheck failed without naming a unit:\n" + unit_out["text"][-1500:])
    elif unit_out and unit_out["rc"] != 0:
        details.append("--- unitcheck output\n" + unit_out["text"][-2500:])

    extra = []
    # the host link: two non-static definitions in two fragments, a dangling extern, a symbol no committed file defines are
    # only visible when the objects are linked together (linkcheck.py: the selection of the version, its fragment units, a
    # real ld link). Default for a PAL/JP file (`*_regional.c`, a fragment file) with the versions it applies to; --link adds
    # GFZE01 for every file; --skip link drops all of it
    tus_versions = {}
    for u in frags:
        if u.get("tu"):
            tus_versions.setdefault("src/" + u["tu"], set()).update(u["matching_for"])
    links = {}
    if "link" not in skip:
        for f in aff:
            for v in sorted(tus_versions.get(f, set()) | frag_versions.get(f, set())):
                links.setdefault(v, []).append(f)
        if a.link:
            links.setdefault("GFZE01", []).extend(files)
    for v, lf in sorted(links.items()):
        p = sh([sys.executable, "tools/portable/linkcheck.py", "--version", v, "--jobs", str(min(a.jobs, 4)), "--files", *sorted(set(lf))])
        last = (p.stdout.strip().splitlines() or [""])[-1]
        extra.append((f"linkcheck {v}", "OK" if p.returncode == 0 else "FAIL", f"{len(set(lf))} file(s): {last}"))
        if p.returncode:
            bad += 1
            details.append(f"--- linkcheck {v}\n" + (p.stdout + p.stderr)[-2500:])
    if a.lint:
        p = sh(["uv", "run", "tools/fzgx.py", "lint"])
        last = (p.stdout.strip().splitlines() or [""])[-1]
        ok = p.returncode == 0 and last.startswith("0 finding")
        extra.append(("lint", "OK" if ok else "FAIL", last))
        if not ok:
            bad += 1
            details.append("--- lint\n" + (p.stdout + p.stderr)[-1500:])

    hdr = ("file", "gcc", "ppc32", "mwcc differ/units", "frag differ/compared", "twin")
    w = [max(len(hdr[i]), *(len(str(r[k])) for r in table)) for i, k in enumerate(("file", "gcc", "ppc", "mwcc", "frag", "twin"))]
    print()
    print("  ".join(h.ljust(w[i]) for i, h in enumerate(hdr)).rstrip())
    for r in table:
        print(("  ".join(str(r[k]).ljust(w[i]) for i, k in enumerate(("file", "gcc", "ppc", "mwcc", "frag", "twin")))).rstrip()
              + ("" if r["ok"] else "   <-- FAIL"))
    for n, s, d in extra:
        print(f"{n}: {s} {d}")
    if unit_out:
        print("unitcheck:", (unit_out["text"].strip().splitlines() or ["(no output)"])[-1])
    for d in details:
        print("\n" + d)
    if a.json:
        Path(a.json).write_text(json.dumps({"files": table, "extra": extra, "details": details, "failing": bad}, indent=1))
    print(f"\neditcheck: {'FAIL' if bad else 'OK'} ({bad} failing)")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
