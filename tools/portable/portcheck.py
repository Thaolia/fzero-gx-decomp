#!/usr/bin/env python3
"""Per-change portability check: every check a lot runs by hand, on every file the change reaches.

  python3 tools/portable/portcheck.py [FILE ...] [--dry-run] [--lint] [--audits [all]] [--audits-new-only]
                                      [--audit-timeout SECONDS] [--audit-tools a,b] [--jobs N] [--skip unit,reg,frag,gcc,ppc,link]

Run from the repository root. Without FILE the changed files are `git diff --name-only HEAD` plus the
untracked ones, under src/ include/ state/ config/. Headers (and any file another one includes) are
expanded to every includer in src/ transitively (`#include "x.h"` resolved against the including file's
directory, include/ and src/; a text-level scan, not a preprocessor run). On the affected .c files:

  unit   tools/portable/unitcheck.py, one batched call (MWCC bytes against the baseline)
  reg    tools/portable/regcheck.py for each affected TU of config/GFZE01/regional_fragments.json
         and each *_regional.c (PAL/JP fragments)
  frag   the fragments of regional_fragments.json that carry a `compile_source` (a standalone C file such
         as src/rel/main_rel/regional/objput.c, which regcheck and unitcheck do not see): the object of
         HEAD's text (HEAD's include/ tree) and of the working text are compiled with MWCC for GFZP01 and
         GFZJ01 and compared byte for byte (the logic of regcheck.py, for files that are not TUs; a version HEAD does
         not build the code for is compiled only)
  gcc   tools/portable/gccone.sh; with --warn the pointer/int warnings are compared with the same file's
         HEAD text compiled the same way (a mirror tree under a scratch directory, siblings symlinked, HEAD
         include/ when include/ changed): only NEW warnings (by message, counted) fail
         A *_regional.c file is compiled as its fragment units (gccone.sh without --version: GFZP01 and
         GFZJ01); a `compile_source` fragment file is also compiled with --version GFZP01 and GFZJ01
  ppc    the 32-bit PowerPC clang probe (retail layout), command of docs/PORTABLE_TYPES.md; a probe that
         already fails on HEAD's text is reported as "fail (also HEAD)" and does not fail the run. A
         *_regional.c file is probed unit by unit for GFZP01 and GFZJ01 (units written by regunits.py)
  link   tools/portable/linkcheck.py --files <changed src/ and include/ files>: the host link as the port does it, without
         linking (every source GCC-compiled with the port's flags, `nm` graph + the archive link): a symbol a committed
         file references that no committed file defines (the r270 `fzgx_skl_block_size` class), a source GCC cannot
         compile, a symbol defined twice. FAIL on a HIGH row. The first run compiles the whole tree (minutes, cached
         in .fzgx/portable/linkcheck_cache). Skipped when no src/ or include/ file changed.
  lint   `uv run tools/fzgx.py lint` with --lint
  audits tools/portable/auditall.py --files <affected .c> with --audits: the portability audits that take files
         (stride_audit and evalorder_audit read the whole tree, from the parse cache, and report the given files since r790: a callee's size or
         writes and a record's size are evidence from other files, a one-file scan made the car.c `508 Add` row of fn_1_83694; localinit_audit,
         deadcopy_audit, gccall scan only the given files). The first run of this form on a tree is a cold whole-tree parse of stride and
         evalorder (about 100 s and 500 s: over the audit budget below, WARN once), the next ones are warm. The rows are compared against state/portable/audit_baseline.json; a finding
         of severity med or higher missing from the baseline fails. The whole-tree audits are not run here
         (`python3 tools/portable/auditall.py` runs all of them, ~30 min niced).
  audits all   (`--audits all`) the audits that bit the port, on the change and against the baseline: stride evalorder
         localinit libembed numconv byteorder extsize padptr rawoff blobstruct protomatch rawgaps ptrwalk fmtargs initview textword
         idxunder threadsites regread heapbudget leakpair viewshift shortarr swapcover bitfield unionview fpfuse staleobj gccall cbview cbsize gxstore (twin with a *_regional.c) are
         compared with state/portable/audit_baseline.json by auditall.py's keys (`tool|class|file|function|message`,
         no line numbers); stream (stream_audit.py) and ctxview (ctxview_audit.py), which have no baseline, are
         compared with their own triage files. FAIL only for a NEW key of severity med or higher; known keys pass.
         stream/ctxview: a `proved` row not in the audit's triage file, or a `likely` row not in
         tools/portable/portcheck_known.json (`portaudits.py --write-known`; without that file `likely` is only
         listed). Each audit runs as
         auditall.py runs it (whole tree, warm scan cache .fzgx/portable/scan_cache) and its rows are filtered to the
         changed files and their includers; stride/evalorder read the whole tree and report those files, localinit/gccall scan only those files. The time of each
         audit is printed with its row and the totals as `audits: N nouveaux (K high), M connus`. At most 4 jobs
         (parser processes) in all, niced. See tools/portable/portaudits.py.
         The audits that parse the sources run with `--regional` (the PAL/JP fragment units of the *_regional.c files,
         rows and baseline keys name the `*_regional.c`); stride/evalorder/localinit/idxunder given a *_regional.c of the
         change parse its fragment units instead (a regional file is not one compilable file). twin and gccall handle
         regional files by themselves, textword reads their text.
  --audits-new-only  the quick form: only the audits that can be pointed at files, on the change alone (stream and
         ctxview on the change and the .c files of its module directory); the whole-tree audits (extsize padptr
         rawoff blobstruct twin protomatch rawgaps ptrwalk fmtargs initview textword idxunder threadsites regread heapbudget leakpair viewshift shortarr swapcover cbview cbsize gxstore) are skipped and named in the summary. Less cross-file evidence than `--audits all`.
  --audit-timeout N  budget in seconds of each audit (default 240): over it the audit is killed (process group) and
         the row is WARN (not checked), not FAIL. An audit that crashes is FAIL. --audit-tools a,b runs only those.
         (`--audits` alone keeps its old meaning: auditall.py --files, i.e. the audits of auditall.py that take files:
         stride, evalorder, localinit, deadcopy and gccall.)

--dry-run lists the changed files, the affected .c and the checks that would run. Files that are not regional
pay nothing for the regional steps. unitcheck/regcheck take
their own locks and are run one after the other. Prints one summary table; exit 1 on any failure.
state/ and config/ changes are only listed (no include relation): run the matching tool by hand.
*_regional.c files do not compile as one TU (each block carries its own prelude): their gcc/ppc steps work on the
fragment units. --skip takes unit,reg,frag,gcc,ppc,link.
Known limits: an include chosen by a macro, or found only through -I order other than the three
directories above, is missed; the PPC32 probe checks syntax only.
"""
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path.cwd()
INC_RE = re.compile(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', re.M)
WARN_RE = re.compile(r"^(?:.*?:\d+:\d+: )?warning: (.*)$")
SEARCH = ("include", "src")


def sh(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, errors="replace", **kw)


def changed_files():
    out = sh(["git", "diff", "--name-only", "HEAD", "--", "src", "include", "state", "config"]).stdout.split()
    out += sh(["git", "ls-files", "-o", "--exclude-standard", "--", "src", "include", "state", "config"]).stdout.split()
    return sorted(f for f in set(out) if (ROOT / f).is_file())  # a file deleted since HEAD is listed by git diff and cannot be compiled


def build_graph():
    """reverse include graph: included path -> set of includer paths (repo-relative strings)"""
    rev, files = {}, []
    for top in SEARCH:
        for dp, _, fn in os.walk(top):
            files += [os.path.join(dp, f) for f in fn if f.endswith((".c", ".h"))]
    byrel = set(files)

    def resolve(inc, includer):
        for base in (os.path.dirname(includer), "include", "src"):
            p = os.path.normpath(os.path.join(base, inc))
            if p in byrel:
                return p
        return None

    def scan(f):
        try:
            text = Path(f).read_text(errors="replace")
        except OSError:
            return f, []
        return f, INC_RE.findall(text)

    with ThreadPoolExecutor(max_workers=16) as pool:
        for f, incs in pool.map(scan, files):
            for inc in incs:
                t = resolve(inc, f)
                if t:
                    rev.setdefault(t, set()).add(f)
    return rev


def affected(changed, rev):
    seen, todo = set(), [c for c in changed if c.endswith((".c", ".h"))]
    while todo:
        f = todo.pop()
        if f in seen:
            continue
        seen.add(f)
        todo += rev.get(f, ())
    return sorted(f for f in seen if f.endswith(".c") and f.startswith("src/") and Path(f).exists())


def regional_tus(cs):
    import json
    frags = json.loads(Path("config/GFZE01/regional_fragments.json").read_text())
    tus = {u["tu"] for u in frags if u.get("tu")}
    return [c.removeprefix("src/") for c in cs if c.removeprefix("src/") in tus or c.endswith("_regional.c")]


def regional_files(cs):
    return [c for c in cs if c.endswith("_regional.c")]


def frag_units(cs):
    """{src path: [unit]} of the affected files that are the `compile_source` of a regional fragment"""
    import json
    frags = json.loads(Path("config/GFZE01/regional_fragments.json").read_text())
    out = {}
    for u in frags:
        cs_ = u.get("compile_source")
        if cs_ and "src/" + cs_ in cs:
            out.setdefault("src/" + cs_, []).append(u)
    return out


def mirror(real: Path, tmp: Path, parts, text):
    """tmp/<real> mirrors real: every sibling symlinked, the file on `parts` replaced by `text`"""
    tmp.mkdir(parents=True, exist_ok=True)
    for e in real.iterdir():
        if e.name == parts[0]:
            continue
        (tmp / e.name).symlink_to(e.resolve())
    if len(parts) == 1:
        (tmp / parts[0]).write_text(text)
    else:
        mirror(real / parts[0], tmp / parts[0], parts[1:], text)


DECL_ONLY_RE = re.compile(r"^inline function '[^']*' declared but never defined$")


def warnings_of(out):
    """the warning texts of a gccone run. A fragment unit holds only its own block, so every `inline T f();` forward declaration
    whose definition sits in another block warns `inline function 'f' declared but never defined`: which names appear depends on
    which units compile at all (r840: a PAL file whose units began to compile showed 6 more of the 11 it already had). The family
    is collapsed to ONE entry, so only its first appearance in a file counts as new."""
    ws = []
    seen = False
    for line in out.splitlines():
        m = WARN_RE.match(line.strip())
        if not m:
            continue
        w = m.group(1)
        if DECL_ONLY_RE.match(w):
            if seen:
                continue
            seen = True
            w = "inline function '*' declared but never defined"
        ws.append(w)
    return ws


VERSIONS = (("GFZP01", 1), ("GFZJ01", 2))


def head_mirror(t, f, text, head_inc):
    """scratch tree with HEAD's `text` as file f (siblings and tools/config symlinked, HEAD include/)"""
    mirror(ROOT / "src", t / "src", Path(f).relative_to("src").parts, text)
    (t / "include").symlink_to(head_inc if head_inc else ROOT / "include")
    for v in ("GFZE01", "GFZP01", "GFZJ01"):
        if (ROOT / "build" / v / "include").exists():
            (t / "build" / v).mkdir(parents=True)
            (t / "build" / v / "include").symlink_to((ROOT / "build" / v / "include").resolve())
    (t / ".fzgx/portable").mkdir(parents=True)
    for d in ("tools", "config"):
        (t / d).symlink_to(ROOT / d)


def gcc_check(f, port, head_inc, ver=None):
    """gccone.sh on f; ver None = the default (GFZE01, or both PAL/JP versions for a *_regional.c)"""
    vopt = ["--version", ver] if ver else []
    p = sh(["tools/portable/gccone.sh", "--warn", *vopt, f])
    if p.returncode != 0 or p.stdout.startswith("FAIL"):
        keep = [ln for ln in p.stdout.splitlines() if not ln.startswith("OK ") and "undefined:" not in ln]
        return ("FAIL", "\n".join(keep)[:1500])
    ws = warnings_of(p.stdout)
    if not ws:
        return ("OK", "")
    head = sh(["git", "show", "HEAD:" + f])
    base = []
    if head.returncode == 0:
        with tempfile.TemporaryDirectory(prefix="portcheck_") as t:
            t = Path(t)
            head_mirror(t, f, head.stdout, head_inc)
            env = dict(os.environ, FZGX_PORT=port)
            h = sh([str(ROOT / "tools/portable/gccone.sh"), "--warn", *vopt, f], cwd=t, env=env)
            base = warnings_of(h.stdout)
    new = list(ws)
    for w in base:
        if w in new:
            new.remove(w)
    if new:
        return ("NEW-WARN", "\n".join(new[:10]))
    return ("OK", f"{len(ws)} warning(s), none new")


def ppc_cmd(port, f, ver="GFZE01", num=0, inc="include"):
    import portflags   # the flags are the port's (portflags.json); `num` is the version's index there
    return ["clang", *portflags.probe32(), "-I", inc, "-I", port + "/build/probe/include",
            *portflags.version_defines(ver, declspec=False), f]


def ppc_check(f, port):
    p = sh(ppc_cmd(port, f))
    if p.returncode == 0:
        return ("OK", "")
    head = sh(["git", "show", "HEAD:" + f])
    if head.returncode == 0:
        with tempfile.TemporaryDirectory(prefix="portcheck_") as t:
            t = Path(t)
            mirror(ROOT / "src", t / "src", Path(f).relative_to("src").parts, head.stdout)
            if sh(ppc_cmd(port, str(t / f), inc=str(ROOT / "include"))).returncode != 0:
                return ("fail (also HEAD)", (p.stderr or p.stdout)[:600])
    return ("FAIL", (p.stderr or p.stdout)[:1500])


def fragment_units(f, ver, cwd, out):
    """the standalone unit files of regional file f for `ver` (tools/portable/regunits.py), in `out`"""
    p = sh([sys.executable, str(ROOT / "tools/portable/regunits.py"), str(out), ver, f], cwd=cwd)
    return p.stdout.split(), p.stderr


def ppc_check_regional(f, port, ver, num):
    """the PPC32 probe on every fragment unit of *_regional.c f for one PAL/JP version"""
    with tempfile.TemporaryDirectory(prefix="portcheck_") as t:
        t = Path(t)
        units, err = fragment_units(f, ver, ROOT, t / "w")
        if not units and err:
            return ("FAIL", "regunits: " + err[-600:])
        bad = []
        for u in units:
            p = sh(ppc_cmd(port, u, ver, num))
            if p.returncode:
                bad.append((u, (p.stderr or p.stdout)[:600]))
        if not bad:
            return ("OK", "")
        head = sh(["git", "show", "HEAD:" + f])
        if head.returncode == 0:
            head_mirror(t / "h", f, head.stdout, None)
            hunits, _ = fragment_units(f, ver, t / "h", t / "hu")
            hbad = [u for u in hunits if sh(ppc_cmd(port, u, ver, num, str(ROOT / "include"))).returncode]
            if len(hbad) >= len(bad):
                return ("fail (also HEAD)", bad[0][1])
        return ("FAIL", f"{len(bad)} unit(s): {Path(bad[0][0]).name}\n{bad[0][1]}")


def frag_compare(f, units, head_inc):
    """MWCC objects of the `compile_source` file f: HEAD's text (HEAD include/) against the working text,
    for each PAL/JP version the fragment applies to; -> (compared, differing, detail)"""
    import mwcc_objs
    import regcheck
    built = regcheck.head_builds()
    rel = f.removeprefix("src/")
    head = sh(["git", "show", "HEAD:" + f])
    texts = {"work": Path(f).read_text()}
    if head.returncode == 0:
        texts["head"] = head.stdout
    n = bad = 0
    msgs = []
    with tempfile.TemporaryDirectory(prefix="portcheck_frag_") as t:
        sp = Path(t)
        hinc = head_inc
        if hinc is None:
            (sp / "headinc").mkdir()
            tar = subprocess.run(["git", "archive", "HEAD", "include"], capture_output=True, check=True).stdout
            subprocess.run(["tar", "-x", "-C", str(sp / "headinc")], input=tar, check=True)
            hinc = sp / "headinc" / "include"
        for tag, text in texts.items():
            mirror(ROOT / "src", sp / ("src_" + tag), Path(rel).parts, text)
        for k, u in enumerate(units):
            for ver, num in VERSIONS:
                if ver not in u["matching_for"]:
                    continue
                objs = {}
                # HEAD's object is compiled only when HEAD builds this code for `ver`: there is none to keep otherwise
                for tag in texts if regcheck.built_by_head(u, ver, built) else ["work"]:
                    d = sp / f"{ver}_{tag}_{k}"
                    d.mkdir()
                    src = sp / ("src_" + tag) / rel
                    flags = [(str(hinc) if (tag == "head" and fl == "include") else fl)
                             .replace("VERSION_GFZE01", "VERSION_" + ver)
                             .replace("BUILD_VERSION=0", f"BUILD_VERSION={num}")
                             .replace("build/GFZE01/include", f"build/{ver}/include")
                             for fl in mwcc_objs.flags_for(u)]
                    mw = u.get("mw_version") or "GC/1.3.2"
                    p = sh(["build/tools/wibo", f"build/compilers/{mw}/mwcceppc.exe", *flags, "-c", str(src), "-o", str(d)])
                    o = d / (src.stem + ".o")
                    if p.returncode or not o.exists():
                        bad += 1
                        msgs.append(f"FAIL {ver} {tag} {u['compile_source']}: " + (p.stdout + p.stderr)[-500:])
                        break
                    objs[tag] = o.read_bytes()
                else:
                    if len(objs) == 2:
                        n += 1
                        if objs["head"] != objs["work"]:
                            why = regcheck.linked_diff(objs["head"], objs["work"], u)
                            if why:
                                bad += 1
                                msgs.append(f"DIFF {ver} {u['compile_source']} {why}")
    return n, bad, "\n".join(msgs)


def main():
    args = sys.argv[1:]
    if "-h" in args or "--help" in args:
        print(__doc__)
        sys.exit(0)
    dry = "--dry-run" in args
    lint = "--lint" in args
    jobs = int(args[args.index("--jobs") + 1]) if "--jobs" in args else (os.cpu_count() or 4)
    skip = set(args[args.index("--skip") + 1].split(",")) if "--skip" in args else set()
    drop = {args.index(o) + 1 for o in ("--jobs", "--skip", "--audit-timeout", "--audit-tools") if o in args}
    # `--audits all` (the word is not a file name) and `--audits-new-only` select the extended audits
    ext_audits = "--audits=all" in args or "--audits-new-only" in args or (
        "--audits" in args and args.index("--audits") + 1 < len(args) and args[args.index("--audits") + 1] == "all")
    if "--audits" in args and args.index("--audits") + 1 < len(args) and args[args.index("--audits") + 1] == "all":
        drop.add(args.index("--audits") + 1)
    quick_audits = "--audits-new-only" in args
    audit_timeout = int(args[args.index("--audit-timeout") + 1]) if "--audit-timeout" in args else 240
    audit_tools = set(args[args.index("--audit-tools") + 1].split(",")) if "--audit-tools" in args else None
    files = [os.path.relpath(a, ROOT) if os.path.isabs(a) else a for i, a in enumerate(args)
             if not a.startswith("--") and i not in drop]
    if not files:
        files = changed_files()
    if not files:
        sys.exit("no changed files")
    other = [f for f in files if not f.startswith(("src/", "include/"))]
    rev = build_graph()
    cs = affected(files, rev)
    print(f"changed: {len(files)} file(s); affected .c: {len(cs)}")
    for f in other:
        print(f"  not mapped (state/config, run the matching tool by hand): {f}")
    if dry:
        for f in cs:
            print("  ", f)
        print("regional TUs:", ", ".join(regional_tus(cs)) or "-")
        print("fragment files (compile_source):", ", ".join(frag_units(cs)) or "-")
        if ext_audits:
            print("audits:", "quick (files, module scope)" if quick_audits else "all (whole tree, rows filtered)",
                  "; budget", audit_timeout, "s", "; only " + ",".join(sorted(audit_tools)) if audit_tools else "")
        return 0
    port = os.path.realpath(os.environ.get("FZGX_PORT") or ".fzgx/portable/port")
    rows, bad = [], 0

    def add(name, status, detail=""):
        nonlocal bad
        rows.append((name, status, detail))
        if status not in ("OK", "skipped", "fail (also HEAD)", "WARN", "NOTE"):
            bad += 1

    if not cs:
        print("nothing to compile")
    if cs and "unit" not in skip:
        p = sh([sys.executable, "tools/portable/unitcheck.py", *cs])
        tail = p.stdout.strip().splitlines()[-1:] or [p.stderr.strip()[-300:]]
        add("unitcheck", "OK" if p.returncode == 0 else "FAIL", p.stdout[-1500:] if p.returncode else tail[0])
    rt = regional_tus(cs)
    if rt and "reg" not in skip:
        p = sh([sys.executable, "tools/portable/regcheck.py", *rt])
        tail = p.stdout.strip().splitlines()[-1:] or [p.stderr.strip()[-300:]]
        add("regcheck", "OK" if p.returncode == 0 else "FAIL", p.stdout[-1500:] if p.returncode else tail[0])
    head_inc = None
    tmp = tempfile.TemporaryDirectory(prefix="portcheck_inc_")
    if any(f.startswith("include/") for f in files) and "gcc" not in skip:
        tar = subprocess.run(["git", "archive", "HEAD", "include"], capture_output=True, check=True).stdout
        subprocess.run(["tar", "-x", "-C", tmp.name], input=tar, check=True)
        head_inc = Path(tmp.name) / "include"
    rf = regional_files(cs)
    fu = frag_units(cs)
    if fu and "frag" not in skip:
        n = bad_n = 0
        det = []
        for f, units in fu.items():
            try:
                c, b_, d = frag_compare(f, units, head_inc)
            except Exception as e:    # missing compilers / build tree: say so, never pass silently
                c, b_, d = 0, 1, f"{f}: {type(e).__name__}: {e}"
            n, bad_n = n + c, bad_n + b_
            det.append(d)
        add("regfrag (compile_source)", "OK" if bad_n == 0 else "FAIL",
            f"{n} fragment object(s) compared, {bad_n} differ or fail" if bad_n == 0 else
            f"{n} compared, {bad_n} differ or fail\n" + "\n".join(x for x in det if x))
    cc = [f for f in cs if not f.endswith("_regional.c")]    # fragment files: their units are checked below
    # (file, version) work items: a *_regional.c with ver None means both PAL/JP versions in one gccone run
    gjobs = [(f, None) for f in cc] + [(f, None) for f in rf] + [(f, v) for f in fu for v, _ in VERSIONS]
    if gjobs and "gcc" not in skip:
        with ThreadPoolExecutor(max_workers=jobs) as pool:
            res = list(pool.map(lambda j: gcc_check(j[0], port, head_inc, j[1]), gjobs))
        for (f, v), (st, d) in zip(gjobs, res):
            if st != "OK" or d:
                add("gcc " + f + (f" [{v}]" if v else ""), st, d)
        n = sum(1 for _, (st, _) in zip(gjobs, res) if st == "OK")
        extra = f" + {len(rf)} regional + {len(fu) * len(VERSIONS)} fragment build(s)" if (rf or fu) else ""
        rows.append((f"gcc ({len(cc)} files{extra})", "OK" if n == len(gjobs) else f"{len(gjobs) - n} bad", ""))
    pjobs = [(f, None, 0) for f in cc] + [(f, v, num) for f in rf for v, num in VERSIONS]
    if pjobs and "ppc" not in skip:
        def probe(j):
            f, v, num = j
            return ppc_check_regional(f, port, v, num) if v else ppc_check(f, port)
        with ThreadPoolExecutor(max_workers=jobs) as pool:
            res = list(pool.map(probe, pjobs))
        for (f, v, _), (st, d) in zip(pjobs, res):
            if st != "OK":
                add("ppc32 " + f + (f" [{v}]" if v else ""), st, d)
        n = sum(1 for _, (st, _) in zip(pjobs, res) if st == "OK")
        extra = f" + {len(rf)} regional x2" if rf else ""
        rows.append((f"ppc32 probe ({len(cc)} files{extra})", "OK" if n == len(pjobs) else f"{len(pjobs) - n} bad", ""))
    audit_line = ""
    if ext_audits and cs:
        import portaudits    # the audits that bit the port, against the baseline (imports auditall: needs the repo root)
        arows, audit_line = portaudits.run(cs, files, quick_audits, jobs, audit_timeout, audit_tools)
        for n, s, d in arows:
            add(n, s, d)
    elif "--audits" in args and cs:
        p = sh([sys.executable, "tools/portable/auditall.py", "--files", *cs, "--jobs", str(min(jobs, 4))])
        last = (p.stdout.strip().splitlines() or [""])[-1]
        add("auditall (fast)", "OK" if p.returncode == 0 else "FAIL",
            last if p.returncode == 0 else (p.stdout + p.stderr)[-1500:])
    lf = [f for f in files if f.startswith(("src/", "include/"))]
    if cs and lf and "link" not in skip:
        p = sh([sys.executable, "tools/portable/linkcheck.py", "--jobs", str(min(jobs, 4)), "--files", *lf])
        last = (p.stdout.strip().splitlines() or [""])[-1]
        add("linkcheck", "OK" if p.returncode == 0 else "FAIL", last if p.returncode == 0 else (p.stdout + p.stderr)[-1500:])
    if lint:
        p = sh(["uv", "run", "tools/fzgx.py", "lint"])
        last = (p.stdout.strip().splitlines() or [""])[-1]
        add("lint", "OK" if p.returncode == 0 and last.startswith("0 finding") else "FAIL", last or p.stderr[-300:])
    print()
    w = max((len(r[0]) for r in rows), default=10)
    for n, s, d in rows:
        first = d.splitlines()[0] if d else ""
        print(f"{n:<{w}}  {s:<18} {first}")
    for n, s, d in rows:
        if s not in ("OK", "skipped") and len(d.splitlines()) > 1:
            print(f"\n--- {n}\n{d}")
    if audit_line:
        print(f"\n{audit_line}")
    print(f"\nportcheck: {'FAIL' if bad else 'OK'} ({bad} failing check(s))")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
