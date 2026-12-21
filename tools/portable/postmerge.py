#!/usr/bin/env python3
"""postmerge.py: the checklist the lead types after merging a round's patches, in one read-only command (round 14).

    python3 tools/portable/postmerge.py [--root R] [--data-root D] [--only A,B] [--skip A,B] [--quick] [--timeout SECS] [--tail N] [--list]
    python3 tools/portable/postmerge.py --selftest

Runs, in this order, from the root R (default: the checkout this script lives in), at `nice 15`, and prints one `PASS` / `FAIL` / `SKIP`
line per step (command, seconds; a FAIL adds the last lines of its output). Exit 0 when nothing failed, 1 when a step failed, 2 for a bad
command line. Every step is a check and `PYTHONDONTWRITEBYTECODE` is set. What is verified: the working tree as git sees it (`git status` of
every tracked or untracked, non-ignored file, plus the md5 of `git diff HEAD`) is compared before and after each step, and a step that changes
it FAILs and says what. What is not: ignored paths (`.fzgx/` caches such as pal_ownership --defs's linkcheck_cache, `build/`) are not watched.

  step                  command (cwd R)
  paltwin_selftest      paltwin.py --selftest --root D
  asmcheck_ppc_selftest asmcheck_ppc.py --selftest
  asmcheck_examples     asmcheck_examples/run_examples.py --root R --build-root D/build [--quick]
  lint                  fzgx.py lint                                                         (a line must be exactly `0 finding(s)`)
  wiring                auditall.py --wiring
  portflags             portflags.py --check                                                 (SKIP, exit 0, when the port checkout is absent)
  triagecheck           triagecheck.py
  pal_differs           pal_differs.py --check docs/pal_differs.json --build-root D/build
  pal_ownership_pal     pal_ownership.py --version GFZP01 --defs --check docs/pal_ownership_GFZP01.json   (SKIP without the port checkout)
  pal_ownership_jp      pal_ownership.py --version GFZJ01 --check docs/pal_ownership_GFZJ01.json
  mkworkcopy_selftest   mkworkcopy.sh --selftest
  pal_ownership_selftest pal_ownership.py --selftest
  help_rc0              `-h` of every tools/portable script (not `_*` modules) and asmcheck_examples/run_examples.py exits 0, 60 s each

D (--data-root) is the checkout that holds build/<V>/<module>/asm and orig/: R itself, or for a work copy (no build asm of its own) the
checkout named in R/.fzgx/workcopy (what mkworkcopy.sh wrote); the run says which it took. Only read from.
--only / --skip take step names (comma list or repeated); --quick gives run_examples `--quick` (mutations on a sample, not the full run).
--selftest checks the runner itself on synthetic steps: a passing step is PASS, a failing one FAIL with its tail, a step that writes into
the tree FAILs, a step that times out FAILs, a missing step name is a usage error (a few seconds, scratch under $TMPDIR).
"""
import argparse
import hashlib
import os
import signal
import subprocess
import sys
import tempfile
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent
PY = sys.executable
PORT_LINK = Path(".fzgx") / "portable" / "port"


class Step:
    def __init__(self, name, argv, need_port=False, ok_line=None):
        # ok_line: a line of the output that must equal this text exactly (a substring test would take `10 finding(s)` for `0 finding(s)`)
        self.name, self.argv, self.need_port, self.ok_line = name, argv, need_port, ok_line


def steps(root, data, quick):
    """The checklist as data: (name, argv, ...) of every step, in order. Paths of D only where a step reads the retail asm / orig."""
    t = "tools/portable/"
    ex = [PY, t + "asmcheck_examples/run_examples.py", "--root", str(root), "--build-root", str(data / "build")] + (["--quick"] if quick else [])
    return [
        Step("paltwin_selftest", [PY, t + "paltwin.py", "--selftest", "--root", str(data)]),
        Step("asmcheck_ppc_selftest", [PY, t + "asmcheck_ppc.py", "--selftest"]),
        Step("asmcheck_examples", ex),
        Step("lint", [PY, "tools/fzgx.py", "lint"], ok_line="0 finding(s)"),
        Step("wiring", [PY, t + "auditall.py", "--wiring"]),
        Step("portflags", [PY, t + "portflags.py", "--check"]),
        Step("triagecheck", [PY, t + "triagecheck.py"]),
        Step("pal_differs", [PY, t + "pal_differs.py", "--check", "docs/pal_differs.json", "--build-root", str(data / "build")]),
        Step("pal_ownership_pal", [PY, t + "pal_ownership.py", "--version", "GFZP01", "--defs", "--check", "docs/pal_ownership_GFZP01.json"],
             need_port=True),
        Step("pal_ownership_jp", [PY, t + "pal_ownership.py", "--version", "GFZJ01", "--check", "docs/pal_ownership_GFZJ01.json"]),
        Step("mkworkcopy_selftest", ["bash", t + "mkworkcopy.sh", "--selftest"]),
        Step("pal_ownership_selftest", [PY, t + "pal_ownership.py", "--selftest"]),
    ]


HELP_STEP = "help_rc0"
NAMES = [
    "paltwin_selftest", "asmcheck_ppc_selftest", "asmcheck_examples", "lint", "wiring", "portflags", "triagecheck", "pal_differs",
    "pal_ownership_pal", "pal_ownership_jp", "mkworkcopy_selftest", "pal_ownership_selftest", HELP_STEP,
]


def tree_state(root):
    """What the working tree is: `git status` of every file (untracked ones too) and the md5 of the tracked diff."""
    def git(*a):
        return subprocess.run(["git", "-C", str(root)] + list(a), capture_output=True).stdout
    return git("status", "--porcelain=v1", "-z", "--untracked-files=all"), hashlib.md5(git("diff", "HEAD", "--binary")).hexdigest()


def tree_change(before, after):
    """Lines saying what a step changed in the tree ([] when nothing)."""
    if before == after:
        return []
    a, b = set(before[0].split(b"\0")), set(after[0].split(b"\0"))
    out = ["wrote into the tree: " + e.decode(errors="replace") for e in sorted(b - a) if e]
    out += ["removed from the status: " + e.decode(errors="replace") for e in sorted(a - b) if e]
    if before[1] != after[1]:
        out.append("the tracked diff changed (md5 %s -> %s)" % (before[1][:8], after[1][:8]))
    return out or ["the tree state changed"]


CHILD = []   # the process group of the step being run, for the SIGTERM handler


def install_term_handler():
    """A step runs in a session of its own (so a timeout can stop all of it): without this, killing postmerge (bgrun --kill) leaves it running."""
    def stop(signum, _frame):
        for pg in CHILD:
            try:
                os.killpg(pg, 15)
            except ProcessLookupError:
                pass
        sys.exit(128 + signum)
    signal.signal(signal.SIGTERM, stop)


def run(argv, cwd, timeout, env):
    """(rc, output, seconds); rc is None on a timeout. The whole process group is stopped on a timeout (it is ours: it was just started)."""
    t0 = time.time()
    p = subprocess.Popen(argv, cwd=str(cwd), env=env, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                         text=True, errors="replace", start_new_session=True)
    CHILD[:] = [p.pid]
    try:
        out, _ = p.communicate(timeout=timeout)
        return p.returncode, out, time.time() - t0
    except subprocess.TimeoutExpired:
        try:
            os.killpg(p.pid, 15)
        except ProcessLookupError:
            pass
        out, _ = p.communicate()
        return None, out, time.time() - t0


def help_scripts(root):
    t = root / "tools" / "portable"
    files = sorted(p for p in list(t.glob("*.py")) + list(t.glob("*.sh")) if not p.name.startswith("_"))
    ex = t / "asmcheck_examples" / "run_examples.py"
    return files + ([ex] if ex.exists() else [])


def run_help(root, timeout, env):
    """(failures, count, seconds): the scripts whose -h does not exit 0."""
    t0, bad, n = time.time(), [], 0
    for f in help_scripts(root):
        n += 1
        argv = (["bash"] if f.suffix == ".sh" else [PY]) + [str(f.relative_to(root)), "-h"]
        rc, out, _ = run(argv, root, min(timeout, 60), env)
        if rc != 0:
            bad.append("%s: -h %s" % (f.relative_to(root), "timed out" if rc is None else "exit %d" % rc))
    return bad, n, time.time() - t0


def execute(plan, root, timeout, tail, env):
    """plan: [(name, kind, payload)] -> (lines, fails, skips). kind "step" payload Step, "help" payload None."""
    lines, fails, skips = [], 0, 0

    def emit(status, name, secs, text, extra=()):
        lines.append("%-4s %-24s %6.1f s  %s" % (status, name, secs, text))
        lines.extend("       " + e for e in extra)
        print(lines[-1 - len(extra)], flush=True)
        for e in extra:
            print("       " + e, flush=True)
    for name, kind, st in plan:
        before = tree_state(root)
        if kind == "help":
            bad, n, secs = run_help(root, timeout, env)
            after = tree_state(root)
            moved = tree_change(before, after)
            if bad or moved:
                fails += 1
                emit("FAIL", name, secs, "-h of %d script(s)" % n, (bad + moved)[:tail * 3])
            else:
                emit("PASS", name, secs, "-h exits 0 for %d script(s)" % n)
            continue
        if st.need_port and not (os.environ.get("FZGX_PORT") or (root / PORT_LINK).exists()):
            skips += 1
            emit("SKIP", name, 0.0, "no port checkout (.fzgx/portable/port or FZGX_PORT)")
            continue
        rc, out, secs = run(st.argv, root, timeout, env)
        after = tree_state(root)
        moved = tree_change(before, after)
        cmd = " ".join(os.path.relpath(a, root) if os.path.isabs(a) and a.startswith(str(root)) else a for a in st.argv[1:])
        if st.name == "portflags" and rc == 0 and "SKIP" in out:
            skips += 1
            emit("SKIP", name, secs, cmd + "  (the tool skipped itself: port checkout absent)")
            continue
        why = None
        if rc is None:
            why = "timed out after %d s" % timeout
        elif rc != 0:
            why = "exit %d" % rc
        elif st.ok_line and st.ok_line not in (ln.strip() for ln in out.splitlines()):
            why = "exit 0 but no output line is exactly %r" % st.ok_line
        if why or moved:
            fails += 1
            extra = out.strip().splitlines()[-tail:] + moved
            emit("FAIL", name, secs, "%s: %s" % (cmd, why or "left the tree changed"), extra)
        else:
            emit("PASS", name, secs, cmd)
    return lines, fails, skips


def data_root(root, given):
    if given:
        return Path(given).resolve(), "--data-root"
    if (root / "build" / "GFZP01" / "main_rel" / "asm").is_dir():
        return root, "R has build/GFZP01 asm"
    mark = root / ".fzgx" / "workcopy"
    if mark.is_file():
        src = Path(mark.read_text().strip())
        if (src / "build" / "GFZP01" / "main_rel" / "asm").is_dir():
            return src, "the original of this work copy (.fzgx/workcopy)"
    return root, "R (no build/GFZP01 asm found: the steps that read it will fail)"


def term_test(scratch, env, handler=True):
    """Start a runner that is running a long step, send it SIGTERM, and say whether the step's process is gone a moment later."""
    pidfile = scratch / "term.pid"
    pidfile.unlink(missing_ok=True)
    code = ("import sys; sys.path.insert(0, %r); import postmerge; %s"
            "postmerge.run(['bash', '-c', 'echo $$ > %s; sleep 60'], %r, 120, dict(__import__('os').environ))"
            % (str(HERE), "postmerge.install_term_handler(); " if handler else "", pidfile, str(scratch)))
    p = subprocess.Popen([PY, "-c", code], env=env)
    for _ in range(100):
        if pidfile.exists() and pidfile.read_text().strip():
            break
        time.sleep(0.1)
    else:
        p.kill()
        return False
    pid = int(pidfile.read_text())
    p.terminate()
    p.wait()
    time.sleep(0.5)
    try:
        os.kill(pid, 0)
    except ProcessLookupError:
        return True
    os.kill(pid, 15)   # our own sleeper: do not leave it behind
    return False


def selftest():
    """The runner on synthetic steps, in a scratch git repository."""
    scratch = Path(tempfile.mkdtemp(prefix="postmerge_selftest."))
    root = scratch / "repo"
    root.mkdir()
    subprocess.run(["git", "init", "-q", str(root)], check=True)
    (root / "a.txt").write_text("a\n")
    subprocess.run(["git", "-C", str(root), "add", "-A"], check=True)
    subprocess.run(["git", "-C", str(root), "-c", "user.email=t@t", "-c", "user.name=t", "commit", "-qm", "base"], check=True)
    env = dict(os.environ, PYTHONDONTWRITEBYTECODE="1")
    sh = lambda c: ["bash", "-c", c]  # noqa: E731
    cases = [
        ("a passing step is PASS", Step("ok", sh("echo fine")), "PASS", None),
        ("a failing step is FAIL and prints its tail", Step("bad", sh("echo one; echo two-the-reason; exit 3")), "FAIL", "two-the-reason"),
        ("exit 0 without the required text is FAIL", Step("lint", sh("echo 4 findings"), ok_line="0 finding(s)"), "FAIL", "no output line"),
        ("lint saying 10 finding(s) is FAIL (0 finding(s) is not a substring test)",
         Step("lint", sh("echo 10 finding\\(s\\)"), ok_line="0 finding(s)"), "FAIL", "no output line"),
        ("a step that writes a new file into the tree is FAIL", Step("w", sh("echo x > stray.txt")), "FAIL", "wrote into the tree: ?? stray.txt"),
        ("a step that edits a tracked file is FAIL", Step("e", sh("echo b >> a.txt")), "FAIL", "tracked diff changed"),
        ("a step that outlives --timeout is FAIL", Step("t", sh("sleep 30")), "FAIL", "timed out"),
        ("a step that needs the port is SKIP without it", Step("p", sh("exit 1"), need_port=True), "SKIP", None),
    ]
    saved = os.environ.pop("FZGX_PORT", None)
    fails = 0
    for label, st, want, text in cases:
        if st.name == "e":
            (root / "stray.txt").unlink(missing_ok=True)
        lines, f, s = execute([(st.name, "step", st)], root, 3, 5, env)
        got = lines[0].split()[0]
        ok = got == want and (text is None or any(text in ln for ln in lines))
        print("%s %s" % ("ok  " if ok else "FAIL", label))
        fails += 0 if ok else 1
        (root / "a.txt").write_text("a\n")
        (root / "stray.txt").unlink(missing_ok=True)
    if saved is not None:
        os.environ["FZGX_PORT"] = saved
    ok = term_test(scratch, env)
    print("%s SIGTERM to postmerge stops the step it is running" % ("ok  " if ok else "FAIL"))
    fails += 0 if ok else 1
    r = subprocess.run([PY, str(HERE / "postmerge.py"), "--only", "no_such_step"], capture_output=True, text=True)
    ok = r.returncode == 2 and "no_such_step" in r.stderr
    print("%s an unknown step name is a usage error (exit 2)" % ("ok  " if ok else "FAIL"))
    fails += 0 if ok else 1
    print("postmerge selftest: %s (scratch %s, delete it with your own tools)" % ("FAIL" if fails else "PASS", scratch))
    return 1 if fails else 0


def names_arg(values, ap, opt):
    out = []
    for v in values or []:
        out += [x for x in v.split(",") if x]
    bad = [x for x in out if x not in NAMES]
    if bad:
        ap.error("%s: unknown step %s (steps: %s)" % (opt, ", ".join(bad), ", ".join(NAMES)))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--root", default=str(ROOT), help="the checkout to verify (default: this one)")
    ap.add_argument("--data-root", help="checkout holding build/<V>/<module>/asm and orig/ (default: R, or the original of a work copy)")
    ap.add_argument("--only", action="append", metavar="A,B", help="run only these steps")
    ap.add_argument("--skip", action="append", metavar="A,B", help="leave these steps out")
    ap.add_argument("--quick", action="store_true", help="run_examples --quick (sampled mutations)")
    ap.add_argument("--timeout", type=int, default=3600, help="seconds per step (default 3600; -h of a script: 60)")
    ap.add_argument("--tail", type=int, default=12, help="lines of output shown for a failing step (default 12)")
    ap.add_argument("--list", action="store_true", help="print the steps and their commands, run nothing")
    ap.add_argument("--selftest", action="store_true", help="check the runner on synthetic steps")
    a = ap.parse_args()
    if a.selftest:
        return selftest()
    only, skip = names_arg(a.only, ap, "--only"), names_arg(a.skip, ap, "--skip")
    root = Path(a.root).resolve()
    if not (root / "tools" / "portable").is_dir():
        ap.error("--root %s has no tools/portable" % root)
    data, why = data_root(root, a.data_root)
    table = steps(root, data, a.quick)
    plan = [(s.name, "step", s) for s in table] + [(HELP_STEP, "help", None)]
    plan = [p for p in plan if (not only or p[0] in only) and p[0] not in skip]
    if a.list:
        for n, k, s in plan:
            print("%-24s %s" % (n, "-h of every tools/portable script" if k == "help" else " ".join(s.argv[1:])))
        return 0
    try:
        os.nice(15)
    except OSError:
        pass
    install_term_handler()
    env = dict(os.environ, PYTHONDONTWRITEBYTECODE="1")
    print("postmerge: root %s, data root %s (%s), %d step(s), nice 15, read-only" % (root, data, why, len(plan)), flush=True)
    _lines, fails, skips = execute(plan, root, a.timeout, a.tail, env)
    print("postmerge: %d step(s): %d PASS, %d FAIL, %d SKIP -> %s" % (len(plan), len(plan) - fails - skips, fails, skips,
                                                                  "FAIL" if fails else "PASS"))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
