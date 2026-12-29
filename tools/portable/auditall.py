#!/usr/bin/env python3
"""Runs every portability audit of tools/portable/ over the whole tree and compares it with a triaged baseline.

  python3 tools/portable/auditall.py [--check] [--only TOOL[,TOOL]] [--jobs N] [--parallel P] [--json OUT]
                                     [--files F.c ...] [--since REV] [--no-cache] [--no-scan-cache] [--no-slots] [--no-regional] [--cache-dir DIR]
                                     [--from-dir DIR] [--seed-file F.json] [--list-untriaged [--match RE]] [--timeout SECS]
  python3 tools/portable/auditall.py --wiring                          (no audit is run: the audit table against tools/portable/)
  python3 tools/portable/auditall.py --triage-untriaged REASON [--verdict harmless|known|seen-before|unproven] [--match RE] [--dry-run] [--only ...]
  python3 tools/portable/auditall.py --write-baseline [--only ...]      (rewrites state/portable/audit_baseline.json)
  python3 tools/portable/auditall.py --migrate-baseline [--baseline F.json] [--migration-out T.json]   (no audit is run)
  python3 tools/portable/auditall.py [--check|--write-baseline] --migrate-keys T.json [--baseline F.json] [--key-digits N]
  python3 tools/portable/auditall.py [--check|--write-baseline|--migrate-baseline] --rename OLD:NEW[,NEW2] [--rename ...] [--auto-rename]

Run it from the repository root. Audits (TOOL names): stack stride evalorder overlay handle byteorder view copy
decl hdr race rodata fnptr trunc lp64 blobword wordrec padview ptralloc rawoff blobstruct libembed localinit padptr
numconv extsize twin deadcopy protomatch rawgaps ptrwalk fmtargs idxunder threadsites regread heapbudget leakpair fpfuse staleobj viewshift cbview cbsize cbslot gxstore poolcap shortarr swapcover bitfield unionview initview textword textobj imgaddr stream ctxview sibview rawaddr rawbase shadowpad ownerwide slotwalk idxext namedoff aliasarm uidx sentinel f64view nullres tblextent flagbits (the `*_audit.py`
scripts, each started with `--json`), gccsweep (`gccsweep.py`: the port's GCC warnings of every source, ranked; high/med rows and the rows
triaged in `gccsweep_triage.json`, r760), linkcheck (`linkcheck.py`: the host link of the port's objects, without linking;
its fingerprint also covers the port checkout's src/ and Makefile) and gccall (`gccall.sh`: the port's GCC on every
source). textword is textword_audit.py's source mode (W/A rows), textobj its `--objects --from-source` mode (O rows:
a string of the MWCC baseline reversed in a host object). sibview (class 44, r700: two sibling views of one object that overlap on the host and not on retail,
`sibview_triage.json`) and rawaddr (class 46: a GameCube address folded from a constant expression and used as a pointer; HIGH/MED
rows only, the INFO rows are listed by the tool itself) were wired in r710; rawbase (class 47, M-148: a raw offset >= 0x20 over a base
expression nobody types; an open row is `med`, a row closed in `rawbase_triage.json` is `info`, class R-base-closed) in r720. slotwalk (class 45, M-147: a record walked as an array of pointer-wide slots whose host layout does not tile them; proved high, likely med, weak/triaged info) and idxext (class 49, M-149: a small literal that reaches the index of a smaller table; proved high, likely med, guarded/sentinel/triaged info) in r740. aliasarm (class 52, M-154, r770: the two arms of an `#ifdef __MWERKS__` pair that name one retail object, a host `#define`/extern against the MWCC arm's table or storage: another address, other content, another member on LP64, another element type; proved high, likely med, triaged info; scaffold/unused/weak/extent/decl rows are the tool's own `--all` listing) in r770.
uidx (class 53, M-155: a 32-bit unsigned index that receives a negative value; a negative literal or a signed expression reaching an unsigned index node is high, the same through a member/global or inside `+ -` arithmetic is med, a node the function tests / a row of `uidx_triage.json` is info) in r770. alloczero (class 69), ptrmask (class 68), partinit (class 67), versionsize (M-168, `--scope all --retail`) and palextent (M-168) were wired in r19: their adapters mark a row of the tool's triage file `info` and `(triaged)` in the key message, so that removing the entry makes the row a NEW key (the baseline compares keys, not severities); narrow, padcopy, fallbackdiff and usalabel (wired in r18) do the same since r900. deadcopy keeps one key per file for its SAFE rows (the
dead groups are thousands). stream and ctxview are judged by their own triage files too (portcheck --audits all
reads them through tools/portable/portaudits.py, with portcheck_known.json for their `likely` rows); their adapters
live here. Nothing is edited. The subprocesses run at `nice 15`.

Every row of every audit becomes a finding with a stable key
`tool|class|file|function|message`, the message without line numbers (`file.c:123` -> `file.c`, `line 12`
dropped), plus a severity (info < low < med < high; each tool's own rank/verdict/conf/sev mapped onto it).
Rows that differ only by line number or by how many sites share a key collapse into one key.

KEY STABILITY (r610). The key names WHAT is wrong and WHERE; it must not change when something else in the tree changes.
A message carries the finding (the object, the type pair, the offset of the access, the literal at the site) and often a
WITNESS: another file or function the tool followed to prove it (`mmu_arg at src/.../screen_effect_b.c, 4 hops`, `[def
src/...]`, `filled by f src/...c (chain, 1 call(s) deep)`), a count (`107 indirect calls`, `5 cast(s)`, `[table 96]`), a size
derived from a layout (`(266592)`, `(0x5dc/0x600)`) or a candidate list (`rare 5736 memset 8 x T (PPC .., host ..)`). Those
change when ANOTHER file changes, the key then changes with the finding unchanged, the check cries "1 new, 1 fixed" and the
verdict is lost. So the message of the key is `stable_msg(tool, class, msg)` (KEY_RULES below: tool, class, regex,
replacement; applied in order, idempotent); the full text stays in the finding (`msg`) and is the detail line printed for a
NEW row and kept in `--json`. A new audit, or a new message form, adds its rule in the same patch.
  * The baseline is read through the same function (`load_baseline`): a key written with an older rule set is canonicalised
    when it is loaded (verdict/reason kept, several old keys that become one merge to the most cautious verdict), so a
    rule change never loses a triage; the file itself is rewritten by --write-baseline or --migrate-baseline.
  * --migrate-baseline: rewrites the baseline with canonical keys without running any audit; --migration-out T.json writes the
    table {old key: new key} (+ the merges). --migrate-keys T.json applies such a table first (an explicit rename that a
    rule cannot express), with --check (dry run: nothing is written) or --write-baseline. --baseline F.json reads/writes a
    copy of the baseline file (tests).
  * --rename OLD:NEW[,NEW2] (repeatable): a TU file was renamed or cut. The keys of OLD are re-filed under the file that holds their
    function now (the same table --migrate-keys takes, built from the files on disk: tools/portable/_rekey.py), so the move is not
    a "fixed" and a NEW row and the verdicts follow; with --migrate-baseline it rewrites the file without running an audit. Keys
    it cannot place are listed (AMBIG) and stay. --auto-rename (with a run): after the audits, a baseline key that is gone and a
    new key that differ only by their file field are paired (unique pair, and the function now sits in the new file or the old
    file is gone): the rename nobody declared (the TUs that rel_hoist/tu_split_file cut). It prints every pair it applied.
  * Guard: a key (current rows, whole tree) whose message still holds a path `src/` `include/` ..., a count word (`N hops`,
    `N sites`, `N cast(s)` ...) or a decimal number of KEY_DIGITS (default 4, --key-digits N) digits or more outside `[ ]` is
    reported as `UNSTABLE KEY` and makes the run exit 1, unless KEY_GUARD_OK names the (tool, class, kind) with its reason
    (cross-file findings name both files by nature; the literal of a call site is its identity). In `--files` mode the
    guard only prints. Fix: a rule in KEY_RULES (then `--migrate-baseline`), not an exception.

--check (default) exits 1 when a finding of severity med or higher is not in the baseline and prints only
  those new rows (a new row of a lower severity is counted, not printed); it also lists baseline keys that no
  longer appear ("fixed": drop them with --write-baseline).
A run that spans an edit of src/ include/ config/ (its content stamp before the audits differs from the one after) describes no tree: it prints
`TREE CHANGED DURING THE RUN`, ends `auditall: MOVED` with exit status 2 and refuses --write-baseline and --triage-untriaged (r820; twice in r810 a
baseline was written from rows of a tree that moved under the run). `--json` holds `tree_moved`.
--write-baseline stores the current keys (sorted, with `sev`, `verdict`, `reason`) in
  state/portable/audit_baseline.json. A key already in the file keeps its verdict/reason; a new key gets the
  seeded triage of docs/PORTABLE_TYPES.md (SEEDS below: tool/class/file patterns -> verdict + reason, each
  naming the round that recorded it), "info" for a row the tool itself calls informational, or the reason
  "untriaged". With --only, the keys of the other tools are kept.
--list-untriaged prints the rows that are untriaged NOW: every current row (any severity: the check prints only med and
  higher) that is not in the baseline, or is there as "untriaged", and that no SEEDS rule or --seed-file entry judges; i.e. exactly
  the rows `--write-baseline` would write as "untriaged". Each row: `[sev] key` then the tool, class, file:line, function and the
  full message. `--match RE` keeps the keys that match RE (re.search), `--only` the tools; `--json OUT` also holds them under
  "untriaged" (key, tool, cls, file, line, fn, sev, msg, reason, in_baseline). Nothing is written.
--triage-untriaged REASON: writes those rows (same selection, `--match`, `--only`) into the baseline as
  {"sev", "verdict" (`--verdict`, default harmless), "reason": REASON}: the existing compact one-key-per-line format, every other key
  as it is (no fixed key dropped, nothing re-seeded: unlike --write-baseline it never reads a verdict twice). `--dry-run` only
  prints the keys. Refused with --files/--since and after a failed audit. Read the rows with --list-untriaged first: the reason is
  the proof, a verdict without one is what the baseline exists to prevent.

An audit that fails is a FAILURE, never zero findings: a non-zero exit status, a Python traceback on its
stderr, a missing/unreadable/wrongly shaped JSON, or zero rows where the baseline holds five or more keys of
that tool. Any failure makes the exit status 2 (it wins over 1) and prints the failing tool's stderr tail.
TIME LIMIT (r720). Each audit runs in a process group of its own with a limit: TIMEOUT_FACTOR (3) times the longer of its last warm and
last cold run in <cache-dir>/timings.json, at least TIMEOUT_MIN (30 min); an audit with no cold time on record gets 4 h or 3 times the
longest audit. `--timeout SECS` (or $FZGX_AUDITALL_TIMEOUT) replaces every limit (0: none). When one is exceeded the audit is stopped
(the files its processes hold, from /proc, and the Python stacks printed by faulthandler on SIGABRT, are named in `AUDIT TIMEOUT: tool: ...`;
then SIGKILL to the whole group: its workers and compilers go too) and the run ends with exit status 3, which wins over 1 and 2.
The audits are no longer in the terminal's process group: auditall kills them itself on SIGINT/SIGTERM/SIGHUP.
A derived limit (not `--timeout`) is a limit on an audit that makes no progress since r800 (the r790 cold run was killed at 3 times a cold time recorded on a
quieter machine while it was still filling the parse cache): past it, an audit whose stats file (FZGX_SCAN_STATS, one `done` line per file parsed and extracted
by `_clang.scan`/`job_cached`) was written within the last STALL_LIMIT (900) seconds keeps running, up to TIMEOUT_HARD (8 h) in all; one that writes no such line is
stopped at the limit as before.
WIRING (r720). Every `tools/portable/*_audit.py` is in TOOLS or in NOT_WIRED with the reason it is not; TOOLS and ORDER name the same
audits; DEPS files exist and hold the triage file the audit's own script names. `--wiring` runs only this check (exit 1 on a problem);
every run without --files prints the problems first as `WIRING ...` and ends `auditall: WIRING` with exit status 1.
Since r730 the check also follows the CODE of each audit (tools/portable/_reads.py: the module-level code of the script and of the siblings it
imports, then the functions they reach by name, the `__main__` block of the script itself only): a `*.json`/`*.py`/`*.sh` of tools/portable
that this code names (a triage file of a sibling, a script started with subprocess and what that reads) must be in the closure of the script, in DEPS or in READS_OK,
or editing it would not run the audit again. A sibling's own triage default (`HERE / "viewshift_triage.json"` under its `__main__`) is not reached by an audit
that only imports a helper of it: measured on HEAD, the six audits suspected of the hole (threadsites, leakpair, staleobj, cbview, cbsize, sibview) hold what they read.
Results are cached per tool in .fzgx/portable/auditall_cache/ (`<tool>.json`: fingerprint, the audit's raw output, the rows).
The fingerprint (tool_fp) is the sha1 of the CONTENT of src/ include/ config/ (a checkout, a rebuild of build/include or a
`touch` no longer invalidates anything: it used to be their mtimes), of the audit's script and of the sibling modules it imports
(tools/portable/_digest.py: the parsed code, so a comment, a docstring or the `__main__` block of an imported module does not
count), of its DEPS (triage files...), of the shared flags, and for the audits that parse C of the port checkout's compat headers
(`-include`d by every parse). auditall.py itself is NOT in it: when only auditall.py changed (an adapter, SEEDS, key
normalisation: `adapter_fp`), the cached raw output is read again by the adapters and no audit runs. `--no-cache` forces a run of
every audit (their per-file results below are still used; `--no-scan-cache` switches those off too).
Below that, the audits keep the result of each parsed file in .fzgx/portable/scan_cache/ (tools/portable/_clang.py:
`scan(cache=True)`, `job_cached`), valid while everything the parse read has the same CONTENT (the (mtime, size) of each file is the
fast path, a sha1 stored in the entry the fallback; an entry valid by content only is refreshed), and the scripts (the same
digests), the flags and the command line are unchanged: a run after a small change re-parses only the files that include what
changed, and one that rewrote a header with the same text re-parses nothing. After the table, "parse cache" lists for every audit
how many files it had to parse again and why (scripts/flags changed, no entry, which changed file: `include/x.h x120`): the
first thing to read when a run is slow. Cost: a cold run parses and analyses the ~3,900 sources once per audit (the analysis in
Python, not libclang, takes most of the time; cbview and cbsize parse every file twice, ~30 min each cold at 2 workers).
Scheduling: every parser process (`scan`, `job_cached`, the pools of decl/hdr/regread) takes one of --jobs N (default 8) machine-wide
CPU slots (flock files in <cache-dir>/slots, `_clang.cpu_slot`) for the length of a file, and each such audit gets N workers: the
--parallel P (default 3) audits running at once share the N slots, and the last audit of a run is no longer left alone on N/P
workers. The audits start longest first, from the cold times kept in <cache-dir>/timings.json (never timed: first, in ORDER's order).
`--no-slots` restores N/P workers per audit (shortarr and swapcover, which compile with GCC in --jobs threads after parsing, keep them). gccall (GCC, not parsers) gets N/2 compiles.

--since REV: run only the audits whose inputs changed since revision REV (`git diff --name-only REV` plus the untracked files; tool_inputs):
a changed docs/, *.md, baseline, tests/ or other tools/ directory touches none; a change to the script of an audit, to a module it imports,
to its DEPS or to the shared flags touches those audits; a change to src/, include/, config/, state/, auditall.py or any other path
touches every audit (they all read the tree), so the option pays for a tools-only or docs-only change on a cold or partial cache; the skipped
audits are listed and their keys are neither new nor fixed. It sees only this repository's git: a change of the port checkout (compat
headers, flags) or of build/ is invisible to it. It trusts that REV passed a full --check: that is the integrator's last gate; a revision older than 31 days (FULL_EVERY_DAYS) runs everything, and a full `--check` (no --since) stays the reference. Not with
--write-baseline.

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
import collections
import hashlib
import json
import os
import re
import resource
import signal
import subprocess
import sys
import threading
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path.cwd().resolve()
BASELINE = ROOT / "state/portable/audit_baseline.json"
CACHE_DIR = ROOT / ".fzgx/portable/auditall_cache"
PORT = ROOT / "tools/portable"
sys.path.insert(0, str(Path(__file__).resolve().parent))
import _digest  # noqa: E402  (stdlib only: what an audit's cached result depends on)
import _reads  # noqa: E402  (stdlib only: which files of tools/portable an audit's code reaches, for --wiring)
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


# --- stable key messages (r610) -------------------------------------------------------------------------------
_PATH = r"(?:src|include)/[\w./+-]+?\.[ch]\b"
_HEX = r"0x[0-9A-Fa-f]+"
# (tools `|`-separated or `*`, class regex, pattern, replacement): what each rule removes is a witness (another file or
# function the tool followed), a count, or a size/offset derived from a layout elsewhere; what stays names the finding.
KEY_RULES = [
    # clang spells an anonymous type with the file that defines it
    ("*", r".", r"\((unnamed|anonymous)((?: struct| union)?) at [^)]*\)", r"(\1\2)"),
    # handle: the MMU witness (file, hops), the number of indirect calls, the list of every declaration of a global
    ("handle", r"^H-viewptr$", r"\s*\(mmu_[^)]*\)", ""),
    ("handle", r"^H-hook$", r"\b\d+ indirect calls", "indirect calls"),
    ("handle", r"^H-mixed$", r"declared as \[.*?(?:\]|$)", "declared as mixed types"),
    # byteorder / stream: the file that defines the object, the file of the filler, the flow chain across calls
    ("byteorder", r"^B-", r"\s*\[def [^\]]*\]", ""),
    ("byteorder|stream", r"^(?:D-file|S-likely)$", r"\b((?:filled by|from) [\w$]+) " + _PATH, r"\1"),
    ("byteorder|stream", r"^(?:D-file|S-likely)$", r"\s*\([^()]*call\(s\) deep[^()]*\)", ""),
    # declared/defined sizes and the paths of the use sites (the type names carry the finding)
    ("decl|hdr|extsize", r".", r"(?<=\S) \(\d+\)", ""),
    ("hdr", r"^H-(?:blob|small)$", r"declared \d+ bytes on LP64, defined \d+ \(PowerPC \d+/\d+\)", "size differs on LP64"),
    ("extsize", r"^E-ptr$", r"\s*\(" + _PATH + r"\)", ""),
    ("extsize", r"^E-ptr$", r"\bof \d+ declared bytes", "of the declared bytes"),
    ("extsize", r"^E-ptr$", r"; the definition has only \d+$", "; the definition is smaller"),
    # view / lp64: sizes of both layouts, the definition's path, the list of leaves
    ("view", r"^V-", r"\s*\(" + _HEX + "/" + _HEX + r"\)", ""),
    ("view", r"^V-(?:param|decl)$", r"\s*\(" + _PATH + r"\)", ""),
    ("view", r"^V-(?:param|cast|decl)$", r"(?<=`): (?:same PowerPC|\d+ ).*$", ""),
    ("view", r"^V-decl$", r"\bat " + _PATH, "at its definition"),
    ("lp64", r"^(?:A|I|A-view|C-infer)$", r"\s*\(" + _HEX + r" bytes PowerPC, " + _HEX + r" LP64\)", ""),
    ("lp64", r"^C-infer$", r"\s*\(" + _HEX + r" PowerPC, " + _HEX + r" LP64\)", ""),
    ("lp64", r"^A-view$", r"\s*\(" + _HEX + "/" + _HEX + r"\)(?: \(PowerPC/LP64 sizes\))?", ""),
    ("lp64", r"^A-view$", r"; \d+ field\(s\) at the same PowerPC offset differ on LP64:.*$", ""),
    ("lp64", r"^(?:A|I)$", r", at " + _HEX + r" on LP64", ""),
    ("lp64", r"^X-retail$", r"; lands on .*$", ""),
    # a C definition that is not retail-sized (the host maps a neighbour into its tail): both sizes and the reached extent move with the layout
    ("lp64", r"^X-retail$", r"C definition " + _HEX + "/" + _HEX + r" bytes \(PowerPC/AArch64, [^)]*\)", "C definition (sizes)"),
    ("lp64", r"^X-retail$", r"\breaches " + _HEX + "/" + _HEX, "reaches"),
    # the same for X-lp64 (a PAL copy defines the object: its path, the reached extent and the number of accesses are witnesses)
    ("lp64", r"^X-lp64$", r"C definition " + _HEX + "/" + _HEX + r" bytes \([^)]*\)", "C definition (sizes)"),
    ("lp64", r"^X-lp64$", r"\breaches " + _HEX + "/" + _HEX, "reaches"),
    ("lp64", r"^X-lp64$", r";\s*\d+ accesses?\b.*$", ""),
    # the same for X-def (the copy of a retail-sized object in a PAL fragment: path, sizes, reached extent and number of accesses move with the copy)
    ("lp64", r"^X-def$", r"C definition " + _HEX + "/" + _HEX + r" bytes \([^)]*\)", "C definition (sizes)"),
    ("lp64", r"^X-def$", r"\breaches " + _HEX + "/" + _HEX, "reaches"),
    ("lp64", r"^X-def$", r";\s*\d+ accesses?\b.*$", ""),
    # P-decl: the file that defines the function is the witness (a PAL copy of the definition moves it); the function and both types name the finding
    ("lp64", r"^P-decl$", r"\bits definition at " + _PATH + ":", "its definition:"),
    ("lp64", r"^P-float$", r"\s*\(" + _PATH + r"\)", ""),                      # the file of the definition
    ("lp64", r"^P-float$", r"\bat " + _PATH, "at the caller"),
    # overlay: both definitions are the finding (paths kept); sizes and counts are not
    ("overlay", r"^O-decl$", r"\s*\(LP64 " + _HEX + r"\)", ""),
    ("overlay", r"^O-overlap$", r", \d+ member pair\(s\) overlap", ", member pair(s) overlap"),
    ("overlay", r"^O-overlap$", r"\s*\[" + _HEX + r"\+\d+\]", ""),
    ("overlay", r"^O-shift$", r", \d+ member\(s\) at one PPC offset", ", member(s) at one PPC offset"),
    ("overlay", r"^O-shift$", r"(?<=\w)@" + _HEX, ""),
    # the host offset of a member moves when an earlier field of its record is widened: the PPC offset and the names stay
    ("decl", r"^D-shape$", r"\shost\+" + _HEX + r" here,\s*host\+" + _HEX, " here,"),
    ("lp64", r"^(?:A|I)$", r"(" + _HEX + r") is `[^`]*` on PowerPC", r"\1 on PowerPC"),
    ("copy", r"^C-mismatch$", r"\s*\(src \[.*?\] dst \[.*?\]\)", ""),
    ("copy", r"^C-mismatch$", r"\s" + _PATH, ""),
    ("padview", r"^P-pad$", r"\s*\(\d+ cast\(s\), e\.g\. [^)]*\)", ""),
    ("trunc", r"^T-roundtrip$", r"\svia \S+(?: > \S+)* (?=integer converted)", " "),
    # the callee that receives the converted value changes with unrelated edits of the file (load.c: fn_1_3F7A0, fn_1_45D0): it is the witness
    ("trunc", r"^T-roundtrip$", r"(-> arg\d+) fn_\w+(?= )", r"\1"),
    ("imgaddr", r"^I-roundtrip$", r"\bhw fn_\w+", "hw"),
    ("imgaddr", r"^T-thread$", r"\s*size \S+ priority \S+$", ""),
    ("linkcheck", r"^L-size", r"commons of .*$", "commons"),
    ("linkcheck|gccall", r"^(?:L-compile|G-gcc)$", _PATH + r": ", ""),
    ("ctxview", r"^C-", r"\s*\(" + _PATH + r"\)", ""),
    ("regread", r"^R-varargs-short$", r"\[table \d+\]", "[table]"),
    # idxext: the byte size of the table, the literals that reach the index and where they are set are witnesses; the table, the index node and the stride name the finding
    ("idxext", r"^I-ext$", r"\s*\(\d+ bytes\)", ""),
    ("idxext", r"^I-ext$", r":\s*value\(s\).*$", ""),
    # uidx: the value that reaches the index (and the function that produces it) is the witness; the table, the index node and the stride name the finding
    ("uidx", r"^U-idx$", r"\s*<-.*$", ""),
    ("uidx", r"^U-idx$", r"\s*stride \d+", ""),
    # shadowpad: the offsets are the finding's evidence, not its identity
    ("shadowpad", r"^P-shadow", r"retail 0x[0-9A-F]+ host 0x[0-9A-F]+", ""),
    # namedoff: the retail and host offsets are the evidence; the host one moves with every pointer widened before the member
    ("namedoff", r"^N-", r";\s*retail .*$", ""),
    # aliasarm: the finding is the alias (tier|file|name); the two addresses, the bytes that differ and the member paths are the evidence
    ("aliasarm", r"^[ABCD]-", r";\s.*$", ""),
    # gccsweep: the constant and the value it wraps to are GCC's arithmetic on the literal, not the finding (the cast and the function are)
    ("gccsweep", r"^G-overflow$", r"changes value from '[^']*' to '[^']*'", "changes value"),
    # slotwalk: the record variable and the walker it is handed to name the finding; the slot list (member names, sizes, padding) is layout
    ("slotwalk", r"^S-slot$", r":\s*slot \d+ .*$", ""),
    # rawbase: the base expression is the finding; the offsets read (and their widths) are what the person reads, not the identity
    ("rawbase", r"^R-base", r"\s+read at .*$", ""),
    ("stack", r"^S-", r"\bavail \d+ ext \d+", ""),
    # stride: the evidence word and the candidate types (every other type of that size in the tree) change with the tree;
    # the literal, the operation and the object stay. R-elem keeps the stepped element type.
    ("stride", r"^R-elem$", r"^\w+ (\d+) (\w+) ([\w.]+) \(host " + _HEX + r"\) stepped by element.*$", r"\1 \2 \3"),
    ("stride", r"^R-(?:alloc|buffer|stride)$",
     r"^\w+ (\d+) (.*?)\s*(?:\d+ x )?[\w.]+ \((?:PPC|host) " + _HEX + r".*$", r"\1 \2"),
]
_KEY_RULES = [(set(t.split("|")), re.compile(c), re.compile(p), r) for t, c, p, r in KEY_RULES]


def stable_msg(tool, cls, msg):
    """The message of the key: `msg` without the witnesses, counts and derived sizes of KEY_RULES. Idempotent."""
    for tools, cre, pat, rep in _KEY_RULES:
        if ("*" in tools or tool in tools) and cre.search(cls):
            msg = pat.sub(rep, msg)
    return re.sub(r"\s+", " ", msg).strip()


# Guard: what must not be left in a key. (tool, class regex, kind, reason): a kind that is the finding itself there.
KEY_DIGITS = 4
KEY_GUARD_OK = [
    ("overlay", r"^O-", "path", "cross-file by nature: both definitions are named"),
    ("stride", r".", "digits", "the literal of the call site (memset size, index step) is the finding"),
    ("numconv", r".", "digits", "the expression text of the site"),
    ("handle", r"^H-widen$", "digits", "the expression text of the site"),
    ("narrow", r".", "digits", "the expression text of the site (`/ (8 * 1024)`): the key is the statement the triage entry judges"),
]
_G_PATH = re.compile(r"(?<![\w/.-])(?:src|include|config|tools|build)/[\w./+-]+")
_G_COUNT = re.compile(r"\b\d+ (?:hops?|calls?|sites?|casts?|reads?|callers?|uses?|accesses|entries|members?|leaf|leaves|"
                      r"fields?|pairs?)\b|\bhops?\b|\bwitness\b|call\(s\) deep")


def key_problems(key, digits=None):
    """Why `key` (tool|class|file|function|message) will not survive a change elsewhere: [(kind, text)]; [] when stable."""
    parts = key.split("|", 4)
    if len(parts) < 5:
        return []
    tool, cls, msg = parts[0], parts[1], parts[4]
    dig = re.compile(r"(?<![\w.\[])\d{%d,}(?![\w.\]])" % (digits or KEY_DIGITS))
    out = []
    for kind, rx in (("path", _G_PATH), ("count", _G_COUNT), ("digits", dig)):
        m = rx.search(msg)
        if m and not any(t == tool and re.search(c, cls) and k == kind for t, c, k, _ in KEY_GUARD_OK):
            out.append((kind, m.group(0)))
    return out


# merge priority, most cautious first; `untriaged` is last: it is the absence of a verdict, and a merge that kept it over a
# real verdict would lose the triage (--write-baseline re-seeds an untriaged key)
VERDICT_ORDER = ["unproven", "known", "seen-before", "harmless", "info", "untriaged"]


def canon_key(key):
    parts = key.split("|", 4)
    if len(parts) < 5:
        return key
    return "|".join(parts[:4] + [stable_msg(parts[0], parts[1], parts[4])])


def merge_entry(a, b):
    """Two baseline entries whose keys became one: the most cautious real verdict (its reason), the higher severity."""
    last = len(VERDICT_ORDER)
    ra = VERDICT_ORDER.index(a.get("verdict")) if a.get("verdict") in VERDICT_ORDER else last
    rb = VERDICT_ORDER.index(b.get("verdict")) if b.get("verdict") in VERDICT_ORDER else last
    win = a if ra <= rb else b
    sev = max((a.get("sev", "info"), b.get("sev", "info")), key=lambda x: SEV.get(x, 0))
    return {**win, "sev": sev}


def canon_baseline(keys, table=None):
    """({canonical key: entry}, {canonical key: [old keys]} for the keys that changed, [keys that merged entries with
    different verdicts]). `table` {old: new} is applied first (an explicit rename)."""
    out, src, conflicts = {}, {}, []
    for k, v in keys.items():
        nk = canon_key((table or {}).get(k, k))
        if nk in out:
            if out[nk].get("verdict") != v.get("verdict"):
                conflicts.append(nk)
            out[nk] = merge_entry(out[nk], v)
        else:
            out[nk] = dict(v)
        if nk != k:
            src.setdefault(nk, []).append(k)
    return out, src, conflicts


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
              sevmap(r.get("sev"), {"high": "high", "med": "med", "low": "low", "info": "info"}), r.get("line")) for r in d]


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


def ad_cbslot(d):
    """cbslot_audit.py (M-131, r670): key = check|file|fn|detail (detail: `callee#k variable`, no line numbers); the witness
    chain is in the message of --json only"""
    rows = d["findings"] if isinstance(d, dict) else d
    sev = {"proved": "high", "likely": "med", "triaged": "info", "coincidence": "low"}
    return [F(r["check"], r["file"], r["fn"], r["key"].split("|", 3)[3], sev[r["rank"]], r.get("line")) for r in rows]


def ad_fmtargs(d):
    """fmtargs_audit.py (M-136): key = file|fn|check|fmt (+ argN, #n), no line numbers"""
    rows = d["findings"] if isinstance(d, dict) else d
    sev = {"proved": "high", "likely": "med", "triaged": "info", "coincidence": "low"}
    return [F(r["check"], r["file"], r["fn"], r["key"].split("|", 3)[3], sev[r["rank"]], r.get("line")) for r in rows]


def ad_idxunder(d):
    """idxunder_audit.py (M-058): key = check|file|fn|minuend - K, no line numbers; the guarded and signed-pointer rows
    (`coincidence`) are not keys: the tool lists them with --all only"""
    rows = d["findings"] if isinstance(d, dict) else d
    sev = {"proved": "high", "likely": "med", "weak": "info", "triaged": "info"}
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


def ad_poolcap(d):
    """poolcap_audit.py (class 39, r620): key = class|file|fn|detail, `detail` = `init -> allocator in file.c` (P-cap: the file and
    function of the capacity literal) or `allocator in file.c Type` (P-silent: the caller); sizes, ratios and counts are in the message
    of --json only. The INFO rows (a pool whose host capacity covers its callers) are keys too: a pool that is fixed stays visible, and a
    run on a tree where every pool is fixed does not read as an audit that found nothing"""
    rows = d["findings"] if isinstance(d, dict) else d
    sev = {"HIGH": "high", "MED": "med", "LOW": "low", "triaged": "info", "INFO": "info"}
    return [F(r["cls"], r["file"], r["fn"], r["detail"], sev[r["rank"]], r.get("line")) for r in rows if r["rank"] in sev]


def ad_gxstore(d):
    """gxstore_audit.py (class 40, r620): key = check|file|fn|`type via root` (the pointer variable or object the native store goes
    through), no line numbers and no evidence chain; the LOW rows (evidence through a loose argument edge only) are listed with --all"""
    rows = d["findings"] if isinstance(d, dict) else d
    sev = {"HIGH": "high", "MED": "med", "triaged": "info"}
    return [F(r["check"], r["file"], r["fn"], "%s via %s" % (r["ty"], r["root"]), sev[r["rank"]], r.get("line"))
            for r in rows if r["rank"] in sev]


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
    """--all so that the triaged rows come too (info): a tree whose only rows are triaged is a run that worked, not a crash"""
    sev = {"proved": "high", "likely": "med", "triaged": "info"}
    return [F("C-" + r["rank"], r["file"], r.get("fn"), f"{r['view']} vs {r['other']} ({r['other_file']}): "
              f"{' '.join(r.get('members', []))}", sev[r["rank"]], r.get("line")) for r in d if r["rank"] in sev]


def ad_sibview(d):
    """sibview_audit.py (class 44, M-144): key = S-clobber|file of the first view|`record.member`|`record.member` of the other view, the pair in
    the tool's sorted order, no offsets and no line numbers (the retail/host offsets and the other file are in the message of --json only).
    proved/likely rows only; weak rows (a longer chain, fewer agreeing members) are listed with the tool's --all, triaged ones
    (sibview_triage.json) are info"""
    rows = d["findings"] if isinstance(d, dict) else d
    sev = {"HIGH": "high", "MED": "med", "LOW": "low"}
    return [F(r["check"], r["file"], f"{r['a']}.{r['a_member']}", f"{r['b']}.{r['b_member']}",
              "info" if r["rank"] == "triaged" else sev[r["sev"]], r.get("line"))
            for r in rows if r["rank"] in ("proved", "likely", "triaged")]


def ad_rawaddr(d):
    """rawaddr_audit.py (class 46, M-146): key = class|file|function (or the initialised object)|`0xVALUE [chain] [-> callee]`, no line numbers. HIGH
    (a pointer sink, a GameCube range, not through FZGX_MMU_ADDR) and MED (a constant >= 16 MiB in a pointer sink, an address built with a
    variable) rows only: the INFO rows (array bounds in cast types, a literal stored in an integer: lint's A1) are the tool's own listing"""
    sev = {"HIGH": "high", "MED": "med"}
    return [F(r["class"], r["file"], r["fn"],
              "0x%08X" % r["value"] + (" " + r["chain"] if r.get("chain") else "") + (" -> " + r["detail"] if r.get("detail") else ""),
              sev[r["rank"]], r.get("line"))
            for r in d if r["rank"] in sev]


def ad_rawbase(d):
    """rawbase_audit.py --all (class 47, M-148): one row per (function, base expression) read by a raw offset >= 0x20 whose record nobody
    names. key = R-base|file|function|`base` for an OPEN row (`med`: a person reads the stores of the base and types the member) and
    R-base-closed|... for a row rawbase_triage.json closes (`info`, the reason is the entry's `why`): a deleted triage entry turns the
    key into a new R-base one (a new med row), and the closed keys keep the "0 rows while the baseline holds keys" guard armed. The
    offsets read are in the message of --json only (KEY_RULES)."""
    return [F("R-base-closed" if r.get("why") else "R-base", r["file"], r["func"],
              "`%s` read at %s" % (r["base"], " ".join("+0x%X(w%d)" % (k, w) for k, w in r["offsets"])),
              "info" if r.get("why") else "med", r.get("line")) for r in d]


def ad_shadowpad(d):
    """shadowpad_audit.py (class 48, M-150): one row per byte-prefix view (a `u8 x[N >= 0x20]` followed by a pointer or a scalar member) whose
    object the host lays out wider. key = P-shadow|file|View.member for an OPEN row (sev from the tool: high proved, med likely/name/shift,
    low generic/sameview/open) and P-shadow-closed|... for a row shadowpad_triage.json closes with verdict `safe` (info). The info ranks the
    tool decides itself (same, nowiden, unread, unused, selected, retailonly, aliased) are not rows of the baseline: the 'closed' keys of the
    triage keep the "0 rows while the baseline holds keys" guard armed, and a view that stops being aliased (the M-150 shape) comes back as a
    P-shadow row. The retail/host offsets are in the message of --json only (KEY_RULES)."""
    keep = {"proved", "likely", "generic", "name", "shift", "sameview", "open", "triaged"}
    sev = {"high": "high", "med": "med", "low": "low", "info": "info"}
    return [F("P-shadow-closed" if r["rank"] == "triaged" else "P-shadow", r["file"], "%s.%s" % (r["view"], r["member"]),
              "retail 0x%X host 0x%X" % (r.get("retail", 0), r.get("host", 0)), sev[r["sev"]], r.get("line"))
            for r in d if r["rank"] in keep]


def ad_ownerwide(d):
    """ownerwide_audit.py (class 50, M-152): a host pointer slot of an FZGX_OWNER object whose 8 bytes hold the start of another member
    (the retail 4-byte pointer followed by narrow members). key = O-wide|file|owner|slot offsets; a row of ownerwide_triage.json is info."""
    return [F("O-wide", r["file"], r["owner"], "wide %s at +0x%X overlaps %s at +0x%X" % (r["wide"], r["off"], r["other"], r["off2"]),
              "info" if r["triaged"] else "high", r["line"]) for r in d]


def ad_slotwalk(d):
    """slotwalk_audit.py (class 45, M-147): one row per (caller, record variable, walker). key = S-slot|file|caller|`Record var` -> callee arg N: the
    slot that is not a pointer. proved = an automatic record whose slot holds padding or a narrow member (stack garbage reaches the walk): high;
    likely = a global/static record or a mismatch of whole members: med; a row of slotwalk_triage.json: info. The walker's evidence (a helper
    two calls down) is in the --json text only."""
    sev = {"proved": "high", "likely": "med", "weak": "info", "triaged": "info"}
    out = []
    for r in d:
        tgt = ("-> %s arg %d" % (r["callee"], r["arg"])) if r["check"] == "call" else "walked in place"
        out.append(F("S-slot", r["file"], r["fn"], "`%s %s` %s: %s" % (r["record"], r["var"], tgt, "; ".join(r["mismatch"])),
                     sev[r["rank"]], r.get("line")))
    return out


def ad_idxext(d):
    """idxext_audit.py (class 49, M-149): a literal of the value set of an index node reaches past the table. key = I-ext|file|function|`table`
    indexed by `node` at stride S (the byte size, the values and where the literal is set are witnesses: KEY_RULES). proved = the literal is set in the
    sink's own function with no comparison of the index there: high; likely = it reaches the index through assignments and arguments: med;
    guarded (the function compares the index node somewhere), sentinel (0xFF-like values only) and triaged rows: info."""
    sev = {"proved": "high", "likely": "med", "guarded": "info", "sentinel": "info", "triaged": "info"}
    return [F("I-ext", r["file"], r["fn"],
              "`%s` (%d bytes) indexed by `%s` at stride %d: value(s) %s set at %s" % (
                  r["table"], r["total"], r["node"].split(":", 2)[-1].split(":")[-1], r["stride"],
                  ",".join(str(v) for v in r["values"]), r["src"]),
              sev[r["rank"]], r.get("line")) for r in d]


def ad_uidx(d):
    """uidx_audit.py (class 53, M-155; wired r770): an index node of a 32-bit unsigned type (u32, unsigned int, an enum without negative enumerators) that a
    negative literal or a signed expression reaches: PowerPC wraps `table + (u32)-1 * size` in 32 bits (a read just before the table), the host zero-extends
    (about 4 GiB * size away). key = U-idx|file|function|`table[node]` stride S (the value that reaches it and where it is produced are witnesses: KEY_RULES).
    high = reaches a direct sink through parameters, locals and returns only; med = through a member or a global, or into `+ -` arithmetic; guarded (the
    sink's function tests the node) and triaged rows (uidx_triage.json) are info and stay as closed keys."""
    sev = {"high": "high", "med": "med", "guarded": "info", "triaged": "info"}
    return [F("U-idx", r["file"], r["fn"], "`%s[%s]` stride %d <- %s" % (r["table"], r["node"], r["stride"], r["src"]), sev[r["rank"]], r.get("line"))
            for r in d]


def ad_namedoff(d):
    """namedoff_audit.py (class 26, M-135; wired r760): a member whose NAME or comment claims a retail offset (`unk_4104`, `pad_410C`, `/* 0x410C */`)
    that the host layout no longer has. key = N-<class>|file|Record.member|`name claims 0xN`: the retail and host offsets are the evidence and move with
    every widened pointer before the member (KEY_RULES). proved = high, likely = med, a row closed by namedoff_triage.json (a `why` that names the host
    layout, or a CHECK_OFFSET_FIXED) = info, kept as a closed key; the coincidence rows (a widened member everything reaches through the type, a stale
    name) are the tool's own `--all` listing."""
    rows = d["findings"] if isinstance(d, dict) else d
    sev = {"proved": "high", "likely": "med", "triaged": "info"}
    return [F("N-" + r["cls"], r["file"], "%s.%s" % (r["struct"], r["member"]), "name claims 0x%X; retail %s host %s" % (
                  r["N"] or 0, "0x%X" % r["R"] if r["R"] is not None else "-", "0x%X" % r["H"] if r["H"] is not None else "-"),
              sev[r["rank"]], r.get("line"))
            for r in rows if r["rank"] in sev]


def ad_aliasarm(d):
    """aliasarm_audit.py (class 52, M-154; wired r770): the two arms of an `#ifdef __MWERKS__` pair that name one retail object. key =
    <tier>|file|alias name|head: A-addr (the host arm designates another retail address than the MWCC arm means), A-bundle (an alias of a host-only
    bundle object that reaches another start than its name says), B-content (the MWCC arm lists data that differs from the retail image or the host
    initialiser at the designated address), C-lp64 (on the host the offset reaches another member of the target than the PPC32 offset does), D-elem (the
    alias is an array of another element type or size than the MWCC object). The two addresses, the bytes and the member paths are evidence, not key
    (KEY_RULES). proved = high, likely = med, triaged (aliasarm_triage.json, `why` mandatory) = info, a closed key. scaffold (every use is in
    `.fzgxpool` code MWCC links out), unused, weak (a pad or byte array: the host layout cannot be judged), extent (a view window of another length)
    and decl (two declarations of one object: decl/hdr/extsize judge those) are the tool's own `--all` listing."""
    rows = d["findings"] if isinstance(d, dict) else d
    sev = {"proved": "high", "likely": "med", "triaged": "info"}
    head = {"A-addr": "the host arm designates another retail address", "A-bundle": "an alias of a host bundle reaches another start than its name",
            "B-content": "the MWCC arm's data differs from the retail image", "C-lp64": "the host offset reaches another member than retail's",
            "D-elem": "the host alias has another element type or size"}
    return [F(r["tier"], r["file"], r["name"], head[r["tier"]] + "; " + r["msg"], sev[r["rank"]], r.get("line"))
            for r in rows if r["rank"] in sev]


def ad_gccsweep(d):
    """gccsweep.py (r315; wired r760): GCC's own diagnostics of every source of the host build with the port's flags (GFZE01; `--version GFZP01` by hand
    for the PAL/JP fragments: no med row there on r760). high and med rows and the rows closed by gccsweep_triage.json (info, a closed key); the info
    classes the tool keeps for the record (format-nonliteral, conversion-narrow64, potential null dereferences, maybe-uninitialized: 1073 rows) are its
    `--all` listing. key = G-<class>|file|function|message, the message without locations or compiler temporaries."""
    rows = d["findings"] if isinstance(d, dict) else d
    sev = {"high": "high", "med": "med", "triaged": "info"}
    # the ` #n` of the tool's own key (n-th identical warning of one function) stays: a second warning of a triaged function is a new key
    return [F("G-" + r["class"], r["file"], r["fn"], r["msg"] + (" " + r["key"].rsplit(" ", 1)[1] if re.search(r" #\d+$", r["key"]) else ""),
              sev[r["rank"]], r.get("line")) for r in rows if r["rank"] in sev]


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
    "rawbase": ("rawbase_audit.py", ["--all"], ad_rawbase, None),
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
    "cbslot": ("cbslot_audit.py", [], ad_cbslot, None),
    "poolcap": ("poolcap_audit.py", [], ad_poolcap, None),
    "gxstore": ("gxstore_audit.py", [], ad_gxstore, None),
    "shortarr": ("shortarr_audit.py", [], ad_shortarr, None),
    "swapcover": ("swapcover_audit.py", [], ad_swapcover, None),
    "bitfield": ("bitfield_audit.py", [], ad_bitfield, None),
    "unionview": ("unionview_audit.py", [], ad_unionview, None),
    "textword": ("textword_audit.py", [], ad_textword, None),
    "textobj": ("textword_audit.py", ["--objects", "--from-source"], ad_textobj, None),
    "imgaddr": ("imgaddr_audit.py", [], ad_imgaddr, None),
    "stream": ("stream_audit.py", [], ad_stream, None),
    "ctxview": ("ctxview_audit.py", ["--all"], ad_ctxview, None),
    "sibview": ("sibview_audit.py", [], ad_sibview, None),
    "rawaddr": ("rawaddr_audit.py", [], ad_rawaddr, "pos"),
    "shadowpad": ("shadowpad_audit.py", ["--all"], ad_shadowpad, None),
    "ownerwide": ("ownerwide_audit.py", [], ad_ownerwide, None),
    "slotwalk": ("slotwalk_audit.py", [], ad_slotwalk, None),
    "idxext": ("idxext_audit.py", [], ad_idxext, None),
    "namedoff": ("namedoff_audit.py", [], ad_namedoff, None),
    "aliasarm": ("aliasarm_audit.py", [], ad_aliasarm, None),
    "uidx": ("uidx_audit.py", [], ad_uidx, None),
    "gccsweep": ("gccsweep.py", [], ad_gccsweep, "pos"),
    "gccall": ("gccall.sh", [], ad_gccall, "pos"),
}
# scripts a tool imports besides _clang.py: part of its cache fingerprint (a triage file the audit reads counts too)
DEPS = {"extsize": ["hdr_audit.py", "decl_audit.py"], "rawoff": ["padview_audit.py"], "rawbase": ["rawoff_audit.py", "padview_audit.py", "rawbase_triage.json"],
        "twin": ["twin_triage.json"], "blobstruct": ["blobword_audit.py"],
        "padptr": ["padview_audit.py"], "rawgaps": ["rawgaps_scan.py", "copy_audit.py", "stack_audit.py", "rawgaps_triage.json"],
        "initview": ["localinit_audit.py", "initview_triage.json"], "fmtargs": ["fmtargs_triage.json"],
        "idxunder": ["idxunder_triage.json"], "threadsites": ["idxunder_audit.py", "threadsites_triage.json"],
        "regread": ["regread_triage.json"], "heapbudget": ["heapbudget_triage.json"], "leakpair": ["leakpair_triage.json", "heapbudget_audit.py"],
        "staleobj": ["staleobj_triage.json", "heapbudget_audit.py"],
        "fpfuse": ["fpfuse_triage.json", "linkcheck.py", "portflags.py", "portflags.json"], "viewshift": ["viewshift_triage.json"],
        "cbview": ["cbview_triage.json", "viewshift_audit.py", "fnptr_audit.py", "stack_audit.py"],
        "cbsize": ["cbsize_triage.json", "cbview_audit.py", "viewshift_audit.py", "fnptr_audit.py", "stack_audit.py"],
        "cbslot": ["cbslot_triage.json", "cbslot_scan.py", "rawgaps_scan.py", "copy_audit.py", "stack_audit.py"],
        "poolcap": ["poolcap_triage.json"], "gxstore": ["gxstore_triage.json"],
        "shortarr": ["shortarr_triage.json"], "swapcover": ["swapcover_triage.json", "regread_audit.py"],
        "bitfield": ["bitfield_triage.json"], "unionview": ["unionview_triage.json"],
        "ptrwalk": ["ptrwalk_scan.py", "rawgaps_scan.py", "copy_audit.py", "stack_audit.py", "stride_audit.py", "ptrwalk_triage.json"], "imgaddr": ["trunc_audit.py", "imgaddr_triage.json"],
        "stream": ["stream_triage.json"], "ctxview": ["ctxview_scan.py", "ctxview_triage.json"],
        "sibview": ["sibview_scan.py", "sibview_triage.json", "viewshift_audit.py"],
        "shadowpad": ["sibview_scan.py", "viewshift_audit.py", "shadowpad_triage.json"],
        "ownerwide": ["ownerwide_triage.json"],
        "slotwalk": ["slotwalk_triage.json"], "idxext": ["idxext_triage.json"], "namedoff": ["namedoff_triage.json"], "aliasarm": ["aliasarm_triage.json"], "uidx": ["uidx_triage.json"],
        "gccsweep": ["gccsweep_triage.json", "linkcheck.py", "regunits.py"],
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
            "initview", "ptrwalk", "fmtargs", "idxunder", "threadsites", "viewshift", "cbview", "cbsize", "cbslot", "poolcap", "gxstore", "shortarr", "bitfield", "unionview", "leakpair", "fpfuse", "staleobj", "textobj", "imgaddr", "stream", "ctxview", "rawaddr", "slotwalk", "idxext", "namedoff", "uidx"}
# audits that parse through _clang.py but then compile with GCC in --jobs threads (not slotted): they keep the N/P workers
GCC_PHASE = {"shortarr", "swapcover"}
# audits whose own command line has no --jobs (argparse would reject it)
NO_JOBS = {"twin", "rawbase", "ownerwide"}
# exit statuses that are a report, not a crash (textword_audit exits 1 while a finding remains)
OK_RC = {"textword": (0, 1), "textobj": (0, 1)}
# Every tools/portable/*_audit.py is wired into TOOLS above or listed here with the reason it is not (`--wiring`, also run first by every
# full run): an audit that nobody runs is a class of bug nobody sees (rawbase_audit.py, r710, was written for M-148 and never started by
# the check). A reason is a fact (what judges the rows, why no adapter yet); an entry goes when the audit is wired.
NOT_WIRED = {
    "pool_order_audit.py": "run by hand (class 14, byte order of word pools): no adapter for auditall yet; scaffold_audit.py imports it",
    "reentry_audit.py": "run by hand (r600, REL re-entry): a cold parse of the module files takes ~30 min; its rows are judged by "
                        "reentry_triage.json; no adapter for auditall yet",
    "scaffold_audit.py": "run by hand (class 6/7, per-function copies); no adapter for auditall yet; the scaffolding is also reported by "
                         "lp64 X-copy / X-retail and decl",
    "usabytes_audit.py": "run by hand (r16, residue of the USA fallback members): a comparison tool per data name (address, size, bytes, relocation "
                         "targets of the USA member against the PAL object), not a finding audit; needs the main tree's build/GFZP01 (--pal-build); `--differs` (r19, M-164) lists the "
                         "names the PAL link takes from the USA member that differ from PAL's object and are read by PAL files (a listing, exit 0; judged rows in usabytes_triage.json: 60 over the 15 modules, 59 harmless, 1 held)",
    "fontpacket_audit.py": "run by hand (r20, class 71, M-173: a retail-size object handed to a function that copies a larger host record, FontDrawPacket 0x58 -> 0x68): "
                           "`python3 tools/portable/fontpacket_audit.py --regional` (139 s) or `--version GFZP01` (77 s); exits 1 while a high or med row is open (0 on HEAD, 13 judged in "
                           "fontpacket_triage.json: 11 harmless, 2 held); witness by selftest only (the pre-fix text pinned to 21e979d5); no adapter for auditall yet",
    "castpast_audit.py": "run by hand (r20, class 72, M-174: a view / index / offset past the host definition of a PAL data object): `python3 tools/portable/castpast_audit.py` (about 9 min loaded, 4.5 min idle, host compiles cached); exits 1 while a high or med row is open (0 on HEAD, 16 judged in castpast_known.json: 16 harmless); witness by selftest only (the pre-fix text pinned to 85cdaeea); no adapter for auditall yet",
    "rowindex_audit.py": "run by hand (r20, class 73, M-175: a name the PAL link takes from the weak USA member whose PAL retail object is larger than USA's and that a PAL file indexes): "
                         "`python3 tools/portable/rowindex_audit.py` (about 18 s; needs docs/pal_fallback_units.json regenerated); exits 1 while a high or medium row is open "
                         "(0 on HEAD, 11 judged in rowindex_triage.json, all harmless); selftest only (the pre-fix text pinned to 85cdaeea: lbl_1_data_414D8, USA 0x1E0, PAL 0x1F8); "
                         "no adapter for auditall yet (`--json OUT` writes the rows)",
    "dupdef_audit.py": "run by hand (r19, class 70, M-167: two compile files of one region define one global with other contents): "
                       "`python3 tools/portable/dupdef_audit.py --version GFZP01`, ~4.5 min cold / ~35 s warm (the linkcheck compile cache); exits 1 while a `differs` row is "
                       "open (0 on HEAD, dupdef_triage.json is empty); `--code` lists the functions two files define with different bytes (22 on HEAD, untriaged); "
                       "witness by selftest only (real pre-fix texts of title.c and the PAL fragment); no adapter for auditall yet",
}
# Files that the code of an audit names (`_reads.missing`) and that its cache fingerprint (DEPS) does not hold, with the reason that a run
# of the audit does not read them: `--wiring` reports every other one, and an entry the code no longer reaches.
READS_OK = {
    ("deadcopy", "unitcheck.py"): "started by deadcopy_audit.py's --fix gate only; auditall never passes --fix",
    ("fpfuse", "extsize_audit.py"): "linkcheck.py's --extsize path only: fpfuse loads linkcheck.py as a module and calls port_dir, "
                                    "load_probe_build, export_tree, game_flags and selection, never its main",
    ("gccsweep", "extsize_audit.py"): "linkcheck.py's --extsize path only: gccsweep loads linkcheck.py as a module and calls port_dir, "
                                      "load_probe_build, export_tree, game_flags and selection, never its main",
    ("deadcopy", "gccone.sh"): "started by deadcopy_audit.py's --fix gate only; auditall never passes --fix",
    ("usalabel", "gccone.sh"): "named in usalabel_audit.py's comments and error text only: it builds its include set itself, never runs the script",
    ("flagbits", "gccone.sh"): "named in usalabel_audit.py's comments and error text only: flagbits_audit.py imports its host_flags, preprocess and token regexes, which never run the script",
    ("flagbits", "usalabel_triage.json"): "usalabel_audit.py's own triage, read by its main only: flagbits_audit.py imports host_flags, preprocess and the token regexes",
    ("partinit", "padcopy_triage.json"): "reached by partinit_audit.py's --selftest only (it imports padcopy_audit to show that tool sees no row of M-161); a run of the audit never loads it",
    ("narrow", "gccone.sh"): "named in narrow_audit.py's comments and error text only: it compiles with the include set of gccone.sh itself, never runs it",
    ("deadcopy", "regcheck.py"): "started by deadcopy_audit.py's --fix gate only; auditall never passes --fix",
}
# Per-audit time limit (r720). An audit that loops (a libclang worker stuck on an aggregate initialiser, a GCC that never returns)
# used to block the whole chain: run_tool had no limit. The limit of an audit is TIMEOUT_FACTOR times the longer of its last warm run
# and its last cold run kept in <cache-dir>/timings.json (`secs`, `full`: the durations of the real runs, on this machine, under load), never
# below TIMEOUT_MIN. An audit with no cold time on record (first run, deleted timings.json: the cold runs of bitfield, unionview and
# shortarr take more than an hour) gets the larger of TIMEOUT_UNTIMED and TIMEOUT_FACTOR times the longest time of any audit.
# `--timeout SECS` (or $FZGX_AUDITALL_TIMEOUT) replaces every limit, `--timeout 0` removes them. The status of a run with a timed-out
# audit is EXIT_TIMEOUT (it wins over 1 and 2).
EXIT_TIMEOUT = 3
# r800: a derived limit (not --timeout) is a limit on an audit that makes no progress. The r790 cold run was killed at 3 times the recorded
# cold time (sibview 2835 s, libembed 2760 s) while the audits were still storing files in the parse cache: the recorded time came from a
# quieter machine, and three audits sharing the CPU slots take three times as long. An audit that ran out its limit is given more time
# as long as its stats file (FZGX_SCAN_STATS: _clang.py appends a `done` line per file parsed and extracted) was written within the last
# STALL_LIMIT seconds, up to TIMEOUT_HARD seconds in all. An audit that never writes it (a script that does not use the scan cache) keeps
# the plain limit.
STALL_LIMIT = 900
PROGRESS_POLL = 60      # seconds between two looks at the stats file once the limit is past
TIMEOUT_HARD = 8 * 3600
TIMEOUT_FACTOR = 3.0
TIMEOUT_MIN = 1800
TIMEOUT_UNTIMED = 4 * 3600
# slowest first so that the pool stays full
ORDER = ["ctxview", "sibview", "shadowpad", "namedoff", "aliasarm", "gccsweep", "rawaddr", "ownerwide", "slotwalk", "idxext", "uidx", "fpfuse", "libembed", "heapbudget", "leakpair", "staleobj", "viewshift", "cbview", "cbsize", "cbslot", "gxstore", "swapcover", "regread", "poolcap", "shortarr", "bitfield", "unionview", "localinit", "initview", "lp64", "stream", "byteorder", "padview", "rawoff", "rawbase", "rawgaps", "ptrwalk", "threadsites", "idxunder", "fmtargs", "view",
         "trunc", "imgaddr", "race", "blobstruct", "linkcheck", "overlay", "blobword", "handle", "stride", "evalorder", "fnptr",
         "hdr", "decl", "copy", "stack", "wordrec", "ptralloc", "protomatch", "rodata", "padptr", "numconv", "extsize", "twin",
         "textword", "deadcopy", "textobj", "gccall"]


# sentinel (class 54, M-155 / M-149 family, r800): wired here, after TOOLS / DEPS / REGIONAL / ORDER / KEY_RULES exist, so that the whole audit is one hunk.
def ad_sentinel(d):
    """sentinel_audit.py (class 54; wired r800): a sentinel or out-of-domain value (-1, 0xFFFF, the "not found" return of a search loop, `x - K` below its
    guard's lower bound) that reaches a table index (S-idx), a shift count (S-shl: a 32-bit shift whose count & 63 is 32 or more) or an `x - K` offset
    (S-off). key = S-<kind>|file|function|`table[node]` (the value, its source and the path are witnesses: KEY_RULES). high = reaches the node through
    parameters, locals and returns only; med = through a member, a global or an array (a name-based carrier shared by every instance); low =
    unproved (a lookup that returns its signed parameter unchanged and a constant elsewhere); a row closed in sentinel_triage.json is info. A guarded
    row (the sink's function tests the node for that value) is no finding and is not reported."""
    sev = {"high": "high", "med": "med", "low": "low", "triaged": "info"}
    return [F(r["cls"], r["file"], r["fn"], "`%s[%s]` <- %s" % (r["table"], r["node"], r["src"]) if r["cls"] != "S-shl" else
              "`%s %s` <- %s" % (r["table"], r["node"], r["src"]), sev[r["rank"]], r.get("line")) for r in d if r["rank"] in sev]


TOOLS["sentinel"] = ("sentinel_audit.py", [], ad_sentinel, None)
DEPS["sentinel"] = ["sentinel_triage.json", "uidx_audit.py"]
READS_OK[("sentinel", "uidx_triage.json")] = "uidx_audit.py's own TRIAGE: sentinel imports helpers from it (fold, peel, base_name), never its main"
REGIONAL.add("sentinel")
ORDER.insert(ORDER.index("uidx") + 1, "sentinel")
_KEY_RULES.append(({"sentinel"}, re.compile(r"^S-"), re.compile(r"\s*<-.*$"), ""))
KEY_RULES.append(("sentinel", r"^S-", r"\s*<-.*$", ""))


# f64view (class 55, M-156, r810): wired here, after TOOLS / DEPS / REGIONAL / ORDER / KEY_RULES exist, so that the whole audit is one hunk.
def ad_f64view(d):
    """f64view_audit.py (class 55; wired r810): a narrow view over the bytes of a wider member of a pointer-free object (an `f32` / `u32` / `u16` / `u8` at
    +4 of an `f64` / `u64`: the HIGH word on retail, the LOW word on the little-endian host), or a wide view over narrower members (an `f64` over two `f32`).
    One row = one object, one function and one covering member, F-split (the access lies inside the member) or F-join (it covers several). key =
    F-<kind>|file|function|`obj` view types in|over `member` (the offsets, the values retail and the host read, and `via a call parameter` are witnesses:
    KEY_RULES). high = a load whose initialiser is known and whose two sides read different bits (no call crossed, or a parameter that resolves to one
    object); med = a store, an unknown leaf, or a parameter several callers feed; low = the same bits on both sides, or an object with no initialiser;
    a row closed in f64view_triage.json is info."""
    sev = {"high": "high", "med": "med", "low": "low", "triaged": "info"}
    return [F(r["cls"], r["file"], r["fn"], r["msg"] + " <- " + r["detail"], sev[r["rank"]], r.get("line")) for r in d if r["rank"] in sev]


TOOLS["f64view"] = ("f64view_audit.py", [], ad_f64view, None)
DEPS["f64view"] = ["f64view_triage.json"]
REGIONAL.add("f64view")
ORDER.insert(ORDER.index("sentinel") + 1, "f64view")
_KEY_RULES.append(({"f64view"}, re.compile(r"^F-"), re.compile(r"\s*<-.*$"), ""))
KEY_RULES.append(("f64view", r"^F-", r"\s*<-.*$", ""))

# nullres (class 56, M-105 / M-150 family, r810): wired here, in one hunk like sentinel.
def ad_nullres(d):
    """nullres_audit.py (class 56; wired r810): a NULL that retail never sees and the host can produce (an allocator that fails, a lookup that misses, a
    pointer member that is NULL for a state the host reaches, a host-only `return NULL`) used as a base without a test that covers the path: `e->m`, `*e`,
    `e[i]`, the pointer arguments of memcpy/memset/strcpy... key = N-deref|N-call|file|function|`path` (the origin of the NULL and the chain are witnesses:
    KEY_RULES). high = an allocation failure or a lookup miss through results, parameters and locals only; med = the same through a member, a global or
    an array, or another NULL result / argument; low = a member some function tests for NULL, a link of members of different records, a derived
    NULL + offset; a row closed in nullres_triage.json, a host-only arm or a fatal allocator is info. A guarded row is no finding and is not reported."""
    sev = {"high": "high", "med": "med", "low": "low", "info": "info", "triaged": "info"}
    return [F(r["cls"], r["file"], r["fn"], "`%s` <- %s: %s" % (r["base"], r["what"], r["src"]), sev[r["rank"]], r.get("line")) for r in d
            if r["rank"] in sev]


TOOLS["nullres"] = ("nullres_audit.py", [], ad_nullres, None)
DEPS["nullres"] = ["nullres_triage.json", "uidx_audit.py"]
READS_OK[("nullres", "uidx_triage.json")] = "uidx_audit.py's own TRIAGE: nullres imports helpers from it (fold, binop, record_name), never its main"
REGIONAL.add("nullres")
ORDER.insert(ORDER.index("f64view") + 1, "nullres")
_KEY_RULES.append(({"nullres"}, re.compile(r"^N-"), re.compile(r"\s*<-.*$"), ""))
KEY_RULES.append(("nullres", r"^N-", r"\s*<-.*$", ""))
# a decimal offset of the path (`(v0+2792)`, `workArea+(3+1)*(8*1024)`) is a layout number: the same access under another offset is one finding
_KEY_RULES.append(({"nullres"}, re.compile(r"^N-"), re.compile(r"(?<![\w.\[])\d{4,}(?![\w.\]])"), "N"))
KEY_RULES.append(("nullres", r"^N-", r"(?<![\w.\[])\d{4,}(?![\w.\]])", "N"))


# tblextent (class 57, M-157, r830): wired here, after TOOLS / DEPS / REGIONAL / ORDER / KEY_RULES exist, so that the whole audit is one hunk.
def ad_tblextent(d):
    """tblextent_audit.py (class 57; wired r830): a loop that clears or fills `N` records that hold a pointer (a walker: an integer parameter and a
    pointer-to-record parameter, directly or through the walkers it calls) reached from a call with a literal count and a global object, where the
    host record is wider than retail's (a pointer member) and the object is sized for the retail records: `count * sizeof(record)` on the host runs
    past it (M-157: 32 SFHHandle of 24 bytes in the 0x208 bytes of 16-byte records). key = R-table|file|caller|`object` walked by `callee` as
    `record` (the counts and sizes are a witness: KEY_RULES). high = retail's bytes fit the object and the host's do not; low = retail overruns it too
    (an under-sized dtk symbol)."""
    sev = {"high": "high", "low": "low"}
    return [F(r["cls"], r["file"], r["fn"], r["msg"] + " <- " + r["detail"], sev[r["rank"]], r.get("line")) for r in d if r["rank"] in sev]


TOOLS["tblextent"] = ("tblextent_audit.py", [], ad_tblextent, None)
REGIONAL.add("tblextent")
ORDER.insert(ORDER.index("nullres") + 1, "tblextent")
_KEY_RULES.append(({"tblextent"}, re.compile(r"^R-"), re.compile(r"\s*<-.*$"), ""))
KEY_RULES.append(("tblextent", r"^R-", r"\s*<-.*$", ""))

# viewrun (class 59, M-159, round 10): wired here, after TOOLS / DEPS / ORDER / KEY_RULES exist, so that the whole audit is one hunk.
def ad_viewrun(d):
    """viewrun_audit.py (class 59; wired round 10): a plain file-scope definition (or `extern`) with a NICKNAME (not a `lbl_*` symbol, not a pad or pool
    filler) between two views of one struct block (`#ifdef __MWERKS__ <def> #else #define NAME (*(T *)&OWNER.member) #endif`, 3 pairs or more of the
    same OWNER in the file, only declarations between them): on the host it is storage of its own, zero forever, while the writers fill the block
    (M-159: 20 plain `ghost*` names of `fn_1_ED540` against `GHOST_BSS`). key = V-run|file|OWNER|`name` (the neighbours are a witness: KEY_RULES);
    high = a nickname, low = a `lbl_*` symbol (not run by auditall); a row of viewrun_triage.json is info."""
    return [F("V-run", r["file"], r["owner"], "`%s` is a plain object between views of %s <- between `%s` and `%s`" % (r["name"], r["owner"], r["before"], r["after"]),
              "info" if r["triaged"] else "high", r.get("line")) for r in d if r["rank"] == "high"]


TOOLS["viewrun"] = ("viewrun_audit.py", [], ad_viewrun, None)
DEPS["viewrun"] = ["viewrun_triage.json"]
NO_JOBS.add("viewrun")
ORDER.insert(ORDER.index("tblextent") + 1, "viewrun")
_KEY_RULES.append(({"viewrun"}, re.compile(r"^V-"), re.compile(r"\s*<-.*$"), ""))
KEY_RULES.append(("viewrun", r"^V-", r"\s*<-.*$", ""))

# idxdomain (class 60, M-158, round 10): wired here in one hunk like viewrun.
def ad_idxdomain(d):
    """idxdomain_audit.py (class 60; wired round 10): an index whose only bound is the width of its type (a member of an unsigned 8- or 16-bit
    type, or a local assigned only from such members) into an array of fewer entries, where a literal at or past the entry count is stored into
    that field ("none" = 0xFF) and the function never compares the index (M-158: `fn_1_A0978` indexes `SoundPair[30]` with the u8 `unk_1` of the
    sound slots, 0xFF when a slot plays no car). key = I-domain|file|function|`table[..]` indexed by `member` (uN) (the entry count and the seed
    are a witness: KEY_RULES). high = the seed is in that very field, med = in a field of another record of the file at the same offset and
    width, a guarded / triaged row is info, a row with no seed (the type alone) is not reported by auditall (--all of the tool)."""
    sev = {"high": "high", "med": "med", "guarded": "info", "triaged": "info"}
    return [F("I-domain", r["file"], r["fn"], "`%s[..]` indexed by `%s` (u%d) <- %s: %d entries" % (r["table"], r["member"], r["bits"], r["detail"], r["n"]),
              sev[r["rank"]], r.get("line")) for r in d if r["rank"] in sev]


TOOLS["idxdomain"] = ("idxdomain_audit.py", [], ad_idxdomain, None)
DEPS["idxdomain"] = ["idxdomain_triage.json", "tblextent_audit.py"]
REGIONAL.add("idxdomain")
ORDER.insert(ORDER.index("viewrun") + 1, "idxdomain")
_KEY_RULES.append(({"idxdomain"}, re.compile(r"^I-domain$"), re.compile(r"\s*<-.*$"), ""))
KEY_RULES.append(("idxdomain", r"^I-domain$", r"\s*<-.*$", ""))

# stridemix (class 61, M-162, round 11): wired here in one hunk like idxdomain.
def ad_stridemix(d):
    """stridemix_audit.py (class 61; wired round 11): ONE global object walked with two element sizes that agree on retail and differ on the host
    (M-162: `lbl_1_bss_8B56C`, 12 key/handle pairs of 8 bytes, stepped by a `uptr` pair, by a record with a pointer and by `(u8 *)&G + i * 8`: 16, 16 and 8
    bytes on LP64). Every stride access of a function (`P[e]`, `P + e`, `p++`, `p += k`, P rooted at the object through casts, macros, a local bound to
    its address, an integer alias; the object's own array declaration is one more access) is a (retail, host) pair; two overlapping accesses with equal
    retail and different host strides are one row. key = S-mix|file|function|`object` walked with retail stride R and host strides H (the sites are a
    witness: KEY_RULES). high = a byte walk written for retail (literal factor) against a typed access or the declaration at the same place (M-162,
    M-065, the r140 stride sweep); med = typed against typed (M-040's card records); low = no proof the two accesses meet (different constant offsets
    of one object, a cursor with no place), not reported by auditall (--all of the tool); a triaged row is info."""
    sev = {"high": "high", "med": "med", "triaged": "info"}
    return [F(r["cls"], r["file"], r["fn"], r["msg"] + " <- " + r["detail"], sev[r["rank"]], r.get("line")) for r in d if r["rank"] in sev]


TOOLS["stridemix"] = ("stridemix_audit.py", [], ad_stridemix, None)
DEPS["stridemix"] = ["stridemix_triage.json", "tblextent_audit.py"]
REGIONAL.add("stridemix")
ORDER.insert(ORDER.index("idxdomain") + 1, "stridemix")
_KEY_RULES.append(({"stridemix"}, re.compile(r"^S-mix$"), re.compile(r"\s*<-.*$"), ""))
KEY_RULES.append(("stridemix", r"^S-mix$", r"\s*<-.*$", ""))

# splitcopy (class 62, M-123 / M-085 / the movie fragment, round 12): wired here in one hunk like stridemix.
def ad_splitcopy(d):
    """splitcopy_audit.py (class 62; wired round 12): a PRIVATE COPY OF STATE that the real object never sees. C-alias: an address-named scaffolding copy
    (`fzgx_pool_init_lbl_1_data_2A0C0__fzgx_offset_720`, `fzgx_pool_native_lbl_1_data_1DCF0_control`) the host defines as storage of its own over bytes retail
    names with another symbol (`lbl_1_data_2A7E0`, `lbl_1_data_1DFA4`) that other code reads or writes (high = the copy is written and the symbol read, or the
    reverse; med = both used, a write on one side; two read-only copies are no row). C-twin: a file-scope name defined in two units the port compiles for one
    version (a regional fragment and the USA file, or two fragments of one retail TU), the live readers and writers split between the copies (high = a side
    that reads the name while none of its live code writes it, the other side writes; med = both write). key = C-alias|file|copy|is a copy of retail `symbol`,
    C-twin|file|other file|objects defined in both units... (the names, the functions and the versions are a witness: KEY_RULES); a row of
    splitcopy_triage.json is info."""
    out = []
    for r in d:
        if r["rank"] not in ("high", "med"):
            continue
        sev = "info" if r.get("triaged") else r["rank"]
        if r["cls"] == "C-alias":
            out.append(F("C-alias", r["file"], r["name"], "is a copy of retail `%s` <- copy %s by %s; symbol %s by %d function(s)" % (
                r["symbol"], r["copy"], ", ".join(r["copy_fns"]), r["sym"], r["n_sym_fns"]), sev, r.get("line")))
        else:
            out.append(F("C-twin", r["file"], r["name"], "objects defined in both units, the live readers and writers split between the copies <- %s (%s)" % (
                ", ".join(n[0] for n in r["names"]), "+".join(r["versions"])), sev, r.get("line")))
    return out


TOOLS["splitcopy"] = ("splitcopy_audit.py", [], ad_splitcopy, None)
DEPS["splitcopy"] = ["splitcopy_triage.json", "version_manifest.py"]
ORDER.insert(ORDER.index("stridemix") + 1, "splitcopy")
_KEY_RULES.append(({"splitcopy"}, re.compile(r"^C-(?:alias|twin)$"), re.compile(r"\s*<-.*$"), ""))
KEY_RULES.append(("splitcopy", r"^C-(?:alias|twin)$", r"\s*<-.*$", ""))

# narrow / padcopy / fallbackdiff (classes 64-66, M-171 / M-169 / M-168, round 18): wired here, after TOOLS / DEPS / REGIONAL / ORDER / KEY_RULES exist.
def ad_narrow(d):
    """narrow_audit.py (class 64, M-171): a pointer-width value (`uptr`/`sptr`/`long`/`size_t`) converted to a 32-bit or narrower integer without a cast, from GCC's
    -Wconversion. key = N-<class>|file|function|`(rank) DEST OP EXPR` (the tool's own row key; a repeat of one statement in a function carries ` #2`). high / med / low as the
    tool ranks the row (`value`: strong or weak evidence of an address; `index`: a pointer difference); a row of narrow_triage.json (`(triaged)` in the key) and the `offset`
    class (a constant by construction) are info. Evidence (strong/weak, defs, later reads) is in the tool's --json only."""
    out = []
    for r in d:
        rank = "triaged" if r.get("triage") else r["rank"]
        out.append(F("N-" + r["cls"], r["file"], r["fn"], _tri_msg(rank, r["key"]), _TRI_SEV[rank], r.get("line")))
    return out


def ad_padcopy(d):
    """padcopy_audit.py (class 65, M-169): a whole-struct copy (assignment, or memcpy of sizeof) whose type has host-only padding (LP64 holes retail does not have) and
    whose source is a local record, a by-value parameter or a call result that nothing writes whole. key = P-copy|file|function|`(rank) T`: `source` -> `destination`.
    high = the destination is a static object (directly, or through a pointer parameter that some caller feeds with a static), med = a pointer of unknown origin or a
    parameter nobody feeds a static; low (memory behind a pointer of unknown origin) is info; a row of padcopy_triage.json is info, `(triaged)` in the key. The tool exits
    1 while a high or med row is open (OK_RC)."""
    sev = {"high": "high", "med": "med", "low": "info", "triaged": "info"}
    return [F("P-copy", r["file"], r["fn"], _tri_msg(r["rank"], "`%s`: `%s` -> `%s`" % (r["T"], r["src"], r["dst"])), sev[r["rank"]], r.get("line")) for r in d]


def ad_fallbackdiff(d):
    """fallbackdiff_audit.py (class 66, M-168): a source file behind a weak USA fallback unit that compiles to another host object for USA and for PAL. Only the rows the
    PAL link takes from the USA-built member count (scope `weak`; the thousands of `built-for-PAL` and `pal-listed` rows are the arm files and the PAL-defined names, info
    in the tool and not rows here). key = FB-weak|file|symbol|(high|triaged) ...: high = open, info = covered by a PAL-compiled definition (fallbackdiff_known.json). FB-nocompile =
    a file that does not compile for one of the versions (high: the port could not build it either)."""
    out = []
    for f in d["results"]:
        for r in f["rows"]:
            if f["status"] == "nocompile":
                out.append(F("FB-nocompile", f["file"], r["symbol"], "does not compile for USA or PAL <- %s" % r["cause"], "high"))
            elif r["scope"] == "weak":
                rank = "triaged" if r.get("covered_by") else "high"
                out.append(F("FB-weak", f["file"], r["symbol"], _tri_msg(rank, "weak USA fallback symbol differs between the USA and the PAL host object", "%s%s" % (
                    r["cause"], "; covered by " + r["covered_by"] if r.get("covered_by") else "")), _TRI_SEV[rank]))
    return out


TOOLS["narrow"] = ("narrow_audit.py", [], ad_narrow, None)
DEPS["narrow"] = ["narrow_triage.json", "version_manifest.py", "portflags.py", "portflags.json"]
OK_RC["narrow"] = (0, 1)         # exit 1 while an untriaged row is open
ORDER.insert(ORDER.index("gccsweep") + 1, "narrow")
TOOLS["padcopy"] = ("padcopy_audit.py", [], ad_padcopy, None)
DEPS["padcopy"] = ["padcopy_triage.json"]
OK_RC["padcopy"] = (0, 1)        # exit 1 while a high or med row is open
REGIONAL.add("padcopy")
ORDER.insert(ORDER.index("narrow") + 1, "padcopy")
TOOLS["fallbackdiff"] = ("fallbackdiff_audit.py", [], ad_fallbackdiff, None)
DEPS["fallbackdiff"] = ["fallbackdiff_known.json", "version_manifest.py", "portflags.py", "portflags.json"]
OK_RC["fallbackdiff"] = (0, 1)   # exit 1 while a weak row is open
ORDER.insert(ORDER.index("padcopy") + 1, "fallbackdiff")
for _t in ("narrow", "padcopy", "fallbackdiff"):
    _KEY_RULES.append(({_t}, re.compile(r"^(?:N-|P-copy|FB-)"), re.compile(r"\s*<-.*$"), ""))
    KEY_RULES.append((_t, r"^(?:N-|P-copy|FB-)", r"\s*<-.*$", ""))

# usalabel (class 63, round 15; font_b_regional.c:1511): wired round 18 after the six held / fixed rows got their verdicts.
def ad_usalabel(d):
    """usalabel_audit.py (class 63): a dtk address name of the USA build that a PAL fragment / PAL arm names in its host view, that PAL has no object of and that no file
    of the PAL compile set defines (the port needs a --defsym). high = a use with a proved PAL candidate (twin / shift), med = a use without one (value / unresolved);
    decl-only rows (low) are not reported. key = U-label|file|name|(rank) message without the candidate (witness: KEY_RULES); a row of usalabel_triage.json is info,
    `(triaged)` in the key.
    The tool exits 0 whatever the rows are."""
    out = []
    for r in d:
        if r["rank"] not in ("high", "med"):
            continue
        rank = "triaged" if r.get("triaged") else r["rank"]
        cand = ", ".join(c["name"] + ("+%#x" % c["addend_delta"] if c["addend_delta"] else "") for c in r["candidates"]) or "none"
        out.append(F("U-label", "src/" + r["file"], r["name"], _tri_msg(rank, "USA label named in PAL host code", "PAL candidate %s (%s)" % (cand, r["verdict"])),
                     _TRI_SEV[rank], r.get("line")))
    return out


def _usalabel_root():
    """The tree that holds build/GFZP01/config.json and the split objects (usalabel_audit.py --root): this one, else, in a work copy, the checkout its `orig` link
    points into (read only; the tool writes nothing there)."""
    for r in (ROOT, (ROOT / "orig").resolve().parent):
        if (r / "build" / "GFZP01" / "config.json").exists():
            return r
    return ROOT


TOOLS["usalabel"] = ("usalabel_audit.py", ["--root", str(_usalabel_root())], ad_usalabel, None)
DEPS["usalabel"] = ["usalabel_triage.json", "version_manifest.py", "paltwin.py", "portflags.json"]
ORDER.insert(0, "usalabel")      # ~14 min on a quiet machine: first, so that the pool is never waiting for it
_KEY_RULES.append(({"usalabel"}, re.compile(r"^U-label$"), re.compile(r"\s*<-.*$"), ""))
KEY_RULES.append(("usalabel", r"^U-label$", r"\s*<-.*$", ""))

# alloczero / ptrmask / partinit (classes 69 / 68 / 67, M-166 + M-170 / M-165 / M-161), round 19: wired here, after TOOLS / DEPS / REGIONAL / ORDER / KEY_RULES exist.
# (narrow, padcopy, fallbackdiff and usalabel above take the same shape since r900.)
# The three exit 1 while a high or med row is open and key their rows `file|function|expression`; their --json holds every row, triaged and low ones too. A row of the
# tool's triage file is `info` AND carries `(triaged)` in its key message, an open row carries its rank (`(med)`): the baseline compares keys, not severities, so with the same
# key a triage entry that is removed (or whose `key` stops matching), or a rank that rises, would stay "known" and the open row would never be NEW; with the marker it is a key
# of its own and printed.
_TRI_SEV = {"high": "high", "med": "med", "low": "low", "info": "info", "triaged": "info"}


def _tri_msg(rank, head, witness=None):
    """`head` is the finding, `witness` what the tool followed (after `<-`: KEY_RULES drops it from the key). The key carries the tool's rank of the row (`(med)`), or `(triaged)`
    when its triage file clears it: a row whose rank rises (a reader appears, a PAL file starts to reach past the host object) is then a NEW key, not the known one."""
    return "(%s) %s" % (rank, head) + ("" if witness is None else " <- %s" % witness)


def ad_alloczero(d):
    """alloczero_audit.py (class 69, M-166 / M-170): an allocator that hands out memory as its last user left it, and the callers that read a block before they write it.
    key = A-zero|file|caller-or-*|`allocator` ...: file and function are the CALLER's; an allocator-level row (function `*`, file the allocator's) says that the allocator
    never clears (or clears on some paths) on the host and no caller proved a read; a caller-level row (high: the caller loads a member it did not write, med: it hands the
    block to a callee that does) names the allocator it takes the block from. The counts of call sites (`N call site(s): ...`) are witnesses (`<-`). A row of
    alloczero_triage.json is info, `(triaged)` in the key. The tool exits 1 while a high or med row is open (OK_RC)."""
    out = []
    for r in d["rows"]:
        head = "`%s` allocator" % r["alloc"] if r["fn"] == "*" else "block of `%s`" % r["alloc"]
        out.append(F("A-zero", r["file"], r["fn"], _tri_msg(r["rank"], head, r["msg"]), _TRI_SEV[r["rank"]], r.get("line")))
    return out


def ad_ptrmask(d):
    """ptrmask_audit.py (class 68, M-165): a 32-bit address mask or constant applied to a pointer-width value (`mask`, `cast32`, `ulmask`, `sentinel`, `regaddr`,
    `regcast`), and the slot it is stored in. key = PM-<cat>|file|function|`expression` (the tokens of the mask site; the readers, the destination and the counts are
    witnesses after `<-`). high = a store of the site into a slot some code reads back as a pointer (the M-165 pair), med = the value lands in a pointer-width
    destination or a hardware register nobody reads, low = the others; a row of ptrmask_triage.json is info, `(triaged)` in the key. The tool exits 1 while a high
    or med row is open."""
    return [F("PM-" + r["cat"], r["file"], r["fn"], _tri_msg(r["rank"], "`%s`" % r["key"], r["msg"]), _TRI_SEV[r["rank"]], r.get("line")) for r in d]


def ad_partinit(d):
    """partinit_audit.py (class 67, M-161): members of a local record that no statement writes, copied into persistent memory. key = P-partinit|file|function|`T` `local:members`
    (the sinks are witnesses after `<-`). high = the destination is a static / global object or a heap pool, med = a destination of unknown origin, low = strict-only rows;
    a row of partinit_triage.json (empty on HEAD) is info, `(triaged)` in the key. The tool exits 1 while a high or med row is open."""
    return [F("P-partinit", r["file"], r["fn"], _tri_msg(r["rank"], "`%s` `%s`" % (r["T"], r["key"]), r["msg"]), _TRI_SEV[r["rank"]], r.get("line")) for r in d]


TOOLS["alloczero"] = ("alloczero_audit.py", [], ad_alloczero, None)
DEPS["alloczero"] = ["alloczero_triage.json"]
OK_RC["alloczero"] = (0, 1)      # exit 1 while a high or med row is open
REGIONAL.add("alloczero")
ORDER.insert(ORDER.index("usalabel") + 1, "alloczero")
TOOLS["ptrmask"] = ("ptrmask_audit.py", [], ad_ptrmask, None)
DEPS["ptrmask"] = ["ptrmask_triage.json"]
OK_RC["ptrmask"] = (0, 1)        # exit 1 while a high or med row is open
REGIONAL.add("ptrmask")
ORDER.insert(ORDER.index("usalabel") + 1, "ptrmask")       # ~2 min cold on a quiet machine (7 min at load 40): first, so that the pool is never waiting for it
TOOLS["partinit"] = ("partinit_audit.py", [], ad_partinit, None)
DEPS["partinit"] = ["partinit_triage.json"]
OK_RC["partinit"] = (0, 1)       # exit 1 while a high or med row is open
REGIONAL.add("partinit")
ORDER.insert(ORDER.index("usalabel") + 1, "partinit")      # 2-4 min cold
for _t, _c in (("alloczero", r"^A-zero$"), ("ptrmask", r"^PM-"), ("partinit", r"^P-partinit$")):
    _KEY_RULES.append(({_t}, re.compile(_c), re.compile(r"\s*<-.*$"), ""))
    KEY_RULES.append((_t, _c, r"\s*<-.*$", ""))

# versionsize (class 66, M-168, round 18): wired round 19. Same-file USA/PAL host sizes of src/dol/data and of the 715 REL USA fallback members (--scope all) and, with the dtk
# objects of PAL's split, the kept host definition against PAL's retail extent (--retail).
def _src(f):
    return f if str(f).startswith("src/") else "src/" + str(f)


def ad_versionsize(d):
    """versionsize_audit.py (M-168): a data object whose HOST size is not PAL's. `rows` = the same file compiled for USA and PAL gives two sizes (key VS-same|file|symbol; high
    while no PAL compile file defines the symbol under PAL, info and `(triaged)` when `covered_by` names it); `retail` = the definition the PAL link keeps against PAL's retail
    extent (key VS-<kind>|file|symbol with kind smaller-than-usa / smaller-than-retail / retail-only; info and `(triaged)` when the tool's triage clears it: same-as-usa or a
    versionsize_known.json verdict, else high, retail-only med because the extent may be a gap); a file that does not compile for both versions (VS-nocompile) is med (not audited;
    the two port-replaced files are seeded known). The sizes are witnesses (`<-`), not part of the key. The tool exits 1 while a row is open (OK_RC)."""
    out = []
    for r in d.get("rows", []):
        cov = r.get("covered_by")
        out.append(F("VS-same", _src(r["file"]), r["symbol"], _tri_msg("triaged" if cov else "high", "host size differs between USA and PAL", "USA %#x, PAL %#x%s" % (
            r["usa"], r["pal"], ", defined for PAL in " + cov if cov else "")), "info" if cov else "high"))
    for r in d.get("retail", []):
        tri = r.get("triage")
        sev = "info" if tri else ("med" if r["kind"] == "retail-only" else "high")
        out.append(F("VS-" + r["kind"], _src(r["file"]), r["symbol"], _tri_msg("triaged" if tri else sev, "host object of the PAL link against PAL's retail extent",
                                                                              "host %#x, extent %#x (%s), USA %s%s" % (r["host"], r["retail_extent"], r["basis"], "-" if r.get("usa_size") is None
                                                                                                                      else "%#x" % r["usa_size"], ", " + tri["verdict"] if tri else "")), sev))
    for f in list(d.get("failed", [])) + list(d.get("retail_failed", [])):
        out.append(F("VS-nocompile", _src(f), "", "does not compile for both versions: the file is not audited", "med"))
    return out


def _pal_build_root():
    """The tree that holds the dtk objects of PAL's split (build/GFZP01/obj; versionsize_audit.py --retail --pal-build): this one, else, in a work copy, the checkout its
    `orig` link points into (read only). None when there is none: the retail pass is left out."""
    for r in (ROOT, (ROOT / "orig").resolve().parent):
        if (r / "build" / "GFZP01" / "obj").is_dir():
            return r
    return None


_VS_BUILD = _pal_build_root()
TOOLS["versionsize"] = ("versionsize_audit.py", ["--scope", "all"] + (["--retail", "--pal-build", str(_VS_BUILD / "build" / "GFZP01")] if _VS_BUILD else []), ad_versionsize, None)
DEPS["versionsize"] = ["versionsize_known.json", "../../docs/pal_ownership_GFZP01.json", "palextent_audit.py", "palextent_known.json", "usabytes_audit.py", "linkcheck.py",
                       "version_manifest.py", "portflags.py", "portflags.json"]
OK_RC["versionsize"] = (0, 1)    # exit 1 while a row is open
ORDER.insert(ORDER.index("usalabel") + 1, "versionsize")   # ~3 min cold on a quiet machine (the retail pass fills linkcheck's compile cache once)
_KEY_RULES.append(({"versionsize"}, re.compile(r"^VS-"), re.compile(r"\s*<-.*$"), ""))
KEY_RULES.append(("versionsize", r"^VS-", r"\s*<-.*$", ""))

# palextent (class 66, M-168, round 17): wired round 19. The host size of every PAL data name against PAL's retail extent, and FZGX_OWNER views past the host object.
def ad_palextent(d):
    """palextent_audit.py (M-168): `rows` kind host-smaller (key PE-host-smaller|file|name): rank high is the tool's own open row (high; info and `(triaged)` with a
    palextent_known.json entry), rank medium (a host object smaller than PAL's extent that no PAL file reaches past, or reaches through an alias) is info (the tool does not count it open);
    its rank low and the host-larger / equal rows (thousands, LP64 pointers and covered gaps) are not rows here. `aliases` kind alias-past (a FZGX_OWNER view past the host
    object: high, info and `(triaged)` with an entry) and alias-retail (the view is wider than PAL's object: info). A file that does not compile for PAL is PE-nocompile (med: the file is not audited; the two port-replaced files are seeded known).
    Extents and sizes are witnesses (`<-`). The tool exits 1 while a high host-smaller or an alias-past row is open (OK_RC)."""
    out = []
    for r in d.get("rows", []):
        if r["kind"] != "host-smaller" or r.get("rank") not in ("high", "medium"):
            continue
        tri = r.get("triage")
        out.append(F("PE-host-smaller", _src(r["file"]), r["name"], _tri_msg("triaged" if tri else r["rank"], "%s object smaller than PAL's retail extent" % r["role"],
                                                                              "host %#x, retail %#x (%s), %d user(s)%s" % (r["host"], r["retail"], r["basis"], r["users_n"],
                                                                                                                         ", " + tri["verdict"] if tri else "")),
                     ("info" if tri else "high") if r["rank"] == "high" else "info"))
    for r in d.get("aliases", []):
        if r.get("kind") not in ("alias-past", "alias-retail"):
            continue
        tri = r.get("triage")
        out.append(F("PE-" + r["kind"], _src(r["file"]), r["owner"], _tri_msg("triaged" if tri else "open", "FZGX_OWNER view past the object",
                                                                              "view end %#x (%s+%#x), host %s, retail %s%s" % (r["end"], r["last_view"], r["last_off"], "?" if r["host"] is None
                                                                                                                             else "%#x" % r["host"], "?" if r["retail"] is None else "%#x" % r["retail"],
                                                                                                                             ", " + tri["verdict"] if tri else "")),
                     ("info" if tri else "high") if r["kind"] == "alias-past" else "info"))
    for f in d.get("failed", []):
        out.append(F("PE-nocompile", _src(f), "", "does not compile for PAL: the file is not audited", "med"))
    return out


TOOLS["palextent"] = ("palextent_audit.py", [], ad_palextent, None)
DEPS["palextent"] = ["palextent_known.json", "../../docs/pal_ownership_GFZP01.json", "linkcheck.py", "version_manifest.py", "portflags.py", "portflags.json"]
OK_RC["palextent"] = (0, 1)      # exit 1 while a high host-smaller or an alias-past row is open
ORDER.insert(ORDER.index("versionsize") + 1, "palextent")     # after versionsize: its compile cache (linkcheck's) is the one versionsize --retail fills
_KEY_RULES.append(({"palextent"}, re.compile(r"^PE-"), re.compile(r"\s*<-.*$"), ""))
KEY_RULES.append(("palextent", r"^PE-", r"\s*<-.*$", ""))

# stream S-proved rows name the regional fragment the buffer comes from (`src/rel/title/operation_regional.c`): a generated-path witness, not part of the finding (r810)
# flagbits (class 75, P5, round 900): wired here, after TOOLS / DEPS / ORDER / KEY_RULES exist, so that the whole audit is one hunk. Not REGIONAL: the tool reads
# the PAL and JP compile sets itself.
def ad_flagbits(d):
    """flagbits_audit.py (class 75): a host caller of the PAL / JP build passes a constant to an argument whose bits that region numbers differently (the retail
    twin callers pass other words, or the callee tests other bits). key = FB-arg|file|function|`(rank) VERSION callee argument N` (the constants are a witness:
    KEY_RULES). high = the host passes USA's word, med = a word neither twin passes or an argument that is not resolved, low = region words missing / nothing to
    compare; a row of flagbits_triage.json is info, `(triaged)` in the key. A version whose split is not there (build/<V>/config.json: `configure.py --version <V> &&
    ninja build/<V>/config.json`, then configure GFZE01 again) is an FB-nobuild row, never zero rows. The tool exits 1 while a high or med row
    is open and 3 when a version was not audited (OK_RC)."""
    out = []
    for r in d["rows"]:
        tri = r.get("triaged")
        out.append(F("FB-arg", r["file"], r["fn"], _tri_msg("triaged" if tri else r["rank"], "%s `%s` argument %d" % (r["version"], r["callee"], r["arg"] + 1),
                                                            r["why"]), "info" if tri else r["rank"], r.get("line")))
    for v in d.get("skipped", []):
        out.append(F("FB-nobuild", "config/%s/config.yml" % v, "", "%s not audited: build/%s/config.json is missing" % (v, v), "low"))
    return out


TOOLS["flagbits"] = ("flagbits_audit.py", [], ad_flagbits, None)
DEPS["flagbits"] = ["flagbits_triage.json", "version_manifest.py", "paltwin.py", "portflags.py", "portflags.json"]
OK_RC["flagbits"] = (0, 1, 3)    # exit 1 while a high or med row is open, 3 when a version has no split
ORDER.insert(ORDER.index("usalabel") + 1, "flagbits")
_KEY_RULES.append(({"flagbits"}, re.compile(r"^FB-arg$"), re.compile(r"\s*<-.*$"), ""))
KEY_RULES.append(("flagbits", r"^FB-arg$", r"\s*<-.*$", ""))

_KEY_RULES.append(({"stream"}, re.compile(r"^S-"), re.compile(r"\s+src/rel/\S+_regional\.c"), ""))
KEY_RULES.append(("stream", r"^S-", r"\s+src/rel/\S+_regional\.c", ""))

# filecopy (class 76, M-177, r900): wired here in one hunk, after TOOLS / DEPS / REGIONAL / ORDER / KEY_RULES exist.
def ad_filecopy(d):
    """filecopy_audit.py (class 76): a fixed-size copy out of a file that does not look at the file's length. key = F-copy|file|function|`(rank) dest` <- copy(`source`,
    `size`) (a pointer into an archive member or a loaded file) or F-read|file|function|`(rank) dest` <- reader(`file`, `size`) (a read whose size is not the file's
    length); no line numbers. F-copy with a constant, parameter or mixed size is high, a data size med; F-read with a constant, parameter or mixed size is med, a data
    size low; a size compared with the length is info; a row of filecopy_triage.json is info and `(triaged)` in the key."""
    sev = {"high": "high", "med": "med", "low": "low", "info": "info"}
    return [F(r["cls"], r["file"], r["fn"], "(%s) %s" % ("triaged" if r.get("triaged") else r["rank"], r["msg"]), sev[r["rank"]], r.get("line")) for r in d]


TOOLS["filecopy"] = ("filecopy_audit.py", ["--all"], ad_filecopy, None)
DEPS["filecopy"] = ["filecopy_triage.json"]
REGIONAL.add("filecopy")
ORDER.insert(ORDER.index("usalabel") + 1, "filecopy")


# cellview (class 81, M-179): views of one object reached through the same pointer cell. Wired here, after TOOLS / DEPS / REGIONAL / ORDER exist.
def ad_cellview(d):
    """cellview_audit.py (class 81, M-179): two records that a pointer to one place reached from a global is declared, cast or stored as put a
    member of the same retail offset at different host offsets (`StageDst.pos` at 0xC against the placement's at 0x10, winning.c). The link is
    the cell, not a cast or a name: viewshift_audit did not pair them. key = C-cell|file|function|`View.member` against `Other` (the offsets and
    the cell are a witness: KEY_RULES). high = written, med = read, low = address taken; a row of cellview_triage.json is info."""
    return [F("C-cell", r["file"], r["fn"], "`%s.%s` against `%s` <- %s [%s]" % (r["view"], r["member"], r["other"], r["msg"], r["cell"]),
              r["sev"], r.get("line")) for r in d]


TOOLS["cellview"] = ("cellview_audit.py", [], ad_cellview, None)
DEPS["cellview"] = ["cellview_triage.json", "viewshift_audit.py"]
REGIONAL.add("cellview")
ORDER.insert(ORDER.index("viewshift") + 1, "cellview")
_KEY_RULES.append(({"cellview"}, re.compile(r"^C-"), re.compile(r"\s*<-.*$"), ""))
KEY_RULES.append(("cellview", r"^C-", r"\s*<-.*$", ""))


def ad_countread(d):
    """countread_audit.py (class 80, M-178, r910): a callee reaches more bytes behind a pointer than the local handed in holds, the count coming from a `sizeof`, a loop
    bound or an argument of the call. key = S-count-read|S-count-write, file, function, `callee#argi local` (`loop local` for a loop of the function itself); no line numbers,
    no byte counts. write = high, read = med; a row of countread_triage.json is info, `(triaged)` in the key."""
    out = []
    for r in d:
        head = "`%s#%d` `%s`" % (r["callee"], r["argi"], r["local"]) if r["callee"] else "loop `%s`" % r["local"]
        rank = "triaged" if r.get("why") else "high" if r["cls"] == "S-count-write" else "med"
        out.append(F(r["cls"], r["file"], r["fn"], _tri_msg(rank, head, "%s of %s bytes [%s]" % (r["ext"], r["avail"], r["via"])), _TRI_SEV[rank], r.get("line")))
    return out


TOOLS["countread"] = ("countread_audit.py", [], ad_countread, None)
DEPS["countread"] = ["countread_triage.json", "stack_audit.py"]
REGIONAL.add("countread")
ORDER.insert(ORDER.index("usalabel") + 1, "countread")      # ~10 min cold with --regional, two workers on a loaded machine
_KEY_RULES.append(({"countread"}, re.compile(r"^S-count-"), re.compile(r"\s*<-.*$"), ""))
KEY_RULES.append(("countread", r"^S-count-", r"\s*<-.*$", ""))

def ad_armcalls(d):
    """armcalls.py: a PAL/JP host build that does not follow the version's code (a statement behind a macro only MWCC
    defines). key = A-calls|A-str|A-const|A-only|A-usa|A-pp, file, function, "<version> <signal>: what differs"; a row of
    armcalls_triage.json is info."""
    return [F(r["cls"], r["file"], r["fn"], r["msg"], "info" if r["rank"] == "triaged" else r["rank"]) for r in d]


TOOLS["armcalls"] = ("armcalls.py", [], ad_armcalls, "pos")
DEPS["armcalls"] = ["armcalls_triage.json", "linkcheck.py", "regunits.py", "version_manifest.py"]
ORDER.insert(ORDER.index("linkcheck") + 1, "armcalls")      # ~3 min cold, gcc -E only
KEY_GUARD_OK.append(("armcalls", r"^A-", "digits", "the constants a version adds or drops are the finding itself"))
_KEY_RULES.append(({"armcalls"}, re.compile(r"^A-pp$"), re.compile(r"failed: .*$"), "failed"))     # gcc's file:line and text
KEY_RULES.append(("armcalls", r"^A-pp$", r"failed: .*$", "failed"))

def ad_protowidth(d):
    """protowidth_audit.py: the integer width / signedness of a call as declared at the call against the definition.
    key = W-*|C-*, file of the call, caller, "callee: why"; a row of protowidth_triage.json is info. The N-* and S-* rows
    (about 1,700: nothing to fix by themselves) are the tool's own listing."""
    return [F(r["check"], r["file"], r["caller"], f"{r['fn']}: {r['why']}", r["severity"], r["line"]) for r in d
            if r["check"].startswith(("W-", "C-"))]


def ad_rowcount(d):
    """rowcount_audit.py: a table indexed by the language word or the machine class with fewer host rows than the
    version's largest value; a row of rowcount_triage.json is info."""
    return [F(r["check"], r["file"], r["fn"], r["why"], r["severity"], r["line"]) for r in d]


TOOLS["protowidth"] = ("protowidth_audit.py", ["--version", "GFZP01", "--asm"], ad_protowidth, None)
TOOLS["rowcount"] = ("rowcount_audit.py", ["--version", "GFZP01"], ad_rowcount, None)
DEPS["protowidth"] = ["protowidth_triage.json", "regunits.py", "portflags.py", "portflags.json"]
DEPS["rowcount"] = ["rowcount_triage.json", "regunits.py", "portflags.py", "portflags.json"]
OK_RC["protowidth"] = OK_RC["rowcount"] = (0, 1)      # exit 1 while a row is open
ORDER.insert(ORDER.index("armcalls") + 1, "protowidth")      # ~100 s, GCC -S of the call sites with --asm
ORDER.insert(ORDER.index("armcalls") + 2, "rowcount")        # ~45 s
KEY_GUARD_OK.append(("protowidth", r"^[WCNS]-", "digits", "the parameter number and the widths are the finding itself"))
KEY_GUARD_OK.append(("rowcount", r"^R-", "digits", "the row counts are the finding itself"))

# --- seeded triage of docs/PORTABLE_TYPES.md (applied to keys that are new to the baseline file) ---------------
# (tool, class regex, file regex, severity or None, verdict, reason)
_R130 = "666ade49 (r130): byteorder/evalorder/stack leftovers cleared with evidence"
SEEDS = [
    # rawaddr (class 46, r710): the 11 HIGH rows of r700 are the console's own low-memory accesses in src/dol; the port's archive link
    # (game_archive.py) leaves out every object that defines a symbol the port defines (`port_clash`), and these objects do. Name-level proof:
    # the definitions at column 0 of each file against src/platform/** of the port (linkcheck.py --all lists them as L-dropped).
    ("versionsize", r"^VS-nocompile$", r"^src/dol/(?:av/mmu|os/OSLink)\.c$", None, "known",
     "r19: the port replaces the object (probe_build.PORT_REPLACED / os_mmu.c: dol/os/OSLink.c by src/platform/os/os_module.c, dol/av/mmu.c by os_mmu.c), so GCC's failure on the file "
     "leaves no host data object unaudited"),
    ("palextent", r"^PE-nocompile$", r"^src/dol/(?:av/mmu|os/OSLink)\.c$", None, "known",
     "r19: the port replaces the object (probe_build.PORT_REPLACED / os_mmu.c: dol/os/OSLink.c by src/platform/os/os_module.c, dol/av/mmu.c by os_mmu.c), so GCC's failure on the file "
     "leaves no host data object unaudited"),
    ("rawaddr", r"^P-cast$", r"^src/dol/os/OSLink\.c$", "high", "harmless",
     "r710: dol/os/OSLink.c is probe_build.PORT_REPLACED (src/platform/os/os_module.c defines OSLink, OSLinkFixed, OSUnlink and fn_8000DD68): "
     "the store to 0x800030D0 is never compiled for the port"),
    ("rawaddr", r"^P-cast$", r"^src/dol/(?:ar/ar|card/CARDBios|dvd/dvd|dvd/dvdfs|os/OSReboot)\.c$", "high", "harmless",
     "r710: the port drops this object (a symbol it defines is defined by the port: ar.c ARInit/ARAlloc/ARFree/ARStartDMA, CARDBios.c "
     "CARDInit/fn_8002A7C4/CARDGetResultCode, dvd.c DVDInit/fn_80019C48/DVDReadAbsAsyncPrio, dvdfs.c DVDOpen/DVDClose/DVDConvertPathToEntrynum, "
     "OSReboot.c OSSetSaveRegion/OSGetSavedRegion), so the OS low-memory / ARAM-size / reboot-buffer address is never reached on the port"),
    ("rawaddr", r"^P-cast$", r"^src/dol/db/db\.c$", "high", "known",
     "r710: db.c defines no symbol the port defines, but nothing the archive keeps references it: DBInit is called from the asm of __start.c "
     "(not linked: the launcher owns main) and DBPrintf/__DBIsExceptionMarked from OS.c, which the port drops (it defines OSInit); the handler "
     "__DBExceptionDestination is installed only by DBInit into the debug-interface hardware word. To check with `nm` on the game's ELF"),
    ("rawaddr", r"^P-cast$", r"^src/rel/main_rel/car\.c$", "med", "known",
     "r710: leading words of two `static void *` tables (lbl_1_data_1FEAC `\"ERRO\"`, `\"R\\0\"`, 0x080C0D10, 0x12170000; lbl_1_data_1FFB8 `\"LAP\"`) "
     "are text or packed bytes, not addresses; both statics are named nowhere else in src/ and include/ (grep, r710): dead data on the host"),
    ("rawaddr", r"^I-", r"^src/dol/(?:av/game_main|adx/ax_rna|gx/GXAttr|gx/GXInit|trk/targimpl)\.c$", "med", "harmless",
     "r710: the 0x80000000 is a sign/flag bit or a PowerPC opcode word (cntlzw of `(1 << 31) - code`, an AXRNA handle tag, a GX VAT/CP bit, "
     "`(reg << 21) | 0xC8030000` is an lfd instruction), stored in an integer: not an address"),
    ("rawaddr", r"^I-", r"^src/dol/trk/dolphin_trk\.c$", "med", "harmless",
     "r710: TRK's physical-to-cached conversion `(addr & 0x3FFFFFFF) | 0x80000000` (fn_8008D028, fn_8008D154): called only from src/dol/trk "
     "(support.c, targimpl.c), the debugger stub; the conversion of a debugger-supplied address is not a game pointer"),
    ("rawaddr", r"^I-store$", r"^src/dol/av/mmu\.c$", "med", "harmless",
     "r710: fn_800071B8 (the arena's uncached base `(arena & 0x0FFFFFFF) | 0xC0000000`) is defined by the port too (os_mmu.c): av/mmu.c is dropped, "
     "and gccone fails on it (linkcheck L-compile, `asm`)"),
    ("rawaddr", r"^I-", r"^src/rel/(?:customize/emblem|main_rel/archive|main_rel/game_b|pilotpoint/pilotpoint|sel/sel)\.c$", "med", "harmless",
     "r710: bit 31 / bits 30-31 of a flag word set or tested (`flags | 0x80000000`, `count | (1 << 31)`), stored in an integer: not an address"),
    ("blobword", r"^W-float$", r"^src/dol/data/lbl_(?:8012B938|8012D9B8)\.c$", None, "harmless",
     "r660: the AHX synthesis window and transform tables (lbl_801319E0, lbl_8012B938) are big-endian float bytes by design: "
     "fn_80053BFC copies them to their aligned host buffers and converts them in place (AHX_TABLE_TO_HOST) before any f32 read"),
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
    ("twin", r"^T-(marker-missing|marker-fewer|alias-missing)$", ".", None, "known",   # r820: host-conditional left the seed: a host arm the PAL twin lacks is a defect to read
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

_STAMP = {}      # path -> [mtime_ns, size, sha1 of the content]: a file is read again only when its (mtime, size) moved
_STAMP_DIRTY = []


def stamp(tops):
    """sha1 over the path and the CONTENT of every .c .h .json .py .sh under `tops` (it used to hold the mtimes: a checkout, a
    rebuild of generated headers or a `touch` made every audit run again for nothing). The content hash of a file is kept in
    <cache-dir>/memo.json by (mtime, size), so a run reads only what changed."""
    h = hashlib.sha1()
    for top in tops:
        for dp, dn, fn in os.walk(ROOT / top):
            dn.sort()
            for f in sorted(fn):
                if f.endswith((".c", ".h", ".json", ".py", ".sh")):
                    p = os.path.join(dp, f)
                    try:
                        st = os.stat(p)
                        e = _STAMP.get(p)
                        if e is None or e[0] != st.st_mtime_ns or e[1] != st.st_size:
                            e = _STAMP[p] = [st.st_mtime_ns, st.st_size, hashlib.sha1(Path(p).read_bytes()).hexdigest()]
                            _STAMP_DIRTY.append(p)
                        h.update(p.encode() + b" " + e[2].encode() + b"\n")
                    except OSError:
                        h.update(p.encode() + b" unreadable\n")
    return h.hexdigest()


def load_memo(cache_dir):
    """The persistent memos of this run: content hashes of the tree (stamp) and parsed modules (_digest)."""
    global _STAMP
    try:
        _STAMP = json.loads((cache_dir / "stamp_memo.json").read_text())
    except (OSError, ValueError):
        _STAMP = {}
    _digest.use_disk_memo(cache_dir / "digest_memo.json")


def save_memo(cache_dir):
    _digest.save_disk_memo()
    if _STAMP_DIRTY:
        try:
            tmp = cache_dir / f"stamp_memo.json.{os.getpid()}.tmp"
            tmp.write_text(json.dumps(_STAMP))
            os.replace(tmp, cache_dir / "stamp_memo.json")
            _STAMP_DIRTY.clear()
        except OSError:
            pass


def file_digest(rel, main=False):
    """Digest of a script of tools/portable (and, for a .py, of the sibling modules it imports: tools/portable/_digest.py) or of a
    data file it reads (bytes). "-" for a file that does not exist."""
    p = PORT / rel
    if not p.exists():
        return "-"
    if p.suffix == ".py":
        return _digest.closure_digest(p, main=main)
    return hashlib.sha1(p.read_bytes()).hexdigest()


def slot_aware(name):
    """True when the audit parses through tools/portable/_clang.py (`scan`, `job_cached`, `slotted`): its parsers take the
    machine-wide CPU slots (FZGX_SLOT_DIR), so it can be given as many workers as there are slots."""
    script = TOOLS[name][0]
    return script.endswith(".py") and any(p.name == "_clang.py" for p in _digest.closure(PORT / script))


def tool_fp(name, base, pstamp):
    """Cache fingerprint of one audit: the sources it reads (`base`, content), its script and the modules it imports (the
    behaviour of the code, not its comments), the files of DEPS, the shared flags, how auditall.py starts it. NOT
    auditall.py itself: the adapters run again on the raw output the cache keeps (`adapter_fp`)."""
    script, extra, _adapter, _fast = TOOLS[name]
    parts = [base, pstamp, file_digest(script, main=True), repr((script, extra, name in NO_JOBS)),
             file_digest("_clang.py"), file_digest("portflags.py"), file_digest("portflags.json"), file_digest("_digest.py")]
    parts += [file_digest(x) for x in DEPS.get(name, [])]
    if name == "gccall":
        parts += [file_digest("gccone.sh"), file_digest("regunits.py")]
    if name in REGIONAL:
        parts.append(file_digest("regunits.py"))
    return hashlib.sha1("\n".join(parts).encode()).hexdigest()


def adapter_fp():
    """Digest of auditall.py (comments and docstrings excluded): the adapters, SEEDS and the key normalisation. A change
    re-reads the raw output kept in the cache; it does not run an audit again."""
    return _digest.closure_digest(Path(__file__).resolve(), main=True)


FULL_EVERY_DAYS = 31      # --since falls back to the full set of audits when its revision is older than this
SINCE_IGNORED = ("docs/", "tests/", ".claude/", "state/portable/audit_baseline.json", "state/portable/tumatch_baseline.json")


def tool_inputs(name):
    """Files (relative to the repository) whose change can change the rows of audit `name`, apart from the sources of the tree
    (src/ include/ config/: every audit reads those): its script and the siblings it imports, DEPS, the shared flags."""
    script = TOOLS[name][0]
    rel = {"tools/portable/" + p.name for p in _digest.closure(PORT / script)}
    rel |= {os.path.normpath("tools/portable/" + x) for x in DEPS.get(name, [])}      # `../../docs/x.json`: a DEPS file of the repository (palextent, versionsize)
    rel |= {"tools/portable/" + x for x in ("_clang.py", "_digest.py", "portflags.py", "portflags.json")}
    if name == "gccall":
        rel |= {"tools/portable/gccone.sh", "tools/portable/regunits.py"}
    if name in REGIONAL:
        rel.add("tools/portable/regunits.py")
    return rel


def wiring_problems():
    """Inconsistencies of the audit table, without running anything: [text]. An audit script of tools/portable that is neither wired
    nor listed in NOT_WIRED with a reason; a stale NOT_WIRED entry; a TOOLS entry missing from ORDER (it would never run) or whose
    script is gone; a DEPS / REGIONAL / NO_JOBS / GCC_PHASE / OK_RC name that is no tool or a DEPS file that is gone; a triage
    file that an audit's own script names and its cache fingerprint (DEPS) does not hold (editing the triage would not re-run it)."""
    out = []
    wired = {v[0] for v in TOOLS.values()}
    for f in sorted(p.name for p in PORT.glob("*_audit.py")):
        if f not in wired and f not in NOT_WIRED:
            out.append(f"{f}: an audit script that is neither in TOOLS nor in NOT_WIRED (wire it, or say why not)")
    for f, why in sorted(NOT_WIRED.items()):
        if not (PORT / f).exists():
            out.append(f"NOT_WIRED {f}: no such script (remove the entry)")
        elif f in wired:
            out.append(f"NOT_WIRED {f}: wired in TOOLS (remove the entry)")
        elif len(why.strip()) < 20:
            out.append(f"NOT_WIRED {f}: the reason is missing or too short")
    dup = sorted({t for t in ORDER if ORDER.count(t) > 1})
    if dup:
        out.append(f"ORDER lists {' '.join(dup)} twice")
    for t in sorted(set(TOOLS) - set(ORDER)):
        out.append(f"{t}: in TOOLS but not in ORDER (the run never starts it)")
    for t in sorted(set(ORDER) - set(TOOLS)):
        out.append(f"{t}: in ORDER but not in TOOLS")
    for t, v in sorted(TOOLS.items()):
        if not (PORT / v[0]).exists():
            out.append(f"{t}: script {v[0]} does not exist")
    for label, names in (("DEPS", DEPS), ("REGIONAL", REGIONAL), ("GCC_PHASE", GCC_PHASE), ("NO_JOBS", NO_JOBS), ("OK_RC", OK_RC)):
        for t in sorted(set(names) - set(TOOLS)):
            out.append(f"{label} names {t!r}, which is no tool")
    for t, deps in sorted(DEPS.items()):
        for x in deps:
            if not (PORT / x).exists():
                out.append(f"DEPS[{t!r}]: {x} does not exist")
    reached = set()
    for t, v in sorted(TOOLS.items()):
        script = PORT / v[0]
        if script.suffix != ".py" or not script.exists():
            continue
        inputs = tool_inputs(t)
        for tri in sorted(set(re.findall(r"\w+_triage\.json", script.read_text(errors="replace")))):
            if "tools/portable/" + tri not in inputs and (PORT / tri).exists():
                out.append(f"{t}: {v[0]} names {tri}, which its cache fingerprint does not hold (add it to DEPS[{t!r}])")
        # what the audit's CODE reaches (r730): a data file or a script of a sibling module, or one the audit starts, is a dependency
        # of the cached rows too (editing it must run the audit again); `inputs` is the script, its imports, DEPS and the shared files
        held = {Path(x).name for x in inputs} | set(DEPS.get(t, []))
        accepted = {f for (t2, f) in READS_OK if t2 == t}
        miss, hit = _reads.missing(script, held, ignore=("auditall.py",), ok=accepted, base=PORT)
        reached |= {(t, f) for f in hit}
        for f, mods in miss:
            out.append(f"{t}: its code reaches {f} (named in {', '.join(mods)}) and its cache fingerprint does not hold it "
                       f"(add it to DEPS[{t!r}], or to READS_OK with the reason it is not read by a run of the audit)")
    for (t, f), why in sorted(READS_OK.items()):
        if t not in TOOLS:
            out.append(f"READS_OK names {t!r}, which is no tool")
        elif (t, f) not in reached and (PORT / TOOLS[t][0]).suffix == ".py":
            out.append(f"READS_OK[{t!r}, {f!r}]: the audit's code no longer reaches {f} (remove the entry)")
        elif len(why.strip()) < 20:
            out.append(f"READS_OK[{t!r}, {f!r}]: the reason is missing or too short")
    return out


def same_behaviour(rev, path):
    """True when `path` (a tools/portable script) has the same parsed code, both as an entry point and as an imported module, in
    revision `rev` and in the working tree (_digest.source_digest): only comments or docstrings changed."""
    p = subprocess.run(["git", "show", f"{rev}:{path}"], capture_output=True, cwd=ROOT)
    if p.returncode or not (ROOT / path).exists():
        return False
    new = (ROOT / path).read_bytes()
    return all(_digest.source_digest(p.stdout, Path(path).name, m) == _digest.source_digest(new, Path(path).name, m)
               for m in (False, True))


def since_affected(rev, names):
    """(set of the audits of `names` whose inputs differ from revision `rev`'s, None), or (None, reason) when every audit must
    run: the revision cannot be read or is older than FULL_EVERY_DAYS, or a changed file may be read by any audit.
    Changed = `git diff --name-only rev` (the working tree against rev, renames as two paths) plus the untracked files.
      * docs/ (but a table in an audit's DEPS as `../../docs/x.json`), *.md, the baselines, tests/, other tools/ directories: no audit reads them;
      * a file of tools/portable/ that is no audit's input (portcheck.py, gate.py, other triage files): none;
      * a file in an audit's inputs (tool_inputs): that audit (and every importer);
      * auditall.py itself and any other path (src/, include/, config/, state/, a new file...): every audit."""
    try:
        def git(*a):
            p = subprocess.run(["git", *a], capture_output=True, text=True, cwd=ROOT)
            if p.returncode:
                raise OSError(p.stderr.strip() or f"git {' '.join(a)} failed")
            return p.stdout.splitlines()
        when = int(git("show", "-s", "--format=%ct", rev)[0])
        changed = set(git("diff", "--name-only", "--no-renames", rev, "--")) | set(git("ls-files", "-o", "--exclude-standard"))
    except (OSError, IndexError, ValueError) as e:
        return None, f"cannot read the changes since the revision ({e})"
    if time.time() - when > FULL_EVERY_DAYS * 86400:
        return None, f"older than {FULL_EVERY_DAYS} days: the full set of audits is due"
    inputs = {t: tool_inputs(t) for t in names}
    affected = set()
    for p in sorted(changed):
        docs_hit = {t for t, i in inputs.items() if p in i} if p.startswith("docs/") else set()
        if docs_hit:
            affected |= docs_hit        # a docs/ table that an audit reads (DEPS `../../docs/...`): the one docs/ change that is an input
            continue
        if p.startswith(SINCE_IGNORED) or p.endswith(".md") or (p.startswith("tools/") and not p.startswith("tools/portable/")):
            continue
        if p.startswith("tools/portable/") and p != "tools/portable/auditall.py":
            if p.endswith(".py") and same_behaviour(rev, p):
                continue        # a comment, a docstring: the digests the caches are keyed on do not see it either
            hit = {t for t, i in inputs.items() if p in i}
            affected |= hit
            continue
        return None, f"{p} may be read by every audit"
    return affected, None


def load_timings(cache_dir):
    try:
        return json.loads((cache_dir / "timings.json").read_text())
    except (OSError, ValueError):
        return {}


def save_timings(cache_dir, timings, results):
    """Wall time of each audit that ran: `secs` of the last run, `full` of the last one that parsed at least half of its
    files (the cost of a cold run, which is what the order of the next run is for)."""
    for r in results:
        if not r.get("ran") or not r["ok"]:
            continue
        sc = r.get("scan") or {}
        miss = sc.get("none", 0) + sc.get("env", 0) + sc.get("dep", 0)
        t = timings.setdefault(r["tool"], {})
        t["secs"] = round(r["secs"], 1)
        if not (sc.get("hit", 0) + miss) or miss * 2 >= sc.get("hit", 0) + miss:
            t["full"] = round(r["secs"], 1)
    try:
        cache_dir.mkdir(parents=True, exist_ok=True)
        (cache_dir / "timings.json").write_text(json.dumps(timings, indent=1, sort_keys=True))
    except OSError:
        pass


def schedule(names, timings):
    """`names` longest first (the audits never timed first, in ORDER's order): the pool starts with the long ones and ends on the
    short ones instead of on one slow audit alone."""
    pos = {t: i for i, t in enumerate(ORDER)}
    return sorted(names, key=lambda t: (0, pos[t]) if t not in timings
                  else (1, -(timings[t].get("full") or timings[t].get("secs") or 0), pos[t]))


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


def read_scanstats(path):
    """{"hit": n, "none": n, "env": n, "dep": n, "off": n, "dep_paths": {path: n}} of the FZGX_SCAN_STATS file of one audit run
    (_clang.py: one line per file the parse cache was asked about)."""
    out = {"hit": 0, "none": 0, "env": 0, "dep": 0, "off": 0, "dep_paths": {}}
    try:
        for ln in Path(path).read_text(errors="replace").splitlines():
            kind, _, detail = ln.partition("\t")
            if kind in out:
                out[kind] += 1
                if kind == "dep":
                    out["dep_paths"][detail] = out["dep_paths"].get(detail, 0) + 1
    except OSError:
        pass
    return out


_LIVE = set()    # process groups of the audits that are running: killed when auditall itself is interrupted


def tool_timeout(name, timings, override=None):
    """Seconds audit `name` may run before it is killed (0: no limit). `override` (--timeout) wins; else TIMEOUT_FACTOR times the
    longer of its last warm and last cold run in `timings` (save_timings), at least TIMEOUT_MIN; an audit with no cold run on record
    gets the generous limit of TIMEOUT_UNTIMED / TIMEOUT_FACTOR times the longest time of any audit."""
    if override is not None:
        return override
    t = timings.get(name)
    if t and t.get("full"):
        return max(TIMEOUT_MIN, int(TIMEOUT_FACTOR * max(t.get("secs") or 0, t["full"])))
    longest = max([max(v.get("secs") or 0, v.get("full") or 0) for v in timings.values()] or [0])
    return max(TIMEOUT_UNTIMED, int(TIMEOUT_FACTOR * longest))


def kill_group(pgid):
    try:
        os.killpg(pgid, signal.SIGKILL)       # the audits fork pools of workers and GCC processes: all of them die together
    except OSError:
        pass


def kill_live(*_):
    for g in list(_LIVE):
        kill_group(g)


def _interrupted(signum, _frame):
    """SIGINT/SIGTERM/SIGHUP of auditall: the audits run in their own process group (so that a timeout can kill all of
    them), the signal of the terminal no longer reaches them."""
    kill_live()
    os._exit(128 + signum)


class ToolTimeout(Exception):
    def __init__(self, out, err, busy, stacks):
        super().__init__("timeout")
        self.out, self.err, self.busy, self.stacks = out or "", err or "", busy, stacks


def group_pids(pgid):
    """pids of the process group `pgid` (Linux /proc: the audits fork pools of workers and compilers)."""
    out = []
    try:
        names = os.listdir("/proc")
    except OSError:
        return out
    for n in names:
        if n.isdigit():
            try:
                st = Path(f"/proc/{n}/stat").read_text()
                if int(st[st.rindex(")") + 2:].split()[2]) == pgid:
                    out.append(int(n))
            except (OSError, ValueError):
                pass
    return out


_BUSY_SRC = re.compile(r"(?:src/|\.fzgx/portable/(?:regfrag|gccsweep_frag|linkcheck_frag)/GFZ[PJ]01/)[\w./+-]+\.c$")


def sources_in_progress(pgid, limit=8):
    """[(source file, number of processes)] the audit's processes hold right now: a `.c` they have open or mapped (libclang maps the file
    it parses, for a moment only: measured on byteorder, 4 distinct files in 135 samples over 14 s) or that is on the command line of a
    process that is not Python (a compiler; a Python worker inherits the list of the whole run). Best effort: for the libclang audits
    the stacks and the progress line are what a timeout reliably gives."""
    cnt = {}
    root = str(ROOT) + "/"
    for pid in group_pids(pgid):
        cands = []
        try:
            cands += [os.readlink(f"/proc/{pid}/fd/{n}") for n in os.listdir(f"/proc/{pid}/fd")]
        except OSError:
            pass
        try:
            cands += [x.split(None, 5)[5].strip() for x in Path(f"/proc/{pid}/maps").read_text(errors="replace").splitlines()
                      if len(x.split(None, 5)) == 6]
            args = Path(f"/proc/{pid}/cmdline").read_bytes().decode(errors="replace").split("\0")
            if "python" not in Path(args[0]).name:
                cands += args
        except OSError:
            pass
        for f in {c.replace(root, "") for c in cands if c.endswith(".c")}:
            if _BUSY_SRC.match(f):
                cnt[f] = cnt.get(f, 0) + 1
    return sorted(cnt.items(), key=lambda x: (-x[1], x[0]))[:limit]


def stack_summary(err, limit=3):
    """The top frames of the Python stacks that faulthandler printed (one `Fatal Python error: Aborted` block per process, see
    abort_group): ["N x func (file:line) <- caller (file:line)"], the most common first."""
    cnt = {}
    for blk in (err or "").split("Fatal Python error: Aborted")[1:]:
        frames = []
        for ln in blk.split("C stack trace")[0].splitlines():
            m = re.match(r'\s+File "([^"]+)", line (\d+) in (\S+)', ln)
            if m:
                frames.append(f"{m.group(3)} ({Path(m.group(1)).name}:{m.group(2)})")
        if frames:
            k = " <- ".join(frames[:2])
            cnt[k] = cnt.get(k, 0) + 1
    return [f"{n} x {k}" for k, n in sorted(cnt.items(), key=lambda x: -x[1])[:limit]]


def abort_group(pgid, per_pid=1.0, most=16):
    """SIGABRT to the Python processes of the group one at a time (faulthandler writes to the shared stderr pipe: two at once interleave
    their stacks), children first. The other processes of the group are left to kill_group."""
    pids = []
    for pid in sorted(group_pids(pgid), reverse=True):
        try:
            if b"python" in Path(f"/proc/{pid}/cmdline").read_bytes().split(b"\0")[0]:
                pids.append(pid)
        except OSError:
            pass
    for pid in pids[:most]:
        try:
            os.kill(pid, signal.SIGABRT)
        except OSError:
            continue
        end = time.time() + per_pid
        while time.time() < end:
            try:
                st = Path(f"/proc/{pid}/stat").read_text()
                if st[st.rindex(")") + 2] in "ZX":
                    break
            except (OSError, ValueError):
                break
            time.sleep(0.05)


def progress_age(path):
    """Seconds since `path` was last written (infinity when it does not exist)."""
    try:
        return time.time() - os.stat(path).st_mtime
    except OSError:
        return float("inf")


def run_limited(cmd, timeout, progress=None, **kw):
    """subprocess.run(cmd, capture_output=True, text=True, **kw) with a time limit that really stops the audit: `run(timeout=)` kills
    only the direct child and then waits for the pipes forever when a worker it forked still holds them. The audit runs in a
    process group of its own; on timeout the files its processes hold are read from /proc, its Python processes get SIGABRT (faulthandler
    prints their stacks), then the whole group SIGKILL, and ToolTimeout carries what was found.
    `progress` (the audit's stats file): past `timeout` the audit goes on while the file was written within STALL_LIMIT seconds (see there),
    for TIMEOUT_HARD seconds at most."""
    p = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, errors="replace",
                         start_new_session=True, **kw)
    _LIVE.add(p.pid)
    started = time.time()
    try:
        try:
            wait = timeout or None
            while True:
                try:
                    out, err = p.communicate(timeout=wait)
                    break
                except subprocess.TimeoutExpired:
                    if progress is None or progress_age(progress) >= STALL_LIMIT or time.time() - started >= TIMEOUT_HARD:
                        raise
                    wait = PROGRESS_POLL
        except subprocess.TimeoutExpired:
            busy = sources_in_progress(p.pid)
            abort_group(p.pid)
            kill_group(p.pid)
            try:
                out, err = p.communicate(timeout=15)
            except subprocess.TimeoutExpired:       # a descendant left the group and keeps the pipes
                p.kill()
                out, err = "", ""
            raise ToolTimeout(out, err, busy, stack_summary(err)) from None
        except BaseException:
            kill_group(p.pid)
            raise
    finally:
        _LIVE.discard(p.pid)
    return subprocess.CompletedProcess(cmd, p.returncode, out, err)


def timeout_message(name, limit, stats, to):
    """What a timed-out audit was doing: the files its processes held when it was stopped, the stacks of its Python processes, how much
    of its parse cache had to be rebuilt (a cold run is slow, a loop is not), else the last lines it printed."""
    msg = f"exceeded the time limit of {limit:.0f} s and was killed with its worker processes (--timeout SECS changes it)"
    if to.stacks:
        msg += "\n  Python stacks when stopped: " + "; ".join(to.stacks)
    prog = [x for x in to.err.splitlines() if re.match(r"\d+/\d+ ", x)]
    if prog:
        msg += f"\n  last progress line of the audit's scan (every 500 files, the files in the order of the run): {prog[-1].strip()[:100]}"
    if to.busy:
        msg += "\n  files held by the audit's processes when stopped (open, mapped or compiled; libclang holds them only for a moment): " + ", ".join(
            f"{f} (x{n})" if n > 1 else f for f, n in to.busy)
    asked = missed = 0
    try:
        for ln in Path(stats).read_text(errors="replace").splitlines():
            kind = ln.partition("\t")[0]
            if kind in ("hit", "none", "env", "off"):
                asked += 1
                missed += kind != "hit"
    except OSError:
        pass
    if asked:
        msg += f"\n  parse cache: {asked} files asked, {missed} had to be parsed (a first run after a change of the sources is slow, not stuck)"
    if not (to.busy or to.stacks):
        tail = [x for x in (to.err + "\n" + to.out).splitlines() if x.strip()][-3:]
        msg += "\n  no file or stack could be read (the audit had not started its scan, or holds no .c file)" + \
               "".join(f"\n  | {x[:200]}" for x in tail)
    return msg


def timeout_hint(name, limit, load, cache_dir, argv):
    """What to do after a timeout (r850): the machine load at the kill, the audit's previous duration (timings.json is written after the run,
    and only for audits that finished, so it still holds the earlier one) and the exact command that runs that audit alone with a larger limit.
    The result goes to <cache-dir>/<tool>.json; the next full run (--write-baseline) reads it from there."""
    t = load_timings(cache_dir).get(name) or {}
    prev = max(t.get("secs") or 0, t.get("full") or 0)
    msg = f"\n  machine load at the kill: {load[0]:.1f} {load[1]:.1f} {load[2]:.1f} (1/5/15 min) on {os.cpu_count()} CPUs"
    msg += (f"\n  previous run of {name}: {t.get('secs', 0):.0f} s last, {t.get('full', 0):.0f} s cold (timings.json)" if prev else
            f"\n  no previous run of {name} in {cache_dir / 'timings.json'}")
    more = int(max(2 * (limit or 0), 3 * prev, 3600))
    cmd = f"nice -n 15 python3 tools/portable/auditall.py --only {name} --timeout {more}"
    for opt in ("--jobs", "--cache-dir", "--baseline"):
        if opt in argv and argv.index(opt) + 1 < len(argv):
            cmd += f" {opt} {argv[argv.index(opt) + 1]}"
    cmd += "".join(f" {o}" for o in ("--no-regional", "--no-scan-cache") if o in argv)
    msg += (f"\n  rerun that audit alone with a larger limit (it keeps its result in {cache_dir / (name + '.json')}, which the full run reads again "
            f"instead of running it while src/ include/ config/ stay unchanged):\n    {cmd}")
    return msg + "\n  once it passes (exit 0 or 1), run the full command again: the baseline is written only when no audit failed"


def run_tool(name, jobs, files, cache_dir, use_cache, fp, from_dir=None, afp="", slots=None, timeout=None, extend=False):
    script, extra, adapter, _fast = TOOLS[name]
    t0 = time.time()
    res = {"tool": name, "ok": False, "findings": [], "secs": 0.0, "cached": False, "error": "", "ran": False, "scan": None}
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
                if c.get("afp") == afp:
                    res.update(ok=True, cached=True, findings=c["findings"])
                    return res
                if "raw" in c:      # only auditall.py changed (an adapter, SEEDS...): read the audit's own output again
                    rows = adapter(c["raw"])
                    cache.write_text(json.dumps({**c, "afp": afp, "findings": rows}))
                    res.update(ok=True, cached=True, findings=rows)
                    return res
        except Exception:  # noqa: BLE001 - a cache that cannot be read, or an adapter that cannot read the kept output: run the audit
            pass
    cache_dir.mkdir(parents=True, exist_ok=True)
    tag = "files" if files else "out"   # a --files run must not overwrite the whole-tree raw output
    out = cache_dir / f"{name}.{tag}.json"
    out.unlink(missing_ok=True)
    stats = cache_dir / f"{name}.scanstats"
    stats.unlink(missing_ok=True)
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
        env["PYTHONFAULTHANDLER"] = "1"  # a stuck audit stopped with SIGABRT prints the Python stack of every process (timeout_message)
        if "--no-scan-cache" in sys.argv:
            env["FZGX_SCAN_CACHE"] = "0"
        env["FZGX_SCAN_STATS"] = str(stats)
        env["FZGX_DIGEST_MEMO"] = str(cache_dir / "digest_memo.json")
        if name == "gccall" and use_cache and "--no-scan-cache" not in sys.argv:    # gccone.sh: a source that compiled OK is kept
            env["FZGX_GCC_CACHE"] = str(cache_dir / "gcc")
        if slots:
            env["FZGX_SLOT_DIR"], env["FZGX_SLOTS"] = str(slots[0]), str(slots[1])
        p = run_limited(cmd, timeout, progress=stats if extend else None, cwd=ROOT, env=env)
    except OSError as e:
        res["error"] = f"cannot start: {e}"
        res["secs"] = time.time() - t0
        return res
    except ToolTimeout as to:
        res["secs"] = time.time() - t0
        res["timeout"] = timeout
        load = os.getloadavg()      # read at the kill: at the end of the run it could be hours stale
        res["error"] = timeout_message(name, timeout, stats, to) + timeout_hint(name, timeout, load, cache_dir, sys.argv[1:])
        if extend and res["secs"] > (timeout or 0) + 120:
            res["error"] += (f"\n  it ran {res['secs']:.0f} s, past its limit: the parse cache was still being filled; it stored no file for "
                             f"the last {progress_age(stats):.0f} s (limit {STALL_LIMIT} s)")
        return res
    res["secs"] = time.time() - t0
    res["ran"] = True
    res["scan"] = read_scanstats(stats)
    tail = "\n".join((p.stderr or "").strip().splitlines()[-12:])
    if script.endswith(".sh"):
        text = p.stdout + p.stderr
        m = re.search(r"gccall: (\d+) files, (\d+) failing", text)
        if not m or int(m.group(1)) == 0:
            res["error"] = f"no 'gccall: N files, F failing' line (rc {p.returncode})\n{tail}"
            return res
        data = text
        raw = text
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
        raw = data
    try:
        rows = adapter(data)
    except Exception as e:  # noqa: BLE001 - a schema change must be a failure, not a silent zero
        res["error"] = f"cannot read the tool's rows: {type(e).__name__}: {e}"
        return res
    res.update(ok=True, findings=rows)
    if not files and use_cache:
        cache.write_text(json.dumps({"fp": fp, "afp": afp, "findings": rows, "raw": raw}))
    return res


def untriaged_rows(current, baseline, extra=None):
    """The rows no verdict covers: current, absent from the baseline or there as "untriaged", and neither seeded by SEEDS nor by
    `extra` ({key: [verdict, reason]}): exactly what --write-baseline would write as "untriaged"."""
    rows = []
    for k, f in sorted(current.items()):
        old = baseline.get(k)
        if old and old.get("verdict") != "untriaged":
            continue
        v, why = seed_for(tool_of(k), f)
        if v == "untriaged" and extra and k in extra:
            v, why = extra[k]
        if v == "untriaged":
            rows.append({"key": k, "tool": tool_of(k), "cls": f["cls"], "file": f["file"], "line": f.get("line", 0), "fn": f["fn"],
                         "sev": f["sev"], "msg": f["msg"], "reason": "untriaged", "in_baseline": old is not None})
    return rows


def key_of(tool, f):
    return "|".join((tool, f["cls"], f["file"], f["fn"], stable_msg(tool, f["cls"], f["msg"])))


MIGRATION = {}      # --migrate-keys / --rename: {old key: new key}, applied by load_baseline before the canonical form


def load_baseline(raw=False):
    """The baseline keys in the canonical form of the current KEY_RULES (an older spelling in the file keeps its verdict).
    raw=True: the file as it is."""
    if not BASELINE.exists():
        return {}
    keys = json.loads(BASELINE.read_text()).get("keys", {})
    return keys if raw else canon_baseline(keys, MIGRATION)[0]


def write_baseline_file(keys):
    BASELINE.parent.mkdir(parents=True, exist_ok=True)
    body = ",\n".join(f" {json.dumps(k)}: {json.dumps(v, sort_keys=True)}" for k, v in sorted(keys.items()))
    BASELINE.write_text('{"about": "tools/portable/auditall.py baseline: triaged findings '
                        '(key = tool|class|file|function|message)",\n"keys": {\n' + body + "\n}}\n")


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
            print(f"{tool:10} {'TIMEOUT' if r.get('timeout') is not None else 'FAILED':14} {'-':>6} {'-':>5} {'-':>6} {'-':>6} {r['secs']:6.0f}s")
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


def migrate_baseline(table_out):
    """--migrate-baseline: the baseline file rewritten with canonical keys (no audit is run); `table_out`: the
    {old key: new key} table, the merges and the verdict conflicts of the merges."""
    raw = load_baseline(raw=True)
    keys, src, conflicts = canon_baseline(raw, MIGRATION)
    moved = {o: n for n, olds in src.items() for o in olds}
    into = collections.Counter(canon_key(MIGRATION.get(o, o)) for o in raw)      # counted once: per renamed key it was 732 x 10839 canon_key calls
    merged = {n: olds for n, olds in src.items() if len(olds) > 1 or into[n] > 1}
    write_baseline_file(keys)
    if table_out:
        Path(table_out).write_text(json.dumps({
            "about": "auditall.py --migrate-baseline: old baseline key -> canonical key (KEY_RULES); verdict/reason kept; "
                     "several old keys that become one merge to the most cautious verdict",
            "keys": dict(sorted(moved.items())), "merged": dict(sorted(merged.items())),
            "verdict_conflicts": sorted(set(conflicts))}, indent=1) + "\n")
    unst = [k for k in keys if key_problems(k)]
    print(f"auditall: baseline migrated: {len(raw)} keys -> {len(keys)} ({len(moved)} renamed, {len(merged)} merged, "
          f"{len(set(conflicts))} with different verdicts), {len(unst)} still hold an unstable part")
    for k in unst[:10]:
        print(f"  {key_problems(k)} {k[:200]}")
    return 0


def print_scan_report(results):
    """What the parse caches did (only the audits that parsed something): files parsed again / files asked, and why."""
    rows = []
    for r in results:
        sc = r.get("scan") or {}
        miss = sc.get("none", 0) + sc.get("env", 0) + sc.get("dep", 0)
        tot = sc.get("hit", 0) + miss
        if not tot or not miss:
            continue
        why = []
        if sc.get("env"):
            why.append(f"{sc['env']} scripts/flags changed")
        if sc.get("none"):
            why.append(f"{sc['none']} not cached")
        if sc.get("dep"):
            top = sorted(sc["dep_paths"].items(), key=lambda kv: -kv[1])[:2]
            why.append(f"{sc['dep']} changed file(s): " + ", ".join(f"{str(p).replace(str(ROOT) + '/', '')} x{n}" for p, n in top))
        rows.append(f"  {r['tool']:10} {miss:5}/{tot:<5} re-parsed: {'; '.join(why)}")
    if rows:
        print("parse cache (files parsed again / asked):")
        print("\n".join(rows))


def select_untriaged(rows, only, match):
    """--only (tools) and --match (re.search on the key) applied to the rows of untriaged_rows."""
    rx = re.compile(match) if match else None
    return [r for r in rows if (not only or r["tool"] in only) and (rx is None or rx.search(r["key"]))]


def print_untriaged(rows):
    if not rows:
        print("untriaged: none (every current row has a verdict in the baseline or a SEEDS rule)")
        return
    print(f"untriaged ({len(rows)} row(s): current, no verdict in the baseline, no SEEDS rule; "
          f"{sum(1 for r in rows if r['in_baseline'])} of them are in the baseline as \"untriaged\"):")
    for r in rows:
        print(f"[{r['sev']}] {r['key']}")
        print(f"      {r['tool']} {r['cls']} {r['file']}:{r['line']} {r['fn']}: {r['msg']}")


def triage_untriaged(argv, opt, results, current, baseline, extra, failed, files, since, only):
    """--triage-untriaged REASON: the untriaged rows (select_untriaged) get {sev, verdict, reason} in the baseline file."""
    reason = opt("--triage-untriaged")
    verdict = opt("--verdict", "harmless")
    if not reason or reason.startswith("--"):
        print("auditall: --triage-untriaged needs the reason text (the proof of the verdict)", file=sys.stderr)
        return 2
    if verdict not in VERDICT_ORDER or verdict == "untriaged":
        print(f"auditall: --verdict {verdict!r}: one of {' '.join(v for v in VERDICT_ORDER if v != 'untriaged')}", file=sys.stderr)
        return 2
    if files or since or failed:
        print("auditall: --triage-untriaged needs a complete run of the audits (no --files/--since, no failed audit)", file=sys.stderr)
        return 2
    rows = select_untriaged(untriaged_rows(current, baseline, extra), only, opt("--match"))
    if not rows:
        print("auditall: --triage-untriaged: no untriaged row (nothing written)")
        return 0
    for r in rows:
        print(f"  {verdict} [{r['sev']}] {r['key']}")
    if "--dry-run" in argv:
        print(f"auditall: --dry-run: {len(rows)} key(s) would be written as {verdict} (nothing written)")
        return 0
    keys = dict(baseline)
    for r in rows:
        keys[r["key"]] = {"sev": r["sev"], "verdict": verdict, "reason": reason}
    write_baseline_file(keys)
    print(f"auditall: {len(rows)} key(s) triaged as {verdict}: baseline now {len(keys)} keys")
    return 0


def main(argv):
    if "-h" in argv or "--help" in argv:
        print(__doc__)
        return 0

    def opt(name, default=None):
        return argv[argv.index(name) + 1] if name in argv else default

    global BASELINE, KEY_DIGITS
    if opt("--baseline"):
        BASELINE = Path(opt("--baseline")).resolve()
    if opt("--key-digits"):
        KEY_DIGITS = int(opt("--key-digits"))
    if opt("--migrate-keys"):
        tab = json.loads(Path(opt("--migrate-keys")).read_text())
        MIGRATION.update(tab.get("keys", tab) if isinstance(tab, dict) else {})
    renames = [argv[i + 1] for i, a in enumerate(argv) if a == "--rename" and i + 1 < len(argv)]
    rekey = None
    if renames:
        import _rekey
        rekey = _rekey.Rekey(renames, ROOT)
        MIGRATION.update(rekey.migration_table(load_baseline(raw=True)))
        rekey.report("auditall --rename")
    if "--migrate-baseline" in argv:
        return migrate_baseline(opt("--migration-out"))
    wiring = [] if "--files" in argv else wiring_problems()
    if "--wiring" in argv:
        wp = wiring_problems()
        for w in wp:
            print(f"WIRING {w}")
        print(f"auditall --wiring: {len(TOOLS)} audit(s) wired, {len(NOT_WIRED)} script(s) listed as not wired, {len(wp)} problem(s)")
        return 1 if wp else 0
    for w in wiring:
        print(f"WIRING {w}")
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
    since = opt("--since")
    skipped = {}
    if since and not files:
        if "--write-baseline" in argv:
            print("auditall: --since does not combine with --write-baseline (the baseline needs every audit run)", file=sys.stderr)
            return 2
        affected, why = since_affected(since, names)
        if affected is None:
            print(f"auditall: --since {since}: {why}: running every audit")
        else:
            skipped = {t: "inputs unchanged since " + since for t in names if t not in affected}
            names = [t for t in names if t in affected]
            print(f"auditall: --since {since}: {len(names)} audit(s) have changed inputs, {len(skipped)} skipped (their result is "
                  f"the baseline's: valid only if {since} passed a full --check): {' '.join(names) or '-'}")
    baseline = load_baseline()
    fp = {}
    cache_dir.mkdir(parents=True, exist_ok=True)
    load_memo(cache_dir)
    afp = adapter_fp()
    port = os.environ.get("FZGX_PORT") or str(ROOT / ".fzgx/portable/port")
    if use_cache and not files:
        base = stamp(("src", "include", "config"))
        compat = None
        for t in names:
            pstamp = ""
            if t == "libembed" or slot_aware(t):
                # every parse `-include`s the port checkout's compat header (_clang.ARGS): a change of it changes the rows
                if compat is None:
                    compat = stamp((f"{port}/src/compat", f"{port}/build/probe/include"))
                pstamp = compat
            if t in ("linkcheck", "gccsweep"):   # its own cache is keyed by the files the compile read: not by the port's sources
                mk = Path(port) / "Makefile"     # (the NX_SRC lists build the whitelist of what the port provides)
                pstamp = stamp((f"{port}/src",)) + (hashlib.sha1(mk.read_bytes()).hexdigest() if mk.exists() else "")
            if t in REGIONAL:       # the on/off state is part of the fingerprint: `--no-regional` must not read a regional cache
                pstamp += "regional" if regional_flag(t) else "no-regional"
            fp[t] = tool_fp(t, base, pstamp)
    # CPU budget shared by every audit that is running: _clang.py's parsers take one of `jobs_total` slots each (flock files),
    # so the last audits of a run are no longer left on their fixed share of the workers
    slots = None
    if "--no-slots" not in argv and not files and jobs_total > 1:
        sd = cache_dir / "slots"
        try:
            sd.mkdir(parents=True, exist_ok=True)
            slots = (sd, jobs_total)
        except OSError:
            slots = None
    save_memo(cache_dir)
    timings = load_timings(cache_dir)
    names = schedule(names, timings)
    raw_limit = opt("--timeout", os.environ.get("FZGX_AUDITALL_TIMEOUT"))
    if raw_limit is not None:
        try:
            override = float(raw_limit)
            if override < 0:
                raise ValueError
        except ValueError:
            print(f"auditall: --timeout {raw_limit!r}: expected a number of seconds (0: no limit)", file=sys.stderr)
            return 2
    else:
        override = None
    limits = {n: tool_timeout(n, timings, override) for n in names}
    if threading.current_thread() is threading.main_thread():
        for sig in (signal.SIGINT, signal.SIGTERM, signal.SIGHUP):
            signal.signal(sig, _interrupted)
    try:
        resource.setrlimit(resource.RLIMIT_CORE, (0, resource.getrlimit(resource.RLIMIT_CORE)[1]))    # the SIGABRT of a timeout leaves no core file
    except (OSError, ValueError):
        pass
    tree0 = stamp(("src", "include", "config")) if not files and "--from-dir" not in argv else None
    t0 = time.time()
    with ThreadPoolExecutor(max_workers=par) as ex:
        def jobs_of(n):
            if slots and slot_aware(n) and n not in GCC_PHASE:
                return jobs_total
            return max(per, jobs_total // 2) if slots and n in ("gccall", "gccsweep") else per      # gccall, gccsweep: one GCC per job, not slotted
        results = list(ex.map(lambda n: run_tool(n, jobs_of(n), files, cache_dir, use_cache, fp.get(n), opt("--from-dir"), afp,
                                                 slots, limits[n], override is None), names))
    wall = time.time() - t0
    # r820: an audit run that spans an edit of src/ include/ config/ describes no tree (twice in r810 a baseline was written from rows of a
    # tree that had moved under the run): the rows are shown, nothing is written and the status is 2
    tree_moved = tree0 is not None and stamp(("src", "include", "config")) != tree0
    if tree_moved:
        print("auditall: TREE CHANGED DURING THE RUN (src/ include/ config/ moved while the audits ran): the rows may describe no tree; "
              "run again on a quiet tree. Nothing is written (--write-baseline, --triage-untriaged refused).", file=sys.stderr)
    if not files and "--from-dir" not in argv:
        save_timings(cache_dir, timings, results)
    results.sort(key=lambda r: ORDER.index(r["tool"]))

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

    timed_out = [r["tool"] for r in failed if r.get("timeout") is not None]
    for r in failed:
        print(f"AUDIT {'TIMEOUT' if r['tool'] in timed_out else 'FAILED'}: {r['tool']}: {r['error']}", file=sys.stderr)

    if "--auto-rename" in argv and not files and not failed:
        import _rekey
        rk = rekey or _rekey.Rekey([], ROOT)
        ran_now = {r["tool"] for r in results}
        gone = [k for k in baseline if tool_of(k) in ran_now and k not in current]
        pairs = _rekey.pair_auto(gone, [k for k in current if k not in baseline], rk)
        for old_k, new_k in pairs:
            baseline[new_k] = baseline.pop(old_k)
            print(f"auto-rename: {old_k.split('|')[2]} -> {new_k.split('|')[2]}  {'|'.join(new_k.split('|')[:2])}|{new_k.split('|')[3]}")
        if pairs:
            print(f"auditall: {len(pairs)} baseline key(s) followed their function to another file (--auto-rename)")

    # a seed/override written with an older spelling of a key still applies (same canonical form as the baseline)
    extra = {canon_key(k): v for k, v in json.loads(Path(opt("--seed-file")).read_text()).items()} if opt("--seed-file") else {}
    if tree_moved and ("--triage-untriaged" in argv or "--write-baseline" in argv):
        return 2
    if "--triage-untriaged" in argv:
        return triage_untriaged(argv, opt, results, current, baseline, extra, failed, files, since, only)

    if "--write-baseline" in argv:
        if failed:
            print("auditall: baseline not written (an audit failed)", file=sys.stderr)
            return EXIT_TIMEOUT if timed_out else 2
        ran = {r["tool"] for r in results}
        keys = {k: v for k, v in baseline.items() if tool_of(k) not in ran}
        over = {canon_key(k): v for k, v in json.loads(Path(opt("--override-file")).read_text()).items()} if opt("--override-file") else {}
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
        write_baseline_file(keys)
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
    unstable = [(k, key_problems(k)) for k in current if key_problems(k)]
    stale = sum(1 for k in load_baseline(raw=True) if canon_key(MIGRATION.get(k, k)) != k) if not files else 0
    if unstable:
        print(f"UNSTABLE KEY ({len(unstable)}): the message of the key holds a witness, a count or a derived size "
              f"(a change elsewhere would rename the finding and lose its verdict); add a rule to KEY_RULES:")
        for k, pr in sorted(unstable)[:20]:
            print(f"  {pr} {k[:240]}")
    if stale:
        print(f"{stale} baseline key(s) are in an older spelling (read as canonical; `--migrate-baseline` rewrites the file)")
    untri = select_untriaged(untriaged_rows(current, baseline, extra), only, opt("--match")) if "--list-untriaged" in argv \
        or "--json" in argv else []
    if "--list-untriaged" in argv:
        print_untriaged(untri)
        seeded = sum(1 for k in current if k not in baseline) - sum(1 for r in untri if not r["in_baseline"])
        if seeded > 0 and not opt("--match") and not only:
            print(f"({seeded} other row(s) absent from the baseline are judged by a SEEDS rule: --write-baseline files them)")
    if new:
        print(f"NEW findings ({len(new)}, severity med or higher, not in the baseline):")
        for k, f in sorted(new, key=lambda x: (-SEV[x[1]["sev"]], x[0])):
            print(f"  [{f['sev']}] {f['cls']} {f['file']}:{f['line']} {f['fn']}: {f['msg']}")
    if fixed:
        print(f"{len(fixed)} baseline key(s) no longer reported (fixed: refresh with --write-baseline), first ones:")
        for k in fixed[:10]:
            print(f"  {k}")
    print_summary(results, current, baseline, files)
    print_scan_report(results)
    if skipped:
        print(f"skipped (--since {since}, inputs unchanged): {' '.join(skipped)}")
    if newlow:
        print(f"({newlow} new finding(s) below severity med not shown)")
    if "--json" in argv:
        Path(opt("--json")).write_text(json.dumps({
            "wall": wall, "failed": [r["tool"] for r in failed], "timeout": timed_out, "tree_moved": tree_moved, "new": [k for k, _ in new], "fixed": fixed,
            "skipped": skipped, "untriaged": untri,
            "tools": {r["tool"]: {"ok": r["ok"], "secs": round(r["secs"], 1), "cached": r["cached"],
                                  "rows": len(r["findings"]), "scan": r.get("scan")} for r in results},
            "findings": current}, indent=1))
    bad = (unstable or wiring) and not files        # --files: the rows of a few files, the guard only prints
    print(f"auditall: {'TIMEOUT' if timed_out else 'FAIL' if failed else 'MOVED' if tree_moved else ('NEW' if new else ('UNSTABLE' if unstable and bad else 'WIRING' if bad else 'OK'))}  ({wall:.0f}s, {len(names)} audit(s), "
          f"{len(current)} keys, {len(new)} new, {len(fixed)} fixed, {len(failed)} failed, {len(unstable)} unstable)")
    return EXIT_TIMEOUT if timed_out else 2 if failed or tree_moved else (1 if new or bad else 0)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
