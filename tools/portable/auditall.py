#!/usr/bin/env python3
"""Runs every portability audit of tools/portable/ over the whole tree and compares it with a triaged baseline.

  python3 tools/portable/auditall.py [--check] [--only TOOL[,TOOL]] [--jobs N] [--parallel P] [--json OUT]
                                     [--files F.c ...] [--no-cache] [--no-scan-cache] [--no-regional] [--cache-dir DIR] [--from-dir DIR] [--seed-file F.json] [--list-untriaged]
  python3 tools/portable/auditall.py --write-baseline [--only ...]      (rewrites state/portable/audit_baseline.json)

Run it from the repository root. Audits (TOOL names): stack stride evalorder overlay handle byteorder view copy
decl hdr race rodata fnptr trunc lp64 blobword wordrec padview ptralloc rawoff blobstruct libembed localinit padptr
numconv extsize twin deadcopy protomatch rawgaps ptrwalk fmtargs idxunder threadsites regread heapbudget leakpair fpfuse staleobj viewshift cbview cbsize shortarr swapcover bitfield unionview initview textword textobj imgaddr stream ctxview (the `*_audit.py`
scripts, each started with `--json`), linkcheck (`linkcheck.py`: the host link of the port's objects, without linking;
its fingerprint also covers the port checkout's src/ and Makefile) and gccall (`gccall.sh`: the port's GCC on every
source). textword is textword_audit.py's source mode (W/A rows), textobj its `--objects --from-source` mode (O rows:
a string of the MWCC baseline reversed in a host object). deadcopy keeps one key per file for its SAFE rows (the
dead groups are thousands). stream and ctxview are judged by their own triage files too (portcheck --audits all
reads them through tools/portable/portaudits.py, with portcheck_known.json for their `likely` rows); their adapters
live here. Nothing is edited. The subprocesses run at `nice 15`.

Every row of every audit becomes a finding with a stable key
`tool|class|file|function|message`, the message without line numbers (`file.c:123` -> `file.c`, `line 12`
dropped), plus a severity (info < low < med < high; each tool's own rank/verdict/conf/sev mapped onto it).
Rows that differ only by line number or by how many sites share a key collapse into one key.

--check (default) exits 1 when a finding of severity med or higher is not in the baseline and prints only
  those new rows (a new row of a lower severity is counted, not printed); it also lists baseline keys that no
  longer appear ("fixed": drop them with --write-baseline).
--write-baseline stores the current keys (sorted, with `sev`, `verdict`, `reason`) in
  state/portable/audit_baseline.json. A key already in the file keeps its verdict/reason; a new key gets the
  seeded triage of docs/PORTABLE_TYPES.md (SEEDS below: tool/class/file patterns -> verdict + reason, each
  naming the round that recorded it), "info" for a row the tool itself calls informational, or the reason
  "untriaged". With --only, the keys of the other tools are kept. `--list-untriaged` prints the rows still
  untriaged; edit their verdict/reason in the file by hand (free text; the check only looks at presence).

An audit that fails is a FAILURE, never zero findings: a non-zero exit status, a Python traceback on its
stderr, a missing/unreadable/wrongly shaped JSON, or zero rows where the baseline holds five or more keys of
that tool. Any failure makes the exit status 2 (it wins over 1) and prints the failing tool's stderr tail.
Results are cached per tool in .fzgx/portable/auditall_cache/, valid while no file under src/ include/ config/
nor the tool's scripts changed (mtime, size); `--no-cache` forces a run of every audit (their per-file results below are still used; `--no-scan-cache` switches
those off too).
Below that, the audits keep the result of each parsed file in .fzgx/portable/scan_cache/ (tools/portable/_clang.py:
`scan(cache=True)`, `job_cached`), valid while the file, everything it includes, the scripts and the flags are
unchanged: a run after a small change re-parses only the files that include what changed. Summary: one row per tool/class with
counts total/new/known/fixed and the wall time of the tool.
Cost: a cold run parses and analyses the ~3,900 sources once per audit (the analysis in Python, not libclang, takes
most of the time); --jobs N (default 8) is the total number of
parser processes, shared by the --parallel P (default 3) audits running at once.

--seed-file F.json: with --write-baseline, {key: [verdict, reason]} for keys SEEDS does not cover (a key that
is still "untriaged" in the file is re-seeded on every write, so improved seeds reach it).
--override-file F.json: with --write-baseline, {key: [verdict, reason]} that replaces the verdict/reason of a key
already in the baseline (re-triage of "seen-before" rows); keys the run no longer reports are ignored.

--from-dir DIR: read DIR/<tool>.json (DIR/gccall.log for gccall) instead of running the audits (raw outputs
of earlier `--json` runs, also the `<tool>.out.json` files this tool leaves in its cache directory; no audit is run).

--no-regional: without `--regional` for the audits of REGIONAL (the baseline then has no rows of the PAL/JP fragment units:
  `--write-baseline --no-regional` would drop the regional keys: do not).
--files F.c ...: fast mode for the TUs of a change (portcheck --audits). Only the audits whose own CLI narrows
the scan to the given files run (`pos` in TOOLS); the findings are compared with the baseline keys of those
files only (no "fixed" report, no cache).
"""
import hashlib
import json
import os
import re
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path.cwd().resolve()
BASELINE = ROOT / "state/portable/audit_baseline.json"
CACHE_DIR = ROOT / ".fzgx/portable/auditall_cache"
PORT = ROOT / "tools/portable"
SEV = {"info": 0, "low": 1, "med": 2, "high": 3}
GATE = SEV["med"]


_FRAG_PATH = re.compile(r"(?:\S*?/)?\.fzgx/portable/(?:regfrag|gccsweep_frag|linkcheck_frag)/GFZ[PJ]01/[\w.+-]+\.c")


def frag_name(s):
    """Every path of a generated PAL/JP fragment unit (`--regional`, tools/portable/regunits.py) in `s` replaced by the
    `*_regional.c` it was cut from: a row of an audit that spells a unit's path in its file or its message (the cross-file ones
    name the other definition too) must give the same key on every run and for both regions."""
    if ".fzgx/portable/" not in s:
        return s
    sys.path.insert(0, str(PORT))
    import regunits
    return _FRAG_PATH.sub(lambda m: regunits.unit_tu(m.group(0)) or m.group(0), s)


def norm_msg(s):
    s = str(s).replace(str(ROOT) + "/", "")     # clang spells `anonymous at /abs/path/file.c`: keys must not hold a checkout path
    s = frag_name(s)
    s = re.sub(r"(\.(?:c|h)):\d+(?::\d+)?", r"\1", s)
    s = re.sub(r"\b(?:line|L)\s*\d+\b", "", s)
    s = re.sub(r"\(\d+ sites?\)", "", s)
    s = re.sub(r"@\d+\b", "", s)
    s = re.sub(r"\s+", " ", s).strip()
    return s[:400]


def sevmap(v, table, default="med"):
    return table.get(str(v).lower(), default)


def F(cls, file, fn, msg, sev, line=0):
    return {"cls": cls, "file": frag_name(str(file or "").replace(str(ROOT) + "/", "")), "fn": fn or "", "msg": norm_msg(msg),
            "sev": sev, "line": line or 0}


# --- adapters: parsed JSON -> list of findings -------------------------------------------------------------

def ad_stack(d):
    sev = {"S-write": "high", "S-read": "med", "S-proto": "med", "S-cast": "med"}
    return [F(r["cls"], r["file"], r["fn"], f"{r.get('callee', '')} arg{r.get('argi', '')} local {r.get('local', '')} "
              f"avail {r.get('avail')} ext {r.get('ext')} {r.get('via', '')}", sev.get(r["cls"], "med"), r.get("line"))
            for r in d]


def ad_stride(d):
    return [F(r["class"], r["file"], r.get("fn") or r.get("owner") or "", f"{r.get('evidence')} {r.get('value')} "
              f"{r.get('name')} {r.get('op')} {'; '.join(r.get('candidates', []))}",
              sevmap(r.get("evidence"), {"strong": "high", "direct": "high", "medium": "med", "rare": "low"}),
              r.get("line")) for r in d]


def ad_evalorder(d):
    return [F(r["class"], r["file"], r["fn"], f"{r.get('detail')} {r.get('text')}",
              sevmap(r.get("sev"), {"high": "high", "med": "med", "info": "info", "low": "low"}), r.get("line"))
            for r in d]


def ad_overlay(d):
    return [F(r["check"], r["file"], r["sym"], r["msg"], "high", r.get("line")) for r in d]


def ad_handle(d):
    return [F(r["class"], r["file"], r.get("fn"), f"{r.get('what')} | {r.get('text')}",
              sevmap(r.get("conf"), {"high": "high", "med": "med", "low": "low"}), r.get("line")) for r in d]


def ad_byteorder(d):
    rows = d["findings"] if isinstance(d, dict) else d
    return [F(r["check"], r["file"], r.get("symbol"), r["msg"],
              sevmap(r.get("sev"), {"high": "high", "medium": "med", "med": "med", "info": "info", "low": "low"}),
              r.get("line")) for r in rows]


def ad_view(d):
    return [F(r["check"], r["file"], r.get("func"), r["msg"], {"bad": "high", "info": "info"}.get(r["verdict"], "med"),
              r.get("line")) for r in d]


def ad_copy(d):
    return [F(r["cls"], r["file"], r.get("fn"), f"{r.get('helper')} N={r.get('n')} {r.get('type')} {r.get('detail')} "
              f"{r.get('via')}", sevmap(r.get("sev"), {"high": "high", "med": "med", "low": "low"}), r.get("line"))
            for r in d]


def ad_decl(d):
    return [F(r["kind"], r["file"], r["sym"], f"declared {r.get('declared')} ({r.get('dsize')}) defined "
              f"{r.get('defined')} ({r.get('defsize')}) {'; '.join(r.get('notes', []))}",
              {"bad": "high", "info": "info"}.get(r["verdict"], "med"), r.get("line")) for r in d]


def ad_hdr(d):
    out = []
    for r in d:
        file = r.get("header") or r.get("at", "").split(":")[0] or r.get("deffile", "")
        out.append(F(r["kind"], file, r.get("sym"), f"declared {r.get('declared', r.get('how', ''))} "
                     f"({r.get('dsize', r.get('end', ''))}) defined {r.get('defined')} ({r.get('defsize')}) "
                     f"{'; '.join(r.get('notes', []))}",
                     {"bad": "high", "medium": "med", "info": "info"}.get(r["verdict"], "med"), r.get("line")))
    return out


RANK = {"high": "high", "med": "med", "mitigated": "low", "low": "low", "info": "info"}


def ad_race(d):
    rows = d["findings"] if isinstance(d, dict) else d
    out = []
    for r in rows:
        site = (r.get("callback") or r.get("game") or [{}])[0] if isinstance(r.get("callback") or r.get("game"), list) else {}
        out.append(F(r["class"], r.get("file") or site.get("file"), "", f"{r.get('key')} {'; '.join(map(str, r.get('why', [])))}",
                     sevmap(r.get("rank"), RANK), 0))
    return out


def ad_rodata(d):
    return [F(r["class"], r["file"], r["fn"], f"{r.get('kind')} -> {r.get('target')} {r.get('via') or ''}",
              sevmap(r.get("rank"), RANK), r.get("line")) for r in d]


def ad_fnptr(d):
    return [F(r["cls"], r["file"], r["fn"], f"{r.get('slot')} -> {r.get('callee') or '-'}: {r.get('detail')}",
              sevmap(r.get("sev"), {"high": "high", "med": "med", "low": "low"}), r.get("line")) for r in d]


def ad_trunc(d):
    return [F(r["cls"], (r.get("cut") or [""])[0], r.get("fn"), f"{r.get('origin')} {r.get('text')} {r.get('src')} via "
              f"{' > '.join(map(str, r.get('via', [])))} {r.get('detail', '')}",
              sevmap(r.get("sev"), {"high": "high", "med": "med", "low": "low"}), (r.get("cut") or [0, 0])[1]) for r in d]


def ad_lp64(d):
    rows = d["findings"] if isinstance(d, dict) else d
    out = []
    for r in rows:
        cls = r["check"] + (f":{r['class']}" if r["check"] == "B" and r.get("class") else "")
        out.append(F(cls, r["file"], r.get("function") or r.get("fn") or "", r.get("why") or r.get("msg"),
                     "info" if r.get("severity") == "info" else "high", r.get("line")))
    return out


def med_up(adapter):
    """The audits added after M-117 report hundreds of info/low rows (P-unknown, E-var templates...): only
    med and high rows are findings, so the baseline stays the list of what was judged."""
    def run(d):
        return [f for f in adapter(d) if SEV[f["sev"]] >= GATE]
    return run


@med_up
def ad_blobword(d):
    return [F(r["check"], r["file"], r.get("func"), f"{r['object']}" + (f" cast {r['cast']}" if r.get("cast") else ""),
              sevmap(r.get("sev"), {"high": "high", "info": "info"}), r.get("line")) for r in d]


@med_up
def ad_wordrec(d):
    return [F(r["check"], r["file"], r.get("func"), f"{r['array']} as {r['rec']}",
              sevmap(r.get("sev"), {"high": "high", "info": "info"}), r.get("line")) for r in d]


@med_up
def ad_padview(d):
    out = []
    for r in d:
        callee = (r.get("expr") or "").split(" <-")[0] if r["cls"] == "P-param" else ""
        out.append(F(r["cls"], r["file"], r.get("func"), f"{r.get('view')} over {r.get('real')} field {r.get('field')} "
                     f"{r.get('how')} {callee}", sevmap(r.get("rank"), {"high": "high", "medium": "med", "low": "low",
                                                                         "info": "info"}), r.get("line")))
    return out


@med_up
def ad_ptralloc(d):
    return [F(r["check"], r["file"], r.get("func"), f"{r.get('alloc')} -> {r.get('dest')} {r.get('factor')}",
              sevmap(r.get("sev"), {"high": "high", "medium": "med", "low": "low"}), r.get("line")) for r in d]


@med_up
def ad_rawoff(d):
    return [F(r["cls"], r["file"], r.get("func"), f"{r.get('base')} +0x{r.get('K', 0):X} -> {r.get('record')}."
              f"{r.get('leaf')}", sevmap(r.get("rank"), {"high": "high", "medium": "med", "low": "low"}),
              r.get("line")) for r in d]


@med_up
def ad_blobstruct(d):
    return [F(r["check"], r["file"], r.get("func"), f"{r['object']} view {r.get('view')}",
              sevmap(r.get("sev"), {"high": "high", "medium": "med", "low": "low", "info": "info"}), r.get("line"))
            for r in d]


@med_up
def ad_libembed(d):
    return [F(r["cls"], r["file"], r.get("fn"), f"{r.get('sym')} {r.get('type')}",
              sevmap(r.get("rank"), {"high": "high", "medium": "med", "low": "low", "info": "info"}), r.get("line"))
            for r in d]


@med_up
def ad_localinit(d):
    return [F("L-init", r["file"], r.get("fn"), f"{r['var']} view {r['view']}",
              sevmap(r.get("rank"), {"high": "high", "medium": "med", "low": "low"}), r.get("line")) for r in d]


@med_up
def ad_padptr(d):
    return [F("P-" + r["kind"], r["file"], r.get("func"), f"{r.get('view')}.{r.get('field')} over {r.get('real')}",
              sevmap(r.get("rank"), {"high": "high", "medium": "med", "low": "low"}), r.get("line")) for r in d]


@med_up
def ad_twin(d):
    # the rows carry no line; the item (marker or identifier) and the kind keep one key per difference
    return [F("T-" + r["kind"], r["file"], r.get("function"), r["item"],
              sevmap(r.get("level"), {"high": "high", "medium": "med", "low": "low"})) for r in d]


def ad_gccall(text):
    out, cur = [], None
    for ln in text.splitlines():
        m = re.match(r"FAIL (\S+)(.*)", ln)
        if m:
            cur = [m.group(1), m.group(2).strip(), None]
            out.append(cur)
        elif cur is not None and cur[2] is None and "error:" in ln:
            cur[2] = re.sub(r"^\S*?:\d+:\d+: ", "", ln.strip())
    return [F("G-gcc", c[0], "", f"{c[1]} {c[2] or 'FAIL'}", "high") for c in out]


# name -> (script, extra args, adapter, fast): fast "pos" = the script takes positional .c files and scans
# only those (None: it always scans the whole tree)
@med_up
def ad_numconv(d):
    return [F(r["cls"], r["file"], r.get("fn"), r["why"] + " | " + r["text"],
              sevmap(r.get("rank"), {"high": "high", "medium": "med", "low": "low"}), r.get("line")) for r in d]


def ad_extsize(d):
    return [F(r["kind"], r["file"], r["sym"],
              f"declared {r['declared']} ({r['dsize']}) defined {r['defined']} ({r['defsize']}) {'; '.join(r['notes'])}",
              {"bad": "high", "medium": "med", "info": "info"}[r["verdict"]], r.get("line")) for r in d]


def ad_linkcheck(d):
    """linkcheck.py --json: one row per (class, symbol, file); no line numbers, `cause`/`note` say what the symbol is"""
    sev = {"HIGH": "high", "MEDIUM": "med", "INFO": "info"}
    # the tool names a source relative to src/ (`dol/av/mmu.c`): the other audits' keys say `src/dol/av/mmu.c`
    # L-size is seeded for `common_sizes` (commons merged at the largest size); another cause (a common larger than its
    # strong definition: an overflow) gets its own class and is not covered by that seed
    return [F(r["cls"] + (":" + r["cause"] if r["cls"] == "L-size" and r["cause"] != "common_sizes" else ""),
              "src/" + r["file"] if r["file"].startswith(("dol/", "rel/")) else r["file"], r["sym"],
              f"{r['cause']} {r['note']}", sev[r["rank"]]) for r in d]


def ad_deadcopy(d):
    """deadcopy_audit.py --json. A SAFE row is one dead declaration group among thousands (one per extern of the
    retail layouts): one key per FILE, not per group, or the baseline would list every declaration. KEEP and HEADER
    rows are few and keep one key per group."""
    out, seen = [], set()
    for r in d:
        if r["class"] == "SAFE":
            if r["file"] not in seen:
                seen.add(r["file"])
                out.append(F("DC-SAFE", r["file"], "", "unreferenced file-scope declarations (deadcopy_audit --show)", "low"))
        else:
            out.append(F("DC-" + r["class"], r["file"], "", f"{r['kind']} {' '.join(r['names'])}: {r['reason']}", "info"))
    return out


def ad_protomatch(d):
    # key = file|function|check|param|declared signature|occurrence; severity defect/info (--defects-only: defects)
    return [F(r["check"], r["file"], r["function"], r["key"].split("|", 3)[3],
              {"defect": "high"}.get(r["severity"], "info")) for r in d]


def ad_rawgaps(d):
    rows = d["findings"] if isinstance(d, dict) else d
    sev = {"proved": "high", "likely": "med", "triaged": "info", "coincidence": "low"}
    # key = check|file|fn|detail: the detail (form, record, window, argument) is the stable part
    return [F(r["check"], r["file"], r["fn"], r["key"].split("|", 3)[3], sev[r["rank"]], r.get("line")) for r in rows]


def ad_initview(d):
    return [F("L-flow", r["file"], r.get("fn"), f"{r['var']} via {r['sink']} view {r['view']}",
              sevmap(r.get("rank"), {"high": "high", "medium": "med", "low": "low", "triaged": "info"}), r.get("line"))
            for r in d]


def ad_ptrwalk(d):
    """ptrwalk_audit.py (M-135): key = check|form|file|fn|base|access|stride, no line numbers"""
    rows = d["findings"] if isinstance(d, dict) else d
    sev = {"proved": "high", "likely": "med", "triaged": "info", "coincidence": "low"}
    return [F("%s-%s" % (r["check"], r["form"].split(":")[0]), r["file"], r["fn"], r["key"].split("|", 4)[4], sev[r["rank"]],
              r.get("line")) for r in rows]


def ad_fmtargs(d):
    """fmtargs_audit.py (M-136): key = file|fn|check|fmt (+ argN, #n), no line numbers"""
    rows = d["findings"] if isinstance(d, dict) else d
    sev = {"proved": "high", "likely": "med", "triaged": "info", "coincidence": "low"}
    return [F(r["check"], r["file"], r["fn"], r["key"].split("|", 3)[3], sev[r["rank"]], r.get("line")) for r in rows]


def ad_idxunder(d):
    """idxunder_audit.py (M-058): key = check|file|fn|minuend - K, no line numbers; the guarded and signed-pointer rows
    (`coincidence`) are not keys: the tool lists them with --all only"""
    rows = d["findings"] if isinstance(d, dict) else d
    sev = {"proved": "high", "likely": "med", "triaged": "info"}
    return [F(r["check"], r["file"], r["fn"], r["key"].split("|", 3)[3], sev[r["rank"]], r.get("line"))
            for r in rows if r["rank"] in sev]


def ad_regread(d):
    """regread_audit.py (r350, M-136): key = file|fn|check|detail (+ #n); the retail asm is read (build/GFZE01/**/asm), no line numbers"""
    rows = d["findings"] if isinstance(d, dict) else d
    sev = {"proved": "high", "likely": "med", "triaged": "info", "coincidence": "low"}
    return [F(r["check"], r["file"], r["fn"], r["key"].split("|", 3)[3], sev[r["rank"]], r.get("line")) for r in rows]


def ad_heapbudget(d):
    """heapbudget_audit.py (M-105): key = class|file|fn|detail, no line numbers; the INFO rows (blocks of a heap that is
    destroyed at the end of its use) are not keys"""
    rows = d["findings"] if isinstance(d, dict) else d
    sev = {"HIGH": "high", "MED": "med", "LOW": "low", "triaged": "info"}
    return [F(r["cls"], r["file"], r["fn"], r["key"].split("|", 3)[3], sev[r["rank"]], r.get("line"))
            for r in rows if r["rank"] in sev]


def ad_leakpair(d):
    """leakpair_audit.py (r500): key = class|file|fn|detail, no line numbers; INFO rows are not keys"""
    rows = d["findings"] if isinstance(d, dict) else d
    sev = {"HIGH": "high", "MED": "med", "LOW": "low", "triaged": "info"}
    return [F(r["cls"], r["file"], r["fn"], r["key"].split("|", 3)[3], sev[r["rank"]], r.get("line"))
            for r in rows if r["rank"] in sev]


def ad_fpfuse(d):
    """fpfuse_audit.py (r520): key = class|file|fn|detail, no counts and no line numbers; LOW and INFO rows are listed
    with --all only. A `skipped` JSON (no port checkout or no retail asm) has no rows"""
    rows = d["findings"] if isinstance(d, dict) else d
    sev = {"HIGH": "high", "MED": "med", "triaged": "info"}
    return [F(r["cls"], r["file"], r["fn"], r["key"].split("|", 3)[3], sev[r["rank"]], r.get("line"))
            for r in rows if r["rank"] in sev]


def ad_staleobj(d):
    """staleobj_audit.py (r560): key = class|file|fn|object, no line numbers; LOW rows are listed with --all only"""
    rows = d["findings"] if isinstance(d, dict) else d
    sev = {"HIGH": "high", "MED": "med", "triaged": "info"}
    return [F(r["cls"], r["file"], r["fn"], r["detail"], sev[r["rank"]], r.get("line"))
            for r in rows if r["rank"] in sev]


def ad_viewshift(d):
    """viewshift_audit.py (M-138): key = check|file|view|member (R-raw: fn|+0xK); the coincidence rows (struct shape without the
    record's name) are listed with --all only"""
    rows = d["findings"] if isinstance(d, dict) else d
    return [F(r["check"], r["file"], r["view"], r["member"], r["sev"], r.get("line"))
            for r in rows if r["rank"] in ("proved", "likely", "triaged")]


def ad_cbview(d):
    """cbview_audit.py (class 36, r600): key = check|file|view|`member record`, no line numbers and no link kind (a row that moves from
    `orphan` to `resolved` keeps its key); K-raw: file|function|`+0xK record`. Coincidence rows (a member nobody accesses) are listed
    with --all only"""
    rows = d["findings"] if isinstance(d, dict) else d
    return [F(r["check"], r["file"], r["view"], "%s %s" % (r["member"], r["record"]), r["sev"], r.get("line"))
            for r in rows if r["rank"] in ("proved", "likely", "triaged")]


def ad_cbsize(d):
    """cbsize_audit.py (M-101, r600): key = S-over|file of the object|object|record; the callees are in the message of --json only.
    `info` rows (a record that does not fit the object on retail either) are listed with --all only"""
    rows = d["findings"] if isinstance(d, dict) else d
    return [F(r["check"], r["file"], r["object"], r["record"], r["sev"], r.get("line"))
            for r in rows if r["rank"] in ("proved", "triaged")]


def ad_shortarr(d):
    """shortarr_audit.py (r380, the Manager.part defect of bg_cas_c.c): key = class|file|fn|Type.member, no line numbers;
    the LOW rows (index bounded by the dimension, flexible-array idiom, pointer arithmetic) are listed with --all only"""
    rows = d["findings"] if isinstance(d, dict) else d
    sev = {"HIGH": "high", "MED": "med", "triaged": "info"}
    return [F(r["cls"], r["file"], r["fn"], r["key"].split("|", 3)[3], sev[r["rank"]], r.get("line"))
            for r in rows if r["rank"] in sev]


def ad_swapcover(d):
    """swapcover_audit.py (M-139): key = check|zone|file|fn|detail (detail: the offset ranges, or the member), no line numbers;
    INFO rows are listed with --all only"""
    rows = d["findings"] if isinstance(d, dict) else d
    sev = {"HIGH": "high", "MED": "med", "LOW": "low", "triaged": "info"}
    return [F(r["check"], r["file"], r["fn"], r["key"].split("|", 4)[4], sev[r["rank"]], r.get("line"))
            for r in rows if r["rank"] in sev]


def ad_bitfield(d):
    """bitfield_audit.py (r390): key = class|file|fn|record, no line numbers; the LOW (accessed by name only) and
    coincidence (no field changes position, harmless call) rows are listed with --all only"""
    rows = d["findings"] if isinstance(d, dict) else d
    sev = {"HIGH": "high", "MED": "med", "triaged": "info"}
    return [F(r["cls"], r["file"], r["fn"], r["key"].split("|", 3)[3], sev[r["rank"]], r.get("line"))
            for r in rows if r["rank"] in sev]


def ad_unionview(d):
    """unionview_audit.py (r450): key = class|file|union or Record.field|detail, no line numbers; the LOW rows (one
    member of the pair used, or none) and the coincidence rows (U-grow) are listed with --all only"""
    rows = d["findings"] if isinstance(d, dict) else d
    sev = {"HIGH": "high", "MED": "med", "triaged": "info"}
    return [F(r["cls"], r["file"], r["name"], r["detail"], sev[r["rank"]], r.get("line"))
            for r in rows if r["rank"] in sev]


def ad_threadsites(d):
    """threadsites_audit.py: key = api|file|fn|object|entry, no line numbers; every thread site is a key (the coincidence
    rows are the table of the sites that are bounded or not reachable from a callback)"""
    rows = d["findings"] if isinstance(d, dict) else d
    sev = {"proved": "high", "likely": "med", "triaged": "info", "coincidence": "low"}
    return [F(r["check"], r["file"], r["fn"], r["key"].split("|", 3)[3], sev[r["rank"]], r.get("line")) for r in rows]


def ad_textword(d):
    """textword_audit.py source mode: W (text words in a u32 initialiser), A (text array read through a word view);
    key = KIND|file|symbol|24 first characters of the text"""
    return [F(r["kind"], r["file"], r["symbol"], r["text"], "med") for r in d]


def ad_textobj(d):
    """textword_audit.py --objects: a baseline string present in the host object only reversed per 4 bytes; `live` = a
    relocation reaches the data (a defect), `dead` = nothing references it"""
    return [F(r["kind"], r["file"], r["symbol"], r["text"], {"dead": "low"}.get(r.get("live"), "high")) for r in d]


def ad_imgaddr(d):
    rows = d["findings"] if isinstance(d, dict) else d
    sev = {"proved": "high", "likely": "med", "triaged": "info", "coincidence": "low"}
    # an I row is told by its sink and origin (its message carries read counts and hop numbers), an H/T row by its message
    return [F(r["check"], r["file"], r.get("fn"), f"{r['sink']} {r['origin']}" if r["check"].startswith("I-")
              else r["msg"].split(" | triaged:")[0], sev[r["rank"]], r.get("line")) for r in rows]


def ad_stream(d):
    rows = d["findings"] if isinstance(d, dict) else d
    # n/a (already host-correct) and triaged rows (tools/portable/stream_triage.json) are not findings
    sev = {"proved": "high", "likely": "med"}
    return [F("S-" + r["rank"], r["file"], r.get("symbol"), r["msg"], sev[r["rank"]], r.get("line"))
            for r in rows if r["rank"] in sev]


def ad_ctxview(d):
    sev = {"proved": "high", "likely": "med"}     # coincidence and triaged rows only come with --all
    return [F("C-" + r["rank"], r["file"], r.get("fn"), f"{r['view']} vs {r['other']} ({r['other_file']}): "
              f"{' '.join(r.get('members', []))}", sev[r["rank"]], r.get("line")) for r in d if r["rank"] in sev]


TOOLS = {
    "stack": ("stack_audit.py", [], ad_stack, None),
    "stride": ("stride_audit.py", [], ad_stride, "pos"),
    "evalorder": ("evalorder_audit.py", [], ad_evalorder, "pos"),
    "overlay": ("overlay_audit.py", [], ad_overlay, None),
    "handle": ("handle_audit.py", ["--min-conf", "med"], ad_handle, None),
    "byteorder": ("byteorder_audit.py", [], ad_byteorder, None),
    "view": ("view_audit.py", [], ad_view, None),
    "copy": ("copy_audit.py", [], ad_copy, None),
    "decl": ("decl_audit.py", [], ad_decl, None),
    "hdr": ("hdr_audit.py", [], ad_hdr, None),
    "race": ("race_audit.py", [], ad_race, None),
    "rodata": ("rodata_audit.py", [], ad_rodata, None),
    "fnptr": ("fnptr_audit.py", [], ad_fnptr, None),
    "trunc": ("trunc_audit.py", [], ad_trunc, None),
    "lp64": ("lp64_audit.py", ["--defects-only"], ad_lp64, None),
    "blobword": ("blobword_audit.py", [], ad_blobword, None),
    "wordrec": ("wordrec_audit.py", [], ad_wordrec, None),
    "padview": ("padview_audit.py", [], ad_padview, None),
    "ptralloc": ("ptralloc_audit.py", [], ad_ptralloc, None),
    "rawoff": ("rawoff_audit.py", [], ad_rawoff, None),
    "blobstruct": ("blobstruct_audit.py", [], ad_blobstruct, None),
    "libembed": ("libembed_audit.py", [], ad_libembed, None),
    "localinit": ("localinit_audit.py", [], ad_localinit, "pos"),
    "padptr": ("padptr_audit.py", [], ad_padptr, None),
    "numconv": ("numconv_audit.py", [], ad_numconv, None),
    "extsize": ("extsize_audit.py", [], ad_extsize, None),
    "twin": ("twin_audit.py", [], ad_twin, None),
    "linkcheck": ("linkcheck.py", [], ad_linkcheck, None),
    "deadcopy": ("deadcopy_audit.py", [], ad_deadcopy, "pos"),
    "protomatch": ("protomatch_audit.py", ["--defects-only"], ad_protomatch, None),
    "rawgaps": ("rawgaps_audit.py", ["--no-known"], ad_rawgaps, None),
    "initview": ("initview_audit.py", [], ad_initview, None),
    "ptrwalk": ("ptrwalk_audit.py", [], ad_ptrwalk, None),
    "fmtargs": ("fmtargs_audit.py", [], ad_fmtargs, None),
    "idxunder": ("idxunder_audit.py", [], ad_idxunder, "pos"),
    "threadsites": ("threadsites_audit.py", [], ad_threadsites, None),
    "regread": ("regread_audit.py", [], ad_regread, None),
    "heapbudget": ("heapbudget_audit.py", [], ad_heapbudget, None),
    "leakpair": ("leakpair_audit.py", [], ad_leakpair, None),
    "fpfuse": ("fpfuse_audit.py", [], ad_fpfuse, None),
    "staleobj": ("staleobj_audit.py", [], ad_staleobj, None),
    "viewshift": ("viewshift_audit.py", [], ad_viewshift, None),
    "cbview": ("cbview_audit.py", [], ad_cbview, None),
    "cbsize": ("cbsize_audit.py", [], ad_cbsize, None),
    "shortarr": ("shortarr_audit.py", [], ad_shortarr, None),
    "swapcover": ("swapcover_audit.py", [], ad_swapcover, None),
    "bitfield": ("bitfield_audit.py", [], ad_bitfield, None),
    "unionview": ("unionview_audit.py", [], ad_unionview, None),
    "textword": ("textword_audit.py", [], ad_textword, None),
    "textobj": ("textword_audit.py", ["--objects", "--from-source"], ad_textobj, None),
    "imgaddr": ("imgaddr_audit.py", [], ad_imgaddr, None),
    "stream": ("stream_audit.py", [], ad_stream, None),
    "ctxview": ("ctxview_audit.py", [], ad_ctxview, None),
    "gccall": ("gccall.sh", [], ad_gccall, "pos"),
}
# scripts a tool imports besides _clang.py: part of its cache fingerprint (a triage file the audit reads counts too)
DEPS = {"extsize": ["hdr_audit.py", "decl_audit.py"], "rawoff": ["padview_audit.py"], "blobstruct": ["blobword_audit.py"],
        "padptr": ["padview_audit.py"], "rawgaps": ["rawgaps_scan.py", "copy_audit.py", "stack_audit.py", "rawgaps_triage.json"],
        "initview": ["localinit_audit.py", "initview_triage.json"], "fmtargs": ["fmtargs_triage.json"],
        "idxunder": ["idxunder_triage.json"], "threadsites": ["idxunder_audit.py", "threadsites_triage.json"],
        "regread": ["regread_triage.json"], "heapbudget": ["heapbudget_triage.json"], "leakpair": ["leakpair_triage.json", "heapbudget_audit.py"],
        "staleobj": ["staleobj_triage.json", "heapbudget_audit.py"],
        "fpfuse": ["fpfuse_triage.json", "linkcheck.py", "portflags.py", "portflags.json"], "viewshift": ["viewshift_triage.json"],
        "cbview": ["cbview_triage.json", "viewshift_audit.py", "fnptr_audit.py", "stack_audit.py"],
        "cbsize": ["cbsize_triage.json", "cbview_audit.py", "viewshift_audit.py", "fnptr_audit.py", "stack_audit.py"],
        "shortarr": ["shortarr_triage.json"], "swapcover": ["swapcover_triage.json", "regread_audit.py"],
        "bitfield": ["bitfield_triage.json"], "unionview": ["unionview_triage.json"],
        "ptrwalk": ["ptrwalk_scan.py", "rawgaps_scan.py", "copy_audit.py", "stack_audit.py", "stride_audit.py", "ptrwalk_triage.json"], "imgaddr": ["trunc_audit.py", "imgaddr_triage.json"],
        "stream": ["stream_triage.json"], "ctxview": ["ctxview_scan.py", "ctxview_triage.json"],
        "linkcheck": ["mwcc_objs.py", "extsize_audit.py"]}
# audits whose own command line takes `--regional` (r350): they parse through _clang.source_files, which then adds the PAL/JP
# fragment units of the *_regional.c files (both regions, identical texts once), and the row's file is the `*_regional.c`
# (textobj: textword_audit's own --regional). The others read the tree as text (blobword wordrec padview ptralloc rawoff
# blobstruct padptr: *_regional.c is in their scan already), work on the regional files themselves (twin), have an
# argparse without it (deadcopy: its regional files are not scanned), compile per region by themselves (gccall: a regional
# file for both PAL/JP; linkcheck/gccsweep: --version) or read the text (textword source mode: `--regional` is its
# --objects mode). `--no-regional` runs without it.
REGIONAL = {"stack", "stride", "evalorder", "overlay", "handle", "byteorder", "view", "copy", "decl", "hdr", "race", "rodata",
            "fnptr", "trunc", "lp64", "libembed", "localinit", "numconv", "extsize", "protomatch", "rawgaps",
            "initview", "ptrwalk", "fmtargs", "idxunder", "threadsites", "viewshift", "cbview", "cbsize", "shortarr", "bitfield", "unionview", "leakpair", "fpfuse", "staleobj", "textobj", "imgaddr", "stream", "ctxview"}
# audits whose own command line has no --jobs (argparse would reject it)
NO_JOBS = {"twin"}
# exit statuses that are a report, not a crash (textword_audit exits 1 while a finding remains)
OK_RC = {"textword": (0, 1), "textobj": (0, 1)}
# slowest first so that the pool stays full
ORDER = ["ctxview", "fpfuse", "libembed", "heapbudget", "leakpair", "staleobj", "viewshift", "cbview", "cbsize", "swapcover", "regread", "shortarr", "bitfield", "unionview", "localinit", "initview", "lp64", "stream", "byteorder", "padview", "rawoff", "rawgaps", "ptrwalk", "threadsites", "idxunder", "fmtargs", "view",
         "trunc", "imgaddr", "race", "blobstruct", "linkcheck", "overlay", "blobword", "handle", "stride", "evalorder", "fnptr",
         "hdr", "decl", "copy", "stack", "wordrec", "ptralloc", "protomatch", "rodata", "padptr", "numconv", "extsize", "twin",
         "textword", "deadcopy", "textobj", "gccall"]

# --- seeded triage of docs/PORTABLE_TYPES.md (applied to keys that are new to the baseline file) ---------------
# (tool, class regex, file regex, severity or None, verdict, reason)
_R130 = "666ade49 (r130): byteorder/evalorder/stack leftovers cleared with evidence"
SEEDS = [
    ("fnptr", ".", ".", None, "harmless", "f77bd6b4 (r150): fnptr_audit rows read by hand (sfd_mpv check_time, "
     "avload/fn_80070E1C sizes, scanf/strtold characters; 540 calls through relocation-filled tables unresolvable)"),
    ("rodata", ".", ".", None, "harmless", "f77bd6b4/1ec33e92 (r150): rodata_audit, no write-to-literal site left"),
    ("trunc", ".", ".", None, "harmless", "cae9ebf7 (r155): the whole tree's 36 trunc_audit rows triaged harmless"),
    ("handle", ".", ".", "low", "harmless", "666ade49 (r130): handle_audit's 500 low rows cleared"),
    ("stride", ".", r"^src/(?!rel/main_rel/)", None, "harmless",
     "666ade49 (r130): stride_audit outside main_rel (48 rows) cleared"),
    ("byteorder", r"^B-", ".", None, "harmless", _R130),
    ("evalorder", ".", ".", None, "harmless", _R130),
    ("stack", ".", ".", None, "harmless", _R130),
    ("view", ".", ".", None, "harmless", "a1646b47/ed783c3b (r120/r125): view_audit rows triaged (THPDec_draw.c and "
     "the listed classes false positives, real leftovers fixed)"),
    ("lp64", ".", r"^src/rel/", None, "harmless", "a1646b47 (r120): lp64_audit src/rel all cleared"),
    ("lp64", ".", r"^src/dol/", None, "known", "a1646b47 (r120): lp64_audit src/dol, 49 defects left on purpose or "
     "listed under Pending"),
    ("race", ".", ".", None, "known", "cae9ebf7 (r155): the 57 R-unlocked rows are the post-fix report of the race "
     "sweep (voice release/bank loads under OSDisableInterrupts, AX voice table and output ring cleared)"),
    ("extsize", r"^E-ptr$", ".", None, "harmless", "r240: extsize_audit E-ptr rows are base registers (a pointer formed past the "
     "declared size, no access seen)"),
    ("extsize", r"^E-widen$", ".", None, "harmless", "r240: extsize_audit E-widen rows are retail-exact views over a widened "
     "table, accessed within the declared size"),
    ("extsize", ".", ".", None, "known", "r240: extsize_audit remaining rows"),
    ("numconv", r"^N-(shift|div)$", ".", None, "harmless", "r225/r230: numconv_audit shifts and divisions read by hand: "
     "bit-index idioms bounded by the data, divisors never zero on valid data (a zero divisor with a negative "
     "dividend differs only on invalid input)"),
    ("numconv", r"^N-f2i$", ".", "med", "unproven", "r225/r230: numconv_audit float->int rows with an opaque source "
     "(u8 from a colour float, (s32) of a quotient): they differ from PowerPC only for NaN or a negative value; "
     "FZGX_F2S32 (include/fzgx_numconv.h) is the neutral spelling when a site is proven to see one"),
    ("numconv", ".", ".", None, "harmless", "r225/r230: numconv_audit remaining classes, bounded by the data"),
    ("linkcheck", r"^L-compile$", r"src/dol/av/mmu\.c$", None, "known", "r300: linkcheck: a source the port's GCC cannot compile (dol/av/mmu.c, "
     "line 92: the file is replaced by the port's own mmu, a known gap of the port side)"),
    ("linkcheck", r"^L-size$", ".", None, "known", "r300: linkcheck: -fcommon tentative definitions of different sizes (a code TU "
     "declares the retail slice, a data unit the whole object): ld keeps the largest, so no view reaches past the merged "
     "object; listed with the extsize rows until the declarations are unified"),
    ("deadcopy", r"^DC-SAFE$", ".", None, "known", "r300: deadcopy_audit SAFE: file-scope declarations nothing in the file "
     "references (dead copies of retail layouts), no effect on any object; removed by `deadcopy_audit.py --fix`"),
    ("rawgaps", r"^G-", ".", "low", "harmless", "r285: rawgaps_audit coincidence rows: a constant that is a DMA length, a "
     "coordinate or an id next to a record pointer, not a window over the record"),
    ("imgaddr", r"^I-", ".", "low", "harmless", "r265: imgaddr_audit coincidence rows (hardware sinks, mixed registers, a "
     "narrow store with no read-back as a pointer): no image address is read back through the narrow slot"),
    ("imgaddr", r"^[HT]-", ".", "low", "known", "r265: imgaddr_audit census rows (FZGX_MMU_HANDLE of statics in loops or "
     "indexed, OSCreateThread sites): a lower bound on the 64-entry handle table, reported for the port, not a defect "
     "of the game code"),
    ("ptrwalk", r"^B-memop$", r"src/rel/sel/sel\.c$", None, "known", "r300: ptrwalk_audit `likely`: sel.c fn_10_924C clears a "
     "`uptr buf[8]` with a literal 0x20 (4-byte entries); stays until the buffer becomes `u32 buf[8]` (M-135 lot)"),
    ("ptrwalk", r"^A-", ".", "low", "harmless", "r300: ptrwalk_audit coincidence rows (a cursor stepped by 4 over a word "
     "table, spelled through an FZGX_* accessor or a weak view): the table holds 32-bit words, not pointers"),
    ("threadsites", ".", ".", "low", "harmless", "r340: threadsites_audit coincidence rows: the table of the thread sites that are "
     "bounded by a flag or a thread-state test, run at init time only, or Resume/Cancel/Suspend an existing object"),
    ("fmtargs", r"^EXCESS$", ".", None, "harmless", "r310: fmtargs_audit EXCESS: more arguments than conversions, harmless "
     "(the extra arguments are never read)"),
    ("textword", r"^[WA]$", r"_regional\.c$", None, "known", "r300: textword_audit source rows of a PAL/JP fragment: retail "
     "pool byte tables (`fzgx-allow: A1 retail pool bytes`); the fragment is not a host object (textobj skips "
     "*_regional.c), the USA twin's rows are the harmless ones"),
    ("textword", r"^[WA]$", ".", None, "harmless", "r300: textword_audit source rows read by hand: W = retail pool byte "
     "tables (fzgx_pool_* primers under .fzgxpool, `fzgx-allow: A1 retail pool bytes`) or a table compared numerically "
     "(dvd.c), A = a name heuristic on a packet word array; `textword_audit.py --objects --from-source` finds no "
     "reversed baseline string in any host object of the flagged files"),
    ("textobj", r"^O$", ".", "low", "known", "r300: textword_audit --objects: a `dead` reversed text table (no "
     "relocation reaches it): harmless today, one table rewire away from showing up"),
    ("gccall", ".", ".", None, "known", "cae9ebf7 (r155): files failing under the port's GCC flags are "
     "port-replaced, a disc asset or PAL/JP-only"),
    ("padptr", "^P-mismatch$", r"font_regional\.c$", None, "harmless",
     "r215: font.c defines lbl_1_bss_4B9CC as the FontState itself (host layout, unk_54 a pointer at 0x58); globals.h's "
     "Obj_1_bss_4B9CC is only the retail-layout declaration the PAL/JP copy sees"),
    ("padptr", ".", ".", None, "known", "r215: padptr_audit lead whose real record could not be resolved (a pointer "
     "member behind a pad view, sampled: fn_12_24A88_MovieObject carries its host offsets, sfd_lib.c); not read "
     "site by site"),
    ("twin", r"^T-(marker-missing|marker-fewer|alias-missing|host-conditional)$", ".", None, "known",
     "r215: twin_audit marker rows: the USA twin names a host adaptation or header type the PAL/JP copy spells "
     "differently (header macros of the `#define X globals_h_X` form and alias macros are not followed) or "
     "lacks; the left files are the dedicated PAL/JP round of the r185/twin row"),
    ("twin", r"^T-proto-differs$", ".", None, "known",
     "r215: twin_audit prototype rows: the regional copy keeps its own extern prototype (M-055 shape, "
     "PAL/JP-only objects; same host layout), listed with the r185/twin leftovers"),
    ("twin", r"^T-(type-differs|field-type)$", ".", None, "known",
     "r215: twin_audit type rows: retail-shape declarations or `#define X globals_h_X` redirections of the PAL/JP "
     "copy against the USA twin's host types; left with the r185/twin leftovers"),
]


def seed_for(tool, f):
    if f["sev"] == "info":
        return "info", "informational row of the tool itself (not a defect)"
    for t, cre, fre, sev, verdict, reason in SEEDS:
        if t == tool and re.search(cre, f["cls"]) and re.search(fre, f["file"]) and (sev is None or sev == f["sev"]):
            return verdict, reason
    if f["sev"] == "info":
        return "info", "informational row of the tool itself (not a defect)"
    return "untriaged", "untriaged"


# --- running ------------------------------------------------------------------------------------------------

def stamp(tops):
    h = hashlib.sha1()
    for top in tops:
        for dp, dn, fn in os.walk(ROOT / top):
            dn.sort()
            for f in sorted(fn):
                if f.endswith((".c", ".h", ".json", ".py", ".sh")):
                    st = os.stat(os.path.join(dp, f))
                    h.update(f"{os.path.join(dp, f)} {st.st_mtime_ns} {st.st_size}\n".encode())
    return h.hexdigest()


def regional_flag(name):
    return ["--regional"] if name in REGIONAL and "--no-regional" not in sys.argv else []


def expand_regional(files, name):
    """`files` with every `*_regional.c` replaced by the fragment units cut from it (both regions, a text both compile once;
    tools/portable/regunits.py): a regional file is not one compilable file, so the audits that take files must be given
    its units (a row of a unit names the `*_regional.c`, `_clang.rel`). Other files are kept."""
    reg = [f for f in files if f.endswith("_regional.c")]
    if not reg or name not in REGIONAL:
        return list(files)
    sys.path.insert(0, str(PORT))
    import regunits
    tus = set(reg)
    units = [u for v in ("GFZP01", "GFZJ01") for u in regunits.all_units(v) if regunits.unit_tu(u) in tus]
    return [f for f in files if f not in tus] + regunits.dedupe_units(units)


def run_tool(name, jobs, files, cache_dir, use_cache, fp, from_dir=None):
    script, extra, adapter, _fast = TOOLS[name]
    t0 = time.time()
    res = {"tool": name, "ok": False, "findings": [], "secs": 0.0, "cached": False, "error": ""}
    if from_dir:
        sfx = [".out.log", ".log"] if script.endswith(".sh") else [".out.json", ".json"]
        raw = next((Path(from_dir) / (name + x) for x in sfx if (Path(from_dir) / (name + x)).exists()),
                   Path(from_dir) / (name + sfx[0]))
        try:
            text = raw.read_text()
            res.update(ok=True, cached=True, findings=adapter(text if script.endswith(".sh") else json.loads(text)))
        except Exception as e:  # noqa: BLE001
            res["error"] = f"--from-dir {raw}: {type(e).__name__}: {e}"
        return res
    cache = cache_dir / f"{name}.json"
    if use_cache and not files and cache.exists():
        try:
            c = json.loads(cache.read_text())
            if c.get("fp") == fp:
                res.update(ok=True, cached=True, findings=c["findings"])
                return res
        except (OSError, ValueError, KeyError):
            pass
    cache_dir.mkdir(parents=True, exist_ok=True)
    tag = "files" if files else "out"   # a --files run must not overwrite the whole-tree raw output
    out = cache_dir / f"{name}.{tag}.json"
    out.unlink(missing_ok=True)
    path = str(PORT / script)
    if script.endswith(".sh"):
        cmd = ["bash", path, "-j", str(jobs)] + extra
    else:
        cmd = [sys.executable, path] + ([] if name in NO_JOBS else ["--jobs", str(jobs)]) + ["--json", str(out)] + extra
    # a --files run names its files: the units of a *_regional.c replace it, `--regional` (the whole tree) is not needed
    cmd += expand_regional(files, name) if files else regional_flag(name)
    try:
        env = dict(os.environ)
        env["PYTHONHASHSEED"] = "0"     # set iteration order: trunc_audit's output varied from run to run
        if "--no-scan-cache" in sys.argv:
            env["FZGX_SCAN_CACHE"] = "0"
        p = subprocess.run(cmd, capture_output=True, text=True, errors="replace", cwd=ROOT, env=env)
    except OSError as e:
        res["error"] = f"cannot start: {e}"
        res["secs"] = time.time() - t0
        return res
    res["secs"] = time.time() - t0
    tail = "\n".join((p.stderr or "").strip().splitlines()[-12:])
    if script.endswith(".sh"):
        text = p.stdout + p.stderr
        m = re.search(r"gccall: (\d+) files, (\d+) failing", text)
        if not m or int(m.group(1)) == 0:
            res["error"] = f"no 'gccall: N files, F failing' line (rc {p.returncode})\n{tail}"
            return res
        data = text
        (cache_dir / f"{name}.{tag}.log").write_text(text)
    else:
        if p.returncode not in OK_RC.get(name, (0,)) or "Traceback (most recent call last)" in (p.stderr or ""):
            res["error"] = f"exit status {p.returncode}\n{tail}"
            return res
        try:
            data = json.loads(out.read_text())
        except (OSError, ValueError) as e:
            res["error"] = f"no readable JSON output ({e})\n{tail}"
            return res
    try:
        rows = adapter(data)
    except Exception as e:  # noqa: BLE001 - a schema change must be a failure, not a silent zero
        res["error"] = f"cannot read the tool's rows: {type(e).__name__}: {e}"
        return res
    res.update(ok=True, findings=rows)
    if not files and use_cache:
        cache.write_text(json.dumps({"fp": fp, "findings": rows}))
    return res


def key_of(tool, f):
    return "|".join((tool, f["cls"], f["file"], f["fn"], f["msg"]))


def load_baseline():
    if not BASELINE.exists():
        return {}
    return json.loads(BASELINE.read_text()).get("keys", {})


def tool_of(key):
    return key.split("|", 1)[0]


def file_of(key):
    p = key.split("|")
    return p[2] if len(p) > 2 else ""


def print_summary(results, current, baseline, files):
    print(f"{'tool':10} {'class':14} {'total':>6} {'new':>5} {'known':>6} {'fixed':>6} {'time':>7}")
    for r in results:
        tool = r["tool"]
        if not r["ok"]:
            print(f"{tool:10} {'FAILED':14} {'-':>6} {'-':>5} {'-':>6} {'-':>6} {r['secs']:6.0f}s")
            continue
        cur = {k for k in current if tool_of(k) == tool}
        base = {k for k in baseline if tool_of(k) == tool and (not files or file_of(k) in files)}
        classes = sorted({k.split("|")[1] for k in cur | base})
        for i, c in enumerate(classes or ["-"]):
            ck = {k for k in cur if k.split("|")[1] == c}
            bk = {k for k in base if k.split("|")[1] == c}
            fixed = 0 if files else len(bk - ck)
            t = "cached" if r["cached"] else f"{r['secs']:.0f}s"
            print(f"{tool if i == 0 else '':10} {c:14} {len(ck):6} {len(ck - bk):5} {len(ck & bk):6} {fixed:6} "
                  f"{t if i == 0 else '':>7}")


def main(argv):
    if "-h" in argv or "--help" in argv:
        print(__doc__)
        return 0

    def opt(name, default=None):
        return argv[argv.index(name) + 1] if name in argv else default

    only = [t for t in (opt("--only") or "").split(",") if t]
    for t in only:
        if t not in TOOLS:
            print(f"auditall: unknown tool {t!r} (tools: {' '.join(TOOLS)})", file=sys.stderr)
            return 2
    jobs_total = int(opt("--jobs", 8))
    par = max(1, int(opt("--parallel", 3)))
    per = max(1, jobs_total // par)
    use_cache = "--no-cache" not in argv
    cache_dir = Path(opt("--cache-dir", str(CACHE_DIR)))
    files = []
    if "--files" in argv:
        i = argv.index("--files") + 1
        while i < len(argv) and not argv[i].startswith("--"):
            files.append(argv[i])
            i += 1
        files = [f for f in files if f.startswith("src/") and f.endswith(".c") and (ROOT / f).exists()]
    try:
        os.nice(15)
    except OSError:
        pass
    names = [t for t in ORDER if (not only or t in only)]
    if "--files" in argv:
        names = [t for t in names if TOOLS[t][3] == "pos"]
        if not names or not files:
            print("auditall: --files: nothing to run (no src .c file, or no audit narrows to files)")
            return 0
    baseline = load_baseline()
    fp = {}
    if use_cache and not files:
        base = stamp(("src", "include", "config"))
        for t in names:
            extra = [PORT / TOOLS[t][0], PORT / "_clang.py", PORT / "auditall.py", PORT / "portflags.py", PORT / "portflags.json"] + [PORT / x for x in DEPS.get(t, [])]
            if t == "gccall":
                extra += [PORT / "gccone.sh", PORT / "regunits.py"]
            pstamp = ""
            port = os.environ.get("FZGX_PORT") or str(ROOT / ".fzgx/portable/port")
            if t == "libembed":   # parses with the port checkout's compat headers: they are part of its input
                pstamp = stamp((f"{port}/src/compat", f"{port}/build/probe/include"))
            elif t == "linkcheck":   # its own cache is keyed by the files the compile read: not by the port's sources
                mk = Path(port) / "Makefile"     # (the NX_SRC lists build the whitelist of what the port provides)
                pstamp = stamp((f"{port}/src",)) + (f"{mk.stat().st_mtime_ns}{mk.stat().st_size}" if mk.exists() else "")
            if t in REGIONAL:       # the on/off state is part of the fingerprint: `--no-regional` must not read a regional cache
                extra += [PORT / "regunits.py"]
                pstamp += "regional" if regional_flag(t) else "no-regional"
            fp[t] = hashlib.sha1((base + pstamp + "".join(f"{e.stat().st_mtime_ns}{e.stat().st_size}" for e in extra
                                                 if e.exists())).encode()).hexdigest()
    t0 = time.time()
    with ThreadPoolExecutor(max_workers=par) as ex:
        results = list(ex.map(lambda n: run_tool(n, per, files, cache_dir, use_cache, fp.get(n), opt("--from-dir")), names))
    wall = time.time() - t0

    current, failed = {}, []
    for r in results:
        if not r["ok"]:
            failed.append(r)
            continue
        for f in r["findings"]:
            current.setdefault(key_of(r["tool"], f), f)
        nb = sum(1 for k in baseline if tool_of(k) == r["tool"])
        if not files and not r["findings"] and nb >= 5:
            r["ok"] = False
            r["error"] = f"returned 0 rows while the baseline holds {nb} keys of this tool: treated as a crash"
            failed.append(r)

    for r in failed:
        print(f"AUDIT FAILED: {r['tool']}: {r['error']}", file=sys.stderr)

    if "--write-baseline" in argv:
        if failed:
            print("auditall: baseline not written (an audit failed)", file=sys.stderr)
            return 2
        ran = {r["tool"] for r in results}
        keys = {k: v for k, v in baseline.items() if tool_of(k) not in ran}
        extra = json.loads(Path(opt("--seed-file")).read_text()) if opt("--seed-file") else {}
        over = json.loads(Path(opt("--override-file")).read_text()) if opt("--override-file") else {}
        for k, f in current.items():
            old = baseline.get(k)
            if k in over:   # re-triage of a key already judged (e.g. "seen-before")
                keys[k] = {"sev": f["sev"], "verdict": over[k][0], "reason": over[k][1]}
                continue
            if old and old.get("verdict") != "untriaged":
                keys[k] = {**old, "sev": f["sev"]}
                continue
            v, why = seed_for(tool_of(k), f)
            if v == "untriaged" and k in extra:
                v, why = extra[k]
            keys[k] = {"sev": f["sev"], "verdict": v, "reason": why}
        BASELINE.parent.mkdir(parents=True, exist_ok=True)
        body = ",\n".join(f" {json.dumps(k)}: {json.dumps(v, sort_keys=True)}" for k, v in sorted(keys.items()))
        BASELINE.write_text('{"about": "tools/portable/auditall.py baseline: triaged findings '
                            '(key = tool|class|file|function|message)",\n"keys": {\n' + body + "\n}}\n")
        nu = sum(1 for v in keys.values() if v["verdict"] == "untriaged")
        print(f"auditall: baseline written: {len(keys)} keys ({nu} untriaged)")
        print_summary(results, current, keys, files)
        return 0

    new, newlow = [], 0
    for k, f in current.items():
        if k not in baseline:
            if SEV[f["sev"]] >= GATE:
                new.append((k, f))
            else:
                newlow += 1
    ran = {r["tool"] for r in results if r["ok"]}
    fixed = [k for k in baseline if tool_of(k) in ran and k not in current and not files]
    if "--list-untriaged" in argv:
        for k, v in sorted(baseline.items()):
            if v.get("verdict") == "untriaged" and (not only or tool_of(k) in only):
                print(f"[{v['sev']}] {k}")
    if new:
        print(f"NEW findings ({len(new)}, severity med or higher, not in the baseline):")
        for k, f in sorted(new, key=lambda x: (-SEV[x[1]["sev"]], x[0])):
            print(f"  [{f['sev']}] {f['cls']} {f['file']}:{f['line']} {f['fn']}: {f['msg']}")
    if fixed:
        print(f"{len(fixed)} baseline key(s) no longer reported (fixed: refresh with --write-baseline), first ones:")
        for k in fixed[:10]:
            print(f"  {k}")
    print_summary(results, current, baseline, files)
    if newlow:
        print(f"({newlow} new finding(s) below severity med not shown)")
    if "--json" in argv:
        Path(opt("--json")).write_text(json.dumps({
            "wall": wall, "failed": [r["tool"] for r in failed], "new": [k for k, _ in new], "fixed": fixed,
            "tools": {r["tool"]: {"ok": r["ok"], "secs": round(r["secs"], 1), "cached": r["cached"],
                                  "rows": len(r["findings"])} for r in results},
            "findings": current}, indent=1))
    print(f"auditall: {'FAIL' if failed else ('NEW' if new else 'OK')}  ({wall:.0f}s, {len(names)} audit(s), "
          f"{len(current)} keys, {len(new)} new, {len(fixed)} fixed, {len(failed)} failed)")
    return 2 if failed else (1 if new else 0)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
