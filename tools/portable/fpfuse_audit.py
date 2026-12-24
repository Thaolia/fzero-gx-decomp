#!/usr/bin/env python3
"""Floating-point fusion: MWCC and GCC do not fuse a multiply and an add the same way (r520).

The owner's decision (2026-12-05): the port must be exact in floating point. Gekko has fmadds/fmsubs/fnmadds/fnmsubs (one
rounding of a*c +- b); MWCC emits them for its own set of expressions (retail: 2268 fused operations in the matched C,
every one a fixed rounding the original game computed), GCC for another (the port's default `-ffp-contract=fast`:
4558 on the same functions) and `-ffp-contract=off` for none. A one-ulp difference grows in the physics and the collision code
until a replay of a real console run diverges. include/fzgx_ppcfp.h (fzgx_fmadds, fzgx_fmuls ..., FZGX_FMULS, FZGX_MADD_EQ)
pins every operation of a converted function whatever the compiler's mode is; this audit finds the functions that are not
converted and still depend on it.

Method, per C source of the GFZE01 build that has floating-point code in retail (units.json symbols against the retail
disassembly of build/GFZE01/*asm*):
  retail   the fused operations of the function in the retail asm (fmadd/fmsub/fnmadd/fnmsub, single and double, plus the
           ps_ madd/msub family), and the multiplies and adds left unfused (a mul feeding an add that MWCC did not fuse)
  host     the fused operations GCC (the port's flags, portflags.json) emits for the same function with -ffp-contract=off,
           =fast (the port's default) and =on, read from the `-S` output: fmadd/fmsub/fnmadd/fnmsub and fmla/fmls
  source   the preprocessed unit (`-E`, with line markers): which functions go through the fzgx_f* helpers (a call chain
           through the header functions that retail inlines is followed), how many fused / unfused helper operations each has,
           `sqrt`/`sqrtf`/`__builtin_sqrt*`, `__frsqrte`, `#pragma fp_contract` and the units' `-fp_contract off` flags

Classes (key `class|file|function|detail`, no line numbers; the numbers are in the row, not in the key):
  F-fuse     HIGH  the function does not use the helpers and none of the three modes gives the retail count
             MED   a mode other than the port's (`fast`) gives it: `-ffp-contract=off` closes it (detail `mode`)
  F-helper   INFO  the function uses the helpers, the three modes agree and the count of helper operations is retail's (when the
                   host emits another number of instructions, GCC merged, duplicated or vectorised operations: the message says so)
             MED   `census`: the helper operations are not retail's number; `partial`: the three modes differ (arithmetic left
                   outside the helpers still contracts)
  F-sqrt     MED   sqrt/sqrtf/__builtin_sqrt in a function where retail has frsqrte or fsqrt (the hardware estimate and the
                   Newton steps are not the correctly rounded root); LOW where retail calls a sqrt
  F-frsqrte  HIGH  `__frsqrte` called without fzgx_frsqrte / fzgx_ppc_rsqrt: the port's `__frsqrte` is 1/sqrt, not the 5-bit estimate
  F-pragma   MED   a `#pragma fp_contract off` region (or a unit's `-fp_contract off`) without a host counterpart in a file where
                   a function of the region is not exact in the port's mode; LOW when every function of it is exact
Ranks: HIGH, MED, LOW, INFO, triaged (a HIGH/MED row of tools/portable/fpfuse_triage.json: [{file (glob), fn? (name or list),
cls?, why}], `why` mandatory). A function that GCC inlines everywhere has no body of its own and is not compared (counted in
--stats); the host count of a function includes what GCC inlined into it, retail's what MWCC inlined (the noise of the audit:
read a row's `gcc_inlined` / `members` before fixing). A count match is necessary, not sufficient: it does not say which
multiply meets which add (the helpers pin it; their values are for a Gekko emulator to check); single and double
fused operations are counted apart (a vector fmla counts its lanes, a ps_ op two), the sign variants (fmadd/fnmsub) are not.
A product written as an fma with a -0.0 addend is a plain product, not a fused operation, in the host count and in the census of the
helper operations: fzgx_fmuls (single, `movi v.2s, 0x80, lsl 24`), FZGX_DMUL and FZGX_DDIV2 (double: `mov x, -9223372036854775808`
then `fmov d, x`, or `dup v.2d, x` for the two lanes of a vectorised pair, whose fmla then accumulates into the -0.0 vector). Which
registers hold -0.0 is a forward must-analysis over the basic blocks of the function (GCC keeps the constant in one register and
reuses it for other values on other paths), so a register counts only when every path to the fma sets it; a call forgets all but
v8-v15; a `mov v, v` copy of the vector keeps it. In the census a `__builtin_fma(a, c, -0.0)` of the preprocessed source is a plain
operation too. Known artifact (INFO, not a defect): GCC emits another number of fused instructions than the helpers pin when it
merges identical helper calls (effect.c fn_1_5DFA4: 4 of 8, effect_car.c fn_1_6AF70: 6 of 10) or duplicates them (loop peeling).
The retail side includes the callees MWCC inlined (no symbol of their own) and the host side the same ones; a callee retail calls
that GCC inlined is added to the retail side; `.sym` entry labels of one `.fn` are one row (key: the `.fn`).

  python3 tools/portable/fpfuse_audit.py [FILE.c ...] [--only SUBSTR] [--all] [--stats] [--top N] [--regional] [--rev REV]
        [--jobs N] [--json OUT] [--md OUT] [--triage F | --no-triage] [--no-cache]

--rev REV audits the tree of a git revision (retail asm is always the live tree's). --regional is accepted for auditall: the
PAL/JP fragments have no GFZE01 retail to compare with and are not compiled.
Cost: cold 6m49 with --jobs 6 (186 files that have floating point in retail, four GCC runs each), warm about 1 minute.
Cache: .fzgx/portable/fpfuse_cache/ (the three asm outputs and the preprocessed unit, compressed, keyed by tool version, GCC,
flags, file bytes; valid while every file the compile read is unchanged); the parse is redone on every run.
"""
import argparse
import bisect
import collections
import concurrent.futures
import fnmatch
import glob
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
sys.path.insert(0, str(HERE))
ROOT = Path.cwd().resolve()
LIVE = Path(os.environ.get("FPFUSE_LIVE") or ROOT)
TOOL_VERSION = "3"            # the compile cache (what is compiled and kept)
RETAIL_VERSION = "4"          # the retail table cache
CACHE = LIVE / ".fzgx/portable/fpfuse_cache"
DEVKITPRO = Path(os.environ.get("DEVKITPRO", "/opt/devkitpro"))
GCC = str(DEVKITPRO / "devkitA64/bin/aarch64-none-elf-gcc")
VERSION = "GFZE01"
MODES = ("off", "fast", "on")
RANKS = ("HIGH", "MED", "LOW", "INFO", "triaged")
RANKORDER = {r: i for i, r in enumerate(RANKS)}
CLASSES = ("F-fuse", "F-helper", "F-sqrt", "F-frsqrte", "F-pragma")


# ---------------------------------------------------------------------------------------------------------------------
# retail: fused and unfused operations of every function of the retail disassembly

RET_LINE = re.compile(r"\*/\t(\w+)\.?\s")
RET_FUSED = re.compile(r"^f(n?m(?:add|sub))s?$")
RET_PS_FUSED = re.compile(r"^ps_n?m(?:add|sub)")
RET_MUL = re.compile(r"^(fmuls?|ps_mul)")
RET_ADD = re.compile(r"^(fadds?|fsubs?|ps_add|ps_sub|ps_sum)")


def retail_files(live):
    """[(module, path)]: build/GFZE01/asm/dol is `main`, build/GFZE01/<m>/asm is <m>"""
    out = []
    base = live / "build" / VERSION
    for p in sorted(glob.glob(str(base / "asm/dol/**/*.s"), recursive=True)):
        out.append(("main", p))
    for d in sorted(glob.glob(str(base / "*/asm"))):
        m = os.path.basename(os.path.dirname(d))
        if m == "asm":
            continue
        for p in sorted(glob.glob(d + "/**/*.s", recursive=True)):
            out.append((m, p))
    return out


def retail_table(live):
    """{(module, function): {fused: {mnemonic: n}, ps, mul, add, frsqrte, fsqrt, fdiv}} (cached by file sizes and mtimes)"""
    files = retail_files(live)
    fp = hashlib.sha1(RETAIL_VERSION.encode() + "\0".join(
        "%s:%s:%d:%d" % (m, p, os.stat(p).st_size, os.stat(p).st_mtime_ns) for m, p in files).encode()).hexdigest()
    cf = CACHE / "retail.json"
    try:
        c = json.loads(cf.read_text())
        if c["fp"] == fp:
            return {tuple(k.split("::", 1)): v for k, v in c["table"].items()}
    except (OSError, ValueError, KeyError):
        pass
    table = {}

    def blank():
        return {"fused": collections.Counter(), "ps": 0, "mul": 0, "add": 0, "frsqrte": 0, "fsqrt": 0, "fdiv": 0}

    for mod, path in files:
        active = []                    # [(name, counters)]: the function and every `.sym` entry label inside it (counts from the label on)
        for ln in open(path, errors="replace"):
            if ln.startswith(".fn "):
                active = [(ln.split()[1].rstrip(","), blank(), None)]
            elif ln.startswith(".sym ") and active:
                active.append((ln.split()[1].rstrip(","), blank(), active[0][0]))
            elif ln.startswith(".endfn"):
                for nm, cur, is_sym in active:
                    cur["fused"] = dict(cur["fused"])
                    cur["sym"] = is_sym                    # None for a function, the name of its `.fn` for an entry label
                    table.setdefault((mod, nm), cur)
                active = []
            elif active:
                m = RET_LINE.search(ln)
                if not m:
                    continue
                mn = m.group(1)
                if mn[0] != "f" and not mn.startswith("ps_"):
                    continue
                for _nm, cur, _s in active:
                    if RET_FUSED.match(mn):
                        cur["fused"][mn] += 1
                    elif RET_PS_FUSED.match(mn):
                        cur["ps"] += 1
                    elif RET_MUL.match(mn):
                        cur["mul"] += 1
                    elif RET_ADD.match(mn):
                        cur["add"] += 1
                    elif mn.startswith("frsqrte"):
                        cur["frsqrte"] += 1
                    elif mn.startswith("fsqrt"):
                        cur["fsqrt"] += 1
                    elif mn.startswith("fdiv"):
                        cur["fdiv"] += 1
    CACHE.mkdir(parents=True, exist_ok=True)
    tmp = cf.with_suffix(".%d.tmp" % os.getpid())
    tmp.write_text(json.dumps({"fp": fp, "table": {"%s::%s" % k: v for k, v in table.items()}}))
    os.replace(tmp, cf)
    return table


def retail_tuple(r):
    """(single, double) fused operations: a paired-single op is two single-precision lanes"""
    ns = sum(v for k, v in r["fused"].items() if k.endswith("s")) + 2 * r["ps"]
    return (ns, sum(r["fused"].values()) - sum(v for k, v in r["fused"].items() if k.endswith("s")))


def retail_fused(r):
    return sum(retail_tuple(r))


def retail_has_fp(r):
    return retail_fused(r) or r["mul"] or r["add"] or r["frsqrte"] or r["fsqrt"] or r["fdiv"]


# ---------------------------------------------------------------------------------------------------------------------
# host: fused operations per function of a GCC `-S` output

A64_FUSED = re.compile(r"^\t(fmadd|fmsub|fnmadd|fnmsub)\t([sdh])\d+, [sdh]\d+, [sdh]\d+, ([sdh]\d+)")
A64_VEC = re.compile(r"^\t(fmla|fmls)\t(?:v\d+\.(\d+)([sdh])|([sdh])\d+)")
A64_PLAIN = re.compile(r"^\t(fmul|fadd|fsub|fdiv|fsqrt|frsqrte|fnmul)\t([sd])\d+")
A64_NEGZERO = re.compile(r"^\tmovi\tv(\d+)\.[24]s, 0x80, lsl 24$")
A64_NEGZERO_X = re.compile(r"^\tmov\tx(\d+), -9223372036854775808$")        # -0.0 as a double: the bit pattern in an x register ...
A64_NEGZERO_D = re.compile(r"^\tfmov\td(\d+), x(\d+)$")                       # ... moved to the d register that is the addend
A64_NEGZERO_DUP = re.compile(r"^\tdup\tv(\d+)\.2d, x(\d+)$")                   # both lanes of a vector (SLP of two double products)
A64_VMOV = re.compile(r"^\t(?:mov\tv(\d+)\.(?:8b|16b), v(\d+)\.(?:8b|16b)|dup\tv(\d+)\.2d, v(\d+)\.d\[0\])$")             # a register copy of the -0.0 vector (an fmla accumulator)
A64_XDEST = re.compile(r"^\t(?!st|prfm|cmp|ccmp|tst|b|cb|tb|ret)\w+\t[xw](\d+)\b")
A64_DEST = re.compile(r"^\t(?!st|prfm|cmp|ccmp|fcmp|fccmp|tst|b|cb|tb|ret)\w+\t[sdvq](\d+)\b")
A64_CALL = re.compile(r"^\tb(?:l)?\t([A-Za-z_][\w.$]*)$")
TYPE_FN = re.compile(r"^\t\.type\t([^,]+), %function")
CLONE = re.compile(r"(\.(?:part|constprop|isra|cold|lto_priv))*(\.\d+)?$")
NUM = ("fs", "fd", "fma0", "mul", "add", "sqrt", "fdiv", "size")


def blank_host():
    d = dict.fromkeys(NUM, 0)
    d["calls"] = collections.Counter()
    return d


A64_LABEL = re.compile(r"^([\w.$]+):")
A64_BRANCH = re.compile(r"^\t(b(?:\.?(?:eq|ne|cs|hs|cc|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le|al))?|cbn?z|tbn?z)\t(?:.*, )?([\w.$]+)$")
A64_LDP = re.compile(r"^\t(?:ldp|ldnp)\t[sdq]\d+, [sdq](\d+),")


TRACE = None          # a list: scan_block appends (asm line, "fs"/"fd"/"fma0"/None) of the counted pass (`-g` output: `.loc` lines too)


def scan_block(lines, negz, cur):
    """one basic block of a function: `negz` (the vector registers that hold -0.0 on entry, a set) is updated and returned; the
    operations are counted into `cur` when it is not None"""
    negx = set()
    for ln in lines:
        if ln.startswith("\t.loc "):
            if TRACE is not None and cur is not None:
                TRACE.append((ln, None))
            continue
        if cur is not None:
            cur["size"] += 1
        m = A64_NEGZERO.match(ln)
        if m:
            negz.add(m.group(1))
            continue
        m = A64_NEGZERO_X.match(ln)
        if m:
            negx.add(m.group(1))
            continue
        m = A64_NEGZERO_D.match(ln) or A64_NEGZERO_DUP.match(ln)
        if m and m.group(2) in negx:
            negz.add(m.group(1))
            continue
        m = A64_VMOV.match(ln)
        if m and (m.group(2) or m.group(4)) in negz:
            negz.add(m.group(1) or m.group(3))
            continue
        xd = A64_XDEST.match(ln)
        if xd:
            negx.discard(xd.group(1))
        if ln.startswith("\tbl\t") or ln.startswith("\tblr\t"):      # AAPCS64: only v8-v15 (low halves) survive a call
            negx.clear()
            negz.intersection_update(str(i) for i in range(8, 16))
        m = A64_FUSED.match(ln)
        if m:
            if cur is not None:
                k = "fma0" if m.group(3)[1:] in negz else "fd" if m.group(2) == "d" else "fs"
                cur[k] += 1
                if TRACE is not None:
                    TRACE.append((ln, k))
        else:
            m = A64_VEC.match(ln)
            if m:
                if cur is not None:
                    lanes = int(m.group(2)) if m.group(2) else 1
                    acc = A64_DEST.match(ln).group(1)           # fmla accumulates into its destination: -0.0 there is a plain product
                    k = "fma0" if acc in negz else "fd" if (m.group(3) or m.group(4)) == "d" else "fs"
                    cur[k] += lanes
                    if TRACE is not None:
                        TRACE.append((ln, k))
            else:
                m = A64_PLAIN.match(ln)
                if m:
                    if cur is not None:
                        k = m.group(1)
                        if k in ("fmul", "fnmul"):
                            cur["mul"] += 1
                        elif k in ("fadd", "fsub"):
                            cur["add"] += 1
                        elif k == "fdiv":
                            cur["fdiv"] += 1
                        else:
                            cur["sqrt"] += 1
                else:
                    m = A64_CALL.match(ln)
                    if m and not m.group(1).startswith(".L") and cur is not None:
                        cur["calls"][CLONE.sub("", m.group(1))] += 1
        d = A64_DEST.match(ln)
        if d and d.group(1) in negz and not ln.startswith("\tmovi"):
            negz.discard(d.group(1))
        m = A64_LDP.match(ln)
        if m:
            negz.discard(m.group(1))
    return negz


def scan_function(lines):
    """counters of one function's asm lines. Which vector registers hold -0.0 is a forward must-analysis over the basic blocks
    (a register counts only when every path to the use set it by a -0.0 constant): GCC keeps one constant in a register across a
    function and reuses the same register for other values on other paths."""
    blocks = [[]]
    label_of = {}
    indirect = any(ln.startswith("\tbr\t") for ln in lines)
    targets = {m.group(2) for m in map(A64_BRANCH.match, lines) if m}      # a label no branch names (`-g`: .LVL, .LFB) starts no block
    for ln in lines:
        m = A64_LABEL.match(ln)
        if m:
            if blocks[-1] and (indirect or m.group(1) in targets):
                blocks.append([])
            label_of[m.group(1)] = len(blocks) - 1
            continue
        if not ln.startswith("\t") or ln.startswith("\t.") and not ln.startswith("\t.loc "):
            continue
        blocks[-1].append(ln)
        if A64_BRANCH.match(ln) or ln == "\tret" or ln.startswith("\tbr\t"):
            blocks.append([])
    succ = []
    for i, bl in enumerate(blocks):
        out = []
        last = next((x for x in reversed(bl) if not x.startswith("\t.loc ")), "")
        m = A64_BRANCH.match(last)
        if m:
            t = label_of.get(m.group(2))
            if t is not None:
                out.append(t)
            if m.group(1) != "b" and i + 1 < len(blocks):
                out.append(i + 1)
        elif last.startswith("\tbr\t"):
            out.extend(label_of.values())
        elif last != "\tret" and i + 1 < len(blocks):
            out.append(i + 1)
        succ.append(out)
    enter = [None] * len(blocks)               # None: not reached yet (all registers)
    enter[0] = set()
    work = [0]
    while work:
        i = work.pop()
        leave = scan_block(blocks[i], set(enter[i]), None)
        for t in succ[i]:
            new = set(leave) if enter[t] is None else enter[t] & leave
            if enter[t] is None or new != enter[t]:
                enter[t] = new
                work.append(t)
    cur = blank_host()
    for i, bl in enumerate(blocks):
        scan_block(bl, set(enter[i] or ()), cur)
    return cur


def parse_host(text):
    """{function: {fs, fd, fma0, mul, add, sqrt, fdiv, size, calls}}: fs/fd are the fused operations with a real addend (single and
    double lanes: a vector fmla counts its lanes), `fma0` the fma whose addend is the -0.0 register, single or double
    (fzgx_fmuls, FZGX_DMUL, FZGX_DDIV2: a plain product with nothing to contract), calls the `bl`/tail-`b` targets; clones
    (.part, .constprop, .isra, .cold) are added to the function"""
    out = {}
    name = None
    body = None
    for ln in text.split("\n"):
        m = TYPE_FN.match(ln)
        if m:
            name = CLONE.sub("", m.group(1))
            body = []
            continue
        if name is None:
            continue
        if ln.startswith("\t.size\t"):
            cur = scan_function(body)
            o = out.setdefault(name, blank_host())
            for k in NUM:
                o[k] += cur[k]
            o["calls"].update(cur["calls"])
            name = None
            continue
        body.append(ln)
    return out


HOST_FP = re.compile(r"^\t(fmadd|fmsub|fnmadd|fnmsub|fmul|fadd|fsub|fdiv|fsqrt|frsqrte|fmla|fmls|fnmul)\t", re.M)


# ---------------------------------------------------------------------------------------------------------------------
# source: the functions of a preprocessed unit

TOKEN = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|[{};]|^#\s*(\d+)\s+"([^"]*)"[^\n]*$', re.M)
NAME_PAREN = re.compile(r"\b([A-Za-z_]\w*)\s*\(")
CALL = re.compile(r"\b([A-Za-z_]\w*)\s*\(")
NOT_FN = {"__attribute__", "__declspec", "sizeof", "__asm__", "asm", "if", "while", "for", "switch", "return", "__typeof__",
          "typeof", "_Alignof", "__alignof__", "_Static_assert", "__extension__"}
FUSED_LEAF = {"__fmadds": "fmadds", "__builtin_fmaf": "fmadds", "__builtin_fma": "fmadd", "fzgx_fmadds": "fmadds", "fzgx_fmsubs": "fmsubs", "fzgx_fnmadds": "fnmadds", "fzgx_fnmsubs": "fnmsubs",
              "fzgx_fmadds_wide": "fmadds", "fzgx_fmsubs_wide": "fmsubs",
              "fzgx_fmadds_widep": "fmadds", "fzgx_fmsubs_widep": "fmsubs"}
PLAIN_LEAF = {"fzgx_fmuls": "fmuls", "fzgx_fadds": "fadds", "fzgx_fsubs": "fsubs"}   # fmuls compiles to an fma with a -0 addend
KERNEL = re.compile(r"^fzgx_ppc_\w+$|^fzgx_frsqrte$|^fzgx_fres\w*$|^fzgx_f\w+$")
SQRT_CALL = re.compile(r"^(sqrt|sqrtf|__builtin_sqrt\w*|fsqrt\w*|__fsqrt\w*|__sqrt\w*)$")
RSQRT_DIV = re.compile(r"\b1(?:\.0*)?[fF]?\s*/\s*\(?\s*(?:__builtin_)?sqrtf?\s*\(")
FRSQRTE_CALL = re.compile(r"^__frsqrtes?$|^__builtin_ppc_rsqrte$")
FRSQRTE_OK = re.compile(r"^fzgx_frsqrte$|^fzgx_ppc_rsqrt$")


def split_functions(pp):
    """-> [{name, file, line, end, body}] of every function definition of the preprocessed text `pp`, file = path of the name
    token (the unit's own source, a header of include/, an absolute path for the toolchain/port headers)"""
    marks = []                         # (position, file, line number of the first line after the marker)
    for m in re.finditer(r'^#\s*(\d+)\s+"([^"]*)"[^\n]*$', pp, re.M):
        marks.append((m.end() + 1, m.group(2), int(m.group(1))))
    mpos = [x[0] for x in marks]

    def where(pos):
        i = bisect.bisect_right(mpos, pos) - 1
        if i < 0:
            return "", 0
        p0, f, ln = marks[i]
        return f, ln + pp.count("\n", p0, pos)

    out = []
    depth = 0
    last = 0
    start = None
    header = ""
    for m in TOKEN.finditer(pp):
        t = m.group(0)
        if m.group(1) is not None:
            if depth == 0:
                last = m.end()
            continue
        c = t[0]
        if c in "\"'":
            continue
        if c == "{":
            if depth == 0:
                start = m.start()
                # a `#pragma name(...)` line before the definition (inline_max_size(2000)) is not part of its declaration
                header = re.sub(r"^[ \t]*#[^\n]*$", "", pp[last:m.start()], flags=re.M)
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                h = re.sub(r"\s+", " ", header).strip()
                if h.endswith(")") and "=" not in h.split("(")[0]:
                    nm = None
                    for mm in NAME_PAREN.finditer(h):
                        if mm.group(1) not in NOT_FN:
                            nm = mm
                            break
                    if nm:
                        f, ln = where(start)
                        f0, ln0 = where(m.start())
                        out.append(dict(name=nm.group(1), file=f, line=ln, end=ln0, body=pp[start:m.end()], sig=h))
                last = m.end()
        elif c == ";":
            if depth == 0:
                last = m.end()
    return out


def own_file(f, src):
    """the repository path of a linemarker file name, or None for a toolchain / port header"""
    if not f or f.startswith("<"):
        return None
    if f.startswith("/"):
        try:
            return str(Path(f).resolve().relative_to(ROOT))
        except ValueError:
            return None
    f = os.path.normpath(f)
    return f


FMA_CALL = re.compile(r"\b__builtin_fma\s*\(")


def fma_plain_products(body):
    """number of `__builtin_fma(a, c, -0.0)` in a function body: the double-precision products FZGX_DMUL / FZGX_DDIV2 expand to
    (an fma whose addend is -0.0, the product itself, nothing to contract), which the census counts as plain operations"""
    n = 0
    for m in FMA_CALL.finditer(body):
        depth = 1
        args = [""]
        for c in body[m.end():]:
            if c in "([{":
                depth += 1
            elif c in ")]}":
                depth -= 1
                if depth == 0:
                    break
            if c == "," and depth == 1:
                args.append("")
            else:
                args[-1] += c
        if len(args) == 3 and re.fullmatch(r"-\s*0(?:\.0*)?[fF]?", args[2].strip()):
            n += 1
    return n


def analyse_unit(pp, src):
    """{name: info} for the functions of the unit; info = file, line, end, calls (Counter), sqrt, rsqrte, rsqrt_div"""
    funcs = {}
    for fn in split_functions(pp):
        f = own_file(fn["file"], src)
        if f is None:
            continue
        body = fn["body"]
        calls = collections.Counter(c for c in CALL.findall(body) if c not in NOT_FN)
        funcs[fn["name"]] = dict(file=f, line=fn["line"], end=fn["end"], calls=calls, fma0=fma_plain_products(body),
                                 sqrt=sorted(c for c in calls if SQRT_CALL.match(c)),
                                 rsqrte=sorted(c for c in calls if FRSQRTE_CALL.match(c)),
                                 rsqrte_ok=any(FRSQRTE_OK.match(c) for c in calls),
                                 rsqrt_div=bool(RSQRT_DIV.search(body)), static="static" in fn["sig"].split("(")[0].split())
    return funcs


# ---------------------------------------------------------------------------------------------------------------------
# compile + cache

def sh(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, errors="replace", **kw)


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


def job_key(job):
    srcp = Path(job["cwd"]) / job["src"]
    return hashlib.sha1("\0".join([TOOL_VERSION, job["gcc_id"], job["src"], " ".join(job["flags"])]).encode()
                        + b"\0" + srcp.read_bytes()).hexdigest()


def cache_file(key):
    return CACHE / key[:2] / (key + ".json.z")


def compile_one(job):
    """-> (result, from cache); result = {ok, asm: {mode: text}, pp: text or None, err}"""
    cwd = job["cwd"]
    key = job_key(job)
    cf = cache_file(key)
    if not job.get("no_cache"):
        try:
            e = json.loads(zlib.decompress(cf.read_bytes()).decode())
            if all(file_hash(os.path.join(cwd, p)) == h for p, h in e["deps"]):
                return e["res"], True
        except (OSError, ValueError, KeyError, zlib.error):
            pass
    tmp = tempfile.mkdtemp(prefix="fpfuse_")
    try:
        res = {"ok": False, "asm": {}, "pp": None, "err": ""}
        d = os.path.join(tmp, "o.d")
        deps = []
        for mode in ("fast", "off", "on"):
            out = os.path.join(tmp, mode + ".s")
            cmd = [GCC, *job["flags"], "-ffp-contract=" + mode, "-S", job["src"], "-o", out]
            if mode == "fast":
                cmd += ["-MMD", "-MF", d]
            r = sh(cmd, cwd=cwd)
            if r.returncode != 0:
                res["err"] = (r.stderr.strip().splitlines() or ["?"])[0][:300]
                return res, False
            text = Path(out).read_text(errors="replace")
            res["asm"][mode] = text
            if mode == "fast":
                if not HOST_FP.search(text) and not job.get("force_pp"):
                    res["asm"] = {"fast": text}
                    break
        r = sh([GCC, *job["flags"], "-E", job["src"], "-o", "-"], cwd=cwd)
        if r.returncode == 0:
            res["pp"] = r.stdout
        t = Path(d).read_text().replace("\\\n", " ")
        dep = [x for x in t.split(":", 1)[1].split() if not x.startswith(tmp)]
        deps = [[x, file_hash(os.path.join(cwd, x))] for x in dep]
        res["ok"] = True
        cf.parent.mkdir(parents=True, exist_ok=True)
        t2 = cf.with_suffix(".%d.tmp" % os.getpid())
        t2.write_bytes(zlib.compress(json.dumps({"deps": deps, "res": res}).encode(), 6))
        os.replace(t2, cf)
        return res, False
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def run_jobs(jobs, nproc):
    out = {}
    hits = 0
    with concurrent.futures.ThreadPoolExecutor(max_workers=nproc) as ex:
        futs = {ex.submit(compile_one, j): j for j in jobs}
        for n, f in enumerate(concurrent.futures.as_completed(futs), 1):
            res, hit = f.result()
            hits += hit
            out[futs[f]["src"]] = res
            if n % 100 == 0:
                print(f"fpfuse: {n}/{len(jobs)}", file=sys.stderr)
    return out, hits


# ---------------------------------------------------------------------------------------------------------------------
# rows

def load_triage(path):
    p = Path(path)
    if not p.exists():
        return []
    out = json.loads(p.read_text())
    for r in out:
        if not r.get("why"):
            raise SystemExit("fpfuse_triage: every entry needs a `why`: %r" % (r,))
    return out


def pragma_regions(text):
    """[(first line, last line, kind)] of the `#pragma fp_contract off` regions of a source text (reset/on ends one)"""
    regs = []
    cur = None
    n = 0
    for n, ln in enumerate(text.split("\n"), 1):
        m = re.match(r"\s*#\s*pragma\s+fp_contract\s+(\w+)", ln)
        if not m:
            continue
        if m.group(1) == "off":
            if cur is None:
                cur = n
        elif cur is not None:
            regs.append((cur, n))
            cur = None
    if cur is not None:
        regs.append((cur, n + 1))
    return regs


HOST_PENDANT = re.compile(r"#\s*pragma\s+GCC\s+optimize|STDC\s+FP_CONTRACT|fp-contract|__attribute__\s*\(\(\s*optimize")


def module_of(rel):
    if rel.startswith("dol/"):
        return "main"
    m = re.match(r"rel/([^/]+)/", rel)
    return m.group(1) if m else "main"


def add(a, b, k=1):
    return (a[0] + k * b[0], a[1] + k * b[1])


def analyse_file(src, res, retail, tu_off, table):
    """rows (dicts) and counters of one source `src/...c`; `table` collects one line per compared function"""
    rel = src[4:] if src.startswith("src/") else src
    mod = module_of(rel)
    rows = []
    st = collections.Counter()
    host = {m: parse_host(t) for m, t in res["asm"].items()}
    three = len(host) == 3
    for m in MODES:
        host.setdefault(m, host["fast"])           # no floating-point arithmetic in the file: the other modes were not compiled
    pp = res["pp"] or ""
    funcs = analyse_unit(pp, src) if pp else {}
    raw = (ROOT / src).read_text(errors="replace")
    regions = pragma_regions(raw)
    pendant = bool(HOST_PENDANT.search(raw))
    mine = [n for n, f in funcs.items() if f["file"] == src]

    # the retail groups: a `.fn` and the `.sym` entry labels inside it share one body
    groups = collections.OrderedDict()
    for n in sorted(mine, key=lambda n: funcs[n]["line"]):
        r = retail.get((mod, n))
        if r is None:
            continue
        parent = r["sym"] or n
        groups.setdefault(parent, []).append(n)

    def census(name, inl_rsqrt, seen=()):
        """(fused helper ops, plain helper ops, helper-or-kernel referenced) of a function and the functions it inlines"""
        f = funcs.get(name)
        if f is None or name in seen:
            return 0, 0, False
        fu = pl = 0
        used = False
        if f["fma0"]:                  # FZGX_DMUL / FZGX_DDIV2: a double product written as an fma with a -0.0 addend
            pl += f["fma0"]
            fu -= f["fma0"]
            used = True
        for c, n in f["calls"].items():
            if c in FUSED_LEAF:
                fu += n
                used = True
            elif c in PLAIN_LEAF:
                pl += n
                used = True
            elif c == "fzgx_ppc_rsqrt":          # retail calls approx_rsqrt unless the estimate and the Newton steps are inline
                used = True
                if inl_rsqrt:
                    fu += 2 * n
                    pl += 4 * n
            elif c in funcs and c != name and (mod, c) not in retail:
                a, b2, u = census(c, inl_rsqrt, seen + (name,))
                fu += a * n
                pl += b2 * n
                used = used or u
            elif KERNEL.match(c):
                used = True
        return fu, pl, used

    def eff(name, mode, seen=()):
        """host (single, double, plain-product) counts of a function plus the callees retail inlines (a function of the unit without
        a retail symbol that GCC kept as a body of its own): the host side of the retail inlining"""
        b = host[mode].get(name)
        o = [b["fs"], b["fd"], b["fma0"]] if b else [0, 0, 0]
        f = funcs.get(name)
        if f and name not in seen:
            for c, n in f["calls"].items():
                if c in funcs and c != name and (mod, c) not in retail and host[mode].get(c):
                    e = eff(c, mode, seen + (name,))
                    o = [x + n * y for x, y in zip(o, e)]
        return o

    def gcc_inlined(name):
        """[(callee, copies)]: callees retail keeps as functions that GCC copied into `name` (source call sites minus `bl` to it)"""
        f = funcs[name]
        out = []
        for c, n in f["calls"].items():
            if c in funcs and c != name and (mod, c) in retail and retail_fused(retail[(mod, c)]):
                k = n - host["fast"].get(name, {"calls": {}})["calls"].get(c, 0)
                if k > 0:
                    out.append((c, k))
        return out

    def asm_origin(name):
        return bool(re.search(r"\basm\b[^;{}()]*\b%s\s*\(" % re.escape(name), raw))

    state = {}                       # function -> "ok" | "bad" (the F-pragma rows)
    for parent, members in groups.items():
        r = retail[(mod, parent)]
        fp = funcs[members[0]]
        if not retail_has_fp(r):
            st["no fp"] += 1
            continue
        if not any(host["fast"].get(n) for n in members):
            st["inlined by GCC"] += 1
            continue
        R = retail_tuple(r)
        inl = []
        for n in members:
            for c, k in gcc_inlined(n):
                inl.append((c, k))
                R = add(R, retail_tuple(retail[(mod, c)]), k)
        E = {m: [sum(v) for v in zip(*(eff(n, m) for n in members))] for m in MODES}
        for c, k in inl:                       # the retail-inlined callees of a copy GCC made stay bodies of their own
            for m in MODES:
                b = [0, 0, 0]
                for cc, nn in funcs[c]["calls"].items():
                    if cc in funcs and (mod, cc) not in retail and host[m].get(cc):
                        b = [x + nn * y for x, y in zip(b, eff(cc, m))]
                E[m] = [x + k * y for x, y in zip(E[m], b)]
        M = {m: (E[m][0], E[m][1]) for m in MODES}
        Rt = sum(R)
        fu = pl = 0
        used = False
        for n in members:
            a, b2, u = census(n, bool(r["frsqrte"]))
            fu += a
            pl += b2
            used = used or u
        for c, k in inl:                       # a callee retail keeps and GCC inlined brings its helpers with it
            a, b2, u = census(c, bool(r["frsqrte"]))
            fu += k * a
            pl += k * b2
            used = used or u
        info = dict(retail=Rt, off=sum(M["off"]), fast=sum(M["fast"]), on=sum(M["on"]), helper_fused=fu, helper_plain=pl,
                    retail_mul=r["mul"], retail_add=r["add"], gcc_inlined=["%s x%d" % x for x in inl], members=members)
        asm = any(asm_origin(n) for n in members)
        why = [w for w, on in (("asm", asm), ("ps", r["ps"] > 0), ("sym", len(members) > 1), ("inl", bool(inl))) if on]
        info["explained_by"] = why
        explained = bool(why)               # retail structure the C cannot be compared with by count
        note = (" (retail adds %s inlined by GCC)" % ", ".join(info["gcc_inlined"])) if inl else ""
        note += " [retail is hand-written asm: its entry labels share code]" if asm else ""
        note += " [retail has %d paired-single operations (two lanes each)]" % r["ps"] if r["ps"] else ""
        note += " [%d entry labels share one retail body]" % len(members) if len(members) > 1 else ""
        nums = "retail %d fused, host off %d fast %d on %d%s" % (Rt, info["off"], info["fast"], info["on"], note)
        cls = None
        if used:
            if len(set(M.values())) > 1:
                cls = ("F-helper", "MED", "partial", "%s: the helpers are used but the modes differ: arithmetic outside them still "
                       "contracts" % nums)
            elif fu != Rt and sum(M["fast"]) != Rt:
                cls = ("F-helper", "LOW" if explained else "MED", "census", "%s: %d fused and %d plain helper operations in the source"
                       % (nums, fu, pl))
            elif sum(M["fast"]) != Rt:
                # the helpers are retail's operations (explicit fused calls: their values do not depend on the mode) and the three
                # modes agree among themselves, so nothing contracts: the host count differs because GCC merges (CSE), duplicates
                # (loop peeling, tail duplication) or vectorises operations, which changes how many instructions it emits and not
                # what they compute
                cls = ("F-helper", "INFO", "census", "%d fused operations through the helpers, the three modes agree with each other "
                       "(host emits %d: GCC merged, duplicated or vectorised operations, no contraction)%s" % (Rt, sum(M["fast"]), note))
            else:
                cls = ("F-helper", "INFO", "census", "%d fused operations through the helpers, the three modes agree with retail%s"
                       % (Rt, note))
            state[parent] = "ok" if cls[1] == "INFO" else "bad"
            st["helper " + cls[1]] += 1
        elif M["off"] == R and M["fast"] == R and M["on"] == R:
            st["exact"] += 1
            state[parent] = "ok"
        elif M["fast"] == R:
            cls = ("F-fuse", "LOW", "default", "%s: only the port's default mode matches retail" % nums)
            state[parent] = "ok"
            st["exact (port default only)"] += 1
        else:
            good = [m for m in MODES if M[m] == R]
            state[parent] = "bad"
            if good:
                cls = ("F-fuse", "LOW" if explained else "MED", "fused", "%s: only -ffp-contract=%s gives retail's count" % (nums, "/".join(good)))
            else:
                cls = ("F-fuse", "MED" if explained else "HIGH", "fused", "%s: no mode gives retail's count" % nums)
        table.append((src, parent, Rt, info["off"], info["fast"], info["on"], cls[0] + ":" + cls[1] if cls else "exact",
                      "used" if used else "plain", "asm" if asm else "C"))
        if cls:
            rows.append(dict(cls=cls[0], rank=cls[1], file=src, fn=parent, detail=cls[2], line=fp["line"], msg=cls[3], **info))
    # source-level classes: sqrt, __frsqrte (functions of the unit and of the headers it includes)
    for name, f in sorted(funcs.items()):
        if not (f["file"] == src or f["file"].startswith("include/")):
            continue
        r = retail.get((mod, name))
        local_rsqrte = [c for c in f["sqrt"] if c in funcs and (funcs[c]["rsqrte"] or funcs[c]["rsqrte_ok"])]   # the decomp's own sqrt kernel
        real_sq = [c for c in f["sqrt"] if c not in local_rsqrte and not (c in funcs and not funcs[c]["sqrt"] and c not in ("sqrt", "sqrtf"))]
        if (real_sq or f["rsqrt_div"]) and not (f["rsqrte"] and f["rsqrte_ok"]):
            hw = r and (r["frsqrte"] or r["fsqrt"])
            rows.append(dict(cls="F-sqrt", rank="MED" if hw else "LOW", file=f["file"], fn=name, detail="sqrt" if real_sq else "rsqrt",
                             line=f["line"], msg="calls %s; retail %s" % (
                                 ", ".join(real_sq) or "1.0 / sqrt",
                                 "uses frsqrte/fsqrt (the estimate and the Newton steps are not the correctly rounded root)" if hw
                                 else "has no frsqrte/fsqrt" if r else "has no function of this name")))
        if f["rsqrte"] and not f["rsqrte_ok"]:
            rows.append(dict(cls="F-frsqrte", rank="HIGH", file=f["file"], fn=name, detail=f["rsqrte"][0], line=f["line"],
                             msg="calls %s without fzgx_frsqrte: the port's __frsqrte is 1/sqrt (mwcc_intrinsics.h), not the 5-bit "
                                 "estimate the Newton steps start from" % ", ".join(f["rsqrte"])))
    # F-pragma
    pr = []
    for a, b2 in regions:
        pr.append((a, b2, [n for n in sorted(mine, key=lambda n: funcs[n]["line"]) if a <= funcs[n]["line"] <= b2]))
    if tu_off:
        pr.append((0, 10 ** 9, [n for n in sorted(mine, key=lambda n: funcs[n]["line"]) if n in tu_off]))
    members_of = {m: p for p, ms in groups.items() for m in ms}
    for a, b2, inside in pr:
        if not inside or pendant:
            continue
        bad = [n for n in inside if state.get(members_of.get(n, n)) == "bad"]
        what = "-fp_contract off (units.json)" if a == 0 else "#pragma fp_contract off (lines %d-%d)" % (a, b2)
        rows.append(dict(cls="F-pragma", rank="MED" if bad else "LOW", file=src, fn="TU" if a == 0 else inside[0],
                         detail="tu flag" if a == 0 else "region",
                         line=a, msg="MWCC %s has no host counterpart; %d of %d functions are not exact in the port's mode%s"
                                     % (what, len(bad), len(inside), ": " + ", ".join(bad[:6]) if bad else ""),
                         functions=inside, bad=bad))
    return rows, st


def finish(rows, triage):
    for r in rows:
        r["key"] = "%s|%s|%s|%s" % (r["cls"], r["file"], r["fn"], r["detail"])
        r["gap"] = 0
        if r["cls"] in ("F-fuse", "F-helper") and "retail" in r:
            r["gap_best"] = min(abs(r[m] - r["retail"]) for m in MODES)
            r["gap_fast"] = abs(r["fast"] - r["retail"])
            r["gap"] = r["gap_fast"]
        for t in triage:
            fns = t.get("fn", r["fn"])
            fns = fns if isinstance(fns, list) else [fns]
            if r["rank"] in ("HIGH", "MED") and fnmatch.fnmatch(r["file"], t["file"]) and any(fnmatch.fnmatch(r["fn"], x) for x in fns) \
                    and t.get("cls", r["cls"]) == r["cls"]:
                r["rank"] = "triaged"
                r["msg"] += " | triaged: " + t["why"]
                break
    seen = collections.Counter()
    for r in rows:
        seen[r["key"]] += 1
        if seen[r["key"]] > 1:
            r["key"] += " #%d" % seen[r["key"]]
    rows.sort(key=lambda r: (RANKORDER[r["rank"]], r["cls"], -r["gap"], r["file"], r["fn"]))
    return rows


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawTextHelpFormatter)
    ap.add_argument("files", nargs="*")
    ap.add_argument("--only")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--stats", action="store_true")
    ap.add_argument("--top", type=int, default=15)
    ap.add_argument("--regional", action="store_true")
    ap.add_argument("--rev")
    ap.add_argument("--jobs", type=int, default=min(8, os.cpu_count() or 4))
    ap.add_argument("--json")
    ap.add_argument("--md")
    ap.add_argument("--triage", default=str(HERE / "fpfuse_triage.json"))
    ap.add_argument("--no-triage", action="store_true")
    ap.add_argument("--no-cache", action="store_true")
    ap.add_argument("--table", help="write one TSV line per compared function (file, function, retail, off, fast, on, verdict)")
    a = ap.parse_args()

    lc = load_linkcheck()
    port = lc.port_dir(None)
    if port is None or not (LIVE / "build" / VERSION / "asm").is_dir():
        what = "the port checkout is not reachable (.fzgx/portable/port or $FZGX_PORT)" if port is None else \
            "no retail disassembly (build/GFZE01/asm: run configure.py and ninja)"
        print("SKIP fpfuse_audit: " + what)
        if a.json:
            Path(a.json).write_text(json.dumps({"counts": {}, "stats": {}, "failed": [], "findings": [], "skipped": what}) + "\n")
        return 0
    probe = lc.load_probe_build(port)
    scratch = Path(tempfile.mkdtemp(prefix="fpfuse_tree_"))
    try:
        tree = lc.export_tree(a.rev, scratch, "rev") if a.rev else ROOT
        globals()["ROOT"] = tree
        retail = retail_table(LIVE)
        flags = lc.compare_flags(port, VERSION, tree)    # no folding: an identical twin read 0 fused operations for `b twin`
        if a.rev:
            (tree / "build" / VERSION).mkdir(parents=True, exist_ok=True)
            link = tree / "build" / VERSION / "include"
            if not link.exists():
                link.symlink_to(LIVE / "build" / VERSION / "include")
        gcc_id = sh([GCC, "--version"]).stdout.splitlines()[0]
        replaced = set(getattr(probe, "PORT_REPLACED", {})) if probe else set()
        files = [f for f, _m in lc.selection(tree, VERSION, replaced)]
        units = json.loads((tree / "config/GFZE01/units.json").read_text())
        syms = collections.defaultdict(set)
        tu_off = collections.defaultdict(set)         # TU -> symbols of the units that carry `-fp_contract off`
        for u in units:
            if u.get("asm"):
                continue
            t = u["tu"] if u.get("tu") else u["source"]
            syms[t].update(u.get("symbols", []))
            ec = u.get("extra_cflags") or []
            if "-fp_contract off" in ec or any(x == "-fp_contract" and i + 1 < len(ec) and ec[i + 1] == "off" for i, x in enumerate(ec)):
                tu_off[t].update(u.get("symbols", []))
        wanted = [f[4:] if f.startswith("src/") else f for f in a.files if f.endswith(".c")]
        if a.files:                  # per-file mode (portaudits): headers, fragment units and files without float code select nothing
            files = [f for f in files if f in wanted]
        elif a.only:
            files = [f for f in files if a.only in f]
        sel = []
        for f in files:
            m = module_of(f)
            if any((m, s) in retail and retail_has_fp(retail[(m, s)]) for s in syms.get(f, ())):
                sel.append(f)
        jobs = [dict(cwd=str(tree), src="src/" + f, flags=flags, gcc_id=gcc_id, no_cache=a.no_cache) for f in sel]
        results, hits = run_jobs(jobs, a.jobs)
        triage = [] if a.no_triage else load_triage(a.triage)
        rows = []
        table = []
        st = collections.Counter()
        failed = []
        for f in sel:
            res = results["src/" + f]
            if not res["ok"]:
                failed.append((f, res["err"]))
                continue
            r, s = analyse_file("src/" + f, res, retail, tu_off.get(f), table)
            rows += r
            st.update(s)
        rows = finish(rows, triage)
        if a.only and not wanted:
            rows = [r for r in rows if a.only in r["file"] or a.only in r["fn"]]
        if a.table:
            Path(a.table).write_text("file\tfunction\tretail\toff\tfast\ton\tverdict\thelpers\tretail source\n" + "".join(
                "\t".join(map(str, t)) + "\n" for t in sorted(table)))
        counts = collections.Counter(r["rank"] for r in rows)
        bycls = collections.Counter((r["cls"], r["rank"]) for r in rows)
        shown = RANKS if a.all else ("HIGH", "MED")
        for r in rows:
            if r["rank"] in shown:
                print("%-8s %-9s %s:%d %s [%s]: %s" % (r["rank"], r["cls"], r["file"], r["line"], r["fn"], r["detail"], r["msg"]))
        print(", ".join("%s %d" % (k, counts.get(k, 0)) for k in RANKS))
        print("; ".join("%s: %s" % (c, " ".join("%s %d" % (k, bycls.get((c, k), 0)) for k in RANKS)) for c in CLASSES))
        print("%d files compiled (%d from cache), %d compile failures; %s" % (
            len(sel), hits, len(failed), ", ".join("%s %d" % kv for kv in sorted(st.items()))))
        for f, e in failed:
            print("FAIL %s: %s" % (f, e))
        worst = [r for r in rows if r["cls"] in ("F-fuse", "F-helper") and "retail" in r and r["rank"] in ("HIGH", "MED", "triaged")]
        worst.sort(key=lambda r: -r["gap"])
        if a.stats or a.all:
            plain = [t for t in table if t[7] == "plain"]
            print("functions without helpers: %d compared, exact with retail in -ffp-contract=off %d, fast (the port's default) %d, on %d; "
                  "retail fused %d, host off %d fast %d on %d" % (
                      len(plain), *(sum(1 for t in plain if t[i] == t[2]) for i in (3, 4, 5)), *(sum(t[i] for t in plain) for i in (2, 3, 4, 5))))
            print("worst %d (fused-operation gap):" % a.top)
            for r in worst[:a.top]:
                print("  %-5s %s %s [retail %d off %d fast %d on %d] %s" % (r["rank"], r["file"], r["fn"], r["retail"], r["off"], r["fast"],
                                                                         r["on"], r["detail"]))
        if a.json:
            Path(a.json).write_text(json.dumps({"counts": dict(counts), "stats": dict(st), "failed": [f for f, _e in failed],
                                                "findings": rows}, indent=1) + "\n")
        if a.md:
            md = ["# fpfuse_audit (tools/portable/fpfuse_audit.py)", ""]
            md += ["- %s: %d" % (k, counts.get(k, 0)) for k in RANKS]
            for rk in ("HIGH", "MED", "triaged"):
                md += ["", "## " + rk, "", "| file:line | function | class | retail/off/fast/on | what |", "|---|---|---|---|---|"]
                md += ["| %s:%d | %s | %s | %s | %s |" % (
                    r["file"], r["line"], r["fn"], r["cls"],
                    "%d/%d/%d/%d" % (r["retail"], r["off"], r["fast"], r["on"]) if "retail" in r else "", r["msg"].replace("|", "\\|"))
                       for r in rows if r["rank"] == rk]
            Path(a.md).write_text("\n".join(md) + "\n")
        return 0
    finally:
        shutil.rmtree(scratch, ignore_errors=True)


if __name__ == "__main__":
    sys.exit(main())
