#!/usr/bin/env python3
"""A per-file audit run (`--only FILE`) must give the rows of FILE that the whole-tree run gives (r790).

  python3 tools/portable/onlycheck.py [--files F.c ...] [--per-tool N] [--tools a,b] [--whole-dir DIR] [--jobs N] [--parallel P]
                                      [--timeout SECS] [--scripts DIR] [--no-regional] [--json OUT] [--list]

Why: a check of one changed file (`<audit>.py --only src/rel/main_rel/car.c`) is only worth anything when it sees what auditall sees. Most audits
narrow the set of files they PARSE with `--only` (`_clang.source_files`), and an audit that follows a value or a type across files (a callee's
prototype, a global written elsewhere, a record another file defines, a dataflow edge) then loses the other half: it returns fewer rows than the
whole tree for the same file, and the finding is missed by the per-file check and seen by auditall (r780: uidx, sibview, fnptr, imgaddr, trunc,
libembed, viewshift). The rule since r790: `--only` narrows what an audit REPORTS, never what it reads (`_only.read_all(argv)` for the parse, `_only.keep()` for the rows);
the parse-cache key ignores `--only`, so a per-file run finds the entries of the whole-tree run (it is run with auditall's own flags: `--regional`).

What it does: for each audit of auditall.TOOLS that has a command line of its own (not the .sh ones, not linkcheck/gccsweep), it takes the
whole-tree rows of the last auditall run (`<whole-dir>/<tool>.json`, default .fzgx/portable/auditall_cache: the adapted findings, which a full
`auditall.py --check` leaves there) and, for a sample of files, runs the audit with `--only FILE` and the same adapter. The keys of the rows whose
`file` is FILE must be the same sets. A key only in the whole tree is a row the per-file run misses (the defect this tool exists for); a key only
in the per-file run is a row the whole tree does not have (a stale cache, or an audit that reads less when it is given the whole tree).

The sample: every file named by `--files`, plus for each audit its `--per-tool` (default 2) files with the most rows in the whole tree (the
first one and the middle one of that ranking), because a file with no row can only show an extra one. `--tools` narrows the audits.
`--scripts DIR` runs the audits of another tools/portable (`git archive REV tools/portable tools/fzgx | tar -x -C D`, then `--scripts D/tools/portable`):
the 'before' of a fix, with today's adapters and whole-tree rows. `lp64` narrows the parse on purpose (`--index`): its differences are listed as `narrow`.
Exit status 1 when a pair differs, 2 when a run fails, 0 otherwise. The whole-tree cache must be of the tree being checked (run
`auditall.py --check` first, or name the cache of another run with `--whole-dir`, auditall's `--cache-dir`).
Run it at `nice -n 15` from the repository root; a pair takes the time of one audit run on one file (seconds to a few minutes).
"""
import argparse
import json
import os
import subprocess
import sys
import tempfile
import time
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import auditall as A  # noqa: E402

# audits that have no `--only` of their own: scripts of another kind (the GCC run, the host link) or a sweep with a version flag
NO_ONLY = {"gccall", "linkcheck", "gccsweep", "twin", "textobj"}


# audits whose `--only` narrows the parse on purpose, with the way to get the whole tree's rows: a difference is listed, not counted
BY_DESIGN = {
    "lp64": "--only parses only the matching files: X, P and C-infer join the definitions of every file; `--index REPORT.json` (the x_defs/p_defs of a "
            "whole-tree report) gives a narrow run the rest of the tree (a warning says so on stderr)",
}


def whole_rows(whole_dir, tool):
    p = Path(whole_dir) / f"{tool}.json"
    if not p.exists():
        return None
    try:
        return json.loads(p.read_text())["findings"]
    except (OSError, ValueError, KeyError):
        return None


def only_run(tool, file, jobs, timeout, tmp, scripts=None, no_regional=False):
    """The adapted findings of `<audit> --only FILE`, or an error string."""
    script, extra, adapter, _fast = A.TOOLS[tool]
    out = Path(tmp) / f"{tool}.{abs(hash(file))}.json"
    cmd = [sys.executable, str(Path(scripts or A.PORT) / script)] + ([] if tool in A.NO_JOBS else ["--jobs", str(jobs)]) + ["--json", str(out)] + extra
    # the flags of auditall's own run (`--regional` for the audits of A.REGIONAL: the PAL/JP units are parsed too and the rows of a `*_regional.c` are
    # theirs), so that the parse cache of a whole-tree run serves this one; the units' paths hold the file's name, not its directory
    regional = tool in A.REGIONAL and not no_regional
    cmd += ["--only", Path(file).stem if file.endswith("_regional.c") else file] + (["--regional"] if regional else [])
    env = dict(os.environ, PYTHONHASHSEED="0")
    try:
        p = subprocess.run(cmd, cwd=A.ROOT, env=env, capture_output=True, text=True, timeout=timeout)
    except subprocess.TimeoutExpired:
        return f"timeout after {timeout}s"
    if p.returncode not in A.OK_RC.get(tool, (0,)) or "Traceback (most recent call last)" in p.stderr:
        return f"exit status {p.returncode}: " + " | ".join(p.stderr.strip().splitlines()[-3:])
    try:
        return adapter(json.loads(out.read_text()))
    except Exception as e:  # noqa: BLE001
        return f"cannot read the rows: {type(e).__name__}: {e}"


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--files", nargs="*", default=[])
    ap.add_argument("--per-tool", type=int, default=2)
    ap.add_argument("--tools")
    ap.add_argument("--whole-dir", default=str(A.CACHE_DIR))
    ap.add_argument("--jobs", type=int, default=2)
    ap.add_argument("--parallel", type=int, default=3)
    ap.add_argument("--timeout", type=int, default=1800)
    ap.add_argument("--json")
    ap.add_argument("--scripts", help="run the audits of this tools/portable directory (a `git archive` of an older revision: the 'before' of an audit fix); "
                    "the adapters and the whole-tree rows are the current ones")
    ap.add_argument("--no-regional", action="store_true", help="without the PAL/JP fragment units (auditall's flag; the parse cache of a run with it is another one)")
    ap.add_argument("--list", action="store_true", help="print the pairs and stop")
    a = ap.parse_args()
    tools = [t for t in (a.tools.split(",") if a.tools else A.ORDER) if t in A.TOOLS]
    pairs, notes = [], []
    for t in tools:
        if t in NO_ONLY or A.TOOLS[t][0].endswith(".sh"):
            notes.append(f"{t}: no --only form")
            continue
        rows = whole_rows(a.whole_dir, t)
        if rows is None:
            notes.append(f"{t}: no whole-tree rows in {a.whole_dir} (run auditall.py first)")
            continue
        by = Counter(r["file"] for r in rows if r["file"].endswith(".c") and (A.ROOT / r["file"]).exists())
        ranked = [f for f, _ in by.most_common()]
        pick = []
        if ranked:
            pick = [ranked[0]] + ([ranked[len(ranked) // 2]] if a.per_tool > 1 and len(ranked) > 2 else [])
            pick += [f for f in ranked[1:] if f not in pick][:max(0, a.per_tool - 2)]
        for n, f in enumerate(dict.fromkeys(pick + list(a.files))):
            pairs.append((n, t, f))
    # round robin over the audits: the pairs that run together are of different audits (the first pair of an audit fills its parse cache, two
    # pairs of one audit at once would parse the same files twice)
    pairs = [(t, f) for _, t, f in sorted(pairs, key=lambda x: x[0])]
    if a.list:
        for t, f in pairs:
            print(t, f)
        return 0
    results = {}
    (A.ROOT / ".fzgx/portable").mkdir(parents=True, exist_ok=True)
    tmp = tempfile.mkdtemp(prefix="onlycheck", dir=A.ROOT / ".fzgx/portable")

    def one(pair):
        t, f = pair
        t0 = time.time()
        return pair, only_run(t, f, a.jobs, a.timeout, tmp, a.scripts, a.no_regional), time.time() - t0

    bad = err = 0
    with ThreadPoolExecutor(max_workers=a.parallel) as ex:
        for (t, f), got, secs in ex.map(one, pairs):
            whole = {A.key_of(t, r) for r in whole_rows(a.whole_dir, t) if r["file"] == f}
            if isinstance(got, str):
                err += 1
                print(f"ERROR {t} {f}: {got}", flush=True)
                results[f"{t}|{f}"] = {"error": got}
                continue
            only = {A.key_of(t, r) for r in got if r["file"] == f}
            miss, extra = sorted(whole - only), sorted(only - whole)
            results[f"{t}|{f}"] = {"whole": len(whole), "only": len(only), "missing": miss, "extra": extra}
            by_design = (miss or extra) and t in BY_DESIGN
            if (miss or extra) and not by_design:
                bad += 1
            print(f"{'narrow' if by_design else 'DIFF' if miss or extra else 'ok  '} {t:10} {f}: whole {len(whole)} only {len(only)} ({secs:.0f}s)"
                  + (f"  [by design: {BY_DESIGN[t]}]" if by_design else ""), flush=True)
            for k in miss:
                print(f"    only-run MISSES  {k}")
            for k in extra:
                print(f"    only-run EXTRA   {k}")
    for n in notes:
        print("note:", n)
    print(f"onlycheck: {len(pairs)} pair(s), {bad} differ, {err} failed")
    if a.json:
        Path(a.json).write_text(json.dumps({"pairs": results, "notes": notes}, indent=1))
    return 2 if err and not bad else (1 if bad else 0)


if __name__ == "__main__":
    sys.exit(main())
