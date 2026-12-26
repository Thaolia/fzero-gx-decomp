#!/usr/bin/env python3
"""Witness check: every audit that has a recorded pre-fix witness still finds it (r780).

An audit of tools/portable/ is written after the port found a bug and is validated on the PRE-FIX text of the file that carried it
(`uidx` on car.c before b0bbc69a, `aliasarm` on ghost.c before 5e648b9c, ...). Nothing re-ran those validations: a refactor of an audit, of
`_clang.py`, of the key rules or of the way an audit reads the tree could drop its recall and every `auditall.py --check` stayed green (an
audit that finds nothing is green). This script re-runs them.

  python3 tools/portable/witness.py --list                      the entries (id, audit, class, request, fix commit, files)
  python3 tools/portable/witness.py [--only TOOL|ID[,..]] [--check] [--head] [--tree DIR] [--jobs N] [--parallel 2] [--json OUT] [-v] [--fast]
  python3 tools/portable/witness.py --since REV [--check --head] [--allow-skip]
                                                               only the entries whose audit sources differ from REV (see `--since` below);
                                                               with --check a SKIPped entry fails too (--allow-skip: it does not)
  python3 tools/portable/witness.py --coverage                  every audit of auditall.TOOLS has an entry or a `no_witness` reason (exit 2 if not);
                                                               audits and bug classes with a witness / with a pin only / without
  python3 tools/portable/witness.py --probe ID[,ID] [--rows REGEX]  a new witness: print the keys of the rows of the entry ID as they are
                                                               (copy the lines you want into `keys`; `--rows` keeps the matching ones)
  python3 tools/portable/witness.py --resolve-pending SHA [--only ID[,..]]   rewrite `"fix": "PENDING"` to SHA (see below); runs nothing else
  python3 tools/portable/witness.py --selftest                 the PENDING rules, the rewrite and the entry validation on synthetic files

For each entry of tools/portable/witness.json (fields below):
  1. the PRE-FIX state is built in a THROWAWAY tree (`tools/portable/mkworkcopy.sh DIR --link-base --no-regional`, ~30 s and 700 MB, made once
     and reused; `--tree DIR`, default `<tmp>/fzgx_witness/<hash of the repository path>-<first 8 of the repository HEAD>`: a tree is the
     snapshot of ONE HEAD, so a commit of the repository builds a new tree instead of refusing the old one (r840; the older trees stay, an agent
     cannot delete them: the run lists them, remove them with your own tools). The original checkout is never written: the files of
     the entry are copied there with `git show <pre>:<path>` and put back from the tree's own HEAD afterwards (no checkout, no stash, no reset);
     `tools/portable/` of the live tree is copied into the throwaway tree first, so the audits under test are the ones of the working tree.
     A new tree gets a copy of the live tree's `.fzgx/portable/scan_cache` (`--no-seed-cache` to skip it; the entries are valid by content,
     but a parse keyed on the tree's own path is cold once: the first `--check` in a fresh tree takes about an hour on a loaded machine,
     the next ones minutes). Only one run at a time per tree (a lock); a run that was killed is healed by the next one.
  2. the audit runs there the way auditall.py starts it (`TOOLS[tool]` script and extra arguments, `--jobs N`, `--json OUT`) with the entry's
     `args`; its rows go through the SAME adapter and key function as auditall.py (`tool|class|file|function|message`, KEY_RULES applied);
     a shell audit (`gccall.sh`, auditall's `.sh` entries) is started as `bash script -j N args` and its stdout is the raw text its adapter reads;
  3. the verdict: PASS (every regex of `keys` matches a row of at least `min_sev`), FAIL (a regex matches no row: the audit lost recall, or the
     witness is stale), ERROR (the audit crashed, timed out or printed no JSON), SKIP (the state cannot be rebuilt: revision not in the clone,
     file absent at that revision; the reason is printed).
  With `--head` the same audit also runs on the LIVE tree and an entry with `expect_head_silent` fails when a witness key is still there at
  `head_min_sev` (the fix is supposed to silence the audit: if it does not, either the fix regressed or the audit is too loud).
  `--check` exits 1 on any FAIL or ERROR (SKIP is reported, never fatal). `--fast` leaves out the entries marked `slow`.

A tool that is not an auditall audit (portflags.py --check, triagecheck.py: the checks of classes 35 and 41) is a SCRIPT entry
(`kind: "script"`, r800): `script` (a file of tools/portable/) runs with `args` in the throwaway tree after the files of the pre-fix revision
were restored, its stdout + stderr (and exit status) are the evidence: every regex of `keys` must match the text (re.search, MULTILINE)
and, when `pre_exit` is given, the exit status must be in that list; with `expect_head_silent` the live tree's run must exit with
`head_exit` (default 0, a list, or null) and match none of `head_keys` (default: none). Script entries are never counted as audits of auditall.

A PIN entry (`kind: "pin"`, r810) is for a bug class that has no pre-fix text to restore (the fix is in the port, the request closed with no decomp
change, or the audit reports no row on any pre-fix text): it says "this row must stay reported on HEAD". The audit runs on the LIVE tree (no
throwaway tree, no restored file, no `--head` needed) with `args` and every regex of `keys` must match an auditall key of at least `min_sev`.
PASS means the audit still sees the row; FAIL means the row is gone: the audit lost recall, or the code was fixed (then read the class row of
docs/PORTABLE_BUG_CLASSES.md again and replace the pin by a real witness or drop it). A pin is weaker than a witness (it proves recall on the text
HEAD has, not on the defect) and is counted separately: an audit that has only a pin keeps its `no_witness` reason, and `--coverage` lists the
classes with a witness, with a pin only, and without either. Never write a pin for a row that does not exist on HEAD: a class with no row stays
a class without a witness.

`--since REV` (r930): the round's closing run. Selected are the entries of an audit (and its pins) whose inputs (`auditall.tool_inputs`: the
script, what it imports, DEPS with its triage file, the shared flags) differ from REV (tracked diff plus untracked files; a `.py` whose parsed
code is the same does not count), EVERY audit and pin entry when auditall.py's code differs (it holds the adapters and KEY_RULES), a script
entry whose script or a file it names differs, and every entry that REV's witness.json lacks or holds with other fields. A change of src/,
include/ or config/ alone selects nothing (that is what `auditall.py --check` reads). Nothing selected is printed as such and exits 0 without
building the throwaway tree; a REV git cannot read is exit 2. Changed audits that have no entry are named. witness.py's own logic is
covered by --selftest, not by this selection.

`"fix": "PENDING"` (r15): an entry written in the same patch as the tool change it witnesses has no fix commit yet (round 14 had to drop two
entries before the gate). PENDING is accepted by the validation and by `--check` (never a FAIL by itself; each run prints a note and the summary
counts them). The pre-fix state is the entry's `pre`, else HEAD (the working tree holds the fix, HEAD is the state before it). Once the commit exists:
`witness.py --resolve-pending SHA` rewrites every PENDING (or only `--only ID,..`) to the first 8 digits of SHA, text edit of that one value, the rest of
the file byte for byte; an entry without `pre` then has `SHA~1` as its pre-fix state, so SHA must be the commit that makes the fix on top of the HEAD the
entry was written against. `pre` itself never takes PENDING.

A draft entry that still carries a placeholder (`"fix": "FIX_COMMIT"`) or a field the file does not know (`"rev"`: the field is `fix`) is a
problem of the file: every run but `--probe` stops with exit 2 and names the entry; `--probe` of a draft works with an explicit `pre`.

witness.json: {"entries": [ENTRY, ...], "no_witness": {AUDIT: reason}}. Every audit of auditall.TOOLS has an entry or a reason (`--coverage`,
and `--check` refuses a file that misses one: a new audit brings its witness or its reason in the same patch). ENTRY =
  id              unique name `<tool>-<M-xxx or tag>`
  tool            the auditall TOOLS name (auditall.py --wiring lists them); a script entry names its tool freely
  kind            "audit" (default), "script" or "pin" (see above; a pin has no fix, pre, files, mode, head_* or expect_head_silent)
  script          script entries: the file of tools/portable/ that is run (python3, or bash for .sh)
  pre_exit        script entries: the exit statuses the pre-fix run must have (default: any)
  head_exit       script entries: the exit status (or a list of them, or null: not checked) the live tree's run must have (default 0)
  skip_when       script entries: regexes that, found in the pre-fix run's text, make the entry SKIP (the tool skipped its own check: no port checkout)
  class           bug class number(s) of docs/PORTABLE_BUG_CLASSES.md
  request         M-xxx (or r-number) of the request the witness comes from
  fix             the commit that fixed it (a hash of this repository): the pre-fix state is `<pre>` = `<fix>~1` unless `pre` is given;
                  `PENDING` while that commit does not exist yet (pre-fix state: `pre`, else HEAD; see above)
  pre             optional explicit revision of the pre-fix state
  mode            "overlay" (default): `files` are restored from `pre` into the throwaway tree (HEAD for the rest);
                  "rev": the audit's own `--rev` exports the whole tree of `pre` (args hold `--rev` and `{pre}`); slower, coherent
  files           the files restored at `pre` (overlay mode; headers a file needs included)
  args            arguments after the standard ones (file names, `--only`, `--no-triage`, `--all`, `--rev {pre}`)
  head_args       arguments of the live-tree run (default: args without a `--rev X` pair and without `--no-triage`: the tree as it is judged)
  keys            regexes searched (re.search) in the auditall key of the rows; ALL must match
  min_sev         lowest severity of a matching row (info, low, med, high; default info)
  expect_head_silent  true: with --head none of `head_keys` (default `keys`) may match a row of `head_min_sev` or more
  head_min_sev    default `med`: the closed rows of a triage file and the `guarded` rows stay as info keys on HEAD
  slow            true: more than about 100 s on a warm tree (left out by --fast)
  (a pin needs: id, tool, kind, class, request, keys, note; and may have args, min_sev, slow, timeout)
  timeout         seconds (default 3600: a cold whole-tree libclang audit takes 10 to 25 minutes on a loaded machine)
  note            why the entry looks the way it does (the commit, the rows seen on the day it was recorded)
--parallel 2 (r810) runs the two halves of the entries side by side: one thread does the pre-fix runs one after the other in the throwaway tree,
another the live-tree runs (the HEAD half of an audit entry, the pins) one after the other; an entry is judged when both halves are in, the
verdicts are the same as with --parallel 1 (the default) and the wall time is about the longer of the two sums instead of their sum. The peak
is two audits at once, each with `--jobs N` workers: a machine that is budgeted for one audit stays with the default. In both modes the live-tree
half of an entry reuses the run of an earlier entry of the same invocation with the same audit and the same arguments (`heapbudget`, `lp64`,
`shadowpad`, `idxunder` entries that differ only in their pre-fix files): the live tree is the same for both. Each line prints the time of
both halves, `(pre Ns, head Ns)`.
Exit status: 0 all PASS/SKIP, 1 a FAIL or ERROR with --check, 2 usage, a witness file with a problem, or the throwaway tree cannot be used.
"""
import argparse
import fcntl
import hashlib
import json
import os
import re
import shutil
import signal
import subprocess
import sys
import tempfile
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
WITNESS = HERE / "witness.json"
SEV = {"info": 0, "low": 1, "med": 2, "high": 3}
COPY_SUFFIX = (".py", ".json", ".sh")


def adapt_main(tool, jpath):
    """--adapt TOOL JSON (cwd = the tree the audit ran in): the rows of the audit's JSON as auditall.py keys them, printed as JSON."""
    sys.path.insert(0, str(HERE))
    import auditall
    text = Path(jpath).read_text()
    data = text if auditall.TOOLS[tool][0].endswith(".sh") else json.loads(text)
    rows = {}
    for f in auditall.TOOLS[tool][2](data):
        k = auditall.key_of(tool, f)
        if k not in rows or auditall.SEV[f["sev"]] > auditall.SEV[rows[k]["sev"]]:
            rows[k] = {"key": k, "sev": f["sev"], "cls": f["cls"], "file": f["file"], "fn": f["fn"], "line": f.get("line", 0)}
    print(json.dumps(list(rows.values())))


def run(cmd, cwd, timeout=None, env=None):
    """subprocess.run in a session of its own: a timeout kills the whole group (libclang workers, GCC)."""
    p = subprocess.Popen(cmd, cwd=cwd, env=env, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, start_new_session=True)
    try:
        out, err = p.communicate(timeout=timeout)
    except subprocess.TimeoutExpired:
        os.killpg(p.pid, signal.SIGKILL)
        out, err = p.communicate()
        return 124, out, err + f"\ntimeout after {timeout}s"
    return p.returncode, out, err


def default_tree():
    """<tmp>/fzgx_witness/<hash of the repository path>-<HEAD>: a tree is made from one HEAD (mkworkcopy.sh clones it, and the generated files
    of build/ are those of that moment), so the name carries it. Refreshing a tree in place would keep the build files of the old HEAD."""
    rc, out = git(ROOT, "rev-parse", "HEAD")
    head = out.decode().strip()[:8]
    if rc or not head:
        raise SystemExit("witness: cannot read the repository HEAD (git rev-parse HEAD failed): pass --tree DIR")
    base = Path(tempfile.gettempdir()) / "fzgx_witness"
    ident = hashlib.sha1(str(ROOT).encode()).hexdigest()[:8]
    tree = base / f"{ident}-{head}"
    stale = sorted(d.name for d in base.iterdir() if d.is_dir() and d.name.startswith(ident) and d != tree) if base.is_dir() else []
    if stale:
        print(f"witness: {len(stale)} throwaway tree(s) of an older HEAD stay in {base} (not reused, remove with your own tools): "
              + ", ".join(stale), flush=True)
    return tree


def git(root, *args):
    r = subprocess.run(["git", "-C", str(root)] + list(args), capture_output=True)
    return r.returncode, r.stdout


def rev_ok(root, rev):
    return git(root, "rev-parse", "-q", "--verify", rev + "^{commit}")[0] == 0


def show(root, rev, path):
    rc, out = git(root, "show", f"{rev}:{path}")
    return out if rc == 0 else None


class Tree:
    """The throwaway tree: made by mkworkcopy.sh, files restored from its own HEAD after every entry."""

    def __init__(self, path, src, seed=True):
        self.path, self.src, self.seed = Path(path).resolve(), src, seed
        self.touched = set()
        self.journal = self.path / ".fzgx/witness_touched.json"
        self.lock = None

    def prepare(self):
        if str(self.path) == str(ROOT) or str(ROOT) in map(str, self.path.parents):
            raise SystemExit(f"witness: refusing {self.path}: the throwaway tree must be outside the repository")
        if not self.path.exists() or not any(self.path.iterdir()):
            print(f"witness: building the throwaway tree {self.path} (mkworkcopy.sh, once)", flush=True)
            r = subprocess.run(["bash", str(HERE / "mkworkcopy.sh"), str(self.path), "--link-base", "--no-regional"],
                               capture_output=True, text=True)
            if r.returncode:
                raise SystemExit("witness: mkworkcopy.sh failed:\n" + (r.stdout + r.stderr)[-800:])
            self.seed_cache()
        if not (self.path / ".fzgx/workcopy").exists():
            raise SystemExit(f"witness: {self.path} is not a work copy made by mkworkcopy.sh (no .fzgx/workcopy): pass another --tree")
        head, thead = git(ROOT, "rev-parse", "HEAD")[1].strip(), git(self.path, "rev-parse", "HEAD")[1].strip()
        if head != thead:
            raise SystemExit(f"witness: the throwaway tree {self.path} is at {thead[:8].decode()}, the repository at {head[:8].decode()}: "
                             "an explicit --tree is never refreshed: delete it (with your own tools), pass another --tree or drop --tree "
                             "(the default tree is named after the HEAD)")
        self.lock = open(self.path / ".fzgx/witness.lock", "w")
        try:
            fcntl.flock(self.lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except OSError:
            raise SystemExit(f"witness: another run holds {self.path}: use another --tree")
        self.heal()
        self.sync_tools()

    def seed_cache(self):
        """The audits keep the parse of each file in .fzgx/portable/scan_cache, valid by CONTENT: a copy of the live tree's cache makes the first
        run of a whole-tree audit in the new tree warm (a cold libclang scan of the 3,900 sources is minutes per audit, several loaded cores)."""
        live = ROOT / ".fzgx/portable/scan_cache"
        if self.seed and live.is_dir():
            dst = self.path / ".fzgx/portable/scan_cache"
            dst.mkdir(parents=True, exist_ok=True)
            print("witness: seeding the scan cache from the live tree (read only)", flush=True)
            subprocess.run(["nice", "-n", "15", "cp", "-an", str(live) + "/.", str(dst) + "/"], capture_output=True)

    def heal(self):
        """A crashed run leaves restored files behind: put every modified tracked file back from the tree's HEAD."""
        rc, out = git(self.path, "status", "--porcelain", "--untracked-files=no")
        for line in out.decode().splitlines():
            if line[:2].strip() in ("M", "MM", "AM", "D", "T", "A"):
                self.restore(line[3:].strip())
        if self.journal.exists():       # files of a crashed run that HEAD does not have (new at the pre-fix revision)
            for f in json.loads(self.journal.read_text()):
                self.restore(f)
            self.journal.unlink()

    def sync_tools(self):
        dst = self.path / "tools/portable"
        for f in sorted(HERE.iterdir()):
            if f.is_file() and f.suffix in COPY_SUFFIX:
                d = dst / f.name
                if not d.exists() or d.read_bytes() != f.read_bytes():
                    shutil.copy2(f, d)

    def put(self, rev, path):
        data = show(self.src, rev, path)
        if data is None:
            return False
        t = self.path / path
        t.parent.mkdir(parents=True, exist_ok=True)
        self.touched.add(path)
        self.journal.write_text(json.dumps(sorted(self.touched)))
        t.write_bytes(data)
        return True

    def restore(self, path):
        data = show(self.path, "HEAD", path)
        t = self.path / path
        if path.startswith("tools/portable/") and (ROOT / path).is_file():
            data = (ROOT / path).read_bytes()      # the audits under test are the live tree's (sync_tools), an overlay of one must not revert them to HEAD
        if data is None:
            if t.exists():
                t.unlink()
        else:
            t.write_bytes(data)

    def restore_all(self):
        for p in sorted(self.touched):
            self.restore(p)
        self.touched.clear()
        self.journal.unlink(missing_ok=True)


PENDING = "PENDING"


def is_pending(e):
    return e.get("fix") == PENDING


def pre_rev(e):
    if e.get("pre"):
        return e["pre"]
    return "HEAD" if is_pending(e) else e["fix"] + "~1"


def strip_rev(args):
    out, skip = [], False
    for a in args:
        if skip:
            skip = False
        elif a == "--rev":
            skip = True
        else:
            out.append(a)
    return out


def audit_rows(root, e, args, jobs, timeout, auditall):
    """(error, rows) of one run of the entry's audit in `root`."""
    tool = e["tool"]
    script, extra, _ad, _fast = auditall.TOOLS[tool]
    path = root / "tools/portable" / script
    if not path.exists():
        return f"the audit script tools/portable/{script} is gone", []
    with tempfile.TemporaryDirectory(prefix="witness_") as td:
        return _audit_rows(root, e, args, jobs, timeout, auditall, path, Path(td) / "rows.json")


def _audit_rows(root, e, args, jobs, timeout, auditall, path, out):
    tool = e["tool"]
    extra = auditall.TOOLS[tool][1]
    shell = str(path).endswith(".sh")
    if shell:       # gccall.sh: no --json, the FAIL blocks on stdout are the rows (auditall.run_tool reads them the same way); exit 1 = a file fails
        cmd = ["bash", str(path), "-j", str(jobs)] + list(extra) + args
    else:
        cmd = [sys.executable, str(path)] + ([] if tool in auditall.NO_JOBS else ["--jobs", str(jobs)]) + ["--json", str(out)] + list(extra) + args
    env = dict(os.environ, PYTHONHASHSEED="0", PYTHONFAULTHANDLER="1")
    t0 = time.time()
    rc, so, se = run(["nice", "-n", "15"] + cmd, root, timeout, env)
    if rc not in ((0, 1) if shell else auditall.OK_RC.get(tool, (0,))):
        return f"exit {rc} after {time.time() - t0:.0f}s: " + "\n".join((se or so).strip().splitlines()[-6:]), []
    if "Traceback (most recent call last)" in (se or ""):       # auditall.run_tool: a traceback is a failure, never zero rows (a worker died, the audit went on)
        return "the audit printed a traceback: " + "\n".join(se.strip().splitlines()[-6:]), []
    if shell:
        out.write_text(so)
    if not out.exists():
        return "no JSON written: " + "\n".join((se or so).strip().splitlines()[-4:]), []
    rc, so, se = run([sys.executable, str(root / "tools/portable/witness.py"), "--adapt", tool, str(out)], root, 300, env)
    if rc:
        return "adapter failed: " + "\n".join(se.strip().splitlines()[-4:]), []
    try:
        return "", json.loads(so)
    except ValueError as ex:
        return f"adapter output unreadable: {ex}", []


def script_run(root, e, args, timeout):
    """(error, exit status, text) of one run of the script of a script entry in `root` (stdout + stderr)."""
    path = root / "tools/portable" / e["script"]
    if not path.exists():
        return f"the script tools/portable/{e['script']} is gone", 0, ""
    cmd = (["bash"] if path.suffix == ".sh" else [sys.executable]) + [str(path)] + list(args)
    rc, so, se = run(["nice", "-n", "15"] + cmd, root, timeout, dict(os.environ, PYTHONHASHSEED="0"))
    if rc == 124:
        return se.strip().splitlines()[-1], rc, so
    return "", rc, so + se


def judge_script(e, tree, with_head):
    """The verdict of a script entry (the same PASS / FAIL / ERROR / SKIP as an audit entry)."""
    res = {"id": e["id"], "tool": e["tool"], "status": "", "why": "", "secs": 0.0, "head": ""}
    t0 = time.time()
    pre = pre_rev(e)
    timeout = e.get("timeout", 600)
    try:
        if not rev_ok(ROOT, pre):
            res.update(status="SKIP", why=f"revision {pre} is not in this clone (shallow history?)")
            return res
        gone = [f for f in e.get("files", []) if show(ROOT, pre, f) is None]
        if gone:
            res.update(status="SKIP", why=f"absent at {pre}: {', '.join(gone)}")
            return res
        for f in e.get("files", []):
            tree.put(pre, f)
        eargs = [a.replace("{pre}", pre) for a in e.get("args", [])]
        err, rc, text = script_run(tree.path, e, eargs, timeout)
        tree.restore_all()
        if err:
            res.update(status="ERROR", why=err)
            return res
        skip = [rx for rx in e.get("skip_when", []) if re.search(rx, text, re.M)]
        if skip:
            res.update(status="SKIP", why=f"the tool did not run its check here ({skip[0]})")
            return res
        miss = [rx for rx in e["keys"] if not re.search(rx, text, re.M)]
        wrong = e.get("pre_exit") is not None and rc not in e["pre_exit"]
        if miss or wrong:
            res.update(status="FAIL", why=(f"no line for {len(miss)} of {len(e['keys'])} keys: " + "; ".join(miss) if miss else "")
                       + (f" exit {rc}, expected one of {e['pre_exit']}" if wrong else "")
                       + f"  [last lines: {' / '.join(text.strip().splitlines()[-3:])[:200]}]")
        else:
            res.update(status="PASS", why=f"exit {rc}, {len(e['keys'])} keys found")
        if with_head and e.get("expect_head_silent"):
            hargs = [a.replace("{pre}", pre) for a in e["head_args"]] if "head_args" in e else eargs
            hexit = e.get("head_exit", [0])
            hexit = None if hexit is None else (hexit if isinstance(hexit, list) else [hexit])
            err, hrc, htext = script_run(ROOT, e, hargs, timeout)
            loud = [rx for rx in e.get("head_keys", []) if re.search(rx, htext, re.M)]
            if not err and re.search(r"^Traceback \(most recent call last\)", htext, re.M):
                err = "the script crashed on the live tree (a crash is not a silent run, whatever head_exit says): " + " / ".join(htext.strip().splitlines()[-2:])[:200]
            if err:
                res["head"] = "ERROR " + err
                res["status"] = "ERROR" if res["status"] == "PASS" else res["status"]
            elif loud or (hexit is not None and hrc not in hexit):
                res["head"] = f"LOUD exit {hrc}" + (f", keys {loud}" if loud else "")
                if res["status"] == "PASS":
                    res.update(status="FAIL", why=("the live tree's run still matches " + str(loud) if loud else f"the live tree's run exits {hrc} (expected {hexit})")
                               + ": " + " / ".join(htext.strip().splitlines()[-2:])[:200])
            else:
                res["head"] = "silent"
    finally:
        tree.restore_all()
        res["secs"] = round(time.time() - t0, 1)
    return res


def matching(rows, rxs, min_sev):
    """{regex: [rows]} for the rows of at least min_sev."""
    lo = SEV[min_sev]
    return {rx: [r for r in rows if SEV[r["sev"]] >= lo and re.search(rx, r["key"])] for rx in rxs}


def head_args_of(e, pre):
    """The arguments of the live-tree run of an audit entry (`head_args`, or the entry's own without `--rev X` and `--no-triage`)."""
    if "head_args" in e:
        return [a.replace("{pre}", pre) for a in e["head_args"]]
    return [a for a in strip_rev([a.replace("{pre}", pre) for a in e.get("args", [])]) if a != "--no-triage"]


def head_outcome(e, jobs, auditall, memo):
    """The live-tree half of an audit entry: {"skip": text} | {"err": text} | {"rows": [...], "secs": s}. `memo` (a dict or None) keeps the
    outcome of an (audit, arguments) pair that ran without error: the live tree does not change during an invocation."""
    t0 = time.time()
    pre = pre_rev(e)
    hargs = head_args_of(e, pre)
    missing = [a for a in hargs if a.startswith(("src/", "include/")) and a.endswith((".c", ".h")) and not (ROOT / a).exists()]
    if missing:
        return {"skip": "SKIP (absent at HEAD: " + ", ".join(missing) + ")", "secs": 0.0}
    key = (e["tool"], tuple(hargs))
    if memo is not None and key in memo:
        return {**memo[key], "secs": 0.0, "reused": True}
    err, hrows = audit_rows(ROOT, e, hargs, jobs, e.get("timeout", 3600), auditall)
    out = {"err": err, "rows": hrows, "secs": time.time() - t0}
    if memo is not None and not err:
        memo[key] = out
    return out


def apply_head(res, e, outcome):
    """Fold the live-tree half into the verdict: an entry that passed fails when its witness key is still reported on HEAD."""
    if "skip" in outcome:
        res["head"] = outcome["skip"]
    elif outcome.get("err"):
        res["head"] = "ERROR " + outcome["err"]
        res["status"] = "ERROR" if res["status"] == "PASS" else res["status"]
        res["why"] += "; HEAD run: " + outcome["err"]
    else:
        hh = matching(outcome["rows"], e.get("head_keys", e["keys"]), e.get("head_min_sev", "med"))
        loud = sorted({r["key"] for h in hh.values() for r in h})
        if loud:
            res["head"] = "LOUD " + " / ".join(k[:140] for k in loud[:3])
            if res["status"] == "PASS":
                res.update(status="FAIL", why="the witness key is still reported on HEAD (expect_head_silent): " + loud[0][:160])
        else:
            res["head"] = "silent"
    res["head_secs"] = round(outcome.get("secs", 0.0), 1)
    res["secs"] = round(res.get("pre_secs", 0.0) + res["head_secs"], 1)


def judge_pre(e, tree, jobs, auditall):
    """The pre-fix half of an audit entry, run in the throwaway tree: (verdict, True when the live-tree half applies to it).
    A SKIP, an ERROR and a stale entry are final (no live-tree half)."""
    res = {"id": e["id"], "tool": e["tool"], "status": "", "why": "", "secs": 0.0, "head": ""}
    t0 = time.time()
    pre = pre_rev(e)
    timeout = e.get("timeout", 3600)
    wants_head = False
    try:
        if not rev_ok(ROOT, pre):
            res.update(status="SKIP", why=f"revision {pre} is not in this clone (shallow history?)")
            return res, False
        if e["tool"] not in auditall.TOOLS:
            res.update(status="FAIL", why=f"the audit {e['tool']} is no longer in auditall.TOOLS (witness stale or audit dropped)")
            return res, False
        mode = e.get("mode", "overlay")
        eargs = [a.replace("{pre}", pre) for a in e.get("args", [])]
        if mode == "overlay":
            gone = [f for f in e.get("files", []) if show(ROOT, pre, f) is None]
            if gone:
                res.update(status="SKIP", why=f"absent at {pre}: {', '.join(gone)}")
                return res, False
            for f in e.get("files", []):
                tree.put(pre, f)
        err, rows = audit_rows(tree.path, e, eargs, jobs, timeout, auditall)
        tree.restore_all()
        if err:
            res.update(status="ERROR", why=err)
            return res, False
        hits = matching(rows, e["keys"], e.get("min_sev", "info"))
        miss = [rx for rx, h in hits.items() if not h]
        res["rows"] = len(rows)
        res["matched"] = {rx: [r["key"] for r in h] for rx, h in hits.items()}
        if miss:
            names = [Path(f).name for f in e.get("files", [])] or [""]
            near = sorted({r["key"] for r in rows if any(n in r["key"] for n in names)})[:4]
            res.update(status="FAIL", why=f"no row for {len(miss)} of {len(hits)} keys ({len(rows)} rows): " + "; ".join(miss)
                       + ("  [rows in the files: " + " / ".join(n[:140] for n in near) + "]" if near else ""))
        else:
            res.update(status="PASS", why=f"{len(rows)} rows, {sum(len(h) for h in hits.values())} witness rows")
        wants_head = bool(e.get("expect_head_silent"))
    finally:
        tree.restore_all()
        res["pre_secs"] = round(time.time() - t0, 1)
        res["secs"] = res["pre_secs"]
    return res, wants_head


def judge(e, tree, jobs, with_head, auditall, memo=None):
    """The verdict of one entry, both halves one after the other."""
    if e.get("kind") == "script":
        return judge_script(e, tree, with_head)
    if e.get("kind") == "pin":
        return judge_pin(e, jobs, auditall)
    res, wants_head = judge_pre(e, tree, jobs, auditall)
    if with_head and wants_head:
        apply_head(res, e, head_outcome(e, jobs, auditall, memo))
    return res


def judge_pin(e, jobs, auditall):
    """The verdict of a pin entry: the audit runs on the live tree and every key must still match a row (no pre-fix state, no throwaway tree)."""
    res = {"id": e["id"], "tool": e["tool"], "status": "", "why": "", "secs": 0.0, "head": "pin"}
    t0 = time.time()
    try:
        if e["tool"] not in auditall.TOOLS:
            res.update(status="FAIL", why=f"the audit {e['tool']} is no longer in auditall.TOOLS (pin stale or audit dropped)")
            return res
        missing = [a for a in e.get("args", []) if a.startswith(("src/", "include/")) and a.endswith((".c", ".h")) and not (ROOT / a).exists()]
        if missing:
            res.update(status="FAIL", why="the pinned file is gone: " + ", ".join(missing) + " (the code moved or was deleted: re-read the pin)")
            return res
        err, rows = audit_rows(ROOT, e, list(e.get("args", [])), jobs, e.get("timeout", 3600), auditall)
        if err:
            res.update(status="ERROR", why=err)
            return res
        hits = matching(rows, e["keys"], e.get("min_sev", "info"))
        miss = [rx for rx, h in hits.items() if not h]
        res["rows"] = len(rows)
        res["matched"] = {rx: [r["key"] for r in h] for rx, h in hits.items()}
        if miss:
            res.update(status="FAIL", why=f"the pinned row is gone, {len(miss)} of {len(hits)} keys ({len(rows)} rows): " + "; ".join(miss)
                       + "  [the audit lost recall, or the code was fixed: read the class row of docs/PORTABLE_BUG_CLASSES.md again, then replace the pin"
                       " by a witness or drop it]")
        else:
            res.update(status="PASS", why=f"{len(rows)} rows, {sum(len(h) for h in hits.values())} pinned rows")
    finally:
        res["secs"] = round(time.time() - t0, 1)
    return res


def coverage(entries, no_witness, auditall):
    """Audits of auditall.TOOLS that have neither an entry nor a reason in `no_witness`; reasons that are stale: [text]."""
    have = {e["tool"] for e in entries if e.get("kind") not in ("script", "pin")}
    bad = [f"{t}: an audit with no witness entry and no `no_witness` reason (add the entry in the patch that wires the audit)"
           for t in sorted(set(auditall.TOOLS) - have - set(no_witness))]
    bad += [f"no_witness {t}: no such audit in auditall.TOOLS" for t in sorted(set(no_witness) - set(auditall.TOOLS))]
    bad += [f"no_witness {t}: the audit has an entry now (drop the reason)" for t in sorted(set(no_witness) & have)]
    bad += [f"no_witness {t}: the reason is empty" for t, why in sorted(no_witness.items()) if not str(why).strip()]
    return bad


CLASS_DOC = ROOT / "docs/PORTABLE_BUG_CLASSES.md"


def class_numbers(value):
    """The bug class numbers an entry's `class` field names (an int, a list, or a text such as `gap: memory budget`: none)."""
    vals = value if isinstance(value, list) else [value]
    return {v for v in vals if isinstance(v, int)}


def class_coverage(entries, doc=CLASS_DOC):
    """(all classes of the catalogue, classes with a witness entry, classes with a pin and no witness) from the first column of the catalogue
    table of docs/PORTABLE_BUG_CLASSES.md."""
    allc = set()
    if doc.exists():
        allc = {int(m.group(1)) for m in re.finditer(r"^\| (\d+) \| ", doc.read_text(), re.M)}
    have, pinned = set(), set()
    for e in entries:
        (pinned if e.get("kind") == "pin" else have).update(class_numbers(e.get("class")))
    if allc:
        have &= allc
        pinned &= allc
    return allc, have, pinned - have


FIELDS = {"id", "tool", "kind", "script", "pre_exit", "head_exit", "skip_when", "class", "request", "fix", "pre", "mode", "files", "args", "head_args",
          "keys", "head_keys", "min_sev", "expect_head_silent", "head_min_sev", "slow", "timeout", "note"}
PIN_NO = ("fix", "pre", "mode", "files", "head_args", "head_keys", "head_min_sev", "expect_head_silent", "script", "pre_exit", "head_exit", "skip_when")
REV_RX = re.compile(r"[0-9a-f]{7,40}(?:[~^][0-9]*)*")


def shallow_clone():
    return git(ROOT, "rev-parse", "--is-shallow-repository")[1].strip() == b"true"


def rev_problems(e, shallow):
    """The problems of the revisions an entry names (`fix`, `pre`): a text that is not a hash (a forgotten `FIX_COMMIT`), or, in a clone with
    its whole history, a hash that is not a commit. In a shallow clone a hash that is absent stays a SKIP at run time (it may be older than the clone)."""
    bad = []
    for k in ("fix", "pre"):
        v = e.get(k)
        if v is None or (k == "fix" and v == PENDING):
            continue
        if not isinstance(v, str) or not REV_RX.fullmatch(v):
            bad.append(f"{e.get('id', '?')}: `{k}` is {v!r}, not a commit hash of this repository (a placeholder left in a draft entry? "
                       "write the hash of the fix commit)")
        elif not shallow and not rev_ok(ROOT, v):
            bad.append(f"{e.get('id', '?')}: `{k}` {v!r} is not a commit of this repository")
    return bad


def validate(entries, auditall):
    """The problems of the witness file itself (no audit is run): [text]."""
    bad = []
    shallow = shallow_clone()
    for e in entries:
        i = e.get("id", "?")
        kind = e.get("kind", "audit")
        pin = kind == "pin"
        need = ("id", "tool", "class", "request", "keys", "note") + (() if pin else ("fix",))
        bad += [f"{i}: field `{k}` missing" for k in need if k not in e]
        for k in sorted(set(e) - FIELDS):
            bad.append(f"{i}: unknown field `{k}`" + (" (the commit of the fix is `fix`; the pre-fix state is `pre`, default `fix`~1)" if k == "rev" else ""))
        if kind not in ("audit", "script", "pin"):
            bad.append(f"{i}: kind {e.get('kind')!r}")
        if pin:
            bad += [f"{i}: a pin has no `{k}` (it runs on the live tree, there is no pre-fix state)" for k in PIN_NO if k in e]
            if e.get("tool") not in auditall.TOOLS:
                bad.append(f"{i}: `{e.get('tool')}` is not an auditall tool")
        else:
            bad += rev_problems(e, shallow)
        if kind == "script":
            if not e.get("script"):
                bad.append(f"{i}: a script entry needs `script`")
            elif not (HERE / e["script"]).exists():
                bad.append(f"{i}: tools/portable/{e['script']} does not exist")
            if e.get("mode", "overlay") != "overlay":
                bad.append(f"{i}: a script entry is an overlay (the script runs on restored files)")
        elif not pin and e.get("tool") not in auditall.TOOLS:
            bad.append(f"{i}: `{e.get('tool')}` is not an auditall tool")
        if not e.get("keys"):
            bad.append(f"{i}: no keys (a witness with nothing to find always passes)")
        for rx in e.get("keys", []) + e.get("head_keys", []):
            try:
                re.compile(rx)
            except re.error as ex:
                bad.append(f"{i}: bad regex {rx!r}: {ex}")
            if kind != "script" and not rx.startswith("^" + e.get("tool", "") + "\\|"):
                bad.append(f"{i}: key {rx!r} does not start with ^{e.get('tool')}\\| (an auditall key is tool|class|file|function|message)")
        for k in ("min_sev", "head_min_sev"):
            if k in e and e[k] not in SEV:
                bad.append(f"{i}: {k} {e[k]!r} is not info, low, med or high")
        if pin:
            continue
        if e.get("mode", "overlay") not in ("overlay", "rev"):
            bad.append(f"{i}: mode {e.get('mode')!r}")
        if e.get("mode") == "rev" and "--rev" not in e.get("args", []):
            bad.append(f"{i}: mode rev without `--rev {{pre}}` in args")
        if e.get("mode", "overlay") == "overlay" and "--rev" in e.get("args", []):
            bad.append(f"{i}: mode overlay with --rev in args")
        if e.get("mode", "overlay") == "overlay" and not e.get("files"):
            bad.append(f"{i}: mode overlay without files")
    return bad


def print_rows(rows, rx):
    for r in sorted(rows, key=lambda r: (-SEV[r["sev"]], r["key"])):
        if not rx or re.search(rx, r["key"]):
            print(f"{r['sev']:<5} {r['key']}")
    print(f"{len(rows)} rows", flush=True)


def probe(e, tree, jobs, auditall, rx):
    """Run one entry (a draft included) and print what it finds. `tree` is None for a pin (it runs on the live tree)."""
    if e.get("kind") == "pin":
        err, rows = audit_rows(ROOT, e, list(e.get("args", [])), jobs, e.get("timeout", 3600), auditall)
        if err:
            print("ERROR " + err)
            return 1
        print_rows(rows, rx)
        return 0
    pre = pre_rev(e)
    eargs = [x.replace("{pre}", pre) for x in e.get("args", [])]
    try:
        if e.get("mode", "overlay") == "overlay":
            for f in e.get("files", []):
                if not tree.put(pre, f):
                    print(f"witness: {f} is absent at {pre}", file=sys.stderr)
                    return 2
        if e.get("kind") == "script":
            err, rc, text = script_run(tree.path, e, eargs, e.get("timeout", 600))
            tree.restore_all()
            print(text.rstrip() + f"\n(exit {rc})" if not err else "ERROR " + err)
            return 1 if err else 0
        err, rows = audit_rows(tree.path, e, eargs, jobs, e.get("timeout", 3600), auditall)
    finally:
        tree.restore_all()
    if err:
        print("ERROR " + err)
        return 1
    print_rows(rows, rx)
    return 0


def run_sequential(entries, tree, jobs, with_head, auditall, emit):
    memo = {}
    for e in entries:
        emit(judge(e, tree, jobs, with_head, auditall, memo))


def run_overlapped(entries, tree, jobs, with_head, auditall, emit):
    """--parallel 2: one thread does the pre-fix halves in the throwaway tree, one the live-tree halves (HEAD runs, pins); every half is the
    function the sequential path calls, and the verdict of an entry is made when both are in, in the order of the file."""
    from concurrent.futures import ThreadPoolExecutor
    memo = {}
    pre_ex, head_ex = ThreadPoolExecutor(1, thread_name_prefix="pre"), ThreadPoolExecutor(1, thread_name_prefix="head")
    plan = []
    for e in entries:
        kind = e.get("kind", "audit")
        if kind == "script":        # quick; its HEAD half runs in the same thread, as in the sequential path
            plan.append((e, pre_ex.submit(judge_script, e, tree, with_head), None))
        elif kind == "pin":
            plan.append((e, head_ex.submit(judge_pin, e, jobs, auditall), None))
        else:
            hf = head_ex.submit(head_outcome, e, jobs, auditall, memo) if with_head and e.get("expect_head_silent") else None
            plan.append((e, pre_ex.submit(judge_pre, e, tree, jobs, auditall), hf))
    try:
        for e, pf, hf in plan:
            if e.get("kind", "audit") != "audit":
                emit(pf.result())
                continue
            res, wants_head = pf.result()
            if hf is not None and wants_head:
                apply_head(res, e, hf.result())
            emit(res)
    except KeyboardInterrupt:
        for _e, pf, hf in plan:
            pf.cancel()
            if hf is not None:
                hf.cancel()
        print("witness: interrupted (the throwaway tree is healed by the next run)", file=sys.stderr, flush=True)
        os._exit(130)
    finally:
        pre_ex.shutdown()
        head_ex.shutdown()


def resolve_pending(path, sha, only=None):
    """Rewrite `"fix": "PENDING"` to the first 8 digits of the commit `sha` in the witness file `path` (text edit of that value only, the rest byte for byte).
    Returns (ids rewritten, error text or None); the file is written only when every check passed."""
    rc, out = git(ROOT, "rev-parse", "-q", "--verify", sha + "^{commit}")
    if rc:
        return [], f"{sha!r} is not a commit of this repository"
    full = out.decode().strip()
    text = Path(path).read_text()
    old = json.loads(text)["entries"]
    want = {e["id"] for e in old if is_pending(e) and (only is None or e["id"] in only)}
    unknown = sorted(set(only or ()) - {e["id"] for e in old})
    if unknown:
        return [], "no entry " + ", ".join(unknown)
    ids = [(m.start(), m.group(1)) for m in re.finditer(r'"id":\s*"([^"]+)"', text)]
    pieces, last, done = [], 0, []
    for m in re.finditer(r'("fix":\s*)"PENDING"', text):
        owner = [i for pos, i in ids if pos < m.start()]
        if not owner or owner[-1] not in want:
            continue
        pieces += [text[last:m.start()], m.group(1) + '"' + full[:8] + '"']
        last = m.end()
        done.append(owner[-1])
    new = "".join(pieces) + text[last:]
    if sorted(done) != sorted(want):
        return [], f"could not find the fix line of every pending entry (wanted {sorted(want)}, found {sorted(done)}): edit the file by hand"
    after = json.loads(new)["entries"]
    expect = [dict(e, fix=full[:8]) if e["id"] in want else e for e in old]
    if after != expect:
        return [], "the rewrite would change more than the fix of the pending entries: nothing written"
    if done:
        tmp = Path(str(path) + ".resolve.tmp")
        tmp.write_text(new)
        os.replace(tmp, path)
    return done, None


def selftest():
    """The PENDING rules on synthetic witness files: 0 when every check holds."""
    import tempfile
    sys.path.insert(0, str(HERE))
    import auditall
    bad, scratch = [], Path(tempfile.mkdtemp(prefix="witness_selftest."))
    head = git(ROOT, "rev-parse", "HEAD")[1].decode().strip()

    def check(label, ok, why=""):
        print(f"{'ok  ' if ok else 'FAIL'} {label}{'' if ok else '  (' + str(why) + ')'}")
        if not ok:
            bad.append(label)

    def entry(i, **kw):
        e = {"id": i, "tool": "pal_differs", "kind": "script", "script": "pal_differs.py", "class": "gap: selftest", "request": "r15", "fix": head[:8],
             "files": ["tools/portable/pal_differs.py"], "args": ["--selftest"], "keys": ["x"], "note": "n"}
        e.update(kw)
        return e
    pend = entry("p1", fix=PENDING, pre=head[:8])
    check("validate accepts fix PENDING with an explicit pre", validate([pend], auditall) == [], validate([pend], auditall))
    nopre = entry("p2", fix=PENDING)
    check("validate accepts fix PENDING without pre (pre-fix state: HEAD)", validate([nopre], auditall) == [] and pre_rev(nopre) == "HEAD", pre_rev(nopre))
    check("pre_rev of a PENDING entry with a pre is that pre", pre_rev(pend) == head[:8], pre_rev(pend))
    check("pre_rev of a resolved entry is fix~1", pre_rev(entry("r")) == head[:8] + "~1", pre_rev(entry("r")))
    for label, e in (("a placeholder FIX_COMMIT", entry("a", fix="FIX_COMMIT")), ("PENDING in lower case", entry("b", fix="pending")),
                     ("PENDING as the pre", entry("c", pre=PENDING)), ("a PENDING with a suffix", entry("d", fix="PENDING~1"))):
        check(f"validate still refuses {label}", any("not a commit hash" in t for t in validate([e], auditall)), validate([e], auditall))
    wf = scratch / "w.json"
    entries = [entry("keep", fix=head[:8]), pend, nopre]
    text = json.dumps({"entries": entries, "no_witness": {}}, indent=1)
    wf.write_text(text)
    r = subprocess.run([sys.executable, str(HERE / "witness.py"), "--witness", str(wf), "--list"], capture_output=True, text=True)
    check("--list of a file with PENDING entries exits 0 and shows them", r.returncode == 0 and r.stdout.count("fix PENDING") == 2, r.stdout[-300:] + r.stderr[-300:])
    done, err = resolve_pending(wf, "no_such_rev_zz")
    check("--resolve-pending of a non-commit changes nothing", not done and err and wf.read_text() == text, err)
    done, err = resolve_pending(wf, head, only={"p1"})
    after = json.loads(wf.read_text())["entries"]
    check("--resolve-pending SHA --only p1 rewrites p1 only", done == ["p1"] and after[1]["fix"] == head[:8] and after[2]["fix"] == PENDING, (done, err))
    check("... and nothing else of the file moved (one value of 9 characters replaced by 8)",
          wf.read_text() == text.replace('"fix": "PENDING"', '"fix": "' + head[:8] + '"', 1), "text differs")
    done, err = resolve_pending(wf, head)
    check("--resolve-pending SHA resolves the rest, then there is nothing left",
          done == ["p2"] and resolve_pending(wf, head) == ([], None) and PENDING not in wf.read_text(), (done, err))
    done, err = resolve_pending(wf, head, only={"nope"})
    check("--resolve-pending --only with an unknown id is an error", err is not None and "nope" in err, err)
    selftest_since(check, scratch)
    print(f"witness selftest: {'FAIL' if bad else 'PASS'} (scratch {scratch}, delete it with your own tools)")
    return 1 if bad else 0


def behaviour_changes(changed, unchanged):
    """`changed` (repository paths) without the `.py` files of which `unchanged(path)` says that the parsed code is the same."""
    return {p for p in changed if not (p.endswith(".py") and unchanged(p))}


def changed_since(rev, auditall):
    """(paths that differ from `rev`: tracked diff plus untracked, comment-only .py edits dropped, None) or (None, why)."""
    if not rev_ok(ROOT, rev):
        return None, f"{rev!r} is not a commit of this repository"
    rc, diff = git(ROOT, "diff", "--name-only", "--no-renames", rev, "--")
    rc2, new = git(ROOT, "ls-files", "-o", "--exclude-standard")
    if rc or rc2:
        return None, f"git cannot list the changes since {rev}"
    changed = set(diff.decode().splitlines()) | set(new.decode().splitlines())
    return behaviour_changes(changed, lambda p: auditall.same_behaviour(rev, p)), None


def entries_at(rev):
    """{id: entry} of witness.json at `rev` ({} when the file did not exist)."""
    data = show(ROOT, rev, "tools/portable/witness.json")
    return {e["id"]: e for e in json.loads(data)["entries"]} if data else {}


def script_inputs(script, auditall):
    path = HERE / script
    if path.suffix != ".py" or not path.exists():
        return {"tools/portable/" + script}
    named = {n for n in re.findall(r"\w+\.json", path.read_text(errors="replace")) if (HERE / n).exists() and n != "witness.json"}  # entries: compared one by one
    return {"tools/portable/" + p.name for p in auditall._digest.closure(path)} | {"tools/portable/" + n for n in named}


def since_select(entries, changed, old, auditall):
    """([(entry, why)], [note]): the entries to run for the change set `changed`; `old` is {id: entry} of the revision."""
    picked, notes = [], []
    every = "tools/portable/auditall.py" in changed
    inputs = {t: auditall.tool_inputs(t) for t in auditall.TOOLS}
    for e in entries:
        tool, why = e["tool"], None
        if e != old.get(e["id"]):
            why = "the entry is new or edited"
        elif e.get("kind") == "script":
            hit = sorted(script_inputs(e["script"], auditall) & changed)
            why = hit[0] if hit else None
        elif every:
            why = "tools/portable/auditall.py"
        elif tool not in inputs:
            why = "the audit is no longer in auditall.TOOLS"
        else:
            hit = sorted(inputs[tool] & changed)
            why = hit[0] if hit else None
        if why:
            picked.append((e, why))
    have = {e["tool"] for e in entries if e.get("kind") != "script"}
    for t, i in sorted(inputs.items()):
        if t not in have and i & changed:
            notes.append(f"{t}: its sources changed and it has no witness entry (`no_witness`): nothing re-checks its recall")
    return picked, notes


def exit_status(cnt, check, since, allow_skip):
    """1 with --check on a FAIL or an ERROR; with --since a SKIP too (a selected entry that did not run verified nothing)."""
    return 1 if check and (cnt["FAIL"] or cnt["ERROR"] or (since and cnt["SKIP"] and not allow_skip)) else 0


def selftest_since(check, scratch):
    """The --since selection (r930) on synthetic change sets, and the CLI refusals."""
    import auditall
    need = [n for n in ("since_select", "behaviour_changes", "exit_status") if n not in globals()]
    if need:
        check("--since: the selection functions exist", False, "missing: " + ", ".join(need))
    else:
        def audit(i, tool, **kw):
            return dict({"id": i, "tool": tool, "keys": ["x"], "fix": "0" * 8}, **kw)
        entries = [audit("u1", "poolcap"), audit("n1", "nullres"), {"id": "p1", "tool": "poolcap", "kind": "pin", "keys": ["x"]},
                   {"id": "s1", "tool": "pal_differs", "kind": "script", "script": "pal_differs.py", "keys": ["x"]}]
        old = {e["id"]: e for e in entries}

        def ids(changed, old=old):
            return sorted(e["id"] for e, _why in since_select(entries, set(changed), old, auditall)[0])
        t = "tools/portable/"
        check("--since: a src/ and docs/ change selects no entry", ids(["src/rel/a.c", "docs/x.md"]) == [], ids(["src/rel/a.c"]))
        check("--since: an audit's own script selects its entries and its pins only", ids([t + "poolcap_audit.py"]) == ["p1", "u1"], ids([t + "poolcap_audit.py"]))
        check("--since: an audit another one imports selects both", ids([t + "uidx_audit.py"]) == ["n1"], ids([t + "uidx_audit.py"]))
        check("--since: an audit's triage file (DEPS) selects its entries", ids([t + "poolcap_triage.json"]) == ["p1", "u1"], ids([t + "poolcap_triage.json"]))
        check("--since: a file every audit reads selects every audit and pin entry", ids([t + "_clang.py"]) == ["n1", "p1", "u1"], ids([t + "_clang.py"]))
        check("--since: auditall.py (adapters, KEY_RULES) selects every audit and pin entry", ids([t + "auditall.py"]) == ["n1", "p1", "u1"], ids([t + "auditall.py"]))
        check("--since: a script entry follows its script", ids([t + "pal_differs.py"]) == ["s1"], ids([t + "pal_differs.py"]))
        check("--since: an entry that REV lacks is selected", ids([], {k: v for k, v in old.items() if k != "n1"}) == ["n1"], ids([], {}))
        check("--since: an entry edited since REV is selected", ids([], dict(old, u1=dict(old["u1"], keys=["y"]))) == ["u1"], "")
        notes = since_select(entries, {t + "castpast_audit.py", t + "twin_audit.py"}, old, auditall)[1]
        check("--since: a changed audit that has no entry is named", any("twin" in n for n in notes), notes)
        kept = behaviour_changes({t + "a.py", t + "b.py", t + "c_triage.json", "src/x.c"}, lambda p: p.endswith("a.py"))
        check("--since: a comment-only .py edit is dropped, nothing else", kept == {t + "b.py", t + "c_triage.json", "src/x.c"}, kept)
        check("--since --check: a SKIPped entry verified nothing and fails", exit_status({"FAIL": 0, "ERROR": 0, "SKIP": 1}, True, True, False) == 1, "")
        check("... unless --allow-skip", exit_status({"FAIL": 0, "ERROR": 0, "SKIP": 1}, True, True, True) == 0, "")
        check("without --since a SKIP stays non-fatal", exit_status({"FAIL": 0, "ERROR": 0, "SKIP": 1}, True, False, False) == 0, "")
        check("--check: a FAIL or an ERROR is fatal", exit_status({"FAIL": 1, "ERROR": 0, "SKIP": 0}, True, True, True) == 1
              and exit_status({"FAIL": 0, "ERROR": 1, "SKIP": 0}, True, False, False) == 1, "")

    def cli(*args):
        r = subprocess.run([sys.executable, str(HERE / "witness.py"), *args], capture_output=True, text=True)
        return r.returncode, r.stdout + r.stderr
    rc, out = cli("--since", "no_such_rev_zz", "--list")
    check("--since with an unknown revision is exit 2, never `nothing changed`", rc == 2 and "no_such_rev_zz" in out and "unrecognized" not in out, (rc, out[-200:]))
    rc, out = cli("--since", "HEAD", "--only", "uidx", "--list")
    check("--since with --only is refused", rc == 2 and "--only" in out and "unrecognized" not in out, (rc, out[-200:]))
    rc, out = cli("--since", "HEAD", "--list")
    check("--since REV --list says how many entries are selected", rc == 0 and "selected" in out, (rc, out[-200:]))


def main():
    if len(sys.argv) >= 4 and sys.argv[1] == "--adapt":
        return adapt_main(sys.argv[2], sys.argv[3])
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--list", action="store_true", help="print the entries and exit")
    ap.add_argument("--only", help="comma list of audit names or entry ids")
    ap.add_argument("--check", action="store_true", help="exit 1 on any FAIL or ERROR")
    ap.add_argument("--coverage", action="store_true", help="only check that every audit of auditall.TOOLS has an entry or a no_witness reason")
    ap.add_argument("--head", action="store_true", help="also run the audit on the live tree (expect_head_silent entries)")
    ap.add_argument("--fast", action="store_true", help="skip the entries marked slow")
    ap.add_argument("--since", metavar="REV", help="only the entries whose audit sources differ from REV (the closing run of a round)")
    ap.add_argument("--allow-skip", action="store_true", help="with --since --check: a SKIPped entry is not a failure")
    ap.add_argument("--tree", help="the throwaway tree (default: <tmp>/fzgx_witness/<hash>-<HEAD>, one tree per HEAD)")
    ap.add_argument("--no-seed-cache", action="store_true", help="do not copy the live tree's scan cache into a new throwaway tree")
    ap.add_argument("--jobs", type=int, default=6, help="workers of each audit run")
    ap.add_argument("--parallel", type=int, choices=(1, 2), default=1,
                    help="2: the pre-fix runs (throwaway tree) and the live-tree runs (HEAD half, pins) go side by side, two audits at once at the peak; "
                         "same verdicts, shorter wall time (default 1)")
    ap.add_argument("--json", help="write the verdicts here")
    ap.add_argument("--probe", help="run the entry ID and print every row key with its severity (to write the `keys` of a new entry)")
    ap.add_argument("--rows", help="with --probe: only the keys that match this regex")
    ap.add_argument("--witness", default=str(WITNESS), help="the witness file")
    ap.add_argument("--resolve-pending", metavar="SHA", help="rewrite `fix: PENDING` to this commit (all pending entries, or those of --only) and exit")
    ap.add_argument("--selftest", action="store_true", help="check the PENDING rules and the rewrite on synthetic witness files")
    ap.add_argument("-v", "--verbose", action="store_true", help="print the witness rows")
    a = ap.parse_args()
    if a.selftest:
        return selftest()
    if a.resolve_pending:
        done, err = resolve_pending(a.witness, a.resolve_pending, set(a.only.split(",")) if a.only else None)
        if err:
            print(f"witness: {err}", file=sys.stderr)
            return 2
        print(f"witness: fix PENDING -> {a.resolve_pending[:8]} for {len(done)} entr{'y' if len(done) == 1 else 'ies'}" + (": " + ", ".join(done) if done else " (none pending)"))
        return 0
    wfile = json.loads(Path(a.witness).read_text())
    entries, no_witness = wfile["entries"], wfile.get("no_witness", {})
    sys.path.insert(0, str(HERE))
    os.chdir(ROOT)
    import auditall
    problems = [] if a.probe else validate(entries, auditall)     # a draft entry has no keys yet
    if problems:
        print("witness: the witness file is wrong:\n  " + "\n  ".join(problems), file=sys.stderr)
        return 2
    cover = coverage(entries, no_witness, auditall)
    if cover and not a.probe:
        print("witness: coverage of auditall.TOOLS:\n  " + "\n  ".join(cover), file=sys.stderr)
        if a.check or a.coverage:
            return 2
    if a.coverage:
        wit = {e["tool"] for e in entries if e.get("kind") not in ("script", "pin")}
        pin = {e["tool"] for e in entries if e.get("kind") == "pin"} - wit
        print(f"witness: {len(wit)} audits with a witness, {len(pin)} with a pin only ({', '.join(sorted(pin)) or 'none'}), "
              f"{len(no_witness) - len(pin & set(no_witness))} without (a reason each, `no_witness`), {len(auditall.TOOLS)} wired")
        allc, have, pinned = class_coverage(entries)
        if allc:
            none = sorted(allc - have - pinned)
            print(f"witness: {len(have)} of {len(allc)} bug classes with a witness, {len(pinned)} with a pin only ({', '.join(map(str, sorted(pinned))) or 'none'}), "
                  f"{len(none)} without: " + (", ".join(map(str, none)) or "none"))
        return 0
    ids = [e["id"] for e in entries]
    if len(ids) != len(set(ids)):
        print("witness: duplicate entry ids", file=sys.stderr)
        return 2
    if a.since:
        clash = [n for n, v in (("--only", a.only), ("--probe", a.probe), ("--fast", a.fast)) if v]
        if clash:
            print(f"witness: --since selects the entries itself: not with {', '.join(clash)}", file=sys.stderr)
            return 2
        changed, why = changed_since(a.since, auditall)
        if changed is None:
            print(f"witness: --since: {why}", file=sys.stderr)
            return 2
        total = len(entries)
        picked, notes = since_select(entries, changed, entries_at(a.since), auditall)
        entries = [e for e, _why in picked]
        print(f"witness: --since {a.since}: {len(entries)} of {total} entries selected ({len(changed)} changed file(s))", flush=True)
        reasons = {}
        for e, why in picked:
            reasons.setdefault(why, []).append(e["id"])
        for why, who in sorted(reasons.items()):
            print(f"  {why}: {len(who)} ({', '.join(who[:6])}{' ...' if len(who) > 6 else ''})")
        for n in notes:
            print(f"  note: {n}")
        if not entries and not a.list:
            return 0
    if a.probe:
        entries = [e for e in entries if e["id"] in a.probe.split(",")]
        if not entries:
            print(f"witness: no entry {a.probe}", file=sys.stderr)
            return 2
        for e in entries:       # a draft is probed with an explicit `pre` while its `fix` is still a placeholder
            if e.get("kind") != "pin" and not rev_ok(ROOT, pre_rev(e)):
                print(f"witness: {e['id']}: the pre-fix revision {pre_rev(e)} is not a commit of this repository (a `fix` placeholder? probe a draft "
                      "with an explicit `pre`, the revision of the pre-fix state)", file=sys.stderr)
                return 2
    elif a.only:
        want = set(a.only.split(","))
        entries = [e for e in entries if e["tool"] in want or e["id"] in want]
        if not entries:
            print(f"witness: no entry for {a.only}", file=sys.stderr)
            return 2
    if a.list:
        for e in entries:
            how = "pin" if e.get("kind") == "pin" else e.get("mode", "overlay")
            print(f"{e['id']:<28} {e['tool']:<11} class {str(e['class']):<7} {e['request']:<8} {'fix ' + e['fix'][:8] if 'fix' in e else 'pin     '} {how:<7}"
                  f"{' slow' if e.get('slow') else '     '} {','.join(e.get('files', [])) or ' '.join(e.get('args', []))}")
        kinds = [e.get("kind", "audit") for e in entries]
        print(f"{len(entries)} entries ({kinds.count('audit')} witness, {kinds.count('script')} script, {kinds.count('pin')} pin), "
              f"{len({e['tool'] for e in entries if e.get('kind') not in ('script', 'pin')})} audits with a witness")
        return 0
    if a.fast:
        entries = [e for e in entries if not e.get("slow")]
    tree = None
    if any(e.get("kind") != "pin" for e in entries):      # a pin runs on the live tree and needs no throwaway tree
        tree = Tree(a.tree or default_tree(), ROOT, not a.no_seed_cache)
        tree.prepare()
    t0 = time.time()
    if a.probe:
        rc = 0
        for e in entries:
            print(f"== {e['id']}", flush=True)
            rc = max(rc, probe(e, tree, a.jobs, auditall, a.rows))
        return rc
    results = []
    pending = {e["id"]: pre_rev(e) for e in entries if is_pending(e)}
    if pending:
        print(f"witness: note: {len(pending)} entr{'y' if len(pending) == 1 else 'ies'} with fix PENDING ({', '.join(pending)}): judged against the pre-fix state "
              "`pre` / HEAD and the working tree; after the commit run `witness.py --resolve-pending SHA`", flush=True)

    def emit(r):
        results.append(r)
        head = f"  HEAD {r['head']}" if r["head"] else ""
        split = f" (pre {r['pre_secs']:.0f}s, head {r['head_secs']:.0f}s)" if "head_secs" in r else ""
        print(f"{r['status']:<5} {r['id']:<28} {r['secs']:>6.1f}s  {r['why'][:300]}{head}{split}", flush=True)
        if r["id"] in pending:
            print(f"        note: fix is PENDING (pre-fix state {pending[r['id']]})", flush=True)
        if a.verbose:
            for rx, ks in r.get("matched", {}).items():
                for k in ks[:3]:
                    print(f"        {k[:200]}")

    (run_overlapped if a.parallel > 1 else run_sequential)(entries, tree, a.jobs, a.head, auditall, emit)
    cnt = {s: sum(1 for r in results if r["status"] == s) for s in ("PASS", "FAIL", "ERROR", "SKIP")}
    print(f"witness: {cnt['PASS']} PASS, {cnt['FAIL']} FAIL, {cnt['ERROR']} ERROR, {cnt['SKIP']} SKIP of {len(results)} entries in "
          f"{time.time() - t0:.0f}s (tree {tree.path if tree else 'none: pins only'})" + (f"; {len(pending)} with fix PENDING" if pending else ""))
    if a.json:
        Path(a.json).write_text(json.dumps(results, indent=1))
    return exit_status(cnt, a.check, a.since, a.allow_skip)


if __name__ == "__main__":
    sys.exit(main())
