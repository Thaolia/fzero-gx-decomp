#!/usr/bin/env python3
"""Apply a list of patches in order, report the conflicts, then build and run the gate: the integrator's round in one command.

  python3 tools/portable/integrate_patches.py [OPTIONS] PATCH [PATCH ...]
  python3 tools/portable/integrate_patches.py [OPTIONS] --list ORDER.txt     (one patch per line, `#` comments, relative to the list)

Run from anywhere in the repository (it moves to the top level). For each patch, in the order given:

  1. `git apply --check`. A patch written by the TU tools (rel_hoist.py --patch, fzgx tu-collapse --patch, tu_patch.py: one line
     of leading context and none after) is applied with `--unidiff-zero`: the mode is taken from the patch's own header line
     (`# apply with: git apply --unidiff-zero ...`), else tried plain and then with --unidiff-zero.
  2. it applies, or the conflict is reported: the files and lines git names, and which earlier patch of this run touched the same
     file (the usual cause: two patches editing neighbouring lines of units.json, a baseline or a doc). The run goes on with the
     next patch (--stop to stop at the first conflict).
  3. --reject: a patch that does not apply is applied with `git apply --reject` (the hunks that fit, the others in FILE.rej); the .rej
     files are listed and the patch counts as PARTIAL (it cannot be rolled back by this tool). Off by default: a partial apply on a
     dirty tree is hard to undo.

  3b. --fuzz N (r15): a patch that `git apply` refuses is tried with GNU patch: `patch -p1 -F N --no-backup-if-mismatch --dry-run` first (every hunk
     must fit, with up to N lines of context ignored and any offset), then the real run, which leaves no FILE.orig and no FILE.rej (a stray one
     created by the run is removed, one that existed before is never touched). The patch is reported as `APPLIED-FUZZ` with the fuzz it needed and
     is NOT counted as a clean apply: read it (the context around the change is not what the patch's author saw). A patch that does not fit even
     so is a CONFLICT and nothing of it is applied (the dry run decides; no PARTIAL). --fuzz runs before --reject. Round 14: the third of ten
     agents' patches to the same JSON list failed `git apply`, the lead typed `patch -p1 -F3` by hand and it left examples.json.orig.

Then, unless --no-gate or a patch conflicted (--gate-anyway): `tools/portable/gate.py --versions GFZE01,GFZP01` (lint, locks,
every MWCC unit compared with the baseline, `configure.py` + `ninja` + `dtk shasum -c` for USA and PAL, portcheck, tucensus,
devices not up; it holds the build locks). --gate-arg ARG (repeatable) passes more options (`--gate-arg=--quick`, `--gate-arg=--accept`).

--rollback: when a patch conflicts or the gate fails, every patch this run applied is reversed with `git apply -R` (an APPLIED-FUZZ one with
`patch -R`, same --no-backup-if-mismatch), in the opposite order (a PARTIAL one is left, and listed). Nothing here uses checkout, restore, reset or stash.
--check-only: only `git apply --check` of each patch against the tree as it would be after the patches before it (the earlier ones are
applied to a scratch copy of the touched files, never to the tree), no change at all.
--independent: first `tools/fzgx/tu_patch.py check` of the set (each patch alone, every pair in both orders, the whole set in both
directions): says whether the order matters. Use it before the round when the patches come from different agents.
--report F.json: the result per patch (mode, status, files, conflicts, fuzz) as JSON.
--selftest: a scratch git repository with one exact patch, one whose context is off by a line, one that cannot fit, and the rollback; exit 0 when
every check holds (needs `patch`). INTEGRATE_PATCHES_UNDER_TEST=SCRIPT runs the same checks on another copy of the script (the proof against the old one).

Exit status: 0 everything applied (and the gate passed), 1 a conflict or a failed gate, 2 a tool error.
"""
import argparse
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path


def sh(cmd, cwd=None, **kw):
    return subprocess.run(cmd, cwd=cwd, capture_output=True, text=True, errors="replace", **kw)


def toplevel():
    cp = sh(["git", "rev-parse", "--show-toplevel"])
    if cp.returncode:
        raise SystemExit("integrate_patches: not inside a git repository")
    return Path(cp.stdout.strip())


def files_of(text):
    """Repository paths a patch touches (git's `a/` and `b/` forms, /dev/null excluded)."""
    out = []
    for m in re.finditer(r"^(?:---|\+\+\+) (?:[ab]/)?(\S+)", text, re.M):
        p = m.group(1)
        if p != "/dev/null" and p not in out:
            out.append(p)
    return out


def declared_zero(text):
    head = "\n".join(text.splitlines()[:5])
    return "--unidiff-zero" in head


def git_apply(root, patch, mode, *opts):
    return sh(["git", "apply", *mode, *opts, str(patch)], cwd=root)


def patch_cmd(fuzz, *opts):
    return ["patch", "-p1", "-F", str(fuzz), "--no-backup-if-mismatch", "-s", *opts]


def stray_files(root, files):
    """FILE.orig / FILE.rej next to the files a patch touches that exist now."""
    return {f + ext for f in files for ext in (".orig", ".rej") if (root / (f + ext)).exists()}


def fuzz_apply(root, patch, fuzz, reverse=False):
    """GNU patch with a dry run first. Returns (ok, text, strays created by this call, which were removed again)."""
    files = files_of(patch.read_text(errors="replace"))
    before = stray_files(root, files)
    opts = ["-R"] if reverse else []
    dry = sh(patch_cmd(fuzz, *opts, "--dry-run", "-i", str(patch)), cwd=root)
    if dry.returncode:
        return False, (dry.stdout + dry.stderr).strip(), []
    cp = sh(patch_cmd(fuzz, *opts, "-i", str(patch)), cwd=root)
    new = sorted(stray_files(root, files) - before)
    for f in new:
        (root / f).unlink()
    return cp.returncode == 0, (cp.stdout + cp.stderr).strip(), new


def conflicts(err):
    """[(file, line or None)] from git apply's error text."""
    out = []
    for m in re.finditer(r"error: patch failed: (.+?):(\d+)", err):
        out.append((m.group(1), int(m.group(2))))
    for m in re.finditer(r"error: (.+?): patch does not apply", err):
        if not any(f == m.group(1) for f, _ in out):
            out.append((m.group(1), None))
    for m in re.finditer(r"error: (.+?): does not exist in (?:index|working tree)", err):
        out.append((m.group(1), None))
    return out


def read_list(path):
    base = Path(path).resolve().parent
    out = []
    for ln in Path(path).read_text().splitlines():
        ln = ln.split("#", 1)[0].strip()
        if ln:
            p = Path(ln)
            out.append(p if p.is_absolute() else base / p)
    return out


def check_only(root, patches, modes):
    """`git apply --check` of each patch on a scratch copy that already holds the patches before it."""
    with tempfile.TemporaryDirectory() as td:
        scratch = Path(td)
        res = []
        for p in patches:
            text = p.read_text(errors="replace")
            for f in files_of(text):
                dst, src = scratch / f, root / f
                if not dst.exists() and src.is_file():
                    dst.parent.mkdir(parents=True, exist_ok=True)
                    shutil.copy(src, dst)
            for mode in modes(text):
                cp = sh(["git", "apply", *mode, str(p)], cwd=scratch)
                if cp.returncode == 0:
                    res.append((p, mode, None))
                    break
            else:
                res.append((p, None, cp.stderr.strip()))
        return res


def selftest():
    """Scratch repository: an exact patch, a patch with one wrong context line, a patch that cannot fit, a two-file patch whose second file cannot fit."""
    scratch = Path(tempfile.mkdtemp(prefix="integrate_selftest."))
    bad = []
    me = str(Path(os.environ.get("INTEGRATE_PATCHES_UNDER_TEST") or __file__).resolve())      # the proof against the old script: it fails the --fuzz checks

    def check(label, ok, why=""):
        print(f"{'ok  ' if ok else 'FAIL'} {label}{'' if ok else '  (' + str(why) + ')'}")
        if not ok:
            bad.append(label)

    def git(repo, *args):
        return subprocess.run(["git", "-C", str(repo), "-c", "user.email=t@t", "-c", "user.name=t", *args], capture_output=True, text=True)

    def lines(n, over=None):
        over = over or {}
        return "".join(over.get(i, f"line {i}") + "\n" for i in range(1, n + 1))

    def diff_of(a, b, name="data.txt"):
        d = scratch / "d"
        d.mkdir(exist_ok=True)
        (d / "a").write_text(a)
        (d / "b").write_text(b)
        out = subprocess.run(["git", "diff", "--no-index", "--no-color", "a", "b"], cwd=d, capture_output=True, text=True).stdout
        return out.replace("a/a", "a/" + name).replace("b/b", "b/" + name)
    base = lines(40)
    exact = diff_of(base, lines(40, {5: "line 5 EXACT"}))
    # the author's tree had another line 22: the hunk around line 20 has one context line that is not the repository's
    fuzzy = diff_of(lines(40, {22: "author's own line 22"}), lines(40, {20: "line 20 FUZZ", 22: "author's own line 22"}))
    nofit = diff_of(lines(40, {10: "line 10 is not here"}), lines(40, {10: "line 10 changed"}))
    # the second file's hunk removes a line that the repository's other.txt does not hold
    two = diff_of(base, lines(40, {30: "line 30 TWO"}), "data.txt") + diff_of("x\nq\nz\n", "x\nY\nz\n", "other.txt")
    pf = {}
    for n, t in (("exact", exact), ("fuzzy", fuzzy), ("nofit", nofit), ("two", two)):
        pf[n] = scratch / f"{n}.patch"
        pf[n].write_text(t)

    def repo(name):
        r = scratch / name
        r.mkdir()
        git(r, "init", "-q")
        (r / "data.txt").write_text(base)
        (r / "other.txt").write_text("x\ny\nz\n")
        git(r, "add", "-A")
        git(r, "commit", "-qm", "base")
        return r

    def run(r, *args):
        cp = subprocess.run([sys.executable, me, "--no-gate", *args], cwd=r, capture_output=True, text=True)
        return cp.returncode, cp.stdout + cp.stderr

    def strays(r):
        return sorted(os.path.relpath(os.path.join(d, f), r) for d, _s, fs in os.walk(r) if ".git" not in d.split(os.sep) for f in fs if f.endswith((".orig", ".rej")))
    r = repo("plain")
    rc, out = run(r, str(pf["exact"]), str(pf["fuzzy"]))
    check("without --fuzz the off-context patch is a CONFLICT (the round-14 case)", rc == 1 and "CONFLICT fuzzy.patch" in out and "APPLIED  exact.patch" in out, out)
    r = repo("fuzz")
    (r / "data.txt.orig").write_text("mine\n")
    rc, out = run(r, "--fuzz", "3", str(pf["exact"]), str(pf["fuzzy"]))
    text = (r / "data.txt").read_text().splitlines()
    check("--fuzz 3 applies it and says so (APPLIED-FUZZ, exit 0)", rc == 0 and "APPLIED-FUZZ fuzzy.patch" in out and "line 20 FUZZ" in text and "line 5 EXACT" in text, out)
    check("... leaves no new .orig / .rej and does not touch an existing one", strays(r) == ["data.txt.orig"] and (r / "data.txt.orig").read_text() == "mine\n", strays(r))
    r = repo("fuzz0")
    rc, out = run(r, "--fuzz", "0", str(pf["fuzzy"]))
    check("--fuzz 0 is a real setting: the patch is tried with -F 0, does not fit, stays a CONFLICT", rc == 1 and "`patch -F 0` does not fit" in out and strays(r) == [], out)
    r = repo("nofit")
    rc, out = run(r, "--fuzz", "3", str(pf["nofit"]))
    check("--fuzz 3 does not rescue a patch that cannot fit: CONFLICT, nothing written, no .rej", rc == 1 and "CONFLICT nofit.patch" in out and (r / "data.txt").read_text() == base
          and strays(r) == [], out)
    r = repo("two")
    rc, out = run(r, "--fuzz", "3", str(pf["two"]))
    check("a two-file patch with one file that cannot fit applies NOTHING (dry run), not even the file that fits",
          rc == 1 and "CONFLICT two.patch" in out and (r / "data.txt").read_text() == base and strays(r) == [], out)
    r = repo("rollback")
    rc, out = run(r, "--fuzz", "3", "--rollback", str(pf["exact"]), str(pf["fuzzy"]), str(pf["nofit"]))
    check("--rollback reverses the exact and the APPLIED-FUZZ patch when a later one conflicts", rc == 1 and "ROLLBACK fuzzy.patch: reversed" in out and
          (r / "data.txt").read_text() == base and strays(r) == [], out)
    rc, out = run(repo("help"), "--fuzz", "12", str(pf["exact"]))
    check("--fuzz 12 is a usage error", rc == 2, out)
    print(f"integrate_patches selftest: {'FAIL' if bad else 'PASS'} (scratch {scratch}, delete it with your own tools)")
    return 1 if bad else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("patches", nargs="*")
    ap.add_argument("--list", help="a file with one patch per line")
    ap.add_argument("--reject", action="store_true", help="a patch that does not apply is applied with --reject (PARTIAL)")
    ap.add_argument("--fuzz", type=int, metavar="N", help="a patch git apply refuses is tried with `patch -p1 -F N` (dry run first, no .orig/.rej), reported APPLIED-FUZZ")
    ap.add_argument("--stop", action="store_true", help="stop at the first conflict")
    ap.add_argument("--rollback", action="store_true", help="reverse what was applied when a patch conflicts or the gate fails")
    ap.add_argument("--no-gate", action="store_true")
    ap.add_argument("--gate-anyway", action="store_true", help="run the gate although a patch conflicted")
    ap.add_argument("--gate-arg", action="append", default=[], help="extra gate.py option (repeatable)")
    ap.add_argument("--versions", default="GFZE01,GFZP01")
    ap.add_argument("--check-only", action="store_true")
    ap.add_argument("--independent", action="store_true", help="tu_patch.py check of the set before applying")
    ap.add_argument("--report", help="JSON report")
    ap.add_argument("--selftest", action="store_true", help="the fuzz fallback, the conflict report and the rollback on a scratch repository")
    a = ap.parse_args()
    if a.selftest:
        return selftest()
    if a.fuzz is not None and not 0 <= a.fuzz <= 9:
        ap.error("--fuzz N: N is a number of context lines, 0 to 9")
    root = toplevel()
    patches = [Path(p).resolve() for p in a.patches] + (read_list(a.list) if a.list else [])
    if not patches:
        ap.error("no patch")
    for p in patches:
        if not p.is_file():
            print(f"integrate_patches: {p}: no such file", file=sys.stderr)
            return 2

    def modes(text):
        return [["--unidiff-zero"], []] if declared_zero(text) else [[], ["--unidiff-zero"]]

    if a.independent:
        cp = sh([sys.executable, str(root / "tools/fzgx/tu_patch.py"), "check", *map(str, patches), "--root", str(root)])
        print((cp.stdout + cp.stderr).rstrip())
        if cp.returncode:
            print("integrate_patches: the patches are not independent (see above): the order matters")

    if a.check_only:
        bad = 0
        for p, mode, err in check_only(root, patches, modes):
            if err is None:
                print(f"OK       {p.name}  ({'--unidiff-zero' if mode else 'plain'})")
            else:
                bad += 1
                print(f"CONFLICT {p.name}: " + (", ".join(f"{f}:{ln}" if ln else f for f, ln in conflicts(err)) or err.splitlines()[0]))
        return 1 if bad else 0

    touched = {}      # file -> patches of this run that changed it
    applied, rows, stop = [], [], False
    for p in patches:
        text = p.read_text(errors="replace")
        fl = files_of(text)
        row = {"patch": str(p), "files": fl, "status": None, "mode": None, "conflicts": [], "rej": []}
        rows.append(row)
        if stop:
            row["status"] = "SKIPPED"
            continue
        ok_mode = None
        err = ""
        for mode in modes(text):
            cp = git_apply(root, p, mode, "--check")
            if cp.returncode == 0:
                ok_mode = mode
                break
            err = err or cp.stderr
        if ok_mode is not None:
            cp = git_apply(root, p, ok_mode)
            if cp.returncode:
                print(f"integrate_patches: git apply failed after a successful --check: {cp.stderr.strip()}", file=sys.stderr)
                return 2
            row.update(status="APPLIED", mode="--unidiff-zero" if ok_mode else "plain")
            applied.append((p, ok_mode))
            for f in fl:
                touched.setdefault(f, []).append(p.name)
            print(f"APPLIED  {p.name}  ({row['mode']}, {len(fl)} file(s))")
            continue
        row["conflicts"] = [{"file": f, "line": ln, "earlier": [n for n in touched.get(f, [])]} for f, ln in conflicts(err)]
        if a.fuzz is not None and shutil.which("patch"):
            ok, ptext, strays = fuzz_apply(root, p, a.fuzz)
            if ok:
                row.update(status="APPLIED-FUZZ", mode=f"patch -F {a.fuzz}", strays_removed=strays)
                applied.append((p, "fuzz"))
                for f in fl:
                    touched.setdefault(f, []).append(p.name)
                print(f"APPLIED-FUZZ {p.name}  (git apply refused it; `patch -p1 -F {a.fuzz}` fitted every hunk, {len(fl)} file(s); read it: its context moved)"
                      + (f"; removed {', '.join(strays)}" if strays else ""))
                for ln in ptext.splitlines()[:6]:
                    print("    " + ln)
                continue
            print(f"integrate_patches: {p.name}: `patch -F {a.fuzz}` does not fit it either (dry run, nothing applied): " + (ptext.splitlines() or ["?"])[0])
        elif a.fuzz is not None:
            print("integrate_patches: --fuzz needs the `patch` program, not found: the patch is judged by git apply alone", file=sys.stderr)
        if a.reject:
            mode = modes(text)[0]
            before = set(root.rglob("*.rej"))
            cp = git_apply(root, p, mode, "--reject")
            row["rej"] = sorted(str(q.relative_to(root)) for q in set(root.rglob("*.rej")) - before)
            row.update(status="PARTIAL", mode="--unidiff-zero" if mode else "plain")
            for f in fl:
                touched.setdefault(f, []).append(p.name)
            print(f"PARTIAL  {p.name}: the hunks that fit are applied; rejects: {', '.join(row['rej']) or 'none listed'}")
        else:
            row["status"] = "CONFLICT"
            print(f"CONFLICT {p.name}")
        for c in row["conflicts"]:
            prev = f"  (earlier in this run: {', '.join(c['earlier'])})" if c["earlier"] else "  (no earlier patch of this run touched it: the tree differs from the patch's base)"
            print(f"    {c['file']}{':' + str(c['line']) if c['line'] else ''}{prev}")
        if a.stop:
            stop = True

    bad = [r for r in rows if r["status"] in ("CONFLICT", "PARTIAL", "SKIPPED")]
    gate_rc = None
    if not a.no_gate and (not bad or a.gate_anyway):
        cmd = [sys.executable, str(root / "tools/portable/gate.py"), "--versions", a.versions, *a.gate_arg]
        print("integrate_patches: gate: " + " ".join(cmd[1:]), flush=True)
        gate_rc = subprocess.run(cmd, cwd=root).returncode
        print(f"integrate_patches: gate {'PASSED' if gate_rc == 0 else f'FAILED (rc {gate_rc})'}")
    elif not a.no_gate:
        print("integrate_patches: gate not run (a patch conflicted; --gate-anyway runs it)")

    failed = bool(bad) or (gate_rc not in (None, 0))
    if failed and a.rollback:
        keep = [r for r in rows if r["status"] == "PARTIAL"]
        for p, mode in reversed(applied):
            if mode == "fuzz":
                ok, ptext, _strays = fuzz_apply(root, p, a.fuzz, reverse=True)
                fail = (ptext.splitlines() or ["?"])[0]
            else:
                cp = git_apply(root, p, mode, "-R")
                ok, fail = cp.returncode == 0, (cp.stderr.strip().splitlines() or ["?"])[0]
            print(f"ROLLBACK {p.name}: " + ("reversed" if ok else "FAILED: " + fail))
            if ok:
                for r in rows:
                    if r["patch"] == str(p):
                        r["status"] = "ROLLED-BACK"
        if keep:
            print("integrate_patches: left in the tree (PARTIAL, cannot be reversed here): " + ", ".join(Path(r["patch"]).name for r in keep))

    n = {s: sum(1 for r in rows if r["status"] == s) for s in sorted({r["status"] for r in rows})}
    print("integrate_patches: " + ", ".join(f"{v} {k}" for k, v in n.items()) + (f"; gate rc {gate_rc}" if gate_rc is not None else ""))
    if a.report:
        Path(a.report).write_text(json.dumps({"rows": rows, "gate_rc": gate_rc}, indent=1) + "\n")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
