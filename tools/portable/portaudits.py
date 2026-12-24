"""The portability audits of `portcheck.py --audits all` / `--audits-new-only` (tools/portable/).

Not a command (`--write-known` and `--warm` aside, see below): portcheck imports `run(...)`. Run from the repository root (the audits and auditall.py read
the current directory as the tree).

Every audit that bit the port is run on the change and its rows are compared with what is already known:

  baseline audits (stride evalorder localinit libembed numconv byteorder extsize padptr rawoff blobstruct gccall
  protomatch rawgaps ptrwalk fmtargs initview textword threadsites idxunder regread heapbudget leakpair viewshift cbview cbsize cbslot poolcap gxstore fpfuse staleobj shortarr swapcover bitfield, and twin when a *_regional.c is in the change): the findings are turned into auditall.py's keys
  `tool|class|file|function|message` (its adapters, no line numbers) and compared with
  state/portable/audit_baseline.json. A key that is not in the baseline and has severity med or higher is NEW and
  fails; known keys pass. The baseline file is never written.
  audits judged by their own triage file (stream = tools/portable/stream_audit.py, ctxview = ctxview_audit.py): a row ranked
  `proved` that is not in the audit's own triage file (stream_triage.json, ctxview_triage.json; the audits apply
  them themselves) is NEW. A `likely` row is NEW unless its key is in tools/portable/portcheck_known.json, the
  snapshot of the likely rows accepted so far (`python3 tools/portable/portaudits.py --write-known`, whole tree,
  also reports the proved rows left untriaged); without that file `likely` rows are listed and do not fail.

The audits that parse the sources (auditall.REGIONAL: all of the above but textword, twin and gccall) run with `--regional`
(r350): the PAL/JP fragment units of the *_regional.c files are parsed too and their rows name the `*_regional.c`, like the
baseline's keys. In the per-file modes a `*_regional.c` of the change is replaced by its fragment units (a regional file is not
one compilable file); twin and gccall handle regional files by themselves.

Two granularities (`full` / `quick`, the columns of SPECS):
  --audits all        every audit above on the whole tree exactly as auditall.py runs it (same arguments, so the
                      per-file scan cache .fzgx/portable/scan_cache of tools/portable/_clang.py is warm: a file
                      that did not change is not parsed again), then the rows are filtered to the files of the
                      change (changed files, the .c files that include a changed header, the changed headers).
                      Cross-file evidence is complete (extsize definitions in data units, numconv notes, stream
                      sources, ctxview links).
  --audits-new-only   only the audits that can be pointed at files, run on the change alone (stride, evalorder,
                      localinit, libembed, numconv, byteorder, gccall, idxunder) and stream/ctxview on the change plus the
                      .c files of its module directory (their evidence is per module). The whole-tree audits
                      (extsize, padptr, rawoff, blobstruct, twin, protomatch, rawgaps, ptrwalk, fmtargs, initview, textword, threadsites, regread, heapbudget, leakpair, viewshift, cbview, cbsize, cbslot, poolcap, shortarr, swapcover) are skipped.
                      Quicker, less evidence: numconv and byteorder see no other file, a baseline key that carries a
                      cross-file note can read as new.
An audit that passes the budget (--audit-timeout, default 240 s) is killed with its process group: WARN, not FAIL.
An audit that crashes (exit status, traceback, unreadable JSON) is FAIL: never silent.
"""
import json
import os
import re
import signal
import subprocess
import sys
import tempfile
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import auditall as A  # noqa: E402  (ROOT = the current directory)

ROOT = A.ROOT
SEV = A.SEV
DEFAULT_TIMEOUT = 240
KNOWN = HERE / "portcheck_known.json"     # `likely` rows of stream/ctxview read by a person (see --write-known)


class Spec:
    def __init__(self, name, script, extra, adapter, full, quick, baseline=True, rowfile=None):
        # full/quick: "files" (the change as positional .c files), "tree" (no file: the audit's own whole-tree run,
        # rows filtered), "module" (the change plus the .c files of its directories), None (not run)
        self.name, self.script, self.extra, self.adapter = name, script, extra, adapter
        self.full, self.quick, self.baseline, self.rowfile = full, quick, baseline, rowfile


def _spec(name, full, quick, **kw):
    script, extra, adapter, _ = A.TOOLS[name]
    return Spec(name, script, extra, adapter, full, quick, **kw)


def _extsize_files(r):
    return [r.get("file", ""), r.get("deffile", "")] + list(r.get("tus") or [])


def _initview_files(r):
    return [r.get("file", ""), r.get("read_file", "")]       # the table's file and the reader's


def _protomatch_files(r):
    return [r.get("file", ""), r.get("defined_in", "")]      # the declaration's file and the definition's


def _cbview_files(r):
    return [r.get("file", ""), r.get("record_file", "")]     # the view's file and the record's (the callee and its caller differ)


def _poolcap_files(r):
    # the capacity site (_prolog.c), the allocator and the init functions (ord_tbl.c) and the caller: a fix lands in any of them
    return [r.get("file", ""), r.get("alloc_file", "")] + list(r.get("init_files") or [])


SPECS = [
    # slowest first: the pool stays full
    # stream and ctxview: auditall.py runs them too (same adapters, same keys), but here a `proved` row of their own
    # triage file and the `likely` snapshot portcheck_known.json decide, not audit_baseline.json
    _spec("ctxview", "module", "module", baseline=False),
    _spec("stream", "tree", "module", baseline=False),
    _spec("initview", "tree", None, rowfile=_initview_files),
    _spec("byteorder", "tree", "files"),
    _spec("libembed", "tree", "files"),
    _spec("localinit", "files", "files"),
    _spec("rawoff", "tree", None),
    _spec("blobstruct", "tree", None),
    _spec("padptr", "tree", None),
    _spec("numconv", "tree", "files"),
    _spec("extsize", "tree", None, rowfile=_extsize_files),
    _spec("twin", "tree", None),
    _spec("protomatch", "tree", None, rowfile=_protomatch_files),
    _spec("rawgaps", "tree", None),
    _spec("ptrwalk", "tree", None),
    _spec("fmtargs", "tree", None),
    _spec("threadsites", "tree", None),
    _spec("regread", "tree", None),
    _spec("heapbudget", "tree", None),
    _spec("leakpair", "tree", None),
    _spec("fpfuse", "files", "files"),
    _spec("staleobj", "tree", None),
    _spec("viewshift", "tree", None),
    _spec("cbview", "tree", None, rowfile=_cbview_files),
    _spec("cbsize", "tree", None, rowfile=_cbview_files),
    _spec("cbslot", "tree", None),
    _spec("poolcap", "tree", None, rowfile=_poolcap_files),
    _spec("gxstore", "tree", None),
    _spec("shortarr", "tree", None),
    _spec("swapcover", "tree", None),
    _spec("bitfield", "files", "files"),
    _spec("unionview", "tree", None),
    _spec("idxunder", "files", "files"),
    _spec("textword", "tree", None),
    _spec("stride", "files", "files"),
    _spec("evalorder", "files", "files"),
    _spec("gccall", "files", "files"),
]
BY_NAME = {s.name: s for s in SPECS}


# --- file sets -----------------------------------------------------------------------------------------------

def unit_sources():
    """the .c files a GFZE01 unit compiles, data units included (what _clang.source_files returns)"""
    units = json.loads((ROOT / "config/GFZE01/units.json").read_text())
    return sorted({"src/" + (u["tu"] if u.get("tu") else u["source"]) for u in units if not u.get("asm")
                   and (u["tu"] if u.get("tu") else u["source"]).endswith(".c")})


def module_dir(f):
    """src/rel/<module>/ or src/dol/<dir>/ of a source file ('' when it is not under one)"""
    parts = Path(f).parts
    if len(parts) >= 4 and parts[0] == "src" and parts[1] in ("rel", "dol"):
        return "/".join(parts[:3]) + "/"
    return ""


def module_files(cs):
    dirs = {module_dir(f) for f in cs} - {""}
    allsrc = unit_sources()
    return sorted({f for f in allsrc if any(f.startswith(d) for d in dirs) and (ROOT / f).exists()} | set(cs))


def norm(p):
    p = str(p)
    if os.path.isabs(p):
        try:
            return os.path.relpath(p, ROOT)
        except ValueError:
            return p
    return p


# --- running one audit ---------------------------------------------------------------------------------------

def _nice():
    """niceness 15 in all (a caller already niced to 15 is not pushed to 19: a starved audit only times out)"""
    try:
        os.nice(max(0, 15 - os.nice(0)))
    except OSError:
        pass


def run_spec(spec, mode, files, jobs, timeout, outdir):
    """-> {"name", "status": ok|timeout|error, "secs", "raw", "error"}"""
    res = {"name": spec.name, "status": "error", "secs": 0.0, "raw": None, "error": ""}
    out = Path(outdir) / f"{spec.name}.json"
    path = str(HERE / spec.script)
    if spec.script.endswith(".sh"):
        cmd = ["bash", path, "-j", str(jobs)] + spec.extra
    else:
        cmd = [sys.executable, path] + ([] if spec.name in A.NO_JOBS else ["--jobs", str(jobs)]) \
            + ["--json", str(out)] + spec.extra
    if mode in ("files", "module"):
        cmd += A.expand_regional(files, spec.name)       # a *_regional.c of the change: its fragment units (r350)
    else:
        cmd += A.regional_flag(spec.name)                # the whole tree with the PAL/JP fragment units, as auditall.py runs it
    env = dict(os.environ, PYTHONHASHSEED="0")
    t0 = time.time()
    try:
        p = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, errors="replace",
                             cwd=ROOT, env=env, start_new_session=True, preexec_fn=_nice)
    except OSError as e:
        res["error"] = f"cannot start: {e}"
        return res
    try:
        so, se = p.communicate(timeout=timeout)
    except subprocess.TimeoutExpired:
        try:
            os.killpg(p.pid, signal.SIGKILL)    # the audits fork pools of workers
        except OSError:
            pass
        p.communicate()
        res.update(status="timeout", secs=time.time() - t0)
        return res
    res["secs"] = time.time() - t0
    tail = "\n".join((se or "").strip().splitlines()[-12:])
    if spec.script.endswith(".sh"):
        text = so + se
        m = re.search(r"gccall: (\d+) files, (\d+) failing", text)
        if not m or int(m.group(1)) == 0:
            res["error"] = f"no 'gccall: N files, F failing' line (rc {p.returncode})\n{tail}"
            return res
        res.update(status="ok", raw=text)
        return res
    if p.returncode not in A.OK_RC.get(spec.name, (0,)) or "Traceback (most recent call last)" in (se or ""):
        res["error"] = f"exit status {p.returncode}\n{tail}"
        return res
    try:
        res.update(status="ok", raw=json.loads(out.read_text()))
    except (OSError, ValueError) as e:
        res["error"] = f"no readable JSON output ({e})\n{tail}"
    return res


def load_known():
    try:
        return {A.canon_key(k) for k in json.loads(KNOWN.read_text())["keys"]}   # the keys of an older spelling still match
    except (OSError, ValueError, KeyError):
        return None


def judge(spec, res, scope, base, snapshot=None):
    """rows of a finished audit -> (new [(key, finding)], known, likely, error)"""
    raw = res["raw"]
    try:
        if spec.rowfile and isinstance(raw, list):
            raw = [r for r in raw if any(norm(x) in scope for x in spec.rowfile(r))]
        rows = spec.adapter(raw)
    except Exception as e:  # noqa: BLE001 - a schema change is a failure, not zero rows
        return [], 0, [], f"cannot read the tool's rows: {type(e).__name__}: {e}"
    new, known, likely, seen = [], 0, [], set()
    for f in rows:
        f["file"] = norm(f["file"])
        if spec.rowfile is None and f["file"] not in scope:
            continue
        k = A.key_of(spec.name, f)
        if k in seen:
            continue
        seen.add(k)
        if spec.baseline:
            if k in base:
                known += 1
            elif SEV[f["sev"]] >= A.GATE:
                new.append((k, f))
        elif f["sev"] == "high":
            new.append((k, f))
        elif f["sev"] == "med":
            # a `likely` row: failing only when the snapshot of known rows exists and does not hold it
            if snapshot is None:
                likely.append((k, f))
            elif k in snapshot:
                known += 1
            else:
                new.append((k, f))
        else:
            known += 1
    return new, known, likely, ""


def fmt(f):
    return f"[{f['sev']}] {f['cls']} {f['file']}:{f['line']} {f['fn']}: {f['msg'][:230]}"


def run(cs, changed, quick, jobs=4, timeout=DEFAULT_TIMEOUT, tools=None, par=4):
    """Run the audits on the affected .c files `cs` (changed files `changed`, headers included).
    -> ([(row name, status, detail)] for portcheck's table, status OK / NOTE / NEW / WARN / FAIL, summary line)"""
    scope = {norm(f) for f in list(changed) + list(cs)}
    base = A.load_baseline()
    snapshot = load_known()
    jobs = max(1, min(jobs, 4))
    regional = any(f.endswith("_regional.c") for f in cs)
    chosen, skipped = [], []
    for s in SPECS:
        mode = s.quick if quick else s.full
        if tools and s.name not in tools:
            continue
        if s.name == "twin" and not regional:
            continue
        if mode is None:
            skipped.append(s.name)
            continue
        chosen.append((s, mode))
    par = max(1, min(par, jobs, len(chosen)))      # audits at once; at most `jobs` parser processes in all
    per = max(1, jobs // par)
    modfiles = module_files(cs) if any(m == "module" for _, m in chosen) else []
    t0 = time.time()
    rows, tot_new, tot_high, tot_known, tot_likely = [], 0, 0, 0, 0
    with tempfile.TemporaryDirectory(prefix="portcheck_audits_") as outdir:
        with ThreadPoolExecutor(max_workers=par) as ex:
            results = list(ex.map(lambda sm: run_spec(sm[0], sm[1], modfiles if sm[1] == "module" else list(cs), per,
                                                      timeout, outdir), chosen))
    for (s, mode), res in zip(chosen, results):
        name = f"audit {s.name} [{mode}]"
        secs = f"{res['secs']:.0f}s"
        if res["status"] == "timeout":
            rows.append((name, "WARN", f"timeout after {secs} (budget {timeout}s): not checked"))
            continue
        if res["status"] != "ok":
            rows.append((name, "FAIL", f"audit failed after {secs}: {res['error']}"))
            continue
        new, known, likely, err = judge(s, res, scope, base, snapshot)
        if err:
            rows.append((name, "FAIL", err))
            continue
        high = sum(1 for _, f in new if f["sev"] == "high")
        tot_new, tot_high, tot_known, tot_likely = tot_new + len(new), tot_high + high, tot_known + known, \
            tot_likely + len(likely)
        head = f"{secs}: {len(new)} new ({high} high), {known} known" + (f", {len(likely)} likely" if likely else "")
        if new:
            hint = ("triage: tools/portable/stream_triage.json / ctxview_triage.json (a `why` per row), or "
                    "`portaudits.py --write-known` for a `likely` row read and accepted" if not s.baseline else
                    "known rows: state/portable/audit_baseline.json (auditall.py --write-baseline, the integrator's)")
            rows.append((name, "NEW", head + "\n" + "\n".join(fmt(f) for _, f in sorted(
                new, key=lambda x: (-SEV[x[1]["sev"]], x[0]))[:12]) + "\n" + hint))
        else:
            rows.append((name, "NOTE" if likely else "OK",
                         head + ("\n" + "\n".join(fmt(f) for _, f in likely[:6]) if likely else "")))
    nto = sum(1 for r in results if r["status"] == "timeout")
    note = f"; skipped (whole-tree only): {', '.join(skipped)}" if skipped and not tools else ""
    line = (f"audits: {tot_new} nouveaux ({tot_high} high), {tot_known} connus"
            + (f", {tot_likely} likely (non bloquants)" if tot_likely else "")
            + f" [{time.time() - t0:.0f}s, {len(chosen)} audit(s){note}"
            + (f"; {nto} not checked (timeout)" if nto else "") + "]")
    return rows, line


def write_known(jobs=4, timeout=1800):
    """`python3 tools/portable/portaudits.py --write-known`: snapshot the `likely` rows of stream and ctxview over the
    whole tree (what a person has read and accepted as of now); a `proved` row is never snapshotted (triage it)."""
    keys, bad = set(), 0
    with tempfile.TemporaryDirectory(prefix="portcheck_audits_") as outdir:
        for name in ("stream", "ctxview"):
            res = run_spec(BY_NAME[name], "tree", [], jobs, timeout, outdir)
            if res["status"] != "ok":
                print(f"{name}: {res['status']} {res['error']}", file=sys.stderr)
                return 2
            for f in BY_NAME[name].adapter(res["raw"]):
                f["file"] = norm(f["file"])
                if f["sev"] == "high":
                    print(f"proved, not triaged ({name}): {fmt(f)}", file=sys.stderr)
                    bad += 1
                elif f["sev"] == "med":
                    keys.add(A.key_of(name, f))
    body = ",\n".join(f" {json.dumps(k)}" for k in sorted(keys))
    KNOWN.write_text('{"about": "tools/portable/portaudits.py --write-known: likely rows of stream_audit and ctxview_audit '
                     'accepted so far (key = tool|class|file|function|message); portcheck --audits fails on a likely row '
                     'that is not here",\n"keys": [\n' + body + "\n]}\n")
    print(f"{KNOWN}: {len(keys)} keys; {bad} proved row(s) left untriaged")
    return 0


# the audits whose cold parse of the tree is over the budget by far (r910); stride's second pass has a key of its own without
# --regional (the values it looks for come from the records, and the fragment units declare more), so both forms are warmed
WARM = ("byteorder", "libembed", "ctxview", "stride", "evalorder")


def warm(tools=WARM, jobs=4, timeout=3600):
    """`python3 tools/portable/portaudits.py --warm [--jobs N] [--audit-tools a,b]`: run the slow audits over this tree as
    portcheck runs them, for the parse cache only (.fzgx/portable/scan_cache; nothing else is written). Run it in the original
    checkout before work copies are made: a copy reads that cache (_clang._scan_cache_load), and without it every copy parses
    the whole tree again."""
    bad = 0
    with tempfile.TemporaryDirectory(prefix="portcheck_audits_") as outdir:
        for name in tools:
            for mode in ("tree", "files") if name == "stride" else ("tree",):
                res = run_spec(BY_NAME[name], mode, [], jobs, timeout, outdir)
                print(f"{name} [{mode}]: {res['status']} in {res['secs']:.0f}s" + (f"\n{res['error']}" if res["error"] else ""), flush=True)
                bad += res["status"] != "ok"
    return 1 if bad else 0


if __name__ == "__main__":
    if "--warm" in sys.argv:
        opt = lambda n, d: sys.argv[sys.argv.index(n) + 1] if n in sys.argv[:-1] else d   # noqa: E731
        sys.exit(warm(tuple(opt("--audit-tools", ",".join(WARM)).split(",")), int(opt("--jobs", 4))))
    if "--write-known" in sys.argv:
        sys.exit(write_known())
    print(__doc__)
    sys.exit(0 if any(a in ("-h", "--help") for a in sys.argv[1:]) else 1)
