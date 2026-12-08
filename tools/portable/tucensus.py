#!/usr/bin/env python3
"""Non-regression census of `fzgx tu-check`: every TU made of per-function blocks must compile as one unit.

  python3 tools/portable/tucensus.py [--only SUBSTR] [--jobs N] [--json OUT.json] [--md OUT.md]
                                     [--write-baseline] [--no-cache] [--prevent-only] [--no-prevent]
                                     [--rename OLD:NEW[,NEW2]]

Run from anywhere (it moves to the repository root). Exit 0 when nothing is new compared with
state/portable/tucensus_baseline.json, 1 on a NEW failure (and, with --prevent-only, a NEW precheck row), 2 on a tool
error. In a full run a new precheck row is printed as WARN (MED) and does not change the exit status: the compiler has
the last word there, and a row on a TU that still compiles is a false positive.

What it does
  1. enumerates the TUs of config/GFZE01/units.json (units with a `tu` key: the TUs that are one file of
     fzgx:begin/end blocks, 158 on 2026-12) and compiles each file as ONE unit, with exactly the command
     `tufile.tu_check` builds (flags of the objdiff unit of the first block, its mw_version, GC/1.3.2 for REL),
     plus `-maxerrors 2000` so that the whole error list is read instead of the first ones. The object goes to a
     private file under .fzgx/portable/tucensus/ (tu-check's own path is shared by the three `_prolog.c`).
     Pass/fail is identical to `fzgx tu-check`; a TU whose blocks carry several compiler versions is measured with the
     first block's, as tu-check does, and marked `mixed` in the JSON.
  2. classifies every error of a failing TU by cause (redecl, type, init, other), with the symbol and the two types.
     Rows that carry no symbol (cascades) take the identifier at the caret of the code line, else `-`; they follow
     the first redeclaration error and disappear with it.
  3. compares with the baseline. Key = `file|symbol|cause` (no line numbers). A key that is not in the baseline is NEW.
     Baseline keys that no longer appear are listed as fixed (drop them with --write-baseline).
  4. precheck (rank MED, `pre|file|symbol|redecl-noprologue`): a `noprologue` block (compiled alone, so it is never
     compared with the prologue) that declares at file scope a symbol which the prologue, a header it includes or
     another block declares with a different type. Textual: conditionals are evaluated for MWCC with the TU's own
     `#define`s (the `*_C_PROLOGUE` guards), only brace depth 0 is read (a conflict inside a function body is
     tolerated by MWCC), types are normalised with the MWCC branch of types.h (s32 = signed long, u32 = unsigned long, so
     `s32` against `int` is a conflict, as the compiler says). `--prevent-only` runs it alone (no compiler, ~8 s cold, 0.5 s warm) to
     see a new block before tu-check; there a new row is the only signal and sets the exit status. Tuned on the 11 files
     r480 repaired (25 of 25 conflicting symbols found on their HEAD text, 0 rows on the 158 TUs of the repaired tree:
     an in-sample fit). Blind spots: function-like macros are not expanded; conflicts inside function bodies are ignored
     (MWCC tolerates them); `static` after `extern` of the same type is accepted (measured on mpv_vlc.c).

Cache: .fzgx/portable/tucensus/cache.json, key = sha256(tool version, command line, TU text, text of every file the
TU includes transitively); `#if` is ignored when following includes (a superset is safe). A second run is
a few seconds. Parallelism is bounded (--jobs, default 4) and each compile runs under `nice -n 15`.

--write-baseline writes state/portable/tucensus_baseline.json (sorted keys; a key already there keeps its
`verdict`/`reason`); with --only it replaces only the keys of the selected files.

--rename OLD:NEW[,NEW2] (repeatable): a TU was renamed or cut. The baseline is read with the rows of OLD (status, failures, precheck
rows) re-filed under the file that holds the symbol now (tools/portable/_rekey.py), so the cut is not a fixed and a NEW row;
--write-baseline writes it in that form. Rows that cannot be placed are listed (AMBIG) and stay where they were.
"""
import argparse
import hashlib
import json
import os
import re
import shlex
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))
import _rekey  # noqa: E402  (--rename)
TOOL_VERSION = 4
TOOL_HASH = hashlib.sha256(Path(__file__).read_bytes()).hexdigest()  # any edit of this file drops the cache
STATE = ROOT / ".fzgx/portable/tucensus"
CACHE = STATE / "cache.json"
BASELINE = ROOT / "state/portable/tucensus_baseline.json"
SRC_ROOT = ROOT / "src"
VERSION = "GFZE01"
MAXERRORS = 2000

# --------------------------------------------------------------------------------------------------------------------
# enumeration and compile command (a copy of tufile.tu_check's, see its docstring for why)
# --------------------------------------------------------------------------------------------------------------------


def load_project():
    sys.path.insert(0, str(ROOT / "tools"))
    from fzgx.project import Project  # noqa: E402
    return Project()


def enumerate_tus(p, only):
    """{tu_source: {path, module, mw, flags, mixed, nblocks}} for every TU file with block units."""
    by_tu = {}
    for u in p.load_units():
        t = u.get("tu")
        if t:
            by_tu.setdefault(t, []).append(u)
    objd = p.objdiff_units()
    out = {}
    for tu, units in sorted(by_tu.items()):
        if only and not any(o in tu for o in only):
            continue
        module = tu.split("/")[1] if tu.startswith("rel/") else "main"
        lead = next((u for u in units if u.get("tu_base")), units[0])  # units.json `tu_base`: the unit whose compiler the TU compile takes
        meta = objd.get(p.objdiff_unit_name(module, lead["source"]), {})
        if not meta:
            raise RuntimeError(f"objdiff.json has no unit {p.objdiff_unit_name(module, lead['source'])} (TU {tu}): it was generated for another "
                               f"units.json or another version (build/{p.version}/objdiff.json is the one of {p.version}); the TU would compile without flags")
        flags = meta.get("scratch", {}).get("c_flags", "").replace(" -lang=c", "")
        flags += f" -i include -i build/{p.version}/include"
        mw = lead.get("mw_version") or ("GC/1.2.5n" if module == "main" else "GC/1.3.2")
        configs = {(u.get("mw_version") or "-", tuple(u.get("extra_cflags") or ())) for u in units}
        real = {c for c in configs if c[0] != "-" or c[1]}
        mixed = len({c[0] for c in real if c[0] != "-"} | {c[1] for c in real if c[1]}) > 1
        out[tu] = {"path": str(ROOT / "src" / tu), "module": module, "mw": mw, "flags": flags.strip(),
                   "mixed": bool(mixed), "nblocks": len(units)}
    return out


def command(info, obj):
    cmd = [str(ROOT / "build/tools/wibo"), str(ROOT / "build/compilers" / info["mw"] / "mwcceppc.exe")]
    cmd += shlex.split(info["flags"]) + ["-maxerrors", str(MAXERRORS), "-c", info["path"], "-o", str(obj)]
    return cmd


INC_RE = re.compile(r'^\s*#\s*include\s*([<"])([^">]+)[">]', re.M)


def include_closure(path, search, memo):
    """Every file `path` includes transitively (textual, `#if` ignored): {Path: sha256 hex}. `memo` is shared by the
    TUs of one run: it keeps (hash, resolved includes) per (file, search path), so a header is read once."""
    seen = {}
    stack = [Path(path)]
    sk = tuple(map(str, search))
    while stack:
        f = stack.pop()
        if f in seen:
            continue
        ent = memo.get((f, sk))
        if ent is None:
            try:
                data = f.read_bytes()
            except OSError:
                memo[(f, sk)] = ent = (None, [])
            else:
                incs = []
                for m in INC_RE.finditer(data.decode("latin-1")):
                    name = m.group(2)
                    for d in ([f.parent] if m.group(1) == '"' else []) + search:
                        cand = d / name
                        if cand.is_file():
                            incs.append(cand.resolve())
                            break
                memo[(f, sk)] = ent = (hashlib.sha256(data).hexdigest(), incs)
        if ent[0] is None:
            continue
        seen[f] = ent[0]
        stack.extend(ent[1])
    return seen


def search_dirs(info):
    toks = shlex.split(info["flags"])
    dirs = []
    for i, t in enumerate(toks):
        if t in ("-i", "-I", "-ir") and i + 1 < len(toks):
            dirs.append(ROOT / toks[i + 1])
        elif t.startswith("-I") and len(t) > 2:
            dirs.append(ROOT / t[2:])
    return dirs


def cache_key(info, memo):
    h = hashlib.sha256()
    h.update(f"v{TOOL_VERSION}\0".encode() + TOOL_HASH.encode())
    h.update(" ".join(command(info, "OBJ")).encode())
    closure = include_closure(info["path"], search_dirs(info), memo)
    for f in sorted(closure, key=str):
        h.update(f"{f}\0{closure[f]}\0".encode())
    return h.hexdigest()


# --------------------------------------------------------------------------------------------------------------------
# compile + parse
# --------------------------------------------------------------------------------------------------------------------


def compile_tu(tu, info, key_before, memo):
    obj = STATE / "obj" / (tu.replace("/", "__") + ".o")
    obj.parent.mkdir(parents=True, exist_ok=True)
    t0 = time.time()
    try:
        cp = subprocess.run(["nice", "-n", "15"] + command(info, obj), cwd=ROOT, text=True, errors="replace",
                            capture_output=True, timeout=600)
        rc, text = cp.returncode, cp.stdout + cp.stderr
    except subprocess.TimeoutExpired:
        rc, text = "timeout", ""
    except OSError as e:
        rc, text = "tool", str(e)
    secs = round(time.time() - t0, 2)
    text = "\n".join(l for l in text.splitlines() if "Usage Warning" not in l and "MWCIncludes" not in l)
    errors = parse_errors(text, tu) if rc not in (0,) else []
    if rc not in (0,) and not errors:
        errors = [{"cause": "other", "sym": "-", "file": tu, "msg": f"rc={rc}: no parsable error: {text.strip()[:200]}"}]
    return {"rc": rc, "secs": secs, "errors": errors}


BLOCK_RE = re.compile(r"^#\s+(\d+): (.*)$")


def norm_file(f):
    f = f.replace("\\", "/")
    m = re.search(r"(?:^|/)(src/rel/.*|src/dol/.*|include/.*)$", f)
    return m.group(1) if m else f


def parse_errors(text, tu):
    """MWCC error blocks -> rows {cause, sym, file, line text, msg, was, now}."""
    rows = []
    cur_file = f"src/{tu}"
    for blk in text.split("### mwcceppc.exe Compiler:")[1:]:
        lines = blk.splitlines()
        code, msg_lines = None, []
        in_msg = False
        for ln in lines:
            if not ln.startswith("#"):
                continue
            m = re.match(r"^#\s+File:\s*(.*)$", ln)
            if m:
                cur_file = norm_file(m.group(1).strip())
                continue
            if re.match(r"^# -+\s*$", ln):
                continue
            m = BLOCK_RE.match(ln)
            if m and code is None:
                code = m.group(2)
                continue
            if re.match(r"^#\s+Error:", ln):
                in_msg = True
                continue
            if in_msg:
                msg_lines.append(ln[1:].strip() if ln.startswith("# ") else ln[1:].strip())
        if code is None and not msg_lines:
            continue
        msg = re.sub(r"\s+", " ", " ".join(msg_lines)).strip()
        if not msg:
            continue
        rows.append(classify(msg, code or "", cur_file, blk))
    # the "Errors caused tool to abort." trailer has no block
    return [r for r in rows if r]


def clean_sym(s):
    s = s.strip()
    s = re.sub(r"\(.*$", "", s)
    return s.strip() or "-"


def caret_ident(code, blk):
    """Identifier under (or left of) the caret of the first '#   Error:' line of the block."""
    m = re.search(r"^#(\s+)Error:(\s*)(\^+)", blk, re.M)
    mc = re.search(r"^#\s+\d+: (.*)$", blk, re.M)
    if not m or not mc:
        return None
    prefix = re.match(r"^(#\s+\d+: )", mc.group(0)).group(1)
    col = len(f"#{m.group(1)}Error:{m.group(2)}") - len(prefix)
    if col < 0 or col > len(code):
        return None
    for ident in re.finditer(r"[A-Za-z_]\w*", code):
        if ident.start() <= col <= ident.end():
            return ident.group(0)
    left = [i for i in re.finditer(r"[A-Za-z_]\w*", code) if i.end() <= col]
    return left[-1].group(0) if left else None


def classify(msg, code, cur_file, blk):
    row = {"file": cur_file, "msg": msg[:300], "code": code.strip()[:120]}
    m = re.match(r"^identifier '(.*)' redeclared(?: was declared as: '(.*?)' now declared as: '(.*)')?$", msg)
    if m:
        row.update(cause="redecl", sym=clean_sym(m.group(1)), was=m.group(2) or "", now=m.group(3) or "")
        return row
    m = re.search(r"identifier '(.*?)' redeclared", msg)
    if m:
        w = re.search(r"was declared as: '(.*?)' now declared as: '(.*)'$", msg)
        row.update(cause="redecl", sym=clean_sym(m.group(1)), was=w.group(1) if w else "", now=w.group(2) if w else "")
        return row
    sym = caret_ident(code, blk)
    if re.search(r"illegal constant expression|not a constant|initializer", msg):
        row.update(cause="init", sym=sym or "-")
        return row
    if re.search(r"illegal implicit conversion|not a struct/union/class|incompatible|illegal use of|"
                 r"function call does not match|cannot convert|illegal (?:function )?(?:call|cast)|not an lvalue", msg):
        row.update(cause="type", sym=sym or "-")
        return row
    m = re.search(r"undefined identifier '([^']*)'", msg)
    if m:
        row.update(cause="other", sym=clean_sym(m.group(1)))
        return row
    m = re.search(r"(?:tag|identifier) '([^']*)' redefined", msg)
    if m:
        row.update(cause="other", sym=clean_sym(m.group(1)))
        return row
    row.update(cause="other", sym=sym or "-")
    return row


def key_of(tu, row):
    sym = (row["sym"] or "-").replace("|", "/")
    return f"src/{tu}|{sym}|{row['cause']}"


# --------------------------------------------------------------------------------------------------------------------
# precheck: a noprologue block that redeclares a file-scope symbol with another type
# --------------------------------------------------------------------------------------------------------------------

BEGIN_RE = re.compile(r"^/\* fzgx:begin (?P<name>[A-Za-z_]\w*)(?P<flags>(?: [a-z]+)*) \*/\s*$")
END_RE = re.compile(r"^/\* fzgx:end (?P<name>[A-Za-z_]\w*) \*/\s*$")

# the MWCC branch of include/types.h
ALIAS = {"s8": "signed char", "u8": "unsigned char", "s16": "short", "u16": "unsigned short",
         "s32": "long", "u32": "unsigned long", "sptr": "long", "uptr": "unsigned long", "s64": "long long",
         "u64": "unsigned long long", "f32": "float", "f64": "double", "BOOL": "int", "size_t": "unsigned long",
         "vu8": "volatile unsigned char", "vu16": "volatile unsigned short", "vu32": "volatile unsigned long",
         "vs8": "volatile signed char", "vs16": "volatile short", "vs32": "volatile long",
         }
BASE_WORDS = {"int", "char", "short", "long", "float", "double", "void", "unsigned", "signed"}
QUALS = {"const", "volatile"}
IGNORED_WORDS = {"asm", "__asm", "__restrict", "restrict", "register", "auto"}
TYPEDEFS = {}        # typedef name -> underlying text (module state: filled per TU by precheck_tu)
EMPTY_MACROS = set()  # object-like macros defined with an empty body (storage/section markers)
SKIP_MACRO_NAMES = {"FZGX_OWNER", "FZGX_RUN", "CHECK_SIZE", "CHECK_OFFSET", "CHECK_OFFSET_FIXED"}


def strip_comments(t):
    def repl(m):
        s = m.group(0)
        return "\n" * s.count("\n") if s.startswith("/") else s
    return re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', repl, t, flags=re.S)


def eval_cond(expr, macros):
    """True/False for a preprocessor condition under MWCC; unknown identifiers make it True (the first branch)."""
    e = expr.strip()
    e = re.sub(r"defined\s*\(\s*(\w+)\s*\)", lambda m: "1" if m.group(1) in macros else "0", e)
    e = re.sub(r"defined\s+(\w+)", lambda m: "1" if m.group(1) in macros else "0", e)
    unknown = [False]

    def ident(m):
        n = m.group(0)
        if n in macros:
            v = macros[n]
            return v if re.fullmatch(r"-?\d+", v or "") else "1"
        unknown[0] = True
        return "1"
    e = re.sub(r"[A-Za-z_]\w*", ident, e)
    e = e.replace("&&", " and ").replace("||", " or ")
    e = re.sub(r"!(?!=)", " not ", e)
    if not re.fullmatch(r"[\d\s()<>=!+\-*/%andortx]*", e):
        return True
    try:
        return bool(eval(e, {"__builtins__": {}}, {}))
    except Exception:
        return True


def substitution(macros):
    """A line rewriter for the object-like macros (a `#define lbl fzgx_h_lbl` around an include, `MPVVLC_OBJECT` =
    static/extern, a parameter-list macro); numbers stay."""
    table = {k: v.strip() for k, v in macros.items()
             if not k.startswith("__") and k != v.strip() and not re.fullmatch(r"\s*-?(0x[0-9A-Fa-f]+|\d+)[uUlL]*\s*", v or "")
             and not re.search(r"\b" + re.escape(k) + r"\b", v or "")}
    if not table:
        return lambda ln: ln

    def sub(ln):
        for _ in range(3):
            new = re.sub(r"[A-Za-z_]\w*", lambda m: table.get(m.group(0), m.group(0)), ln)
            if new == ln:
                break
            ln = new
        return ln
    return sub


def preprocess(text, macros, on_include=None):
    """(active text, active includes). `macros` is updated by the `#define`s of the active lines."""
    text = strip_comments(text)
    lines = re.sub(r"\\\n", " ", text).split("\n")
    out, incs = [], []
    stack = []  # (taking, any_taken, parent_active)
    active = True
    subst = None
    for ln in lines:
        m = re.match(r"^\s*#\s*(\w+)\s*(.*)$", ln)
        if not m:
            if active and ln.strip():
                if subst is None:
                    subst = substitution(macros)
                ln = subst(ln)
            out.append(ln if active else "")
            continue
        if m.group(1) in ("define", "undef"):
            subst = None
        d, rest = m.group(1), m.group(2).strip()
        if d in ("if", "ifdef", "ifndef"):
            if d == "if":
                c = eval_cond(rest, macros)
            elif d == "ifdef":
                c = rest.split()[0] in macros if rest else False
            else:
                c = rest.split()[0] not in macros if rest else True
            stack.append((c, c, active))
            active = active and c
        elif d == "elif" and stack:
            taking, taken, parent = stack.pop()
            c = (not taken) and eval_cond(rest, macros)
            stack.append((c, taken or c, parent))
            active = parent and c
        elif d == "else" and stack:
            taking, taken, parent = stack.pop()
            stack.append((not taken, True, parent))
            active = parent and not taken
        elif d == "endif" and stack:
            _, _, parent = stack.pop()
            active = parent
        elif active and d == "define":
            mm = re.match(r"(\w+)(\([^)]*\))?\s*(.*)$", rest)
            if mm:
                macros[mm.group(1)] = mm.group(3) if not mm.group(2) else "1"
                if not mm.group(2) and not mm.group(3).strip():
                    EMPTY_MACROS.add(mm.group(1))
        elif active and d == "undef":
            macros.pop(rest.split()[0], None) if rest else None
        elif active and d == "include":
            mi = re.match(r'([<"])([^">]+)[">]', rest)
            if mi:
                incs.append((mi.group(1), mi.group(2)))
                if on_include:  # at the include point: the macros (renames around an include) are those of that line
                    on_include(mi.group(1), mi.group(2))
        out.append("")
    return "\n".join(out), incs


def canon_type(t):
    """Normalise a type text: aliases to MWCC builtins, qualifiers sorted after the base, spaces collapsed."""
    t = re.sub(r"\s+", " ", t.strip())
    t = re.sub(r"\s*\*\s*", " * ", t)
    toks = t.split()
    out = []
    i = 0
    depth = 0
    while i < len(toks):
        w = toks[i]
        tagged = bool(out) and out[-1] in ("struct", "union", "enum")
        if w in EMPTY_MACROS or w in IGNORED_WORDS:
            pass
        elif w in TYPEDEFS and not tagged and depth < 6:
            toks[i:i + 1] = TYPEDEFS[w].split()
            depth += 1
            continue
        elif w in ALIAS and not tagged:
            out.extend(ALIAS[w].split())
        elif w in ("extern", "register", "auto"):
            pass
        else:
            out.append(w)
        i += 1
    # `long int` / `short int` / `unsigned long int` spellings
    s = " ".join(out)
    s = re.sub(r"\b(long|short|char) int\b", r"\1", s)
    s = re.sub(r"\bint (long|short)\b", r"\1", s)
    s = re.sub(r"\bunsigned int (long|short)\b", r"unsigned \1", s)
    s = s.replace("unsigned long long int", "unsigned long long")
    # `const T` == `T const` when there is no pointer: put qualifiers first, sorted
    parts = s.split(" * ")
    norm = []
    for part in parts:
        w = part.split()
        q = sorted(x for x in w if x in QUALS)
        rest = [x for x in w if x not in QUALS]
        norm.append(" ".join(q + rest))
    s = " * ".join(norm)
    s = re.sub(r"\bunsigned\b(?! (?:char|short|long|int)\b)", "unsigned int", s)
    s = re.sub(r"\bsigned (short|long|int)\b", r"\1", s)
    s = re.sub(r"(?<!unsigned )(?<!\w)signed\b(?! (?:char|short|long|int)\b)", "int", s)
    return s.replace(" * ", "*").replace(" *", "*").strip()


def split_top(s, sep=","):
    out, depth, cur = [], 0, []
    for ch in s:
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        if ch == sep and depth == 0:
            out.append("".join(cur))
            cur = []
        else:
            cur.append(ch)
    out.append("".join(cur))
    return out


def norm_param(p):
    r = norm_param0(p)
    if "*" not in r and "(" not in r:  # a top-level qualifier of a by-value parameter is not part of the type
        r = " ".join(w for w in r.split() if w not in QUALS)
    return r


def norm_param0(p):
    p = p.strip()
    if p in ("", "void"):
        return p
    if p == "...":
        return p
    # function pointer parameter: drop its name
    p = re.sub(r"\(\s*\*\s*\w+\s*\)", "(*)", p)
    p = re.sub(r"\[[^\]]*\]\s*$", "*", p)  # array parameter decays
    toks = re.findall(r"\*|[A-Za-z_]\w*|\(|\)|,|\.\.\.|\[|\]|\w+", p)
    words = [t for t in toks if t not in QUALS]
    if len(words) >= 2 and re.fullmatch(r"[A-Za-z_]\w*", words[-1]):
        prev = words[-2]
        if prev not in ("struct", "union", "enum") and not (words[-1] in BASE_WORDS):
            # drop the parameter name (the last identifier), keeping `unsigned` on its own as a type
            idx = max(i for i, t in enumerate(toks) if t == words[-1])
            toks = toks[:idx] + toks[idx + 1:]
            if not any(t not in ("*", *QUALS) for t in toks):  # nothing but `*` and qualifiers left: it was a type
                return canon_type(p)
    return canon_type(" ".join(toks))


def parse_declarators(stmt):
    """[(name, canonical type)] of a file-scope declaration statement (several for `T a, *b;`)."""
    parts = split_top(re.sub(r"\s+", " ", stmt.strip()).split("=")[0]) if "(" not in stmt.split("=")[0] else [stmt]
    if len(parts) > 1:
        first = parse_declarator(parts[0])
        m = re.match(r"^(.*?)[\s*]+\w+\s*(?:\[[^\]]*\]\s*)*$", parts[0].strip().replace("{}", " "))
        out = [first] if first else []
        if m and first:
            spec = m.group(1)
            for q in parts[1:]:
                d = parse_declarator(spec + " " + q.strip())
                if d:
                    out.append(d)
        return out
    d = parse_declarator(stmt)
    return [d] if d else []


def scan_typedefs(stmts):
    for st in stmts:
        s = re.sub(r"\s+", " ", st.strip())
        if not s.startswith("typedef "):
            continue
        m = re.match(r"^typedef (struct|union|enum) (?:(\w+) )?(?:\{\} ?)?(\w+)$", s)
        if m:
            tag, name = m.group(2), m.group(3)
            if tag is None and "{}" not in s:
                continue
            TYPEDEFS[name] = f"{m.group(1)} {tag}" if tag else name
            continue
        m = re.match(r"^typedef ([\w\s]+?)((?:\s*\*)*)\s*(\w+)$", s)
        if m and m.group(3) not in ALIAS and m.group(1).strip():
            TYPEDEFS[m.group(3)] = (m.group(1) + " " + m.group(2)).strip()


def parse_declarator(stmt):
    """(name, canonical type) of a file-scope declaration statement text, or None."""
    s = re.sub(r"\s+", " ", stmt.strip())
    if not s or s.startswith(("typedef", "#")):
        return None
    if re.search(r"\btypedef\b", s.split("(")[0]):
        return None
    static = bool(re.search(r"\bstatic\b", s.split("(")[0].split("=")[0]))
    if static:
        s = re.sub(r"\bstatic\b", "", s)
    d = parse_declarator1(re.sub(r"\s+", " ", s).strip())
    return (d[0], ("static " if static else "") + d[1]) if d else None


def parse_declarator1(s):
    s = re.sub(r"\b__attribute__\s*\(\(.*?\)\)", "", s)
    s = s.replace("{}", " ")
    s = re.sub(r"\b(inline|__inline|__declspec\(\w+\))\b", "", s)
    s = s.split("=")[0].strip() if "=" in s and not re.search(r"\(.*=.*\)", s.split("=")[0]) else s
    s = re.sub(r"\s+", " ", s).strip()
    # function pointer / pointer to array: T (*name)(args)
    m = re.match(r"^(.*?)\(\s*\*+\s*(\w+)\s*\)\s*\((.*)\)$", s)
    if m and m.group(1).strip() and m.group(1).count("(") == m.group(1).count(")"):
        args = ",".join(norm_param(a) for a in split_top(m.group(3)))
        if args == "void":
            args = ""
        return m.group(2), canon_type(m.group(1)) + "(*)(" + args + ")"
    # function: T name(args)
    m = re.match(r"^(.*?[\s*])(\w+)\s*\((.*)\)$", s)
    if m and m.group(1).strip():
        ret = m.group(1)
        if not re.search(r"[A-Za-z_]", ret) or m.group(2) in SKIP_MACRO_NAMES:
            return None
        args = ",".join(norm_param(a) for a in split_top(m.group(3)))
        if args == "void":
            args = ""
        return m.group(2), canon_type(ret) + "(" + args + ")"
    # object: T name[dims]
    m = re.match(r"^(.*?[\s*])(\w+)\s*((?:\[[^\]]*\]\s*)*)$", s)
    if m:
        base = canon_type(m.group(1))
        if not base or base in ("struct", "union", "enum") or base.split()[-1] in ("struct", "union", "enum"):
            return None
        if base.split()[0] in ("return", "goto", "typedef"):
            return None
        dims = re.findall(r"\[([^\]]*)\]", m.group(3))
        return m.group(2), base + "".join("[" + d.strip() + "]" for d in dims)
    return None


def file_scope_decls(text):
    """The statements at brace depth 0 of preprocessed text (a function definition: its head); `{}` stands for a body."""
    res = []
    cur = []
    depth_p = 0
    i, n = 0, len(text)
    while i < n:
        ch = text[i]
        if ch == "(":
            depth_p += 1
        elif ch == ")":
            depth_p -= 1
        if ch == "{" and depth_p == 0:
            j, d = i, 0
            while j < n:
                if text[j] == "{":
                    d += 1
                elif text[j] == "}":
                    d -= 1
                    if d == 0:
                        break
                j += 1
            head = "".join(cur).strip()
            if not head:
                # K&R definition: `T f(a, b) T a; T b; {`: the parameter declarations were read as statements
                for k in range(len(res) - 1, max(-1, len(res) - 41), -1):
                    if re.match(r"^[\w\s*]+?\b\w+\s*\(\s*\w+(\s*,\s*\w+)*\s*\)\s*(\S.*)?$", res[k].strip(), re.S):
                        del res[k:]
                        break
                cur = []
            elif head.endswith(")") and not re.search(r"=\s*$", head):
                res.append(head)
                cur = []
            else:
                cur.append("{}")
            i = j + 1
            continue
        if ch == ";" and depth_p == 0:
            res.append("".join(cur))
            cur = []
            i += 1
            continue
        cur.append(ch)
        i += 1
    return res


def dims_compat(a, b):
    ma, mb = re.match(r"^(.*?)((?:\[[^\]]*\])*)$", a), re.match(r"^(.*?)((?:\[[^\]]*\])*)$", b)
    if ma.group(1) != mb.group(1):
        return False
    da, db = re.findall(r"\[([^\]]*)\]", ma.group(2)), re.findall(r"\[([^\]]*)\]", mb.group(2))
    if len(da) != len(db):
        return False
    for x, y in zip(da, db):
        if x == "" or y == "" or x == y:
            continue
        try:
            if int(x, 0) == int(y, 0):
                continue
        except ValueError:
            continue  # a dimension written as an expression (sizeof, enum): not decidable here
        return False
    return True


def is_fn(t):
    return "(" in re.sub(r"\[[^\]]*\]", "", t)


def type_compat(a, b):
    if a == b:
        return True
    # MWCC takes a `static T x` after `extern T x` (the type must still agree): the storage class is not compared
    a, b = a[7:] if a.startswith("static ") else a, b[7:] if b.startswith("static ") else b
    if a == b:
        return True
    if is_fn(a) and is_fn(b):
        # f() against f(args): unprototyped on one side is tolerated
        ra, rb = a.split("(", 1), b.split("(", 1)
        if ra[0] == rb[0] and (ra[1] in (")", "") or rb[1] in (")", "")):
            return True
        return False
    if is_fn(a) or is_fn(b):
        return False
    return dims_compat(a, b)


class Resolver:
    def __init__(self, search):
        self.search = search
        self.cache = {}

    def find(self, kind, name, cur_dir):
        dirs = ([cur_dir] if kind == '"' else []) + self.search
        for d in dirs:
            c = d / name
            if c.is_file():
                return c.resolve()
        return None


def collect_stmts(path, macros, resolver, seen, out, where=None, owner=None):
    """Append (statement, where, owner) of a header and of what it includes (once per TU, in include order)."""
    if path in seen:
        return
    seen.add(path)
    try:
        text = path.read_text(errors="replace")
    except OSError:
        return
    def inc(kind, name):
        f = resolver.find(kind, name, path.parent)
        if f:
            collect_stmts(f, macros, resolver, seen, out)
    pp, _ = preprocess(text, macros, inc)
    for st in file_scope_decls(pp):
        out.append((st, norm_file(str(path)), None))


def split_tu(path):
    prologue, blocks, cur = [], [], None
    for ln in path.read_text(errors="replace").split("\n"):
        m = BEGIN_RE.match(ln)
        if m and cur is None:
            cur = {"name": m.group("name"), "flags": m.group("flags").split(), "body": []}
            continue
        m = END_RE.match(ln)
        if m and cur is not None and m.group("name") == cur["name"]:
            blocks.append(cur)
            cur = None
            continue
        if cur is not None:
            cur["body"].append(ln)
        elif not blocks:
            prologue.append(ln)
    return prologue, blocks


def precheck_tu(tu, info):
    """Rows (dicts) for the noprologue blocks of one TU file: the TU is read once, in order, like the compiler does."""
    path = Path(info["path"])
    prologue, blocks = split_tu(path)
    nop = {b["name"] for b in blocks if "noprologue" in b["flags"]}
    TYPEDEFS.clear()
    EMPTY_MACROS.clear()
    macros = {"__MWERKS__": "1", "FZGX_RETAIL_LAYOUT": "1"}
    resolver = Resolver([ROOT / "include", ROOT / f"build/{VERSION}/include", path.parent])
    seen = set()
    entries = []   # (statement, where, owner block or None)

    def feed(lines, where, owner):
        def inc(kind, name):
            f = resolver.find(kind, name, path.parent)
            if f:
                collect_stmts(f, macros, resolver, seen, entries)
        pp, _ = preprocess("\n".join(lines), macros, inc)
        for st in file_scope_decls(pp):
            entries.append((st, where, owner))

    feed(prologue, "prologue", None)
    for b in blocks:
        feed(b["body"], f"block {b['name']}", b["name"])
    scan_typedefs([e[0] for e in entries])
    decls = {}   # name -> [(type, where, owner)]
    for st, where, owner in entries:
        for name, ty in parse_declarators(st):
            decls.setdefault(name, []).append((ty, where, owner))
    rows = []
    for name, lst in decls.items():
        for ty, where, owner in lst:
            if owner is None:
                continue
            other = next(((t2, w2) for t2, w2, o2 in lst if o2 != owner and not type_compat(ty, t2)), None)
            if other:
                rows.append({"cause": "redecl-noprologue" if owner in nop else "redecl-block", "sym": name,
                             "block": owner, "now": ty,
                             "was": other[0], "where": other[1], "file": f"src/{tu}"})
                break
    return rows


def pre_key(row):
    return f"pre|src/{row['file'][4:]}|{row['sym']}|{row['cause']}"


# --------------------------------------------------------------------------------------------------------------------
# run / baseline / reports
# --------------------------------------------------------------------------------------------------------------------


def load_json(path, default):
    try:
        return json.loads(Path(path).read_text())
    except (OSError, ValueError):
        return default


def run(args):
    p = load_project()
    tus = enumerate_tus(p, args.only)
    if args.only and not tus:
        print(f"tucensus: WARNING no block TU matches --only {args.only}: a hoisted (collapsed) TU is one unit and is not in this census", file=sys.stderr)
    from fzgx import tufile
    for tu, info in tus.items():
        try:
            note = tufile.trailers_note(tu, tufile.parse(Path(info["path"]).read_text(errors="replace")))
        except (OSError, ValueError):  # an unterminated block is another tool's finding, not a reason to stop the census
            note = None
        if note:
            print("tucensus: NOTE " + note, file=sys.stderr)
    result = {"tus": {}, "failures": {}, "prevent": {}, "tool": TOOL_VERSION}
    cache = {} if args.no_cache else load_json(CACHE, {})
    memo = {}
    t0 = time.time()
    keys = {tu: cache_key(info, memo) for tu, info in tus.items()}
    todo = []
    for tu, info in tus.items():
        e = cache.get(tu)
        hit = bool(e) and e.get("key") == keys[tu]
        r = result["tus"].setdefault(tu, {})
        if hit and not args.prevent_only and "res" in e:
            r.update(e["res"], cached=True)
        elif not args.prevent_only:
            todo.append(tu)
            r["cached"] = False
        if hit and "prevent" in e:
            r["prevent"] = e["prevent"]
        elif not args.no_prevent:
            r["prevent"] = precheck_tu(tu, info)
            if hit:
                e["prevent"] = r["prevent"]
            else:
                cache[tu] = {"key": keys[tu], "prevent": r["prevent"]}

    def work(tu):
        return tu, compile_tu(tu, tus[tu], keys[tu], memo)
    if todo:
        with ThreadPoolExecutor(max_workers=max(1, args.jobs)) as ex:
            for tu, res in ex.map(work, todo):
                result["tus"][tu].update(res)
                if cache_key(tus[tu], {}) == keys[tu]:  # the sources moved during the compile: do not cache
                    cache.setdefault(tu, {"key": keys[tu]})["res"] = res
                    cache[tu]["key"] = keys[tu]
    if not args.no_cache and (todo or not CACHE.exists() or not args.prevent_only):
        STATE.mkdir(parents=True, exist_ok=True)
        tmp = CACHE.with_suffix(f".{os.getpid()}.tmp")
        tmp.write_text(json.dumps(cache))
        tmp.replace(CACHE)
    for tu, info in tus.items():
        r = result["tus"][tu]
        r.update(module=info["module"], mw=info["mw"], mixed=info["mixed"], nblocks=info["nblocks"])
        for row in r.get("errors", []):
            k = key_of(tu, row)
            f = result["failures"].setdefault(k, {"cause": row["cause"], "sym": row["sym"], "tu": f"src/{tu}",
                                                  "count": 0, "sev": "high"})
            f["count"] += 1
            for fld in ("was", "now", "msg", "file", "code"):
                f.setdefault(fld, row.get(fld, ""))
        for row in r.get("prevent", []):
            result["prevent"].setdefault(pre_key(row), {**row, "sev": "med", "tu": f"src/{tu}"})
    result["secs"] = round(time.time() - t0, 1)
    return result, tus


def compare(result, baseline, tus, prevent_only):
    sel = {f"src/{t}" for t in tus}
    base_f = {k: v for k, v in baseline.get("failures", {}).items() if k.split("|")[0] in sel}
    base_p = {k: v for k, v in baseline.get("prevent", {}).items() if k.split("|")[1] in sel}
    new_f = [] if prevent_only else sorted(k for k in result["failures"] if k not in base_f)
    new_p = sorted(k for k in result["prevent"] if k not in base_p)
    fixed_f = [] if prevent_only else sorted(k for k in base_f if k not in result["failures"])
    fixed_p = sorted(k for k in base_p if k not in result["prevent"])
    return new_f, new_p, fixed_f, fixed_p


def write_baseline(result, tus, args, rekey=None):
    old = load_json(BASELINE, {})
    if rekey:
        old = rekey.tucensus_baseline(old)
    sel = {f"src/{t}" for t in tus}
    fails = {k: v for k, v in old.get("failures", {}).items() if k.split("|")[0] not in sel}
    prev = {k: v for k, v in old.get("prevent", {}).items() if k.split("|")[1] not in sel}
    for k, v in sorted(result["failures"].items()):
        ov = old.get("failures", {}).get(k, {})
        fails[k] = {"sev": "high", "tu": v["tu"], "cause": v["cause"], "sym": v["sym"], "was": v.get("was", ""),
                    "now": v.get("now", ""), "verdict": ov.get("verdict", "open"), "reason": ov.get("reason", "")}
    for k, v in sorted(result["prevent"].items()):
        ov = old.get("prevent", {}).get(k, {})
        prev[k] = {"sev": "med", "tu": v["tu"], "block": v["block"], "sym": v["sym"], "was": v["was"],
                   "now": v["now"], "where": v["where"], "verdict": ov.get("verdict", "open"),
                   "reason": ov.get("reason", "")}
    # TUs measured clean or failing, for the "N pass / M fail" line of the next reader
    status = dict(old.get("status", {}))
    for tu, r in result["tus"].items():
        if args.prevent_only:
            continue
        status[f"src/{tu}"] = "pass" if r.get("rc") == 0 else "fail"
    out = {"about": "tools/portable/tucensus.py: tu-check of every block TU. failures: file|symbol|cause (cause redecl, "
                    "type, init, other); prevent: pre|file|symbol|redecl-noprologue. verdict/reason are free text.",
           "status": dict(sorted(status.items())),
           "failures": dict(sorted(fails.items())), "prevent": dict(sorted(prev.items()))}
    BASELINE.parent.mkdir(parents=True, exist_ok=True)
    BASELINE.write_text(json.dumps(out, indent=1, sort_keys=False) + "\n")


def md_report(result, new_f, new_p, fixed_f, fixed_p):
    n = len(result["tus"])
    failing = sorted(t for t, r in result["tus"].items() if r.get("rc") not in (0, None) and "rc" in r)
    o = [f"# tucensus: {n - len(failing)} TU pass, {len(failing)} fail ({result['secs']} s)", ""]
    if failing:
        o += ["| TU | mw | mixed | errors | causes |", "|---|---|---|---|---|"]
        for t in failing:
            r = result["tus"][t]
            causes = {}
            for e in r.get("errors", []):
                causes[e["cause"]] = causes.get(e["cause"], 0) + 1
            o.append(f"| {t} | {r['mw']} | {'yes' if r['mixed'] else ''} | {len(r.get('errors', []))} | "
                     + ", ".join(f"{c} {k}" for c, k in sorted(causes.items())) + " |")
        o.append("")
        o += ["| key | was | now |", "|---|---|---|"]
        for k, v in sorted(result["failures"].items()):
            o.append(f"| `{k.replace('|', chr(0xa6))}` | `{v.get('was', '')}` | `{v.get('now', '')}` |")
        o.append("")
    if result["prevent"]:
        o += ["## precheck (noprologue redeclarations, MED)", "", "| key | block | was (where) | now |", "|---|---|---|---|"]
        for k, v in sorted(result["prevent"].items()):
            o.append(f"| `{k.replace('|', chr(0xa6))}` | {v['block']} | `{v['was']}` ({v['where']}) | `{v['now']}` |")
        o.append("")
    o.append(f"new failures {len(new_f)}, new precheck {len(new_p)}, fixed failures {len(fixed_f)}, fixed precheck {len(fixed_p)}")
    return "\n".join(o) + "\n"


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--only", action="append", default=[], help="TU path substring (repeatable)")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--json")
    ap.add_argument("--md")
    ap.add_argument("--write-baseline", action="store_true")
    ap.add_argument("--no-cache", action="store_true")
    ap.add_argument("--prevent-only", action="store_true")
    ap.add_argument("--no-prevent", action="store_true")
    _rekey.add_args(ap)
    args = ap.parse_args()
    os.chdir(ROOT)
    try:
        result, tus = run(args)
    except Exception as e:  # never silent
        print(f"tucensus: ERROR {type(e).__name__}: {e}", file=sys.stderr)
        return 2
    rekey = _rekey.Rekey(args.rename, ROOT)
    baseline = rekey.tucensus_baseline(load_json(BASELINE, {}))
    new_f, new_p, fixed_f, fixed_p = compare(result, baseline, tus, args.prevent_only)
    rekey.report("tucensus --rename")
    if args.write_baseline:
        write_baseline(result, tus, args, rekey)
    if args.json:
        Path(args.json).write_text(json.dumps({**result, "new": new_f + new_p, "fixed": fixed_f + fixed_p}, indent=1))
    if args.md:
        Path(args.md).write_text(md_report(result, new_f, new_p, fixed_f, fixed_p))
    n = len(result["tus"])
    failing = [t for t, r in result["tus"].items() if r.get("rc") not in (0, None)]
    ncache = sum(1 for r in result["tus"].values() if r.get("cached"))
    mode = "precheck only" if args.prevent_only else f"{n - len(failing)} pass / {len(failing)} fail, {ncache} cached"
    print(f"tucensus: {n} TU ({mode}), {len(result['failures'])} failure keys, {len(result['prevent'])} precheck keys, {result['secs']} s")
    for k in new_f:
        v = result["failures"][k]
        print(f"NEW  [high] {k}  was={v.get('was', '')!r} now={v.get('now', '')!r}  {v.get('msg', '')[:100]}")
    for k in new_p:
        v = result["prevent"][k]
        print(f"{'NEW ' if args.prevent_only else 'WARN'} [med]  {k}  block {v['block']}: {v['now']!r} vs {v['was']!r} ({v['where']})")
    for k in fixed_f + fixed_p:
        print(f"fixed (drop with --write-baseline): {k}")
    if args.write_baseline:
        print(f"baseline written: {os.path.relpath(BASELINE, ROOT)}")
        return 0
    return 1 if (new_f or (new_p and args.prevent_only)) else 0


if __name__ == "__main__":
    sys.exit(main())
