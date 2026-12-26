#!/usr/bin/env python3
"""The integrator's close-of-round steps in ONE command (r850): merge the agents' verdict files, run the gates, write the audit baseline.

  python3 tools/portable/integrate.py --close --since REV [--jobs N] [--timeout 7200] [--allow-skipped-witness] [--witness-args "ARGS"]
         [--log-dir DIR] [--dry-run]                                       the closing run of a round that writes nothing (r930)
  python3 tools/portable/integrate.py --audit AUDIT.json --backup BACKUP.json --since REV [VERDICTS.json ...]
         [--allow-downgrade-file NAME]... [--allow-untriaged] [--allow-failed-audit] [--allow-lost-keys]
         [--timeout 7200] [--jobs N] [--baseline FILE] [--override-out FILE] [--auditall-args "ARGS"] [--no-gates] [--dry-run]

AUDIT.json is an `auditall.py --json` run of the tree to integrate (its `findings` and `untriaged` rows); the VERDICTS files are the agents'
`{key: [verdict, proof]}` files (and a reviewed mirror file, see `verdicts_merge.py --mirror-twins`). Run it from the repository root on a QUIET
tree: `auditall --write-baseline` refuses a run during which src/ include/ config/ moved. Every step stops the command at its first failure, with
the reason and what to do; no step is retried and nothing is committed or pushed.

  1 backup    BASELINE copied to --backup (refused when that file exists with another content: never overwrite a good backup)
  2 merge     `verdicts_merge.merge()` (in process: the same checks as `verdicts_merge.py`: verdict words, proofs, conflicts, downgrades, key is a
              row of the audit) -> --override-out (default BACKUP.override.json, BACKUP without its `.json`); `--mirror-twins` proposals for the open PAL/JP rows go to
              BACKUP.mirror.json: they are never merged, review the file and pass it back as a verdict file
  3 untriaged the rows of the audit that no verdict file (and no SEEDS rule) covers are listed and the command ENDS here (exit 2, nothing written)
              unless --allow-untriaged
  4 gates     BEFORE the write (none reads the audit baseline, and a fix for one of them changes an audit input): `triagecheck.py`,
              `twin_audit.py --check-triage`, `devicecheck.py`, `auditall.py --wiring`, `armshadow.py --check` and the witnesses of the audits
              whose sources differ from --since (`witness.py --since REV --check --head`). Every one runs, then the command stops when one
              failed. --since is required (the last published commit, not HEAD once the round is committed); --no-gates skips them all
  5 write     `auditall.py --write-baseline --override-file OVERRIDE --timeout N` (default 7200 s per audit): it refuses a baseline when an audit
              failed or timed out (exit 2/3: the baseline is untouched, the failed audit is named and its rerun command printed; the audits that
              passed keep their result in the cache, so running this command again is cheap), when the tree moved during the run (exit 2) and when
              there is nothing to write; then every merged key is looked up in the written file (a verdict whose row the run no longer reports
              is lost: failure unless --allow-lost-keys)
  6 check     `auditall.py --check` (the FULL one) must end `OK` (exit 0)

--close (r930) is the one command that says a round may be published: the gates of step 4 and the check of step 6 on the tree as it is, with
the baseline as it is; no verdict file, no audit JSON, no --no-gates. Every step runs, every failure is listed, exit 0 only when none. Run it
last, on the tree to publish (after any edit that followed the write mode). --allow-skipped-witness: a selected witness entry that SKIPs
(revision not in the clone, no port checkout) is not a failure. Logs in --log-dir (default .fzgx/portable/close).

then ONE table: key counts per verdict before/after, keys removed/added, the verdict changes, the audits that failed, the commands run. The table and
the output of every step are also written next to --backup (BACKUP.<step>.log, BACKUP.summary.txt; BACKUP without its `.json`). After a failure that follows the write, the restore
command is printed (never run). `--dry-run` prints the plan and runs nothing (it writes nothing, not even the backup).

Test on a copy (nothing touches the live baseline): `--baseline COPY.json --auditall-args "--from-dir SNAPDIR --cache-dir SCRATCH"` (SNAPDIR: the
`<tool>.out.json` of an earlier run's cache directory; no audit runs and the live cache is untouched) and `--no-gates`. `--selftest`: the order and the refusals with every command faked.
Writes: --backup and the files named after it, --override-out, the baseline (--baseline, default state/portable/audit_baseline.json) and what
auditall itself keeps in its cache directory.
"""
import argparse
import collections
import hashlib
import json
import os
import re
import shlex
import shutil
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(HERE))
LIVE = ROOT / "state/portable/audit_baseline.json"
VERDICT_ORDER = ("harmless", "known", "info", "unproven", "untriaged", "seen-before")


class Stop(Exception):
    """A step failed: `code` is the exit status of integrate.py."""

    def __init__(self, msg, code=1):
        super().__init__(msg)
        self.code = code


def sha(path):
    return hashlib.sha1(Path(path).read_bytes()).hexdigest()


def load_keys(path):
    try:
        return json.loads(Path(path).read_text(encoding="utf-8"))["keys"]
    except (OSError, ValueError, KeyError) as e:
        raise Stop(f"cannot read the baseline {path}: {e}")


def counts(keys):
    c = collections.Counter(v.get("verdict") for v in keys.values())
    return c


class Run:
    def __init__(self, a):
        self.a = a
        self.commands = []
        self.t0 = time.time()
        self.base = Path(a.baseline).resolve()
        bk = Path(a.backup).resolve() if a.backup else None
        self.backup = bk
        if a.close:
            self.prefix = str(Path(a.log_dir).resolve() / "close")
        else:
            self.prefix = str(bk.with_suffix("")) if bk.suffix == ".json" else str(bk)     # BACKUP.<step>.log ... are written next to the backup
        self.override = Path(a.override_out).resolve() if a.override_out else Path(self.prefix + ".override.json")
        self.mirror = Path(self.prefix + ".mirror.json")
        self.summary_lines = []
        self.logs = []

    def say(self, msg=""):
        print(msg, flush=True)
        self.summary_lines.append(msg)

    def logpath(self, step):
        return Path(f"{self.prefix}.{step}.log")

    def auditall(self, *args, extra=True):
        cmd = ["nice", "-n", "15", sys.executable, "tools/portable/auditall.py", *args, "--baseline", str(self.base)]
        if extra:
            cmd += shlex.split(self.a.auditall_args or "")
        return cmd

    def run(self, step, cmd, stream=True):
        """Run `cmd` from the repository root, tee its output to the terminal and to BACKUP.<step>.log; returns (status, text)."""
        shown = " ".join(shlex.quote(c) for c in cmd)
        self.commands.append(shown)
        self.say(f"\n$ {shown}")
        t = time.time()
        p = subprocess.Popen(cmd, cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors="replace", bufsize=1)
        buf = []
        try:
            for ln in p.stdout:
                buf.append(ln)
                if stream:
                    sys.stdout.write(ln)
                    sys.stdout.flush()
            p.wait()
        except BaseException:
            p.kill()
            raise
        text = "".join(buf)
        lp = self.logpath(step)
        if lp:
            lp.write_text(f"$ {shown}\n{text}\n[exit {p.returncode}, {time.time() - t:.0f} s]\n", encoding="utf-8")
            self.logs.append(str(lp))
        if not stream:
            tail = "\n".join(text.strip().splitlines()[-3:])
            self.say(tail)
        self.summary_lines.append(f"[exit {p.returncode}, {time.time() - t:.0f} s]")
        print(f"[exit {p.returncode}, {time.time() - t:.0f} s]", flush=True)
        return p.returncode, text


def plan(r):
    a = r.a
    check = ("check", " ".join(r.auditall("--check", "--json", f"{r.prefix}.check.json", "--timeout", str(a.timeout), *(["--jobs", str(a.jobs)] if a.jobs else []))))
    if a.close:
        return [("gate", c) for c in gates(a)] + [check]
    steps = [
        ("backup", f"copy {r.base} -> {r.backup} (refused when it exists with another content)"),
        ("merge", f"verdicts_merge.merge({len(a.files)} file(s)) against {a.audit} -> {r.override}; --mirror-twins proposals -> {r.mirror}"),
        ("untriaged", "list the audit rows no verdict covers; stop (exit 2) unless --allow-untriaged"),
        *([] if a.no_gates else [("gate", c) for c in gates(a)]),
        ("write", " ".join(r.auditall("--write-baseline", "--override-file", str(r.override), "--timeout", str(a.timeout), *(["--jobs", str(a.jobs)] if a.jobs else [])))),
        ("lookup", "every merged key must be in the written baseline with its verdict"),
        check,
    ]
    steps.append(("table", "key counts per verdict before/after, keys removed/added, failed audits, commands run"))
    return steps


GATES = ["python3 tools/portable/triagecheck.py", "python3 tools/portable/twin_audit.py --check-triage",
         "python3 tools/portable/devicecheck.py", "python3 tools/portable/auditall.py --wiring", "python3 tools/portable/armshadow.py --check"]


def gates(a):
    """The gate commands of this run: the static ones, then the witnesses of the audits whose sources differ from --since."""
    w = ["python3", "tools/portable/witness.py", "--since", a.since, "--check", "--head"]
    w += (["--allow-skip"] if a.allow_skipped_witness else []) + (["--jobs", str(a.jobs)] if a.jobs else []) + shlex.split(a.witness_args or "")
    return GATES + [" ".join(shlex.quote(c) for c in w)]


def step_backup(r):
    if not r.base.exists():
        raise Stop(f"baseline {r.base} does not exist")
    if r.backup.exists():
        if sha(r.backup) != sha(r.base):
            raise Stop(f"backup {r.backup} exists with another content than {r.base}: choose another --backup (a good backup is never overwritten)")
        r.say(f"backup: {r.backup} already holds this baseline (same content)")
    else:
        r.backup.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(r.base, r.backup)
        r.say(f"backup: {r.base} -> {r.backup}")


def step_merge(r):
    import verdicts_merge as VM
    a = r.a
    ns = VM.build_parser().parse_args(
        ["--audit", a.audit, "--baseline", str(r.base), "--out", str(r.override), "--mirror-twins"]
        + sum((["--allow-downgrade-file", n] for n in a.allow_downgrade_file), []) + (["--keep-unknown"] if r.audit_failed else [])
        + list(a.files))
    r.say("\n== merge")
    R = VM.merge(ns, say=lambda m, err=False: r.say(m))
    if R.code:
        raise Stop(f"verdicts_merge refused (exit {R.code}): fix the files named above, nothing was written", 1)
    r.merge = R
    if R.proposals:
        r.mirror.write_text(json.dumps(R.proposals, ensure_ascii=False, indent=0, sort_keys=True) + "\n", encoding="utf-8")
        r.say(f"mirror: {len(R.proposals)} proposal(s) written to {r.mirror} (never merged: review them, then add the file to the verdict files)")


def step_untriaged(r):
    rows = r.merge.open_rows
    if not rows:
        r.say("untriaged: 0 row(s) left open")
        return
    r.say(f"\nuntriaged: {len(rows)} row(s) no verdict file covers:")
    for x in rows:
        r.say(f"  [{x.get('sev')}] {x['key'][:230]}\n      {x['file']}:{x.get('line')} {x['fn']}: {x['msg'][:200]}")
    if r.a.allow_untriaged:
        r.say("--allow-untriaged: the baseline will hold them as `untriaged`")
        return
    hint = f" (proposals for {len(r.merge.proposals)} of them: {r.mirror})" if r.merge.proposals else ""
    raise Stop(f"{len(rows)} row(s) are still untriaged{hint}: write their verdicts, or --allow-untriaged. Nothing was written "
               f"(the baseline is untouched; the backup and {r.override} exist).", 2)


def failed_audits(text):
    """{(tool, "timeout"|"failed")} from the `AUDIT TIMEOUT: tool:` / `AUDIT FAILED: tool:` lines of auditall's stderr."""
    return {(m.group(2), m.group(1).lower()) for m in re.finditer(r"AUDIT (TIMEOUT|FAILED): (\w+)", text)}


def step_write(r):
    a = r.a
    r.say("\n== write the baseline")
    cmd = r.auditall("--write-baseline", "--override-file", str(r.override), "--timeout", str(a.timeout), *(["--jobs", str(a.jobs)] if a.jobs else []))
    before = sha(r.base)
    rc, text = r.run("write", cmd)
    r.failed = failed_audits(text)
    if rc:
        why = "an audit timed out" if rc == 3 else "TREE CHANGED during the run" if "TREE CHANGED" in text else "an audit failed or the tree moved" if rc == 2 else f"exit {rc}"
        untouched = "the baseline is untouched" if sha(r.base) == before else f"THE BASELINE CHANGED: restore it with: cp {r.backup} {r.base}"
        hint = ""
        if r.failed:
            hint = " Failed: " + ", ".join(f"{t} ({k})" for t, k in sorted(r.failed)) + ". The rerun command of each is printed above (`rerun that audit alone`); " \
                   "the audits that passed are cached, so this command can be run again as it is once they pass."
        raise Stop(f"auditall --write-baseline: {why} (exit {rc}); {untouched}.{hint}", 3 if rc == 3 else 1)
    if sha(r.base) == before:
        r.say("note: the written baseline is identical to the old one")
    r.new = load_keys(r.base)


def step_lookup(r):
    import auditall
    canon = auditall.canon_key
    new = {canon(k): v for k, v in r.new.items()}
    lost, wrong = [], []
    for k, (verdict, _proof, _f) in r.merge.merged.items():
        e = new.get(canon(k))
        if e is None:
            lost.append(k)
        elif e.get("verdict") != verdict:
            wrong.append((k, e.get("verdict"), verdict))
    rows_lost = [k for k in lost if k in r.merge.findings]      # a row of the audit the writing run does not report; the others were no row at merge time (listed there)
    left = [k for k, v in r.new.items() if v.get("verdict") == "untriaged"]
    r.say(f"lookup: {len(r.merge.merged)} merged key(s): {len(r.merge.merged) - len(lost) - len(wrong)} in the baseline with their verdict, "
          f"{len(rows_lost)} row(s) of the audit absent, {len(lost) - len(rows_lost)} key(s) that were no row of the audit (kept by --keep-unknown "
          f"after a failed audit; nothing to write), {len(wrong)} with another verdict; {len(left)} untriaged key(s) in the file")
    for k in lost[:15]:
        r.say(f"  ABSENT{'' if k in rows_lost else ' (no row at merge time)'} {k[:220]}")
    for k, got, want in wrong[:15]:
        r.say(f"  WRONG {got} (wanted {want}) {k[:200]}")
    if wrong:
        raise Stop(f"{len(wrong)} merged verdict(s) did not reach the baseline (another verdict on the key)")
    if rows_lost and not r.a.allow_lost_keys:
        raise Stop(f"{len(rows_lost)} merged key(s) are rows of the audit JSON that the run which wrote the baseline no longer reports (the tree "
                   "changed since the audit JSON, or the row was fixed): their verdict is lost. Rerun auditall --json on this tree, or --allow-lost-keys")
    if left and not r.a.allow_untriaged:
        raise Stop(f"{len(left)} untriaged key(s) in the written baseline (a row the audit JSON did not list: the tree differs from it)")


def step_check(r):
    rc, text = r.run("check", r.auditall("--check", "--json", f"{r.prefix}.check.json", "--timeout", str(r.a.timeout),
                                         *(["--jobs", str(r.a.jobs)] if r.a.jobs else [])))
    m = re.findall(r"^auditall: (\w+)", text, re.M)
    r.failed = set(r.failed) | failed_audits(text)
    if rc or not m or m[-1] != "OK":
        raise Stop(f"auditall --check ended {m[-1] if m else '?'} (exit {rc}): the baseline does not describe the tree")


def step_gates(r):
    """Every gate runs (one pass names every failure), then Stop when one failed."""
    failed = []
    for cmd in gates(r.a):
        parts = shlex.split(cmd)
        full = ["nice", "-n", "15", sys.executable, *parts[1:]]
        name = Path(parts[1]).stem + (".wiring" if "--wiring" in parts else "")
        rc, _ = r.run("gate-" + name, full, stream=False)
        if rc:
            failed.append(f"{cmd}: exit {rc} (full output in {r.logpath('gate-' + name)})")
    if failed:
        raise Stop(f"{len(failed)} gate(s) failed. A failure caused by a half-finished edit of another agent is not the round's: rerun on a quiet tree\n  "
                   + "\n  ".join(failed))


def table(r, old):
    new = r.new if getattr(r, "new", None) else load_keys(r.base)
    co, cn = counts(old), counts(new)
    verdicts = [v for v in VERDICT_ORDER if co[v] or cn[v]] + sorted((set(co) | set(cn)) - set(VERDICT_ORDER))
    r.say("\n== summary")
    r.say(f"{'verdict':14}{'before':>9}{'after':>9}{'delta':>8}")
    for v in verdicts:
        r.say(f"{v:14}{co[v]:9}{cn[v]:9}{cn[v] - co[v]:+8}")
    r.say(f"{'keys':14}{len(old):9}{len(new):9}{len(new) - len(old):+8}")
    removed, added = sorted(set(old) - set(new)), sorted(set(new) - set(old))
    r.say(f"keys removed: {len(removed)}, added: {len(added)}")
    for lab, ks in (("removed", removed), ("added", added)):
        for k in ks[:8]:
            r.say(f"  {lab}: {k[:200]}")
        if len(ks) > 8:
            r.say(f"  ... {len(ks) - 8} more {lab}")
    chg = collections.Counter((old[k].get("verdict"), new[k].get("verdict")) for k in old if k in new and old[k].get("verdict") != new[k].get("verdict"))
    r.say("verdict changes (old -> new): " + (", ".join(f"{a} -> {b} x{n}" for (a, b), n in chg.most_common()) or "none"))
    r.say("audits that failed: " + (", ".join(f"{t} ({k})" for t, k in sorted(r.failed)) if r.failed else "none"))
    r.say(f"commands run ({len(r.commands)}):")
    for c in r.commands:
        r.say(f"  {c}")
    r.say(f"total {time.time() - r.t0:.0f} s")
    if r.backup:
        Path(f"{r.prefix}.summary.txt").write_text("\n".join(r.summary_lines) + "\n", encoding="utf-8")


def selftest():
    """The closing run and its gates with every command faked: nothing is audited and nothing of the tree is written."""
    import contextlib
    import io
    import tempfile
    scratch = Path(tempfile.mkdtemp(prefix="integrate_selftest."))
    base, audit, verdicts = scratch / "base.json", scratch / "audit.json", scratch / "v.json"
    base.write_text(json.dumps({"keys": {}}) + "\n")
    audit.write_text(json.dumps({"findings": {}, "untriaged": []}))
    verdicts.write_text("{}")
    head = subprocess.run(["git", "-C", str(ROOT), "rev-parse", "HEAD"], capture_output=True, text=True).stdout.strip()
    bad, real = [], Run.run

    def check(label, ok, why=""):
        print(f"{'ok  ' if ok else 'FAIL'} {label}{'' if ok else '  (' + str(why)[:300] + ')'}")
        if not ok:
            bad.append(label)

    def go(argv, fail=(), check_word="OK"):
        """(exit status, the commands that would have run, everything printed) of main(argv) with `fail` substrings exiting 1."""
        cmds = []

        def fake(r, step, cmd, stream=True):
            shown = " ".join(cmd)
            cmds.append(shown)
            r.commands.append(shown)
            rc = 1 if any(f in shown for f in fail) else 0
            text = ""
            if "auditall.py --check" in shown:
                text = f"auditall: {check_word}\n"
                rc = 0 if check_word == "OK" else 1
            return rc, text
        Run.run = fake
        out = io.StringIO()
        try:
            with contextlib.redirect_stdout(out), contextlib.redirect_stderr(out):
                try:
                    rc = main(argv)
                except SystemExit as e:
                    rc = e.code
        finally:
            Run.run = real
        return rc, cmds, out.getvalue()

    def has(cmds, *words):
        return any(all(w in c for w in words) for c in cmds)

    close = ["--close", "--since", head, "--log-dir", str(scratch / "close"), "--baseline", str(base)]
    before = base.read_bytes()
    rc, cmds, out = go(close)
    check("--close with every step passing exits 0", rc == 0, (rc, out[-300:]))
    for words in (("armshadow.py", "--check"), ("twin_audit.py", "--check-triage"), ("witness.py", "--since " + head, "--check", "--head"),
                  ("auditall.py", "--check"), ("triagecheck.py",), ("devicecheck.py",), ("auditall.py", "--wiring")):
        check("--close runs " + " ".join(words).replace(head, "REV"), has(cmds, *words), cmds)
    check("--close writes no baseline", not has(cmds, "--write-baseline") and base.read_bytes() == before, cmds)
    for label, fail in (("armshadow", "armshadow.py"), ("twin triage", "--check-triage"), ("witness", "witness.py"), ("triagecheck", "triagecheck.py")):
        rc, cmds, out = go(close, fail=(fail,))
        check(f"--close refuses to pass when the {label} step fails, and still runs the rest", rc not in (0, None) and has(cmds, "auditall.py", "--check")
              and has(cmds, "armshadow.py") and has(cmds, "witness.py") and fail in out, (rc, out[-300:]))
    rc, cmds, out = go(close, check_word="NEW")
    check("--close refuses to pass when the full auditall --check is not OK", rc == 1 and has(cmds, "auditall.py", "--check"), (rc, out[-300:]))
    rc, cmds, out = go(close + ["--jobs", "2"])
    check("--jobs reaches the witnesses and the full check", has(cmds, "witness.py", "--jobs 2") and has(cmds, "auditall.py --check", "--jobs 2"), cmds)
    rc, cmds, out = go(close + ["--allow-skipped-witness"])
    check("--allow-skipped-witness reaches witness.py as --allow-skip", has(cmds, "witness.py", "--allow-skip"), cmds)
    for label, argv in (("--close without --since", ["--close", "--log-dir", str(scratch / "c2")]),
                        ("--close with an unknown revision", ["--close", "--since", "no_such_rev_zz", "--log-dir", str(scratch / "c3")]),
                        ("--close --no-gates", close + ["--no-gates"]),
                        ("--close with a verdict file", close + [str(verdicts)])):
        rc, cmds, out = go(argv)
        check(label + " is refused (exit 2) before anything runs", rc == 2 and not cmds and "integrate: STOPPED" in out, (rc, cmds, out[-200:]))
    write = ["--audit", str(audit), "--baseline", str(base), str(verdicts)]
    rc, cmds, out = go(write + ["--backup", str(scratch / "b1.json")])
    check("the write mode without --since (gates on) is refused before anything runs", rc == 2 and not cmds and not (scratch / "b1.json").exists(), (rc, out[-300:]))
    rc, cmds, out = go(write + ["--backup", str(scratch / "b2.json"), "--since", head], fail=("armshadow.py",))
    check("write mode: a failing gate stops before the baseline is written", rc == 1 and has(cmds, "armshadow.py") and not has(cmds, "--write-baseline"),
          (rc, cmds, out[-300:]))
    rc, cmds, out = go(write + ["--backup", str(scratch / "b3.json"), "--since", head])
    order = [next((i for i, c in enumerate(cmds) if w in c), -1) for w in ("armshadow.py", "witness.py", "--write-baseline")]
    check("write mode: exit 0, the gates run before the write", rc == 0 and -1 < order[0] < order[2] and -1 < order[1] < order[2], (rc, order, out[-300:]))
    rc, cmds, out = go(write + ["--backup", str(scratch / "b4.json"), "--no-gates"])
    check("--no-gates does not read like a closed round", rc == 0 and "NOT closed" in out and not has(cmds, "armshadow.py"), (rc, out[-300:]))
    print(f"integrate selftest: {'FAIL' if bad else 'PASS'} (scratch {scratch}, delete it with your own tools)")
    return 1 if bad else 0


def require_since(a):
    """--since names the revision the witnesses are selected against: required whenever the gates run, and it must be a commit."""
    if not a.since:
        raise Stop("--since REV is required (the last published commit): the witnesses of the audits whose sources differ from it are run", 2)
    if subprocess.run(["git", "-C", str(ROOT), "rev-parse", "-q", "--verify", a.since + "^{commit}"], capture_output=True).returncode:
        raise Stop(f"--since {a.since!r} is not a commit of this repository", 2)


def close_round(r):
    """--close: the gates and the full check on the tree as it is; every step runs, every failure is reported."""
    a = r.a
    refused = [n for n, v in (("--no-gates", a.no_gates), ("a verdict file", a.files), ("--audit", a.audit), ("--backup", a.backup)) if v]
    if refused:
        raise Stop(f"--close writes nothing and skips nothing: not with {', '.join(refused)}", 2)
    require_since(a)
    r.say(f"integrate --close: since {a.since}, baseline {r.base} (read only)")
    if a.dry_run:
        r.say("PLAN (dry run, nothing is run or written):")
        for i, (name, what) in enumerate(plan(r), 1):
            r.say(f"  {i}. {name:10} {what}")
        return 0
    Path(r.prefix).parent.mkdir(parents=True, exist_ok=True)
    problems = []
    for step in (step_gates, step_check):
        try:
            step(r)
        except Stop as e:
            problems.append(str(e))
    r.say(f"\ncommands run ({len(r.commands)}):")
    for c in r.commands:
        r.say(f"  {c}")
    r.say(f"total {time.time() - r.t0:.0f} s")
    if problems:
        r.say("\nclose: FAIL (the round is NOT closed)")
        for p in problems:
            r.say(f"  {p}")
    else:
        r.say(f"\nclose: PASS (since {a.since}; no commit, no push)")
    Path(f"{r.prefix}.summary.txt").write_text("\n".join(r.summary_lines) + "\n", encoding="utf-8")
    return 1 if problems else 0


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("files", nargs="*", help="verdict files {key: [verdict, proof]}")
    ap.add_argument("--close", action="store_true", help="the closing run: gates + full auditall --check, nothing is written to the tree")
    ap.add_argument("--since", metavar="REV", help="run the witnesses of the audits whose sources differ from REV (required with the gates)")
    ap.add_argument("--allow-skipped-witness", action="store_true", help="a selected witness entry that SKIPs is not a failure")
    ap.add_argument("--witness-args", default="", metavar="ARGS", help="extra arguments of witness.py (one quoted string): --tree, --parallel 2")
    ap.add_argument("--log-dir", default=str(ROOT / ".fzgx/portable/close"), help="where --close writes its logs")
    ap.add_argument("--selftest", action="store_true", help="check the order and the refusals with every command faked")
    ap.add_argument("--audit", help="auditall.py --json output of the tree (required without --close)")
    ap.add_argument("--backup", help="where the baseline is copied first; the logs are written next to it (required without --close)")
    ap.add_argument("--baseline", default=str(LIVE), help="the baseline to read and write (default state/portable/audit_baseline.json; a COPY for a test)")
    ap.add_argument("--override-out", help="the merged override file (default BACKUP.override.json, BACKUP without its `.json`)")
    ap.add_argument("--allow-downgrade-file", action="append", default=[], metavar="NAME", help="a verdict file allowed to set `unproven` over harmless/known/info")
    ap.add_argument("--allow-untriaged", action="store_true", help="write the baseline although rows are still untriaged")
    ap.add_argument("--allow-failed-audit", action="store_true", help="accept an --audit JSON in which an audit failed (its rows are missing: the keys of its tool are kept as written)")
    ap.add_argument("--allow-lost-keys", action="store_true", help="a merged key the writing run does not report is a warning, not a failure")
    ap.add_argument("--timeout", type=int, default=7200, help="time limit of each audit in the writing run, seconds (default 7200; 0: none)")
    ap.add_argument("--jobs", type=int, help="auditall --jobs N for the writing run")
    ap.add_argument("--auditall-args", default="", metavar="ARGS", help="extra arguments of every auditall call (one quoted string): --from-dir, --cache-dir ...")
    ap.add_argument("--no-gates", action="store_true", help="skip the gates (a test on a copy: the round is not closed by such a run)")
    ap.add_argument("--dry-run", action="store_true", help="print the plan and run nothing")
    a = ap.parse_args(argv)
    os.chdir(ROOT)
    if a.selftest:
        return selftest()
    if not a.close and not (a.audit and a.backup):
        ap.error("--audit and --backup are required without --close")

    r = Run(a)
    r.failed, r.new, r.merge, r.audit_failed = set(), None, None, False
    try:
        if a.close:
            return close_round(r)
        if not a.no_gates:
            require_since(a)
        for f in [a.audit, *a.files]:
            if not Path(f).is_file():
                raise Stop(f"no such file: {f}", 2)
        audit = json.loads(Path(a.audit).read_text(encoding="utf-8"))
        bad = audit.get("failed") or []
        if audit.get("tree_moved"):
            raise Stop(f"{a.audit} was produced by a run during which the tree moved: run auditall --json again on a quiet tree", 2)
        if bad and not a.allow_failed_audit:
            raise Stop(f"{a.audit}: the audit(s) {', '.join(bad)} failed in that run (their rows are missing, so their verdicts would not be found). "
                       "Fill their cache (the rerun command is in auditall's output) and run auditall --json again, or --allow-failed-audit", 2)
        r.audit_failed = bool(bad)
        if not a.files:
            raise Stop("no verdict file given", 2)
        steps = plan(r)
        r.say(f"integrate: {len(a.files)} verdict file(s), audit {a.audit} ({len(audit.get('findings', {}))} rows, "
              f"{len(audit.get('untriaged', []))} untriaged), baseline {r.base}")
        if a.dry_run:
            r.say("PLAN (dry run, nothing is run or written):")
            for i, (name, what) in enumerate(steps, 1):
                r.say(f"  {i}. {name:10} {what}")
            return 0
        old = load_keys(r.base)
        step_backup(r)
        step_merge(r)
        step_untriaged(r)
        if not a.no_gates:
            step_gates(r)
        wrote = False
        try:
            step_write(r)
            wrote = True
            step_lookup(r)
            step_check(r)
        except Stop as e:
            if wrote:
                r.say(f"\nthe baseline was written; restore the old one with: cp {r.backup} {r.base}")
                table(r, old)
            raise
        table(r, old)
        if a.no_gates:
            r.say("\nintegrate: written and checked, gates skipped (--no-gates): the round is NOT closed; run integrate.py --close --since REV")
        else:
            r.say("\nintegrate: OK (no commit, no push: review `git diff state/portable/audit_baseline.json`; after any later edit, --close)")
        return 0
    except Stop as e:
        print(f"\nintegrate: STOPPED: {e}", file=sys.stderr)
        return e.code
    except KeyboardInterrupt:
        print("\nintegrate: interrupted; the baseline is only written by the last step of auditall (atomic enough: it is one write)", file=sys.stderr)
        return 130


if __name__ == "__main__":
    sys.exit(main())
