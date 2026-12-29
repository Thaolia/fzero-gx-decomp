#!/usr/bin/env python3
"""fnharness.py: compile ONE function of the decomp natively (host gcc) inside a stub prelude and run a scenario on it (round 16, M-163).

    python3 tools/portable/fnharness.py SPEC.json [--root R] [--rev REV] [--only A,B] [--keep] [--print-source RUN] [--list]
    python3 tools/portable/fnharness.py --selftest [--root R]

Why: the fixes of the port's `count - 1` class (u32 count of 0 -> index 0xFFFFFFFF, a console crash on LP64 and a wrap to keys[-1] on PPC32) are
host-only guards. A guard is only a fix when the old text crashes and the new one returns, and nothing else runs a function on its own: the object
oracle compares MWCC output and the port builds the whole game. This tool takes the function's TEXT from the source file (so the test follows the
file: a guard that is edited away makes it fail), wraps it with a small prelude (types, globals, stubs) and runs `main` with an argument that
picks the scenario. Nothing is written in the tree: files go to `$TMPDIR/fnharness-<uid>/` (and are unlinked after the run unless --keep).

SPEC (JSON; see tools/portable/fnharness_examples/fn_1_7AA50.json for a complete one):
  name        label of the spec
  cc, cflags  compiler (default gcc) and its flags (default -O2 -w -std=gnu11 -fwrapv -fno-strict-aliasing -fsigned-char)
  targets     [{label, file, marker | start+end}]: where the text is. file is relative to --root. `marker NAME` takes the lines between
              `fzgx:begin NAME` and `fzgx:end NAME` (an empty block is an error: the text lives elsewhere); `start`/`end` are regexes of the first and
              last line (inclusive; start must match once, end is the first match after it). Every run is done once per target.
  prelude     {includes: [headers], types: [C lines], globals: [C lines], stubs: [C lines]}, emitted in that order, then the extracted text
              (behind a `#line` of its file, so a compiler error points into the source), then `main`.
  main        C lines: the body of `int main(int argc, char **argv)`; argv[1] picks the scenario.
  variants    {name: {strip: [regex]}}: the extracted text with every match of each regex (DOTALL | MULTILINE) removed; a regex that matches nothing
              is a spec error (a stale variant must not pass as a no-op). `as-is` (the text unchanged) always exists. `preguard` uses it for the text
              before a host-only guard: the code that crashed.
  runs        [{name, variant (default as-is), args: [argv...], expect: {...}}]. expect: `exit` N (default 0) or `signal` NAME (SIGSEGV...), `stdout`
              [substrings that must all appear], `stdout_absent` [substrings that must not appear]. A run that exceeds `timeout` (default 10 s) is
              a failure of its own kind.

Exit status: 0 when every run (of every target) did what it expects, 1 when one did not (the line says what was observed), 2 for a bad
command line, spec, source or a missing compiler. --rev REV reads the targets from `git show REV:file` instead of the working tree (the old text
of a fix: the guarded expectations must fail there; a `strip` that finds nothing to strip is then not an error). --selftest checks the runner on synthetic specs and the fixture against the tree.
"""
import argparse
import json
import os
import re
import shutil
import signal
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent
FIXTURES = HERE / "fnharness_examples"
CFLAGS = ["-O2", "-w", "-std=gnu11", "-fwrapv", "-fno-strict-aliasing", "-fsigned-char"]


class SpecError(Exception):
    pass


def work_dir():
    d = Path(tempfile.gettempdir()) / ("fnharness-%d" % os.getuid())
    d.mkdir(exist_ok=True)
    return d


def read_source(root, rel, rev):
    if rev:
        r = subprocess.run(["git", "-C", str(root), "show", "%s:%s" % (rev, rel)], capture_output=True, text=True, errors="replace")
        if r.returncode != 0:
            raise SpecError("git show %s:%s failed: %s" % (rev, rel, r.stderr.strip()))
        return r.stdout
    p = Path(root) / rel
    if not p.is_file():
        raise SpecError("%s: no such file" % p)
    return p.read_text(errors="replace")


def extract(text, target):
    """(first line number 1-based, text) of the function text a target names."""
    lines = text.split("\n")
    if "marker" in target:
        name = target["marker"]
        b = re.compile(r"/\*\s*fzgx:begin\s+%s(\s[^*]*)?\*/" % re.escape(name))
        e = re.compile(r"/\*\s*fzgx:end\s+%s\s*\*/" % re.escape(name))
        bi = [i for i, ln in enumerate(lines) if b.search(ln)]
        ei = [i for i, ln in enumerate(lines) if e.search(ln)]
        if len(bi) != 1 or len(ei) != 1 or ei[0] <= bi[0]:
            raise SpecError("%s: marker %s: %d begin / %d end line(s)" % (target.get("label"), name, len(bi), len(ei)))
        body = lines[bi[0] + 1:ei[0]]
        if not "".join(body).strip():
            raise SpecError("%s: marker %s holds no text (an empty regional block: use start/end)" % (target.get("label"), name))
        return bi[0] + 2, "\n".join(body)
    if "start" in target and "end" in target:
        s, e = re.compile(target["start"]), re.compile(target["end"])
        si = [i for i, ln in enumerate(lines) if s.search(ln)]
        if len(si) != 1:
            raise SpecError("%s: start /%s/ matches %d line(s), it must match exactly one" % (target.get("label"), target["start"], len(si)))
        ei = next((i for i in range(si[0], len(lines)) if e.search(lines[i])), None)
        if ei is None:
            raise SpecError("%s: end /%s/ matches no line after the start" % (target.get("label"), target["end"]))
        return si[0] + 1, "\n".join(lines[si[0]:ei + 1])
    raise SpecError("%s: a target needs `marker` or `start` + `end`" % target.get("label"))


def variant_text(text, spec, variant, lenient=False):
    if variant == "as-is":
        return text
    v = spec.get("variants", {}).get(variant)
    if v is None:
        raise SpecError("unknown variant %r (as-is, %s)" % (variant, ", ".join(spec.get("variants", {}))))
    for rx in v.get("strip", []):
        text, n = re.subn(rx, "", text, flags=re.DOTALL | re.MULTILINE)
        if n == 0 and lenient:
            continue   # --rev: an old text has no guard to strip, it already is the pre-guard text
        if n == 0:
            raise SpecError("variant %s: strip /%s/ matches nothing in the text (the variant is stale)" % (variant, rx))
    return text


def build_source(spec, line0, file_label, text):
    p = spec.get("prelude", {})
    out = ["#include <%s>" % h for h in p.get("includes", [])]
    for key in ("types", "globals", "stubs"):
        out += p.get(key, [])
    out.append('#line %d "%s"' % (line0, file_label))
    out.append(text)
    out.append('#line 1 "fnharness-main"')
    out.append("int main(int argc, char **argv) {")
    out += spec.get("main", [])
    out.append("}")
    return "\n".join(out) + "\n"


def validate(spec):
    for k in ("name", "targets", "main", "runs"):
        if k not in spec:
            raise SpecError("spec has no %r" % k)
    labels = [t.get("label") for t in spec["targets"]]
    if not spec["targets"] or None in labels or len(set(labels)) != len(labels):
        raise SpecError("targets need distinct labels")
    for t in spec["targets"]:
        if "file" not in t:
            raise SpecError("target %s has no file" % t["label"])
    names = [r.get("name") for r in spec["runs"]]
    if not spec["runs"] or None in names or len(set(names)) != len(names):
        raise SpecError("runs need distinct names")
    for r in spec["runs"]:
        bad = set(r.get("expect", {})) - {"exit", "signal", "stdout", "stdout_absent"}
        if bad:
            raise SpecError("run %s: unknown expect key(s) %s" % (r["name"], ", ".join(sorted(bad))))
        sig = r.get("expect", {}).get("signal")
        if sig and not hasattr(signal, sig):
            raise SpecError("run %s: unknown signal %s" % (r["name"], sig))


def observe(argv, timeout):
    """(kind, value, stdout): kind exit | signal | timeout."""
    def limits():
        import resource
        resource.setrlimit(resource.RLIMIT_CORE, (0, 0))
    try:
        r = subprocess.run(argv, capture_output=True, text=True, errors="replace", timeout=timeout, preexec_fn=limits, stdin=subprocess.DEVNULL)
    except subprocess.TimeoutExpired as e:
        out = e.stdout.decode(errors="replace") if isinstance(e.stdout, bytes) else (e.stdout or "")
        return "timeout", timeout, out
    if r.returncode < 0:
        return "signal", signal.Signals(-r.returncode).name, r.stdout
    return "exit", r.returncode, r.stdout


def judge(expect, kind, value, out):
    """[problem lines] of an observation against an expectation ([] when it is what was expected)."""
    probs = []
    want_sig = expect.get("signal")
    if kind == "timeout":
        probs.append("timed out after %s s" % value)
    elif want_sig:
        if (kind, value) != ("signal", want_sig):
            probs.append("expected %s" % want_sig)
    elif (kind, value) != ("exit", expect.get("exit", 0)):
        probs.append("expected exit %s" % expect.get("exit", 0))
    for s in expect.get("stdout", []):
        if s not in out:
            probs.append("stdout lacks %r" % s)
    for s in expect.get("stdout_absent", []):
        if s in out:
            probs.append("stdout holds %r" % s)
    return probs


def run_spec(spec, root, rev=None, only=None, keep=False, print_source=None):
    """[(target label, run name, ok, text)] of every run of every target; SpecError for a bad spec or source."""
    validate(spec)
    cc = spec.get("cc", "gcc")
    if not shutil.which(cc):
        raise SpecError("compiler %s not found" % cc)
    wd, results = work_dir(), []
    for t in spec["targets"]:
        line0, text = extract(read_source(root, t["file"], rev), t)
        for r in spec["runs"]:
            if only and r["name"] not in only:
                continue
            body = variant_text(text, spec, r.get("variant", "as-is"), lenient=bool(rev))
            src = build_source(spec, line0, t["file"], body)
            if print_source == r["name"]:
                print(src)
            stem = "%s.%s.%s.%d" % (re.sub(r"\W", "_", spec["name"]), t["label"], re.sub(r"\W", "_", r["name"]), os.getpid())
            cfile, exe = wd / (stem + ".c"), wd / stem
            cfile.write_text(src)
            try:
                c = subprocess.run([cc] + spec.get("cflags", CFLAGS) + ["-o", str(exe), str(cfile)], capture_output=True, text=True, errors="replace")
                if c.returncode != 0:
                    results.append((t["label"], r["name"], False, "compile failed:\n" + "\n".join(c.stderr.strip().splitlines()[:12])))
                    continue
                kind, value, out = observe([str(exe)] + [str(a) for a in r.get("args", [])], spec.get("timeout", 10))
                probs = judge(r.get("expect", {}), kind, value, out)
                seen = "signal %s" % value if kind == "signal" else "exit %s" % value if kind == "exit" else "timeout"
                results.append((t["label"], r["name"], not probs, "observed %s%s" % (seen, "" if not probs else "; " + "; ".join(probs))))
            finally:
                if not keep:
                    for f in (cfile, exe):
                        f.unlink(missing_ok=True)
    return results


def report(spec, results):
    bad = 0
    for label, name, ok, text in results:
        print("%s %s / %s: %s" % ("ok  " if ok else "FAIL", label, name, text.split("\n")[0]))
        for extra in text.split("\n")[1:]:
            print("       " + extra)
        bad += 0 if ok else 1
    print("fnharness %s: %d run(s), %d failed -> %s" % (spec["name"], len(results), bad, "FAIL" if bad else "PASS"))
    return 1 if bad else 0


def load_spec(path):
    try:
        return json.loads(Path(path).read_text())
    except (OSError, ValueError) as e:
        raise SpecError("%s: %s" % (path, e))


def selftest(root):
    """The runner on synthetic specs (scratch files only) and the shipped fixture against the tree."""
    wd = work_dir()
    fails = 0

    def case(label, ok, detail=""):
        nonlocal fails
        print("%s %s%s" % ("ok  " if ok else "FAIL", label, "" if ok else "\n       " + detail))
        fails += 0 if ok else 1

    def synth(body, runs, extra=None, main=None, variants=None):
        src = wd / ("selftest.%d.c" % os.getpid())
        src.write_text("/* fzgx:begin f */\n%s\n/* fzgx:end f */\n/* fzgx:begin empty */\n/* fzgx:end empty */\n" % body)
        spec = {"name": "synthetic", "targets": [{"label": "t", "file": src.name, "marker": "f"}],
                "prelude": {"includes": ["stdio.h"]}, "main": main or ["return f(argc);"], "runs": runs, "timeout": 2}
        spec.update(extra or {})
        if variants:
            spec["variants"] = variants
        return spec, src

    def go(spec, src):
        try:
            res = run_spec(spec, wd)
            return res, None
        except SpecError as e:
            return None, str(e)
        finally:
            src.unlink(missing_ok=True)

    spec, src = synth("int f(int a) { return a - 2; }", [{"name": "r", "args": ["x"], "expect": {"exit": 0}}])
    res, err = go(spec, src)
    case("a function that returns what the run expects is ok", res and res[0][2], str(res or err))
    spec, src = synth("int f(int a) { return a; }", [{"name": "r", "args": ["x"], "expect": {"exit": 0}}])
    res, err = go(spec, src)
    case("an unexpected exit status is a FAIL that names the observed status", res and not res[0][2] and "observed exit 2; expected exit 0" in res[0][3], str(res or err))
    crash = "int f(int a) { volatile int *p = 0; return *p; }"
    spec, src = synth(crash, [{"name": "r", "expect": {"signal": "SIGSEGV"}}])
    res, err = go(spec, src)
    case("a crash is observed as SIGSEGV and matches an expected SIGSEGV", res and res[0][2], str(res or err))
    spec, src = synth(crash, [{"name": "r", "expect": {"exit": 0}}])
    res, err = go(spec, src)
    case("the same crash against an expected return is a FAIL naming the signal", res and not res[0][2] and "observed signal SIGSEGV; expected exit 0" in res[0][3], str(res or err))
    spec, src = synth("int f(int a) { for (;;) {} return a; }", [{"name": "r"}])
    res, err = go(spec, src)
    case("a run that does not end is a timeout FAIL", res and not res[0][2] and "timed out" in res[0][3], str(res or err))
    spec, src = synth("int f(int a) { return undefined_name; }", [{"name": "r"}])
    res, err = go(spec, src)
    case("a compile error is a FAIL with the compiler's lines", res and not res[0][2] and res[0][3].startswith("compile failed") and "undefined_name" in res[0][3], str(res or err))
    spec, src = synth("int f(int a) { printf(\"hello\\n\"); return 0; }", [{"name": "r", "expect": {"stdout": ["hello"], "stdout_absent": ["bye"]}}])
    res, err = go(spec, src)
    case("stdout / stdout_absent are checked", res and res[0][2], str(res or err))
    spec, src = synth("int f(int a) { printf(\"hello\\n\"); return 0; }", [{"name": "r", "expect": {"stdout": ["bye"]}}])
    res, err = go(spec, src)
    case("a missing stdout text is a FAIL", res and not res[0][2] and "lacks 'bye'" in res[0][3], str(res or err))
    body = "int f(int a) {\n#ifndef GUARD_OFF\n    if (a > 5) { return 0; }\n#endif\n    volatile int *p = 0; return *p;\n}"
    spec, src = synth(body, [{"name": "r", "variant": "bare", "expect": {"signal": "SIGSEGV"}}], variants={"bare": {"strip": ["#ifndef GUARD_OFF\\n.*?#endif\\n"]}})
    res, err = go(spec, src)
    case("a variant strips the matching text (the guard) before compiling", res and res[0][2], str(res or err))
    spec, src = synth(body, [{"name": "r", "variant": "bare"}], variants={"bare": {"strip": ["no such text"]}})
    res, err = go(spec, src)
    case("a strip that matches nothing is a spec error, not a silent no-op", res is None and "matches nothing" in err, str(res or err))
    spec, src = synth("int f(int a) { return 0; }", [{"name": "r"}], extra={"targets": [{"label": "t", "file": "x", "marker": "missing"}]})
    spec["targets"][0]["file"] = src.name
    res, err = go(spec, src)
    case("a marker that is not in the file is a spec error", res is None and "0 begin" in err, str(res or err))
    spec, src = synth("int f(int a) { return 0; }", [{"name": "r"}], extra={"targets": [{"label": "t", "file": "x", "marker": "empty"}]})
    spec["targets"][0]["file"] = src.name
    res, err = go(spec, src)
    case("an empty regional marker block is a spec error that points to start/end", res is None and "holds no text" in err, str(res or err))
    spec, src = synth("int f(int a) {\n    return 0;\n}", [{"name": "r"}],
                      extra={"targets": [{"label": "t", "file": "x", "start": r"^int f\(", "end": r"^\}$"}]})
    spec["targets"][0]["file"] = src.name
    res, err = go(spec, src)
    case("start/end selects the text", res and res[0][2], str(res or err))
    spec, src = synth("int f(int a) { return 0; }", [{"name": "r", "expect": {"signal": "SIGNOPE"}}])
    res, err = go(spec, src)
    case("an unknown signal name is a spec error", res is None and "SIGNOPE" in err, str(res or err))

    fx = FIXTURES / "fn_1_7AA50.json"
    try:
        spec = load_spec(fx)
        res = run_spec(spec, root)
        case("fixture fn_1_7AA50: every run (USA + PAL text, guarded / pre-guard) is as expected in the tree", all(r[2] for r in res) and len(res) >= 8,
             "\n       ".join("%s/%s: %s" % (a, b, d) for a, b, ok, d in res if not ok) or "only %d run(s)" % len(res))
        # The old input: the guarded expectations must FAIL on the text without the guard. The pre-guard text of the tree is the as-is text
        # with the guard stripped, so a run of the as-is expectations on the stripped variant is "the old code under the new test".
        old = json.loads(json.dumps(spec))
        for r in old["runs"]:
            if r.get("variant", "as-is") == "as-is":
                r["variant"] = "preguard"
        res = run_spec(old, root)
        shown = [r for r in res if not r[2]]
        case("fixture fn_1_7AA50 on the pre-guard text: the guarded expectations FAIL (the test sees the old crash)",
             len(shown) >= 4 and all("observed signal SIGSEGV; expected exit 0" in r[3] for r in shown),
             "\n       ".join("%s/%s: %s" % (a, b, d) for a, b, ok, d in res))
    except SpecError as e:
        case("fixture fn_1_7AA50 loads and runs", False, str(e))

    fx = FIXTURES / "fn_1_548AC.json"
    try:
        spec = load_spec(fx)
        res = run_spec(spec, root)
        case("fixture fn_1_548AC: every run (USA ord_tbl.c + PAL font_c_regional.c, zeroed / no memset) is as expected in the tree",
             all(r[2] for r in res) and len(res) >= 4, "\n       ".join("%s/%s: %s" % (a, b, d) for a, b, ok, d in res if not ok) or "only %d run(s)" % len(res))
        old = json.loads(json.dumps(spec))
        for r in old["runs"]:
            if r.get("variant", "as-is") == "as-is":
                r["variant"] = "nomemset"
        res = run_spec(old, root)
        shown = [r for r in res if not r[2]]
        case("fixture fn_1_548AC on the text without the memset: the zeroed expectation FAILS (160 stale bytes)",
             len(shown) >= 2 and all("lacks 'first=1 stale=0 " in r[3] for r in shown), "\n       ".join("%s/%s: %s" % (a, b, d) for a, b, ok, d in res))
    except SpecError as e:
        case("fixture fn_1_548AC loads and runs", False, str(e))

    fx = FIXTURES / "axrna_transfer.json"
    try:
        res = run_spec(load_spec(fx), root)
        case("fixture axrna_transfer: the member-wise store leaves the padding at 0, the whole-struct text (wholecopy) leaves the stack bytes",
             all(r[2] for r in res) and len(res) >= 2, "\n       ".join("%s/%s: %s" % (a, b, d) for a, b, ok, d in res if not ok) or "only %d run(s)" % len(res))
    except SpecError as e:
        case("fixture axrna_transfer loads and runs", False, str(e))

    fx = FIXTURES / "fzgx_work_block_check.json"
    try:
        res = run_spec(load_spec(fx), root)
        case("fixture fzgx_work_block_check: the detector reports an overwritten work block once and stays silent while it is intact",
             all(r[2] for r in res) and len(res) >= 2, "\n       ".join("%s/%s: %s" % (a, b, d) for a, b, ok, d in res if not ok) or "only %d run(s)" % len(res))
    except SpecError as e:
        case("fixture fzgx_work_block_check loads and runs", False, str(e))

    fx = FIXTURES / "fn_80009830.json"
    try:
        res = run_spec(load_spec(fx), root)
        case("fixture fn_80009830: the heap hands out zeroed blocks, the text without the memset hands out the stale bytes",
             all(r[2] for r in res) and len(res) >= 2, "\n       ".join("%s/%s: %s" % (a, b, d) for a, b, ok, d in res if not ok) or "only %d run(s)" % len(res))
    except SpecError as e:
        case("fixture fn_80009830 loads and runs", False, str(e))

    fx = FIXTURES / "fn_800678E4.json"
    try:
        res = run_spec(load_spec(fx), root)
        case("fixture fn_800678E4: the bank addresses keep their upper half (uptr end), the u32 text of the old function truncates them",
             all(r[2] for r in res) and len(res) >= 4, "\n       ".join("%s/%s: %s" % (a, b, d) for a, b, ok, d in res if not ok) or "only %d run(s)" % len(res))
    except SpecError as e:
        case("fixture fn_800678E4 loads and runs", False, str(e))
    for name, runs, what in (
            ("InitCallback", 1, "the DSP mail carries the MMU handle of the work area, not the low half of its pointer"),
            ("__count_trailing_zerol", 1, "the 32-bit mask `(u32)(~0UL)` ends the loop and matches the reference count"),
            ("fn_80006DAC", 2, "a result with zero low 32 bits is not read as success, the text without the guard is"),
            ("fn_1_C00EC", 1, "the PAL arm reads PAL's language rows"),
            ("fn_80022EA4", 1, "PAL's fn_80022EA4 lays out the voice table over 0x11800 bytes (AXPB 0xF4, AXVPB 0x22C)"),
            ("lbl_10_bss_51750", 1, "the PAL read at +2 is lbl_10_bss_51752"),
            ("lbl_801A697C", 16, "every Pad PAL fragment reads PAL's word, lbl_801A9E38"),
            ("OSCreateThread", 1, "the stack top is aligned with `& ~(uptr)7`: a stack above 4 GiB keeps its upper half"),
            ("coli_host_alloc", 4, "a count * size that wraps 32 bits panics instead of handing out a small block"),
            ("fn_1_8F62C_part", 10, "the result record's unk_A is zero before it is copied into the car object"),
            ("fn_800087F4", 4, "the colour alpha byte is zero before the TEV colour cache stores it"),
            ("fn_80022EA4_usa", 1, "USA's AX voice table (0x11400 bytes) is large enough for what fn_80022EA4 clears"),
            ("lbl_801A9E48", 1, "PAL's PADReset text names PAL's callback and reset-flag objects"),
            ("lbl_8_data_200", 2, "the title tables are defined once for the PAL host, by title_pal46_regional.c"),
            ("SPEC2_MakeStatus", 5, "PAL's barrel arm (type 0x0900xxxx, button bit 0x80 clear) zeroes the sticks and sets the lbl_801A9E4C bit before the clamps"),
            ("coli_share_capacity", 7, "the share table's slot count wraps or hangs on a 32-bit sum: it panics past 2^27 slots"),
            ("coli_build_polys", 4, "a polygon run whose byte size wraps 32 bits is refused, not kept"),
            ("coli_build_object_cells", 4, "the grid cell count of an object is a 64-bit product: a wrapped count is refused"),
            ("fn_8000613C", 2, "the glyph block is cleared on the host before fn_8000D1F0 ORs the glyph into it"),
            ("lbl_8_data_318", 2, "the PAL scene table names fn_8_1400 in the intro slot, in title.c and in the fragment"),
            ("lbl_8_data_62D0", 1, "the title text table is defined once for the PAL host, by title_pal46_regional.c"),
            ("fn_80021BB0", 2, "the PAL host loads PAL's 7,872-byte DSP image lbl_80128B00, not USA's lbl_80126240"),
            ("fn_1_F79C8", 8, "the PAL host restores the language the save holds (byte 0..4), and ignores a byte above 4"),
            ("lbl_17_data_6445C", 9, "the PAL host's 0x98-byte object holds PAL's fallback file name falcon_int_e.bin"),
            ("lbl_1_data_418D4", 6, "the six cells of the PAL language table are PAL's texts (English, German, French, Spanish, Italian, Japanese)"),
            ("lbl_1_data_42018", 24, "the 15 difficulty-name objects of lbl_1_rodata_90F0 hold PAL's text"),
            ("fn_1_13A460", 12, "the six retail-size packet structs of sel_static_disp end with FONT_PACKET_HOST_TAIL (USA unit and five PAL regionals): the 16 bytes after the local no longer reach the sprite buffer"),
            ("fn_1_139D60", 2, "the packet array is sizeof(FontDrawPacket) and its 16 host tail bytes are zeroed"),
            ("fn_1_49410", 1, "the PAL host fn_1_49410 gives the font state PAL's retail defaults (colour FFFFFFFF, z 3D4CCCCD = 0.05f, scales 1.0f, shadow 0.75f) from the objects 10C0 / 10D4 / 10E0, not from the bytes behind FD0"),
            ("fn_1_13F7F8", 21, "the PAL host's text table lbl_1_data_414D8 has PAL's 21 rows of six cells (id 20 read the object after the 20-row USA member)"),
            ("fn_1_32A40", 8, "the host zeroes the whole RacerStatus before the branches: the else branch's 16 bytes and the 2 padding bytes no longer carry the stack (USA game.c and the live PAL text)"),
            ("fn_4_7938", 2, "the controller menu of option passes PAL's guide-bar word 0x24000000 on both compile files (the USA word drew 'Save changes')"),
            ("fn_10_E45C", 2, "the Select Mode guide bars pass PAL's word 0x24000000 through PAL_VALUE"),
            ("fn_1_13ABA8", 7, "the PAL callee draws ids 6,3 for 0x24000000 and 6,20 for the USA word 0x28000000"),
            ("fn_1_581AC", 7, "the host queues the caller's `count` vertices and zeroes the other slots of the line: nothing from behind the 12-vertex array"),
            ("fn_1_12A7C4", 14, "the archive branch copies at most the file's length (real ARC open path, big-endian FST) and zeroes the rest; the DVD branch zeroes past the file's length too"),
            ("fn_4_AC58", 2, "the JP host draws the guide bar retail JP draws (0x28000000) whatever the controller state"),
            ("fn_3_BA74", 14, "the emblem projection skips a piece id outside its slot's 25 (an empty slot holds 0)"),
            ("fn_1_D2404", 6, "a race-order portrait whose place changes right after an update is shown 20 frames later"),
            ("fn_1_80294", 4, "the car loader hands NULL, not an unset value, to the model loader when no colour bit is set"),
            ("fn_1_F5458", 4, "the spline reads nothing before its first key (u32 index -1)"),
            ("fn_1_F326C", 4, "the replay flags of racers 4..29 stay out of the state's four bytes and its buffer pointer"),
            ("fn_1_14C35C", 5, "the name cursor counts characters, so a full two-byte name stays in its 20 bytes"),
            ("fn_1_147A04", 3, "the cursor mark behind a full name stays in the host's loc_34"),
            ("fn_1_141754", 1, "the label draws its six glyph widths in retail order on a little-endian host"),
            ("fn_1_D4370", 3, "the lightning timer holds before the first series instead of walking past the five flashes"),
            ("lbl_1_rodata_DCD4", 5, "Story classes 5 to 7 read retail's machine stocks"),
            ("fn_1_A02F0_wait", 12, "a 100 ms sound wait on the host neither sets the time-out flag nor restarts the sound system"),
            ("fn_12_3C4A8", 1, "the table-driven YUYV converter writes the planes' bytes in retail order"),
            ("fn_12_3C8CC", 1, "the second YUYV converter writes the planes' bytes in retail order"),
            ("fn_1_CFB28", 4, "venue 0 and 20 slice the venue name with the status byte retail leaves in r31"),
            ("fn_1_5B578", 2, "the ring effect keeps its size: the three stack words no code writes are zero on the host"),
            ("fn_1_8DD54", 3, "the 30th car hidden at LOD 5 subtracts nothing from past the LOD time table"),
            ("fn_10_4D78_pal", 3, "the PAL selection keeps the chosen machines in modes 20 and 16"),
            ("fn_1_2F294_pal", 3, "the PAL pause confirmation box draws PAL's line order and positions"),
            ("fn_1_F7954_pal", 3, "the PAL save holds the chosen language"),
            ("memcard_pal_files", 14, "German, French, Spanish and Italian write their own banner files, not the English ones"),
            ("jp_font_ordinal_suffix", 2, "a Japanese host of the PAL sprite copies keeps the USA/JP ordinal suffix table"),
            ("pal_font_ordinal_suffix", 2, "the PAL host ordinal suffix table is retail PAL's, column 2 empty")):
        fx = FIXTURES / (name + ".json")
        try:
            res = run_spec(load_spec(fx), root)
            case("fixture %s: %s" % (name, what),
                 all(r[2] for r in res) and len(res) >= runs, "\n       ".join("%s/%s: %s" % (a, b, d) for a, b, ok, d in res if not ok) or "only %d run(s)" % len(res))
        except SpecError as e:
            case("fixture %s loads and runs" % name, False, str(e))
    try:
        res = run_spec(load_spec(FIXTURES / "fn_1_49410.json"), root, rev="85cdaeea")
        shown = [r for r in res if not r[2]]
        case("fixture fn_1_49410 on the text of 85cdaeea (the FD0 view): the retail-defaults run FAILS (colour 00007A44, z 0)",
             len(shown) == 1 and "lacks 'color=FFFFFFFF" in shown[0][3], "\n       ".join("%s/%s: %s" % (a, b, d) for a, b, ok, d in res))
    except SpecError as e:
        case("fixture fn_1_49410 on the old text loads and runs", False, str(e))
    try:
        res = run_spec(load_spec(FIXTURES / "fn_1_32A40.json"), root, rev="0f9133b6")
        shown = [r for r in res if not r[2]]
        case("fixture fn_1_32A40 on the text of 0f9133b6 (no memset): the else and c runs FAIL on usa and pal (4 failing runs)",
             len(shown) == 4, "\n       ".join("%s/%s: %s" % (a, b, d) for a, b, ok, d in res))
    except SpecError as e:
        case("fixture fn_1_32A40 on the old text loads and runs", False, str(e))
    try:
        res = run_spec(load_spec(FIXTURES / "fn_4_7938.json"), root, rev="fbc5b3c4")
        shown = [r for r in res if not r[2]]
        case("fixture fn_4_7938 on the text of fbc5b3c4 (the USA flag word): 2 runs FAIL",
             len(shown) == 2, "\n       ".join("%s/%s: %s" % (a, b, d) for a, b, ok, d in res))
    except SpecError as e:
        case("fixture fn_4_7938 on the old text loads and runs", False, str(e))
    try:
        res = run_spec(load_spec(FIXTURES / "fn_10_E45C.json"), root, rev="fbc5b3c4")
        shown = [r for r in res if not r[2]]
        case("fixture fn_10_E45C on the text of fbc5b3c4 (the USA flag word): 2 runs FAIL",
             len(shown) == 2, "\n       ".join("%s/%s: %s" % (a, b, d) for a, b, ok, d in res))
    except SpecError as e:
        case("fixture fn_10_E45C on the old text loads and runs", False, str(e))
    try:
        res = run_spec(load_spec(FIXTURES / "fn_4_AC58.json"), root, rev="e918c15a")
        shown = [r for r in res if not r[2]]
        case("fixture fn_4_AC58 on the text of e918c15a (the USA branch on the JP host): 2 runs FAIL",
             len(shown) == 2, "\n       ".join("%s/%s: %s" % (a, b, d) for a, b, ok, d in res))
    except SpecError as e:
        case("fixture fn_4_AC58 on the old text loads and runs", False, str(e))
    try:
        res = run_spec(load_spec(FIXTURES / "fn_1_12A7C4.json"), root, rev="42d454bf")
        shown = [r for r in res if not r[2]]
        case("fixture fn_1_12A7C4 on the text of 42d454bf (copies `size` bytes): the last-file, middle-file and three DVD runs FAIL",
             sorted(r[1] for r in shown) == ["dvd-mid-block", "dvd-missing-file", "dvd-short-file", "last-file", "middle-file"],
             "\n       ".join("%s/%s: %s" % (a, b, d) for a, b, ok, d in res))
    except SpecError as e:
        case("fixture fn_1_12A7C4 on the old text loads and runs", False, str(e))
    for name, failing in (("fn_1_12A7C4", ["dvd-mid-block", "dvd-missing-file", "dvd-short-file"]),
                          ("fn_1_581AC", ["effect-12-machine-a", "effect-12-machine-b"])):
        try:
            res = run_spec(load_spec(FIXTURES / (name + ".json")), root, rev="e918c15a")
            case("fixture %s on the text of e918c15a (before round 900): exactly %s FAIL" % (name, ", ".join(failing)),
                 sorted(r[1] for r in res if not r[2]) == failing, "\n       ".join("%s/%s: %s" % (a, b, d) for a, b, ok, d in res))
        except SpecError as e:
            case("fixture %s on the old text loads and runs" % name, False, str(e))
    r = subprocess.run([sys.executable, str(HERE / "fnharness.py"), "-h"], capture_output=True, text=True)
    case("-h exits 0", r.returncode == 0 and "fnharness" in r.stdout, r.stdout + r.stderr)
    r = subprocess.run([sys.executable, str(HERE / "fnharness.py"), "--nope"], capture_output=True, text=True)
    case("an unknown option is a usage error (exit 2)", r.returncode == 2, "exit %d" % r.returncode)
    print("fnharness selftest: %s" % ("FAIL" if fails else "PASS"))
    return 1 if fails else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0], formatter_class=argparse.RawDescriptionHelpFormatter, epilog=__doc__)
    ap.add_argument("spec", nargs="?", help="the spec JSON")
    ap.add_argument("--root", default=str(ROOT), help="the checkout the targets' files are read from (default: this one)")
    ap.add_argument("--rev", help="read the targets from `git show REV:file` instead of the working tree")
    ap.add_argument("--only", action="append", metavar="A,B", help="run only these runs")
    ap.add_argument("--keep", action="store_true", help="keep the generated .c and the executable in $TMPDIR/fnharness-<uid>/")
    ap.add_argument("--print-source", metavar="RUN", help="print the generated C of this run")
    ap.add_argument("--list", action="store_true", help="print the targets and runs, run nothing")
    ap.add_argument("--selftest", action="store_true", help="check the runner and the shipped fixture")
    a = ap.parse_args()
    root = Path(a.root).resolve()
    if a.selftest:
        return selftest(root)
    if not a.spec:
        ap.error("a spec file is required")
    try:
        spec = load_spec(a.spec)
        validate(spec)
        if a.list:
            for t in spec["targets"]:
                print("target %-8s %s" % (t["label"], t["file"]))
            for r in spec["runs"]:
                print("run    %-24s variant %-9s args %s expect %s" % (r["name"], r.get("variant", "as-is"), r.get("args", []), r.get("expect", {})))
            return 0
        only = [x for v in a.only or [] for x in v.split(",") if x]
        known = {r["name"] for r in spec["runs"]}
        if set(only) - known:
            ap.error("--only: unknown run %s" % ", ".join(sorted(set(only) - known)))
        results = run_spec(spec, root, a.rev, only, a.keep, a.print_source)
    except SpecError as e:
        sys.stderr.write("fnharness: %s\n" % e)
        return 2
    return report(spec, results)


if __name__ == "__main__":
    sys.exit(main())
