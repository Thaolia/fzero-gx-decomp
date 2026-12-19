#!/usr/bin/env python3
"""palstrings: compare the text cells of the PAL fragments' C with the PAL retail bytes (M-160). Read-only, no network.

Why: a PAL fragment unit has no `.data` (regional_fragments.json: `.text` ranges only), so ninja, `dtk shasum`, unitcheck, regcheck and
gate.py pass for ANY string a PAL fragment holds; the PAL text lives in the retail `auto_*_data` objects. This tool is the only
verifier of that text.

  python3 tools/portable/palstrings.py [FILE.c ...] [--version GFZP01] [--json OUT] [--check] [--emit SYMBOL [--cols N]]
                                       [--all] [--jobs N] [--module M] [--write-baseline] [--baseline FILE] [--rebuild-corpus]

Input. Default = every file that is the `tu`/`compile_source`/`source` of a fragment of regional_fragments.json with GFZP01 in
`matching_for`, plus the USA TUs of units.json that the PAL selection compiles (GFZP01 in `matching_for`, a missing key = all three,
asm units excluded). Each file is preprocessed twice with gcc -E and the port's version defines, keeping the `# N "file"` line markers
(only the tokens of the file itself are read; the literals that come out of a header are counted, not judged):
  host arm : -DVERSION_GFZP01, __MWERKS__ undefined, `-D__declspec(x)=` (what the port compiles). Its literals are the ones judged.
  MWCC arm : the same with -D__MWERKS__ (what retail's compiler saw). A literal of the host arm that the MWCC arm lacks is host-only
             text (a host log, a layout-only definition): it can be `absent-both`, never a finding.
A literal that does not survive the host preprocess (the other arm of `#ifdef VERSION_GFZP01`, as in nubinit.c) is not read at all.
The preprocessed text is cut into declarations by a small token parser (no libclang: preprocess + brace matching is enough for
initializers), then every string literal becomes a CELL:
  obj  `char x[N] = "..."`           (cell id `x`)            ptr  `char *x = "..."`      (`x`)
  tbl  a literal in a brace initializer (`x.<row>.<col>`; slot = flat index when the declared dims are known)
  fn   a literal in a function body  (`fn#<n>` : n-th literal of that function with the same text)
  ctx  `_Static_assert` messages, `__asm__("label")`, attributes, section names: host-only by construction -> `absent-both`.
A table element that is a NAME (`lbl_1_data_35C44`) is resolved to that object's literal for binding and is not a cell of its own.
Adjacent literals are joined after preprocessing; `""` cells are kept.

Retail corpus (cached in .fzgx/portable/palstrings/, fingerprinted by size+mtime of config.json, the asm files and orig files):
  (1) the objects of the dtk asm of the built tree (build/GFZP01/<module>/asm/auto_*_{data,rodata,sdata,sdata2}.s and build/GFZP01/asm for
      the DOL), filtered by build/GFZP01/config.json (stale asm files of an older split overlap the current ones and are ignored);
  (2) the raw bytes of orig/GFZP01 (16 files) and orig/GFZE01 as NUL-delimited runs, per module (main = sys/main.dol, main_rel =
      files/enemy_line/main.rel, X = files/fzp.X.rel / fze.X.rel). Without the built tree only (2) is used and the report says
      "corpus: bytes only".
Binding. A C object whose NAME is a PAL catalogue object of the same module, with the same size (strings) or the same slot count
(pointer tables), is compared cell by cell with that retail object (through its relocations for a table). That is proven only by the
name/size coincidence: it is reported as `bound` and a mismatch of a bound cell whose literal exists elsewhere in PAL is `cell-differs`.
Everything else is judged by content (below). A `""` or a literal shorter than 3 bytes that is not bound is `short` (blind spot,
counted per file, never a finding: nothing can tie it to a cell).

Classes (first match wins), `found` = the exact bytes (and the NUL) as a NUL-delimited run of the SAME module's PAL file:
  found          exact PAL run (or equal to the bound retail object, or the exact bytes right after binary data: a control byte before
                 them with no NUL in between = a string object glued to a table, as the TRK banner in the DOL)
  honest-standin the text is a language placeholder (`FATAL GER`) and PAL retail has exactly that placeholder
  cell-differs   [finding] a bound cell whose retail text differs although the literal exists elsewhere in PAL
  standin        [finding] language-tagged placeholder (`NOCARD GER`, `GER Capital Letters`, `FRENCH TEST`) or an empty cell where the bound
                 retail cell has text; absent from PAL
  near           [finding] absent from PAL but equal after whitespace/case/punctuation normalisation, or >= 90 % similar, to a PAL string
                 of the module (the retail object is named in the row)
  usa-only       [finding] equal to a USA retail run of the module and absent from PAL
  absent-both    not retail text: in no retail image AND (a ctx cell, or a host-only literal, or an identifier/section name/host-log
                 shape); a typo in real game text is `unbound`, never `absent-both`
  unbound        [finding] none of the above: only the tail of / inside a longer PAL text run, or only in another PAL module, or in no
                 image and not host-only. A data fragment (`data: true` in regional_fragments.json: its bytes are compared by the PAL
                 link) is `found` whatever its text.
  short          blind spot (above)
`--check` compares the FINDINGS (usa-only, near, standin, cell-differs, unbound) with state/portable/palstrings_baseline.json
({about, keys: {key: {class, reason}}}; key = `palstrings|class|file|cell id|sha1 of the literal (8 hex)`, no line number) and exits 1
when a finding is not in it (stale baseline keys are printed, they do not fail). found, honest-standin, absent-both and short are never
in the baseline. With FILE arguments only the baseline keys of those files are compared. `--write-baseline` rewrites the baseline
from the current tree (deterministic: sorted keys, no timestamp).

`--emit SYMBOL` prints the C initializer of one PAL retail object from the dtk asm (edit rule of M-160: ASCII source; bytes >= 0x80,
control bytes, `"`, `\\` and `?` that could start a trigraph as 3-digit octal escapes, so no escape can absorb the next character; the
array is sized to the retail object, padding and embedded NULs included). An object with relocations is a pointer table
`char *NAME[R][C]` (`--cols`, default 6 when the slot count divides by 6, else one row) whose cells are the target strings inline.

What this tool cannot see: JP (no orig/GFZJ01 here), UTF-16, text built at run time, macros of headers that expand to text outside the
file, byte lists (`u8 x[] = {0x41, ...}`: blobword's domain), declarations the token parser does not cut (K&R definitions: their
literals are read as `?` function literals), a table whose rows were shifted between USA and PAL (a binding by name needs the same slot
count: memcard/title are not bound and are judged by content), cell identity inside a table that is not bound (a literal that exists
elsewhere in PAL passes although its cell is wrong), per-block `matching_for`, the shape (rows/columns) of an unbound table, and whether
the host build reaches the object at all. Names that coincide by chance (same module, same size, other meaning) would bind wrongly.
Exit status: 0 (also with findings), 1 on `--check` with a new finding, 2 on a usage or corpus error.
"""
import argparse
import concurrent.futures as cf
import hashlib
import json
import os
import pickle
import re
import struct
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(HERE))
CACHE = ROOT / ".fzgx" / "portable" / "palstrings"
BASELINE = ROOT / "state" / "portable" / "palstrings_baseline.json"
FINDINGS = ("cell-differs", "near", "standin", "unbound", "usa-only")
ABOUT = ("palstrings.py (M-160): the findings of the PAL text check that the baseline accepts; key = palstrings|class|file|cell id|"
         "sha1(literal)[:8]; found, honest-standin, absent-both and short are never listed. Regenerate with "
         "`python3 tools/portable/palstrings.py --write-baseline`.")

# ------------------------------------------------------------------------------------------------------------------ retail corpus
HDR = re.compile(r"^# \.(\w+):0x([0-9A-F]+) \| 0x([0-9A-F]+) \| size: 0x([0-9A-F]+)")
ESC = {"n": 10, "t": 9, "r": 13, '"': 34, "\\": 92, "a": 7, "b": 8, "f": 12, "v": 11, "'": 39, "?": 63}


def unstr(s):
    """Bytes of the body of a C/gas string literal (octal up to 3 digits, hex greedy)."""
    out = bytearray()
    i = 0
    while i < len(s):
        c = s[i]
        if c != "\\":
            out += c.encode("latin-1")
            i += 1
            continue
        i += 1
        c = s[i]
        if c == "x":
            j = i + 1
            while j < len(s) and s[j] in "0123456789abcdefABCDEF":
                j += 1
            out.append(int(s[i + 1:j] or "0", 16) & 255)
            i = j
        elif c in "01234567":
            j = i
            while j < len(s) and j < i + 3 and s[j] in "01234567":
                j += 1
            out.append(int(s[i:j], 8) & 255)
            i = j
        else:
            out.append(ESC.get(c, ord(c)))
            i += 1
    return bytes(out)


def _num(x, fmt, n):
    try:
        return struct.pack(fmt, float(x))
    except Exception:
        return b"\0" * n


def parse_asm(path):
    """Objects of one dtk asm file: [{name, sec, addr, size, data, rel[(offset, label)]}] (the parser of the M-160 study, sizes checked)."""
    objs = []
    cur = None
    hdr = None
    for line in open(path, encoding="latin-1"):
        line = line.rstrip("\n")
        m = HDR.match(line)
        if m:
            hdr = (m.group(1), int(m.group(3), 16), int(m.group(4), 16))
            continue
        if line.startswith(".obj "):
            cur = dict(name=line.split()[1].rstrip(","), sec=hdr[0], addr=hdr[1], size=hdr[2], data=bytearray(), rel=[])
            continue
        if line.startswith(".endobj"):
            cur["data"] = bytes(cur["data"])
            objs.append(cur)
            cur = None
            continue
        if cur is None:
            continue
        t = line.strip()
        if not t.startswith((".string", ".ascii")):
            t = t.split("#")[0].strip()
        d = cur["data"]
        if t.startswith(".string "):
            s = t[8:].strip()
            d += unstr(s[1:-1]) + b"\0"
        elif t.startswith(".ascii "):
            d += unstr(t[7:].strip()[1:-1])
        elif t.startswith(".byte "):
            d += bytes(int(x, 0) & 255 for x in t[6:].split(","))
        elif t.startswith(".2byte "):
            for x in t[7:].split(","):
                d += struct.pack(">H", int(x, 0) & 0xFFFF)
        elif t.startswith(".4byte "):
            for x in t[7:].split(","):
                x = x.strip()
                try:
                    d += struct.pack(">I", int(x, 0) & 0xFFFFFFFF)
                except ValueError:
                    cur["rel"].append((len(d), x))
                    d += b"\0\0\0\0"
        elif t.startswith(".8byte "):
            d += struct.pack(">Q", int(t[7:], 0) & 0xFFFFFFFFFFFFFFFF)
        elif t.startswith(".float "):
            d += _num(t[7:], ">f", 4)
        elif t.startswith(".double "):
            d += _num(t[8:], ">d", 8)
        elif t.startswith(".skip "):
            d += b"\0" * int(t[6:], 0)
    return objs


def orig_file(ver, module):
    if module == "main":
        return ROOT / "orig" / ver / "sys" / "main.dol"
    if module == "main_rel":
        return ROOT / "orig" / ver / "files" / "enemy_line" / "main.rel"
    return ROOT / "orig" / ver / "files" / f"{'fzp' if ver == 'GFZP01' else 'fze'}.{module}.rel"


def asm_files(ver):
    """{module: [asm paths]}: the data-like auto units that build/<ver>/config.json lists (the asm directories also hold stale files)."""
    cfg = json.loads((ROOT / "build" / ver / "config.json").read_text())
    res = {}

    def take(units, d, module):
        for u in units:
            n = u.get("name", "")
            if u.get("autogenerated") and re.search(r"_(data|rodata|sdata|sdata2)$", n):
                p = d / f"{n}.s"
                if p.exists():
                    res.setdefault(module, []).append(p)

    take(cfg["units"], ROOT / "build" / ver / "asm", "main")
    for m in cfg["modules"]:
        take(m["units"], ROOT / "build" / ver / m["name"] / "asm", m["name"])
    for v in res.values():
        v.sort()
    return res


def module_list():
    return ["main", "main_rel", "car_colchg", "customize", "interview", "movie", "movie_module", "option", "pilotpoint", "profile",
            "replay", "sample", "sel", "story", "title", "winning"]


def fingerprint(ver):
    h = hashlib.sha1()
    paths = [ROOT / "build" / ver / "config.json"] + [orig_file(ver, m) for m in module_list()] + [orig_file("GFZE01", m) for m in module_list()]
    for v in (ver, "GFZE01"):
        try:
            for ps in asm_files(v).values():
                paths += ps
        except (OSError, KeyError, ValueError):
            pass
    for p in paths:
        try:
            st = p.stat()
            h.update(f"{p}|{st.st_size}|{st.st_mtime_ns}\n".encode())
        except OSError:
            h.update(f"{p}|missing\n".encode())
    h.update(b"palstrings-corpus-v3")
    return h.hexdigest()


class Corpus:
    """mods[module] = {objs, by_name, runs (bytes -> (obj name, offset in obj)), raw (set of NUL runs of the PAL file), usa (set of NUL runs
    of the USA file), strs (sorted PAL text runs for the fuzzy match, lazy)}."""

    def __init__(self, mods, built):
        self.mods = mods
        self.built = built


def catalogue_runs(ver, asm_by_module, m):
    runs = set()
    for p in asm_by_module.get(m, []):
        for o in parse_asm(p):
            if o["sec"] in ("data", "rodata", "sdata", "sdata2"):
                runs.update(x for x in o["data"].split(b"\0") if x)
    return runs


def build_corpus(ver):
    asm = {}
    built = (ROOT / "build" / ver / "config.json").exists()
    if built:
        try:
            asm = asm_files(ver)
        except Exception as e:
            print(f"palstrings: build/{ver}/config.json unreadable ({e}): corpus is bytes only", file=sys.stderr)
            built = False
    usa_asm = {}
    if (ROOT / "build" / "GFZE01" / "config.json").exists():
        try:
            usa_asm = asm_files("GFZE01")
        except Exception:
            usa_asm = {}
    mods = {}
    nbad = 0
    for m in module_list():
        pf, uf = orig_file(ver, m), orig_file("GFZE01", m)
        if not pf.exists():
            continue
        raw = set(pf.read_bytes().split(b"\0"))
        raw.discard(b"")
        usa = set()
        if uf.exists():
            usa = set(uf.read_bytes().split(b"\0"))
            usa.discard(b"")
            if usa_asm:
                usa |= catalogue_runs("GFZE01", usa_asm, m)
        objs = []
        for p in asm.get(m, []):
            objs += parse_asm(p)
        by_name = {}
        runs = {}
        for o in sorted(objs, key=lambda o: (o["addr"], o["name"])):
            if len(o["data"]) != o["size"]:
                nbad += 1
            by_name.setdefault(o["name"], o)
            if o["sec"] in ("data", "rodata", "sdata", "sdata2"):
                off = 0
                for part in o["data"].split(b"\0"):
                    if part:
                        runs.setdefault(part, (o["name"], off))
                    off += len(part) + 1
        mods[m] = dict(objs=objs, by_name=by_name, runs=runs, raw=raw, usa=usa, strs=None)
    c = Corpus(mods, built)
    c.size_mismatch = nbad
    return c


def load_corpus(ver, rebuild=False):
    CACHE.mkdir(parents=True, exist_ok=True)
    fp = fingerprint(ver)
    cf_ = CACHE / f"corpus_{ver}.pkl"
    if not rebuild and cf_.exists():
        try:
            fp0, c = pickle.loads(cf_.read_bytes())
            if fp0 == fp:
                return c
        except Exception:
            pass
    c = build_corpus(ver)
    tmp = cf_.with_suffix(".tmp")
    tmp.write_bytes(pickle.dumps((fp, c), protocol=4))
    os.replace(tmp, cf_)
    return c


# ------------------------------------------------------------------------------------------------------------------ source side
TOK = re.compile(r'"(?:[^"\\\n]|\\.)*"|\'(?:[^\'\\\n]|\\.)*\'|[A-Za-z_$][A-Za-z0-9_$]*|0[xX][0-9a-fA-F]+[uUlL]*|\d[\w.]*|[=!<>]=|&&|\|\||<<|>>|->|\S')
MARK = re.compile(r'^#\s+(\d+)\s+"((?:[^"\\]|\\.)*)"')
HOSTCTX = {"_Static_assert", "__asm__", "__asm", "asm", "__attribute__", "__declspec", "__extension__"}
NOTYPE = {"static", "const", "extern", "volatile", "register", "struct", "union", "enum", "unsigned", "signed", "inline", "typedef"}
BASE_DEFS = ["-nostdinc", "-std=gnu11", "-w"]


def gcc_cmd(path, ver, mwcc):
    import portflags
    vd = portflags.version_defines(ver, declspec=not mwcc)
    signed_char, switch = portflags.pick("-fsigned-char"), portflags.pick("-D__SWITCH__")
    cmd = ["gcc", "-E"] + BASE_DEFS + signed_char + vd
    if mwcc:
        cmd += ["-D__MWERKS__=1"]
    else:
        cmd += switch
    cmd += ["-I", str(ROOT / "include"), "-I", str(ROOT / "build" / ver / "include"), str(path)]
    return cmd


def preprocess(path, ver, mwcc):
    p = subprocess.run(gcc_cmd(path, ver, mwcc), cwd=ROOT, capture_output=True)
    return p.returncode, p.stdout.decode("latin-1"), p.stderr.decode("latin-1", "replace")


def unquote(tok):
    return unstr(tok[1:-1])


def tokens_of(text, path):
    """[(token, line)] of the tokens that belong to `path` itself, and the number of string tokens that come from other files."""
    want = os.path.normpath(str(path))
    toks = []
    foreign = 0
    cur = None
    line = 0
    for raw in text.split("\n"):
        m = MARK.match(raw)
        if m:
            cur = os.path.normpath(m.group(2))
            line = int(m.group(1))
            continue
        if raw.startswith("#"):
            line += 1
            continue
        if cur == want:
            for t in TOK.findall(raw):
                toks.append((t, line))
        elif '"' in raw:
            foreign += raw.count('"') // 2
        line += 1
    return toks, foreign


def match_maps(toks):
    """Index of the matching close for each open ({ ( [), -1 when unbalanced."""
    mt = {}
    st = []
    pair = {"{": "}", "(": ")", "[": "]"}
    for i, (t, _) in enumerate(toks):
        if t in pair:
            st.append((i, pair[t]))
        elif t in ("}", ")", "]"):
            while st and st[-1][1] != t:
                st.pop()
            if st:
                mt[st.pop()[0]] = i
    return mt


def is_str(t):
    return t[0] == '"'


def join_strs(toks, i, j):
    """Bytes of the adjacent string literals toks[i:j] (all must be strings), first line."""
    return b"".join(unquote(toks[k][0]) for k in range(i, j))


def int_of(toks):
    """Value of a dimension expression made of one integer token (parenthesised or not), else None."""
    ts = [t for t, _ in toks if t not in "()"]
    if len(ts) == 1:
        try:
            return int(ts[0].rstrip("uUlL"), 0)
        except ValueError:
            return None
    return None


def leaf_value(seg):
    """('str', bytes, line) | ('ref', name) | ('other',) for the tokens of one initializer element, casts and `&` removed."""
    s = list(seg)
    # drop leading casts `( ... )` that are followed by more tokens
    while s and s[0][0] == "(":
        depth = 0
        k = 0
        while k < len(s):
            if s[k][0] == "(":
                depth += 1
            elif s[k][0] == ")":
                depth -= 1
                if depth == 0:
                    break
            k += 1
        if k + 1 >= len(s):
            break
        s = s[k + 1:]
    if s and s[0][0] == "&":
        s = s[1:]
    if s and all(is_str(t) for t, _ in s):
        return ("str", b"".join(unquote(t) for t, _ in s), s[0][1])
    if len(s) == 1 and re.match(r"[A-Za-z_]", s[0][0]):
        return ("ref", s[0][0])
    return ("other",)


def parse_init(toks, mt, a, b):
    """Initializer tokens toks[a:b] -> ('str', bytes, line) | ('ref', n) | ('other',) | ('brace', [nodes with optional index])."""
    if a < b and toks[a][0] == "{" and mt.get(a) == b - 1:
        nodes = []
        i = a + 1
        end = b - 1
        while i < end:
            # element: up to the next depth-0 comma
            j = i
            while j < end and toks[j][0] != ",":
                if toks[j][0] in "{([":
                    j = mt.get(j, j)
                j += 1
            idx = None
            k = i
            if k < j and toks[k][0] == "[":
                e = mt.get(k, k)
                idx = int_of(toks[k + 1:e])
                k = e + 1
            if k < j and toks[k][0] == ".":
                while k < j and toks[k][0] != "=":
                    k += 1
            if k < j and toks[k][0] == "=":
                k += 1
            if k < j:
                nodes.append((idx, parse_init(toks, mt, k, j)))
            i = j + 1
        return ("brace", nodes)
    return leaf_value(toks[a:b])


def declarator(toks, mt, a, b):
    """(name, dims, star, base words) of the head toks[a:b] of a declaration."""
    name = None
    dims = []
    star = False
    words = []
    i = a
    while i < b:
        t = toks[i][0]
        if t in HOSTCTX and i + 1 < b and toks[i + 1][0] == "(":
            i = mt.get(i + 1, i + 1) + 1
            continue
        if t == "(":
            # a function declarator or a parenthesised name: the name is inside or before it
            inner = declarator(toks, mt, i + 1, mt.get(i, b))
            if name is None and inner[0] and toks[i + 1][0] == "*":
                name = inner[0]
                star = True
            i = mt.get(i, i) + 1
            continue
        if t == "[":
            e = mt.get(i, i)
            if name is not None:
                dims.append(int_of(toks[i + 1:e]))
            i = e + 1
            continue
        if t == "*":
            star = True
        elif re.match(r"[A-Za-z_]", t):
            if t not in NOTYPE and not (name is None and False):
                if name is not None and not dims:
                    words.append(name)
                name = t
        i += 1
    return name, dims, star, words


def walk_leaves(node, path, out, dims):
    kind = node[0]
    if kind == "brace":
        pos = 0
        for idx, sub in node[1]:
            if idx is not None:
                pos = idx
            walk_leaves(sub, path + (pos,), out, dims)
            pos += 1
    else:
        out.append((path, node))


def slot_of(path, dims, seq):
    if dims and len(path) == len(dims) and all(d for d in dims):
        s = 0
        for p, d in zip(path, dims):
            s = s * d + p
        return s
    if len(path) == 1:
        return path[0]
    return seq


def body_literals(toks, mt, a, b, fn, out):
    """String literals of a function body toks[a:b] (outside host-only constructs)."""
    i = a
    seen = {}
    while i < b:
        t = toks[i][0]
        if t in HOSTCTX and i + 1 < b and toks[i + 1][0] == "(":
            e = mt.get(i + 1, i + 1)
            k = i + 2
            while k < e:
                if is_str(toks[k][0]):
                    j = k
                    while j < e and is_str(toks[j][0]):
                        j += 1
                    out.append(dict(kind="ctx", obj=fn, id=f"{fn}!{t}", lit=join_strs(toks, k, j), line=toks[k][1], slot=None))
                    k = j
                else:
                    k += 1
            i = e + 1
            continue
        if is_str(t):
            j = i
            while j < b and is_str(toks[j][0]):
                j += 1
            lit = join_strs(toks, i, j)
            h = hashlib.sha1(lit).hexdigest()[:8]
            n = seen.get(h, 0)
            seen[h] = n + 1
            out.append(dict(kind="fn", obj=fn, id=f"{fn}#{h}.{n}", lit=lit, line=toks[i][1], slot=None))
            i = j
            continue
        i += 1


def parse_cells(toks):
    """Cells of the token stream of one file: [{kind, obj, id, lit, line, slot, ...}] and `names`: {object: literal} for char objects."""
    mt = match_maps(toks)
    n = len(toks)
    cells = []
    strobj = {}
    objinfo = {}          # object name -> dict(dims, star, slots [(slot, lit|None, ref|None)])
    i = 0
    while i < n:
        t = toks[i][0]
        if t == ";":
            i += 1
            continue
        if t == "{":                      # K&R function body (its head ended at a `;`)
            e = mt.get(i, n - 1)
            body_literals(toks, mt, i + 1, e, "?", cells)
            i = e + 1
            continue
        j = i
        eq = None
        done = False
        while j < n:
            u = toks[j][0]
            if u in "([":
                j = mt.get(j, j) + 1
                continue
            if u == "=" and eq is None:
                eq = j
            elif u == "{":
                e = mt.get(j, n - 1)
                if eq is None and j > i and toks[j - 1][0] == ")":
                    name = declarator(toks, mt, i, j)[0] or "?"
                    # the function name: the identifier before the first depth-0 parameter list
                    for k in range(i, j):
                        if toks[k][0] == "(" and k > i and re.match(r"[A-Za-z_]", toks[k - 1][0]) and toks[k - 1][0] not in HOSTCTX:
                            name = toks[k - 1][0]
                            break
                    body_literals(toks, mt, j + 1, e, name, cells)
                    i = e + 1
                    done = True
                    break
                j = e + 1
                continue
            elif u == ";" or (u == "," and eq is not None):
                break
            j += 1
        if done:
            continue
        end = min(j, n)
        head_end = eq if eq is not None else end
        head = toks[i:head_end]
        if head and head[0][0] == "typedef":
            i = end + 1
            continue
        # strings in the head (asm labels, attributes, _Static_assert at file scope) are host-only
        k = i
        while k < head_end:
            if is_str(toks[k][0]):
                jj = k
                while jj < head_end and is_str(toks[jj][0]):
                    jj += 1
                ctxname = toks[i][0] if toks[i][0] in HOSTCTX else (declarator(toks, mt, i, head_end)[0] or "?")
                cells.append(dict(kind="ctx", obj=ctxname, id=f"{ctxname}!head", lit=join_strs(toks, k, jj), line=toks[k][1], slot=None))
                k = jj
            else:
                k += 1
        if eq is not None and head:
            name, dims, star, words = declarator(toks, mt, i, head_end)
            node = parse_init(toks, mt, eq + 1, end)
            if name and node[0] != "other":
                info = dict(dims=dims, star=star, slots=[])
                objinfo[name] = info
                if node[0] == "str":
                    kind = "ptr" if (star and not dims) else "obj"
                    strobj[name] = node[1]
                    info["slots"].append((0, node[1], None))
                    cells.append(dict(kind=kind, obj=name, id=name, lit=node[1], line=node[2], slot=0, dims=dims))
                elif node[0] == "ref":
                    info["slots"].append((0, None, node[1]))
                else:
                    leaves = []
                    walk_leaves(node, (), leaves, dims)
                    seq = 0
                    for path, leaf in leaves:
                        s = slot_of(path, dims, seq)
                        seq += 1
                        if leaf[0] == "str":
                            info["slots"].append((s, leaf[1], None))
                            cid = name + "".join(f".{p}" for p in path)
                            cells.append(dict(kind="tbl", obj=name, id=cid, lit=leaf[1], line=leaf[2], slot=s, dims=dims))
                        elif leaf[0] == "ref":
                            info["slots"].append((s, None, leaf[1]))
                        else:
                            info["slots"].append((s, None, None))
        i = end + 1
    return cells, strobj, objinfo


def read_file(rel, ver):
    """Parse one source file for both arms. Returns a dict of plain data (picklable, no corpus needed)."""
    path = ROOT / "src" / rel if not rel.startswith("src/") else ROOT / rel
    res = dict(file=rel, ok=False, err="", cells=[], strobj={}, objinfo={}, mwcc=None, foreign=0)
    try:
        raw = path.read_bytes()
    except OSError as e:
        res["err"] = f"unreadable: {e}"
        return res
    if b'"' not in raw:
        res["ok"] = True
        res["skipped"] = True
        return res
    rc, text, err = preprocess(path.relative_to(ROOT), ver, False)
    if rc != 0 or not text:
        res["err"] = (err.strip().splitlines() or ["gcc -E failed"])[0][:200]
        return res
    toks, foreign = tokens_of(text, path.relative_to(ROOT))
    cells, strobj, objinfo = parse_cells(toks)
    res.update(ok=True, cells=cells, strobj=strobj, objinfo=objinfo, foreign=foreign)
    rc, text, err = preprocess(path.relative_to(ROOT), ver, True)
    if rc == 0 and text:
        mt, _ = tokens_of(text, path.relative_to(ROOT))
        mc, _, _ = parse_cells(mt)
        res["mwcc"] = sorted({c["lit"] for c in mc})
    return res


# ------------------------------------------------------------------------------------------------------------------ which files
def default_files(ver):
    """([files], {file: set(modules)}): fragment files with the version in matching_for and the USA TUs the version's selection compiles."""
    frs = json.loads((ROOT / "config/GFZE01/regional_fragments.json").read_text())
    units = json.loads((ROOT / "config/GFZE01/units.json").read_text())
    files = {}
    for x in frs:
        if ver in x.get("matching_for", []):
            f = x.get("tu") or x.get("compile_source") or x["source"]
            files.setdefault(f, set()).add(x["module"])
    for x in units:
        if x.get("asm") or x.get("status") != "matching":
            continue
        if ver in x.get("matching_for", ["GFZE01", "GFZP01", "GFZJ01"]):
            f = x.get("tu") or x["source"]
            files.setdefault(f, set()).add(x["module"])
    keep = {f: m for f, m in files.items() if f.endswith(".c") and (ROOT / "src" / f).exists()}
    return sorted(keep), keep


def linked_files(ver):
    """Files whose every fragment entry is a data fragment (`data: true`, a `.data`/`.rodata` split of the PAL link): their bytes are
    compared with retail by `dtk shasum`, whatever this tool says."""
    frs = json.loads((ROOT / "config/GFZE01/regional_fragments.json").read_text())
    st = {}
    for x in frs:
        if ver in x.get("matching_for", []):
            f = x.get("tu") or x.get("compile_source") or x["source"]
            st[f] = st.get(f, True) and bool(x.get("data"))
    return {f for f, v in st.items() if v}


def modules_for(rel, known):
    rel = rel[4:] if rel.startswith("src/") else rel
    if rel in known:
        return known[rel]
    m = re.match(r"(?:rel/([A-Za-z0-9_]+)/|(dol)/)", rel)
    if m:
        return {"main" if m.group(2) else m.group(1)}
    return set()


# ------------------------------------------------------------------------------------------------------------------ classification
PH = re.compile(rb"(?<![A-Za-z])(?:GER|FRA|FRE|SPA|ITA)(?![A-Za-z])|(?:GERMAN|FRENCH|SPANISH|ITALIAN)\s*TEST")
IDENT = re.compile(rb"[A-Za-z_.$@][A-Za-z0-9_.$@]*")
HOSTLOG = re.compile(rb"fzgx|\.fzgxpool|^\.(?:data|rodata|sdata|sdata2|bss|sbss|text|init)$")
NORM = re.compile(rb"[\s.!?,;:\-_'\"]+")


def norm(b):
    return NORM.sub(b" ", b).strip().lower()


def text_of_run(b):
    t = sum(1 for c in b if 32 <= c < 127 or c in (9, 10) or c >= 0x80)
    return t >= 0.8 * len(b)


def pal_strings(c, m):
    d = c.mods[m]
    if d["strs"] is None:
        runs = set()
        for o in d["objs"]:
            if o["sec"] in ("data", "rodata", "sdata", "sdata2"):
                for part in o["data"].split(b"\0"):
                    if len(part) >= 3 and text_of_run(part):
                        runs.add(part)
        d["strs"] = sorted(runs)
        d["strs_dec"] = [r.decode("latin-1") for r in d["strs"]]
        d["norm"] = {}
        for r in d["strs"]:
            d["norm"].setdefault(norm(r), r)
    return d


def best_near(c, mods, lit):
    """(retail run, score) of the closest PAL run of the modules, or None: equal after normalisation or >= 90 % similar."""
    q = norm(lit)
    best = None
    for m in sorted(mods):
        if m not in c.mods:
            continue
        d = pal_strings(c, m)
        if q and q in d["norm"] and len(q) >= 3:
            return d["norm"][q], 100.0
        if len(lit) < 6:
            continue
        try:
            from rapidfuzz import fuzz, process
            r = process.extractOne(lit.decode("latin-1"), d["strs_dec"], scorer=fuzz.ratio, score_cutoff=90)
            if r and (best is None or r[1] > best[1]):
                best = (d["strs"][r[2]], float(r[1]))
        except ImportError:
            import difflib
            for s in d["strs"]:
                if abs(len(s) - len(lit)) > len(lit) // 8 + 2:
                    continue
                sc = difflib.SequenceMatcher(None, lit, s).ratio() * 100
                if sc >= 90 and (best is None or sc > best[1]):
                    best = (s, sc)
    return best


def resolve_retail_slot(c, mod, o, slot):
    """Retail text (bytes) the pointer at `slot` of the catalogue object `o` designates, or None."""
    for off, lab in o["rel"]:
        if off == slot * 4:
            lab = lab.strip()
            addend = 0
            m = re.match(r"^(\S+?)\s*\+\s*(0x[0-9A-Fa-f]+|\d+)$", lab)
            if m:
                lab, addend = m.group(1), int(m.group(2), 0)
            t = c.mods[mod]["by_name"].get(lab)
            if t is None:
                return None
            return t["data"][addend:].split(b"\0")[0]
    return None


def similar(a, b):
    """Equal after normalisation, or >= 90 % alike (the evidence that a name binding means the same object in both versions)."""
    a, b = a.rstrip(b"\0"), b.rstrip(b"\0")
    if a == b or (len(a) >= 3 and norm(a) == norm(b)):
        return True
    if len(a) < 6 or len(b) < 6:
        return False
    try:
        from rapidfuzz import fuzz
        return fuzz.ratio(a.decode("latin-1"), b.decode("latin-1")) >= 90
    except ImportError:
        import difflib
        return difflib.SequenceMatcher(None, a, b).ratio() >= 0.9


def trusted_names(c, mods, cells, objinfo):
    """Objects whose name binding is corroborated: at least one cell of the object equals (or nearly equals) the retail text its name
    designates. A name that coincides with a retail object of another meaning (module offsets differ in main_rel and title) is not
    trusted and the cell is judged by content only."""
    ok = set()
    for cell in cells:
        if cell["obj"] in ok or cell["kind"] == "ctx":
            continue
        b = bind(c, mods, cell, objinfo, None)
        if b is not None and similar(b[0], cell["lit"]):
            ok.add(cell["obj"])
    return ok


def bind(c, mods, cell, objinfo, trusted):
    """The retail text of the cell found by name (same module, same size / slot count), or None. Returns (bytes, retail object name).
    `trusted` (a set of names, see trusted_names) filters the bindings that nothing corroborates; None = no filter."""
    name = cell["obj"]
    if trusted is not None and name not in trusted:
        return None
    info = objinfo.get(name)
    for m in sorted(mods):
        if m not in c.mods:
            continue
        o = c.mods[m]["by_name"].get(name)
        if o is None or o["sec"] not in ("data", "rodata", "sdata", "sdata2"):
            continue
        dims = info["dims"] if info else []
        if cell["kind"] in ("obj",):
            n = dims[0] if len(dims) == 1 else None
            if n is not None and n == o["size"] and not o["rel"]:
                return o["data"].rstrip(b"\0"), o["name"]
        elif cell["kind"] in ("tbl", "ptr"):
            slots = o["size"] // 4
            total = 1
            ok = bool(dims)
            for d in dims:
                if not d:
                    ok = False
                total *= d or 1
            if cell["kind"] == "ptr" and not dims:
                ok, total = True, 1
            if ok and total == slots and o["rel"] and cell["slot"] is not None:
                t = resolve_retail_slot(c, m, o, cell["slot"])
                if t is not None:
                    return t, o["name"]
    return None


def glued_found(c, mods, lit):
    """The bytes `lit` + NUL exist in the module's PAL file right after binary data (a control byte before it, no NUL in between: a
    table or record glued to it): not a NUL-delimited run, but a string object of its own. A preceding text run (the literal is the
    tail of a longer string) does not count."""
    bl = c.__dict__.setdefault("_blobs", {})
    needle = lit + b"\0"
    for m in sorted(mods):
        if m not in c.mods:
            continue
        if m not in bl:
            bl[m] = orig_file("GFZP01", m).read_bytes()
        b = bl[m]
        i = b.find(needle)
        while i >= 0:
            if i == 0 or b[i - 1] == 0:
                return True
            pre = b[max(0, i - 64):i]
            pre = pre[pre.rfind(b"\0") + 1:]
            if any((ch < 32 and ch not in (9, 10, 13)) or ch == 127 for ch in pre):      # a control byte: binary data, not a string
                return True
            i = b.find(needle, i + 1)
    return False


SEVERITY = ["found", "honest-standin", "short", "absent-both", "near", "usa-only", "standin", "cell-differs", "unbound"]


def classify(c, mods, cell, objinfo, trusted, mwcc_lits):
    """-> (class, reason, retail name or ''). `mods`: the modules of the file. A literal with embedded NULs (a multi-string object, or
    trailing zero padding) is judged part by part (bytes between NULs); the worst part decides."""
    lit = cell["lit"].rstrip(b"\0")
    parts = [x for x in lit.split(b"\0") if x]
    if len(parts) <= 1 or cell["kind"] == "ctx":
        return classify1(c, mods, cell, lit, objinfo, trusted, mwcc_lits)
    if cell["kind"] == "obj":
        bound = bind(c, mods, cell, objinfo, trusted)
        if bound is not None and bound[0] == lit:
            return "found", "equal to the bound retail object", bound[1]
    worst = None
    for x in parts:
        r = classify1(c, mods, cell, x, objinfo, trusted, mwcc_lits, part=True)
        if worst is None or SEVERITY.index(r[0]) > SEVERITY.index(worst[0]):
            worst = r
    return worst


def classify1(c, mods, cell, lit, objinfo, trusted, mwcc_lits, part=False):
    if cell["kind"] == "ctx":
        return "absent-both", f"host-only context {cell['id'].split('!')[-1]}", ""
    bound = None if part else bind(c, mods, cell, objinfo, trusted)
    pal_raw = [c.mods[m]["raw"] for m in sorted(mods) if m in c.mods]
    usa_raw = [c.mods[m]["usa"] for m in sorted(mods) if m in c.mods]
    in_pal = any(lit in r for r in pal_raw) or any(lit in c.mods[m]["runs"] for m in sorted(mods) if m in c.mods)
    ph = bool(PH.search(lit))
    if bound is not None:
        btxt, bname = bound
        if lit == btxt:
            return ("honest-standin" if ph else "found"), "equal to the bound retail object", bname
        if not lit:
            return "standin", f"empty cell, retail {bname} holds \"{show(btxt, 40)}\"", bname
        if in_pal and not ph:
            return "cell-differs", f"bound {bname} holds \"{show(btxt, 40)}\", the literal exists elsewhere in PAL", bname
        if not in_pal and not ph:
            pass            # judged by content below, the bound object is named in the reason
    if len(lit) < 3 and bound is None:
        return "short", "shorter than 3 bytes, no binding", ""
    if not in_pal and len(lit) >= 3 and glued_found(c, mods, lit):
        return ("honest-standin" if ph else "found"), "exact bytes in the PAL file after a non-text object (no NUL before it)", ""
    if in_pal:
        name = ""
        for m in sorted(mods):
            r = c.mods.get(m, {}).get("runs", {}).get(lit)
            if r:
                name = f"{r[0]}+{r[1]:#x}"
                break
        return ("honest-standin" if ph else "found"), "exact PAL run", name
    bname = f" (bound {bound[1]} holds \"{show(bound[0], 40)}\")" if bound else ""
    if ph:
        return "standin", "language placeholder, absent from PAL" + bname, ""
    near = best_near(c, mods, lit)
    if near:
        r, sc = near
        nm = ""
        for m in sorted(mods):
            x = c.mods.get(m, {}).get("runs", {}).get(r)
            if x:
                nm = f"{x[0]}+{x[1]:#x}"
                break
        return "near", f"{sc:.0f}% PAL \"{show(r, 50)}\"" + bname, nm
    if any(lit in r for r in usa_raw):
        return "usa-only", "equal to a USA run, absent from PAL" + bname, ""
    if mwcc_lits is not None and lit not in mwcc_lits:
        return "absent-both", "host-only literal (not in the MWCC arm)", ""
    if IDENT.fullmatch(lit) or HOSTLOG.search(lit):
        return "absent-both", "identifier / section name / host log shape, in no image", ""
    runs_ = sorted(x for m in sorted(mods) if m in c.mods for x in c.mods[m]["raw"] if len(x) > len(lit) and lit in x)
    if runs_:
        where = ("only the tail of a longer PAL run (glued object?)" if any(x.endswith(lit) for x in runs_)
                 else "only inside a longer PAL run")
    else:
        other = [m for m, d in sorted(c.mods.items()) if m not in mods and lit in d["raw"]]
        where = f"only in PAL module {other[0]}" if other else "in no image and not host-only"
    return "unbound", where + bname, ""


def target_index(c, m):
    """{label: [(table object, slot)]} of the pointer tables of module `m` (every `.4byte label` of an object with relocations)."""
    d = c.mods[m]
    if "tidx" not in d:
        idx = {}
        for o in d["objs"]:
            for off, lab in o["rel"]:
                lab = lab.split("+")[0].strip()
                idx.setdefault(lab, []).append((o["name"], off // 4))
        d["tidx"] = idx
    return d["tidx"]


def anchor_row(c, mods, cells, results, ci):
    """Retail text of the empty cell `ci` of a table row, tied through the other cells of its row: (text, table object) or None.
    A non-empty cell of the row that is `found` or `near` a retail string object designates the retail table slot that points at that
    object; every anchor must agree on the table and on the slot of the row start."""
    cell = cells[ci]
    dims = cell.get("dims") or []
    if not dims or not dims[-1] or dims[-1] < 2 or cell["slot"] is None:
        return None
    ncol = dims[-1]
    row0 = cell["slot"] // ncol * ncol
    # the row start of the retail table must be the same for every anchor of the row
    per_anchor = {}
    for k, o in enumerate(cells):
        if o["obj"] != cell["obj"] or o["slot"] is None or o["slot"] // ncol * ncol != row0 or k == ci:
            continue
        r = results[k]
        if r[0] not in ("found", "near") or not r[2] or not r[2].endswith("+0x0"):
            continue
        lab = r[2].split("+")[0]
        s_ = set()
        for m in sorted(mods):
            if m in c.mods:
                for tobj, tslot in target_index(c, m).get(lab, []):
                    s_.add((m, tobj, tslot - (o["slot"] - row0)))
        per_anchor[k] = s_
    common = None
    for s_ in per_anchor.values():
        common = s_ if common is None else common & s_
    if not common:
        return None
    outs = {}
    for m, tobj, start in sorted(common):
        o = c.mods[m]["by_name"][tobj]
        slot = start + (cell["slot"] - row0)
        if slot < 0 or slot * 4 >= o["size"]:
            continue
        if not any(off == slot * 4 for off, _ in o["rel"]):
            outs[tobj] = b""
            continue
        t = resolve_retail_slot(c, m, o, slot)
        if t is not None:
            outs[tobj] = t
    if not outs:
        return None
    if len(set(outs.values())) == 1:           # every retail table that matches the row says the same
        tobj = sorted(outs)[0]
        return outs[tobj], tobj
    if cell["obj"] in outs:                      # several tables: the one of the same name (option's offsets coincide)
        return outs[cell["obj"]], cell["obj"]
    return None


def cell_key(file, cls, cell):
    h = hashlib.sha1(cell["lit"].rstrip(b"\0")).hexdigest()[:8]
    return f"palstrings|{cls}|{file}|{cell['id']}|{h}"


def show(b, n=48):
    s = b.decode("latin-1")
    s = "".join(ch if 32 <= ord(ch) < 127 else f"\\x{ord(ch):02x}" for ch in s)
    return (s[:n] + "...") if len(s) > n else s


# ------------------------------------------------------------------------------------------------------------------ --emit
def c_escape(b):
    out = []
    prev_q = False
    for k, ch in enumerate(b):
        c = chr(ch)
        if ch in (34, 92) or ch < 32 or ch >= 127:
            out.append(f"\\{ch:03o}")
        elif c == "?" and (k + 1 < len(b) and b[k + 1] == 63 or prev_q):
            out.append("\\077")
        else:
            out.append(c)
        prev_q = c == "?"
    return "".join(out)


def emit(c, sym, cols=None, module=None):
    cand = [(m, d["by_name"][sym]) for m, d in sorted(c.mods.items()) if sym in d["by_name"] and (module in (None, m))]
    if not cand:
        raise SystemExit(f"palstrings --emit: no PAL catalogue object named {sym}" + ("" if c.built else " (corpus: bytes only, build the tree first)"))
    if len(cand) > 1:
        raise SystemExit(f"palstrings --emit: {sym} exists in modules {[m for m, _ in cand]}; pass --module")
    m, o = cand[0]
    out = [f"/* {sym}: PAL {m}, {o['sec']} {o['addr']:#x}, size {o['size']:#x} (palstrings.py --emit) */"]
    if not o["rel"]:
        body = c_escape(o["data"])
        if len(o["data"]) and o["data"][-1] == 0:
            body = c_escape(o["data"][:-1])           # the array size supplies the final NUL
            n = len(o["data"])
        else:
            n = len(o["data"])
        # trailing zero padding stays implicit
        out.append(f'static char {sym}[{n:#x}] = "{body}";')
        return "\n".join(out)
    slots = o["size"] // 4
    if o["size"] % 4 or len(o["rel"]) < slots:
        # not a pointer table: strings with pointers in between (a record). Emit the bytes, name the pointer words.
        words = ", ".join(f"+{off:#x} {lab}" for off, lab in o["rel"])
        out.append(f"/* WARNING: not a plain pointer table; pointer words (zeroed below): {words} */")
        out.append(f'static char {sym}[{o["size"]:#x}] = "{c_escape(o["data"].rstrip(b"\0"))}";')
        return "\n".join(out)
    names = {off: lab for off, lab in o["rel"]}
    cells = []
    for s in range(slots):
        lab = names.get(s * 4)
        if lab is None:
            cells.append("0")
            continue
        lab = lab.strip()
        add = 0
        mm = re.match(r"^(\S+?)\s*\+\s*(0x[0-9A-Fa-f]+|\d+)$", lab)
        if mm:
            lab, add = mm.group(1), int(mm.group(2), 0)
        t = c.mods[m]["by_name"].get(lab)
        if t is None:
            cells.append(f"(char *){lab}")
        else:
            cells.append('"' + c_escape(t["data"][add:].split(b"\0")[0]) + '"')
    if cols is None:
        cols = 6 if slots % 6 == 0 else slots
    rows = slots // cols
    out.append(f"static char *{sym}[{rows}][{cols}] = {{" if rows > 1 else f"static char *{sym}[{slots}] = {{")
    for r in range(rows):
        out.append("    " + ", ".join(cells[r * cols:(r + 1) * cols]) + ",")
    out.append("};")
    return "\n".join(out)


# ------------------------------------------------------------------------------------------------------------------ main
def run(files, known, ver, jobs):
    t0 = time.time()
    fails = {}
    parsed = {}
    with cf.ProcessPoolExecutor(max_workers=jobs) as ex:
        futs = {f: ex.submit(read_file, f, ver) for f in files}
        for f in files:
            r = futs[f].result()
            if r["ok"]:
                parsed[f] = r
            else:
                fails[f] = r["err"]
    return parsed, fails, time.time() - t0


def main(argv=None):
    ap = argparse.ArgumentParser(description="PAL text cells of the C against the PAL retail bytes (M-160); see the module docstring")
    ap.add_argument("files", nargs="*")
    ap.add_argument("--version", default="GFZP01")
    ap.add_argument("--json")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--emit")
    ap.add_argument("--cols", type=int)
    ap.add_argument("--module")
    ap.add_argument("--all", action="store_true", help="list every cell, not only the findings")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--write-baseline", action="store_true")
    ap.add_argument("--baseline", default=str(BASELINE), help="baseline file (default state/portable/palstrings_baseline.json)")
    ap.add_argument("--rebuild-corpus", action="store_true")
    a = ap.parse_args(argv)
    ver = a.version
    if ver != "GFZP01" or not (ROOT / "orig" / ver).exists():
        print(f"palstrings: no retail image for {ver} under orig/ (only GFZP01 is checked)", file=sys.stderr)
        return 2
    t0 = time.time()
    c = load_corpus(ver, a.rebuild_corpus)
    if a.emit:
        print(emit(c, a.emit, a.cols, a.module))
        return 0
    allfiles, known = default_files(ver)
    linked = linked_files(ver)
    files = sorted({(f[4:] if f.startswith("src/") else f) for f in a.files}) if a.files else allfiles
    parsed, fails, tpar = run(files, known, ver, max(1, a.jobs))
    rows = []
    stats = {}
    for f in sorted(parsed):
        r = parsed[f]
        mods = modules_for(f, known)
        mw = set(r["mwcc"]) if r["mwcc"] is not None else None
        n = {}
        seen = set()
        trusted = trusted_names(c, mods, r["cells"], r["objinfo"])
        res = [classify(c, mods, cell, r["objinfo"], trusted, mw) for cell in r["cells"]]
        if f in linked:
            res = [(x[0], x[1], x[2]) if x[0] in ("found", "honest-standin", "absent-both") else
                   ("found", "data fragment: the PAL link compares its bytes with retail (was " + x[0] + ")", x[2]) for x in res]
        for ci, cell in enumerate(r["cells"]):
            if res[ci][0] == "short" and not cell["lit"].rstrip(b"\0") and cell["kind"] == "tbl":
                an = anchor_row(c, mods, r["cells"], res, ci)
                if an is not None:
                    txt, tobj = an
                    if txt:
                        res[ci] = ("standin", f"empty cell, anchored retail {tobj} holds \"{show(txt, 40)}\"", tobj)
                    else:
                        res[ci] = ("found", "empty cell, the anchored retail slot is empty too", tobj)
        for ci, cell in enumerate(r["cells"]):
            cls, why, rn = res[ci]
            key = cell_key(f, cls, cell)
            if key in seen:
                key += f"|dup{len([k for k in seen if k.startswith(key)])}"
            seen.add(key)
            rows.append(dict(file=f, line=cell["line"], cls=cls, kind=cell["kind"], cell=cell["id"], lit=show(cell["lit"], 200), key=key,
                             reason=why, retail=rn, modules=sorted(mods)))
            n[cls] = n.get(cls, 0) + 1
        stats[f] = n
    findings = [r for r in rows if r["cls"] in FINDINGS]
    tot = {}
    for r in rows:
        tot[r["cls"]] = tot.get(r["cls"], 0) + 1
    # report
    print(f"corpus: {'asm catalogue + raw bytes' if c.built else 'bytes only'}; files {len(files)}, parsed {len(parsed)}, "
          f"preprocess failures {len(fails)}, cells {len(rows)}")
    for f, n in sorted(stats.items(), key=lambda kv: (-sum(v for k, v in kv[1].items() if k in FINDINGS), kv[0])):
        if a.all or any(k in FINDINGS for k in n) or a.files:
            print(f"  {f}: " + ", ".join(f"{k} {v}" for k, v in sorted(n.items())))
    for f in sorted(fails):
        print(f"  PREPROCESS FAIL {f}: {fails[f]}")
    print("classes: " + ", ".join(f"{k} {v}" for k, v in sorted(tot.items())))
    for r in (rows if a.all else findings):
        print(f"{r['file']}:{r['line']}: {r['cls']}: {r['cell']}: '{r['lit'][:48]}'  [{r['reason'][:70]}]" + (f" -> {r['retail']}" if r["retail"] else ""))
    if a.json:
        Path(a.json).write_text(json.dumps(dict(rows=rows, fails=fails, classes=tot), indent=1, sort_keys=True, ensure_ascii=True))
    keys = {r["key"]: dict(**{"class": r["cls"]}, reason=r["reason"][:120]) for r in findings}
    if a.write_baseline:
        bl = Path(a.baseline)
        bl.parent.mkdir(parents=True, exist_ok=True)
        bl.write_text(json.dumps(dict(about=ABOUT, keys=dict(sorted(keys.items()))), indent=1, sort_keys=True, ensure_ascii=True) + "\n")
        print(f"baseline written: {len(keys)} key(s)")
    print(f"time {time.time() - t0:.0f}s (parse {tpar:.0f}s)")
    if a.check:
        base = json.loads(Path(a.baseline).read_text())["keys"] if Path(a.baseline).exists() else {}
        scope = {f for f in files} if a.files else None
        new = sorted(k for k in keys if k not in base)
        stale = sorted(k for k in base if k not in keys and (scope is None or k.split("|")[2] in scope))
        for k in new:
            print(f"NEW   {k}  {keys[k]['reason']}")
        for k in stale[:20]:
            print(f"STALE {k} (fixed or moved: the baseline can drop it)")
        if len(stale) > 20:
            print(f"STALE ... {len(stale) - 20} more")
        print(f"palstrings --check: {len(new)} new finding(s), {len(stale)} stale baseline key(s), {len(keys) - len(new)} baselined")
        return 1 if new else 0
    return 0


if __name__ == "__main__":
    sys.exit(main())
