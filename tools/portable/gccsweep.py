#!/usr/bin/env python3
"""GCC warning sweep of the whole decomp tree with the port's AArch64 flags (r315).

`GCC_WARN=1 gccone.sh` only counts a handful of warning classes and prints them for a human. The console bugs of r305-r310
were all within reach of the compiler's own diagnostics (M-136 `sprintf(buf, "%s_cv%d.tpl", buf)`: -Wformat "expects a
matching 'int' argument" and -Wrestrict; M-135/M-133 views past their object: -Warray-bounds / -Wstringop-overflow), but nobody
read them because the output was neither structured nor keyed. This tool compiles every C source of the host build
(linkcheck.py's selection) with the port's flags (portflags.json: `-O2 -fno-strict-aliasing -fwrapv ...` as src/tools/compile_game.py of the port, but for
`-fno-aggressive-loop-optimizations` and `-fno-delete-null-pointer-checks`, which hide what -Waggressive-loop-optimizations and
-Wnull-dereference report) plus
the classes of GROUPS below, parses GCC's output into rows and ranks them.

Differences from the port's compile, on purpose (diagnostics only, nothing is linked):
  * `-w` is replaced by the warning classes; `-ffreestanding -fno-builtin` are dropped: with them GCC does not know
    sprintf/memcpy/strcpy, so -Wformat, -Wrestrict, -Wstringop-* and -Wfree-nonheap-object never see a call. The decomp's
    own prototypes of builtin names then raise -Wbuiltin-declaration-mismatch (kept: `u32 strlen()` is a width defect).
  * a format that is a data symbol (`static char lbl_1_data_2053C[12] = "%s_cv%d.tpl";` behind a cast, the way retail
    strings are written) is a non-const object: GCC cannot read it as a format (-Wformat-nonliteral) and M-136 stays
    invisible, while the same array declared `const` is checked through any cast. So each source is compiled from a copy
    where every string-initialised char array is const (CONST_RE, `#line` keeps the file name; a file that writes to one
    of them falls back to its own text; `--no-const-strings` disables it). Only a format whose array is defined in the
    same TU is resolved; one defined in a data unit stays nonliteral (fmtargs_audit.py, libclang, covers those).

Row = file (where GCC reports it), function (the innermost `In function`), class (`-W...` without `=`), message with the line
numbers and compiler temporaries removed. Key `file|fn|class|message` (+ ` #n` for the n-th identical key of one function):
no line numbers, stable between runs, cross-TU duplicates (a header) merged.

Ranks (RULES below, first match wins):
  high   a class of known bug: a format with a missing / extra argument or an argument of the wrong kind (a pointer for a
         `%s` is harmless on LP64 and only info), an overread / overflow GCC proves (no "may"), overlapping sprintf
         (-Wrestrict), a pointer used after free, the address of a local returned, a dangling pointer, a missing
         return, a shift count out of range, a memset with transposed arguments, a sizeof of a pointer used as a size
  med    the "may" forms, an array bound crossed by a range clear (rawgaps' G-win class), `format-overflow` (GCC's worst case),
         -Wtype-limits (a comparison that is constant: on LP64 it can be `(sptr)u32 >= 0`), -Wlogical-op, a certain null
         dereference, -Wsizeof-array-div, -Wnonnull, constant overflows
  info   the idioms of the decomp and the noisy classes kept for the record: -Wformat-nonliteral, -Wformat-security,
         -Wstringop-truncation, -Wmaybe-uninitialized, potential null dereferences, -Wcast-function-type,
         -Wbuiltin-declaration-mismatch, `conversion-narrow64` (a 64-bit integer stored in 32 bits: 513 sites)
  triaged  a row of tools/portable/gccsweep_triage.json: [{file, fn?, class?, msg?, why}] (`why` mandatory, `msg` a
           substring of the normalised message, `fn`/`class` optional): shown with --all only

Noise classes (-Wcast-align=strict, -Wsign-conversion, -Wfloat-conversion, every -Wconversion that is not a 64-bit to
narrower integer) are counted (`dropped` in --stats) and never kept as rows.

Cache: .fzgx/portable/gccsweep_cache/, one JSON (dependency hashes) + the raw compressed stderr per (tool version, GCC version, region, tree-relative path, flags, file
bytes), valid while the sha1 of every file the compile read (gcc -MMD) is unchanged: a `--rev` export, the index and the
working tree share their results. Only a successful compile is cached.

Usage (decomp root):
  python3 tools/portable/gccsweep.py [F.c|F.h ...] [--files F ...] [--rev REV | --tree DIR] [--version GFZE01|GFZP01|GFZJ01]
        [--only-class a,b] [--only SUBSTR] [--all] [--groups g1,g2 | --analyzer] [--no-const-strings] [--stats] [--jobs N]
        [--json OUT] [--md OUT] [--triage F | --no-triage] [--no-cache]
  a header lists the rows of every TU that includes it; --only filters on file or function; --stats prints the class table
  (rows by rank, dropped noise, compile failures); exit status 1 when an untriaged high row is shown (0 with --json).
"""
import argparse
import collections
import concurrent.futures
import hashlib
import importlib.util
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import zlib
from pathlib import Path

os.nice(15)
sys.dont_write_bytecode = True

HERE = Path(__file__).resolve().parent
ROOT = Path.cwd().resolve()
TOOL_VERSION = "2"
CACHE = ROOT / ".fzgx/portable/gccsweep_cache"
VERSIONS = ["GFZE01", "GFZP01", "GFZJ01"]
DEVKITPRO = Path(os.environ.get("DEVKITPRO", "/opt/devkitpro"))
GCC = str(DEVKITPRO / "devkitA64/bin/aarch64-none-elf-gcc")

# warning flags by group; DEFAULT_GROUPS is what a plain run compiles with (the cache key holds the flags)
GROUPS = {
    "format": ["-Wformat=2", "-Wformat-overflow=2", "-Wformat-truncation=2", "-Wformat-security", "-Wformat-nonliteral"],
    "string": ["-Wstringop-overflow=4", "-Wstringop-overread", "-Wstringop-truncation", "-Warray-bounds=2",
               "-Wrestrict", "-Wnonnull", "-Wnonnull-compare", "-Wmemset-elt-size", "-Wmemset-transposed-args"],
    "sizeof": ["-Wsizeof-pointer-memaccess", "-Wsizeof-array-argument", "-Wsizeof-pointer-div", "-Wsizeof-array-div"],
    "life": ["-Wreturn-local-addr", "-Wdangling-pointer=2", "-Wuse-after-free=3", "-Wfree-nonheap-object",
             "-Wmismatched-dealloc"],
    "types": ["-Wint-conversion", "-Wpointer-to-int-cast", "-Wint-to-pointer-cast", "-Wincompatible-pointer-types",
              "-Wdiscarded-qualifiers", "-Wbuiltin-declaration-mismatch", "-Wconversion", "-Wcast-function-type",
              "-Wpointer-arith", "-Wcast-align=strict"],
    "shift": ["-Wshift-count-overflow", "-Wshift-negative-value", "-Wshift-count-negative", "-Woverflow"],
    "flow": ["-Wreturn-type", "-Wuninitialized", "-Wmaybe-uninitialized", "-Waggressive-loop-optimizations",
             "-Wsequence-point", "-Wint-in-bool-context", "-Wnull-dereference", "-Wdiv-by-zero"],
    "logic": ["-Wtype-limits", "-Wlogical-op", "-Wduplicated-cond", "-Wtautological-compare", "-Wbool-compare",
              "-Wbool-operation", "-Wunused-value", "-Wparentheses", "-Wmisleading-indentation", "-Wunused-result",
              "-Warray-parameter=2", "-Wvla-parameter"],
    "analyzer": ["-fanalyzer"],
}
DEFAULT_GROUPS = ["format", "string", "sizeof", "life", "types", "shift", "flow", "logic"]

HIGH, MED, INFO = "high", "med", "info"
# (class regex, message regex, rank): first match wins; unmatched kept classes are `info`
RULES = [
    # pointer for pointer (`%s` given a `void *`) is harmless on LP64; every other argument type is a defect
    (r"^format$", r"expects argument of type '[^']*\*', but argument \d+ has type '[^']*\*'", INFO),
    (r"^format$", r"expects a matching|expects argument of type|expects a pointer|expects at least|conversion lacks type|"
                  r"too few arguments|missing", HIGH),
    (r"^format-extra-args$", r".", HIGH),
    # "writing up to N" / "between" / "assuming" are GCC's level-2 worst case, not a proven overflow
    (r"^format-overflow$|^format-truncation$", r"^(?!.*\b(may|between|assuming|up to)\b)", HIGH),
    (r"^format-overflow$|^format-truncation$", r".", MED),
    (r"^stringop-overread$|^stringop-overflow$", r"^(?!.*\bmay\b)", HIGH),
    (r"^stringop-overread$|^stringop-overflow$", r".", MED),
    # a range clear that starts at a member and runs on (the decomp idiom for retail-sized clears): rawgaps' G-win class
    (r"^array-bounds$", r"out of the bounds of referenced subobject", MED),
    (r"^array-bounds$", r"^(?!.*\bmay\b)", HIGH),
    (r"^array-bounds$", r".", MED),
    (r"^restrict$", r"^(?!.*\bmay\b)", HIGH),
    (r"^restrict$", r".", MED),
    (r"^(use-after-free|return-local-addr|dangling-pointer|free-nonheap-object|mismatched-dealloc)$", r".", HIGH),
    # a constant cast MWCC truncates the same way (`(s16)0xFFFFC000`)
    (r"^overflow$", r"overflow in conversion", MED),
    (r"^(shift-count-overflow|shift-count-negative|overflow|memset-elt-size|memset-transposed-args|"
     r"sizeof-pointer-memaccess|sizeof-pointer-div|sizeof-array-argument|aggressive-loop-optimizations|"
     r"sequence-point|div-by-zero|return-type)$", r".", HIGH),
    (r"^null-dereference$", r"^potential", INFO),
    (r"^null-dereference$", r".", MED),
    (r"^(int-conversion|pointer-to-int-cast|int-to-pointer-cast|incompatible-pointer-types|discarded-qualifiers|"
     r"nonnull|uninitialized|int-in-bool-context|"
     r"type-limits|duplicated-cond|logical-op|array-parameter|vla-parameter|sizeof-array-div|"
     r"nonnull-compare|bool-compare|tautological-compare)$", r".", MED),
    # kept for the record: the idioms of the decomp (strncpy at the field size, cast data-symbol formats, `%n`-less
    # printf of a data symbol, left shifts of negatives that GCC defines, GCC_WARN=1's maybe-uninitialized leftovers)
    # a 64-bit value stored in 32 bits: 513 sites on HEAD (251 from uptr/sptr), nearly all offset arithmetic and retail u32
    # handle fields; trunc_audit / lp64_audit follow the data flow, GCC has none: counted, not a defect list
    (r"^conversion-narrow64$", r".", INFO),
    (r"^(stringop-truncation|format-security|format-nonliteral|shift-negative-value|maybe-uninitialized)$", r".", INFO),
]
RULES = [(re.compile(c), re.compile(m), r) for c, m, r in RULES]
# counted, never kept as rows
NOISE = {"cast-align", "sign-conversion", "float-conversion", "conversion", "pointer-arith"}

WIDE_TYPES = ("long int", "long unsigned int", "long long int", "long long unsigned int")
# GCC names a typedef and, in braces, what it is: `from 'uptr' {aka 'long unsigned int'} to 'u32' {aka 'unsigned int'}`
NARROW_RE = re.compile(r"conversion from '([^']+)'(?: \{aka '([^']+)'\})? to '([^']+)'(?: \{aka '([^']+)'\})?")
NARROW_DST = ("int", "unsigned int", "short int", "short unsigned int", "char", "signed char", "unsigned char", "_Bool")

LOC_RE = re.compile(r"^(?P<file>[^\s:][^:]*):(?P<line>\d+)(?::(?P<col>\d+))?: (?P<sev>warning|error|fatal error|note): (?P<msg>.*)$")
FN_RE = re.compile(r"^(?:(?P<file>\S[^:]*): )?In (?:member )?function '(?P<fn>[^']+)'(?P<more>[:,])$")
TOP_RE = re.compile(r"^\S[^:]*: At top level:$")
INL_RE = re.compile(r"^\s+inlined from '([^']+)' at ")
CLASS_RE = re.compile(r"\s*\[(?:CWE-\d+\] \[)?-W([\w=+-]+)\]$")


def sh(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, errors="replace", **kw)


# ---------------------------------------------------------------------------------------------------------------------
# GCC output -> rows

def norm_msg(msg):
    """The message without what changes with an edit elsewhere in the file: locations, compiler temporaries."""
    msg = re.sub(r"\b[\w./+-]+\.[ch]:\d+(:\d+)?", "<loc>", msg)
    msg = re.sub(r"\bline \d+\b", "line N", msg)
    msg = re.sub(r"'_\d+'", "'_N'", msg)
    msg = re.sub(r"\bD\.\d+\b", "D.N", msg)
    msg = re.sub(r"\.(?:isra|constprop|part|cold|lto_priv)\.\d+", "", msg)
    msg = re.sub(r"\*?\.LC\d+|\$LANCHOR\d+", ".LCN", msg)
    return re.sub(r"\s+", " ", msg).strip()


def frag_source(file):
    """A PAL/JP fragment unit (regunits.py writes it under .fzgx/, an absolute path that the outside-tree rule below would
    drop: r330 found no regional row ever reached the report) -> the *_regional.c file it was cut from (regunits.unit_tu, the
    one mapping every audit uses: r340). The line is the generated unit's, the function name is the block's."""
    if "/gccsweep_frag/" not in file:
        return file
    if str(HERE) not in sys.path:
        sys.path.insert(0, str(HERE))
    import regunits
    return regunits.unit_tu(file) or file


def parse_output(text):
    """GCC stderr -> (rows, dropped counter, errors). A row: file, line, col, fn, via, cls, msg, notes."""
    rows, dropped, errors = [], collections.Counter(), []
    fn, via, last = "", "", None
    for ln in text.splitlines():
        m = FN_RE.match(ln)
        if m:
            fn, via = re.sub(r"\.(?:part|isra|constprop|cold|lto_priv)\.\d+", "", m.group("fn")), ""
            continue
        if TOP_RE.match(ln):
            fn, via = "", ""
            continue
        m = INL_RE.match(ln)
        if m:
            via = re.sub(r"\.(?:part|isra|constprop|cold|lto_priv)\.\d+", "", m.group(1))   # the last one of the chain is the outermost function
            continue
        m = LOC_RE.match(ln)
        if not m:
            continue
        file = m.group("file")
        if file.startswith("./"):
            file = file[2:]
        sev, msg = m.group("sev"), m.group("msg")
        if sev == "note":
            if last is not None and len(last["notes"]) < 4 and not msg.startswith("in expansion of macro"):
                last["notes"].append(norm_msg(msg))
            continue
        if "error" in sev:
            errors.append(f"{file}:{m.group('line')}: {msg}")
            last = None
            continue
        cm = CLASS_RE.search(msg)
        cls = cm.group(1).rstrip("=") if cm else "default"
        text_msg = CLASS_RE.sub("", msg)
        if cls == "conversion":
            nm = NARROW_RE.search(text_msg)
            if nm and (nm.group(2) or nm.group(1)) in WIDE_TYPES and (nm.group(4) or nm.group(3)) in NARROW_DST:
                cls = "conversion-narrow64"
        file = frag_source(file)
        if file.startswith("/") or file.startswith(".."):         # the port's compat headers, the toolchain
            dropped["outside-tree"] += 1
            last = None
            continue
        if cls in NOISE:
            dropped[cls] += 1
            last = None
            continue
        last = {"file": file, "line": int(m.group("line")), "col": int(m.group("col") or 0), "fn": fn, "via": via,
                "cls": cls, "msg": norm_msg(text_msg), "notes": []}
        rows.append(last)
    seen, out = set(), []
    for r in rows:                                   # one row per location (a macro or an inline reports it twice)
        k = (r["file"], r["line"], r["col"], r["fn"], r["cls"], r["msg"])
        if k not in seen:
            seen.add(k)
            out.append(r)
    return out, dict(dropped), errors[:8]


# ---------------------------------------------------------------------------------------------------------------------
# compile + cache (linkcheck.py's scheme)

def load_linkcheck():
    spec = importlib.util.spec_from_file_location("fzgx_linkcheck", HERE / "linkcheck.py")
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


_HASHES = {}


def file_hash(path):
    h = _HASHES.get(path)
    if h is None:
        try:
            h = hashlib.sha1(Path(path).read_bytes()).hexdigest()
        except OSError:
            h = ""
        _HASHES[path] = h
    return h


def fragment_units(lc, tree, version, scratch):
    """The PAL/JP fragment units of the regional TUs (tools/portable/regunits.py), working tree only. linkcheck's own
    `fragment_files` stops at a fragment record that has no `tu` (a `compile_source` one: `selection` already holds it)."""
    if version == "GFZE01":
        return []
    if tree != ROOT:
        print(f"gccsweep: regional fragments need the working tree; {version} is analysed without them", file=sys.stderr)
        return []
    frags = json.loads((tree / "config/GFZE01/regional_fragments.json").read_text())
    out = []
    for tu in sorted({u["tu"] for u in frags if "tu" in u and version in u.get("matching_for", [])}):
        r = sh([sys.executable, str(ROOT / "tools/portable/regunits.py"), str(scratch / version), version, f"src/{tu}"], cwd=ROOT)
        out += [(p, "regional") for p in r.stdout.split()]
    return out


def sweep_flags(lc, port, version, tree, groups, const=False):
    """linkcheck's port flags, `-w` and `-ffreestanding -fno-builtin` replaced by the warning classes (see the docstring)."""
    # the port's flags but for the two that switch off warnings of the `flow` class (portflags consumer gccsweep)
    base = [f for f in lc.game_flags(port, version, tree, consumer="gccsweep") if f not in ("-w", "-ffreestanding", "-fno-builtin")]
    warn = ["-fmessage-length=0", "-fno-diagnostics-show-caret", "-fno-diagnostics-color", "-fno-diagnostics-show-labels"]
    for g in groups:
        warn += GROUPS[g]
    if const:       # the const copies are passed to functions that take `char *`: not the code's defect
        warn += ["-Wno-discarded-qualifiers", "-Wno-discarded-array-qualifiers"]
    return base + warn


# `static char fmt[12] = "%s_cv%d.tpl";` is a non-const object: GCC cannot read its text as a format and says -Wformat-nonliteral,
# while the same array declared `const` is checked through any cast (measured). --const-strings compiles a copy of each
# source where every string-initialised char array of the file is const, so that formats written as data symbols are seen.
CONST_RE = re.compile(r'^(?P<pre>(?:static\s+)?)(?P<ty>char|u8|s8|unsigned char|signed char)\s+(?P<name>\w+)\s*'
                      r'\[(?P<n>[^\]]*)\]\s*=\s*"', re.M)


def constify(text):
    return CONST_RE.sub(lambda m: f"{m.group('pre')}const {m.group('ty')} {m.group('name')}[{m.group('n')}] = \"", text)


def job_key(job):
    srcp = Path(job["src"]) if os.path.isabs(job["src"]) else Path(job["cwd"]) / job["src"]
    return hashlib.sha1("\0".join([TOOL_VERSION, job["gcc_id"], job["tag"], job["key_path"], " ".join(job["flags"])]).encode()
                        + b"\0" + srcp.read_bytes()).hexdigest()


def cache_entry(key):
    return CACHE / key[:2] / (key + ".json")


def cache_err(key):
    return CACHE / key[:2] / (key + ".err.z")


def result_of(ok, stderr):
    """The parse of GCC's stderr is redone on every read: the cache holds the raw text, so a change of the parser or of
    the ranking rules never meets a stale classification."""
    rows, dropped, errors = parse_output(stderr)
    return {"ok": ok, "rows": rows, "dropped": dropped, "errors": errors}


def compile_one(job):
    """-> (result, from cache); result = {ok, rows, dropped, errors}."""
    cwd = job["cwd"]
    key = job_key(job)
    entry = cache_entry(key)
    if not job.get("no_cache"):
        try:
            e = json.loads(entry.read_text())
            if all(file_hash(os.path.join(cwd, p)) == h for p, h in e["deps"]):
                return result_of(True, zlib.decompress(cache_err(key).read_bytes()).decode("utf-8", "replace")), True
        except (OSError, ValueError, KeyError, zlib.error):
            pass
    tmp = tempfile.mkdtemp(prefix="gccsweep_")
    try:
        d = os.path.join(tmp, "o.d")
        src, extra = job["src"], []
        if job.get("const"):
            srcp = Path(src) if os.path.isabs(src) else Path(cwd) / src
            new = constify(srcp.read_text(errors="replace"))
            if new != srcp.read_text(errors="replace"):
                tmpsrc = os.path.join(tmp, "unit.c")
                Path(tmpsrc).write_text(f'#line 1 "{src}"\n' + new)
                src, extra = tmpsrc, ["-iquote", os.path.dirname(src) or "."]
        r = sh([GCC, *job["flags"], *extra, "-MMD", "-MF", d, "-c", src, "-o", os.devnull], cwd=cwd)
        if r.returncode != 0 and extra:                  # a write to one of the arrays: this file keeps its own text
            r = sh([GCC, *job["flags"], "-MMD", "-MF", d, "-c", job["src"], "-o", os.devnull], cwd=cwd)
        res = result_of(r.returncode == 0, r.stderr)
        if r.returncode == 0:
            text = Path(d).read_text().replace("\\\n", " ")
            deps = [t for t in text.split(":", 1)[1].split() if not t.startswith(tmp)]
            ent = {"deps": [[t, file_hash(os.path.join(cwd, t))] for t in deps]}
            entry.parent.mkdir(parents=True, exist_ok=True)
            tz = cache_err(key).with_suffix(f".{os.getpid()}.tmp")
            tz.write_bytes(zlib.compress(r.stderr.encode("utf-8", "replace"), 6))
            os.replace(tz, cache_err(key))
            t = entry.with_suffix(f".{os.getpid()}.tmp")
            t.write_text(json.dumps(ent))
            os.replace(t, entry)
        return res, False
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def run_jobs(jobs, nproc):
    out, hits = {}, 0
    with concurrent.futures.ThreadPoolExecutor(max_workers=nproc) as ex:
        futs = {ex.submit(compile_one, j): j for j in jobs}
        for n, f in enumerate(concurrent.futures.as_completed(futs), 1):
            res, hit = f.result()
            hits += hit
            out[futs[f]["key_path"]] = res
            if n % 400 == 0:
                print(f"gccsweep: {n}/{len(jobs)}", file=sys.stderr)
    return out, hits


def includers(jobs, headers):
    """key_path of the TUs whose cached dependency list holds one of `headers`."""
    want = {os.path.normpath(h) for h in headers}
    out = set()
    for j in jobs:
        try:
            e = json.loads(cache_entry(job_key(j)).read_text())
        except (OSError, ValueError):
            continue
        if any(os.path.normpath(p) in want for p, _h in e["deps"]):
            out.add(j["key_path"])
    return out


# ---------------------------------------------------------------------------------------------------------------------
# ranking, triage, keys

def rank_of(cls, msg):
    for c, m, r in RULES:
        if c.search(cls) and m.search(msg):
            return r
    return INFO


def load_triage(path):
    if not path or not Path(path).exists():
        return []
    t = json.loads(Path(path).read_text())
    for e in t:
        if not e.get("why"):
            raise SystemExit(f"gccsweep: triage entry without `why`: {e}")
    return t


def build_rows(results, tus, triage):
    """Merge the rows of the TUs: key file|fn|class|message (+ #n), cross-TU duplicates merged."""
    byfn = collections.defaultdict(list)
    for tu in tus:
        for r in results[tu]["rows"]:
            byfn[(r["file"], r["fn"], r["cls"], r["msg"])].append((tu, r))
    rows = []
    for (file, fn, cls, msg), lst in sorted(byfn.items()):
        per_tu = collections.defaultdict(list)
        for tu, r in lst:
            per_tu[tu].append(r)
        most = max(per_tu.values(), key=len)              # the same header seen from several TUs: its largest count
        for n, r in enumerate(sorted(most, key=lambda x: (x["line"], x["col"])), 1):
            key = f"{file}|{fn}|{cls}|{msg}" + (f" #{n}" if n > 1 else "")
            row = {"key": key, "file": file, "fn": fn, "class": cls, "msg": msg, "line": r["line"], "via": r["via"],
                   "tu": sorted(per_tu)[0], "notes": r["notes"], "rank": rank_of(cls, msg)}
            for t in triage:
                if t["file"] == file and t.get("fn", fn) == fn and t.get("class", cls) == cls \
                        and (not t.get("msg") or t["msg"] in msg) and row["rank"] in (HIGH, MED):
                    row["rank"] = "triaged"
                    row["why"] = t["why"]
                    break
            rows.append(row)
    return rows


ORDER = {HIGH: 0, MED: 1, INFO: 2, "triaged": 3}


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0], formatter_class=argparse.RawTextHelpFormatter)
    ap.add_argument("positional", nargs="*")
    ap.add_argument("--files", nargs="*", default=[])
    ap.add_argument("--rev")
    ap.add_argument("--tree")
    ap.add_argument("--version", default="GFZE01", choices=VERSIONS)
    ap.add_argument("--only-class")
    ap.add_argument("--only")
    ap.add_argument("--all", action="store_true", help="also list info and triaged rows")
    ap.add_argument("--groups")
    ap.add_argument("--analyzer", action="store_true", help="add -fanalyzer (slow: not part of the default set)")
    ap.add_argument("--no-const-strings", action="store_true",
                    help="compile the files as they are (default: string-initialised char arrays made const, see CONST_RE)")
    ap.add_argument("--stats", action="store_true")
    ap.add_argument("--jobs", type=int, default=min(8, os.cpu_count() or 4))
    ap.add_argument("--json")
    ap.add_argument("--md")
    ap.add_argument("--triage", default=str(HERE / "gccsweep_triage.json"))
    ap.add_argument("--no-triage", action="store_true")
    ap.add_argument("--no-cache", action="store_true")
    a = ap.parse_args()

    lc = load_linkcheck()
    port = lc.port_dir(None)
    if port is None:
        raise SystemExit("gccsweep: the port checkout is not reachable (.fzgx/portable/port or $FZGX_PORT)")
    probe = lc.load_probe_build(port)
    scratch = Path(tempfile.mkdtemp(prefix="gccsweep_tree_"))
    try:
        if a.tree:
            tree = Path(a.tree).resolve()
        elif a.rev:
            tree = lc.export_tree(a.rev, scratch, "rev")
        else:
            tree = ROOT
        a.const_strings = not a.no_const_strings
        groups = a.groups.split(",") if a.groups else list(DEFAULT_GROUPS)
        if a.analyzer:
            groups.append("analyzer")
        flags = sweep_flags(lc, port, a.version, tree, groups, a.const_strings)
        gcc_id = sh([GCC, "--version"]).stdout.splitlines()[0]
        replaced = set(getattr(probe, "PORT_REPLACED", {})) if probe else set()
        files = lc.selection(tree, a.version, replaced)
        jobs = [dict(cwd=str(tree), src=f"src/{f}", flags=flags, key_path=f"src/{f}", tag=a.version + ("+const" if a.const_strings else ""),
                     gcc_id=gcc_id, no_cache=a.no_cache, const=a.const_strings) for f, _m in files]
        for p, _m in fragment_units(lc, tree, a.version, ROOT / ".fzgx/portable/gccsweep_frag"):
            jobs.append(dict(cwd=str(tree), src=p, flags=flags, key_path="frag/" + os.path.basename(p),
                             tag=a.version + ("+const" if a.const_strings else ""), gcc_id=gcc_id, no_cache=a.no_cache,
                             const=a.const_strings))
        wanted = [f[2:] if f.startswith("./") else f for f in a.positional + a.files]
        sel = jobs
        hdr = [f for f in wanted if f.endswith(".h")]
        if wanted and not hdr:
            sel = [j for j in jobs if j["key_path"] in wanted]
            if not sel:
                raise SystemExit("gccsweep: none of the files is a source of the host build: " + " ".join(wanted))
        results, hits = run_jobs(sel, a.jobs)
        tus = [j["key_path"] for j in sel]
        if hdr:
            inc = includers(sel, hdr)
            tus = [t for t in tus if t in inc]
        triage = [] if a.no_triage else load_triage(a.triage)
        rows = build_rows(results, tus, triage)
        if a.only_class:
            want = {c.removeprefix("-W").rstrip("=") for c in a.only_class.split(",")}
            rows = [r for r in rows if r["class"] in want]
        if a.only:
            rows = [r for r in rows if a.only in r["file"] or a.only in r["fn"]]
        rows.sort(key=lambda r: (ORDER[r["rank"]], r["class"], r["file"], r["fn"], r["line"]))
        failed = [(t, results[t]["errors"]) for t in tus if not results[t]["ok"]]
        counts = collections.Counter(r["rank"] for r in rows)
        bycls = collections.defaultdict(collections.Counter)
        for r in rows:
            bycls[r["class"]][r["rank"]] += 1
        dropped = collections.Counter()
        for t in tus:
            dropped.update(results[t]["dropped"])
        shown = (HIGH, MED, INFO, "triaged") if a.all else (HIGH, MED)
        for r in rows:
            if r["rank"] in shown:
                via = f" (inlined into {r['via']})" if r["via"] else ""
                why = f" | triaged: {r['why']}" if r["rank"] == "triaged" else ""
                print("%-7s %-22s %s:%d %s: %s%s%s" % (r["rank"], r["class"], r["file"], r["line"], r["fn"] or "-",
                                                      r["msg"], via, why))
        print("%d TUs (%d from cache), %d compile failures; %s" % (
            len(tus), hits, len(failed), ", ".join("%s %d" % (k, counts.get(k, 0)) for k in (HIGH, MED, INFO, "triaged"))))
        if a.stats or a.all:
            for c in sorted(bycls, key=lambda c: -sum(bycls[c].values())):
                print("  %-26s %s" % (c, " ".join("%s %d" % (k, bycls[c].get(k, 0)) for k in (HIGH, MED, INFO, "triaged"))))
            print("  dropped (not rows): " + ", ".join("%s %d" % kv for kv in sorted(dropped.items())))
        for t, errs in failed:
            print(f"FAIL {t}: {errs[0] if errs else '?'}")
        if a.json:
            Path(a.json).write_text(json.dumps({"counts": dict(counts), "dropped": dict(dropped),
                                                "failed": [t for t, _e in failed], "findings": rows}, indent=1) + "\n")
        if a.md:
            md = ["# gccsweep (tools/portable/gccsweep.py)", "", "- " + ", ".join("%s: %d" % (k, counts.get(k, 0))
                                                                              for k in (HIGH, MED, INFO, "triaged"))]
            for rk in (HIGH, MED):
                md += ["", "## " + rk, "", "| file:line | function | class | what |", "|---|---|---|---|"]
                md += ["| %s:%d | %s | %s | %s |" % (r["file"], r["line"], r["fn"], r["class"], r["msg"].replace("|", "\\|"))
                       for r in rows if r["rank"] == rk]
            Path(a.md).write_text("\n".join(md) + "\n")
        return 0 if a.json else (1 if counts.get(HIGH) else 0)
    finally:
        shutil.rmtree(scratch, ignore_errors=True)


if __name__ == "__main__":
    sys.exit(main())
