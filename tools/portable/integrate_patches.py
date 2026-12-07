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

Then, unless --no-gate or a patch conflicted (--gate-anyway): `tools/portable/gate.py --versions GFZE01,GFZP01` (lint, locks,
every MWCC unit compared with the baseline, `configure.py` + `ninja` + `dtk shasum -c` for USA and PAL, portcheck, tucensus,
devices not up; it holds the build locks). --gate-arg ARG (repeatable) passes more options (`--gate-arg=--quick`, `--gate-arg=--accept`).

--rollback: when a patch conflicts or the gate fails, every patch this run applied is reversed with `git apply -R`, in the opposite
order (a PARTIAL one is left, and listed). Nothing here uses checkout, restore, reset or stash.
--check-only: only `git apply --check` of each patch against the tree as it would be after the patches before it (the earlier ones are
applied to a scratch copy of the touched files, never to the tree), no change at all.
--independent: first `tools/fzgx/tu_patch.py check` of the set (each patch alone, every pair in both orders, the whole set in both
directions): says whether the order matters. Use it before the round when the patches come from different agents.
--report F.json: the result per patch (mode, status, files, conflicts) as JSON.

Exit status: 0 everything applied (and the gate passed), 1 a conflict or a failed gate, 2 a tool error.
"""
import argparse
import json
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


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("patches", nargs="*")
    ap.add_argument("--list", help="a file with one patch per line")
    ap.add_argument("--reject", action="store_true", help="a patch that does not apply is applied with --reject (PARTIAL)")
    ap.add_argument("--stop", action="store_true", help="stop at the first conflict")
    ap.add_argument("--rollback", action="store_true", help="reverse what was applied when a patch conflicts or the gate fails")
    ap.add_argument("--no-gate", action="store_true")
    ap.add_argument("--gate-anyway", action="store_true", help="run the gate although a patch conflicted")
    ap.add_argument("--gate-arg", action="append", default=[], help="extra gate.py option (repeatable)")
    ap.add_argument("--versions", default="GFZE01,GFZP01")
    ap.add_argument("--check-only", action="store_true")
    ap.add_argument("--independent", action="store_true", help="tu_patch.py check of the set before applying")
    ap.add_argument("--report", help="JSON report")
    a = ap.parse_args()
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
            cp = git_apply(root, p, mode, "-R")
            print(f"ROLLBACK {p.name}: " + ("reversed" if cp.returncode == 0 else "FAILED: " + cp.stderr.strip().splitlines()[0]))
            if cp.returncode == 0:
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
