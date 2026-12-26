#!/usr/bin/env python3
"""The pre-commit gate of the portable-types branch: one command, every step checked, exit 0 only if all pass.

  python3 tools/portable/gate.py [--quick] [--versions GFZE01,GFZP01] [--baseline DIR | --accept]
                                 [--jobs N] [--devices N] [--no-portcheck] [--portcheck-arg ARG ...]
                                 [--ignore-glob GLOB ...] [--no-abort] [--keep-objs]

Run from anywhere (it moves to the repository root). Full gate, in order:

  tree     snapshot of src include config tools state docs (path, mtime, size, sha1; __pycache__ and *.pyc
           skipped). It is re-read every 20 s while a step runs and after each step; a file added, removed or
           changed (content, not just mtime) makes the gate FAIL ("arbre instable : relance") and stop at once
           (--no-abort: finish, report). --ignore-glob 'tools/**' (repeatable, fnmatch on the repo-relative path)
           excludes directories that cannot change the objects. HEAD must not move either.
  lint     `uv run tools/fzgx.py lint`: rc 0 and "0 finding(s)".
  locks    .fzgx/build.lock (the lock of oracle.build_lock: configure.py / ninja / dtk must never run next to a
           batch) and .fzgx/portable/unitcheck.lock (unitcheck rewrites build/GFZE01/gen under it), both held
           from the first configure to the last ninja; waits without a time limit and says so every 30 s.
  mwcc     `configure.py --version GFZE01`, every MWCC unit compiled into a fresh directory
           (`mwcc_objs.py compile`: failures.json must be empty), then `mwcc_objs.py compare BASELINE NEW`
           must print "differing 0" with the same set of objects. The baseline is the one unitcheck.py uses
           (FZGX_MWCC_BASE or .fzgx/portable/mwcc_base). --accept replaces the baseline by the new objects
           (after a deliberate change; the old one is kept as a dated directory) and reports what differed.
           When the compare fails only because the SET of units changed (0 objects differ, units only in the baseline or only
           in the new tree: a hoist, a cut) the row names them and prints the exact command, this one plus --accept (r730);
           the step stays FAIL: the verdict and --accept are unchanged.
  build    for each version (GFZE01 last, so the tree ends configured for it): `configure.py --version V`,
           `ninja` (rc != 0 is FAIL whatever shasum says), `dtk shasum -c config/V/build.sha1` (rc 0 and every
           line OK: as many OK as the sha1 file has lines).
  portcheck  `portcheck.py --skip unit FILES` (the MWCC bytes are checked above) on the src/ and include/ files
           that differ from HEAD (tracked changes + untracked). Skipped when none, or with --no-portcheck.
           --portcheck-arg passes more options, e.g. --portcheck-arg=--audits --portcheck-arg=all.
  tucensus `tucensus.py` (every TU with fzgx blocks compiled as one unit, compared with
           state/portable/tucensus_baseline.json): FAIL on a new failure; --quick runs --prevent-only.
  portflags `portflags.py --check`: the flag list the tools use equals the port's (SKIP without a port checkout).
  triage   `triagecheck.py` (no DEAD triage entry, tumatch's census included, no baseline TU left the census without a hoist) and `auditall.py --wiring` (every audit script wired or
           excluded with a reason, and every file of tools/portable its code reaches held by its cache fingerprint): r720/r730, a few seconds each.
  closing    full gate only (r930): `armshadow.py --check` and `twin_audit.py --check-triage`. This gate does NOT close a round: the witnesses
             of the changed audits and the full `auditall.py --check` are `integrate.py --close --since REV`.
  hostbytes  (only when tools/portable/hostbytes.py exists, GFZP01 in --versions) right after the GFZP01 ninja/shasum:
           `hostbytes.py --version GFZP01 --check [--known hostbytes_known.json]`; noted as skipped otherwise.
  linkcheck  `linkcheck.py --staged` when the index is not empty.
  devices  number of "compiler-diff device" lines in src include, working tree against --devices N or HEAD:
           FAIL if it grew; then `devicecheck.py` (r730: every marker inside a comment, none next to `__rlwnm`; its warnings
           about a marker far from its code are printed in the log, not a failure).

--selftest: the order of the steps with every command faked.

--quick: no ninja, no full MWCC compile. tree + lint + `portcheck.py --skip reg,frag,gcc,ppc,link` on the files
that differ from HEAD (portcheck expands a header to every includer and runs unitcheck on them) + devices.

One full gate per work copy (r850): it takes a non-blocking flock on .fzgx/portable/gate/run.lock for its whole run and a second
full gate in the same tree stops at once (exit 2, the holder named); the kernel releases it when the process dies. --quick does not take it.
Exit status: 0 pass, 1 a step failed, 2 refused (another full gate runs here), 128+N when stopped by a signal (143 SIGTERM, 130 ^C):
chain the steps behind a gate with && (or `bgrun.sh --chain-and`), never with `;`, so that a failed or killed gate ends the chain.

Logs of every command go to .fzgx/portable/gate/logs/. Objects of a passing run are removed at the end (the
gate's own directory .fzgx/portable/gate/objs_*, never anything else); a failing run keeps them
(--keep-objs keeps them always). A full run is ~25 minutes under load: the heartbeat line of each step shows
the last log line. Ends with one table; exit 0 only when every row is OK or skipped.
"""
import argparse
import fcntl
import fnmatch
import hashlib
import os
import re
import shutil
import signal
import subprocess
import sys
import time
from datetime import datetime
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
WATCH = ["src", "include", "config", "tools", "state", "docs"]
STATE = Path(".fzgx/portable")
GATE = STATE / "gate"
LOGS = GATE / "logs"
ANSI = re.compile(r"\x1b\[[0-9;]*[A-Za-z]")
DEVICE = "compiler-diff device"
INTERRUPT_RC = {"SIGTERM": 143, "SIGHUP": 129}      # 128 + the signal; ^C (no name) is 130
T0 = time.time()


def stamp():
    return time.strftime("%H:%M:%S")


def say(msg):
    print(f"[{stamp()} +{int(time.time() - T0) // 60:02d}m] {msg}", flush=True)


def sh(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, errors="replace", **kw)


def git(*a):
    return sh(["git", *a]).stdout


# ------------------------------------------------------------------ tree watch

class Watch:
    """Snapshot of the source tree and detection of any later change (content, addition, removal)."""

    def __init__(self, ignore):
        self.ignore = ignore
        self.head = git("rev-parse", "HEAD").strip()
        self.snap = {p: self._entry(p) for p in self._walk()}
        self.changes = {}      # path -> "added" | "removed" | "modified" | "HEAD moved"

    def _walk(self):
        for top in WATCH:
            for dp, dn, fn in os.walk(top):
                dn[:] = [d for d in dn if d != "__pycache__"]
                for f in fn:
                    if f.endswith(".pyc"):
                        continue
                    p = f"{dp}/{f}"
                    if not any(fnmatch.fnmatch(p, g) for g in self.ignore):
                        yield p

    @staticmethod
    def _entry(p):
        st = os.stat(p)
        h = hashlib.sha1(Path(p).read_bytes()).hexdigest()
        return [st.st_mtime_ns, st.st_size, h]

    def check(self):
        """Re-read the tree; returns the cumulative dict of changes."""
        seen = set()
        for p in self._walk():
            seen.add(p)
            old = self.snap.get(p)
            try:
                st = os.stat(p)
            except OSError:
                continue
            if old is None:
                self.changes[p] = "added"
                self.snap[p] = self._entry(p)
            elif (st.st_mtime_ns, st.st_size) != (old[0], old[1]):
                new = self._entry(p)
                if new[2] != old[2]:
                    self.changes[p] = "modified"
                self.snap[p] = [st.st_mtime_ns, st.st_size, old[2]] if new[2] == old[2] else new
        for p in set(self.snap) - seen:
            self.changes[p] = "removed"
            del self.snap[p]
        head = git("rev-parse", "HEAD").strip()
        if head != self.head:
            self.changes["(git HEAD)"] = f"HEAD moved {self.head[:8]} -> {head[:8]}"
        return self.changes

    def report(self):
        n = len(self.changes)
        lines = [f"arbre instable : relance ({n} change(s) while the gate ran)"]
        for p in sorted(self.changes)[:25]:
            lines.append(f"    {self.changes[p]:9} {p}")
        if n > 25:
            lines.append(f"    ... {n - 25} more")
        return "\n".join(lines)


# ------------------------------------------------------------------ locks

class FileLock:
    def __init__(self, path):
        self.path = Path(path)
        self.f = None

    def acquire(self):
        self.path.parent.mkdir(parents=True, exist_ok=True)
        self.f = self.path.open("w")
        t0, last = time.time(), 0
        while True:
            try:
                fcntl.flock(self.f, fcntl.LOCK_EX | fcntl.LOCK_NB)
                return
            except BlockingIOError:
                if time.time() - last >= 30:
                    say(f"waiting for {self.path} (held by another process, {int(time.time() - t0)} s)")
                    last = time.time()
                time.sleep(1)

    def release(self):
        if self.f:
            fcntl.flock(self.f, fcntl.LOCK_UN)
            self.f.close()
            self.f = None


class RunLock(FileLock):
    """One full gate per work copy: a non-blocking flock that the kernel drops with the process (no stale lock). The holder's pid and
    start time are written into the file for the message of the refused one."""

    def acquire(self):
        self.path.parent.mkdir(parents=True, exist_ok=True)
        self.f = self.path.open("a+")
        try:
            fcntl.flock(self.f, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except BlockingIOError:
            self.f.seek(0)
            holder = self.f.read().strip() or "holder not recorded"
            self.f.close()
            self.f = None
            return holder
        self.f.seek(0)
        self.f.truncate()
        self.f.write(f"pid {os.getpid()} since {datetime.now():%F %T} argv {' '.join(sys.argv[1:])}\n")
        self.f.flush()
        return None


# ------------------------------------------------------------------ steps

class Gate:
    def __init__(self, args):
        self.a = args
        self.rows = []          # (step, status, seconds, detail)
        self.watch = None
        self.stop = False
        LOGS.mkdir(parents=True, exist_ok=True)

    def row(self, step, status, secs, detail=""):
        self.rows.append((step, status, secs, detail))
        say(f"{step}: {status}" + (f" ({detail.splitlines()[0]})" if detail else "") + f"  [{int(secs)} s]")

    def unstable(self):
        ch = self.watch.check()
        if ch and self.a.abort:
            self.stop = True
        return bool(ch)

    def run(self, name, cmd, log, heartbeat=60):
        """Run a command with its output in LOGS/log; heartbeat with the last log line, tree check every
        20 s. Returns (rc, secs); rc is None when killed because the tree changed."""
        path = LOGS / log
        t0 = time.time()
        say(f"{name} ...")
        with path.open("w") as out:
            p = subprocess.Popen(cmd, stdout=out, stderr=subprocess.STDOUT, start_new_session=True)
            last_hb = t0
            try:
                while True:
                    try:
                        p.wait(timeout=20)
                        break
                    except subprocess.TimeoutExpired:
                        pass
                    if self.unstable() and self.a.abort:
                        os.killpg(p.pid, signal.SIGTERM)
                        p.wait()
                        return None, time.time() - t0
                    if time.time() - last_hb >= heartbeat:
                        last_hb = time.time()
                        say(f"  {name}: {int(last_hb - t0)} s, last: {self.last_line(path)}")
            except BaseException:       # interrupted (also SIGTERM/SIGHUP, see main): never leave a child behind the lock
                os.killpg(p.pid, signal.SIGTERM)
                try:
                    p.wait(timeout=15)
                except subprocess.TimeoutExpired:
                    os.killpg(p.pid, signal.SIGKILL)
                    p.wait()
                raise
        return p.returncode, time.time() - t0

    @staticmethod
    def last_line(path):
        try:
            tail = ANSI.sub("", path.read_bytes()[-600:].decode(errors="replace"))
            lines = [x.strip() for x in re.split(r"[\r\n]+", tail) if x.strip()]
            return (lines[-1] if lines else "")[:110]
        except OSError:
            return ""

    @staticmethod
    def tail(log, n=15):
        txt = ANSI.sub("", (LOGS / log).read_text(errors="replace"))
        return "\n".join(txt.strip().splitlines()[-n:])

    def finish_step(self, step, rc, secs, log, ok_detail="", extra_ok=True, fail_detail=""):
        """Row for a command step: FAIL when killed, rc != 0 or extra_ok is False."""
        if rc is None:
            self.row(step, "FAIL", secs, "killed: tree changed")
            return False
        if rc != 0 or not extra_ok:
            self.row(step, "FAIL", secs, (fail_detail or f"rc={rc}") + "\n" + self.tail(log))
            return False
        self.row(step, "OK", secs, ok_detail)
        return True

    # -- individual steps

    def step_lint(self):
        rc, secs = self.run("lint", ["uv", "run", "tools/fzgx.py", "lint"], "lint.log")
        if rc is None:
            return self.finish_step("lint", rc, secs, "lint.log")
        txt = ANSI.sub("", (LOGS / "lint.log").read_text(errors="replace"))
        m = re.findall(r"(\d+) finding\(s\)", txt)
        ok = rc == 0 and bool(m) and m[-1] == "0"
        if m:
            why = f"rc={rc}, {m[-1]} finding(s)"
        else:     # no summary line: the lint crashed or was cut short; say where instead of "? finding(s)"
            lines = [x.strip() for x in txt.strip().splitlines() if x.strip()]
            crash = [x for x in lines if re.match(r"\w*(Error|Exception)\b", x)]
            why = f"rc={rc}, lint printed no summary (crashed): " + (crash[-1] if crash else lines[-1] if lines else "no output")
        return self.finish_step("lint", rc, secs, "lint.log", "0 finding(s)", ok, why)

    def step_tucensus(self, prevent_only=False):
        cmd = [sys.executable, "tools/portable/tucensus.py", "--jobs", "4"] + (["--prevent-only"] if prevent_only else [])
        rc, secs = self.run("tucensus", cmd, "tucensus.log")
        return self.finish_step("tucensus", rc, secs, "tucensus.log", "no new TU failure")

    def step_portflags(self):
        rc, secs = self.run("portflags", [sys.executable, "tools/portable/portflags.py", "--check"], "portflags.log")
        return self.finish_step("portflags", rc, secs, "portflags.log", "flags as the port")

    def step_triage(self):
        """Every triage file against the sources and tumatch's census (triagecheck.py: a DEAD entry is exit 1), and the table of
        auditall.py against tools/portable/ (--wiring): two checks of a second each that a recut or a new audit used to break silently."""
        rc, secs = self.run("triagecheck", [sys.executable, "tools/portable/triagecheck.py"], "triagecheck.log")
        if not self.finish_step("triagecheck", rc, secs, "triagecheck.log", "no dead triage entry"):
            return False
        rc, secs = self.run("auditall --wiring", [sys.executable, "tools/portable/auditall.py", "--wiring"], "auditall_wiring.log")
        return self.finish_step("auditall --wiring", rc, secs, "auditall_wiring.log", "every audit is wired or excluded with a reason")

    def step_closing(self):
        """The two checks a round was published without (r930): a regional copy that shadows a USA arm (armshadow.py, about a minute) and a
        dead twin_triage.json entry (twin_audit.py --check-triage, several minutes). Full gate only; the witnesses of the changed audits and the
        full auditall --check are `integrate.py --close`."""
        for name, args, ok in (("armshadow", ["tools/portable/armshadow.py", "--check"], "no version loses its own text"),
                               ("twin triage", ["tools/portable/twin_audit.py", "--check-triage"], "no dead twin_triage.json entry")):
            log = name.replace(" ", "_") + ".log"
            rc, secs = self.run(name, [sys.executable, *args], log)
            if not self.finish_step(name, rc, secs, log, ok):
                return False
        return True

    def configure(self, version):
        if getattr(self, "configured", None) == version:
            return True
        rc, secs = self.run(f"configure {version}", [sys.executable, "configure.py", "--version", version],
                            f"configure_{version}.log")
        ok = self.finish_step(f"configure {version}", rc, secs, f"configure_{version}.log")
        self.configured = version if ok else None
        return ok

    def step_mwcc(self):
        base = Path(os.environ.get("FZGX_MWCC_BASE", STATE / "mwcc_base")) if not self.a.baseline \
            else Path(self.a.baseline)
        if not base.is_dir():
            self.row("mwcc baseline", "FAIL", 0, f"no baseline at {base}: run gate.py --accept on a clean committed tree")
            return False
        prune_old_objs()
        self.built = True
        if not self.configure("GFZE01"):
            return False
        new = GATE / f"objs_{datetime.now():%Y%m%d_%H%M%S}"
        rc, secs = self.run("mwcc compile (all units)", [sys.executable, "tools/portable/mwcc_objs.py", "compile",
                            str(new), str(self.a.jobs)], "mwcc_compile.log", heartbeat=60)
        self.new_objs = new
        out = (LOGS / "mwcc_compile.log").read_text(errors="replace")
        m = re.search(r"(\d+) units, (\d+) failed", out)
        nfail = int(m.group(2)) if m else -1
        if not self.finish_step("mwcc compile", rc, secs, "mwcc_compile.log", f"{m.group(1)} units" if m else "",
                                nfail == 0, f"{nfail} unit(s) failed" if nfail else "no summary line"):
            return False
        rc, secs = self.run("mwcc compare", [sys.executable, "tools/portable/mwcc_objs.py", "compare", str(base),
                            str(new)], "mwcc_compare.log")
        cmp_out = ANSI.sub("", (LOGS / "mwcc_compare.log").read_text(errors="replace"))
        head = cmp_out.strip().splitlines()[0] if cmp_out.strip() else ""
        same = rc == 0 and re.search(r"differing 0\b", head) is not None
        if self.a.accept:
            return self.accept(base, new, head, cmp_out)
        return self.finish_step("mwcc compare", rc, secs, "mwcc_compare.log", head, same,
                                self.unit_set_hint(base, new, head) or "objects differ from the baseline " + str(base))

    def unit_set_hint(self, base, new, head):
        """The text of the failed `mwcc compare` when no object differs and only the SET of units changed (a hoist, a cut: units
        added or removed), else "". It names the objects and the exact command that accepts them; the verdict is not touched: the
        step stays FAIL until the gate is run again with --accept (a person reads the list first)."""
        m = re.search(r"differing (\d+)", head)
        if not m or m.group(1) != "0":
            return ""
        before = {p.relative_to(base).as_posix() for p in base.rglob("*.o")}
        after = {p.relative_to(new).as_posix() for p in new.rglob("*.o")}
        if before == after:
            return ""
        gone, added = sorted(before - after), sorted(after - before)
        argv = [x for x in sys.argv[1:] if x != "--accept"]
        cmd = " ".join(["python3 tools/portable/gate.py"] + argv + ["--accept"])
        lines = [f"0 object differs, but the set of units changed: {len(gone)} only in the baseline, {len(added)} only in the new tree"]
        lines += [f"  only baseline: {p}" for p in gone[:40]] + ([f"  ... {len(gone) - 40} more" ] if len(gone) > 40 else [])
        lines += [f"  only new:      {p}" for p in added[:40]] + ([f"  ... {len(added) - 40} more"] if len(added) > 40 else [])
        lines.append("If this is the hoist/cut you made on purpose (units removed or added, every common object identical), "
                     "the baseline takes the new set with:")
        lines.append("  " + cmd)
        return "\n".join(lines)

    def accept(self, base, new, head, cmp_out):
        if git("status", "--porcelain", "--", "src", "include", "config").strip():
            say("WARNING: src/include/config differ from HEAD; the new reference is not a committed tree's")
        old = base.with_name(f"{base.name}_{datetime.now():%Y%m%d_%H%M%S}_old")
        os.rename(base, old)
        os.rename(new, base)
        self.new_objs = None
        self.row("mwcc accept", "OK", 0, f"baseline {base} replaced ({head}); previous kept as {old}")
        return True

    def step_build(self, version):
        if not self.configure(version):
            return False
        ninja = shutil.which("ninja")
        if not ninja:
            self.row(f"ninja {version}", "FAIL", 0, "ninja not found")
            return False
        rc, secs = self.run(f"ninja {version}", [ninja, "-j", str(self.a.jobs)], f"ninja_{version}.log")
        if not self.finish_step(f"ninja {version}", rc, secs, f"ninja_{version}.log"):
            return False
        sha = Path(f"config/{version}/build.sha1")
        want = len([x for x in sha.read_text().splitlines() if x.strip()])
        p = sh(["build/tools/dtk", "shasum", "-c", str(sha)])
        lines = [ANSI.sub("", x) for x in p.stdout.splitlines() if x.strip()]
        okn = sum(1 for x in lines if x.endswith(": OK"))
        (LOGS / f"shasum_{version}.log").write_text("\n".join(lines) + "\n" + p.stderr)
        good = p.returncode == 0 and okn == want and len(lines) == want
        self.row(f"shasum {version}", "OK" if good else "FAIL", 0,
                 f"{okn}/{want} OK" if good else f"rc={p.returncode}, {okn}/{want} OK\n" + "\n".join(
                     x for x in lines if not x.endswith(": OK")))
        if not good or version != "GFZP01":
            return good
        return self.step_hostbytes(version)

    def step_hostbytes(self, version):
        """The bytes the host build reads from the retail files (tools/portable/hostbytes.py), right after the PAL ninja/shasum while the
        tree is configured for it; absent tool: skipped with a note."""
        tool = Path("tools/portable/hostbytes.py")
        if not tool.exists():
            self.row("hostbytes", "skipped", 0, f"{tool} does not exist")
            return True
        known = Path("tools/portable/hostbytes_known.json")
        cmd = [sys.executable, str(tool), "--version", version, "--check"] + (["--known", str(known)] if known.exists() else [])
        rc, secs = self.run("hostbytes", cmd, "hostbytes.log")
        return self.finish_step("hostbytes", rc, secs, "hostbytes.log", f"{version}: --check passed")

    def changed_sources(self):
        out = git("diff", "--name-only", "HEAD", "--", "src", "include").split()
        out += git("ls-files", "-o", "--exclude-standard", "--", "src", "include").split()
        return sorted(f for f in set(out) if Path(f).exists())

    def step_portcheck(self, skip):
        files = self.changed_sources()
        if self.a.no_portcheck:
            self.row("portcheck", "skipped", 0, "--no-portcheck")
            return True
        if not files:
            self.row("portcheck", "skipped", 0, "no src/ or include/ file differs from HEAD")
            return True
        cmd = [sys.executable, "tools/portable/portcheck.py", *files, "--skip", skip, "--jobs", str(self.a.jobs),
               *self.a.portcheck_arg]
        rc, secs = self.run(f"portcheck ({len(files)} file(s), --skip {skip})", cmd, "portcheck.log", heartbeat=120)
        txt = ANSI.sub("", (LOGS / "portcheck.log").read_text(errors="replace"))
        summary = [x for x in txt.strip().splitlines() if x.strip()][-1:] or [""]
        return self.finish_step("portcheck", rc, secs, "portcheck.log", summary[0].removeprefix("portcheck: ")[:100])

    def step_linkcheck(self):
        if sh(["git", "diff", "--cached", "--quiet"]).returncode == 0:
            self.row("linkcheck --staged", "skipped", 0, "index is empty")
            return True
        rc, secs = self.run("linkcheck --staged", [sys.executable, "tools/portable/linkcheck.py", "--staged"],
                            "linkcheck.log", heartbeat=120)
        txt = ANSI.sub("", (LOGS / "linkcheck.log").read_text(errors="replace"))
        last = [x for x in txt.strip().splitlines() if x.strip()][-1:] or [""]
        return self.finish_step("linkcheck --staged", rc, secs, "linkcheck.log", last[0][:100])

    @staticmethod
    def count_devices(rev=None):
        """Lines carrying the device marker in src include: the working tree (+ untracked) or a revision."""
        cmd = ["grep", "-c", "-F"] + (["--untracked"] if rev is None else []) + ["-e", DEVICE] + \
            ([rev] if rev else []) + ["--", "src", "include"]
        return sum(int(line.rsplit(":", 1)[1]) for line in git(*cmd).splitlines())

    def step_devices(self):
        t0 = time.time()
        now = self.count_devices()
        if self.a.devices is not None:
            ref, what = self.a.devices, f"--devices {self.a.devices}"
        else:
            ref, what = self.count_devices("HEAD"), "HEAD"
        ok = now <= ref
        self.row("devices", "OK" if ok else "FAIL", time.time() - t0,
                 f"{now} \"{DEVICE}\" lines, {what}: {ref}" + ("" if ok else f" (+{now - ref})"))
        if not ok:
            return False
        # where the markers are (devicecheck.py): a marker outside a comment, one on an original-code intrinsic (`__rlwnm`) is an error
        rc, secs = self.run("devicecheck", [sys.executable, "tools/portable/devicecheck.py"], "devicecheck.log")
        return self.finish_step("devicecheck", rc, secs, "devicecheck.log", "every marker is a comment, none on `__rlwnm`")

    # -- drivers

    def full(self):
        versions = [v for v in self.a.versions.split(",") if v]
        versions.sort(key=lambda v: v == "GFZE01")      # GFZE01 last: the tree stays configured for it
        locks = [FileLock(".fzgx/build.lock"), FileLock(os.environ.get("FZGX_UNITCHECK_LOCK", STATE / "unitcheck.lock"))]
        try:
            if not self.step_lint() or self.stop:
                return
            if not self.step_tucensus() or self.stop:
                return
            if not self.step_portflags() or self.stop:
                return
            if not self.step_triage() or self.stop:
                return
            if not self.step_closing() or self.stop:
                return
            for lk in locks:
                lk.acquire()
            say("locks held: build.lock, unitcheck.lock")
            if not self.step_mwcc() or self.stop:
                return
            for v in versions:
                if not self.step_build(v) or self.stop:
                    return
        finally:
            if self.built and self.configured != "GFZE01":      # leave the tree configured for GFZE01 whatever happened
                p = sh([sys.executable, "configure.py", "--version", "GFZE01"])
                say("configure GFZE01 (restore): " + ("ok" if p.returncode == 0 else "FAILED rc=%d" % p.returncode))
            for lk in locks:
                lk.release()
        if self.stop:
            return
        self.step_portcheck("unit")
        if not self.stop:
            self.step_linkcheck()
        if not self.stop:
            self.step_devices()

    def quick(self):
        if not self.step_lint() or self.stop:
            return
        if not self.step_tucensus(prevent_only=True) or self.stop:
            return
        if not self.step_portflags() or self.stop:
            return
        if not self.step_triage() or self.stop:
            return
        self.step_portcheck("reg,frag,gcc,ppc,link")
        if not self.stop:
            self.step_devices()

    def finish(self):
        t0 = time.time()
        if self.watch.check():
            self.rows.append(("tree", "FAIL", time.time() - t0, self.watch.report()))
            self.stop = True
        else:
            self.rows.append(("tree", "OK", 0, f"{len(self.watch.snap)} files unchanged during the gate"))
        failed = [r for r in self.rows if r[1] == "FAIL"]
        new = getattr(self, "new_objs", None)
        if new and Path(new).is_dir() and not self.a.keep_objs and not failed:
            shutil.rmtree(new)
        print("\n" + "=" * 78)
        print(f"{'step':26} {'status':8} {'time':>7}  detail")
        for step, status, secs, detail in self.rows:
            first, *rest = (detail or "").splitlines() or [""]
            print(f"{step:26} {status:8} {int(secs):6d}s  {first}")
            if status == "FAIL":
                for line in rest:
                    print(f"{'':44}{line}")
        print("=" * 78)
        print(f"GATE {'FAIL' if failed else 'PASS'}  ({int(time.time() - T0)} s)")
        return 1 if failed else 0


def prune_old_objs(keep_current=None):
    """Remove the object trees of earlier gate runs (this tool's own objs_* directories only)."""
    for d in GATE.glob("objs_*"):
        if d.is_dir() and d != keep_current:
            shutil.rmtree(d)


def selftest():
    """The order of the steps with every command faked (no lock, no build, logs in a scratch directory)."""
    global LOGS, FileLock
    import contextlib
    import io
    import tempfile
    from types import SimpleNamespace
    scratch = Path(tempfile.mkdtemp(prefix="gate_selftest."))
    bad, saved = [], (LOGS, FileLock)

    class NoLock:
        def __init__(self, *_a):
            pass

        def acquire(self):
            pass

        def release(self):
            pass

    def go(mode, fail=()):
        calls = []

        class Fake(Gate):
            def run(self, name, cmd, log, heartbeat=60):
                calls.append(" ".join(str(c) for c in cmd))
                (LOGS / log).write_text("0 finding(s)\n")
                return (1 if any(f in calls[-1] for f in fail) else 0), 0.0

            def step_mwcc(self):
                calls.append("MWCC")
                return False

            def step_portcheck(self, skip):
                return True

            def step_devices(self):
                return True

        g = Fake(SimpleNamespace(abort=True, versions="GFZE01", no_portcheck=False))
        g.built, g.configured = False, None
        with contextlib.redirect_stdout(io.StringIO()):
            getattr(g, mode)()
        return calls, [r[0] for r in g.rows if r[1] == "FAIL"]

    def check(label, ok, why=""):
        print(f"{'ok  ' if ok else 'FAIL'} {label}{'' if ok else '  (' + str(why)[:300] + ')'}")
        if not ok:
            bad.append(label)

    def at(calls, *words):
        return next((i for i, c in enumerate(calls) if all(w in c for w in words)), None)

    try:
        LOGS, FileLock = scratch, NoLock
        calls, failed = go("full")
        for words in (("twin_audit.py", "--check-triage"), ("armshadow.py", "--check")):
            i = at(calls, *words)
            check(f"the full gate runs {' '.join(words)} before the MWCC compile", i is not None and at(calls, "MWCC") is not None and i < at(calls, "MWCC"), calls)
        for script, row in (("twin_audit.py", "twin triage"), ("armshadow.py", "armshadow")):
            calls, failed = go("full", fail=(script,))
            check(f"a failing {script} fails the full gate and stops it before the compile", failed == [row] and at(calls, "MWCC") is None,
                  (failed, calls))
        calls, failed = go("quick")
        check("--quick runs neither (the twin check takes minutes)", at(calls, "twin_audit.py") is None and at(calls, "armshadow.py") is None and not failed, calls)
    finally:
        LOGS, FileLock = saved
    print(f"gate selftest: {'FAIL' if bad else 'PASS'} (scratch {scratch}, delete it with your own tools)")
    return 1 if bad else 0


def main():
    if sys.argv[1:] == ["--selftest"]:
        sys.exit(selftest())
    os.nice(15)
    os.chdir(ROOT)

    def interrupt(signum, _frame):
        raise KeyboardInterrupt(signal.Signals(signum).name)
    signal.signal(signal.SIGTERM, interrupt)     # the locks and the children are released by the same path as ^C
    signal.signal(signal.SIGHUP, interrupt)
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0], formatter_class=argparse.RawDescriptionHelpFormatter,
                                 epilog="See the module docstring (python3 -c 'import gate; print(gate.__doc__)') or the head of the file.")
    ap.add_argument("--quick", action="store_true", help="tree + lint + portcheck (unitcheck of the affected files) + devices; no ninja")
    ap.add_argument("--versions", default="GFZE01,GFZP01", help="comma list of versions to build and shasum (default %(default)s)")
    ap.add_argument("--baseline", help="reference object tree (default: FZGX_MWCC_BASE or .fzgx/portable/mwcc_base, as unitcheck.py)")
    ap.add_argument("--accept", action="store_true", help="replace the baseline by the freshly compiled objects (deliberate change)")
    ap.add_argument("--jobs", type=int, default=min(16, os.cpu_count() or 4))
    ap.add_argument("--devices", type=int, help="allowed number of compiler-diff device lines (default: HEAD's)")
    ap.add_argument("--no-portcheck", action="store_true")
    ap.add_argument("--portcheck-arg", action="append", default=[], help="extra portcheck.py argument (repeatable)")
    ap.add_argument("--ignore-glob", action="append", default=[], help="repo-relative fnmatch pattern not watched, e.g. 'tools/**'")
    ap.add_argument("--no-abort", dest="abort", action="store_false", help="finish the steps even when the tree changed")
    ap.add_argument("--keep-objs", action="store_true", help="keep the freshly compiled objects of a passing run")
    a = ap.parse_args()
    if a.quick and a.accept:
        sys.exit("--accept needs the full gate")
    GATE.mkdir(parents=True, exist_ok=True)
    if not a.quick:
        run_lock = RunLock(GATE / "run.lock")
        holder = run_lock.acquire()
        if holder is not None:
            print(f"gate: refused: another full gate runs in this work copy ({ROOT}): {holder}\n"
                  "  two gates overlap (configure.py rewrites build.ninja under the first); wait for it, or stop its chain with "
                  "tools/portable/bgrun.sh --kill NAME", file=sys.stderr)
            sys.exit(2)
    g = Gate(a)
    say("snapshot of the tree ...")
    try:
        g.watch = Watch(a.ignore_glob)
    except KeyboardInterrupt as e:       # a stop during the snapshot (6000 files): nothing ran yet, no traceback
        say(f"GATE FAIL: interrupted ({e or 'SIGINT'}) while the tree was being read")
        sys.exit(INTERRUPT_RC.get(str(e), 130))
    say(f"watching {len(g.watch.snap)} files, HEAD {g.watch.head[:8]}" + (f", ignoring {a.ignore_glob}" if a.ignore_glob else ""))
    g.configured = None
    g.built = False
    try:
        g.quick() if a.quick else g.full()
    except KeyboardInterrupt as e:
        g.rows.append(("gate", "FAIL", time.time() - T0, f"interrupted ({e})" if str(e) else "interrupted"))
        g.signal_rc = INTERRUPT_RC.get(str(e), 130)
    rc = g.finish()
    sys.exit(getattr(g, "signal_rc", rc))


if __name__ == "__main__":
    main()
