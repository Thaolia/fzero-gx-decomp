#!/usr/bin/env python3
"""Counts and checks the "compiler-diff device" markers of src/ and include/ (docs/ASM_POLICY.md): the total the gate compares, without a grep by hand.

  python3 tools/portable/devicecheck.py [--expect N | --max N] [--rev REV] [--max-gap N] [--strict] [--list] [--json OUT]

Run it from anywhere (it moves to the repository root). It reads the working tree (tracked files and untracked ones that git does not
ignore, as the gate's `git grep --untracked` does); with --rev it also prints the count of that revision (`git grep -c`).

TOTAL     the number of LINES that hold `compiler-diff device` in src/ and include/: the number the gate's `devices` step compares
          with HEAD's (r730: 794; r720 removed the 27 `__rlwnm` markers, whose intrinsic is original code). Exit 1 when it differs
          from --expect or grows past --max.
ERRORS (exit 1)
  not-comment  the marker is not inside a comment (a string, live code, a macro body): MWCC and GCC would read it as code
  forbidden    a marker on or within --max-gap lines of a use of an intrinsic or helper that is original code and carries no marker
               (FORBIDDEN below: `__rlwnm` since r720; `spline_flag_set`), or a marker whose own comment names it
WARNINGS (exit 1 with --strict; the integrator reads them, a fix may be a move of the comment)
  orphan       the comment holds no code line within --max-gap (default 3) lines before its first line, after its last line, or on them:
               the marker is far from the code it marks (found by hand in r720: a comment 5 lines above its helper)
  adjacent     two marker comments of one place counted twice (same comment, several markers: informative, never an error)
The lexer knows /* */ and // comments, string and character literals and line continuations of `//`; a file it cannot lex to the end
(unterminated comment) is reported as an error.
"""
import argparse
import json
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MARK = "compiler-diff device"
DIRS = ("src", "include")
# original code that must never carry a marker (docs/PORTABLE_TYPES.md r720, owner go 2026-12-08/09)
FORBIDDEN = {
    "__rlwnm": "the rotate intrinsic is original code (r720 removed its 27 markers)",
    "spline_flag_set": "the helper is original code (r720)",
}


def files():
    out = subprocess.run(["git", "ls-files", "-c", "-o", "--exclude-standard", "-z", "--", *DIRS], capture_output=True, cwd=ROOT).stdout
    return [f for f in out.decode().split("\0") if f and (ROOT / f).is_file()]


def lex(text):
    """[(kind, start_line, end_line, body)] of the comments of `text` (1-based lines) and the set of lines that hold code.
    kind is "block" or "line". Raises ValueError for an unterminated comment."""
    comments, code = [], set()
    i, n, line = 0, len(text), 1
    while i < n:
        c = text[i]
        if c == "\n":
            line += 1
            i += 1
        elif c in " \t\r\f\v":
            i += 1
        elif text.startswith("/*", i):
            j = text.find("*/", i + 2)
            if j < 0:
                raise ValueError(f"unterminated comment at line {line}")
            body = text[i:j + 2]
            end = line + body.count("\n")
            comments.append(("block", line, end, body))
            line, i = end, j + 2
        elif text.startswith("//", i):
            j = i
            start = line
            while True:                         # a line comment goes on over a trailing backslash
                k = text.find("\n", j)
                k = n if k < 0 else k
                cont = text[j:k].rstrip("\r").endswith("\\")
                if not cont or k >= n:
                    break
                j = k + 1
                line += 1
            comments.append(("line", start, line, text[i:k]))
            i = k
        elif c in "\"'":
            j = i + 1
            while j < n and text[j] != c and text[j] != "\n":
                j += 2 if text[j] == "\\" else 1
            code.add(line)
            body = text[i:j + 1]
            line += body.count("\n")
            i = j + 1
        else:
            code.add(line)
            i += 1
    return comments, code


def check(rel, text, gap):
    """(count, errors, warnings, rows) of one file; a row is (line, comment text first line)."""
    lines = text.split("\n")
    count = sum(1 for ln in lines if MARK in ln)
    if not count:
        return 0, [], [], []
    errs, warns, rows = [], [], []
    try:
        comments, code = lex(text)
    except ValueError as e:
        return count, [f"{rel}: {e}"], [], []
    covered = set()
    for kind, a, b, body in comments:
        if MARK not in body:
            continue
        covered.update(a + k for k, ln in enumerate(body.split("\n")) if MARK in ln)
        first = next(ln.strip() for ln in body.split("\n") if MARK in ln)[:100]
        rows.append((a, first))
        near = [ln for ln in range(a - gap, b + gap + 1) if ln in code]
        if not near:
            warns.append(f"{rel}:{a}: orphan: no code within {gap} line(s) of this marker ({first})")
        win = "\n".join(lines[max(0, a - 1 - gap):b + gap])
        for word, why in FORBIDDEN.items():
            if re.search(r"\b%s\b" % re.escape(word), win):
                errs.append(f"{rel}:{a}: forbidden: marker next to `{word}`: {why}")
    for k, ln in enumerate(lines, 1):
        if MARK in ln and k not in covered:
            errs.append(f"{rel}:{k}: not-comment: the marker is not inside a comment: {ln.strip()[:100]}")
    return count, errs, warns, rows


def count_rev(rev):
    p = subprocess.run(["git", "grep", "-c", "-F", "-e", MARK, rev, "--", *DIRS], capture_output=True, text=True, cwd=ROOT)
    return sum(int(x.rsplit(":", 1)[1]) for x in p.stdout.splitlines())


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--expect", type=int, help="fail unless the total is exactly N")
    ap.add_argument("--max", type=int, help="fail when the total is greater than N")
    ap.add_argument("--rev", help="also print the count of this revision (HEAD: what the gate compares with)")
    ap.add_argument("--max-gap", type=int, default=3, help="lines between a marker and the code it marks (default %(default)s)")
    ap.add_argument("--strict", action="store_true", help="warnings fail too")
    ap.add_argument("--list", action="store_true", help="print one line per marker")
    ap.add_argument("--root", help="repository root (default: the one this script is in)")
    ap.add_argument("--json", help="write {total, files, errors, warnings} to this file")
    a = ap.parse_args()
    global ROOT
    ROOT = Path(a.root).resolve() if a.root else ROOT
    os.chdir(ROOT)
    total, errs, warns, per = 0, [], [], {}
    for f in files():
        n, e, w, rows = check(f, (ROOT / f).read_text(errors="replace"), a.max_gap)
        total += n
        errs += e
        warns += w
        if n:
            per[f] = n
        if a.list:
            for ln, txt in rows:
                print(f"{f}:{ln}: {txt}")
    for m in errs:
        print("ERROR", m)
    for m in warns:
        print("WARN ", m)
    msg = f"devicecheck: {total} \"{MARK}\" line(s) in {len(per)} file(s), {len(errs)} error(s), {len(warns)} warning(s)"
    bad = bool(errs) or (a.strict and bool(warns))
    if a.rev:
        ref = count_rev(a.rev)
        msg += f"; {a.rev}: {ref}" + ("" if ref == total else f" ({total - ref:+d})")
    if a.expect is not None and total != a.expect:
        msg += f"; expected {a.expect}"
        bad = True
    if a.max is not None and total > a.max:
        msg += f"; more than {a.max}"
        bad = True
    print(msg)
    if a.json:
        Path(a.json).write_text(json.dumps({"total": total, "files": per, "errors": errs, "warnings": warns}, indent=1) + "\n")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
