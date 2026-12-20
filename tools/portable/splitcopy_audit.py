#!/usr/bin/env python3
"""A PRIVATE COPY OF STATE that the real object never sees (class 62, round 12; M-123, M-085, the movie fragment).

One defect, two shapes: the host holds one retail object in TWO C objects, and the code that writes one is not the code that reads the
other. Under MWCC the two are the same bytes (one retail symbol, one TU); outside MWCC they are separate storage, one of them zero or
stale forever. No other audit sees it: each name is defined once and used consistently inside its own function.

  C-alias  (rule A: M-123, M-085)  an address-named scaffolding copy (`fzgx_pool_init_lbl_1_data_2A0C0__fzgx_offset_720`,
           `fzgx_pool_native_lbl_1_data_1DCF0_control`) that the host defines as storage of its own, over bytes that retail names with
           ANOTHER symbol (`lbl_1_data_2A7E0`, `lbl_1_data_1DFA4`) which other code reads or writes. The copy is named after the pool
           base (`lbl_1_data_2A0C0`, `lbl_1_data_1DCF0`) that nobody else names: `scaffold`'s owner scan looks for the base, the real
           object is a piece at an interior address.
  C-twin   (rule B: the movie fragment)  one file-scope name defined in two translation units the port compiles for the same version,
           the live code of the two units split between the copies: `movie_pal64w_regional.c` defines `sBackground`, `sLogo` and
           `sCmdIndex` again, its `fn_5_37C` writes its copy, and `fn_5_1404` / `fn_5_2E00`, which the fragment leaves empty, are the
           USA file's and read the zeroed `movie.c` copies.

The scan is text only (no libclang, no compile). It reads the HOST view of every source: `__MWERKS__` undefined, `FZGX_RETAIL_LAYOUT` 0,
`VERSION_<id>` defined; a condition it cannot evaluate keeps both arms. The arm of an `#ifdef __MWERKS__` pair that the host does not take
is not seen, which is why the fixed texts are silent: the copy became a `#define` over the real object.

RULE A. The file-scope DEFINITIONS (not `extern`, not `const`) whose name carries a retail owner `lbl_<module>_<section>_<ADDR>` and a
place: `__fzgx_offset_<HEX>`, a `_gap_<HEX>` / `_str_<HEX>` suffix (ADDR + HEX), or none (`..._control`: placed between the neighbours of
the same owner whose places are known, the size of the previous neighbour from its type with retail element sizes: `uptr` 4, a pointer 4,
arrays multiplied). The place is looked up in config/GFZE01/<module>/symbols.txt:
  * an explicit place: a retail symbol that STARTS there;
  * a neighbour place: a retail symbol that starts at the end of the previous neighbour, or ends at the start of the next one.
A hit is a row when the copy is used by code (a function body; one level of a local bound to its address is followed:
`CourseState *control = &copy.view; control->course = ...` writes the copy) and the symbol is named by code in some file (any token
`lbl_M_S_ADDR` or `lbl_M_S_ADDR__fzgx_offset_N` inside the symbol). Layout-primer sinks (`.fzgxpool`, `fzgx_*layout`, `fzgx_keep_*`,
`fzgx_fill_*`, `fzgx_prime*`) are no use. A use is `r` (read), `w` (a plain store), `rw` (`+=`, `++`) or `t` (the address leaves: a bare array, `&x`, a local
pointer handed on; a callee may read or write). high = the copy has a certain write (`w`) and the symbol is read (`r` or `t`), or the reverse; med = both are used
and a write is possible on one side (`t` counts) but no certain write meets a read; two copies that nobody writes (read-only tables) are no row. A copy no code uses is no row.

RULE B. Per version (GFZP01, GFZJ01) the compile units are the files `version_manifest.py` lists (`files` + `arm_files`), a split regional
fragment cut the way the build cuts it (`tufile.units_gen_text` per fragment unit), a collapsed `*_regional.c` as the whole file, a whole-file
fragment (`dol/regional/VI_pal42_r*.c`) limited to its `symbols` (ASSUMPTION: linkcheck compiles such a file whole, the port's own selection of the
copy that wins was not read). Two units of DIFFERENT files in one module that define a name, at least one with internal linkage (`static`), not both
`const`, and that either define a same-named function (the fragment overrides the USA file's function) or whose name is a retail symbol `lbl_*`, are
a PAIR. ASSUMPTION (the mechanism the movie report states, not read in the port): the fragment's definition of a function both define is the live
one, the other unit's remaining functions are live. Per side the live readers and writers of the name are counted. high = a side whose live code
reads the name (`r` or `t`) while none of its live code writes it or hands its address on (`w`, `rw`, `t`), and the other side's live code writes its
copy (the reader sees zero forever); med = both sides write (two private states of one retail object). A name only one side uses, or that nothing writes,
is no row. ONE ROW PER PAIR OF FILES (`file` = the fragment, `name` = the other file): the object names, the functions and the versions are the witness
(KEY_RULES strips them from the auditall key, so fixing one object does not change the key).

Not seen: a copy whose name carries no retail address (M-083, `fzgx_pool_init_fzgx_burner_state`: found only by comparing the initialiser
with the retail bytes, `scaffold`'s `placeholder`); an access through a macro defined in a header that names the symbol; a pointer bound to
the copy in another function or two hops away; a symbol the module's symbols.txt does not list; a copy in the PowerPC arm; a twin whose
two units share no function and whose name is no retail symbol (two unrelated TUs may keep a `static` of one name by design).

  python3 tools/portable/splitcopy_audit.py [--json OUT] [--jobs N] [--no-triage] [--all] [--only SUBSTR] [--rule A|B|AB] [FILE.c ...]
  python3 tools/portable/splitcopy_audit.py --self-test       (the three shapes, pre-fix and fixed, inline: exit 1 on a miss)
FILE.c arguments narrow the REPORT to rows that name one of them (the scan is whole-tree: the other half of a row is elsewhere).
Triage (`splitcopy_triage.json`, a list of objects with `why`): a C-alias row is cleared by `file` + `fn` (the copy's name) (+ `cls`); a C-twin row by
`file` + `other` (the other file) + `names` (the row stays cleared only while every object it lists is in `names`: a new name re-opens it).
A cleared row is `info` in auditall. `--json OUT` holds every row with `triaged`; `--no-triage` ignores the file. Read at run time: `tools/fzgx/tufile.py`
(rule B, the fragment units: NOT in the cache fingerprint, a change of it does not re-run the audit), `version_manifest.py` (in DEPS), `config/GFZE01/*.json`
and `<module>/symbols.txt` (config/ is in the fingerprint).
Witnesses: splitcopy-M085 (`7b845f16~1`, background.c), splitcopy-M123 (`2a36d98e~1`, screen_effect_b.c).
Exit status: 0 (the rows are a report).
"""
import bisect
import glob
import json
import multiprocessing
import os
import re
import sys
import tempfile
from collections import defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
TRIAGE = HERE / "splitcopy_triage.json"
VERSIONS = ("GFZP01", "GFZJ01")
SECTIONS = r"(?:data|bss|rodata|sdata2|sdata|sbss2|sbss|extabindex|extab|ctors|dtors)"
OWNER = re.compile(r"lbl_(\d+)_(%s)_([0-9A-Fa-f]+)" % SECTIONS)
OFFSET_ALIAS = re.compile(r"^lbl_(\d+)_(%s)_([0-9A-Fa-f]+)__fzgx_offset_([0-9A-Fa-f]+)$" % SECTIONS)
PLAIN_SYMBOL = re.compile(r"^lbl_(\d+)_(%s)_([0-9A-Fa-f]+)$" % SECTIONS)
SINK = re.compile(r"fzgx_\w*layout|fzgx_(?:keep|fill|prime|primer|sink)_|^fzgx_pool_(?:keep|fill|prime|primer|sink)")
STR_OR_CMT = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|//[^\n]*|/\*.*?\*/', re.S)
TOKEN = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|[A-Za-z_]\w*|0[xX][0-9A-Fa-f]+[uUlL]*|\d+(?:\.\d*)?(?:[eE][+-]?\d+)?[fFuUlL]*'
                   r'|\.\.\.|->|\+\+|--|<<=|>>=|[-+*/%&|^<>=!]=|&&|\|\||<<|>>|\S')
ASSIGN = {"=", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>="}
STORAGE_WORDS = {"static", "extern", "const", "volatile", "register", "inline", "__inline", "__inline__", "auto"}
RETAIL_SIZE = {"u8": 1, "s8": 1, "char": 1, "bool": 1, "u16": 2, "s16": 2, "short": 2, "u32": 4, "s32": 4, "int": 4, "f32": 4,
               "float": 4, "uptr": 4, "sptr": 4, "long": 4, "unsigned": 4, "u64": 8, "s64": 8, "f64": 8, "double": 8, "size_t": 4,
               "vu32": 4, "vu16": 2, "vu8": 1}
DEFINE = re.compile(r"define\s+(\w+)(\()?\s*(.*)")
NEVER = {"__MWERKS__", "__PPCGEKKO__"}
IDENT = re.compile(r"[A-Za-z_]\w*$")


# ---------------------------------------------------------------------------------------------------------------------------------
# preprocessing: the host view

def blank_comments(text):
    """Comments blanked (newlines kept); string and character literals stay."""
    return STR_OR_CMT.sub(lambda m: re.sub(r"[^\n]", " ", m.group(0)) if m.group(0)[0] == "/" else m.group(0), text)


def host_defines(version):
    return {"FZGX_RETAIL_LAYOUT": 0, "VERSION_" + version: 1, "__GNUC__": 1, "__clang__": 1, "__aarch64__": 1, "__SWITCH__": 1,
            "BUILD_VERSION": {"GFZE01": 0, "GFZP01": 1, "GFZJ01": 2}.get(version, 0)}


class Expr:
    """`#if` expressions over integers, `defined`, `!`, `&&`, `||`, comparisons and parentheses: a value, or None when unknown."""
    def __init__(self, text, defs):
        self.t = re.findall(r"defined|[A-Za-z_]\w*|0[xX][0-9A-Fa-f]+|\d+|&&|\|\||==|!=|<=|>=|[()!<>+\-*]", text)
        self.i = 0
        self.defs = defs

    def peek(self):
        return self.t[self.i] if self.i < len(self.t) else None

    def take(self):
        v = self.peek()
        self.i += 1
        return v

    def value(self):
        a = self.logic_and()
        while self.peek() == "||":
            self.take()
            b = self.logic_and()
            if a is not None and a or b is not None and b:
                a = True
            else:
                a = None if a is None or b is None else False
        return a

    def logic_and(self):
        a = self.cmp()
        while self.peek() == "&&":
            self.take()
            b = self.cmp()
            if a is not None and not a or b is not None and not b:
                a = False
            else:
                a = None if a is None or b is None else True
        return a

    def cmp(self):
        a = self.unary()
        while self.peek() in ("==", "!=", "<", ">", "<=", ">="):
            op = self.take()
            b = self.unary()
            if a is None or b is None:
                a = None
            else:
                a = {"==": a == b, "!=": a != b, "<": a < b, ">": a > b, "<=": a <= b, ">=": a >= b}[op]
        return a

    def unary(self):
        t = self.take()
        if t == "!":
            v = self.unary()
            return None if v is None else (0 if v else 1)
        if t == "(":
            v = self.value()
            if self.peek() == ")":
                self.take()
            return v
        if t == "defined":
            paren = self.peek() == "("
            if paren:
                self.take()
            name = self.take()
            if paren and self.peek() == ")":
                self.take()
            return 1 if name in self.defs else (0 if name in NEVER else None)
        if t is None:
            return None
        if re.match(r"0[xX]", t):
            return int(t, 16)
        if t.isdigit():
            return int(t)
        if t in self.defs:
            v = self.defs[t]
            return v if isinstance(v, int) else None
        return 0 if t in NEVER else None


def host_text(text, version):
    """(lines with the directives and the arms the host does not take blanked, set of active macro names)."""
    defs = host_defines(version)
    lines = blank_comments(text).split("\n")
    out = []
    stack = []                       # [parent_active, done, unknown, cur] per open conditional
    macros = set()
    n = len(lines)
    i = 0
    while i < n:
        ln = lines[i]
        s = ln.lstrip()
        top_active = (stack[-1][0] and stack[-1][3] is not False) if stack else True
        if not s.startswith("#"):
            out.append(ln if top_active else "")
            i += 1
            continue
        extra = 0
        while ln.rstrip().endswith("\\") and i + 1 + extra < n:
            extra += 1
            ln = ln.rstrip()[:-1] + " " + lines[i + extra]
        d = ln.lstrip()[1:].lstrip()
        mw = re.match(r"\w+", d)
        word = mw.group(0) if mw else ""
        rest = d[len(word):].strip()
        if word in ("if", "ifdef", "ifndef"):
            if word == "if":
                v = Expr(rest, defs).value()
                v = None if v is None else bool(v)
            else:
                name = rest.split()[0] if rest.split() else ""
                v = True if name in defs else (False if name in NEVER else None)
                if word == "ifndef" and v is not None:
                    v = not v
            stack.append([top_active, v is True, v is None, v])
        elif word == "elif" and stack:
            f = stack[-1]
            if f[1]:
                f[3] = False
            else:
                v = Expr(rest, defs).value()
                if v is None:
                    f[3], f[2] = None, True
                elif v:
                    f[3] = None if f[2] else True
                    f[1] = not f[2]
                else:
                    f[3] = False
        elif word == "else" and stack:
            f = stack[-1]
            f[3] = False if f[1] else (None if f[2] else True)
            f[1] = f[1] or f[3] is True
        elif word == "endif" and stack:
            stack.pop()
        elif word == "define" and top_active:
            m = DEFINE.match(d)
            if m:
                macros.add(m.group(1))
                if not m.group(2):
                    try:
                        defs[m.group(1)] = int(m.group(3).split()[0].rstrip("uUlL"), 0) if m.group(3).strip() else 1
                    except (ValueError, IndexError):
                        defs[m.group(1)] = "x"
        elif word == "undef" and top_active:
            name = rest.split()[0] if rest.split() else ""
            macros.discard(name)
            defs.pop(name, None)
        out.extend([""] * (1 + extra))
        i += 1 + extra
    return out, macros


# ---------------------------------------------------------------------------------------------------------------------------------
# declarations, function bodies, accesses

def tokenise(lines):
    text = "\n".join(lines)
    starts = [0] + [m.end() for m in re.finditer(r"\n", text)]
    toks, lns = [], []
    for m in TOKEN.finditer(text):
        toks.append(m.group(0))
        lns.append(bisect.bisect_right(starts, m.start()))
    return toks, lns


def match_close(toks, i, open_, close):
    depth = 0
    n = len(toks)
    while i < n:
        t = toks[i]
        if t == open_:
            depth += 1
        elif t == close:
            depth -= 1
            if depth == 0:
                return i
        i += 1
    return n - 1


def strip_attrs(toks):
    out, i, n = [], 0, len(toks)
    while i < n:
        if toks[i] in ("__attribute__", "__declspec", "_Alignas", "__asm__", "asm") and i + 1 < n and toks[i + 1] == "(":
            i = match_close(toks, i + 1, "(", ")") + 1
            continue
        out.append(toks[i])
        i += 1
    return out


def const_int(toks):
    expr = " ".join(toks)
    if not expr or not re.fullmatch(r"[0-9a-fA-FxX+\-*/()<>\s uUlL]*", expr):
        return None
    try:
        v = eval(re.sub(r"(\d)[uUlL]+\b", r"\1", expr), {"__builtins__": {}}, {})
    except Exception:  # noqa: BLE001
        return None
    return int(v) if isinstance(v, (int, float)) and v >= 0 else None


def split_top(toks, sep):
    out, cur, depth = [], [], 0
    for t in toks:
        if t in ("(", "{", "["):
            depth += 1
        elif t in (")", "}", "]"):
            depth -= 1
        if t == sep and depth == 0:
            out.append(cur)
            cur = []
        else:
            cur.append(t)
    if cur:
        out.append(cur)
    return out


def split_dims(toks):
    """(tokens before the trailing `[..]` groups, [dimension token lists])."""
    j, dims = len(toks), []
    while j > 0 and toks[j - 1] == "]":
        k, depth = j - 1, 0
        while k >= 0:
            if toks[k] == "]":
                depth += 1
            elif toks[k] == "[":
                depth -= 1
                if depth == 0:
                    break
            k -= 1
        dims.insert(0, toks[k + 1:j - 1])
        j = k
    return toks[:j], dims


def type_size(head):
    """Retail bytes of the base type in `head` (declaration tokens without the name), or None."""
    h = [t for t in head if t not in STORAGE_WORDS]
    if not h:
        return None
    if "*" in h:
        return 4
    if h[0] in ("union", "struct") and "{" in h:
        body = h[h.index("{") + 1:match_close(h, h.index("{"), "{", "}")]
        sizes = []
        for member in split_top(body, ";"):
            mt = strip_attrs(member)
            if mt:
                pre, dims = split_dims(mt)
                sizes.append(retail_size(pre[:-1], dims))
        if h[0] == "union":
            known = [s for s in sizes if s is not None]
            return known[0] if known else None
        return None if any(s is None for s in sizes) else sum(sizes)
    words = [t for t in h if re.match(r"[A-Za-z_]", t)]
    if len(words) >= 2 and words[0] in ("unsigned", "signed"):
        words = words[1:]
    if len(words) >= 2 and words[-1] == "long" and words[-2] == "long":
        return 8
    return RETAIL_SIZE.get(words[-1]) if words else None


def retail_size(head, dims):
    base = type_size(head)
    if base is None:
        return None
    n = 1
    for d in dims:
        v = const_int(d)
        if v is None:
            return None
        n *= v
    return base * n


def parse_decl(st, line):
    """The objects declared by one file-scope statement (tokens without the final `;`)."""
    st = strip_attrs(st)
    if not st or st[0] in ("typedef", "_Static_assert", "enum") or "typedef" in st[:3]:
        return []
    storage = "static" if "static" in st else ("extern" if "extern" in st else "global")
    const = "const" in st
    depth, eq = 0, None
    for k, t in enumerate(st):
        if t in ("(", "{", "["):
            depth += 1
        elif t in (")", "}", "]"):
            depth -= 1
        elif t == "=" and depth == 0:
            eq = k
            break
    head = st[:eq] if eq is not None else st
    init = st[eq + 1:] if eq is not None else []
    # a type-only statement (`struct S { .. }`, `union U { .. }`) declares no object
    out, base_type = [], None
    for pi, part in enumerate(split_top(head, ",")):
        name, dims, decl = None, [], part
        if "(" in part:
            k = part.index("(")
            if k + 2 < len(part) and part[k + 1] == "*" and IDENT.match(part[k + 2]):
                name, decl = part[k + 2], part[:k]
            else:
                return []                                   # a prototype
        else:
            pre, dims = split_dims(part)
            if not pre or not IDENT.match(pre[-1]) or pre[-1] in STORAGE_WORDS or pre[-1] in ("struct", "union", "enum"):
                return out
            name, decl = pre[-1], pre[:-1]
        if pi == 0:
            base_type = [t for t in decl if t != "*"]
            tokens = decl
        else:
            tokens = (base_type or []) + [t for t in decl if t == "*"]
        if not tokens:
            return out
        nonzero = any(t not in ("{", "}", ",", "0", "NULL", "(", ")", "0x0", "0.0", "0.0f") for t in init)
        out.append({"name": name, "storage": storage, "const": const, "line": line, "dims": dims, "head": tokens,
                    "init": eq is not None, "nonzero": nonzero})
    return out


def scan_unit(text, version):
    """{objs, fns, macros} of one compile unit under the host view of `version`."""
    lines, macros = host_text(text, version)
    toks, lns = tokenise(lines)
    n = len(toks)
    objs, fns, bodies = {}, {}, {}
    i = 0
    while i < n:
        start, depth, body = i, 0, None
        while i < n:
            t = toks[i]
            if t in ("(", "["):
                depth += 1
            elif t in (")", "]"):
                depth -= 1
            elif t == "{":
                close = match_close(toks, i, "{", "}")
                if depth == 0 and i > start and toks[i - 1] == ")" and "=" not in toks[start:i]:
                    body = (i, close)
                    break
                i = close
            elif t == ";" and depth == 0:
                break
            i += 1
        if body:
            head = strip_attrs(toks[start:body[0]])
            if head and head[-1] == ")":
                depth, k = 0, len(head) - 1
                while k >= 0:
                    if head[k] == ")":
                        depth += 1
                    elif head[k] == "(":
                        depth -= 1
                        if depth == 0:
                            break
                    k -= 1
                name = head[k - 1] if k >= 1 and IDENT.match(head[k - 1]) else None
                if name and name not in ("if", "for", "while", "switch"):
                    fns[name] = {"line": lns[start], "static": "static" in head,
                                 "sink": ".fzgxpool" in " ".join(toks[start:body[0]]) or bool(SINK.search(name))}
                    bodies[name] = (body[0] + 1, body[1])
            i = body[1] + 1
            continue
        st = toks[start:i]
        i += 1
        for o in parse_decl(st, lns[start]) if st else []:
            if o["name"] in macros:
                continue
            prev = objs.get(o["name"])
            if prev is None or (prev["storage"] == "extern" and o["storage"] != "extern"):
                objs[o["name"]] = o
    for name, span in bodies.items():
        fns[name]["acc"] = accesses(toks, span, objs)
    return {"objs": objs, "fns": fns, "macros": sorted(macros)}


def skip_chain(bt, j):
    n = len(bt)
    while j < n:
        if bt[j] == "[":
            j = match_close(bt, j, "[", "]") + 1
        elif bt[j] in (".", "->") and j + 1 < n and re.match(r"[A-Za-z_]", bt[j + 1]):
            j += 2
        else:
            break
    return j


OPERAND_END = re.compile(r"[A-Za-z_0-9)\]'\"]$")


def accesses(toks, span, objs):
    """{ident: flags} for the identifiers of interest of one function body: the file-scope objects the unit defines and the `lbl_*`
    names. A local bound to an object's address (`p = &obj..;` / `p = obj;`) stands for the object."""
    bt = toks[span[0]:span[1]]
    n = len(bt)

    def interesting(t):
        return t.startswith("lbl_") or (t in objs and objs[t]["storage"] != "extern")
    alias = {}
    for k in range(n - 2):
        if bt[k + 1] == "=" and IDENT.match(bt[k]) and (k == 0 or bt[k - 1] not in (".", "->")):
            m, amp = k + 2, False
            while m < n and bt[m] in ("&", "("):
                amp = amp or bt[m] == "&"
                m = match_close(bt, m, "(", ")") + 1 if bt[m] == "(" else m + 1
                if m < n and bt[m] == "&":
                    amp, m = True, m + 1
            if m >= n or not interesting(bt[m]) or bt[k] == bt[m]:
                continue
            e = skip_chain(bt, m + 1)
            if (amp or (bt[m] in objs and objs[bt[m]]["dims"] and e == m + 1)) and (e >= n or bt[e] in (";", ",")):
                alias[bt[k]] = bt[m]
    acc = {}
    for k in range(n):
        t = bt[k]
        if not IDENT.match(t):
            continue
        target = alias.get(t)
        if target is None:
            if not interesting(t):
                continue
            target = t
        prev = bt[k - 1] if k else ""
        if prev in (".", "->") or prev == "sizeof" or (prev == "(" and k >= 2 and bt[k - 2] == "sizeof"):
            continue
        j = skip_chain(bt, k + 1)
        after = bt[j] if j < n else ""
        unary = k < 2 or not OPERAND_END.search(bt[k - 2])
        addr = prev == "&" and unary
        deref = prev == "*" and unary
        if t in alias and j == k + 1 and not deref and (after in ASSIGN or after in ("++", "--") or prev in ("++", "--")):
            continue                                         # the local pointer is rebound or stepped: the object is not touched
        info = objs.get(target)
        bare_array = bool(info and info["dims"]) and j == k + 1 and after != "[" and not deref
        if after in ASSIGN and not addr and not bare_array:
            f = "w" if after == "=" else "rw"
        elif after in ("++", "--") or prev in ("++", "--"):
            f = "rw"
        elif addr or bare_array or (t in alias and j == k + 1 and after not in ("->", ".", "[") and not deref):
            f = "t"                                          # the address leaves: a callee may read or write
        else:
            f = "r"
        acc[target] = merge(acc.get(target), f)
    return acc


def merge(a, b):
    if not a:
        return b
    s = set(a) | set(b)
    return "".join(c for c in "rwt" if c in s)


# ---------------------------------------------------------------------------------------------------------------------------------
# rule A

def read_symbols(root):
    """{(module number, section): sorted [(addr, size, name)]} from config/GFZE01/<module>/symbols.txt."""
    out = defaultdict(list)
    for p in sorted((root / "config/GFZE01").glob("*/symbols.txt")):
        text = p.read_text(errors="replace")
        nums = defaultdict(int)
        for m in re.finditer(r"^lbl_(\d+)_", text, re.M):
            nums[m.group(1)] += 1
        if not nums:
            continue
        num = max(nums, key=nums.get)
        for m in re.finditer(r"^(\w+)\s*=\s*\.(\w+):0x([0-9A-Fa-f]+);[^\n]*?size:0x([0-9A-Fa-f]+)", text, re.M):
            out[(num, m.group(2))].append((int(m.group(3), 16), int(m.group(4), 16), m.group(1)))
    for v in out.values():
        v.sort()
    return out


def owner_place(name):
    """(module, section, owner address, offset or None) of an address-named object that is not the retail symbol itself."""
    m = OWNER.search(name)
    if not m or PLAIN_SYMBOL.match(name):
        return None
    rest = name[m.end():]
    mo = re.match(r"__fzgx_offset_([0-9A-Fa-f]+)", rest) or re.match(r"_(?:gap|str)_([0-9A-Fa-f]+)$", rest)
    if mo:
        return m.group(1), m.group(2), int(m.group(3), 16), int(mo.group(1), 16)
    if name.startswith("lbl_") or not rest:
        return None
    return m.group(1), m.group(2), int(m.group(3), 16), None


def place_copies(objs):
    """{name: (module, section, lo, hi, exact)} for the address-named definitions of a unit. exact: the address `lo` (an explicit place);
    else the retail bytes lie between `lo` (end of the previous placed neighbour) and `hi` (start of the next one), either may be None."""
    groups = defaultdict(list)
    for name, o in objs.items():
        p = owner_place(name)
        if p and o["storage"] != "extern":
            groups[p[:3]].append((o["line"], name, p, o))
    placed = {}
    for key, items in groups.items():
        items.sort(key=lambda x: (x[0], x[1]))
        info = [{"name": name, "off": p[3], "start": p[3], "size": retail_size(o["head"], o["dims"])} for _, name, p, o in items]
        for idx, it in enumerate(info):
            if it["start"] is not None:
                continue
            prev = next((q for q in info[:idx][::-1] if q["start"] is not None), None)
            nxt = next((q for q in info[idx + 1:] if q["start"] is not None), None)
            lo = prev["start"] + prev["size"] if prev and prev["size"] is not None else None
            hi = nxt["start"] if nxt else None
            if lo is not None and hi is not None and it["size"] is not None and lo + it["size"] != hi:
                lo = hi = None                                       # the layout does not tile: no claim
            it["lo"], it["hi"] = lo, hi
            if lo is not None and it["size"] is not None:
                it["start"] = lo
        num, sec, addr = key
        for it in info:
            if it["off"] is not None:
                placed[it["name"]] = (num, sec, addr + it["off"], addr + it["off"], True)
            elif it.get("lo") is not None or it.get("hi") is not None:
                lo, hi = it["lo"], it["hi"]
                placed[it["name"]] = (num, sec, None if lo is None else addr + lo, None if hi is None else addr + hi, False)
    return placed


def find_symbols(syms, key, lo, hi, exact):
    lst = syms.get(key, [])
    if exact:
        i = bisect.bisect_left(lst, (lo, -1, ""))
        out = []
        while i < len(lst) and lst[i][0] == lo:
            out.append(lst[i])
            i += 1
        return out
    out = []
    for addr, size, name in lst:
        if lo is not None and hi is not None:
            if addr == lo and addr + size <= hi or addr + size == hi and addr >= lo:
                out.append((addr, size, name))
        elif lo is not None and addr == lo:
            out.append((addr, size, name))
        elif hi is not None and addr + size == hi:
            out.append((addr, size, name))
    return out


def alias_address(tok):
    m = PLAIN_SYMBOL.match(tok)
    if m:
        return m.group(1), m.group(2), int(m.group(3), 16)
    m = OFFSET_ALIAS.match(tok)
    if m:
        return m.group(1), m.group(2), int(m.group(3), 16) + int(m.group(4), 16)
    return None


def scan_file(job):
    path, rel = job
    try:
        text = Path(path).read_text(errors="replace")
    except OSError:
        return None
    unit = scan_unit(text, "GFZE01")
    objs = unit["objs"]
    copies = {}
    for name, pl in place_copies(objs).items():
        o = objs[name]
        if o["const"]:
            continue
        users = {fn: f["acc"][name] for fn, f in unit["fns"].items() if name in f.get("acc", {}) and not f["sink"]}
        if users:
            copies[name] = {"place": pl, "line": o["line"], "users": users}
    uses = []
    for fn, f in unit["fns"].items():
        if f["sink"]:
            continue
        for tok, fl in f.get("acc", {}).items():
            a = alias_address(tok)
            if a:
                uses.append((a[0], a[1], a[2], fn, fl))
    return {"file": rel, "copies": copies, "uses": uses}


def rule_a(results, syms):
    index = defaultdict(list)                 # (module, section) -> sorted (addr, file, fn, flags)
    for r in results:
        for num, sec, addr, fn, fl in r["uses"]:
            index[(num, sec)].append((addr, r["file"], fn, fl))
    for v in index.values():
        v.sort()
    rows = []
    for r in results:
        for name, c in r["copies"].items():
            num, sec, lo, hi, exact = c["place"]
            for addr, size, sname in find_symbols(syms, (num, sec), lo, hi, exact):
                idx = index.get((num, sec), [])
                i = bisect.bisect_left(idx, (addr, "", "", ""))
                real = []
                while i < len(idx) and idx[i][0] < addr + max(size, 1):
                    real.append(idx[i])
                    i += 1
                if not real:
                    continue
                cflags = set("".join(c["users"].values()))
                sflags = set("".join(x[3] for x in real))
                reads = lambda f: "r" in f or "t" in f          # noqa: E731
                writes = lambda f: "w" in f or "t" in f         # noqa: E731
                split = ("w" in cflags and reads(sflags)) or ("w" in sflags and reads(cflags))
                if not split and not (writes(cflags) or writes(sflags)):
                    continue                                    # two read-only copies of one table: nothing to see
                rows.append({"cls": "C-alias", "file": r["file"], "name": name, "symbol": sname, "line": c["line"],
                             "rank": "high" if split else "med", "copy_fns": sorted(c["users"]), "copy": "".join(sorted(cflags)),
                             "sym": "".join(sorted(sflags)), "n_sym_fns": len({(x[1], x[2]) for x in real}),
                             "sym_fns": sorted({"%s %s" % (x[1], x[2]) for x in real})[:4]})
    return rows


# ---------------------------------------------------------------------------------------------------------------------------------
# rule B

def compile_units(root, version):
    """[(label, file, module, is_fragment, text, live)]: the units the port compiles for the version (version_manifest.py's lists).
    live = the functions of the unit that count (None: every function the text defines)."""
    sys.path.insert(0, str(root / "tools/portable"))
    sys.path.insert(0, str(root / "tools"))
    import version_manifest as vm
    versions, units, frags = vm.load()
    manifest, _ = vm.build(versions, units, frags)
    man = manifest["versions"].get(version)
    if not man:
        return []
    try:
        from fzgx import tufile
    except Exception:  # noqa: BLE001
        tufile = None
    out, parsed = [], {}
    for r in man["files"] + [dict(a, fragment=False) for a in man.get("arm_files", [])]:
        path = root / "src" / r["file"]
        if not path.exists():
            continue
        text = path.read_text(errors="replace")
        mine = [u for u in frags if version in u.get("matching_for", []) and r.get("fragment")
                and (u.get("tu") == r["file"] or (u.get("tu") is None and u.get("source") == r["file"]))]
        if r.get("fragment") and r["kind"] == "tu_split" and tufile is not None:
            for u in mine:
                if r["file"] not in parsed:
                    parsed[r["file"]] = tufile.parse(text)
                out.append(("%s@%s" % (r["file"], Path(u["source"]).name), r["file"], r["module"], True,
                            tufile.units_gen_text(parsed[r["file"]], u["symbols"]), None))
        elif r.get("fragment") and r["kind"] != "tu_whole":
            out.append((r["file"], r["file"], r["module"], True, text, {s for u in mine for s in u["symbols"]} or None))
        else:
            out.append((r["file"], r["file"], r["module"], bool(r.get("fragment")), text, None))
    return out


_UNITS = []


def _scan_index(args):
    k, version = args
    return scan_unit(_UNITS[k][4], version)


def scan_units(units, version, jobs=None):
    global _UNITS
    _UNITS = units
    n = jobs or os.cpu_count() or 1
    if n > 1 and len(units) > 8:
        with multiprocessing.get_context("fork").Pool(n) as pool:
            return pool.map(_scan_index, [(k, version) for k in range(len(units))], chunksize=8)
    return [scan_unit(u[4], version) for u in units]


def rule_b(root, version, units=None, jobs=None):
    units = units if units is not None else compile_units(root, version)
    scans = []
    for (label, file, module, frag, text, live), u in zip(units, scan_units(units, version, jobs)):
        u["defined"] = {fn for fn, f in u["fns"].items() if not f["static"]}
        if live is not None:
            u["fns"] = {fn: f for fn, f in u["fns"].items() if fn in live}
        scans.append({"label": label, "file": file, "module": module, "frag": frag, "u": u})
    by_name = defaultdict(list)
    for k, sc in enumerate(scans):
        for name, o in sc["u"]["objs"].items():
            if o["storage"] != "extern":
                by_name[(sc["module"], name)].append(k)
    found = {}
    for (module, name), ks in by_name.items():
        if len(ks) < 2:
            continue
        for a in range(len(ks)):
            for b in range(a + 1, len(ks)):
                A, B = scans[ks[a]], scans[ks[b]]
                if A["file"] == B["file"]:
                    continue                        # two units cut from one fragment file: the build's own split, not a pair of files
                oa, ob = A["u"]["objs"][name], B["u"]["objs"][name]
                if "static" not in (oa["storage"], ob["storage"]) or (oa["const"] and ob["const"]):
                    continue
                if not (A["u"]["defined"] & B["u"]["defined"]) and not PLAIN_SYMBOL.match(name):
                    continue
                row = judge_pair(A, B, name, version)
                if row:
                    key = (row["file"], row["other_file"])
                    g = found.setdefault(key, {"cls": "C-twin", "file": row["file"], "name": row["other_file"], "rank": row["rank"], "version": version,
                                               "line": row["line"], "names": []})
                    g["names"].append((row["name"], row["rank"], row["reader_file"], row["reader_fns"], row["writer_file"], row["writer_fns"]))
                    if row["rank"] == "high":
                        g["rank"] = "high"
    return sorted(found.values(), key=lambda g: (g["file"], g["name"]))


def judge_pair(A, B, name, version):
    """The fragment's definition of a function both define wins; two non-fragments (or two fragments) keep both."""
    def live(X, Y):
        out = {}
        for fn, f in X["u"]["fns"].items():
            if f["sink"] or not f.get("acc", {}).get(name):
                continue
            g = Y["u"]["fns"].get(fn)
            if Y["frag"] and not X["frag"] and g is not None and not g["static"] and not f["static"]:
                continue
            out[fn] = f["acc"][name]
        return out
    la, lb = live(A, B), live(B, A)

    def writers(d):
        return sorted(fn for fn, fl in d.items() if "w" in fl)

    def readers(d):
        return sorted(fn for fn, fl in d.items() if "r" in fl or "t" in fl)
    verdict = None
    for X, Y, lx, ly in ((A, B, la, lb), (B, A, lb, la)):
        if readers(lx) and not any(("w" in v or "t" in v) for v in lx.values()) and writers(ly):
            verdict = ("high", X, readers(lx), Y, writers(ly))
            break
    if verdict is None and writers(la) and writers(lb):
        verdict = ("med", A, readers(la) or writers(la), B, writers(lb))
    if verdict is None:
        return None
    rank, R, rl, W, wl = verdict
    first = R if R["frag"] else (W if W["frag"] else R)
    other = W if first is R else R
    return {"cls": "C-twin", "file": "src/" + first["file"], "other_file": "src/" + other["file"], "name": name, "rank": rank,
            "line": first["u"]["objs"][name]["line"], "reader_file": "src/" + R["file"], "reader_fns": rl[:6],
            "writer_file": "src/" + W["file"], "writer_fns": wl[:6]}


# ---------------------------------------------------------------------------------------------------------------------------------

def run(root, rules="AB", jobs=None):
    rows = []
    if "A" in rules:
        srcs = sorted(glob.glob(str(root / "src/**/*.c"), recursive=True))
        work = [(p, str(Path(p).relative_to(root))) for p in srcs]
        n = jobs or os.cpu_count() or 1
        if n > 1 and len(work) > 8:
            with multiprocessing.get_context("fork").Pool(n) as pool:
                results = [r for r in pool.imap(scan_file, work, chunksize=16) if r]
        else:
            results = [r for r in map(scan_file, work) if r]
        rows += rule_a(results, read_symbols(root))
    if "B" in rules:
        merged = {}
        for v in VERSIONS:
            if (root / "config" / v / "config.yml").exists():
                for g in rule_b(root, v, None, jobs):
                    m = merged.setdefault((g["file"], g["name"]), dict(g, versions=[], names={}))
                    m["versions"].append(v)
                    for nm in g["names"]:
                        m["names"].setdefault(nm[0], nm)
                    if g["rank"] == "high":
                        m["rank"] = "high"
        for m in merged.values():
            m.pop("version", None)
            m["names"] = sorted(m["names"].values())
            rows.append(m)
    return rows


def describe(r):
    tri = "[triaged] " if r.get("triaged") else ""
    if r["cls"] == "C-alias":
        return "%s%s C-alias %s:%d `%s` is a copy of retail `%s` (copy %s by %s; symbol %s by %d function(s), e.g. %s)" % (
            tri, r["rank"].upper(), r["file"], r["line"], r["name"], r["symbol"], r["copy"], ", ".join(r["copy_fns"]), r["sym"],
            r["n_sym_fns"], "; ".join(r["sym_fns"][:2]))
    ex = r["names"][0]
    return "%s%s C-twin %s:%d and %s (%s) define %d object(s) whose live readers and writers are split between the copies: %s; e.g. `%s` read by %s in %s, written by %s in %s" % (
        tri, r["rank"].upper(), r["file"], r["line"], r["name"], "+".join(r["versions"]), len(r["names"]), ", ".join(n[0] for n in r["names"][:8]),
        ex[0], ", ".join(ex[3]), ex[2], ", ".join(ex[5]), ex[4])


def triaged_by(r, triage):
    """The `why` of the triage entry that clears the row: C-alias by file + `fn` (the copy), C-twin by file + `other` (the other unit's
    file) + `names` (the row is cleared only while every object it lists is in the entry: a new name re-opens it)."""
    for e in triage:
        if e["file"] != r["file"] or e.get("cls", r["cls"]) != r["cls"]:
            continue
        if r["cls"] == "C-alias" and e.get("fn") == r["name"]:
            return e["why"]
        if r["cls"] == "C-twin" and e.get("other") == r["name"] and {n[0] for n in r["names"]} <= set(e.get("names", [])):
            return e["why"]
    return ""


def main(argv):
    if "--self-test" in argv:
        return self_test()

    def opt(name):
        return argv[argv.index(name) + 1] if name in argv else None
    root = Path(opt("--root")).resolve() if opt("--root") else ROOT
    skip = {"--json", "--root", "--jobs", "--rule", "--only", "--port"}
    pos, k = [], 0
    while k < len(argv):
        if argv[k] in skip:
            k += 2
            continue
        if argv[k].endswith(".c"):
            pos.append(argv[k])
        k += 1
    rows = run(root, (opt("--rule") or "AB").upper(), int(opt("--jobs")) if opt("--jobs") else None)
    triage = [] if "--no-triage" in argv else (json.loads(TRIAGE.read_text()) if TRIAGE.exists() else [])
    for r in rows:
        r["triaged"] = triaged_by(r, triage)
    if pos:
        want = set()
        for p in pos:
            q = Path(p)
            want.add(str(q.resolve().relative_to(root)) if q.is_absolute() else p)
        rows = [r for r in rows if {r["file"], r["name"] if r["cls"] == "C-twin" else None} & want]
    if opt("--only"):
        rows = [r for r in rows if opt("--only") in r["file"] or opt("--only") in r["name"]]
    if "--all" not in argv:
        rows = [r for r in rows if r["rank"] in ("high", "med")]
    rows.sort(key=lambda r: (r["cls"], r["file"], r["name"], r.get("version", "")))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(rows, indent=1))
    for r in rows:
        print(describe(r))
    print("splitcopy: %d row(s), %d open" % (len(rows), sum(1 for r in rows if not r["triaged"])))
    return 0


SELF_SYMBOLS = """lbl_1_data_1DCF0 = .data:0x0001DCF0; // type:object size:0x4 data:string
lbl_1_data_1DFA4 = .data:0x0001DFA4; // type:object size:0xC data:2byte
lbl_1_data_2A0C0 = .data:0x0002A0C0; // type:object size:0x10 data:4byte
lbl_1_data_2A7E0 = .data:0x0002A7E0; // type:object size:0xF8 data:4byte
"""
# M-085 (`7b845f16~1`, background.c): the pool copy of lbl_1_data_2A7E0 is read, the real object is written elsewhere
SELF_85_PRE = """typedef struct { s32 index; } SelectionState;
extern struct { s32 index; s32 w[8]; } lbl_1_data_2A7E0;
static union { u32 w[4]; SelectionState v; } fzgx_pool_init_lbl_1_data_2A0C0__fzgx_offset_720 = {{0, 0, 0, 0}};
void fn_1_9A508(void) { s32 index = fzgx_pool_init_lbl_1_data_2A0C0__fzgx_offset_720.v.index; use(index); }
"""
SELF_85_FIXED = SELF_85_PRE.replace("static union { u32 w[4]; SelectionState v; } fzgx_pool_init_lbl_1_data_2A0C0__fzgx_offset_720 = {{0, 0, 0, 0}};",
    """#ifdef __MWERKS__
static union { u32 w[4]; SelectionState v; } fzgx_pool_init_lbl_1_data_2A0C0__fzgx_offset_720 = {{0, 0, 0, 0}};
#else
#define fzgx_pool_init_lbl_1_data_2A0C0__fzgx_offset_720 (*(union { SelectionState v; } *)&lbl_1_data_2A7E0)
#endif""")
SELF_85_OTHER = """extern struct { s32 index; s32 w[8]; } lbl_1_data_2A7E0;
void burner(void) { lbl_1_data_2A7E0.index = 3; }
"""
# M-123 (`2a36d98e~1`, screen_effect_b.c): the copy of lbl_1_data_1DFA4 has no offset in its name, only neighbours (gap_0, gap_2C0); it is
# written through a local pointer bound to its address, the real object is read by another function
SELF_123_PRE = """typedef struct { s32 busy; s32 unk; s32 course; } CourseState;
extern CourseState lbl_1_data_1DFA4;
static uptr fn_1_7ACDC__fzgx_pool_native_lbl_1_data_1DCF0_gap_0[173] = {0};
static union {u32 words[3]; CourseState view;} fzgx_pool_native_lbl_1_data_1DCF0_control = {{0, 0, 0}};
static u32 fn_1_7ACDC__fzgx_pool_native_lbl_1_data_1DCF0_gap_2C0[324] = {0};
void fn_1_7ACDC(void) { CourseState *control = &fzgx_pool_native_lbl_1_data_1DCF0_control.view; control->course = 3; }
void fn_1_7B054(void) { use(lbl_1_data_1DFA4.course); }
"""
SELF_123_FIXED = SELF_123_PRE.replace("static union {u32 words[3]; CourseState view;} fzgx_pool_native_lbl_1_data_1DCF0_control = {{0, 0, 0}};",
    """#ifdef __MWERKS__
static union {u32 words[3]; CourseState view;} fzgx_pool_native_lbl_1_data_1DCF0_control = {{0, 0, 0}};
#else
FZGX_OWNER(lbl_1_data_1DFA4);
#define fzgx_pool_native_lbl_1_data_1DCF0_control (*(struct {CourseState view;} *)lbl_1_data_1DFA4__fzgx_owner)
#endif""")
# the movie fragment: the fragment defines its own statics and writes them in fn_37C; fn_1404, empty in the fragment, is the USA file's
SELF_MOVIE_T = """static s8 sBackground; static s8 sCmd;
void fn_37C(void) { sBackground = 1; }
void fn_1404(void) { if (sBackground) { use(sCmd); } }
"""
SELF_MOVIE_F = """static s8 sBackground; static s8 sCmd;
void fn_37C(void) { sBackground = 2; sCmd = 1; }
"""
SELF_MOVIE_T_FIXED = SELF_MOVIE_T.replace("static s8 sBackground; static s8 sCmd;", "s8 sBackground; s8 sCmd;")
SELF_MOVIE_F_FIXED = SELF_MOVIE_F.replace("static s8 sBackground; static s8 sCmd;", "extern s8 sBackground; extern s8 sCmd;")


def self_test():
    ok = True
    with tempfile.TemporaryDirectory() as d:
        root = Path(d)
        (root / "config/GFZE01/main_rel").mkdir(parents=True)
        (root / "config/GFZE01/main_rel/symbols.txt").write_text(SELF_SYMBOLS)
        (root / "src/rel/main_rel").mkdir(parents=True)
        for label, files, want in (("M-085 pre-fix", {"a.c": SELF_85_PRE, "b.c": SELF_85_OTHER}, ["fzgx_pool_init_lbl_1_data_2A0C0__fzgx_offset_720"]),
                                   ("M-085 fixed", {"a.c": SELF_85_FIXED, "b.c": SELF_85_OTHER}, []),
                                   ("M-123 pre-fix", {"a.c": SELF_123_PRE}, ["fzgx_pool_native_lbl_1_data_1DCF0_control"]),
                                   ("M-123 fixed", {"a.c": SELF_123_FIXED}, [])):
            for f in (root / "src/rel/main_rel").glob("*.c"):
                f.write_text("")
            for name, text in files.items():
                (root / "src/rel/main_rel" / name).write_text(text)
            got = sorted(r["name"] for r in run(root, "A", 1) if r["rank"] == "high")
            good = got == sorted(want)
            ok = ok and good
            print("self-test %-14s %s" % (label, "ok" if good else "FAILED: got %s want %s" % (got, want)))
    for label, t, f, want in (("movie pre-fix", SELF_MOVIE_T, SELF_MOVIE_F, ["sBackground", "sCmd"]), ("movie fixed", SELF_MOVIE_T_FIXED, SELF_MOVIE_F_FIXED, [])):
        units = [("rel/m/movie.c", "rel/m/movie.c", "movie", False, t, None), ("rel/m/movie_regional.c", "rel/m/movie_regional.c", "movie", True, f, None)]
        rows = rule_b(None, "GFZP01", units, 1)
        got = sorted(n[0] for r in rows if r["rank"] == "high" for n in r["names"])
        good = got == want
        ok = ok and good
        print("self-test %-14s %s" % (label, "ok" if good else "FAILED: got %s want %s" % (got, want)))
    return 0 if ok else 1


if __name__ == "__main__":
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__)
        sys.exit(0)
    sys.exit(main(sys.argv[1:]))
