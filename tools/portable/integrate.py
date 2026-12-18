#!/usr/bin/env python3
"""The integrator's close-of-round steps in ONE command (r850): merge the agents' verdict files, write the audit baseline, run the gates.

  python3 tools/portable/integrate.py --audit AUDIT.json --backup BACKUP.json [VERDICTS.json ...]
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
  4 write     `auditall.py --write-baseline --override-file OVERRIDE --timeout N` (default 7200 s per audit): it refuses a baseline when an audit
              failed or timed out (exit 2/3: the baseline is untouched, the failed audit is named and its rerun command printed; the audits that
              passed keep their result in the cache, so running this command again is cheap), when the tree moved during the run (exit 2) and when
              there is nothing to write; then every merged key is looked up in the written file (a verdict whose row the run no longer reports
              is lost: failure unless --allow-lost-keys)
  5 check     `auditall.py --check` must end `OK` (exit 0)
  6 gates     `triagecheck.py`, `twin_audit.py --check-triage`, `devicecheck.py`, `auditall.py --wiring`, each exit 0 (--no-gates skips them)

then ONE table: key counts per verdict before/after, keys removed/added, the verdict changes, the audits that failed, the commands run. The table and
the output of every step are also written next to --backup (BACKUP.<step>.log, BACKUP.summary.txt; BACKUP without its `.json`). After a failure that follows the write, the restore
command is printed (never run). `--dry-run` prints the plan and runs nothing (it writes nothing, not even the backup).

Test on a copy (nothing touches the live baseline): `--baseline COPY.json --auditall-args "--from-dir SNAPDIR --cache-dir SCRATCH"` (SNAPDIR: the
`<tool>.out.json` of an earlier run's cache directory; no audit runs and the live cache is untouched) and `--no-gates`.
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
    steps = [
        ("backup", f"copy {r.base} -> {r.backup} (refused when it exists with another content)"),
        ("merge", f"verdicts_merge.merge({len(a.files)} file(s)) against {a.audit} -> {r.override}; --mirror-twins proposals -> {r.mirror}"),
        ("untriaged", "list the audit rows no verdict covers; stop (exit 2) unless --allow-untriaged"),
        ("write", " ".join(r.auditall("--write-baseline", "--override-file", str(r.override), "--timeout", str(a.timeout), *(["--jobs", str(a.jobs)] if a.jobs else [])))),
        ("lookup", "every merged key must be in the written baseline with its verdict"),
        ("check", " ".join(r.auditall("--check", "--json", f"{r.prefix}.check.json", "--timeout", str(a.timeout)))),
    ]
    if not a.no_gates:
        steps += [("gate", c) for c in GATES]
    steps.append(("table", "key counts per verdict before/after, keys removed/added, failed audits, commands run"))
    return steps


GATES = ["python3 tools/portable/triagecheck.py", "python3 tools/portable/twin_audit.py --check-triage",
         "python3 tools/portable/devicecheck.py", "python3 tools/portable/auditall.py --wiring"]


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
    rc, text = r.run("check", r.auditall("--check", "--json", f"{r.prefix}.check.json", "--timeout", str(r.a.timeout)))
    m = re.findall(r"^auditall: (\w+)", text, re.M)
    r.failed = set(r.failed) | failed_audits(text)
    if rc or not m or m[-1] != "OK":
        raise Stop(f"auditall --check ended {m[-1] if m else '?'} (exit {rc}): the baseline just written does not describe the tree")


def step_gates(r):
    for cmd in GATES:
        parts = cmd.split()
        full = ["nice", "-n", "15", sys.executable, *parts[1:]]
        name = Path(parts[1]).stem + (".wiring" if "--wiring" in parts else "")
        rc, _ = r.run("gate-" + name, full, stream=False)
        if rc:
            raise Stop(f"{cmd}: exit {rc} (full output in {r.logpath('gate-' + name)}). A failure caused by a half-finished edit of another agent "
                       "is not the baseline's: rerun on a quiet tree")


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


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("files", nargs="*", help="verdict files {key: [verdict, proof]}")
    ap.add_argument("--audit", required=True, help="auditall.py --json output of the tree")
    ap.add_argument("--backup", required=True, help="where the baseline is copied first (the derived logs and files are written next to it)")
    ap.add_argument("--baseline", default=str(LIVE), help="the baseline to read and write (default state/portable/audit_baseline.json; a COPY for a test)")
    ap.add_argument("--override-out", help="the merged override file (default BACKUP.override.json, BACKUP without its `.json`)")
    ap.add_argument("--allow-downgrade-file", action="append", default=[], metavar="NAME", help="a verdict file allowed to set `unproven` over harmless/known/info")
    ap.add_argument("--allow-untriaged", action="store_true", help="write the baseline although rows are still untriaged")
    ap.add_argument("--allow-failed-audit", action="store_true", help="accept an --audit JSON in which an audit failed (its rows are missing: the keys of its tool are kept as written)")
    ap.add_argument("--allow-lost-keys", action="store_true", help="a merged key the writing run does not report is a warning, not a failure")
    ap.add_argument("--timeout", type=int, default=7200, help="time limit of each audit in the writing run, seconds (default 7200; 0: none)")
    ap.add_argument("--jobs", type=int, help="auditall --jobs N for the writing run")
    ap.add_argument("--auditall-args", default="", metavar="ARGS", help="extra arguments of every auditall call (one quoted string): --from-dir, --cache-dir ...")
    ap.add_argument("--no-gates", action="store_true", help="skip triagecheck, twin_audit --check-triage, devicecheck, auditall --wiring")
    ap.add_argument("--dry-run", action="store_true", help="print the plan and run nothing")
    a = ap.parse_args(argv)
    os.chdir(ROOT)

    r = Run(a)
    r.failed, r.new, r.merge, r.audit_failed = set(), None, None, False
    try:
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
        wrote = False
        try:
            step_write(r)
            wrote = True
            step_lookup(r)
            step_check(r)
            if not a.no_gates:
                step_gates(r)
        except Stop as e:
            if wrote:
                r.say(f"\nthe baseline was written; restore the old one with: cp {r.backup} {r.base}")
                table(r, old)
            raise
        table(r, old)
        r.say("\nintegrate: OK (no commit, no push: review `git diff state/portable/audit_baseline.json`)")
        return 0
    except Stop as e:
        print(f"\nintegrate: STOPPED: {e}", file=sys.stderr)
        return e.code
    except KeyboardInterrupt:
        print("\nintegrate: interrupted; the baseline is only written by the last step of auditall (atomic enough: it is one write)", file=sys.stderr)
        return 130


if __name__ == "__main__":
    sys.exit(main())
