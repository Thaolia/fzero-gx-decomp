#!/usr/bin/env python3
"""A host build of a PAL or JP source must follow that version's code.

Code guarded by a macro that exists under MWCC only is invisible to GCC: `#define IV_JP 1` under
`defined(__MWERKS__) && VERSION == VERSION_JPN` made a Japanese host run the USA statements of rel/interview (fb601268).
The layout half of such a guard is right (a host links the USA tables); the statements under it are not.

For every function the matching build compiles from C for the version (units.json and regional_fragments.json), the text
is preprocessed four times: as MWCC for the version, M(V), and for USA, M(E); as the port's GCC for both, H(V) and H(E).
MWCC reads what it compiles (the cut unit of a regional fragment), GCC reads what the port compiles (the whole file).
Per function (the static or inline helpers of src/ and include/ it calls included) three multisets are taken: the functions called, the
string literals and the numeric constants that are compared, stored, returned, passed, a case label or floating (0
excluded; indexes, array sizes and address offsets are layout and differ on purpose; constant subexpressions are folded
first, so an offset remap macro is one number). The host follows the version when it changes between USA and the
version exactly as MWCC does, H(V) - H(E) == M(V) - M(E): a host fix common to both versions cancels out.

  A-calls / A-str / A-const   the two differences are not the same. The message says what MWCC changes and the host does
                              not (`version adds` / `version drops`), and what the host changes alone (`host adds` /
                              `host drops`). Rank high: the host text is the same for both versions while MWCC's differs
                              (the host runs the USA statements); med otherwise; A-const is one rank lower.
  A-only                      a function with no USA C: H(V) and M(V) are compared directly (med).
  A-usa                       MWCC's file of the version is not one the port compiles: the USA object is what links.
  A-pp                        a preprocessor run failed (nothing of that file was compared).

Not compared: file-scope data initialisers, types and member names, the order of the calls, a change of operator, and
files whose MWCC text is the same for both versions (a host-only difference between versions is another audit's subject).
A function MWCC does not build for the version (a USA arm the port keeps) is armshadow.py's subject.

  python3 tools/portable/armcalls.py [FILE.c ...] [--version GFZP01|GFZJ01] [--rev REV | --tree DIR] [--all] [--jobs N]
                                     [--json OUT] [--port DIR] [--selftest]
Both versions without --version (GFZP01 first). Exit status 1 when an untriaged high or med row is shown (0 with --json).
armcalls_triage.json: [{file, fn, class, version?, msg?, why}] (`msg` a substring of the message) marks a row triaged.
"""
import argparse
import collections
import concurrent.futures
import functools
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

sys.dont_write_bytecode = True
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import portflags  # noqa: E402

if __name__ == "__main__" and ("-h" in sys.argv[1:] or "--help" in sys.argv[1:]):
    print(__doc__)
    sys.exit(0)

ROOT = Path.cwd().resolve()
DEVKITPRO = Path(os.environ.get("DEVKITPRO", "/opt/devkitpro"))
GCC = str(DEVKITPRO / "devkitA64/bin/aarch64-none-elf-gcc")
VERSIONS = ["GFZP01", "GFZJ01"]
USA = "GFZE01"
SIGNALS = (("calls", "A-calls"), ("str", "A-str"), ("const", "A-const"))

# one token per match, no nested repetition: linear on the 150k-line preprocessed files
TOKEN = re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[A-Za-z_]\w*|\.?\d(?:[eEpP][+-]|[\w.])*|->|\+\+|--|<<=|>>=|<<|>>|'
                   r'<=|>=|==|!=|&&|\|\||[^\sA-Za-z0-9_]')
MARKER = re.compile(r'# (\d+) "([^"]*)"')
IDENT = re.compile(r"[A-Za-z_]\w*\Z")
NOT_CALLS = {"if", "for", "while", "switch", "return", "sizeof", "do", "else", "case", "void", "char", "short", "int", "long",
             "float", "double", "unsigned", "signed", "const", "volatile", "struct", "union", "enum", "asm", "__asm__",
             "__attribute__", "__declspec", "__typeof__", "typeof", "offsetof", "LAYOUT_OFFSETOF", "defined", "_Static_assert", "__alignof__"}
BEFORE_CALL = {"return", "else", "do", "case", "sizeof"}


def host_helper(name):
    return name.startswith(("fzgx_", "__builtin_", "__atomic_", "__sync_"))


# --- preprocessing and extraction ------------------------------------------------------------------------------------

def aliases(toks):
    """{alias: symbol} of the declarations with an asm label (`extern s32 f__tag(s32) __asm__("f");`)."""
    out = {}
    for i, t in enumerate(toks):
        if t not in ("__asm__", "asm") or i + 3 >= len(toks) or toks[i + 1] != "(" or toks[i + 2][0] != '"' or toks[i + 3] != ")":
            continue
        j, depth = i - 1, 0
        while j >= 0 and toks[j] == ")":        # over the parameter list, to the declared name
            depth, j = 1, j - 1
            while j >= 0 and depth:
                depth += 1 if toks[j] == ")" else -1 if toks[j] == "(" else 0
                j -= 1
        if j >= 0 and IDENT.match(toks[j]):
            out[toks[j]] = toks[i + 2][1:-1]
    return out


def command(tree, version, mwcc, port):
    inc = ["-I", str(tree / "include"), "-I", str(ROOT / "build" / version / "include")]
    if mwcc:
        # not the port's list: the MWCC view must not see the host's macros (-undef)
        return ([GCC, "-E", "-undef", *portflags.pick("-nostdinc", "-ffreestanding", "-std=gnu11"), "-w", "-D__MWERKS__=0x4199"]
                + portflags.version_defines(version) + inc)
    return [GCC, "-E", *portflags.gcc_flags("aarch64", version, port=port), *inc]


@functools.lru_cache(maxsize=1 << 18)
def line_tokens(line):
    """The tokens of one line: the header lines repeat from file to file."""
    return tuple(TOKEN.findall(line))


def source_tokens(text, main, tree):
    """The tokens of the lines that come from `main` or from the tree's src/ and include/ (an .inc, an inline helper of a
    header). The port's headers and the toolchain's are left out: their intrinsics are calls, not helpers of the file."""
    keep = True
    for line in text.splitlines():
        if line.startswith("#"):
            m = MARKER.match(line)
            if m:
                name = m.group(2)
                keep = name == main or name.startswith(("src/", "include/", f"{tree}/src/", f"{tree}/include/"))
            continue
        if keep:
            yield from line_tokens(line)


class Functions(dict):
    """{name: body tokens}; `local` holds the names defined static or inline."""

    def __init__(self):
        super().__init__()
        self.local = set()


def functions(tokens):
    """The definitions at file scope (a later definition of a name replaces an earlier one)."""
    out, toks = Functions(), list(tokens)
    i, n = 0, len(toks)
    name, parens, closed, prev, local = None, 0, False, "", False
    while i < n:
        t = toks[i]
        if t == "{" and parens == 0:
            depth, j = 1, i + 1
            while j < n and depth:
                depth += 1 if toks[j] == "{" else -1 if toks[j] == "}" else 0
                j += 1
            if name and closed:
                out[name] = toks[i:j]
                if local:
                    out.local.add(name)
            name, closed, prev, i, local = None, False, "}", j, False
            continue
        if t == "(":
            if parens == 0 and not closed and IDENT.match(prev) and prev not in NOT_CALLS:
                name = prev
            parens += 1
        elif t == ")":
            parens -= 1
            if parens == 0 and name:
                closed = True
        elif parens == 0:
            if t == "=" or (t in (";", ",") and prev == ")"):     # an initialiser or a prototype; a K&R list goes on
                name, closed = None, False
            if t in ("static", "inline", "__inline__", "__inline"):
                local = True
            elif t == ";" and not closed:       # the end of a declaration
                local = False
        prev = t
        i += 1
    return out


def number(tok):
    s = tok.lower()
    try:
        if s.startswith("0x") and "p" not in s:
            return str(int(s.rstrip("ul"), 16))
        if any(c in s for c in ".ep"):
            return repr(float(s.rstrip("fl")))
        s = s.rstrip("ul")
        return str(int(s, 8 if len(s) > 1 and s[0] == "0" else 10))
    except ValueError:
        return tok


# C's binary operators, weakest first: what a constant subexpression is built of
LEVELS = (("||",), ("&&",), ("|",), ("^",), ("&",), ("==", "!="), ("<", ">", "<=", ">="), ("<<", ">>"), ("+", "-"), ("*", "/", "%"))
OPERATORS = {op for level in LEVELS for op in level} | {"?", ":", "~", "!", "(", ")"}


def evaluate(toks):
    """The value of an integer constant expression, or None."""
    pos = 0

    def peek():
        return toks[pos] if pos < len(toks) else ""

    def take():
        nonlocal pos
        pos += 1
        return toks[pos - 1]

    def unary():
        t = take()
        if t == "-":
            return -unary()
        if t == "+":
            return unary()
        if t == "~":
            return ~unary()
        if t == "!":
            return int(not unary())
        if t == "(":
            v = ternary()
            take()
            return v
        return int(number(t))

    def binary(level):
        if level == len(LEVELS):
            return unary()
        v = binary(level + 1)
        while peek() in LEVELS[level]:
            op = take()
            w = binary(level + 1)
            if op in ("/", "%") and w == 0:
                raise ValueError
            v = {"||": lambda: int(bool(v or w)), "&&": lambda: int(bool(v and w)), "|": lambda: v | w, "^": lambda: v ^ w,
                 "&": lambda: v & w, "==": lambda: int(v == w), "!=": lambda: int(v != w), "<": lambda: int(v < w),
                 ">": lambda: int(v > w), "<=": lambda: int(v <= w), ">=": lambda: int(v >= w), "<<": lambda: v << (w & 63),
                 ">>": lambda: v >> (w & 63), "+": lambda: v + w, "-": lambda: v - w, "*": lambda: v * w,
                 "/": lambda: int(v / w), "%": lambda: v - w * int(v / w)}[op]()
        return v

    def ternary():
        c = binary(0)
        if peek() != "?":
            return c
        take()
        a = ternary()
        take()
        b = ternary()
        return a if c else b

    try:
        v = ternary()
        return v if pos == len(toks) else None
    except (ValueError, IndexError):
        return None


def fold(body):
    """`body` with every parenthesised integer constant expression replaced by its value (an offset remap macro such as
    IV_JPD is a chain of constant conditionals). A call's argument list keeps its parentheses."""
    out, opens = [], []
    for t in body:
        if t == "(":
            opens.append(len(out))
        out.append(t)
        if t != ")" or not opens:
            continue
        i = opens.pop()
        inner = out[i + 1:-1]
        before = out[i - 1] if i else ""
        if not inner or (IDENT.match(before) and before not in BEFORE_CALL) or before == ")":
            continue
        if all(x in OPERATORS or (x[0].isdigit() and number(x).isdigit()) for x in inner):
            v = evaluate(inner)
            if v is not None:
                out[i:] = [str(v)] if v >= 0 else ["-", str(-v)]
    return out


MEANT_AFTER = {"==", "!=", "<", ">", "<=", ">=", "=", "return", "case", "?", ":"}


def constants(body):
    """The constants of `body` that say something of the code: compared, stored, returned, a case label, an argument, or
    floating. An index, an array size or the offset of an address is layout, which differs between versions on purpose."""
    out, calls = [], []        # calls: for each open parenthesis, whether it opens an argument list
    for i, t in enumerate(body):
        if t == "(":
            before = body[i - 1] if i else ""
            calls.append(before == ")" or bool(IDENT.match(before) and before not in NOT_CALLS and before not in BEFORE_CALL))
        elif t == ")":
            if calls:
                calls.pop()
        elif t[0].isdigit() or (t[0] == "." and len(t) > 1):
            v = number(t)
            if v in ("0", "0.0"):
                continue
            j = i - 1
            if j > 0 and body[j] in ("-", "~") and body[j - 1] in MEANT_AFTER | {"(", ","}:      # a sign, not a subtraction
                j -= 1
            before = body[j] if j >= 0 else ""
            after = body[i + 1] if i + 1 < len(body) else ""
            floating = not v.isdigit()
            argument = bool(calls) and calls[-1] and before in ("(", ",", ")") and after in (",", ")")
            if floating or argument or before in MEANT_AFTER or after in ("==", "!=", "<", ">", "<=", ">="):
                out.append(v)
    return out


def signals_of(body):
    calls, strs = [], []
    body = fold(body)
    const = constants(body)
    n = len(body)
    for i, t in enumerate(body):
        c = t[0]
        if c == '"':
            if not (i >= 2 and body[i - 2] in ("__asm__", "asm")):      # an asm label is a symbol's name, not data
                strs.append(t)
        elif (c.isalpha() or c == "_") and i + 1 < n and t not in NOT_CALLS:
            prev = body[i - 1] if i else ""
            direct = body[i + 1] == "(" and not (i + 2 < n and body[i + 2] == "*")
            declared = IDENT.match(prev) and prev not in BEFORE_CALL          # `void f(int);` in a block
            through_cast = prev == ")" and i + 2 < n and body[i + 1] == ")" and body[i + 2] == "("
            if ((direct and not declared) or through_cast) and not host_helper(t):
                calls.append(t)
    return {"calls": collections.Counter(calls), "const": collections.Counter(const), "str": collections.Counter(strs)}


class Text:
    """The function bodies of one preprocessed file, and the signals of one of its functions with its helpers."""

    def __init__(self, funcs, symbols):
        self.funcs, self.symbols = funcs, symbols
        self._memo = {}

    def signals(self, name):
        if name not in self.funcs:
            return None
        if name not in self._memo:
            seen, work = {name}, [name]
            total = {k: collections.Counter() for k, _c in SIGNALS}
            while work:
                body = self.funcs[work.pop()]
                own = signals_of(body)
                for k in total:
                    total[k] += own[k]
                for t in body:
                    if t in self.funcs.local and t not in seen and t not in self.symbols:
                        seen.add(t)
                        work.append(t)
            # a helper's call is not a change of code: the same code may sit in the function or in a static helper of it
            for h in seen - {name}:
                total["calls"].pop(h, None)
            self._memo[name] = total
        return self._memo[name]


def preprocess(job):
    """job (tree, rel path to read, version, mwcc, port) -> (tokens' functions or None, error)."""
    tree, path, version, mwcc, port = job
    r = subprocess.run(command(tree, version, mwcc, port) + [path], cwd=tree, capture_output=True, text=True,
                       errors="replace")
    if r.returncode:
        errs = [ln for ln in r.stderr.splitlines() if "error" in ln] or r.stderr.splitlines()
        return None, (errs or ["gcc -E failed"])[0][:160]
    toks = list(source_tokens(r.stdout, path, tree))
    named = aliases(toks)
    return functions([named.get(t, t) for t in toks] if named else toks), ""


# --- which file holds what -------------------------------------------------------------------------------------------

def load_config(tree):
    units = json.loads((tree / "config/GFZE01/units.json").read_text())
    path = tree / "config/GFZE01/regional_fragments.json"
    frags = json.loads(path.read_text()) if path.exists() else []
    return units, frags


def built(tree, units, frags, version):
    """{function symbol: (source relative to src/, the file MWCC compiles or None for that same file)} for a version."""
    out = {}
    for u in units:
        if u.get("asm") or u.get("data") or u.get("status") != "matching":
            continue
        if version not in u.get("matching_for", [USA] + VERSIONS):
            continue
        rel = u.get("tu") or u["source"]
        for s in u.get("symbols", []):
            out[s] = (rel, None)
    for u in frags:
        if version not in u.get("matching_for", []) or u.get("data"):
            continue
        rel = u.get("tu") or u.get("compile_source") or u["source"]
        cut = Path(rel).stem + "__" + Path(u["source"]).name if u.get("tu") and not u.get("compile_source") else None
        for s in u.get("symbols", []):
            out[s] = (rel, cut)
    return {s: v for s, v in out.items() if v[0].endswith(".c") and (tree / "src" / v[0]).exists()}


def cut_units(tree, version, tus, scratch):
    """{unit file name: path relative to tree} of the fragment units regunits.py cuts from the regional TUs."""
    out = {}
    script = tree / "tools/portable/regunits.py"
    for tu in sorted(tus):
        r = subprocess.run([sys.executable, "-B", str(script if script.exists() else HERE / "regunits.py"), str(scratch),
                            version, f"src/{tu}"], cwd=tree, capture_output=True, text=True, errors="replace")
        if r.returncode:
            raise SystemExit(f"armcalls: regunits.py failed on {tu}: {r.stderr[-300:]}")
        out.update((os.path.basename(p), p) for p in r.stdout.split())
    return out


def port_files(port, tree, version):
    """The sources the port compiles for the version (probe_build.unit_sources), or None without a port checkout."""
    if port is None:
        return None
    sys.path.insert(0, str(HERE))
    import linkcheck
    probe = linkcheck.load_probe_build(port)
    return {e["source"] for e in probe.unit_sources(tree, version)}


# --- comparison ------------------------------------------------------------------------------------------------------

def delta(new, old):
    return {k: new.get(k, 0) - old.get(k, 0) for k in set(new) | set(old) if new.get(k, 0) != old.get(k, 0)}


def names(items, limit=6):
    s = sorted(items)
    return ", ".join(x if len(x) <= 40 else x[:37] + "..." for x in s[:limit]) + (" ..." if len(s) > limit else "")


def message(version, kind, dm, dh):
    """What MWCC changes and the host does not, and what the host changes alone (names only: no counts, no lines)."""
    rest = {k: dm.get(k, 0) - dh.get(k, 0) for k in set(dm) | set(dh) if dm.get(k, 0) != dh.get(k, 0)}
    groups = [("version adds", [k for k, v in rest.items() if v > 0 and dm.get(k, 0) > 0]),
              ("version drops", [k for k, v in rest.items() if v < 0 and dm.get(k, 0) < 0]),
              ("host drops", [k for k, v in rest.items() if v > 0 and not dm.get(k, 0) > 0]),
              ("host adds", [k for k, v in rest.items() if v < 0 and not dm.get(k, 0) < 0])]
    return f"{version} {kind}: " + "; ".join(f"{t} {names(x)}" for t, x in groups if x)


def compare(version, fn, file, m_v, m_e, h_v, h_e, unported=False):
    """Rows of one function from its four signal sets (m_e/h_e None: no USA C)."""
    rows = []
    for kind, cls in SIGNALS:
        if m_e is None or h_e is None:
            d = delta(m_v[kind], h_v[kind])
            if d:
                rows.append(dict(cls="A-only", rank="med" if kind != "const" else "low", file=file, fn=fn, version=version,
                                 msg=f"{version} {kind}, no USA C: MWCC only {names(k for k, v in d.items() if v > 0) or '-'}; "
                                     f"host only {names(k for k, v in d.items() if v < 0) or '-'}"))
            continue
        dm, dh = delta(m_v[kind], m_e[kind]), delta(h_v[kind], h_e[kind])
        if dm == dh:
            continue
        rank = "high" if not dh else "med"
        if kind == "const":
            rank = {"high": "med", "med": "low"}[rank]
        rows.append(dict(cls="A-usa" if unported else cls, rank=rank, file=file, fn=fn, version=version,
                         msg=message(version, kind, dm, dh)))
    return rows


def analyse(tree, version, port, nproc, scratch, only=None):
    """(rows, number of functions compared, number of files read)."""
    units, frags = load_config(tree)
    mine, usa = built(tree, units, frags, version), built(tree, units, frags, USA)
    if only:
        mine = {s: v for s, v in mine.items() if v[0] in only}
    cuts = cut_units(tree, version, {v[0] for v in mine.values() if v[1]}, scratch / version)
    ported = port_files(port, tree, version)

    def mwcc_path(v):
        return cuts.get(v[1], f"src/{v[0]}") if v[1] else f"src/{v[0]}"

    cache = {}

    def run(jobs):
        todo = sorted({j for j in jobs if j not in cache}, key=str)
        with concurrent.futures.ThreadPoolExecutor(max_workers=nproc) as ex:
            cache.update(zip(todo, ex.map(lambda j: preprocess((tree, j[0], j[1], j[2], port)), todo)))

    # MWCC's side first: a function whose MWCC text is the same for both versions needs no host run
    jobs = []
    for s, v in mine.items():
        jobs.append((mwcc_path(v), version, True))
        if s in usa:
            jobs.append((f"src/{usa[s][0]}", USA, True))
    run(jobs)

    symbols = set(mine) | set(usa)
    texts = {}

    def text(key, fn):
        t = texts.get(key)
        if t is None:
            funcs, _err = cache[key]
            t = texts[key] = Text(funcs or Functions(), symbols)
        return t.signals(fn)

    rows, pending, failed = [], [], {}
    for s, v in sorted(mine.items()):
        mk = (mwcc_path(v), version, True)
        ek = (f"src/{usa[s][0]}", USA, True) if s in usa else None
        for k in (mk, ek):
            if k and cache[k][0] is None:
                failed[k] = (v[0], cache[k][1])
        m_v = text(mk, s)
        if m_v is None:
            continue        # an asm function, a data symbol, or a failed run
        m_e = text(ek, s) if ek else None
        if m_e is not None and m_v == m_e:
            continue
        pending.append((s, v, ek, m_v, m_e))
    jobs = []
    for s, v, ek, _mv, m_e in pending:
        jobs.append((f"src/{v[0]}", version, False))
        if m_e is not None:
            jobs.append((ek[0], USA, False))
    run(jobs)

    compared = 0
    for s, v, ek, m_v, m_e in pending:
        vk = (f"src/{v[0]}", version, False)
        uk = (ek[0], USA, False) if m_e is not None else None
        unported = ported is not None and v[0] not in ported
        if unported and uk:
            vk = uk         # what links is the USA object
        for k in (vk, uk):
            if k and cache[k][0] is None:
                failed[k] = (v[0], cache[k][1])
        h_v = text(vk, s)
        h_e = text(uk, s) if uk else None
        if h_v is None:
            continue
        compared += 1
        rows += compare(version, s, "src/" + v[0], m_v, m_e, h_v, h_e, unported)
    for (path, ver, mwcc), (rel, err) in sorted(failed.items(), key=str):
        rows.append(dict(cls="A-pp", rank="high", file="src/" + rel, fn="", version=version,
                         msg=f"{version} {'MWCC' if mwcc else 'host'} preprocessing of the {ver} text failed: {err}"))
    return rows, compared, len(cache)


def apply_triage(rows, path):
    triage = json.loads(path.read_text()) if path.exists() else []
    for r in rows:
        for t in triage:
            if (t["file"] == r["file"] and t.get("fn", r["fn"]) == r["fn"] and t.get("class", r["cls"]) == r["cls"]
                    and t.get("version", r["version"]) == r["version"] and t.get("msg", "") in r["msg"]):
                r["rank"], r["why"] = "triaged", t["why"]
                break


def write_json(path, rows):
    """Every row, the triaged ones included: auditall keeps their keys as info."""
    path.write_text(json.dumps(rows, indent=1) + "\n")


# --- selftest --------------------------------------------------------------------------------------------------------

SELFTEST_VERSION_H = """#define VERSION_USA 0
#define VERSION_PAL 1
#define VERSION_JPN 2
#define VERSION BUILD_VERSION
"""

# a port header, outside the tree's src/ and include/ but under another src/: its intrinsic is no helper of the caller
SELFTEST_PORT_H = """#ifndef __MWERKS__
static inline int __rl(int x) { return x; }
#endif
"""

# the same helper, in include/ for one version and in the file for the other
SELFTEST_HELPER_H = """static inline void root(int x) {
#ifdef __MWERKS__
    frsqrte(x);
#else
    libm_sqrt(x);
#endif
}
"""

SELFTEST_SOURCE = """#include "version.h"
#include "@PORT@/src/compat/intrinsics.h"
#if defined(__MWERKS__) && VERSION == VERSION_JPN
#define X_JP 1
#endif
void say(const char *s);
void draw(int x);
/* the fb601268 class: statements behind a macro only MWCC defines */
void hidden(void) {
#if X_JP
    say("JP");
    draw(80);
#else
    say("US");
    draw(60);
#endif
}
static inline void helper(void) {
#if X_JP
    draw(7);
#endif
}
void through_helper(void) { helper(); }
/* right: the statements follow VERSION */
void followed(void) {
#if VERSION == VERSION_JPN
    say("JP");
#else
    say("US");
#endif
}
/* right: a host-only fix common to both versions */
void host_fix(void) {
#ifndef __MWERKS__
    fzgx_note(9);
    draw(5);
#endif
#if VERSION == VERSION_JPN
    draw(8);
#else
    draw(9);
#endif
}
/* right: the version calls an intrinsic the host defines in a port header */
void intrinsic(void) {
#if VERSION == VERSION_JPN
    draw(__rl(2));
#else
    draw(2);
#endif
}
/* right: a host alias of a symbol (its asm label) is that symbol */
void aliased(void) {
#if VERSION == VERSION_JPN
#ifndef __MWERKS__
    extern void draw__jp(int) __asm__("draw");
    draw__jp(6);
#else
    draw(6);
#endif
#else
    draw(1);
#endif
}
/* right: where a helper is defined is not a change of code */
#if VERSION == VERSION_JPN
#include "root.h"
#else
static inline void root(int x) {
#ifdef __MWERKS__
    frsqrte(x);
#else
    libm_sqrt(x);
#endif
}
#endif
void rooted(void) { root(1); }
/* right: __typeof__ is no call */
void typed(void) {
#if VERSION == VERSION_JPN && !defined(__MWERKS__)
    __typeof__(int) t = 3;
    draw(t);
#elif VERSION == VERSION_JPN
    int t = 3;
    draw(t);
#else
    draw(1);
#endif
}
/* right: the host's C of a retail function is no helper: the call stays a call */
void retail(void);
#ifndef __MWERKS__
void retail(void) { draw(11); }
#endif
void calls_retail(void) {
#if VERSION == VERSION_JPN
    retail();
#else
    draw(1);
#endif
}
/* right: nothing depends on the version */
void same(void) { draw(3); }
/* wrong the other way round: the host differs between versions, MWCC does not */
void host_only_version(void) {
#if VERSION == VERSION_JPN && !defined(__MWERKS__)
    draw(4);
#endif
#ifdef X_JP
    ;
#endif
    draw(2);
}
"""


def selftest():
    bad = 0

    def check(what, got, want):
        nonlocal bad
        ok = got == want
        bad += not ok
        print(("ok   " if ok else "FAIL ") + what + ("" if ok else f": got {got!r}, want {want!r}"))

    with tempfile.TemporaryDirectory(prefix="armcalls_self_") as tmp:
        t = Path(tmp).resolve()
        for d in ("src/rel/x", "include", "config/GFZE01"):
            (t / d).mkdir(parents=True)
        (t / "include/version.h").write_text(SELFTEST_VERSION_H)
        (t / "include/root.h").write_text(SELFTEST_HELPER_H)
        (t / "port/src/compat").mkdir(parents=True)
        (t / "port/src/compat/intrinsics.h").write_text(SELFTEST_PORT_H)
        (t / "src/rel/x/x.c").write_text(SELFTEST_SOURCE.replace("@PORT@", str(t / "port")))
        fns = ["hidden", "through_helper", "followed", "host_fix", "same", "host_only_version", "intrinsic", "aliased", "rooted", "typed", "calls_retail"]
        (t / "config/GFZE01/units.json").write_text(json.dumps(
            [dict(source="rel/x/x.c", symbols=fns, status="matching", module="x")]))
        rows, compared, _n = analyse(t, "GFZJ01", None, 2, t / "cut")
        got = sorted((r["fn"], r["cls"], r["rank"]) for r in rows)
        check("statements behind an MWCC-only macro give calls, strings and constants rows",
              [g for g in got if g[0] == "hidden"],
              [("hidden", "A-const", "med"), ("hidden", "A-str", "high")])
        check("a call a static helper makes is the caller's",
              [g for g in got if g[0] == "through_helper"],
              [("through_helper", "A-calls", "high"), ("through_helper", "A-const", "med")])
        check("code that follows VERSION, a host fix common to both versions and unchanged code give no row",
              [g for g in got if g[0] in ("followed", "host_fix", "same")], [])
        check("an intrinsic of a header outside the tree's src/ stays a call", [g for g in got if g[0] == "intrinsic"], [])
        check("a symbol under its asm label is the same call", [g for g in got if g[0] == "aliased"], [])
        check("a helper of include/ is expanded like one of the file", [g for g in got if g[0] == "rooted"], [])
        check("__typeof__ is no call", [g for g in got if g[0] == "typed"], [])
        check("only a static or inline function is a helper", [g for g in got if g[0] == "calls_retail"], [])
        check("a host difference MWCC does not have is not this audit's subject",
              [g for g in got if g[0] == "host_only_version"], [])
        msg = next((r["msg"] for r in rows if r["fn"] == "hidden" and r["cls"] == "A-str"), "")
        check("the message names what the version adds and drops", msg, 'GFZJ01 str: version adds "JP"; version drops "US"')
        check("GFZP01 takes the USA statements: no row", analyse(t, "GFZP01", None, 2, t / "cutp")[0], [])
    check("a declaration in a block is no call, a call through a cast is one",
          sorted(signals_of(list(TOKEN.findall("{ void f(int); ((void (*)(int))g)(1); return h(2); s32 (*p)(void); }")))
                 ["calls"]), ["g", "h"])
    remap = "( ( 0x3e5c ) >= 0x44C4 ? ( 0x3e5c ) - 0x2E98 : ( 0x3e5c ) - 0x3718 )"
    const = signals_of(TOKEN.findall("{ p = base + " + remap + "; q = t[4]; u8 gap[0x80]; if (a < 11) b = 0xb; "
                                     "f(80, (s32)385, 3.0f); x = y + 1.5f; switch (a) { case 7: return 9; } }"))["const"]
    check("constants: compared, stored, passed, returned and floating ones count; offsets and sizes do not",
          sorted(const), ["1.5", "11", "3.0", "385", "7", "80", "9"])
    below = signals_of(TOKEN.findall("{ p = base + ( ( 0x2c34 ) >= 0x44C4 ? ( 0x2c34 ) - 0x2E98 : ( 0x2c34 ) - 0x3718 ); "
                                     "if (a == -1) b = c ? -7 : 8; }"))["const"]
    check("constants: a remap below zero folds too, a negative value and a ternary branch count", sorted(below), ["1", "7", "8"])
    with tempfile.TemporaryDirectory(prefix="armcalls_self_") as tmp:
        rows = [dict(file="src/a.c", fn="f", cls="A-str", version="GFZJ01", rank="high", msg="m")]
        (Path(tmp) / "triage.json").write_text(json.dumps([dict(file="src/a.c", fn="f", why="read and cleared")]))
        apply_triage(rows, Path(tmp) / "triage.json")
        write_json(Path(tmp) / "rows.json", rows)
        check("--json keeps a triaged row, ranked triaged (auditall's baseline holds its key as info)",
              [r["rank"] for r in json.loads((Path(tmp) / "rows.json").read_text())], ["triaged"])
    # auditall's own test entry (--baseline COPY --migrate-baseline: no audit runs) says whether a key would survive: a
    # constant of a message is the finding itself, a preprocessor error holds compiler paths
    with tempfile.TemporaryDirectory(prefix="armcalls_self_") as tmp:
        consts = message("GFZJ01", "const", {"4503599627370496": 1}, {})
        failure = "GFZJ01 host preprocessing of the GFZJ01 text failed: src/a.c:3:10: fatal error: b.h: No such file"
        copy = Path(tmp) / "baseline.json"
        copy.write_text(json.dumps({"keys": {f"armcalls|{c}|src/a.c|f|{m}": {"verdict": "harmless", "reason": "selftest"}
                                             for c, m in (("A-const", consts), ("A-only", consts), ("A-pp", failure))}}))
        run = subprocess.run([sys.executable, str(Path(__file__).with_name("auditall.py")), "--baseline", str(copy),
                              "--migrate-baseline"], capture_output=True, text=True)
        check("auditall keys of a row are stable (no UNSTABLE KEY)",
              (run.returncode, re.findall(r"(\d+) still hold an unstable part", run.stdout)), (0, ["0"]))
    check("K&R definitions, initialisers and prototypes",
          sorted(functions(TOKEN.findall("int p(void); int a[] = {f(1)}; void k(x, y) int x; int y; { } "
                                         "static int v = (int)sizeof(int); void m(void) __attribute__((unused)) { }"))),
          ["k", "m"])
    print(f"armcalls --selftest: {'PASS' if not bad else 'FAIL'} ({bad} failure(s))")
    return 1 if bad else 0


# --- command line ----------------------------------------------------------------------------------------------------

def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0], add_help=False)
    ap.add_argument("files", nargs="*")
    ap.add_argument("--only", action="append", default=[])
    ap.add_argument("--version", choices=VERSIONS)
    ap.add_argument("--rev")
    ap.add_argument("--tree")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--jobs", type=int, default=min(8, os.cpu_count() or 4))
    ap.add_argument("--json")
    ap.add_argument("--port")
    ap.add_argument("--selftest", action="store_true")
    a = ap.parse_args()
    if not Path(GCC).exists():
        raise SystemExit(f"armcalls: {GCC} not found (DEVKITPRO)")
    if a.selftest:
        return selftest()
    port = Path(a.port or os.environ.get("FZGX_PORT") or ROOT / ".fzgx/portable/port").resolve()
    if not (port / "src/probe_build.py").exists():
        raise SystemExit("armcalls: the port checkout is missing (.fzgx/portable/port, FZGX_PORT or --port)")
    scratch = Path(tempfile.mkdtemp(prefix="armcalls_"))
    try:
        tree = ROOT
        if a.tree:
            tree = Path(a.tree).resolve()
        elif a.rev:
            tree = scratch / "rev"
            tree.mkdir()
            tar = subprocess.run(["git", "archive", a.rev, "src", "include", "config", "tools", "configure.py"], cwd=ROOT,
                                 capture_output=True, check=True).stdout
            subprocess.run(["tar", "-x", "-C", str(tree)], input=tar, check=True)
        only = {os.path.relpath(os.path.abspath(f), ROOT)[4:] for f in a.files + a.only} or None
        rows = []
        for version in [a.version] if a.version else VERSIONS:
            got, compared, nfiles = analyse(tree, version, port, a.jobs, scratch / "cut", only)
            print(f"armcalls {version}: {compared} function(s) with version code compared, {nfiles} preprocessor run(s), "
                  f"{len(got)} row(s)", file=sys.stderr)
            rows += got
    finally:
        shutil.rmtree(scratch, ignore_errors=True)
    apply_triage(rows, HERE / "armcalls_triage.json")
    order = {"high": 0, "med": 1, "low": 2, "triaged": 3}
    rows.sort(key=lambda r: (order[r["rank"]], r["version"] != "GFZP01", r["file"], r["fn"], r["cls"]))
    shown = [r for r in rows if a.all or r["rank"] in ("high", "med")]
    for r in shown:
        print(f"{r['rank']:7} {r['cls']:8} {r['file']}:{r['fn']}  {r['msg']}" + (f"  -- {r['why']}" if r.get("why") else ""))
    cnt = collections.Counter(r["rank"] for r in rows)
    print("armcalls: " + (", ".join(f"{k} {cnt[k]}" for k in order if cnt[k]) or "no finding"))
    if a.json:
        write_json(Path(a.json), rows)
        return 0
    return 1 if any(r["rank"] in ("high", "med") for r in rows) else 0


if __name__ == "__main__":
    sys.exit(main())
