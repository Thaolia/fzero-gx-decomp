#!/usr/bin/env python3
"""Compare every function of a PAL/JP regional copy with its USA twin for host-adaptation markers.

  python3 tools/portable/twin_audit.py [--only SUBSTR] [--rev REV] [--json OUT] [--md OUT] [--min LEVEL]
                                       [--explain KEY] [--harmless] [--triage FILE] [--check-triage]

The *_regional.c files (config/GFZE01/regional_fragments.json) keep PAL/JP copies of functions that
also exist in the USA TU. Portability fixes (big-endian reads, typed records instead of byte-offset
views, uptr slots, layout offsets) are made on the USA text; when the copy is not updated the PAL/JP
host build later reads the wrong bytes. Twins are paired by fzgx block name (regional blocks keep the
USA symbol names; the twin may live in a different USA file, e.g. font_b_regional.c -> sprite.c).

Both sides are reduced to their host view (`__MWERKS__` undefined, `FZGX_RETAIL_LAYOUT` 0, comments
removed). A `#if` expression is evaluated as C does: a name that is no macro is 0; the macros of the headers and of the file prologue
count in its blocks (r940: every unknown name was read as 1). `#ifdef`, `#ifndef` and `defined()` see only DEFINED. For each function the declarations it reaches (typedefs, structs, #defines, externs of the
file prologue and of the block itself, followed transitively) are collected, and then:

  HIGH    the USA twin uses a host marker the regional copy does not (or fewer times): FZGX_* helpers
          (BE loads/stores, MMU_ADDR/HANDLE, OWNER, RUN), GCMF_*, LAYOUT_OFFSETOF/SIZEOF, CHECK_*,
          uptr/sptr, a header type (Car, DriverModel, FontInfo...) or a `#if FZGX_RETAIL_LAYOUT` /
          `#ifdef __MWERKS__` conditional in the function text.
          Kind `helper-missing` (r830, item = the helper): the USA block defines a function besides its own that carries a host adaptation
          (a marker, a header type, or a definition under a `__MWERKS__` / `FZGX_RETAIL_LAYOUT` guard) and the regional file defines or declares
          it nowhere (block, prologue, any arm of a conditional). The marker rows that helper alone would cause (`marker-missing` of RobLip,
          `marker-fewer` of FZGX_BE32_LOAD, rob_pal56w fn_1_97F80 before 097eb808) are not repeated; `host-conditional` still reports the guard.
          The helpers of the regional PROLOGUE that the function calls (transitively, host view) count as part of the function on both sides
          (r830): a PAL block that is empty because its body sits in the prologue no longer misses the helper written next to it.
  MEDIUM  the same identifier is declared with a different type text on the two sides (extern or
          #define retypes such as `u32 x[2]` vs `uptr x[2]`, record fields, typedef bodies).
  LOW     (--min low) the regional copy carries a marker the USA twin lacks.

Not reported (r220): a marker the regional copy takes from a header it includes (types, macros such as
OBJPUT_*, objects declared in font_state.h / memcard_card.h) when the USA twin spells it in its own
declarations; renaming macros (`#define lbl_X globals_h_X`); initialisers; a typed view
`(*(T (*)[N])&x)` that equals the regional extern; the same guarded statement under another variable
name; K&R definitions are parsed as function definitions.

A function whose logic differs between regions shows up as a false positive: triage by reading both.

A regional block with no function definition (`/* fzgx:begin f */ /* fzgx:end f */`, 1,032 of 1,439 empty blocks of the PAL files at
r820: the function body sits in the file's prologue, e.g. memcard_pal56w_regional.c) is compared through the prologue's definition of
the same name; before r820 such a block had no body, so none of the checks above saw it (recall hole: every host adaptation of the USA
twin missing in those copies was silent). A block with no definition anywhere in its file stays unchecked (also for `host-conditional`: the USA unit builds the function, with its guards).
The names a USA host guard declares count as present when the regional prologue declares or defines them under a host guard (a guarded helper
need not be called by the function).

Rank (r240). A row that needs no human reading is ranked and leaves the default output and `--json`
(it becomes level LOW, which `--min medium` hides; the audited keys of auditall.py stay one per remaining row):
  auto-harmless     both declarations are identical after expanding the object-like macros visible to each
                    side (a `#define X globals_h_X` rename, a header alias of the object); or a regional
                    prototype returning `void` where the USA twin returns a value with the same parameter
                    classes (the caller ignores the result: the register is never read); or a libc function
                    (strcpy, strcat, strncpy...) declared with and without its return value. The opposite
                    direction (regional returns a value the USA twin does not) is the M-049 shape and is never
                    cleared by rule.
  triaged-harmless  a row a person read and cleared: tools/portable/twin_triage.json (`--triage FILE` selects
                    another), one entry per row family: {file, function, kind, item (all optional but file/kind),
                    why}. `file`, `function`, `kind` and `item` are exact, or `item_re`/`function_re` regular
                    expressions; `why` is the reason and is mandatory.
`--check-triage` checks the triage file against the rows of the run instead of auditing: an entry that matches no row, or an alternative
of a `function_re`/`item_re` (`fn_1_A7(77DC|854)`) that no row needs, is DEAD (exit 1: the row it was written for stays untriaged, or
is gone); an entry whose rows another rule already ranks, or one that nothing but file and kind narrows, is a WARN.
`--harmless` lists the ranked rows (with their reason) after the others; `--min low` shows them too.
`--explain KEY` prints the evidence of the rows matching KEY: the USA declaration or marker use and the
regional declaration side by side, the macros each side expands, the rank and its reason. KEY is a key of
auditall's baseline (`twin|T-marker-missing|src/rel/main_rel/font_regional.c|fn_1_494CC|FontState`), a
prefix of one, or `FILE:FUNCTION[:KIND[:ITEM]]`; any substring of the file path works.
`--rev REV` audits the tree of a git revision (extracted to a scratch directory) instead of the work tree.
`--help` does not scan anything.
"""
import argparse
import json
import re
import subprocess
import sys
import tempfile
import warnings
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
warnings.filterwarnings("ignore", category=SyntaxWarning)    # eval_cond evaluates #if text such as `0(1)`

BEGIN_RE = re.compile(r"^/\* fzgx:begin (\w+)((?: [a-z]+)*) \*/\s*$")
END_RE = re.compile(r"^/\* fzgx:end (\w+) \*/\s*$")
IDENT_RE = re.compile(r"[A-Za-z_]\w*")

KNOWN_MACROS = {"__MWERKS__": 0, "FZGX_RETAIL_LAYOUT": 0, "NDEBUG": 1}
DEFINED = {"FZGX_RETAIL_LAYOUT", "NDEBUG"}      # __MWERKS__ is not defined on the host
MARKER_PATTERNS = [
    re.compile(r"\bFZGX_\w+"),
    re.compile(r"\bGCMF_\w+"),
    re.compile(r"\bLAYOUT_(?:OFFSETOF|SIZEOF)\b"),
    re.compile(r"\bCHECK_(?:SIZE|OFFSET\w*)\b"),
    re.compile(r"\b(?:uptr|sptr)\b"),
    re.compile(r"\b\w+__fzgx_(?:obj|offset)_\w+"),
]
# the retail-layout switch itself is counted as a conditional below, not as a marker
MARKER_SKIP = {"FZGX_RETAIL_LAYOUT"}
COND_RE = re.compile(r"^\s*#\s*(?:if|ifdef|ifndef|elif)\b.*\b(?:__MWERKS__|FZGX_RETAIL_LAYOUT)\b", re.M)
LEVELS = {"high": 3, "medium": 2, "low": 1}


# ---------------------------------------------------------------- sources

class Tree:
    """The files of the work tree, or of a git revision extracted into a scratch directory."""

    def __init__(self, rev):
        self.tmp = None
        if rev:
            self.tmp = tempfile.TemporaryDirectory(prefix="twin_audit_")
            p = subprocess.run(f"git archive {rev} src include | tar -x -C {self.tmp.name}",
                               shell=True, cwd=ROOT, capture_output=True, text=True)
            if p.returncode:
                sys.exit(f"git archive {rev} failed: {p.stderr.strip()}")
            self.root = Path(self.tmp.name)
        else:
            self.root = ROOT

    def read(self, p):
        """A source file with its `#include "*.inc"` lines replaced by the file under include/: those hold the
        elements of a table (story/chapters_pal.inc), and the arrays it names must stay reachable from the block."""
        def body(m):
            inc = self.root / "include" / m[1]
            return inc.read_text(errors="replace") if inc.is_file() else m[0]
        return INC_RE.sub(body, p.read_text(errors="replace"))

    def files(self, sub, suffix):
        return sorted((self.root / sub).rglob("*" + suffix))

    def rel(self, p):
        return str(p.relative_to(self.root))


INC_RE = re.compile(r'^[ \t]*#[ \t]*include[ \t]+"([^"]+\.inc)"[^\n]*$', re.M)

COMMENT_RE = re.compile(r"/\*.*?\*/|//[^\n]*|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'", re.S)


def strip_comments(text):
    def repl(m):
        t = m.group(0)
        return t if t[0] in "\"'" else " " + "\n" * t.count("\n")
    return COMMENT_RE.sub(repl, text)


# what the port's GCC (little-endian LP64) predefines and the sources test by value
HOST_MACROS = {"__BYTE_ORDER__": "1234", "__ORDER_LITTLE_ENDIAN__": "1234", "__ORDER_BIG_ENDIAN__": "4321", "__SIZEOF_POINTER__": "8"}
UNEVALUATED = set()     # conditions eval_cond could not read; run() lists them (their arm is taken, as before)
NAME_RE = re.compile(r"\b[A-Za-z_]\w*")


def call_arguments(text, pos):
    """([arguments], end) of the parenthesised list that starts at or after `pos` (white space aside), else (None, pos)."""
    m = re.compile(r"\s*\(").match(text, pos)
    if not m:
        return None, pos
    depth, parts, start = 0, [], m.end()
    for i in range(m.end(), len(text)):
        c = text[i]
        if c == "(":
            depth += 1
        elif c == ")" and depth:
            depth -= 1
        elif c == ")":
            return parts + [text[start:i]], i + 1
        elif c == "," and not depth:
            parts.append(text[start:i])
            start = i + 1
    return None, pos


def expand_cond(e, macros, depth=0):
    """The macros of a #if expression expanded as the preprocessor does; a name that is no macro is 0 (C11 6.10.1p4)."""
    out, pos = [], 0
    for m in NAME_RE.finditer(e):
        if m.start() < pos:
            continue
        out.append(e[pos:m.start()])
        name, pos = m.group(0), m.end()
        value = macros.get(name) if depth < 16 else None
        if isinstance(value, tuple):                    # function-like: (parameters, body)
            args, end = call_arguments(e, pos)
            if args is None:
                out.append("0")
                continue
            given = dict(zip(value[0], args))
            body = NAME_RE.sub(lambda w: "(" + given[w.group(0)] + ")" if w.group(0) in given else w.group(0), value[1])
            out.append("(" + expand_cond(body, macros, depth + 1) + ")")
            pos = end
        elif value is None:
            out.append("0")
            args, end = call_arguments(e, pos)
            if args is not None:
                pos = end
        else:
            out.append("(" + expand_cond(str(value) or "0", macros, depth + 1) + ")")
    out.append(e[pos:])
    return "".join(out)


def eval_cond(expr, macros, defined=DEFINED):
    e = re.sub(r"defined\s*\(\s*(\w+)\s*\)|defined\s+(\w+)",
               lambda m: "1" if (m.group(1) or m.group(2)) in defined else "0", expr)
    e = expand_cond(e, macros)
    e = re.sub(r"\b(0[xX][0-9a-fA-F]+|\d+)[uUlL]+\b", r"\1", e)
    e = re.sub(r"\b0([0-7]+)\b", r"0o\1", e)
    e = e.replace("&&", " and ").replace("||", " or ").replace("/", "//")
    e = re.sub(r"!(?!=)", " not ", e)
    try:
        return bool(eval(e.strip(), {"__builtins__": {}}, {}))
    except Exception:
        UNEVALUATED.add(expr.strip())
        return True


def base_env(version):
    """The macros every unit of `version` starts with on the host."""
    env = dict(HOST_MACROS, **KNOWN_MACROS, VERSION=VERSIONS[version], BUILD_VERSION=VERSIONS[version],
               VERSION_USA=0, VERSION_PAL=1, VERSION_JPN=2)
    env["VERSION_" + version] = 1
    env.pop("__MWERKS__")
    return env


VERSIONS = {"GFZE01": 0, "GFZP01": 1, "GFZJ01": 2}     # include/version.h
VERSION_RE = re.compile(r"\b(?:VERSION|BUILD_VERSION|VERSION_GF\w+)\b")
DIRECTIVE_RE = re.compile(r"\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)")


def version_value(d, rest, version, mw):
    """One #if/#ifdef/#ifndef/#elif condition of a build of `version`, compiled by MWCC (mw) or not."""
    defined = DEFINED | {"VERSION_" + version} | ({"__MWERKS__"} if mw else set())
    if d in ("ifdef", "ifndef"):
        return (rest.split()[0] in defined) == (d == "ifdef")
    macros = base_env(version)
    if mw:
        macros["__MWERKS__"] = 1
    return eval_cond(rest, macros, defined)


def version_view(text, version):
    """Resolve every conditional chain that tests the version for a build of `version`. An arm that still depends on the compiler is
    rewritten as a plain `#ifdef __MWERKS__` / `#ifndef __MWERKS__`; chains that never name a version are left as written."""
    lines = text.split("\n")
    chains, stack = [], []                     # a chain: the (line, directive, condition) of its #if, #elif, #else, #endif
    for i, ln in enumerate(lines):
        m = DIRECTIVE_RE.match(ln)
        if not m:
            continue
        d, rest = m.group(1), re.sub(r"/\*.*?\*/|//.*|/\*.*", " ", m.group(2)).strip()
        if d in ("if", "ifdef", "ifndef"):
            stack.append([(i, d, rest)])
        elif stack:
            stack[-1].append((i, d, rest))
            if d == "endif":
                chains.append(stack.pop())
    out = list(lines)
    for chain in chains:
        if not any(VERSION_RE.search(rest) for _, d, rest in chain if d not in ("else", "endif")):
            continue
        arms, taken = [], [False, False]
        for _, d, rest in chain[:-1]:
            active = [not taken[mw] and (d == "else" or version_value(d, rest, version, mw)) for mw in (0, 1)]
            taken = [taken[0] or active[0], taken[1] or active[1]]
            arms.append(tuple(active))
        opened = False
        for k, (i, d, _) in enumerate(chain):
            tail = re.sub(r"/\*.*?\*/", " ", lines[i])
            put = [tail[tail.index("/*"):]] if "/*" in tail else []      # a comment that opens on the directive line stays open
            if opened:
                put.insert(0, "#endif")
                opened = False
            if d != "endif":
                a0, a1 = arms[k]
                if a0 != a1:
                    put.insert(len(put), "#ifndef __MWERKS__" if a0 else "#ifdef __MWERKS__")
                    opened = True
            out[i] = "\n".join(put)
    # the lines of a dead arm go, the block markers stay (a block that is empty in this version keeps its twin)
    for chain in chains:
        if not any(VERSION_RE.search(rest) for _, d, rest in chain if d not in ("else", "endif")):
            continue
        taken = [False, False]
        for (i, d, rest), (end, _, _) in zip(chain[:-1], chain[1:]):
            active = [not taken[mw] and (d == "else" or version_value(d, rest, version, mw)) for mw in (0, 1)]
            taken = [taken[0] or active[0], taken[1] or active[1]]
            if not any(active):
                for j in range(i + 1, end):
                    if not (BEGIN_RE.match(lines[j]) or END_RE.match(lines[j])):
                        out[j] = ""
    return "\n".join(out)


def host_view(text, version="GFZE01", env=None, include=None):
    """Resolve #if/#ifdef/#ifndef/#else/#elif for the host (KNOWN_MACROS, the version's macros); other directives are kept.
    `env` holds the macros a #if expression may name; the #define / #undef of the live lines update it, and `include(name)`
    (default: the headers of include/ and src/) adds those of a header. #ifdef, #ifndef and defined() still only see DEFINED."""
    text = version_view(text, version)
    defined = DEFINED
    macros = base_env(version) if env is None else env
    if include is None:
        include = include_into(macros, version, None, ROOT, frozenset())
    stack, out = [], []                       # stack entries: [active, taken]
    lines = text.split("\n")
    for n, ln in enumerate(lines):
        m = re.match(r"\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)", ln)
        if not m:
            live = all(s[0] for s in stack)
            out.append(ln if live else "")
            if live and "#" in ln:
                track_macro(lines, n, macros, include)
            continue
        d, rest = m.group(1), m.group(2)
        if d == "ifdef":
            c = rest.strip() in defined
            stack.append([c, c])
        elif d == "ifndef":
            c = rest.strip() not in defined
            stack.append([c, c])
        elif d == "if":
            c = eval_cond(rest, macros)
            stack.append([c, c])
        elif d == "elif" and stack:
            c = (not stack[-1][1]) and eval_cond(rest, macros)
            stack[-1] = [c, stack[-1][1] or c]
        elif d == "else" and stack:
            stack[-1] = [not stack[-1][1], True]
        elif d == "endif" and stack:
            stack.pop()
        out.append("")
    return "\n".join(out)


DEFINE_HEAD_RE = re.compile(r"\s*#\s*(define|undef|include)\s+(?:\"([^\"]+)\"|([A-Za-z_]\w*)(\(([^)]*)\))?(.*))")


def track_macro(lines, n, macros, include):
    """The effect on `macros` of the live directive that starts at lines[n] (#define, #undef, #include "x")."""
    m = DEFINE_HEAD_RE.match(lines[n])
    if not m:
        return
    what, header, name, paren, params, body = m.groups()
    if what == "include":
        if header:
            include(header)
    elif not name:
        return
    elif what == "undef":
        macros.pop(name, None)
    else:
        while body.rstrip().endswith("\\") and n + 1 < len(lines):
            n += 1
            body = body.rstrip()[:-1] + " " + lines[n]
        macros[name] = ([p.strip() for p in params.split(",")], body.strip()) if paren else body.strip()


HEADER_MACROS = {}      # (header, version) -> the macros it and its includes define


def include_into(macros, version, here, root, seen):
    """include(name) of host_view: add the macros of the header `name`, resolved as Headers.resolve does."""
    def include(name):
        for base in (here.parent if here else None, root / "include", root / "src"):
            if base and (base / name).is_file():
                path = base / name
                break
        else:
            return
        if path in seen:
            return
        key = (path, version)
        if key not in HEADER_MACROS:
            start = base_env(version)
            env = dict(start)
            text = strip_comments(path.read_text(errors="replace"))
            host_view(text, version, env, include_into(env, version, path, root, seen | {path}))
            HEADER_MACROS[key] = {k: v for k, v in env.items() if start.get(k) != v}
        macros.update(HEADER_MACROS[key])
    return include


def is_function_head(head):
    head = PP_LINE_RE.sub("", head)     # r930: a `#define X (a == 2 ? ..)` between a storage macro and the head is not part of it
    return (")" in head and "=" not in head
            and not re.match(r"\s*(typedef|struct|union|enum)\b", head))


TOKEN_RE = re.compile(r"[{};]|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'")
# `T f(a, b) T1 a; T2 b;` (K&R head): a parameter list of bare names followed by declarations; the first ';'
# seen after it does not end the unit (the body follows the last declaration)
KNR_RE = re.compile(r"[^;{}()=]*\w\s*\(\s*\w+(?:\s*,\s*\w+)*\s*\)\s*[A-Za-z_][^;{}()]*;(?:\s*[^;{}()]+;)*\s*$")
SPACE_RE = re.compile(r"\s*")
PP_RE = re.compile(r"(?:[^\n]*\\\n)*[^\n]*")
PP_LINE_RE = re.compile(r"(?m)^[ \t]*#(?:[^\n]*\\\n)*[^\n]*")


def top_level(text):
    """Split into top-level units: preprocessor lines, declarations ending in ';', function definitions."""
    units, i, n = [], 0, len(text)
    while True:
        i = SPACE_RE.match(text, i).end()
        if i >= n:
            break
        if text[i] == "#":
            k = PP_RE.match(text, i).end()
            units.append(text[i:k])
            i = k
            continue
        j, depth, head = i, 0, None
        while True:
            m = TOKEN_RE.search(text, j)
            if not m:
                j = n
                break
            c = m.group(0)
            j = m.end()
            if c == "{":
                if depth == 0:
                    head = text[i:m.start()]
                depth += 1
            elif c == "}":
                depth -= 1
                if depth == 0 and head is not None and is_function_head(head):
                    break
            elif c == ";" and depth == 0:
                # a K&R definition: the parameter declarations end in ';' (short, no initialiser, no body yet)
                if head is None and j - i < 1500 and KNR_RE.match(text[i:j]):
                    continue
                break
        units.append(text[i:j])
        i = j
    return units


def truncated(unit):
    """A raw function unit that does not end with its own closing brace (the text of a definition cut by the splitter)."""
    t = TOKEN_RE.findall(unit)
    return t.count("{") != t.count("}") or not unit.rstrip().endswith("}")


def is_function_def(unit):
    if unit.startswith("#") or "{" not in unit:
        return False
    return is_function_head(unit[:unit.index("{")])


def decl_names(unit):
    """Names a non-function top-level unit declares."""
    u = unit.strip()
    m = re.match(r"#\s*define\s+(\w+)", u)
    if m:
        return [m.group(1)]
    if u.startswith("#"):
        return []
    names = [t.group(1) for t in re.finditer(r"\b(?:struct|union|enum)\s+(\w+)\s*\{", u)]
    head = u
    if "{" in u:
        depth, k = 0, 0
        for k, c in enumerate(u):
            if c == "{":
                depth += 1
            elif c == "}":
                depth -= 1
                if depth == 0:
                    break
        head = u[:u.index("{")] + " " + u[k + 1:]
    head = re.sub(r"__(?:declspec|attribute__)\s*\(+[^()]*\)+", " ", head.split("=")[0])
    if re.match(r"\s*typedef\b", head):
        t = re.sub(r"\[[^\]]*\]", " ", head).rstrip("; \n")
        t = re.sub(r"\(\s*\*\s*(\w+)\s*\)\s*\(.*", r" \1 ", t, flags=re.S)
        ids = IDENT_RE.findall(t)
        if ids:
            names.append(ids[-1])
        return names
    fp = re.match(r"[^()]*\(\s*\*\s*(\w+)\s*(?:\[[^\]]*\]\s*)*\)\s*\(", head)
    if fp:
        names.append(fp.group(1))
        return names
    m = re.search(r"(\w+)\s*\(", head)
    if m and not re.search(r"\(\s*\*", head[m.start():m.end() + 3]):
        names.append(m.group(1))
        return names
    t = re.sub(r"\[[^\]]*\]", " ", head).rstrip("; \n")
    t = re.sub(r"\(\s*\*\s*(\w+)\s*\)", r" \1 ", t)
    ids = IDENT_RE.findall(t)
    if ids:
        names.append(ids[-1])
    return names


def norm(text):
    return re.sub(r"\s+", " ", text).strip()


# ---------------------------------------------------------------- parsing of TU files

def index_units(units):
    idx = {}
    for u in units:
        if is_function_def(u):
            continue
        for nm in decl_names(u):
            idx.setdefault(nm, []).append(norm(u))
    return idx


def unit_name(unit):
    """Name of a function definition unit: the identifier before the first `(` once `__declspec(...)`/`__attribute__((...))` are dropped."""
    head = re.sub(r"__(?:declspec|attribute__)\s*\(+[^()]*\)+", " ", PP_LINE_RE.sub("", unit[:unit.index("{")]))
    m = re.search(r"(\w+)\s*\(", head)
    return m.group(1) if m else ""


class Block:
    in_prologue = False

    def __init__(self, name, text, version="GFZE01", env=None):
        self.name = name
        self.raw = text
        self.units = top_level(host_view(strip_comments(text), version, None if env is None else dict(env)))
        self.body = [u for u in self.units if is_function_def(u)]
        self.decls = index_units(self.units)


class TuFile:
    """A TU file split into prologue and fzgx blocks; blocks and the prologue index are parsed on demand.
    The text is the one `version` builds (default: the first version that builds a regional copy, else USA)."""

    def __init__(self, path, text, version=None, root=None):
        self.path = path
        self.root, self._env, self._pview = root or ROOT, None, None
        self.version = version or (versions_of(path)[0] if is_regional(path) else "GFZE01")
        text = version_view(text, self.version)
        pro, self.raw, cur, buf = [], {}, None, []
        self.noprologue = set()
        for ln in text.split("\n"):
            m = BEGIN_RE.match(ln)
            if m and cur is None:
                cur, buf = m.group(1), []
                if "noprologue" in m.group(2).split():
                    self.noprologue.add(cur)
                continue
            m = END_RE.match(ln)
            if m and cur == m.group(1):
                self.raw[cur] = "\n".join(buf)
                cur = None
                continue
            (buf if cur else pro).append(ln)
        self.pro = "\n".join(pro)
        self._index, self._blocks, self._hunits, self._pdefs, self._pguard, self._ctx = None, {}, None, None, None, None
        self._hdefs = None

    def prologue_env(self):
        """The macros the prologue leaves defined (its own and its headers'): what a #if of a block may name."""
        if self._env is None:
            env = base_env(self.version)
            include = include_into(env, self.version, self.root / self.path, self.root, frozenset())
            self._pview = host_view(strip_comments(self.pro), self.version, env, include)
            self._env = env
        return self._env

    def host_units(self):
        if self._hunits is None:
            self.prologue_env()
            self._hunits = top_level(self._pview)
        return self._hunits

    @property
    def index(self):
        if self._index is None:
            self._index = index_units(self.host_units())
        return self._index

    def host_defs(self):
        """{name: [text]} of the function definitions the prologue has in the host view (the helpers a block calls that no block owns)."""
        if self._hdefs is None:
            self._hdefs = {}
            for u in self.host_units():
                if is_function_def(u):
                    self._hdefs.setdefault(unit_name(u), []).append(u)
        return self._hdefs

    def all_def_names(self):
        """The names the prologue defines as functions in ANY arm of its conditionals (a host-only helper counts as present)."""
        self.pro_defs("")
        return set(self._pdefs)

    def pro_defs(self, name):
        """The text of the function definition(s) `name` in the prologue: as written (guards kept) when there is one,
        else the host view's (a definition per arm of a conditional would count twice)."""
        if self._pdefs is None:
            self._pdefs, self._pguard, self._pheads, stack = {}, {}, [], []
            for u in top_level(strip_comments(self.pro)):
                m = re.match(r"#\s*(ifdef|ifndef|if|endif)\b(.*)", u)
                if m and m.group(1) != "endif":
                    stack.append(u if re.search(r"__MWERKS__|FZGX_RETAIL_LAYOUT", m.group(2)) else None)
                elif m and stack:
                    stack.pop()
                elif is_function_def(u):
                    self._pdefs.setdefault(unit_name(u), []).append(u)
                    open_ = [g for g in stack if g]
                    # a helper defined under a host guard of the prologue declares its name under that guard
                    self._pguard.setdefault(unit_name(u), []).append("\n".join(open_ + [u] + ["#endif"] * len(open_)))
                    if open_:
                        head = u[:u.index("{")].rstrip() + ";"
                        self._pheads.append("\n".join(open_ + [head] + ["#endif"] * len(open_)))
        defs = self._pdefs.get(name, [])
        # braces that differ between the two arms of a conditional unbalance the raw split: a definition is then swallowed by the one
        # before it (missing here) or swallows the next ones (several functions in one host view); the host view's text is used then
        # r930: a stray `}` (a closing brace written in both arms earlier) can also truncate a definition at its first `;`
        if name in self.host_defs() and (not defs or any(truncated(u) or sum(map(is_function_def, top_level(host_view(u, self.version, dict(self.prologue_env()))))) > 1
                                                         for u in defs)):
            defs = self.host_defs()[name]
        if len(defs) > 1:
            defs = [u for u in self.host_units() if is_function_def(u) and unit_name(u) == name]
        return defs

    def pro_context(self, name):
        """The prologue text that may carry the host guards of function `name` defined in the prologue (an empty block): the
        prologue without any function definition (guarded declarations, macros), plus the non-block helpers `name` calls
        (transitively). A guard that sits in ANOTHER function of the prologue must not hide a missing one in this function."""
        if self._ctx is None:
            self._ctx = "\n".join(u for u in top_level(strip_comments(self.pro)) if not is_function_def(u))
        self.pro_defs("")
        seen, work, out = {name}, [name], []
        while work:
            for w in IDENT_RE.findall("\n".join(self._pdefs.get(work.pop(), []))):
                if w not in seen and w not in self.raw and w in self._pdefs:
                    seen.add(w)
                    work.append(w)
                    out.extend(self._pguard[w])
        # the other helpers the prologue defines under a host guard: their names are declared there (heads only, no bodies)
        return self._ctx + "\n" + "\n".join(out + self._pheads)

    def block(self, name):
        if name not in self._blocks:
            raw = self.raw[name]
            env = None
            if name not in self.noprologue and re.search(r"^\s*#\s*(?:if|elif)\b", raw + "\n".join(self.pro_defs(name)), re.M):
                env = self.prologue_env()
            b = Block(name, raw, self.version, env)
            if not b.body and self.pro_defs(name):
                b = Block(name, "\n".join(self.pro_defs(name)), self.version, env)
                b.in_prologue = True
            self._blocks[name] = b
        return self._blocks[name]


# ---------------------------------------------------------------- header types

PRIMITIVES = {"s8", "s16", "s32", "s64", "u8", "u16", "u32", "u64", "f32", "f64", "vu8", "vu16", "vu32", "BOOL",
              "bool", "size_t", "va_list", "uptr", "sptr"}


def header_types(tree):
    """Record/typedef names the headers define at top level (the types a host fix names)."""
    names = set()
    for p in tree.files("include", ".h"):
        t = strip_comments(p.read_text(errors="replace"))
        if "typedef" not in t and "struct" not in t:
            continue
        for u in top_level(t):
            u = u.lstrip()
            if re.match(r"typedef\s+char\s+\w+\s*\[", u):         # static assertion
                continue
            if u.startswith("typedef") and "{" in u:
                tag = re.match(r"typedef\s+(?:struct|union|enum)\s+(\w+)\s*\{", u)
                end = re.search(r"\}\s*(\w+)\s*(?:\[[^\]]*\])?\s*;?\s*$", u)
                names.update(m.group(1) for m in (tag, end) if m)
            elif u.startswith("typedef"):
                names.update(decl_names(u))
            elif u.startswith(("struct", "union", "enum")):       # tags only: a trailing name is a variable
                names.update(re.findall(r"^(?:struct|union|enum)\s+(\w+)\s*\{", u))
    return names - PRIMITIVES


# ---------------------------------------------------------------- headers reached by a unit

INCLUDE_RE = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.M)
DEFINE_RE = re.compile(r"^[ \t]*#[ \t]*define[ \t]+(\w+)(?!\()[ \t]+(\S[^\n]*)", re.M)


class Headers:
    """Parsed-once headers: includes and object-like #define aliases of their host view."""

    def __init__(self, tree):
        self.tree, self.cache, self.decl_cache, self.merged = tree, {}, {}, {}

    def resolve(self, name, here):
        for base in (here.parent if here else None, self.tree.root / "include", self.tree.root / "src"):
            if base and (base / name).is_file():
                return base / name
        return None

    def view(self, text, here):
        """host_view with the headers of this tree (a `--rev` run reads a copy)."""
        env = base_env("GFZE01")
        return host_view(text, env=env, include=include_into(env, "GFZE01", here, self.tree.root, frozenset()))

    def parse(self, path):
        if path not in self.cache:
            view = self.view(strip_comments(path.read_text(errors="replace")), path)
            self.cache[path] = (INCLUDE_RE.findall(view), {m.group(1): m.group(2).strip() for m in DEFINE_RE.finditer(view)})
        return self.cache[path]

    def parse_decls(self, path):
        """Declarations (index_units form) and includes of one header, host view."""
        if path not in self.decl_cache:
            view = self.view(strip_comments(path.read_text(errors="replace")), path)
            self.decl_cache[path] = (INCLUDE_RE.findall(view), index_units(top_level(view)))
        return self.decl_cache[path]

    def decls(self, text, here):
        """Declarations and macros of every header text includes (transitively): {name: [text]}."""
        incs = tuple(INCLUDE_RE.findall(self.view(strip_comments(text), here)))
        key = (incs, here.parent if here else None)
        if key in self.merged:
            return self.merged[key]
        out, seen = {}, set()
        self.merged[key] = out
        work = [(n, here) for n in incs]
        while work:
            name, where = work.pop()
            path = self.resolve(name, where)
            if path is None or path in seen:
                continue
            seen.add(path)
            inc, idx = self.parse_decls(path)
            for k, v in idx.items():
                out.setdefault(k, []).extend(v)
            work.extend((n, path) for n in inc)
        return out

    def defines(self, text, here):
        """Object-like macros visible through the includes of text (transitively, host view)."""
        out, seen = {}, set()
        work = [(n, here) for n in INCLUDE_RE.findall(self.view(strip_comments(text), here))]
        while work:
            name, where = work.pop()
            path = self.resolve(name, where)
            if path is None or path in seen:
                continue
            seen.add(path)
            inc, defs = self.parse(path)
            for k, v in defs.items():
                out.setdefault(k, v)
            work.extend((n, path) for n in inc)
        for m in DEFINE_RE.finditer(self.view(strip_comments(text), here)):
            out.setdefault(m.group(1), m.group(2).strip())
        return out


def visible_defines(headers, tf, name, root):
    """Macros visible in block `name` of TuFile tf: its own includes and, unless noprologue, the prologue's."""
    here = root / tf.path
    text = tf.raw[name] + ("" if name in tf.noprologue else "\n" + tf.pro)
    return headers.defines(text, here)


# ---------------------------------------------------------------- closure and markers

def prologue_helpers(tf, blk, body):
    """The host-view definitions of the file prologue that `body` calls, transitively: the helpers no block owns (a `static` host
    adapter defined above the function). A block that is empty because the function lives in the prologue carries only that
    function; its helpers (rob_pal56w: `rob_track_to_host`) sit next to it, and the USA twin writes them inside its block."""
    if blk.name in tf.noprologue:
        return []
    defs, seen, out = tf.host_defs(), {blk.name}, []
    work = [w for u in body for w in IDENT_RE.findall(u)]
    while work:
        w = work.pop()
        if w in seen or w in tf.raw or w not in defs:
            continue
        seen.add(w)
        for u in defs[w]:
            out.append(u)
            work.extend(IDENT_RE.findall(u))
    return out


def closure(tf, blk, limit=8, extra=None, helpers=False):
    """Declarations reached from the function body: ({name: [text]}, [(origin, text)]).

    origin is "body", "block:NAME" (declared inside the fzgx block), "file:NAME" (file prologue) or
    "header:NAME" (the headers the unit includes, only when `extra` is given: a regional copy that takes a
    type, macro or object from a shared header has the same marker the USA twin writes out itself)."""
    body = list(blk.body)
    if helpers:
        body += prologue_helpers(tf, blk, body)
    seen, items, work = {}, [("body", u) for u in body], []
    for u in body:
        work.extend(IDENT_RE.findall(u))
    depth = 0
    while work and depth < limit:
        nxt = []
        for w in work:
            if w in seen or w == "sizeof":      # `sizeof(` in an array bound makes decl_names name the unit "sizeof"
                continue
            bd, pd = blk.decls.get(w), tf.index.get(w) if blk.name not in tf.noprologue else None
            if extra:     # a renaming macro does not declare the object: what the header says about it counts
                bd = [d for d in bd or [] if not RENAME_RE.fullmatch(d)]
                pd = [d for d in pd or [] if not RENAME_RE.fullmatch(d)]
            if bd:
                decl, org = bd, "block:" + w
            elif pd:
                decl, org = pd, "file:" + w
            elif extra and extra.get(w) and w not in PRIMITIVES and not any(q.fullmatch(w) for q in MARKER_PATTERNS):
                # (a marker's own definition in a header is not a use of it)
                decl, org = extra[w], "header:" + w
            else:
                continue
            seen[w] = decl
            for d in decl:
                items.append((org, d))
                nxt.extend(IDENT_RE.findall(d))
        work = nxt
        depth += 1
    return seen, items


def markers(items, htypes):
    """{marker: [count, set of origins]}"""
    found = {}

    def add(w, org):
        e = found.setdefault(w, [0, set()])
        e[0] += 1
        e[1].add(org)

    for org, text in items:
        for pat in MARKER_PATTERNS:
            for m in pat.finditer(text):
                if m.group(0) not in MARKER_SKIP:
                    add(m.group(0), org)
        for w in IDENT_RE.findall(text):
            if w in htypes:
                add(w, org)
    return found


def cond_lines(raw):
    """Lines inside `#if`/`#ifdef` regions that test __MWERKS__ or FZGX_RETAIL_LAYOUT, one list per region."""
    stack, regions, cur = [], [], []
    for ln in strip_comments(raw).split("\n"):
        m = re.match(r"\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)", ln)
        if m and m.group(1) in ("if", "ifdef", "ifndef"):
            stack.append(bool(re.search(r"__MWERKS__|FZGX_RETAIL_LAYOUT", m.group(2))))
        elif m and m.group(1) == "endif":
            if stack:
                stack.pop()
        elif any(stack) and not (m and m.group(1) in ("else", "elif")):
            cur.append(ln)
            continue
        if not any(stack) and cur:
            regions.append(cur)
            cur = []
    if cur:
        regions.append(cur)
    return regions


def cond_names(raw):
    """Names declared inside `#if`/`#ifdef` regions that test __MWERKS__ or FZGX_RETAIL_LAYOUT."""
    names = set()
    for region in cond_lines(raw):
        for u in top_level("\n".join(region)):
            names.update(decl_names(u))
    return names


def cond_skeletons(raw):
    """The guarded regions with every identifier reduced to I: a statement guard (`size = (size + 7) & ~7u;`)
    is the same guard under another variable name."""
    return {re.sub(r"\s+", "", re.sub(r"\b[A-Za-z_]\w*\b", "I", "\n".join(r))) for r in cond_lines(raw)}


# Type classes by width on the two targets: only a change of class (an address held in a 32-bit
# word, a word read as a halfword...) is a defect; s32/u32 or struct tags are not.
CLASS_MAP = [
    (r"\b(?:unsigned|signed)\s+long\s+long\b|\blong\s+long\b|\b[su]64\b", "T_L"),
    (r"\b(?:unsigned|signed)\s+int\b|\b(?:unsigned|signed)\s+long\b|\blong\b|\bint\b|\b[su]32\b|\bBOOL\b|\bsize_t\b", "T_W"),
    (r"\b(?:unsigned|signed)\s+short\b|\bshort\b|\b[su]16\b", "T_H"),
    (r"\b(?:unsigned|signed)\s+char\b|\bchar\b|\b[su]8\b|\bbool\b", "T_B"),
    (r"\b(?:unsigned|signed)\b", "T_W"),
    (r"\buptr\b|\bsptr\b", "T_A"),
    (r"\bf32\b|\bfloat\b", "T_F"),
    (r"\bf64\b|\bdouble\b", "T_D"),
]
CLASS_RES = [(re.compile(p), c) for p, c in CLASS_MAP]
QUAL_RE = re.compile(r"\b(?:const|extern|static|volatile|register|[A-Z]+_SHARED)\b")
TAG_RE = re.compile(r"\b(?:struct|union|enum)\s+")
PTR_RE = re.compile(r"\b\w+\s*\*+")
FIELDNAME_RE = re.compile(r"\b(?:unk|pad|arr)_[0-9A-Fa-f]+\b")


_TDEFS = {}     # simple typedefs of the unit being compared (host view): {name: type text}
TYPEDEF_RE = re.compile(r"typedef\s+([^;{}()]*?)\s*\b(\w+)\s*;$")


def collect_typedefs(*indexes):
    """Simple scalar/pointer typedefs (`typedef const char *FontText;`) declared in the given {name: [text]} indexes."""
    out = {}
    for idx in indexes:
        for name, decls in (idx or {}).items():
            for d in decls:
                m = TYPEDEF_RE.fullmatch(d.strip())
                if m and m.group(2) == name and m.group(1) and not re.search(r"\b(struct|union|enum)\b\s*\w*\s*$", m.group(1)):
                    out[name] = m.group(1)
    return out


def subst_typedefs(text):
    for _ in range(3):
        new = IDENT_RE.sub(lambda w: _TDEFS.get(w.group(0), w.group(0)), text)
        if new == text:
            break
        text = new
    return text


def classify(text):
    t = QUAL_RE.sub(" ", subst_typedefs(text))
    for rx, c in CLASS_RES:
        t = rx.sub(c, t)
    t = TAG_RE.sub("", t)
    t = PTR_RE.sub("T_P ", t)
    return norm(t)


def coarse(text):
    """Calls pass or return the same register for small integers and for address-sized values."""
    return re.sub(r"\bT_[WHB]\b", "T_I", re.sub(r"\bT_[PA]\b", "T_8", text))


def struct_fields(decl):
    """{field name: class text} of a `typedef struct {...} X;` body, or None."""
    if "{" not in decl or not re.match(r"typedef\s+(?:struct|union)\b", decl):
        return None
    body = decl[decl.index("{") + 1:decl.rindex("}")]
    fields, depth, cur = {}, 0, []
    for ch in body:
        if ch == "{":
            depth += 1
        elif ch == "}":
            depth -= 1
        if ch == ";" and depth == 0:
            m = re.match(r"(.*?)(\w+)\s*((?:\[[^\]]*\]\s*)*)$", "".join(cur).strip(), re.S)
            if m and "(" not in m.group(1):
                fields[m.group(2)] = classify(m.group(1)) + m.group(3).replace(" ", "")
            cur = []
        else:
            cur.append(ch)
    return fields


def proto_classes(decl):
    """Class text of a function prototype (return type and parameter types, names dropped), or None."""
    if decl.startswith("#") or decl.startswith("typedef") or "{" in decl:
        return None
    m = re.match(r"(.*?)\b(\w+)\s*\((.*)\)\s*;?$", decl, re.S)
    if not m or "=" in m.group(1) or "(*" in m.group(1):
        return None
    params = []
    for p in m.group(3).split(","):
        toks = classify(p).split()
        if len(toks) >= 2 and toks[-1] not in ("T_P",) and not toks[-1].startswith(("T_", "*")) and toks[-2] != "struct":
            toks = toks[:-1]
        params.append(" ".join(toks))
    ret = classify(m.group(1)).replace("extern ", "")
    return coarse(ret) + "(" + ",".join(coarse(p) for p in params) + ")"


FORWARD_RE = re.compile(r"typedef (?:struct |union |enum )?(\w+) (\w+);")
# `#define lbl_1_bss_X hdr_bss_X` and the per-function scaffolding aliases: the unit renames an object so that
# it can include a header declaring the same name; the macro says nothing about the object's type
RENAME_RE = re.compile(r"#\s*define\s+(?:lbl|fn)_\w+\s+[A-Za-z_]\w*")
MACRO_RE = re.compile(r"#\s*define\s+\w+\(")


DEFVIEW_RE = re.compile(r"#\s*define\s+(\w+)\s+(\(.*\))$")


def view_as_decl(text):
    """`#define N (*(T (*)[a][b])&N)` -> `T N[a][b];`: the typed view a USA unit puts over an untyped object is
    the declaration of that object with that type."""
    m = DEFVIEW_RE.match(text)
    v = VIEW_RE.match(m.group(2)) if m else None
    if not v or v.group(4) != m.group(1):
        return text
    return f"{v.group(1)} {m.group(1)}{v.group(2) or ''};" if not v.group(3) else f"{v.group(1)} *{m.group(1)};"


def decl_class(text):
    """Type class of a plain declaration or macro: initialisers do not count (a definition and the extern of
    it agree), nor do the parentheses of an object-like or function-like macro body."""
    if MACRO_RE.match(text):
        return re.sub(r"(T_P)+", "T_P", re.sub(r"[()\s]", "", classify(text)))
    return classify(text.split("=")[0].rstrip("; \n"))


LIBC_RETURN = {"strcpy", "strncpy", "strcat", "strncat", "memcpy", "memmove", "memset", "sprintf", "strtok"}
OBJECT_MACRO_RE = re.compile(r"#\s*define\s+(\w+)\s+(.*)$", re.S)


def expand_macros(text, defs, depth=4):
    """Expand the object-like macros `defs` ({name: body}) in text, as the host preprocessor would."""
    m = OBJECT_MACRO_RE.match(text.strip())
    if m:                                           # a #define compares by its body
        text = m.group(2)
    for _ in range(depth):
        new = IDENT_RE.sub(lambda w: defs.get(w.group(0), w.group(0)), text)
        if new == text:
            break
        text = new
    return norm(text)


def proto_split(cls):
    """'RET(params)' -> (RET, [params])"""
    ret, _, rest = cls.partition("(")
    return ret.strip(), [p.strip() for p in rest.rstrip(")").split(",")] if rest.rstrip(")") else []


def result_discarded(body, name):
    """True when every call of `name` in the function text is an expression statement (its result is dropped)."""
    calls = [m for m in re.finditer(r"\b%s\s*\(" % re.escape(name), body)]
    if not calls:
        return False
    for m in calls:
        before = body[:m.start()].rstrip()
        if before and before[-1] not in ";{}" and not before.endswith("else"):
            return False
    return True


def harmless_reason(kind, name, a, b, pa, pb, udefs, rdefs, rbody=""):
    """Why a MEDIUM row needs no reading (a string), or None."""
    if expand_macros(a, udefs) == expand_macros(b, rdefs):
        return "identical after macro expansion"
    if kind == "proto-differs" and pa and pb:
        ra, xa = proto_split(pa)
        rb, xb = proto_split(pb)
        if xa == xb:
            if name in LIBC_RETURN:
                return "libc function: the prototype with or without its return value calls the same code"
            if rb == "void" and ra != "void":
                return "regional prototype drops a return value the USA twin has: the caller never reads it"
            if ra == "void" and rb != "void" and result_discarded(rbody, name):
                return "regional prototype declares a result the USA twin lacks, but every call discards it"
    return None


def initialiser_count(decl):
    """(elements, all braced) of the initialiser `= {...}` of a declaration; None without one, or with designators."""
    m = re.search(r"=\s*\{(.*)\}\s*;?\s*$", decl, re.S)
    if not m:
        return None
    body = re.sub(r"\"(?:\\.|[^\"\\])*\"|'(?:\\.|[^'\\])*'", "0", m.group(1))
    depth, items, cur = 0, [], ""
    for c in body:
        depth += c in "{([" 
        depth -= c in "})]"
        if c == "," and not depth:
            items.append(cur)
            cur = ""
        else:
            cur += c
    items = [x.strip() for x in items + [cur] if x.strip()]
    if any(x.startswith(("[", ".")) for x in items):
        return None
    return len(items), all(x.startswith("{") for x in items)


def same_length(a, b, ca, cb):
    """Is the only difference `[]` with an initialiser on one side against the `[N]` that initialiser has on the other?"""
    for open_text, open_cls, sized_cls in ((a, ca, cb), (b, cb, ca)):
        m = re.search(r"\[(\d+)\]", sized_cls)
        if not m or open_cls != sized_cls[:m.start()] + "[]" + sized_cls[m.end():]:
            continue
        counted = initialiser_count(open_text)
        if not counted or counted[0] != int(m.group(1)):
            return False
        base = open_cls.split()[0]
        # elided braces of a record array make the count the number of members, not of elements
        return counted[1] or "*" in open_cls or base.endswith("_P") or base in PRIMITIVES or base in ("char", "int", "short", "long", "float", "double")
    return False


def type_rows(name, a_list, b_list, udefs=None, rdefs=None, rbody=""):
    """MEDIUM rows for one identifier declared on both sides: (kind, item, detail, usa text, regional text, why)."""
    # `typedef struct X X;` only forwards the record: the body is the other declaration of the name
    a_list = [d for d in a_list if not (FORWARD_RE.fullmatch(d) and FORWARD_RE.fullmatch(d).group(1) == name)
              and not RENAME_RE.fullmatch(d)]
    b_list = [d for d in b_list if not (FORWARD_RE.fullmatch(d) and FORWARD_RE.fullmatch(d).group(1) == name)
              and not RENAME_RE.fullmatch(d)]
    out = []
    for a in a_list:
        fa = struct_fields(a)
        pa = proto_classes(a)
        for b in b_list:
            if fa is not None and (fb := struct_fields(b)) is not None:
                for f in sorted(set(fa) & set(fb)):
                    if expand_macros(fa[f], udefs or {}) == expand_macros(fb[f], rdefs or {}):
                        continue                    # an array size written as a macro on one side
                    if fa[f] != fb[f] and not FIELDNAME_RE.fullmatch(f) or fa[f] != fb[f] and fa[f].split("[")[0] != fb[f].split("[")[0]:
                        out.append(("field-type", f"{name}.{f}", f"USA `{fa[f]}` vs regional `{fb[f]}`", a, b, None))
            elif pa is not None and (pb := proto_classes(b)) is not None:
                if pa != pb:
                    out.append(("proto-differs", name, f"USA `{pa}` vs regional `{pb}`", a, b,
                                harmless_reason("proto-differs", name, a, b, pa, pb, udefs or {}, rdefs or {}, rbody)))
            elif fa is None and pa is None and struct_fields(b) is None and proto_classes(b) is None:
                ca, cb = decl_class(view_as_decl(a)), decl_class(view_as_decl(b))
                if ca != cb and not same_length(a, b, ca, cb):
                    out.append(("type-differs", name, f"USA `{ca[:200]}` vs regional `{cb[:200]}`", a, b,
                                harmless_reason("type-differs", name, a, b, None, None, udefs or {}, rdefs or {})))
    seen, uniq = set(), []
    for r in out:
        if r[:2] not in seen:
            seen.add(r[:2])
            uniq.append(r)
    return uniq


def via(origins):
    o = sorted(origins)
    return "body" if o == ["body"] else ", ".join(x.replace("file:", "prologue ").replace("block:", "block ") for x in o[:3])


VIEW_RE = re.compile(r"\(\*\(\s*([\w\s]+?)\s*(?:\(\*\)((?:\s*\[[^\]]*\])*)|(\*))\s*\)\s*&\s*(\w+)\s*\)$")


def view_is_decl(alias, name, decls):
    """True when the USA header macro is a typed view `(*(T (*)[N])&name)` and the regional unit declares
    `name` with that very type (an extern of the typed object instead of a view of the retail object)."""
    m = VIEW_RE.match(alias.strip())
    if not m or m.group(4) != name:
        return False
    want = (classify(m.group(1) + (" *" if m.group(3) else "")), re.sub(r"\s+", "", m.group(2) or ""))
    for d in decls:
        head = d.split("=")[0]
        dims = "".join(re.findall(r"\[[^\]]*\]", head))
        flat = re.sub(r"\[[^\]]*\]", "", head).rstrip("; ")
        flat = re.sub(r"\b%s\b" % re.escape(name), " ", flat)
        if (classify(flat), dims.replace(" ", "")) == want:
            return True
    return False


def helper_candidates(usa_b, reg_tf, reg_b, htypes):
    """{name: (text, {marker: count}, guarded)} of the functions the USA block defines besides its own that bear a host adaptation (a marker, a
    header type, or a definition under a `__MWERKS__` / `FZGX_RETAIL_LAYOUT` guard) and that the regional copy neither defines (block, prologue,
    any arm of a conditional) nor declares. A regional block that is empty and has no definition anywhere is not compared (nothing to miss)."""
    if usa_b.in_prologue or (not reg_b.in_prologue and not reg_b.body):
        return {}
    guarded = cond_names(usa_b.raw)
    present = {unit_name(u) for u in reg_b.body} | reg_tf.all_def_names() | set(reg_b.decls) | set(reg_tf.index) | set(reg_tf.host_defs())
    out = {}
    for u in usa_b.body:
        nm = unit_name(u)
        if nm == usa_b.name or not nm or nm in present:
            continue
        mk = {k: v[0] for k, v in markers([("body", u)], htypes).items()}
        # a host adaptation: a FZGX_/GCMF_/CHECK_ helper or uptr/sptr (not a header type, not the per-function copies of the MWCC layout
        # scaffolding, whose names differ in every file), or a guard
        host = {k for k in mk if any(q.fullmatch(k) for q in MARKER_PATTERNS) and "__fzgx_" not in k}
        if host or nm in guarded:
            out[nm] = (u, {k: c for k, c in mk.items() if k in host or k in htypes}, nm in guarded)
    return out


def has_definition(text, name):
    """True when `text` holds a function definition of `name` (also one written after an `FZGX_SC` line), K&R included."""
    s = strip_comments(text)
    for m in re.finditer(r"\b%s\s*\(" % re.escape(name), s):
        d, i = 1, m.end()
        while i < len(s) and d:
            d += (s[i] == "(") - (s[i] == ")")
            i += 1
        j = i
        while j < len(s) and s[j] in " \t\r\n":
            j += 1
        if j < len(s) and s[j] == "{":
            return True
        if j < len(s) and s[j] not in ";,=)":      # K&R parameter declarations up to the `{`
            k = s.find("{", j)
            e = s.find("}", j)
            sc = s.find(";", j)
            if k >= 0 and (e < 0 or k < e) and 0 <= sc < k and not re.search(r"[=(]", s[j:sc]):
                return True
    return False


def compare(usa_tf, usa_b, reg_tf, reg_b, htypes, hdr=None, root=None, rextra=None):
    rows = []
    if not reg_b.in_prologue and not reg_b.body and not has_definition(reg_tf.pro, reg_b.name):
        return rows    # no definition anywhere in the regional file, not even one `FZGX_SC`-prefixed (r830): nothing to compare
    udecl, uitems = closure(usa_tf, usa_b)
    rdecl, ritems = closure(reg_tf, reg_b)
    # The regional side as the marker DEFICITS see it (r830): the helpers its prologue defines for the function (a `static` host adapter
    # above it) count as part of it, as the USA block writes its own helpers inside the block. Everything else (marker-extra, the type rows,
    # the alias rows) keeps reading the function and its declarations only: no key of an older run changes but the deficits that vanish.
    _, ritems_h = closure(reg_tf, reg_b, helpers=True)
    # markers the regional copy reaches through the headers it includes (types, macros, objects)
    _, ritems_x = closure(reg_tf, reg_b, extra=rextra, helpers=True) if rextra else (None, ritems_h)
    if hdr is not None:
        udef = visible_defines(hdr, usa_tf, usa_b.name, root)
        rdef = visible_defines(hdr, reg_tf, reg_b.name, root)
        # a name the regional body uses that the USA twin sees as a header alias of another object
        # (retail objects folded into one host object) but the regional unit does not include that header
        used = {w for _, t in ritems for w in IDENT_RE.findall(t)} & {w for _, t in uitems for w in IDENT_RE.findall(t)}
        for w in sorted(used):
            alias = udef.get(w)
            if alias and w not in rdef and not w.startswith("FZGX_") and w != alias \
                    and re.search(r"[A-Za-z_]\w*", alias) and re.search(r"[.&*\[>]|->", alias) \
                    and not view_is_decl(alias, w, rdecl.get(w, [])):
                rows.append(("HIGH", "alias-missing", w,
                             f"USA header macro `{alias[:90]}`; regional unit does not see it"
                             + (f" (declares `{' | '.join(rdecl[w])[:80]}`)" if w in rdecl else ""),
                             {"usa": [f"header macro: #define {w} {alias}"],
                              "regional": [f"declares: {d}" for d in rdecl.get(w, [])] or ["(nothing: the name is not declared)"]}))
    um, rm = markers(uitems, htypes), markers(ritems, htypes)
    rmh = markers(ritems_h, htypes)
    rmx = markers(ritems_x, htypes)
    ub = markers([i for i in uitems if i[0] == "body"], htypes)
    rb = markers([i for i in ritems_h if i[0] == "body"], htypes)
    # helper-missing: a helper of the USA block that the regional file lacks and that carries a deficit (or a host guard). The marker rows that
    # such helpers alone cause are left out below: the helper's row names them.
    sub = {}
    for nm, (text, mk, guarded) in sorted(helper_candidates(usa_b, reg_tf, reg_b, htypes).items()):
        if guarded or any(um.get(k, [0])[0] > rmh.get(k, [0])[0] for k in mk if k not in htypes):
            rows.append(("HIGH", "helper-missing", nm,
                         f"USA block defines the host helper `{nm}` ({'guarded, ' if guarded else ''}markers "
                         f"{', '.join(sorted(mk)[:6]) or '(none)'}); the regional file defines it nowhere",
                         {"usa": [f"block helper: {text}"],
                          "regional": [f"(`{nm}` is neither defined nor declared in the regional block or prologue)"]}))
            for k, c in mk.items():
                sub[k] = sub.get(k, 0) + c

    def header_covers(k, n):
        """The deficit sits in declarations (not in the function body) and the headers the regional unit
        includes carry as many of the marker as the USA twin writes out."""
        return k in rmx and n <= rmx[k][0] and ub.get(k, [0])[0] <= rb.get(k, [0])[0]

    def marker_evidence(k, items, other_decl):
        """The texts that carry marker k on one side, and what the other side declares (itself or through the
        headers it includes) for the names they declare."""
        hits = [(o, x) for o, x in items if re.search(r"\b%s\b" % re.escape(k), x)]
        names = []
        for _, x in hits:
            names.extend(decl_names(x))
        reg = []
        for nm in dict.fromkeys(names):
            decls = other_decl.get(nm) or (rextra or {}).get(nm)
            reg.extend(f"{nm}: {d}" for d in decls) if decls else reg.append(f"{nm}: (not declared on this side)")
        return [f"{o}: {x}" for o, x in hits], reg

    for k in sorted(um):
        n, org = um[k]
        have = rmh[k][0] if k in rmh else 0
        if k not in rmh:
            if not header_covers(k, n) and n - sub.get(k, 0) > 0:
                ue, re_ = marker_evidence(k, uitems, rdecl)
                rows.append(("HIGH", "marker-missing", k, f"x{n} in USA (via {via(org)}), absent in regional",
                             {"usa": ue, "regional": re_ + [f"regional markers incl. headers: {sorted(rmx)[:12]}"]}))
        elif n > have and (k.startswith(("FZGX_", "GCMF_", "LAYOUT_", "CHECK_")) or k in ("uptr", "sptr")):
            if not header_covers(k, n) and n - sub.get(k, 0) > have:
                ue, re_ = marker_evidence(k, uitems, rdecl)
                rows.append(("HIGH", "marker-fewer", k, f"USA {n}x (via {via(org)}), regional {have}x",
                             {"usa": ue, "regional": [x for _, x in ritems_h if re.search(r"\b%s\b" % re.escape(k), x)]}))
    rpro = reg_tf.pro_context(reg_b.name) if reg_b.in_prologue else reg_tf.pro
    lost = cond_names(usa_b.raw) - cond_names(reg_b.raw) - cond_names(rpro)
    if not reg_b.in_prologue and not reg_b.body:
        lost = set()    # no definition in the regional file at all: the USA unit's text is the function there (r820)
    if lost and cond_skeletons(usa_b.raw) <= cond_skeletons(reg_b.raw) | cond_skeletons(rpro):
        lost = set()
    if lost:
        rows.append(("HIGH", "host-conditional", "#if __MWERKS__/FZGX_RETAIL_LAYOUT",
                     "USA guards " + ", ".join(sorted(lost)[:6]) + " in the block; regional has no such guard",
                     {"usa": [f"guarded region declares: {', '.join(sorted(lost))}"],
                      "regional": [f"guarded names: {', '.join(sorted(cond_names(reg_b.raw))) or '(none)'}"]}))
    for k in sorted(rm):
        if k not in um:
            rows.append(("LOW", "marker-extra", k, f"x{rm[k][0]} (via {via(rm[k][1])}) in regional only",
                         {"usa": [], "regional": [x for _, x in ritems if re.search(r"\b%s\b" % re.escape(k), x)]}))
    udefs = visible_defines(hdr, usa_tf, usa_b.name, root) if hdr is not None else {}
    rdefs = visible_defines(hdr, reg_tf, reg_b.name, root) if hdr is not None else {}
    global _TDEFS
    _TDEFS = collect_typedefs(usa_tf.index, usa_b.decls, reg_tf.index, reg_b.decls, rextra)
    rbody = "\n".join(reg_b.body)
    for name in sorted(set(udecl) & set(rdecl)):
        for kind, item, detail, a, b, why in type_rows(name, udecl[name], rdecl[name], udefs, rdefs, rbody):
            rows.append(("MEDIUM", kind, item, detail, {"usa": [a], "regional": [b], "why": why}))
    return rows


# ---------------------------------------------------------------- driver

def is_regional(rel):
    return rel.endswith("_regional.c") or "/regional/" in rel


def versions_of(rel, root=None):
    """The non-USA versions that build a regional copy (config/GFZE01/regional_fragments.json); by its name when unlisted."""
    path = (root or ROOT) / "config/GFZE01/regional_fragments.json"
    if path not in FRAGMENTS:
        table = {}
        for e in (json.loads(path.read_text()) if path.is_file() else []):
            for k in ("source", "tu"):
                if e.get(k):
                    table.setdefault("src/" + e[k], set()).update(e.get("matching_for") or VERSIONS)
        FRAGMENTS[path] = table
    found = sorted(FRAGMENTS[path].get(rel, set()) - {"GFZE01"}, key=VERSIONS.get)
    return found or ["GFZJ01" if re.search(r"_jp(?:\w*)\.c$", rel) else "GFZP01"]


FRAGMENTS = {}


def usa_index(tree, version="GFZE01"):
    idx = {}
    for p in tree.files("src", ".c"):
        s = tree.rel(p)
        if is_regional(s):
            continue
        text = tree.read(p)
        if "fzgx:begin" not in text:
            continue
        tf = TuFile(s, text, version, tree.root)
        for nm in tf.raw:
            idx.setdefault(nm, []).append(tf)
    return idx


def pick_twin(twins, regional):
    """The USA file of the same module (and of the closest name) when a block name is defined in several."""
    here = str(Path(regional).parent).replace("/regional", "")
    same = [t for t in twins if str(Path(t.path).parent) == here] or twins
    stem = Path(regional).name.replace("_regional", "")
    return next((t for t in same if Path(t.path).name == stem), same[0])


def run(args):
    tree = Tree(args.rev)
    htypes = header_types(tree)
    usa = {}                                   # version -> {block name: USA files as that version builds them}
    hdr = Headers(tree)
    results = []
    for p in tree.files("src/rel", ".c"):
        rel = tree.rel(p)
        if not is_regional(rel) or (args.only and args.only not in rel):
            continue
        text = tree.read(p)
        seen = set()
        for version in versions_of(rel, tree.root):
            if version not in usa:
                usa[version] = usa_index(tree, version)
            for r in compare_file(tree, hdr, htypes, usa[version], rel, TuFile(rel, text, version, tree.root)):
                key = (r["function"], r["kind"], r["item"])
                if key not in seen:
                    seen.add(key)
                    results.append(r)
    for expr in sorted(UNEVALUATED):
        print(f"twin_audit: condition not evaluated (its arm is taken): #if {expr}", file=sys.stderr)
    if tree.tmp:
        tree.tmp.cleanup()
    return results


def compare_file(tree, hdr, htypes, usa, rel, reg):
    """The rows of one regional file against the USA blocks of the same version."""
    results = []
    for nm in reg.raw:
        rb = reg.block(nm)
        twins = usa.get(nm)
        if not twins:
            results.append({"file": rel, "function": nm, "level": "INFO", "kind": "no-twin",
                            "item": "", "detail": "no USA block of that name"})
            continue
        tf = pick_twin(twins, rel)
        rtext = reg.raw[nm] + ("" if nm in reg.noprologue else "\n" + reg.pro)
        rextra = hdr.decls(rtext, tree.root / rel)
        for lvl, kind, item, detail, ev in compare(tf, tf.block(nm), reg, rb, htypes, hdr, tree.root, rextra):
            r = {"file": rel, "function": nm, "twin": tf.path, "level": lvl,
                 "kind": kind, "item": item, "detail": detail, "ev": ev}
            if ev.get("why"):
                r.update(rank="auto-harmless", why=ev["why"], level="LOW")
            results.append(r)
    return results


TRIAGE_FILE = Path(__file__).with_name("twin_triage.json")


def load_triage(path):
    """The cleared row families of twin_triage.json (a missing default file is an empty list)."""
    p = Path(path)
    if not p.is_file():
        if path != str(TRIAGE_FILE):
            sys.exit(f"twin_audit: no triage file {path}")
        return []
    entries = json.loads(p.read_text())
    for e in entries:
        if not e.get("why"):
            sys.exit(f"twin_audit: triage entry without a reason: {e}")
        if not (e.get("file") and e.get("kind")):
            sys.exit(f"twin_audit: triage entry needs file and kind: {e}")
    return entries


def triage_match(e, r):
    def same(field):
        if field in e and e[field] != r[field]:
            return False
        rx = e.get(field + "_re")
        return rx is None or re.fullmatch(rx, r[field]) is not None

    return e["file"] == r["file"] and e["kind"] == r["kind"] and same("function") and same("item")


def apply_triage(rows, entries):
    for r in rows:
        if r.get("rank"):
            continue
        for e in entries:
            if triage_match(e, r):
                r.update(rank="triaged-harmless", why=e["why"], level="LOW")
                break
    return rows


def check_triage(rows, entries):
    """--check-triage: the entries of the triage file against the rows of this run (before any triage is applied).
    DEAD (exit 1): an entry that matches no row, or an alternative of a `function_re`/`item_re` (`fn_1_A7(77DC|854)`) that no row
    needs: the row it was written for is not cleared (a typo) or is gone. WARN: an entry whose every row is already ranked by the
    rules above (it clears nothing), a BROAD entry (neither function nor item narrows it, or 8 functions and more)."""
    import triagecheck
    dead, warn = [], []
    for i, e in enumerate(entries):
        tag = f'twin_triage[{i}] {e["file"].rsplit("/", 1)[-1]} {e["kind"]}'
        hit = [r for r in rows if triage_match(e, r)]
        if not hit:
            dead.append(f"{tag}: matches no row of the audit ({json.dumps({k: v for k, v in e.items() if k not in ('why', 'file', 'kind')})})")
            continue
        for fld in ("function", "item"):
            rx = e.get(fld + "_re")
            if rx is None:
                continue
            rest = {k: v for k, v in e.items() if k != fld + "_re"}
            pool = [r for r in rows if triage_match(rest, r)]
            for a in triagecheck.alternatives(rx):
                if not any(re.fullmatch(a, r[fld]) for r in pool):
                    dead.append(f"{tag}: {fld}_re alternative {a!r} matches no row (typo in {rx!r}?)")
        if all(r.get("rank") for r in hit):
            warn.append(f"{tag}: every row it matches is already ranked {sorted({r['rank'] for r in hit})} (it clears nothing)")
        funcs = {r["function"] for r in hit}
        if not any(k in e for k in ("function", "function_re", "item", "item_re")):
            warn.append(f"{tag}: BROAD: no function or item (clears all {len(hit)} row(s) of the file/kind, {len(funcs)} function(s))")
        elif "function" not in e and "function_re" not in e and len(funcs) >= 8:
            warn.append(f"{tag}: BROAD: no function, {len(funcs)} functions")
    for x in dead:
        print("DEAD " + x)
    for x in warn:
        print("WARN " + x)
    print(f"twin_audit: --check-triage: {len(entries)} entries, {len(dead)} dead, {len(warn)} warning(s)")
    return 1 if dead else 0


def explain_match(key, r):
    """KEY: an auditall key (`twin|T-kind|file|function|item`, or a prefix) or FILE:FUNCTION[:KIND[:ITEM]]."""
    if "|" in key:
        parts = key.split("|")
        if parts[0] == "twin":
            parts = parts[1:]
        parts[0] = parts[0].removeprefix("T-")
        want = dict(zip(("kind", "file", "function", "item"), parts))
    else:
        parts = key.split(":")
        want = dict(zip(("file", "function", "kind", "item"), parts))
    for f, v in want.items():
        if not v:
            continue
        if f == "file":
            if v not in r["file"]:
                return False
        elif f == "item":
            if v not in r["item"]:
                return False
        elif r[f] != v:
            return False
    return True


def explain(rows, key):
    hit = [r for r in rows if explain_match(key, r)]
    if not hit:
        print(f"twin_audit: no row matches {key!r}")
        return 1
    for r in hit:
        print(f'== {r["level"]}{" " + r["rank"] if r.get("rank") else ""} {r["file"]} {r["function"]} [{r["kind"]}] {r["item"]}')
        print(f'   twin: {r["twin"]}')
        print(f'   {r["detail"]}')
        if r.get("why"):
            print(f'   {r["rank"]}: {r["why"]}')
        ev = r.get("ev") or {}
        for side in ("usa", "regional"):
            print(f"   -- {side}:")
            for x in ev.get(side) or ["(nothing)"]:
                print("      " + norm(x)[:400])
    return 0


def selftest():
    """The version conditionals: a mini tree with one USA file and its PAL and JP copies."""
    global ROOT
    head = ('#include "version.h"\n#include "t.h"\nextern u32 lbl[2];\nvoid use(u32 v);\n'
            # r940: macros a #if names: the shapes of interview.c (IV_JP) and of the *_pal63w fragments (FZGX_IN)
            "#if defined(__MWERKS__) && VERSION == VERSION_JPN\n#define IV_JP 1\n#else\n#define IV_JP 0\n#endif\n"
            "#ifndef T_LO\n#define T_LO 1\n#define T_HI 0\n#endif\n#define T_IN(i) ((i) >= T_LO && (i) <= T_HI)\n")

    def block(name, body):
        return f"/* fzgx:begin {name} */\nvoid {name}(void) {{\n{body}}}\n/* fzgx:end {name} */\n"

    plain = "    use(lbl[0]);\n"
    host = "    use(FZGX_BE32_LOAD(lbl));\n"
    cases = {  # name: (USA body, rows expected for the PAL copy, rows expected for the JP copy)
        "jp_arm_marker": ("#if VERSION == VERSION_JPN\n" + host + "#else\n" + plain + "#endif\n", False, True),
        "usa_arm_marker": ("#if VERSION == VERSION_JPN\n" + plain + "#else\n" + host + "#endif\n", True, False),
        "not_jp_marker": ("#ifndef VERSION_GFZJ01\n" + host + "#else\n" + plain + "#endif\n", True, False),
        "jp_mwcc_block": ("#if VERSION == VERSION_JPN && defined(__MWERKS__)\n    use(1);\n#else\n" + plain + "#endif\n", False, True),   # JP has a real compiler split there: the copy lacks it
        "plain_marker": (host, True, True),
    }
    # r940: the value of a name in a #if. A marker in the arm the host compiles gives a row for both copies, in the dead arm none.
    for name, cond, live in (("macro_false", "IV_JP", False), ("macro_not", "!IV_JP", True), ("macro_unknown", "NOT_DEFINED_ANYWHERE", False),
                             ("macro_header_zero", "T_HI_IDX == 0", False), ("macro_header_one", "T_HI_IDX == 1", True),
                             ("macro_call_false", "T_IN(3)", False), ("macro_call_not", "!T_IN(3)", True), ("macro_call_unknown", "NO_SUCH(3)", False),
                             ("macro_big_endian", "__BYTE_ORDER__ == __ORDER_BIG_ENDIAN__", False), ("macro_lp64", "__SIZEOF_POINTER__ == 8", True),
                             ("macro_suffix", "0x10u == 16UL", True)):
        cases[name] = (f"#if {cond}\n" + host + "#else\n" + plain + "#endif\n", live, live)
    # declarations: an array size written as a macro, or left to the initialiser, is the same type when the count is the same
    usa_decls = ("#define LANGS 5\ntypedef struct { u8 m[LANGS][3]; } DimSame;\ntypedef struct { u8 m[LANGS][3]; } DimOther;\n"
                 "typedef struct { s32 a, b; } Pair;\nPair lenSame[] = { {1, 2}, {3, 4}, {5, 6} };\nPair lenOther[] = { {1, 2}, {3, 4} };\n"
                 "Pair lenFlat[] = { 1, 2, 3, 4, 5, 6 };\nchar *lenStr[] = { \"a,b\", \"c\", };\n"
                 "sptr marked[1];\nvoid *viaInc[1] = {\n#include \"t.inc\"\n};\n")
    reg_decls = ("typedef struct { u8 m[5][3]; } DimSame;\ntypedef struct { u8 m[6][3]; } DimOther;\ntypedef struct { s32 a, b; } Pair;\n"
                 "extern Pair lenSame[3];\nextern Pair lenOther[3];\nextern Pair lenFlat[6];\nextern char *lenStr[2];\n"
                 "s32 marked[1];\nvoid *viaInc[1] = {marked};\n")
    decls = {"DimSame": ("    use(sizeof(DimSame));\n", False), "DimOther": ("    use(sizeof(DimOther));\n", True),
             "lenSame": ("    use(lenSame[0].a);\n", False), "lenOther": ("    use(lenOther[0].a);\n", True),
             "lenFlat": ("    use(lenFlat[0].a);\n", True),   # braces elided: the count says nothing
             "lenStr": ("    use(*lenStr[0]);\n", False),
             # r930: a table whose initialiser is an included .inc still reaches the arrays it names
             "viaInc": ("    use((u32)viaInc[0]);\n", True)}
    saved, bad = ROOT, []
    with tempfile.TemporaryDirectory(prefix="twin_selftest_") as tmp:
        ROOT = Path(tmp)
        try:
            (ROOT / "src/rel/m").mkdir(parents=True)
            (ROOT / "include").mkdir()
            (ROOT / "config/GFZE01").mkdir(parents=True)
            (ROOT / "include/version.h").write_text("#define VERSION_USA 0\n#define VERSION_PAL 1\n#define VERSION_JPN 2\n")
            (ROOT / "include/t.inc").write_text("    marked,\n")
            (ROOT / "include/t.h").write_text("#ifndef T_H\n#define T_H\n#ifdef __MWERKS__\n#define T_HI_IDX 0\n#else\n#define T_HI_IDX 1\n#endif\n#endif\n")
            # a regional copy whose function sits in the prologue, after a body whose braces differ between the arms
            # r930: a closing brace in both compiler arms leaves a stray `}` that truncates the next raw definition
            stray = ("void two_tails(void) {\n    use(1);\n#ifdef __MWERKS__\n}\n#endif\n#ifndef __MWERKS__\n}\n#endif\n"
                     "void after_stray(void) {\n    int local;\n" + host + "}\n/* fzgx:begin after_stray */\n/* fzgx:end after_stray */\n")
            unbalanced = ("void first(void) {\n#ifndef __MWERKS__\n    if (lbl[0]) {\n#endif\n#ifdef __MWERKS__\n    if (lbl[1]) {\n#endif\n"
                          "    }\n}\nvoid swallowed(void) {\n" + host + "}\n/* fzgx:begin swallowed */\n/* fzgx:end swallowed */\n"
                          # r930: a macro with `=` between a storage macro and the head made the splitter read the head as an initialiser
                          "FZGX_SC\n#define SHIFT_X (lbl[0] == 2 ? 1 : 2)\nvoid after_macro(void) {\n" + host + "}\n/* fzgx:begin after_macro */\n/* fzgx:end after_macro */\n")
            (ROOT / "src/rel/m/a.c").write_text(head + "".join(block(n, c[0]) for n, c in cases.items()) + block("swallowed", host) + block("after_macro", host) + block("after_stray", "    int local;\n" + host))
            for f in ("a_pal_regional.c", "a_jp_regional.c"):
                (ROOT / "src/rel/m" / f).write_text(head + reg_decls + stray + unbalanced + "".join(block(n, plain) for n in cases)
                                                   + "".join(block("use_" + n, d[0]) for n, d in decls.items()))
            (ROOT / "src/rel/m/a.c").write_text((ROOT / "src/rel/m/a.c").read_text() + usa_decls + "".join(block("use_" + n, d[0]) for n, d in decls.items()))
            (ROOT / "config/GFZE01/regional_fragments.json").write_text(json.dumps([
                {"source": "rel/m/a_pal_regional.c", "matching_for": ["GFZP01"]},
                {"source": "rel/m/a_jp_regional.c", "matching_for": ["GFZJ01"]}]))
            rows = run(argparse.Namespace(rev=None, only=None))
            # armshadow / verdicts_merge hand host_view a file's text alone: the headers it includes still count
            if "arm_b" in host_view('#include "t.h"\n#if T_HI_IDX == 0\narm_b\n#endif\n'):
                bad.append("host_view alone: a macro of an included header was read as 0")
        finally:
            ROOT = saved
    for name, (_, pal, jp) in cases.items():
        for f, want in (("a_pal_regional.c", pal), ("a_jp_regional.c", jp)):
            got = [r["kind"] for r in rows if r["function"] == name and r["file"].endswith(f) and r["level"] != "INFO"]
            if bool(got) != want:
                bad.append(f"{name} {f}: expected {'a row' if want else 'no row'}, got {got}")
    for name, (_, want) in decls.items():
        got = [f"{r['kind']} {r['item']}" for r in rows if r["function"] == "use_" + name and r["file"].endswith("a_pal_regional.c") and r["level"] != "INFO"]
        if bool(got) != want:
            bad.append(f"{name}: expected {'a row' if want else 'no row'}, got {got}")
    bad += [f"{r['function']} {r['file']}: a definition of the prologue was not seen: {r['kind']} {r['item']}" for r in rows
            if r["function"] in ("swallowed", "after_macro", "after_stray") and r["level"] in ("HIGH", "MEDIUM")]
    for x in bad:
        print("FAIL " + x)
    print(f"twin_audit: --selftest: {len(cases) * 2 + 7 + len(decls)} checks, {len(bad)} failed")
    return 1 if bad else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0],
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--only", help="substring of the regional file path")
    ap.add_argument("--rev", help="audit this git revision instead of the work tree")
    ap.add_argument("--json", help="write rows as JSON")
    ap.add_argument("--md", help="write a Markdown table")
    ap.add_argument("--min", default="medium", choices=sorted(LEVELS), help="lowest level reported (default medium)")
    ap.add_argument("--explain", metavar="KEY", help="show the USA and regional declarations of the rows matching KEY")
    ap.add_argument("--harmless", action="store_true", help="also list the rows ranked auto-/triaged-harmless")
    ap.add_argument("--triage", default=str(TRIAGE_FILE), help="cleared row families (default tools/portable/twin_triage.json)")
    ap.add_argument("--check-triage", action="store_true",
                    help="every triage entry must match a row of this run (and every alternative of its regexes); exit 1 on a dead one")
    ap.add_argument("--selftest", action="store_true", help="check the version conditionals on a mini tree")
    args = ap.parse_args()
    if args.selftest:
        return selftest()
    if args.check_triage:
        if args.only:
            sys.exit("twin_audit: --check-triage needs the whole tree (no --only)")
        return check_triage([r for r in run(args) if r["level"] != "INFO"], load_triage(args.triage))
    allrows = apply_triage([r for r in run(args) if r["level"] != "INFO"], load_triage(args.triage))
    if args.explain:
        return explain(allrows, args.explain)
    ranked = [r for r in allrows if r.get("rank")]
    rows = [r for r in allrows if not r.get("rank") and LEVELS[r["level"].lower()] >= LEVELS[args.min]]
    rows.sort(key=lambda r: (-LEVELS[r["level"].lower()], r["file"], r["function"], r["item"]))
    ranked.sort(key=lambda r: (r["rank"], r["file"], r["function"], r["item"]))
    for r in rows:
        print(f'{r["level"]:6} {r["file"]} {r["function"]} [{r["kind"]}] {r["item"]}: {r["detail"]}')
    if args.harmless:
        for r in ranked:
            print(f'{r["rank"].upper():17} {r["file"]} {r["function"]} [{r["kind"]}] {r["item"]}: {r["why"]}')
    n = {lv: sum(1 for r in rows if r["level"] == lv) for lv in ("HIGH", "MEDIUM", "LOW")}
    funcs = len({(r["file"], r["function"]) for r in rows})
    na = sum(1 for r in ranked if r["rank"] == "auto-harmless")
    print(f'twin_audit: {n["HIGH"]} high, {n["MEDIUM"]} medium, {n["LOW"]} low rows in {funcs} functions '
          f'({na} auto-harmless and {len(ranked) - na} triaged-harmless rows not counted)')
    for r in rows + (ranked if args.json else []):
        pass
    out = [{k: v for k, v in r.items() if k != "ev"} for r in rows]
    if args.json:
        Path(args.json).write_text(json.dumps(out, indent=1))
    if args.md:
        with open(args.md, "w") as f:
            f.write("| level | regional file | function | kind | item | detail |\n|---|---|---|---|---|---|\n")
            for r in out:
                d = r["detail"].replace("|", "\\|")
                f.write(f'| {r["level"]} | {r["file"]} | {r["function"]} | {r["kind"]} | `{r["item"]}` | {d} |\n')
    return 0


if __name__ == "__main__":
    sys.exit(main())
