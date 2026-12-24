#!/usr/bin/env python3
"""Disc tables stored as bytes (or words) and read through a `struct` view (M-117 / M-118 / M-125 class).

`blobword_audit.py` finds byte-initialised objects (`const u8 t[164] = {0,0,0,1,...}`, or a generated struct with
`u8 pad_*` leaves holding disc bytes) that are read as *scalar* words. MWCC on the big-endian GameCube reads the
bytes as words and gets the retail value; the little-endian port reads them byte-swapped. The racepath lot found
(M-125: `lbl_1_rodata_8180`, a 0..40 table stored `const u8[164]` and copied by archive.c as a `MappingTable`
of `s32 values[41]`) that blobword misses every reader that is a `struct`, a typedef, or an alias of a scalar:

  S-cast     a cast of the object (`(T *)obj`, `(T *)&obj`, `(T *)((u8 *)&obj + k)`, `obj.pad_x + k` under a cast)
             to a pointer to a non-scalar or aliased type T whose layout holds multi-byte members;
  S-copy     the same with a leading dereference: a by-value struct copy `T t = *(T *)&obj;`;
  S-extern   `extern T obj;` / `extern T obj[N];` in some file where T is not the type of the definition (a struct
             over a `u8[]` object, a scalar over a `u8` object without `[`: blobword only sees scalar arrays);
             every member read through such a declaration reads the bytes natively;
  S-word     the reverse (disc words stored as `u16/u32/s32` arrays read by a struct with narrower members: the
             M-084 strings / bytes stored as words); reported as S-cast / S-extern on a `word-array` object.

Member reads (`obj.m` of an extern struct, `p->m` of a pointer returned by the cast) are covered by the extern /
cast rows: the view is the finding, the members are what it exposes.

Textual scan (no libclang; 2-3 minutes over the tree on a loaded machine, much less with `--only OBJECT`). The engine (object collection, `__MWERKS__` line filtering,
governing cast, visibility) is `blobword_audit.py`'s, imported unchanged. Struct layouts come from every
`struct`/`union`/`typedef` found in `src/` and `include/` (leaf member widths only, not offsets).

Severity:
  HIGH    the object is defined in bytes (`u8` array), some aligned group of its bytes changes value when
          byte-swapped, the view holds a multi-byte member (or a scalar wider than a byte) and no FZGX_BE* /
          bswap appears on the line or around the use of the view;
  MEDIUM  the view's layout cannot be resolved, the object is a generated struct with byte leaves read through a
          *different* struct with multi-byte members (the leaves may or may not overlap), a word array read
          through narrower members, or a HIGH row whose function converts with FZGX_BE* elsewhere;
  LOW     the view has only byte members (GXColor), every aligned group of the bytes is a palindrome, or a
          mitigated MEDIUM. Shown with --all.

False positives to expect: a struct view whose multi-byte members never overlap non-palindromic bytes; a view
that is only passed on to a byte copy; objects the host converts in place at start-up.

Validation (decomp root):
  --rev 7820bc83~1 --only lbl_1_rodata_8180   (the text before the M-125 retyping) reports archive.c: 3 S-copy HIGH (MappingTable, Copy160, Table) and 2 S-extern
                                         HIGH (`extern Tbl`); the tree after it (object retyped `const s32[41]`)
                                         reports nothing.

Owner / offset aliases (`X__fzgx_owner + K`, `X__fzgx_offset_HEX`, the `__asm__("X")` externs of per-function
scaffolding) are followed back to X: blobword_audit does not see them, so scalar-array views through an alias are
reported here too.

A view in a USA file of an object whose byte definition is a PAL/JP data fragment (`regional/*.c`, `*_regional.c`) is not a row: the
two are never linked together (lbl_3_rodata_260 is `const f32 = 100.0f` for USA and `u8[4]` for PAL, r820).

LOW rows worth reading although harmless for byte order: "multi-byte members lie past the object" is a view that
reaches the neighbouring objects (the X-retail / M-043 class: the port links every object alone).

Usage (decomp root):
  python3 tools/portable/blobstruct_audit.py [--only SUBSTR] [--rev REV] [--all] [--json OUT] [--md OUT]
  --only SUBSTR   report objects, files or struct names containing SUBSTR
  --rev REV       read the sources from a git revision instead of the working tree
  --all           also print LOW rows
  --json/--md     write the findings
Exit status: 0 (findings are a report, not a failure).
"""
import io
import json
import re
import subprocess
import sys
import tarfile
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import blobword_audit as B  # noqa: E402  (imported, never modified)

SCALAR_W = {}
for _n in ("u8", "s8", "char", "uchar", "bool", "vu8", "vs8"):
    SCALAR_W[_n] = 1
for _n in ("u16", "s16", "short", "ushort", "vu16", "vs16", "wchar_t"):
    SCALAR_W[_n] = 2
for _n in ("u32", "s32", "int", "uint", "unsigned", "long", "ulong", "f32", "float", "uptr", "sptr", "BOOL",
           "vu32", "vs32", "vf32", "size_t", "ptrdiff_t"):
    SCALAR_W[_n] = 4
for _n in ("u64", "s64", "f64", "double", "vu64", "vs64", "OSTime"):
    SCALAR_W[_n] = 8
SCALAR_W["void"] = 0
QUALS = {"const", "volatile", "static", "extern", "register", "signed", "struct", "union", "enum", "inline"}
DEFTYPE_QUALS = QUALS | {"signed"}
COMMENT_RE = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
AGG_RE = re.compile(r"\b(struct|union)\s*([A-Za-z_]\w*)?\s*\{")
ENUM_RE = re.compile(r"\benum\s*([A-Za-z_]\w*)?\s*\{")
TYPEDEF_ALIAS_RE = re.compile(r"\btypedef\s+([^;{}()]*?)\s*(\*?)\s*([A-Za-z_]\w*)\s*((?:\[[^\]]*\]\s*)*);")
TYPEDEF_FNPTR_RE = re.compile(r"\btypedef\s+[^;{}]*?\(\s*\*\s*([A-Za-z_]\w*)\s*\)[^;{}]*;")
EXT_RE = re.compile(r"\bextern\s+((?:(?:const|volatile|struct|union|enum|unsigned|signed)\s+)*[A-Za-z_]\w*)"
                    r"\s*(\*+)?\s*([A-Za-z_]\w*)\s*(\[[^\]]*\])?\s*(?:__asm__\s*\([^)]*\)\s*)?(?:__attribute__\s*\(\(.*?\)\)\s*)?;")
CAST_BASE_RE = re.compile(r"\(\s*((?:(?:const|volatile|struct|union|enum|unsigned|signed)\s+)*)([A-Za-z_]\w*)")
SEV_ORDER = {"HIGH": 0, "MEDIUM": 1, "LOW": 2}


class Layouts:
    """Leaf member widths of every aggregate / alias in the tree."""

    def __init__(self, files):
        self.aggs = defaultdict(list)   # name -> [[path, body text, members or None, is_union]]
        self.alias = {}                 # typedef name -> (base text, is_pointer, is_array)
        self.enums = set()
        self.cache = {}
        for path, text in files.items():
            self._scan(path, COMMENT_RE.sub(" ", text))

    # -- parsing
    def _scan(self, path, t):
        for m in AGG_RE.finditer(t):
            end = B.matching_brace(t, m.end() - 1)
            if end < 0:
                continue
            body = t[m.end():end]
            tail = re.match(r"\s*([^;{}]*);", t[end + 1:end + 200])
            names = []
            before = t[max(0, m.start() - 12):m.start()]
            if m.group(2):
                names.append(m.group(2))
            if re.search(r"\btypedef\s*$", before) and tail:
                for d in tail.group(1).split(","):
                    dm = re.search(r"([A-Za-z_]\w*)\s*(\[[^\]]*\])?\s*$", d)
                    if dm:
                        names.append(dm.group(1))
            if not names:
                continue
            for n in names:
                self.aggs[n].append([path, body, None, m.group(1) == "union"])   # members are parsed on first use
        for m in ENUM_RE.finditer(t):
            end = B.matching_brace(t, m.end() - 1)
            if end < 0:
                continue
            if m.group(1):
                self.enums.add(m.group(1))
            before = t[max(0, m.start() - 12):m.start()]
            tail = re.match(r"\s*([A-Za-z_]\w*)\s*;", t[end + 1:end + 100])
            if tail and re.search(r"\btypedef\s*$", before):
                self.enums.add(tail.group(1))
        for m in TYPEDEF_ALIAS_RE.finditer(t):
            base = m.group(1).strip()
            if not base or base.endswith(("struct", "union", "enum")):
                continue
            self.alias.setdefault(m.group(3), (base, bool(m.group(2)), bool(m.group(4))))
        for m in TYPEDEF_FNPTR_RE.finditer(t):
            self.alias.setdefault(m.group(1), ("void", True, False))

    def _members(self, body, path):
        """[(name, type_text, is_pointer, is_array, inline_members)] for one aggregate body."""
        out = []
        depth, start, parts = 0, 0, []
        for i, c in enumerate(body):
            if c == "{":
                depth += 1
            elif c == "}":
                depth -= 1
            elif c == ";" and depth == 0:
                parts.append(body[start:i])
                start = i + 1
        for decl in parts:
            decl = decl.strip()
            if not decl:
                continue
            inline = None
            bm = decl.find("{")
            if bm >= 0:
                be = B.matching_brace(decl, bm)
                if be < 0:
                    continue
                kw = re.match(r"\s*(?:typedef\s+)?(struct|union)\b", decl)
                inline = (kw.group(1) if kw else "struct", self._members(decl[bm + 1:be], path))
                decl = decl[:bm] + " __inline__ " + decl[be + 1:]
            decl = re.sub(r"\s*:\s*\d+\s*$", "", decl)
            pieces, d, s = [], 0, 0
            for i, c in enumerate(decl):
                if c == "(":
                    d += 1
                elif c == ")":
                    d -= 1
                elif c == "," and d == 0:
                    pieces.append(decl[s:i])
                    s = i + 1
            pieces.append(decl[s:])
            first = pieces[0]
            if "(" in first and "*" in first:   # function pointer member
                nm = re.search(r"\(\s*\*+\s*([A-Za-z_]\w*)", first)
                out.append((nm.group(1) if nm else "?", "void", True, [], None))
                continue
            fm = re.match(r"^(.*?)([A-Za-z_]\w*)\s*((?:\[[^\]]*\]\s*)*)$", first.strip(), re.S)
            if not fm:
                out.append(("?", first, False, [], None))
                continue
            tp = fm.group(1)
            ptr = "*" in tp
            base = re.sub(r"[*]", " ", tp).strip()
            out.append((fm.group(2), base, ptr, re.findall(r"\[([^\]]*)\]", fm.group(3)), inline))
            for extra in pieces[1:]:
                em = re.match(r"^\s*(\**)\s*([A-Za-z_]\w*)\s*((?:\[[^\]]*\]\s*)*)$", extra)
                if em:
                    out.append((em.group(2), base, ptr or bool(em.group(1)),
                                re.findall(r"\[([^\]]*)\]", em.group(3)), None))
        return out

    # -- queries
    @staticmethod
    def strip(t):
        toks = [w for w in re.findall(r"[A-Za-z_]\w*", t) if w not in QUALS]
        return toks[-1] if toks else ""

    def canon(self, t):
        """Final tag/typedef name of `t` after following struct aliases (`typedef struct X Y;` -> X)."""
        t = self.strip(t)
        seen = set()
        while t in self.alias and t not in seen and not self.alias[t][1] and not self.alias[t][2]:
            seen.add(t)
            nt = self.strip(self.alias[t][0])
            if not nt:
                break
            t = nt
        return t

    def members_of(self, tname, path):
        """The members of aggregate/alias `tname` or None."""
        tname = self.strip(tname)
        seen = set()
        while tname in self.alias and tname not in seen:
            seen.add(tname)
            base, ptr, _arr = self.alias[tname]
            if ptr:
                return None
            tname = self.strip(base)
        defs = self.aggs.get(tname)
        if not defs:
            return None
        pick = [d for d in defs if d[0] == path] or defs
        if pick[0][2] is None:
            pick[0][2] = self._members(pick[0][1], path)
        return pick[0][2]

    def widths(self, raw, path, ptr=False, depth=0):
        """Set of leaf scalar widths of the type text `raw`, or None when unresolved."""
        if ptr:
            return {4}
        key = (raw, path)
        if key in self.cache:
            return self.cache[key]
        self.cache[key] = None   # break cycles
        res = self._widths(raw, path, depth)
        self.cache[key] = res
        return res

    def _widths(self, raw, path, depth):
        if depth > 12:
            return None
        t = self.strip(raw)
        words = re.findall(r"[A-Za-z_]\w*", raw)
        if "unsigned" in words or "signed" in words:
            if t == "char":
                return {1}
            if t == "short":
                return {2}
            return {4}
        if t in SCALAR_W:
            return {SCALAR_W[t]} if SCALAR_W[t] else set()
        if t in ("Vec", "Vec3", "Mtx", "Mtx44", "Quaternion", "Point3d", "Vec2"):
            return {4}
        if t in self.enums:
            return {4}
        if t in self.alias:
            base, ptr, _arr = self.alias[t]
            return self.widths(base, path, ptr, depth + 1)
        mem = self.members_of(t, path)
        if mem is None:
            return None
        return self._widths_members(mem, path, depth + 1)

    def _widths_members(self, mem, path, depth):
        ws = set()
        for name, tp, ptr, arr, inline in mem:
            if name.startswith("pad"):
                continue   # generated padding: bytes nobody names
            sub = self._widths_members(inline[1], path, depth + 1) if inline is not None \
                else self.widths(tp, path, ptr, depth + 1)
            if sub is None:
                return None
            ws |= sub
        return ws

    # -- retail (ILP32, MWCC) layout: (size, align, leaves) with leaves [(offset, length, element width)]
    def _dim(self, text, path):
        t = text.strip()
        if not t:
            return 0

        def sz(m):
            inner = m.group(1).strip()
            if "*" in inner:
                return "4"
            lay = self.layout(inner, path)
            return str(lay[0]) if lay else "X"
        t = re.sub(r"sizeof\s*\(([^()]*)\)", sz, t)
        t = re.sub(r"\b(0[xX][0-9a-fA-F]+|\d+)[uUlL]*\b", lambda m: str(int(m.group(1), 0)), t)
        if not re.fullmatch(r"[\d\s+\-*()%]*(?:/[\d\s+\-*()%/]*)?", t):
            return None
        try:
            return int(eval(t.replace("/", "//"), {"__builtins__": {}}))
        except Exception:
            return None

    def layout(self, raw, path, ptr=False, depth=0):
        if ptr:
            return (4, 4, [(0, 4, 4)])
        key = ("L", raw, path)
        if key in self.cache:
            return self.cache[key]
        self.cache[key] = None
        res = self._layout(raw, path, depth)
        self.cache[key] = res
        return res

    def _layout(self, raw, path, depth):
        if depth > 12:
            return None
        t = self.strip(raw)
        words = re.findall(r"[A-Za-z_]\w*", raw)
        w = None
        if "unsigned" in words or "signed" in words:
            w = {"char": 1, "short": 2}.get(t, 4)
        elif t in SCALAR_W:
            w = SCALAR_W[t]
        elif t in self.enums:
            w = 4
        if w is not None:
            return (0, 1, []) if w == 0 else (w, min(w, 8), [(0, w, w)])
        fixed = {"Vec": 12, "Vec3": 12, "Mtx": 48, "Mtx44": 64, "Quaternion": 16, "Vec2": 8, "Point3d": 12}
        if t in fixed:
            return (fixed[t], 4, [(0, fixed[t], 4)])
        if t in self.alias:
            base, aptr, arr = self.alias[t]
            if arr:
                return None
            return self.layout(base, path, aptr, depth + 1)
        defs = self.aggs.get(t)
        if not defs:
            return None
        pick = [d for d in defs if d[0] == path] or defs
        if pick[0][2] is None:
            pick[0][2] = self._members(pick[0][1], path)
        return self._layout_members(pick[0][2], pick[0][3], path, depth + 1)

    def _layout_members(self, mem, is_union, path, depth):
        off, align, size, leaves = 0, 1, 0, []
        for name, tp, ptr, dims, inline in mem:
            if inline is not None:
                el = self._layout_members(inline[1], inline[0] == "union", path, depth + 1)
            else:
                el = self.layout(tp, path, ptr, depth + 1)
            if el is None:
                return None
            n = 1
            for d in dims:
                v = self._dim(d, path)
                if v is None:
                    return None
                n *= v
            esz, eal, elv = el
            start = 0 if is_union else (off + eal - 1) // eal * eal
            if len(elv) * n > 20000:
                return None
            if len(elv) == 1 and n > 1 and elv[0][0] == 0 and elv[0][1] == esz:
                leaves.append((start, esz * n, elv[0][2]))
            else:
                for k in range(n):
                    for lo, ll, lw in elv:
                        leaves.append((start + k * esz + lo, ll, lw))
            align = max(align, eal)
            end = start + esz * n
            if is_union:
                size = max(size, end)
            else:
                off = end
                size = end
        size = (size + align - 1) // align * align
        return (size, align, leaves)

    def member_is_array(self, tname, path, member):
        mem = self.members_of(tname, path)
        if mem is None:
            return None
        for name, tp, ptr, arr, inline in mem:
            if name == member:
                return arr
        return None


def host_view(files):
    """The files with every line a non-MWCC compiler does not see (`#ifdef __MWERKS__` branches) blanked, so a
    scaffold definition kept only for MWCC does not stand for the object the host links."""
    out = {}
    for path, text in files.items():
        if path.endswith(".c") and "__MWERKS__" in text:
            live = {no for no, _ in B.live_lines(text)}
            out[path] = "\n".join(l if i in live else "" for i, l in enumerate(text.split("\n"), 1))
        else:
            out[path] = text
    return out


def ascii_text(o, files):
    """True when every non-zero byte of the byte object's initialiser is printable ASCII (a string kept as `u8[]`; tab/newline allowed)."""
    text = files[o["file"]]
    m = None
    for cand in B.DEF_RE.finditer(text):
        if cand.group(2) == o["name"]:
            m = cand
            break
    if not m:
        return False
    end = B.matching_brace(text, m.end() - 1)
    vals = [v for v in B.byte_values(text[m.end() - 1:end + 1]) if v]
    return bool(vals) and all(0x20 <= v < 0x7F or v in (0x09, 0x0A, 0x0D) for v in vals)


def def_info(o, files, cache):
    """(type name, array dims, initialiser byte count) of the definition of object `o`."""
    key = o["file"]
    if key not in cache:
        cache[key] = {m.group(2): m for m in B.DEF_RE.finditer(files[key])}
    m = cache[key].get(o["name"])
    if not m:
        return "", [], 0
    head = re.sub(r"__declspec\s*\([^)]*\)", " ", m.group(1))
    toks = [w for w in re.findall(r"[A-Za-z_]\w*", head) if w not in DEFTYPE_QUALS]
    end = B.matching_brace(files[key], m.end() - 1)
    count = len(B.byte_values(files[key][m.end() - 1:end + 1])) if end > 0 else 0
    return (toks[-1] if toks else ""), re.findall(r"\[([^\]]*)\]", m.group(3) or ""), count


def collect_word_objects(files):
    """Integer arrays (u16/s16/u32/s32) initialised with plain numbers in data units: disc words stored as words."""
    out = {}
    for path, text in files.items():
        if not path.endswith(".c") or "data/" not in path:
            continue
        depth_at = B.brace_depths(text)
        for m in B.DEF_RE.finditer(text):
            tail = re.findall(r"[A-Za-z_]\w*", re.sub(r"__declspec\s*\([^)]*\)", " ", m.group(1)))
            tail = [w for w in tail if w not in DEFTYPE_QUALS]
            if not tail or tail[-1] not in ("u16", "s16", "u32", "s32") or not m.group(3):
                continue
            if "extern" in text[m.start():m.end()] or depth_at(m.start()) != 0:
                continue
            brace = m.end() - 1
            end = B.matching_brace(text, brace)
            if end < 0:
                continue
            init = text[brace + 1:end]
            if not re.fullmatch(r"[\s,0-9a-fA-FxXuUlL+\-]*", init):
                continue
            vals = [int(v, 0) for v in B.NUM_RE.findall(init)]
            if not vals or not any(vals):
                continue
            name = m.group(2)
            line = text.count("\n", 0, m.start()) + 1
            out.setdefault(name, dict(name=name, kind="word-array", file=path, line=line,
                                      nonzero=sum(1 for v in vals if v),
                                      static=bool(re.search(r"\bstatic\b", m.group(0))), swap_changes=True,
                                      elem=SCALAR_W[tail[-1]]))
    return out


def all_casts(prefix):
    """Every pointer cast in `prefix` whose operand still reaches the end of `prefix` (blobword's rule)."""
    res = []
    for cm in B.ANYCAST_RE.finditer(prefix):
        between = prefix[cm.end():]
        depth, ok = 0, True
        for c in between:
            if c == "(":
                depth += 1
            elif c == ")":
                depth -= 1
                if depth < 0:
                    ok = False
                    break
            elif c in ",;?:=" and depth == 0:
                ok = False
                break
        if ok and len(between) < 120:
            res.append(cm)
    return res


def function_text(lines, no):
    """Text of the function containing 1-based line `no` (between the `}` lines in column 0)."""
    a = no - 1
    while a > 0 and not lines[a].startswith("}"):
        a -= 1
    b = no
    while b < len(lines) and not lines[b].startswith("}"):
        b += 1
    return lines[a:b]


def classify(o, widths, ov="unknown"):
    """(severity, note) of a view with leaf widths `widths` over object `o`; severity None: not a finding.
    `ov` is the retail-offset overlap of the view's multi-byte members with the object (view_overlap)."""
    if o["kind"] == "word-array":
        if widths is None:
            return "MEDIUM", ""
        return ("MEDIUM", "") if widths and min(widths) < o["elem"] else (None, "")
    if widths is None:
        return "MEDIUM", ""
    multi = any(w > 1 for w in widths)
    if not multi:
        return "LOW", "byte members only"
    if ov == "beyond":
        return "LOW", "multi-byte members lie past the object"
    if ov == "typed":
        return "LOW", "multi-byte members only over typed members of the definition"
    if o["kind"] == "byte-array":
        return ("HIGH" if o["swap_changes"] else "LOW"), ""
    return "MEDIUM", "overlaps byte leaves" if ov == "real" else ""


def view_overlap(o, info, lay, known, start=0):
    """'real' / 'typed' / 'beyond' / 'none' / 'unknown': where the view's multi-byte leaves land in the object."""
    size, dleaves = info
    if lay is None or size is None or not known:
        return "unknown"
    multi = [(a + start, l, w) for a, l, w in lay[2] if w > 1]
    if not multi:
        return "none"
    inside = [x for x in multi if x[0] < size]
    if not inside:
        return "beyond"
    if o["kind"] == "byte-array":
        return "real"
    if dleaves is None:
        return "unknown"
    bytes_ = [(a, a + l) for a, l, w in dleaves if w == 1]
    for a, l, w in inside:
        if any(a < b1 and a + l > b0 for b0, b1 in bytes_):
            return "real"
    return "typed"


def row(check, sev, path, no, func, o, view, widths, line, note):
    return dict(check=check, sev=sev, file=path, line=no, func=func, object=o["name"], kind=o["kind"],
                defined=f"{o['file']}:{o['line']}", view=view,
                widths=sorted(widths) if widths is not None else None, note=note, text=line.strip()[:200])


def scan(files, objs, layouts, only, hv):
    ident_re = re.compile(r"[A-Za-z_]\w*")
    dcache, rows = {}, []
    dinfo = {n: (("", [], 0) if o["kind"] == "word-array" else def_info(o, hv, dcache)) for n, o in objs.items()}
    dtypes = {n: d[0] for n, d in dinfo.items()}
    ocache = {}

    def objinfo(n):
        """(size in bytes, leaves) of object `n` in the retail layout; None where unresolved."""
        if n in ocache:
            return ocache[n]
        o, (dt, dims, count) = objs[n], dinfo[n]
        cnt = 1
        for d in dims:
            v = layouts._dim(d, o["file"])
            cnt = None if v is None or cnt is None else cnt * (v or 0)
        res = (None, None)
        if o["kind"] == "byte-array":
            res = (max(cnt or 0, count) or None, None)
        elif o["kind"] == "byte-leaves" and cnt:
            lay = layouts.layout(dt, o["file"])
            if lay and lay[0] * cnt * max(1, len(lay[2])) < 50000:
                res = (lay[0] * cnt, [(k * lay[0] + a, l, w) for k in range(cnt) for a, l, w in lay[2]])
        ocache[n] = res
        return res
    text_objs = {n for n, o in objs.items() if o["kind"] == "byte-array" and ascii_text(o, hv)}
    for path, text in files.items():
        idents = set(ident_re.findall(text))
        present = idents & objs.keys()
        alias = {}
        for idn in idents:
            if idn.endswith("__fzgx_owner") and idn[:-12] in objs:
                alias[idn] = (idn[:-12], 0)
            elif "__fzgx_offset_" in idn:
                base, _, hexoff = idn.partition("__fzgx_offset_")
                if base in objs and re.fullmatch(r"[0-9A-Fa-f]+", hexoff):
                    alias[idn] = (base, int(hexoff, 16))
        if not present and not alias:
            continue
        name_re = re.compile(r"\b(" + "|".join(re.escape(n) for n in sorted(present | alias.keys(), key=len, reverse=True)) + r")\b")
        lines = text.split("\n")
        vis = {}
        for no, line in B.live_lines(text):
            for h in name_re.finditer(line):
                n = ident = h.group(1)
                aliased = n in alias
                astart = 0
                if aliased:
                    n, astart = alias[n]
                    km = re.match(r"\s*\+\s*(0[xX][0-9A-Fa-f]+|\d+)\b\s*\)?", line[h.end():])
                    if km and not re.match(r"\s*[*/\[]", line[h.end() + km.end():]):
                        astart += int(km.group(1), 0)
                    elif re.match(r"\s*\+", line[h.end():]):
                        astart = None
                o = objs[n]
                if n not in vis:
                    vis[n] = B.visible(o, path, text)
                if not vis[n] or (path == o["file"] and no == o["line"]):
                    continue
                dtype = dtypes[n]
                em = EXT_RE.search(line)
                if em and em.group(3) == ident:
                    if em.group(2):
                        continue
                    t = em.group(1)
                    base = layouts.strip(t)
                    if not base or SCALAR_W.get(base) == 1 or layouts.canon(base) == layouts.canon(dtype):
                        continue
                    if base in SCALAR_W and em.group(4) is not None and o["kind"] == "byte-array" and not aliased:
                        continue  # blobword W-extern
                    if base in SCALAR_W and o["kind"] == "word-array" and SCALAR_W[base] == o["elem"]:
                        continue
                    w = layouts.widths(t, path)
                    ov = view_overlap(o, objinfo(n), layouts.layout(t, path), astart is not None, astart or 0)
                    sev, note = classify(o, w, ov)
                    if sev:
                        if n in text_objs and sev != "LOW":
                            sev, note = "LOW", "ascii text"
                        rows.append(row("S-extern", sev, path, no, None, o, base, w, line, note))
                    continue
                if re.search(r"\bextern\b", line):
                    continue
                prefix, after = line[:h.start()], line[h.end():]
                mm = re.match(r"\s*\.\s*([A-Za-z_]\w*)", after)
                member = mm.group(1) if mm else None
                if re.match(r"\s*->", after):
                    continue
                for cm in all_casts(prefix):
                    cb = CAST_BASE_RE.match(cm.group(0))
                    if not cb:
                        continue
                    traw = cb.group(1) + " " + cb.group(2)
                    tname = layouts.strip(traw)
                    if not tname or tname == "void" or SCALAR_W.get(tname) == 1 or layouts.canon(tname) == layouts.canon(dtype):
                        continue
                    if B.CAST_RE.match(cm.group(0)) and not aliased:
                        continue   # blobword W-cast (it does not see an owner/offset alias)
                    if tname in SCALAR_W and not aliased and not (o["kind"] == "word-array" and SCALAR_W[tname] < o["elem"]):
                        continue
                    if member is not None:
                        if not layouts.member_is_array(dtype, o["file"], member):
                            continue   # the cast applies to a scalar member value, not to the object's bytes
                    elif o["kind"] == "byte-leaves" and re.match(r"\s*\[", after):
                        continue
                    if B.SAFE_RE.search(prefix[-120:] + after[:40]):
                        continue
                    if re.search(r"\b(?!sizeof\b)[A-Za-z_]\w*\(", prefix[cm.end():]):
                        continue   # the cast applies to a call's result; the object is only one of its arguments
                    w = layouts.widths(traw, path)
                    between = prefix[cm.end():]
                    known = member is None and not re.search(r"[+\[\-]", between) \
                        and (aliased or not re.match(r"\s*[+\[\-]", after)) and astart is not None
                    ov = view_overlap(o, objinfo(n), layouts.layout(traw, path), known, astart or 0)
                    sev, note = classify(o, w, ov)
                    if not sev:
                        continue
                    if n in text_objs and sev != "LOW":
                        sev, note = "LOW", "ascii text"
                    am = re.search(r"([A-Za-z_]\w*)\s*=\s*[&*(\s]*$", prefix[:cm.start()])
                    var = am.group(1) if am else None
                    for l in function_text(lines, no):
                        if B.SAFE_RE.search(l) and (n in l or (var and re.search(r"\b" + re.escape(var) + r"\b", l))):
                            note = "FZGX_BE in function"
                            sev = {"HIGH": "MEDIUM", "MEDIUM": "LOW"}.get(sev, sev)
                            break
                    copy = bool(re.search(r"\*\s*\(*\s*$", prefix[:cm.start()]))
                    rows.append(row("S-copy" if copy else "S-cast", sev, path, no,
                                    B.enclosing_function(lines, no - 1), o, tname, w, line, note))
                    break
    seen, out = set(), []
    for r in rows:
        k = (r["check"], r["file"], r["line"], r["object"])
        if k in seen:
            continue
        seen.add(k)
        if only and not any(only in str(r[f]) for f in ("object", "file", "view", "defined")):
            continue
        if regional(r["defined"].rsplit(":", 1)[0]) and not regional(r["file"]):
            continue            # a PAL/JP data fragment defines the bytes; a USA file is never linked with it (r820: rodata_260 f32 views)
        if r["check"] == "S-extern" and regional(r["file"]) and r["defined"].rsplit(":", 1)[0] != r["file"] \
                and defines(files[r["file"]], r["object"]):
            continue            # the fragment declares and defines the object itself: the byte definition is another version's
        out.append(r)
    out.sort(key=lambda r: (SEV_ORDER[r["sev"]], r["file"], r["line"]))
    return out


def defines(text, name):
    """True when `text` holds a file-scope definition of `name` (column 0, not `extern`)."""
    return re.search(r"^(?!extern\b|return\b)(?:__declspec\([^)]*\)[ \t]*)?(?:(?:const|volatile)[ \t]+)*[A-Za-z_]\w*[ \t*]+"
                     + re.escape(name) + r"[ \t]*(?:\[[^\]\n]*\][ \t]*)*(?:__attribute__[ \t]*\(\([^;=\n]*\)\)[ \t]*)?[=;]",
                     text, re.M) is not None


def regional(path):
    """A PAL/JP fragment: `*_regional.c` or a file of a `regional/` directory (the USA build never compiles them)."""
    return path.endswith("_regional.c") or "/regional/" in path


def read_tree(rev):
    """Same files as `blobword_audit.read_tree`; a revision comes from one `git archive` (not one `git show` per file)."""
    if not rev:
        return B.read_tree(None)
    tar = subprocess.run(["git", "archive", rev, "src", "include"], cwd=B.ROOT, capture_output=True, check=True).stdout
    files = {}
    with tarfile.open(fileobj=io.BytesIO(tar)) as tf:
        for m in tf:
            if m.isfile() and m.name.endswith((".c", ".h")):
                files[m.name] = tf.extractfile(m).read().decode("utf-8", "replace")
    return files


def main(argv):
    if "-h" in argv or "--help" in argv:
        print(__doc__)
        return 0

    def opt(name):
        return argv[argv.index(name) + 1] if name in argv else None

    only, rev = opt("--only"), opt("--rev")
    files = read_tree(rev)
    hv = host_view(files)
    objs = dict(collect_word_objects(hv))
    objs.update(B.collect_objects(hv))   # byte objects win over a word object of the same name
    # one definition is kept per name, whichever file came first: a name with a byte definition in a USA file AND in a PAL/JP fragment
    # (lbl_1_data_41AF8) must be judged against the USA one, so that the regional filter below drops only the names that have none
    usa = B.collect_objects({p: t for p, t in hv.items() if not regional(p)})
    objs.update({n: o for n, o in usa.items() if n in objs and regional(objs[n]["file"])})
    if only and any(only in n for n in objs):
        objs = {n: o for n, o in objs.items() if only in n}   # an object-name filter: skip the other objects' readers
    layouts = Layouts(files)
    rows = scan(files, objs, layouts, only, hv)
    shown = [r for r in rows if "--all" in argv or r["sev"] != "LOW"]
    for r in shown:
        where = f"{r['file']}:{r['line']}" + (f" {r['func']}" if r.get("func") else "")
        ws = "?" if r["widths"] is None else "/".join(map(str, r["widths"])) or "-"
        print(f"[{r['sev']}] {r['check']} {where}: {r['object']} ({r['kind']}, defined {r['defined']}) "
              f"view {r['view']} widths {ws}" + (f" [{r['note']}]" if r["note"] else ""))
        print(f"    {r['text'][:160]}")
    counts = defaultdict(int)
    for r in rows:
        counts[(r["check"], r["sev"])] += 1
    print(f"{len(objs)} byte/word-initialised objects, {len(rows)} finding(s): " +
          ", ".join(f"{c} {s} {n}" for (c, s), n in sorted(counts.items())))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(rows, indent=1))
    if opt("--md"):
        md = ["| sev | check | where | object | view | defined | note |", "|---|---|---|---|---|---|---|"]
        md += [f"| {r['sev']} | {r['check']} | {r['file']}:{r['line']} {r.get('func') or ''} | `{r['object']}` | "
               f"{r['view']} | {r['defined']} | {r['note']} |" for r in rows]
        Path(opt("--md")).write_text("\n".join(md) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
