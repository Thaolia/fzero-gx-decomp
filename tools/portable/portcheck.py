#!/usr/bin/env python3
"""Per-change portability check: every check a lot runs by hand, on every file the change reaches.

  python3 tools/portable/portcheck.py [FILE ...] [--dry-run] [--lint] [--audits] [--jobs N] [--skip unit,reg,gcc,ppc]

Run from the repository root. Without FILE the changed files are `git diff --name-only HEAD` plus the
untracked ones, under src/ include/ state/ config/. Headers (and any file another one includes) are
expanded to every includer in src/ transitively (`#include "x.h"` resolved against the including file's
directory, include/ and src/; a text-level scan, not a preprocessor run). On the affected .c files:

  unit   tools/portable/unitcheck.py, one batched call (MWCC bytes against the baseline)
  reg    tools/portable/regcheck.py for each affected TU of config/GFZE01/regional_fragments.json
         and each *_regional.c (PAL/JP fragments)
  gcc    tools/portable/gccone.sh; with --warn the pointer/int warnings are compared with the same file's
         HEAD text compiled the same way (a mirror tree under a scratch directory, siblings symlinked, HEAD
         include/ when include/ changed): only NEW warnings (by message, counted) fail
  ppc    the 32-bit PowerPC clang probe (retail layout), command of docs/PORTABLE_TYPES.md; a probe that
         already fails on HEAD's text is reported as "fail (also HEAD)" and does not fail the run
  lint   `uv run tools/fzgx.py lint` with --lint
  audits tools/portable/auditall.py --files <affected .c> with --audits: the portability audits that scan only the
         given files (stride_audit, evalorder_audit, gccall) against state/portable/audit_baseline.json; a finding
         of severity med or higher missing from the baseline fails. The whole-tree audits are not run here
         (`python3 tools/portable/auditall.py` runs all of them, ~30 min niced).

--dry-run lists the changed files, the affected .c and the checks that would run. unitcheck/regcheck take
their own locks and are run one after the other. Prints one summary table; exit 1 on any failure.
state/ and config/ changes are only listed (no include relation): run the matching tool by hand.
*_regional.c files get unit/reg checks only (their blocks carry their own preludes and do not compile as one TU).
Known limits: an include chosen by a macro, or found only through -I order other than the three
directories above, is missed; the PPC32 probe checks syntax only.
"""
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path.cwd()
INC_RE = re.compile(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', re.M)
WARN_RE = re.compile(r"^(?:.*?:\d+:\d+: )?warning: (.*)$")
SEARCH = ("include", "src")


def sh(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, errors="replace", **kw)


def changed_files():
    out = sh(["git", "diff", "--name-only", "HEAD", "--", "src", "include", "state", "config"]).stdout.split()
    out += sh(["git", "ls-files", "-o", "--exclude-standard", "--", "src", "include", "state", "config"]).stdout.split()
    return sorted(set(out))


def build_graph():
    """reverse include graph: included path -> set of includer paths (repo-relative strings)"""
    rev, files = {}, []
    for top in SEARCH:
        for dp, _, fn in os.walk(top):
            files += [os.path.join(dp, f) for f in fn if f.endswith((".c", ".h"))]
    byrel = set(files)

    def resolve(inc, includer):
        for base in (os.path.dirname(includer), "include", "src"):
            p = os.path.normpath(os.path.join(base, inc))
            if p in byrel:
                return p
        return None

    def scan(f):
        try:
            text = Path(f).read_text(errors="replace")
        except OSError:
            return f, []
        return f, INC_RE.findall(text)

    with ThreadPoolExecutor(max_workers=16) as pool:
        for f, incs in pool.map(scan, files):
            for inc in incs:
                t = resolve(inc, f)
                if t:
                    rev.setdefault(t, set()).add(f)
    return rev


def affected(changed, rev):
    seen, todo = set(), [c for c in changed if c.endswith((".c", ".h"))]
    while todo:
        f = todo.pop()
        if f in seen:
            continue
        seen.add(f)
        todo += rev.get(f, ())
    return sorted(f for f in seen if f.endswith(".c") and f.startswith("src/") and Path(f).exists())


def regional_tus(cs):
    import json
    frags = json.loads(Path("config/GFZE01/regional_fragments.json").read_text())
    tus = {u["tu"] for u in frags if u.get("tu")}
    return [c.removeprefix("src/") for c in cs if c.removeprefix("src/") in tus or c.endswith("_regional.c")]


def mirror(real: Path, tmp: Path, parts, text):
    """tmp/<real> mirrors real: every sibling symlinked, the file on `parts` replaced by `text`"""
    tmp.mkdir(parents=True, exist_ok=True)
    for e in real.iterdir():
        if e.name == parts[0]:
            continue
        (tmp / e.name).symlink_to(e.resolve())
    if len(parts) == 1:
        (tmp / parts[0]).write_text(text)
    else:
        mirror(real / parts[0], tmp / parts[0], parts[1:], text)


def warnings_of(out):
    ws = []
    for line in out.splitlines():
        m = WARN_RE.match(line.strip())
        if m:
            ws.append(m.group(1))
    return ws


def gcc_check(f, port, head_inc):
    p = sh(["tools/portable/gccone.sh", "--warn", f])
    ok = p.stdout.startswith("OK")
    if not ok:
        return ("FAIL", p.stdout.strip()[:1500])
    ws = warnings_of(p.stdout)
    if not ws:
        return ("OK", "")
    head = sh(["git", "show", "HEAD:" + f])
    base = []
    if head.returncode == 0:
        with tempfile.TemporaryDirectory(prefix="portcheck_") as t:
            t = Path(t)
            mirror(ROOT / "src", t / "src", Path(f).relative_to("src").parts, head.stdout)
            (t / "include").symlink_to(head_inc if head_inc else ROOT / "include")
            (t / "build/GFZE01").mkdir(parents=True)
            (t / "build/GFZE01/include").symlink_to((ROOT / "build/GFZE01/include").resolve())
            (t / ".fzgx/portable").mkdir(parents=True)
            env = dict(os.environ, FZGX_PORT=port)
            h = sh([str(ROOT / "tools/portable/gccone.sh"), "--warn", f], cwd=t, env=env)
            base = warnings_of(h.stdout)
    new = list(ws)
    for w in base:
        if w in new:
            new.remove(w)
    if new:
        return ("NEW-WARN", "\n".join(new[:10]))
    return ("OK", f"{len(ws)} warning(s), none new")


def ppc_cmd(port, f):
    return ["clang", "--target=powerpc-none-eabi", "-fsyntax-only", "-std=gnu11", "-ffreestanding", "-nostdinc",
            "-fno-builtin", "-fdeclspec", "-Wno-everything", "-I", "include", "-I", port + "/build/probe/include",
            "-DBUILD_VERSION=0", "-DVERSION_GFZE01", "-DNDEBUG=1", f]


def ppc_check(f, port):
    p = sh(ppc_cmd(port, f))
    if p.returncode == 0:
        return ("OK", "")
    head = sh(["git", "show", "HEAD:" + f])
    if head.returncode == 0:
        with tempfile.TemporaryDirectory(prefix="portcheck_") as t:
            t = Path(t)
            mirror(ROOT / "src", t / "src", Path(f).relative_to("src").parts, head.stdout)
            cmd = ppc_cmd(port, str(t / f))
            cmd[cmd.index("include")] = str(ROOT / "include")
            if sh(cmd).returncode != 0:
                return ("fail (also HEAD)", (p.stderr or p.stdout)[:600])
    return ("FAIL", (p.stderr or p.stdout)[:1500])


def main():
    args = sys.argv[1:]
    if "-h" in args or "--help" in args:
        sys.exit(__doc__)
    dry = "--dry-run" in args
    lint = "--lint" in args
    jobs = int(args[args.index("--jobs") + 1]) if "--jobs" in args else (os.cpu_count() or 4)
    skip = set(args[args.index("--skip") + 1].split(",")) if "--skip" in args else set()
    drop = {args.index(o) + 1 for o in ("--jobs", "--skip") if o in args}
    files = [os.path.relpath(a, ROOT) if os.path.isabs(a) else a for i, a in enumerate(args)
             if not a.startswith("--") and i not in drop]
    if not files:
        files = changed_files()
    if not files:
        sys.exit("no changed files")
    other = [f for f in files if not f.startswith(("src/", "include/"))]
    rev = build_graph()
    cs = affected(files, rev)
    print(f"changed: {len(files)} file(s); affected .c: {len(cs)}")
    for f in other:
        print(f"  not mapped (state/config, run the matching tool by hand): {f}")
    if dry:
        for f in cs:
            print("  ", f)
        print("regional TUs:", ", ".join(regional_tus(cs)) or "-")
        return 0
    port = os.path.realpath(os.environ.get("FZGX_PORT") or ".fzgx/portable/port")
    rows, bad = [], 0

    def add(name, status, detail=""):
        nonlocal bad
        rows.append((name, status, detail))
        if status not in ("OK", "skipped", "fail (also HEAD)"):
            bad += 1

    if not cs:
        print("nothing to compile")
    if cs and "unit" not in skip:
        p = sh([sys.executable, "tools/portable/unitcheck.py", *cs])
        tail = p.stdout.strip().splitlines()[-1:] or [p.stderr.strip()[-300:]]
        add("unitcheck", "OK" if p.returncode == 0 else "FAIL", p.stdout[-1500:] if p.returncode else tail[0])
    rt = regional_tus(cs)
    if rt and "reg" not in skip:
        p = sh([sys.executable, "tools/portable/regcheck.py", *rt])
        tail = p.stdout.strip().splitlines()[-1:] or [p.stderr.strip()[-300:]]
        add("regcheck", "OK" if p.returncode == 0 else "FAIL", p.stdout[-1500:] if p.returncode else tail[0])
    head_inc = None
    tmp = tempfile.TemporaryDirectory(prefix="portcheck_inc_")
    if any(f.startswith("include/") for f in files) and "gcc" not in skip:
        tar = subprocess.run(["git", "archive", "HEAD", "include"], capture_output=True, check=True).stdout
        subprocess.run(["tar", "-x", "-C", tmp.name], input=tar, check=True)
        head_inc = Path(tmp.name) / "include"
    cc = [f for f in cs if not f.endswith("_regional.c")]    # fragment files: blocks with their own preludes
    if cc and "gcc" not in skip:
        with ThreadPoolExecutor(max_workers=jobs) as pool:
            res = list(pool.map(lambda f: gcc_check(f, port, head_inc), cc))
        for f, (st, d) in zip(cc, res):
            if st != "OK" or d:
                add("gcc " + f, st, d)
        n = sum(1 for _, (st, _) in zip(cc, res) if st == "OK")
        rows.append((f"gcc ({len(cc)} files)", "OK" if n == len(cc) else f"{len(cc) - n} bad", ""))
    if cc and "ppc" not in skip:
        with ThreadPoolExecutor(max_workers=jobs) as pool:
            res = list(pool.map(lambda f: ppc_check(f, port), cc))
        for f, (st, d) in zip(cc, res):
            if st != "OK":
                add("ppc32 " + f, st, d)
        n = sum(1 for _, (st, _) in zip(cc, res) if st == "OK")
        rows.append((f"ppc32 probe ({len(cc)} files)", "OK" if n == len(cc) else f"{len(cc) - n} bad", ""))
    if "--audits" in args and cs:
        p = sh([sys.executable, "tools/portable/auditall.py", "--files", *cs, "--jobs", str(min(jobs, 4))])
        last = (p.stdout.strip().splitlines() or [""])[-1]
        add("auditall (fast)", "OK" if p.returncode == 0 else "FAIL",
            last if p.returncode == 0 else (p.stdout + p.stderr)[-1500:])
    if lint:
        p = sh(["uv", "run", "tools/fzgx.py", "lint"])
        last = (p.stdout.strip().splitlines() or [""])[-1]
        add("lint", "OK" if p.returncode == 0 and last.startswith("0 finding") else "FAIL", last or p.stderr[-300:])
    print()
    w = max((len(r[0]) for r in rows), default=10)
    for n, s, d in rows:
        first = d.splitlines()[0] if d else ""
        print(f"{n:<{w}}  {s:<18} {first}")
    for n, s, d in rows:
        if s not in ("OK", "skipped") and len(d.splitlines()) > 1:
            print(f"\n--- {n}\n{d}")
    print(f"\nportcheck: {'FAIL' if bad else 'OK'} ({bad} failing check(s))")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
