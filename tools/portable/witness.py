#!/usr/bin/env python3
"""Witness check: every audit that has a recorded pre-fix witness still finds it (r780).

An audit of tools/portable/ is written after the port found a bug and is validated on the PRE-FIX text of the file that carried it
(`uidx` on car.c before b0bbc69a, `aliasarm` on ghost.c before 5e648b9c, ...). Nothing re-ran those validations: a refactor of an audit, of
`_clang.py`, of the key rules or of the way an audit reads the tree could drop its recall and every `auditall.py --check` stayed green (an
audit that finds nothing is green). This script re-runs them.

  python3 tools/portable/witness.py --list                      the entries (id, audit, class, request, fix commit, files)
  python3 tools/portable/witness.py [--only TOOL|ID[,..]] [--check] [--head] [--tree DIR] [--jobs N] [--json OUT] [-v] [--fast]
  python3 tools/portable/witness.py --coverage                  every audit of auditall.TOOLS has an entry or a `no_witness` reason (exit 2 if not)
  python3 tools/portable/witness.py --probe ID[,ID] [--rows REGEX]  a new witness: print the keys of the rows of the entry ID as they are
                                                               (copy the lines you want into `keys`; `--rows` keeps the matching ones)

For each entry of tools/portable/witness.json (fields below):
  1. the PRE-FIX state is built in a THROWAWAY tree (`tools/portable/mkworkcopy.sh DIR --link-base --no-regional`, ~30 s and 700 MB, made once
     and reused; `--tree DIR`, default `<tmp>/fzgx_witness/<hash of the repository path>`). The original checkout is never written: the files of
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

witness.json: {"entries": [ENTRY, ...], "no_witness": {AUDIT: reason}}. Every audit of auditall.TOOLS has an entry or a reason (`--coverage`,
and `--check` refuses a file that misses one: a new audit brings its witness or its reason in the same patch). ENTRY =
  id              unique name `<tool>-<M-xxx or tag>`
  tool            the auditall TOOLS name (auditall.py --wiring lists them); a script entry names its tool freely
  kind            "audit" (default) or "script" (see above)
  script          script entries: the file of tools/portable/ that is run (python3, or bash for .sh)
  pre_exit        script entries: the exit statuses the pre-fix run must have (default: any)
  head_exit       script entries: the exit status (or a list of them, or null: not checked) the live tree's run must have (default 0)
  skip_when       script entries: regexes that, found in the pre-fix run's text, make the entry SKIP (the tool skipped its own check: no port checkout)
  class           bug class number(s) of docs/PORTABLE_BUG_CLASSES.md
  request         M-xxx (or r-number) of the request the witness comes from
  fix             the commit that fixed it: the pre-fix state is `<pre>` = `<fix>~1` unless `pre` is given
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
  timeout         seconds (default 3600: a cold whole-tree libclang audit takes 10 to 25 minutes on a loaded machine)
  note            why the entry looks the way it does (the commit, the rows seen on the day it was recorded)
Exit status: 0 all PASS/SKIP, 1 a FAIL or ERROR with --check, 2 usage or the throwaway tree cannot be used.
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
                             "delete the tree (with your own tools) or pass another --tree")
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


def pre_rev(e):
    return e.get("pre") or e["fix"] + "~1"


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


def judge(e, tree, jobs, with_head, auditall):
    if e.get("kind") == "script":
        return judge_script(e, tree, with_head)
    res = {"id": e["id"], "tool": e["tool"], "status": "", "why": "", "secs": 0.0, "head": ""}
    t0 = time.time()
    pre = pre_rev(e)
    timeout = e.get("timeout", 3600)
    try:
        if not rev_ok(ROOT, pre):
            res.update(status="SKIP", why=f"revision {pre} is not in this clone (shallow history?)")
            return res
        if e["tool"] not in auditall.TOOLS:
            res.update(status="FAIL", why=f"the audit {e['tool']} is no longer in auditall.TOOLS (witness stale or audit dropped)")
            return res
        mode = e.get("mode", "overlay")
        eargs = [a.replace("{pre}", pre) for a in e.get("args", [])]
        if mode == "overlay":
            gone = [f for f in e.get("files", []) if show(ROOT, pre, f) is None]
            if gone:
                res.update(status="SKIP", why=f"absent at {pre}: {', '.join(gone)}")
                return res
            for f in e.get("files", []):
                tree.put(pre, f)
        err, rows = audit_rows(tree.path, e, eargs, jobs, timeout, auditall)
        tree.restore_all()
        if err:
            res.update(status="ERROR", why=err)
            return res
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
        if with_head and e.get("expect_head_silent"):
            hargs = [a.replace("{pre}", pre) for a in e["head_args"]] if "head_args" in e else [
                    a for a in strip_rev(eargs) if a != "--no-triage"]
            missing = [a for a in hargs if a.startswith(("src/", "include/")) and a.endswith((".c", ".h")) and not (ROOT / a).exists()]
            if missing:
                res["head"] = "SKIP (absent at HEAD: " + ", ".join(missing) + ")"
            else:
                err, hrows = audit_rows(ROOT, e, hargs, jobs, timeout, auditall)
                if err:
                    res["head"] = "ERROR " + err
                    res["status"] = "ERROR" if res["status"] == "PASS" else res["status"]
                    res["why"] += "; HEAD run: " + err
                else:
                    hh = matching(hrows, e.get("head_keys", e["keys"]), e.get("head_min_sev", "med"))
                    loud = sorted({r["key"] for h in hh.values() for r in h})
                    if loud:
                        res["head"] = "LOUD " + " / ".join(k[:140] for k in loud[:3])
                        if res["status"] == "PASS":
                            res.update(status="FAIL", why="the witness key is still reported on HEAD (expect_head_silent): " + loud[0][:160])
                    else:
                        res["head"] = "silent"
    finally:
        tree.restore_all()
        res["secs"] = round(time.time() - t0, 1)
    return res


def coverage(entries, no_witness, auditall):
    """Audits of auditall.TOOLS that have neither an entry nor a reason in `no_witness`; reasons that are stale: [text]."""
    have = {e["tool"] for e in entries if e.get("kind") != "script"}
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
    """(all classes of the catalogue, classes with a witness entry) from the first column of the catalogue table of docs/PORTABLE_BUG_CLASSES.md."""
    allc = set()
    if doc.exists():
        allc = {int(m.group(1)) for m in re.finditer(r"^\| (\d+) \| ", doc.read_text(), re.M)}
    have = set()
    for e in entries:
        have |= class_numbers(e.get("class"))
    return allc, have & allc if allc else have


def validate(entries, auditall):
    """The problems of the witness file itself (no audit is run): [text]."""
    bad = []
    need = ("id", "tool", "class", "request", "fix", "keys", "note")
    for e in entries:
        i = e.get("id", "?")
        bad += [f"{i}: field `{k}` missing" for k in need if k not in e]
        script = e.get("kind", "audit") == "script"
        if e.get("kind", "audit") not in ("audit", "script"):
            bad.append(f"{i}: kind {e.get('kind')!r}")
        if script:
            if not e.get("script"):
                bad.append(f"{i}: a script entry needs `script`")
            elif not (HERE / e["script"]).exists():
                bad.append(f"{i}: tools/portable/{e['script']} does not exist")
            if e.get("mode", "overlay") != "overlay":
                bad.append(f"{i}: a script entry is an overlay (the script runs on restored files)")
        elif e.get("tool") not in auditall.TOOLS:
            bad.append(f"{i}: `{e.get('tool')}` is not an auditall tool")
        if not e.get("keys"):
            bad.append(f"{i}: no keys (a witness with nothing to find always passes)")
        for rx in e.get("keys", []) + e.get("head_keys", []):
            try:
                re.compile(rx)
            except re.error as ex:
                bad.append(f"{i}: bad regex {rx!r}: {ex}")
            if not script and not rx.startswith("^" + e.get("tool", "") + "\\|"):
                bad.append(f"{i}: key {rx!r} does not start with ^{e.get('tool')}\\| (an auditall key is tool|class|file|function|message)")
        for k in ("min_sev", "head_min_sev"):
            if k in e and e[k] not in SEV:
                bad.append(f"{i}: {k} {e[k]!r} is not info, low, med or high")
        if e.get("mode", "overlay") not in ("overlay", "rev"):
            bad.append(f"{i}: mode {e.get('mode')!r}")
        if e.get("mode") == "rev" and "--rev" not in e.get("args", []):
            bad.append(f"{i}: mode rev without `--rev {{pre}}` in args")
        if e.get("mode", "overlay") == "overlay" and "--rev" in e.get("args", []):
            bad.append(f"{i}: mode overlay with --rev in args")
        if e.get("mode", "overlay") == "overlay" and not e.get("files"):
            bad.append(f"{i}: mode overlay without files")
    return bad


def probe(e, tree, jobs, auditall, rx):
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
    for r in sorted(rows, key=lambda r: (-SEV[r["sev"]], r["key"])):
        if not rx or re.search(rx, r["key"]):
            print(f"{r['sev']:<5} {r['key']}")
    print(f"{len(rows)} rows", flush=True)
    return 0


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
    ap.add_argument("--tree", help="the throwaway tree (default: <tmp>/fzgx_witness/<hash>)")
    ap.add_argument("--no-seed-cache", action="store_true", help="do not copy the live tree's scan cache into a new throwaway tree")
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--json", help="write the verdicts here")
    ap.add_argument("--probe", help="run the entry ID and print every row key with its severity (to write the `keys` of a new entry)")
    ap.add_argument("--rows", help="with --probe: only the keys that match this regex")
    ap.add_argument("--witness", default=str(WITNESS), help="the witness file")
    ap.add_argument("-v", "--verbose", action="store_true", help="print the witness rows")
    a = ap.parse_args()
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
        print(f"witness: {len({e['tool'] for e in entries if e.get('kind') != 'script'})} audits with a witness, {len(no_witness)} with a reason, "
              f"{len(auditall.TOOLS)} wired")
        allc, have = class_coverage(entries)
        if allc:
            print(f"witness: {len(have)} of {len(allc)} bug classes with a witness; without: " + (", ".join(map(str, sorted(allc - have))) or "none"))
        return 0
    ids = [e["id"] for e in entries]
    if len(ids) != len(set(ids)):
        print("witness: duplicate entry ids", file=sys.stderr)
        return 2
    if a.probe:
        entries = [e for e in entries if e["id"] in a.probe.split(",")]
        if not entries:
            print(f"witness: no entry {a.probe}", file=sys.stderr)
            return 2
    elif a.only:
        want = set(a.only.split(","))
        entries = [e for e in entries if e["tool"] in want or e["id"] in want]
        if not entries:
            print(f"witness: no entry for {a.only}", file=sys.stderr)
            return 2
    if a.list:
        for e in entries:
            print(f"{e['id']:<28} {e['tool']:<11} class {str(e['class']):<7} {e['request']:<8} fix {e['fix'][:8]} {e.get('mode', 'overlay'):<7}"
                  f"{' slow' if e.get('slow') else '     '} {','.join(e.get('files', [])) or ' '.join(e.get('args', []))}")
        print(f"{len(entries)} entries, {len({e['tool'] for e in entries if e.get('kind') != 'script'})} audits")
        return 0
    if a.fast:
        entries = [e for e in entries if not e.get("slow")]
    tree = Tree(a.tree or Path(tempfile.gettempdir()) / "fzgx_witness" / hashlib.sha1(str(ROOT).encode()).hexdigest()[:8], ROOT,
                not a.no_seed_cache)
    tree.prepare()
    t0 = time.time()
    if a.probe:
        rc = 0
        for e in entries:
            print(f"== {e['id']}", flush=True)
            rc = max(rc, probe(e, tree, a.jobs, auditall, a.rows))
        return rc
    results = []
    for e in entries:
        r = judge(e, tree, a.jobs, a.head, auditall)
        results.append(r)
        head = f"  HEAD {r['head']}" if r["head"] else ""
        print(f"{r['status']:<5} {r['id']:<28} {r['secs']:>6.1f}s  {r['why'][:300]}{head}", flush=True)
        if a.verbose:
            for rx, ks in r.get("matched", {}).items():
                for k in ks[:3]:
                    print(f"        {k[:200]}")
    cnt = {s: sum(1 for r in results if r["status"] == s) for s in ("PASS", "FAIL", "ERROR", "SKIP")}
    print(f"witness: {cnt['PASS']} PASS, {cnt['FAIL']} FAIL, {cnt['ERROR']} ERROR, {cnt['SKIP']} SKIP of {len(results)} entries in "
          f"{time.time() - t0:.0f}s (tree {tree.path})")
    if a.json:
        Path(a.json).write_text(json.dumps(results, indent=1))
    return 1 if a.check and (cnt["FAIL"] or cnt["ERROR"]) else 0


if __name__ == "__main__":
    sys.exit(main())
