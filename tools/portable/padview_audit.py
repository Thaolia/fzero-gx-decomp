#!/usr/bin/env python3
"""Padded views cast over an object whose real type widens on LP64 (the M-120 class).

M-120: driver.c `fn_1_A75DC` read `Car::unk_394` (a `u8 *`) through a private
`typedef struct { u8 pad_0[0x108]; Fn1A75dcResult *unk_108; } Fn1A75dcEntry;`. The object is a
`DriverModel`; its pointer member before 0x108 is 4 bytes on the console and 8 on the host, so the field
sits at 0x118 there and the view read a count as a pointer. A view that pads up to a retail offset is
only right when nothing before that offset widens in the object it is laid over. view_audit.py compares
record against record; this audit covers what it cannot see: the operand is an opaque pointer member
(`u8 *`, `void *`, `uptr`, `u32`), a call returning one, or a function parameter.

The script is a textual scan (no libclang; about 1-2 minutes over the tree). It parses every struct
twice with a small layout engine (retail ILP32 pointers of 4 bytes, host LP64 of 8), keeping
`#if FZGX_RETAIL_LAYOUT` / `__MWERKS__` branches apart, then:

1. Views: records with a pad array (byte or `u32` array named `pad*`, `unk*`, `unused*`, `dummy*`, `_*`)
   followed by a real member (a pointer member after the pad is the M-120 shape).
2. Casts `(View *)expr` (code under `#ifdef __MWERKS__` is read too: it is a different branch of the same
   text) and calls to a function whose parameter is `View *`. The real type of the viewed object is
   resolved from the operand: a record-typed variable/member/call, or, when the operand is opaque, from
   the type the same member (`Owner::member`) is cast to or typed with elsewhere in the tree
   (`(DriverModel *)owner->unk_394`, `(DriverModel **)&owner->unk_394`), or from the typed record a
   `static inline` reader returns.
3. For a real type R, the view's field F at retail offset O is looked up in R's retail layout and
   mapped to R's host offset; a mismatch with F's host offset is reported.

Classes (rank):
  P-pad      (high)  real type resolved from the operand's own declaration or from every other typing of
                     the member, and the host offset of the retail offset differs: the view reads
                     another field on the host. Printed: view, real type, both offsets, the leaf of R
                     that really lives at the retail offset.
  P-param    (high)  a call passes a resolved record R to a parameter typed as the view, same test.
  P-stride   (high)  a record view cast over a record, with pointer members at the same retail offset whose
                     pointees have equal retail size but different host sizes (M-122: `FaceManager::entries`
                     pointed to a private `FaceEntry` of 0x64 bytes, the owned entry is 0x68 on LP64;
                     `e++` drifted). view_audit's `stride` compares the cast records only, not what their
                     pointers walk.
  P-unknown  (low)   the real type is not resolved but the view has a pointer (or other widening)
                     field after its pad: the M-120 shape, to be checked by hand.
Overlap with view_audit.py: its V-cast/V-param pair two record types through libclang; this audit
reports a cast with a record-typed operand only as `P-pad` with note `record` (the same site may also
be a V-cast) and is the only one that follows opaque members, inline readers and typings of a member
elsewhere. A report is a lead: a cast over a freshly allocated byte buffer or a view that is only
copied is not wrong.

Validation: `--rev 294dbed1~1 --only main_rel/driver.c` reports fn_1_A75DC (Fn1A75dcEntry);
the working tree reports nothing for it.

Usage (decomp root):
  python3 tools/portable/padview_audit.py [--only SUBSTR] [--rev REV] [--all] [--json OUT] [--md OUT]
  --only SUBSTR   report findings whose file, function or view name contains SUBSTR
  --rev REV       read src/ and include/ from a git revision instead of the working tree
  --all           also print P-unknown rows
  --json/--md     write the findings
Exit status: 0 (findings are a report, not a failure).
"""
import io
import json
import os
import re
import subprocess
import sys
import tarfile
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SKIP_DIRS = ("build", ".fzgx", "third_party", "orig")

BUILTIN = {  # name -> (retail size, host size)
    "char": (1, 1), "u8": (1, 1), "s8": (1, 1), "bool": (1, 1), "vu8": (1, 1), "vs8": (1, 1),
    "u16": (2, 2), "s16": (2, 2), "short": (2, 2), "vu16": (2, 2), "vs16": (2, 2),
    "u32": (4, 4), "s32": (4, 4), "int": (4, 4), "f32": (4, 4), "float": (4, 4), "BOOL": (4, 4),
    "vu32": (4, 4), "vs32": (4, 4), "vf32": (4, 4), "wchar_t": (2, 2),
    "u64": (8, 8), "s64": (8, 8), "f64": (8, 8), "double": (8, 8), "vu64": (8, 8), "vs64": (8, 8),
    "vf64": (8, 8), "long long": (8, 8), "unsigned long long": (8, 8),
    "long": (4, 8), "unsigned long": (4, 8), "uptr": (4, 8), "sptr": (4, 8), "size_t": (4, 8),
    "ptrdiff_t": (4, 8), "intptr_t": (4, 8), "uintptr_t": (4, 8),
}
KEYWORDS = {"return", "else", "case", "if", "while", "for", "switch", "sizeof", "do", "goto", "typedef",
            "struct", "union", "enum", "const", "volatile", "static", "extern", "register", "unsigned",
            "signed", "void", "inline"}
QUAL_RE = re.compile(r"\b(?:const|volatile|static|extern|register|inline|restrict|__restrict)\b")
PAD_NAME = re.compile(r"^(?:pad|unk|unused|dummy|_)")
BYTE_T = {"u8", "s8", "char", "unsigned char", "signed char", "vu8", "vs8"}
WORD_T = {"u32", "s32", "int", "unsigned int", "f32"}


class Unknown(Exception):
    pass


# --------------------------------------------------------------------------- sources


def read_tree(rev):
    files = {}
    if rev:
        raw = subprocess.run(["git", "archive", rev, "src", "include"], cwd=ROOT, capture_output=True,
                             check=True).stdout
        with tarfile.open(fileobj=io.BytesIO(raw)) as tf:
            for mem in tf:
                if mem.isfile() and mem.name.endswith((".c", ".h")):
                    files[mem.name] = tf.extractfile(mem).read().decode("utf-8", "replace")
    else:
        for base in ("src", "include"):
            for dirpath, dirnames, filenames in os.walk(ROOT / base):
                dirnames[:] = [d for d in dirnames if d not in SKIP_DIRS]
                for f in filenames:
                    if f.endswith((".c", ".h")):
                        p = Path(dirpath) / f
                        files[str(p.relative_to(ROOT))] = p.read_text("utf-8", "replace")
    return files


COMMENT_RE = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)


def strip_comments(text):
    return COMMENT_RE.sub(lambda m: re.sub(r"[^\n]", " ", m.group(0)), text)


def eval_cond(expr, retail):
    e = re.sub(r"defined\s*\(\s*(\w+)\s*\)|defined\s+(\w+)", lambda m: "1" if (m.group(1) or m.group(2)) == "__MWERKS__"
               and retail else "0", expr)

    def ident(m):
        n = m.group(0)
        if n == "FZGX_RETAIL_LAYOUT":
            return "1" if retail else "0"
        if n in ("and", "or", "not"):
            return n
        return "0"

    e = re.sub(r"[A-Za-z_]\w*", ident, e).replace("&&", " and ").replace("||", " or ")
    e = re.sub(r"!(?!=)", " not ", e)
    e = re.sub(r"\b(\d+)[uUlL]+\b", r"\1", e)
    try:
        return bool(eval(e, {"__builtins__": {}}, {}))
    except Exception:
        return False


def preprocess(text, retail):
    """Keep the branch the given layout compiles (FZGX_RETAIL_LAYOUT, __MWERKS__ known; any other
    macro is taken as undefined, header guards as taken). Blanked lines keep the line numbers."""
    out = []
    stack = []  # (active_before, taken, active)
    active = True
    cont = False
    for line in text.split("\n"):
        s = line.lstrip()
        if s.startswith("#") and not cont:
            m = re.match(r"#\s*(\w+)\s*(.*)", s)
            d, rest = (m.group(1), m.group(2)) if m else ("", "")
            if d in ("if", "ifdef", "ifndef"):
                if d == "if":
                    c = eval_cond(rest, retail)
                elif d == "ifdef":
                    c = rest.strip() == "__MWERKS__" and retail
                else:
                    n = rest.strip()
                    c = not (n == "__MWERKS__" and retail)
                stack.append((active, c, active and c))
                active = active and c
                out.append("")
                cont = line.rstrip().endswith("\\")
                continue
            if d == "elif":
                before, taken, _ = stack[-1] if stack else (True, False, True)
                c = (not taken) and eval_cond(rest, retail)
                if stack:
                    stack[-1] = (before, taken or c, before and c)
                active = before and c
                out.append("")
                continue
            if d == "else":
                before, taken, _ = stack[-1] if stack else (True, False, True)
                if stack:
                    stack[-1] = (before, True, before and not taken)
                active = before and not taken
                out.append("")
                continue
            if d == "endif":
                if stack:
                    before, _, _ = stack.pop()
                    active = before
                out.append("")
                continue
            cont = line.rstrip().endswith("\\")
            out.append(line if active else "")
            continue
        cont = cont and line.rstrip().endswith("\\")
        out.append(line if active else "")
    return "\n".join(out)


def match_close(text, i, o="{", c="}"):
    depth = 0
    n = len(text)
    while i < n:
        ch = text[i]
        if ch == o:
            depth += 1
        elif ch == c:
            depth -= 1
            if depth == 0:
                return i
        i += 1
    return -1


def split_top(s, sep=","):
    parts, depth, cur = [], 0, []
    for ch in s:
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        if ch == sep and depth == 0:
            parts.append("".join(cur))
            cur = []
        else:
            cur.append(ch)
    parts.append("".join(cur))
    return parts


# --------------------------------------------------------------------------- types


class Rec:
    def __init__(self, kind, body, scope, names, line):
        self.kind = kind
        self.body = body
        self.scope = scope
        self.names = names
        self.line = line
        self.key = (scope, names[0] if names else "?")
        self.members = None
        self.lay = None


class Reg:
    """Records, typedefs, enum constants and #define constants of one layout (retail or host)."""

    def __init__(self, retail):
        self.retail = retail
        self.recs = {}        # (scope, name) -> Rec   (name: typedef name or "struct Tag")
        self.typedefs = {}    # (scope, name) -> type text
        self.consts = {}
        self.byname = defaultdict(list)

    def add_file(self, path, text, is_header):
        scope = "" if is_header else path
        text = strip_comments(preprocess(text, self.retail))
        for m in re.finditer(r"^[ \t]*#\s*define\s+([A-Za-z_]\w*)[ \t]+([^\n(][^\n]*)$", text, re.M):
            self.consts.setdefault(m.group(1), m.group(2).strip())
        skip_to = 0
        for m in re.finditer(r"\b(typedef\s+)?(struct|union|enum)\b\s*([A-Za-z_]\w*)?\s*\{", text):
            if m.start() < skip_to:
                continue
            ob = m.end() - 1
            cb = match_close(text, ob)
            if cb < 0:
                continue
            skip_to = cb
            semi = text.find(";", cb)
            if semi < 0:
                continue
            after = text[cb + 1:semi]
            if "{" in after or "(" in after and not m.group(1):
                continue
            body = text[ob + 1:cb]
            kind, tag = m.group(2), m.group(3)
            line = text.count("\n", 0, m.start()) + 1
            names = []
            if m.group(1):
                names = [mm.group(1) for mm in (re.search(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*$", d)
                                                for d in split_top(after) if d.strip()) if mm]
            if tag:
                names = names + [f"{kind} {tag}"] if m.group(1) else [f"{kind} {tag}"]
            if kind == "enum":
                self._enum(body)
                for n in names:
                    self.typedefs[(scope, n)] = "int"
                continue
            if not names:
                continue
            rec = Rec(kind, body, scope, names, line)
            if tag and m.group(1):
                rec.key = (scope, [n for n in names if not n.startswith(kind + " ")][0] if
                           [n for n in names if not n.startswith(kind + " ")] else names[0])
            for n in names:
                self.recs.setdefault((scope, n), rec)
                self.byname[n].append(rec)
        for m in re.finditer(r"\btypedef\s+([^;{}]+);", text):
            decl = m.group(1)
            if re.match(r"\s*(struct|union|enum)\s*\w*\s*$", decl):
                continue
            fm = re.search(r"\(\s*\*+\s*(\w+)\s*\)\s*\(", decl)
            if fm:
                self.typedefs[(scope, fm.group(1))] = "void *"
                continue
            parts = split_top(decl)
            base = re.match(r"\s*((?:const\s+|volatile\s+|unsigned\s+|signed\s+|struct\s+|union\s+|enum\s+)*"
                            r"[A-Za-z_]\w*)", parts[0])
            if not base:
                continue
            btype = base.group(1)
            for k, p in enumerate(parts):
                pp = p[len(base.group(0)):] if k == 0 else p
                dm = re.match(r"\s*(\**)\s*([A-Za-z_]\w*)\s*((?:\[[^\]]*\]\s*)*)$", pp)
                if dm:
                    self.typedefs[(scope, dm.group(2))] = btype + " " + dm.group(1) + dm.group(3)

    def _enum(self, body):
        v = -1
        for item in split_top(body):
            item = item.strip()
            if not item:
                continue
            m = re.match(r"([A-Za-z_]\w*)\s*(?:=\s*(.+))?$", item, re.S)
            if not m:
                continue
            if m.group(2):
                try:
                    v = self.evalc(m.group(2))
                except Unknown:
                    v += 1
                    continue
            else:
                v += 1
            self.consts.setdefault(m.group(1), str(v))

    def evalc(self, expr, depth=0):
        if depth > 6:
            raise Unknown
        e = re.sub(r"\(\s*(?:u8|s8|u16|s16|u32|s32|int|unsigned|size_t)\s*\)", "", expr)
        if "sizeof" in e:
            raise Unknown

        def sub(m):
            n = m.group(0)
            if n in self.consts:
                return "(" + str(self.evalc(self.consts[n], depth + 1)) + ")"
            raise Unknown
        e = re.sub(r"\b(?<![0-9a-fA-Fx])[A-Za-z_]\w*\b", lambda m: m.group(0) if re.fullmatch(r"0[xX][0-9a-fA-F]+", m.group(0)) else sub(m), e)
        e = re.sub(r"\b(0[xX][0-9a-fA-F]+|\d+)[uUlL]+\b", r"\1", e)
        try:
            return int(eval(e.replace("/", "//"), {"__builtins__": {}}, {}))
        except Exception:
            raise Unknown

    # ---- type resolution
    def find(self, name, scope):
        for sc in (scope, ""):
            if (sc, name) in self.recs:
                return self.recs[(sc, name)]
        return None

    def norm(self, tt):
        t = QUAL_RE.sub(" ", tt)
        t = re.sub(r"\s+", " ", t).strip()
        t = re.sub(r"\bunsigned (char|short|int)\b", lambda m: {"char": "u8", "short": "u16", "int": "u32"}[m.group(1)], t)
        t = re.sub(r"\bsigned (char|short|int)\b", lambda m: {"char": "s8", "short": "s16", "int": "s32"}[m.group(1)], t)
        t = re.sub(r"\bunsigned long\b", "unsigned long", t)
        return t

    def parse_type(self, tt, scope, depth=0):
        """-> ('p', t) | ('a', t, n) | ('b', rs, hs) | ('r', Rec) ; raises Unknown."""
        if depth > 12:
            raise Unknown
        t = self.norm(tt)
        m = re.match(r"^(.*?)((?:\s*\[[^\]]*\])+)$", t)
        if m:
            dims = re.findall(r"\[([^\]]*)\]", m.group(2))
            inner = self.parse_type(m.group(1), scope, depth + 1)
            for d in reversed(dims):
                n = 0 if not d.strip() else self.evalc(d)
                inner = ("a", inner, n)
            return inner
        if t.endswith("*"):
            inner = t[:-1].strip()
            if inner in ("", "void"):
                return ("p", ("b", 1, 1))
            try:
                return ("p", self.parse_type(inner, scope, depth + 1))
            except Unknown:
                return ("p", ("u", inner))
        if t in ("void",):
            return ("b", 1, 1)
        if t in BUILTIN:
            return ("b",) + BUILTIN[t]
        if t in ("u8 ", "s8"):
            return ("b", 1, 1)
        r = self.find(t, scope)
        if r:
            return ("r", r)
        if (scope, t) in self.typedefs or ("", t) in self.typedefs:
            td = self.typedefs.get((scope, t)) or self.typedefs[("", t)]
            return self.parse_type(td, scope, depth + 1)
        if re.match(r"^(struct|union|enum) \w+$", t):
            if t.startswith("enum"):
                return ("b", 4, 4)
            raise Unknown
        if t in BUILTIN or t in ("int", "unsigned int", "short", "unsigned short", "unsigned char"):
            return ("b", 4, 4)
        raise Unknown

    def members_of(self, rec):
        if rec.members is not None:
            return rec.members
        out = []
        for stmt in split_top(rec.body, ";"):
            s = stmt.strip()
            if not s:
                continue
            nested = re.match(r"^(?:const\s+)?(struct|union)\s*([A-Za-z_]\w*)?\s*\{", s)
            if nested:
                ob = s.index("{")
                cb = match_close(s, ob)
                inner = Rec(nested.group(1), s[ob + 1:cb], rec.scope, [nested.group(1) + " <anon>"], rec.line)
                for d in split_top(s[cb + 1:]):
                    d = d.strip()
                    dm = re.match(r"^(\**)\s*([A-Za-z_]\w*)?\s*((?:\[[^\]]*\]\s*)*)$", d)
                    if not dm:
                        out.append(("?", None))
                        continue
                    ty = ("r", inner)
                    if dm.group(1):
                        ty = ("p", ty)
                    out.append((dm.group(2) or "", ("txt", ty, dm.group(3))))
                continue
            if ":" in s and "?" not in s:
                out.append(("?bitfield", None))
                continue
            fm = re.search(r"\(\s*\*+\s*(\w+)\s*\)\s*\(", s)
            if fm:
                out.append((fm.group(1), ("txt", ("p", ("b", 1, 1)), "")))
                continue
            parts = split_top(s)
            base = re.match(r"\s*((?:const\s+|volatile\s+|unsigned\s+|signed\s+|struct\s+|union\s+|enum\s+)*"
                            r"[A-Za-z_]\w*(?:\s+(?:long|int|short|char))*)", parts[0])
            if not base:
                out.append(("?", None))
                continue
            bt = base.group(1)
            for k, p in enumerate(parts):
                pp = p[len(base.group(0)):] if k == 0 else p
                dm = re.match(r"^\s*(\**)\s*([A-Za-z_]\w*)\s*((?:\[[^\]]*\]\s*)*)$", pp)
                if not dm:
                    out.append(("?", None))
                    continue
                out.append((dm.group(2), ("str", bt + " " + dm.group(1), dm.group(3))))
        rec.members = out
        return out

    def size_align(self, ty, ix):
        k = ty[0]
        if k == "b":
            return ty[1 + ix], max(1, min(ty[1 + ix], 8))
        if k == "p":
            return (4, 4) if ix == 0 else (8, 8)
        if k == "a":
            s, a = self.size_align(ty[1], ix)
            return s * ty[2], a
        if k == "r":
            lay = self.layout(ty[1])
            return lay[ix][0], lay[ix][1]
        raise Unknown

    def member_type(self, mem, scope):
        _, spec, dims = mem[1][0], mem[1][1], mem[1][2]
        if mem[1][0] == "str":
            return self.parse_type(spec + dims, scope)
        ty = spec
        for d in reversed(re.findall(r"\[([^\]]*)\]", dims)):
            ty = ("a", ty, 0 if not d.strip() else self.evalc(d))
        return ty

    def layout(self, rec):
        """-> (retail(size, align, [(name, type, off)]), host(...))"""
        if rec.lay is not None:
            if rec.lay is False:
                raise Unknown
            return rec.lay
        rec.lay = False
        try:
            mems = self.members_of(rec)
            tys = []
            for nm, spec in mems:
                if spec is None:
                    raise Unknown
                tys.append((nm, self.member_type((nm, spec), rec.scope)))
            res = []
            for ix in (0, 1):
                off, al, out = 0, 1, []
                for nm, ty in tys:
                    s, a = self.size_align(ty, ix)
                    if rec.kind == "union":
                        out.append((nm, ty, 0))
                        off = max(off, s)
                    else:
                        off = (off + a - 1) // a * a
                        out.append((nm, ty, off))
                        off += s
                    al = max(al, a)
                off = (off + al - 1) // al * al
                res.append((off, al, out))
            rec.lay = tuple(res)
        except (Unknown, RecursionError):
            rec.lay = False
            raise Unknown
        return rec.lay


def leaf_at(reg, rec, off, ix, depth=0):
    """Member path covering byte `off` of rec's layout ix: -> (host_offset_of_that_byte_within_rec_at_other_ix...)"""
    raise NotImplementedError


def map_offset(reg, rec, roff):
    """Retail offset `roff` inside rec -> (host offset, leaf name, exact_start) or None."""
    r_lay, h_lay = reg.layout(rec)[0], reg.layout(rec)[1]
    best = None
    for (nm, ty, ro), (_, _, ho) in zip(r_lay[2], h_lay[2]):
        rs = reg.size_align(ty, 0)[0]
        if rec.kind == "union":
            cand = (nm, ty, ro, ho, rs)
        elif ro <= roff < ro + max(rs, 1):
            cand = (nm, ty, ro, ho, rs)
        else:
            continue
        sub = descend(reg, ty, roff - ro)
        if sub is None:
            continue
        hoff, leaf, exact = sub
        if best is None:
            best = (ho + hoff, (nm + ("." + leaf if leaf else "")), exact and roff == ro + (roff - ro))
        if rec.kind != "union":
            break
    return best


def descend(reg, ty, rel):
    k = ty[0]
    if k == "r":
        m = map_offset(reg, ty[1], rel)
        return m
    if k == "a":
        es = reg.size_align(ty[1], 0)[0]
        if es <= 0:
            return None
        idx, rem = divmod(rel, es)
        if idx >= max(ty[2], 1):
            return None
        eh = reg.size_align(ty[1], 1)[0]
        sub = descend(reg, ty[1], rem)
        if sub is None:
            return None
        return (idx * eh + sub[0], f"[{idx}]" + (("." + sub[1]) if sub[1] else ""), sub[2])
    return (rel, "", rel == 0)


# --------------------------------------------------------------------------- analysis


def find_views(host, retail):
    """Records with a leading-style pad array followed by a real member."""
    views = {}
    seen = set()
    for recs in host.byname.values():
        for rec in recs:
            if id(rec) in seen:
                continue
            seen.add(id(rec))
            try:
                hl = host.layout(rec)
                mems = hl[1][2]
            except Unknown:
                continue
            pad_end = None
            for i, (nm, ty, off) in enumerate(mems):
                if ty[0] == "a" and PAD_NAME.match(nm or "_") and ty[1][0] == "b" and ty[1][1] in (1, 4) and \
                        host.size_align(ty, 1)[0] >= 8:
                    pad_end = i
                    break
            if pad_end is None:
                continue
            fields = [(nm, ty, off) for nm, ty, off in mems[pad_end + 1:]
                      if not (ty[0] == "a" and PAD_NAME.match(nm or "_") and ty[1][0] == "b")]
            if not fields:
                continue
            try:
                rl = retail.layout(retail.find(rec.key[1], rec.key[0]) or rec)
            except Unknown:
                continue
            rmems = rl[0][2]
            if len(rmems) != len(mems):
                continue
            # fields after the pad, with both offsets
            fl = []
            for j in range(pad_end + 1, len(mems)):
                nm, ty, ho = mems[j]
                if ty[0] == "a" and PAD_NAME.match(nm or "_") and ty[1][0] == "b":
                    continue
                fl.append((nm, ty, rmems[j][2], ho))
            views[rec.key] = (rec, fl, mems[pad_end][0])
    return views


FUNC_RE = re.compile(r"(?m)^[A-Za-z_][\w \t\*]*?\b([A-Za-z_]\w*)\s*\(([^;{}()]*(?:\([^;{}()]*\)[^;{}()]*)*)\)\s*\{")
DECL_RE = re.compile(r"\b((?:struct\s+|union\s+)?[A-Za-z_]\w*)\s*(\*+)?\s*\b([A-Za-z_]\w*)\s*(\[[^\]]*\])?\s*(?=[=;,)\[])")
CAST_RE = re.compile(r"\(\s*((?:const\s+|volatile\s+)*(?:struct\s+|union\s+)?[A-Za-z_]\w*)\s*(\*+)\s*\)")


def parse_unary(t, i):
    n = len(t)
    while i < n and t[i] in " \t\n":
        i += 1
    while i < n and t[i] in "&*-!~+":
        i += 1
        while i < n and t[i] in " \t\n":
            i += 1
    if i < n and t[i] == "(":
        m = CAST_RE.match(t, i)
        if m:
            return parse_unary(t, m.end())
        j = match_close(t, i, "(", ")")
        if j < 0:
            return n
        i = j + 1
    else:
        m = re.match(r"[A-Za-z_0-9]\w*", t[i:])
        if not m:
            return i
        i += m.end()
    while i < n:
        if t[i] in " \t":
            j = i
            while j < n and t[j] in " \t":
                j += 1
            if t.startswith("->", j) or t[j:j + 1] in (".", "[", "("):
                i = j
                continue
            break
        if t.startswith("->", i):
            m = re.match(r"->\s*[A-Za-z_]\w*", t[i:])
            if not m:
                break
            i += m.end()
        elif t[i] == "." and re.match(r"\.\s*[A-Za-z_]", t[i:]):
            m = re.match(r"\.\s*[A-Za-z_]\w*", t[i:])
            i += m.end()
        elif t[i] == "[":
            j = match_close(t, i, "[", "]")
            if j < 0:
                break
            i = j + 1
        elif t[i] == "(":
            j = match_close(t, i, "(", ")")
            if j < 0:
                break
            i = j + 1
        else:
            break
    return i


CALL_NOT = {"if", "while", "for", "switch", "return", "sizeof", "else", "case", "do"}


def passthrough(t, s, end):
    """A cast at t[s:end] that is only handed on, never dereferenced here: a direct call argument, or recast to
    `void *` (a callee that really takes the view is P-param's business; a prototype that merely names it
    is not a read)."""
    post = t[end:end + 60].lstrip()
    if not post or post[0] not in ",)":
        return False
    p = t[max(0, s - 400):s].rstrip()
    if re.search(r"\(\s*(?:const\s+)?void\s*\*\s*\)\s*\(*$", p):
        return not post.lstrip(") \t").startswith(("->", ".", "["))
    if not p or p[-1] not in "(,":
        return False
    depth = 0
    for i in range(len(p) - 1, -1, -1):
        c = p[i]
        if c == ")":
            depth += 1
        elif c == "(":
            if depth == 0:
                m = re.search(r"([A-Za-z_]\w*)\s*$", p[:i])
                return bool(m) and m.group(1) not in CALL_NOT
            depth -= 1
        elif c in ";{}" and depth == 0:
            return False
    return False


class Analyzer:
    def __init__(self, files, only):
        self.files = files
        self.only = only
        self.host = Reg(False)
        self.retail = Reg(True)
        self.htext = {}
        for path, text in sorted(files.items()):
            hdr = path.startswith("include/")
            self.host.add_file(path, text, hdr)
            self.retail.add_file(path, text, hdr)
        self.views = find_views(self.host, self.retail)
        self.view_names = {}
        for (sc, nm), rec in self.host.recs.items():
            if rec.key in self.views:
                self.view_names.setdefault(sc, {})[nm] = rec
        for (sc, nm), td in self.host.typedefs.items():
            pass
        self.fn_cache = {}

    # --- views by name visible in a file
    def view_of(self, name, path):
        name = self.host.norm(name)
        t = name
        for _ in range(6):
            r = self.host.find(t, path)
            if r:
                return r if r.key in self.views else None
            td = self.host.typedefs.get((path, t)) or self.host.typedefs.get(("", t))
            if not td:
                return None
            t = self.host.norm(td)
            if t.endswith("*"):
                return None
        return None

    def rec_of_type(self, tt, path):
        """Record pointed to by a type text of `T *`/`T`, else None."""
        try:
            ty = self.host.parse_type(tt, path)
        except Unknown:
            return None
        while ty[0] in ("p", "a"):
            ty = ty[1]
        return ty[1] if ty[0] == "r" else None

    def functions(self, path, text):
        key = path
        if key in self.fn_cache:
            return self.fn_cache[key]
        fns = []
        for m in FUNC_RE.finditer(text):
            name = m.group(1)
            if name in KEYWORDS or name in ("if", "while", "for", "switch"):
                continue
            ob = m.end() - 1
            cb = match_close(text, ob)
            if cb < 0:
                continue
            fns.append(dict(name=name, params=m.group(2), start=m.start(), body_start=ob, end=cb,
                            decl=self.decls(m.group(2) + ";" + text[ob:cb], path)))
        self.fn_cache[key] = fns
        return fns

    def file_decl_table(self, text, path):
        c = self.__dict__.setdefault("_fd", {})
        if path not in c:
            c[path] = self.decls(text, path) if len(text) < 3_000_000 else {}
        return c[path]

    def decls(self, text, path):
        out = {}
        bad = set()
        for m in DECL_RE.finditer(text):
            ty, stars, name, arr = m.group(1), m.group(2) or "", m.group(3), m.group(4)
            if ty in KEYWORDS and ty != "void" and not ty.startswith(("struct", "union")):
                continue
            base = ty.split()[-1]
            if base in KEYWORDS and base != "void":
                continue
            if name in KEYWORDS:
                continue
            val = (ty + stars + (arr or ""))
            if name in out and out[name] != val:
                bad.add(name)
            out[name] = val
        for b in bad:
            out.pop(b, None)
        return out

    # --- expression typing
    def type_of_ident(self, name, scope_decls, path):
        d = scope_decls.get(name)
        if d is None:
            d = self.file_decls.get(name)
        return d

    def resolve(self, expr, ctx, depth=0):
        """-> dict(rec=Rec or None, member=(Rec, name) or None, opaque=bool) or None."""
        if depth > 6:
            return None
        e = expr.strip()
        addr = False
        while True:
            if e.startswith("&"):
                addr = True
                e = e[1:].strip()
                continue
            if e.startswith("(") and match_close(e, 0, "(", ")") == len(e) - 1:
                e = e[1:-1].strip()
                continue
            break
        cm = CAST_RE.match(e)
        if cm:
            inner_end = parse_unary(e, cm.end())
            ty = cm.group(1) + cm.group(2)
            rec = self.rec_of_type(ty, ctx["path"])
            inner = self.resolve(e[cm.end():inner_end], ctx, depth + 1)
            if rec:
                return dict(rec=rec, member=inner["member"] if inner else None, opaque=False)
            return inner
        tm = re.match(r"([A-Za-z_]\w*)", e)
        if not tm:
            return None
        base = tm.group(1)
        rest = e[tm.end():]
        if rest.lstrip().startswith("("):  # call
            return self.resolve_call(base, rest, ctx, depth)
        cur = None  # type text
        d = ctx["decls"].get(base) or self.file_decls.get(base) or self.hdr_decls.get(base)
        if d is None:
            return None
        cur = d
        owner = None
        member = None
        path = ctx["path"]
        pos = 0
        while True:
            m = re.match(r"\s*(->|\.)\s*([A-Za-z_]\w*)|\s*\[[^\]]*\]", rest[pos:])
            if not m:
                break
            pos += m.end()
            if m.group(2) is None:
                cur = re.sub(r"\*$", "", cur.strip()) if cur.strip().endswith("*") else re.sub(r"\[[^\]]*\]$", "", cur)
                continue
            rec = self.rec_of_type(cur, path)
            if rec is None:
                return None
            try:
                mems = self.host.layout(rec)[1][2]
            except Unknown:
                return None
            mt = [ty for nm, ty, _ in mems if nm == m.group(2)]
            if not mt:
                return None
            owner, member = rec, m.group(2)
            cur = ("T", mt[0])
            # keep as parsed type for the next step
            cur = self.type_text(mt[0])
        rec = self.rec_of_type(cur, path) if cur else None
        return dict(rec=rec, member=(owner, member) if owner else None, opaque=rec is None, mtype=cur)

    def type_text(self, ty):
        k = ty[0]
        if k == "r":
            return ty[1].names[0]
        if k == "p":
            return self.type_text(ty[1]) + " *"
        if k == "a":
            return self.type_text(ty[1]) + "[]"
        if k == "u":
            return ty[1]
        return f"<b{ty[1]}{ty[2]}>"

    def resolve_call(self, name, rest, ctx, depth):
        fn = self.fn_index.get(name)
        if not fn:
            return None
        text, f = fn
        body = text[f["body_start"] + 1:f["end"]]
        m = re.fullmatch(r"\s*return\s+(.+?);\s*", body, re.S)
        if m:
            sub = dict(path=ctx["path"], decls=f["decl"])
            return self.resolve(m.group(1), sub, depth + 1)
        return None

    # --- scan
    def run(self):
        findings = []
        # evidence: how every member is typed elsewhere
        member_types = defaultdict(lambda: defaultdict(list))
        scan_files = {}
        viewname_re = None
        names = set()
        for key, (rec, fl, _) in self.views.items():
            for n in rec.names:
                names.add(n.split()[-1] if " " in n else n)
        for (sc, td), t in self.host.typedefs.items():
            t2 = self.host.norm(t)
            if self.host.find(t2, sc) is not None and self.host.find(t2, sc).key in self.views:
                names.add(td)
        viewname_re = re.compile(r"\b(?:" + "|".join(re.escape(n) for n in sorted(names, key=len, reverse=True)) + r")\b")
        # per-file prepared text (host layout branch plus MWCC branch is the same source: use host text)
        self.hdr_decls = {}
        self.fn_index = {}
        texts = {}
        for path, text in self.files.items():
            texts[path] = strip_comments(preprocess(text, False))
        for path, t in texts.items():
            if path.startswith("include/"):
                for m in re.finditer(r"(?m)^(?:extern\s+)?((?:struct\s+)?[A-Za-z_]\w*)\s*(\*+)?\s*([A-Za-z_]\w*)\s*(\[[^\]]*\])?\s*;", t):
                    if m.group(1) not in KEYWORDS:
                        self.hdr_decls.setdefault(m.group(3), m.group(1) + (m.group(2) or "") + (m.group(4) or ""))
        casts = []
        for path, t in texts.items():
            if only_skip(self.only, path) and not viewname_re.search(t):
                pass
            fns = None
            for m in CAST_RE.finditer(t):
                pass
        # pass 1: function index of single-return inline readers
        for path, t in texts.items():
            if "return" not in t:
                continue
            for f in self.functions(path, t):
                body = t[f["body_start"] + 1:f["end"]]
                if len(body) < 200 and re.fullmatch(r"\s*return\s+[^;]+;\s*", body):
                    self.fn_index.setdefault(f["name"], (t, f))
        # pass 2: member typing evidence from every cast (files that mention a view or a record pointer cast)
        casted = []
        for path, t in texts.items():
            if not (path.startswith("src/") or path.startswith("include/")):
                continue
            self.file_decls = self.file_decl_table(t, path)
            fns = self.functions(path, t)
            fstarts = [f["start"] for f in fns]
            import bisect
            for m in CAST_RE.finditer(t):
                s = m.start()
                pre = t[max(0, s - 12):s].rstrip()
                if pre and (pre[-1].isalnum() or pre[-1] in "_)]") and not re.search(r"\b(return|else|case)$", pre):
                    continue
                tn = m.group(1)
                rec = self.rec_of_type(tn + m.group(2), path)
                if not rec:
                    continue
                k = bisect.bisect_right(fstarts, s) - 1
                f = fns[k] if k >= 0 and fns[k]["end"] > s else None
                ctx = dict(path=path, decls=f["decl"] if f else {})
                self.file_decls = self.file_decls
                end = parse_unary(t, m.end())
                operand = t[m.end():end]
                if not re.search(r"->|\.", operand):
                    casted.append((path, s, m, rec, operand, f, ctx))
                    continue
                r = self.resolve(operand, ctx)
                if r and r["member"] and r["member"][0] is not None:
                    owner, mem = r["member"]
                    if m.group(2) == "*" or operand.lstrip().startswith("&"):
                        member_types[(owner.key, mem)][rec.key].append((path, t.count("\n", 0, s) + 1, rec))
                casted.append((path, s, m, rec, operand, f, ctx))
        # pass 3: views
        for path, s, m, rec, operand, f, ctx in casted:
            if m.group(2) != "*":
                continue
            if self.only and self.only not in path and self.only not in rec.names[0] and \
                    not (f and self.only in f["name"]):
                continue
            if rec.key not in self.views:
                t = texts[path]
                self.file_decls = self.file_decl_table(t, path)
                r = self.resolve(operand, ctx)
                if r and r["rec"] is not None and r["rec"].key != rec.key:
                    findings += self.stride(path, t.count("\n", 0, s) + 1, f, rec, operand, r["rec"])
                continue
            if self.only and self.only not in path and self.only not in rec.names[0] and \
                    not (f and self.only in f["name"]):
                continue
            t = texts[path]
            if passthrough(t, s, m.end() + len(operand)):
                continue
            line = t.count("\n", 0, s) + 1
            self.file_decls = self.file_decl_table(t, path)
            r = self.resolve(operand, ctx)
            findings += self.judge(path, line, f, rec, operand, r, member_types)
        # parameters typed as a view
        findings += self.param_calls(texts, member_types)
        return findings

    def judge(self, path, line, f, view, operand, r, member_types):
        out = []
        cands = []  # (real Rec, how)
        if r and r["rec"] is not None and r["rec"].key != view.key:
            cands.append((r["rec"], "record" if not r["member"] else "member declared"))
        elif r and r["member"] and r["member"][0] is not None:
            ev = member_types.get((r["member"][0].key, r["member"][1]), {})
            for k, sites in ev.items():
                if k != view.key and k not in self.views:
                    cands.append((sites[0][2], f"typed elsewhere ({len(sites)} cast(s), e.g. {sites[0][0]}:{sites[0][1]})"))
        _, fl, padname = self.views[view.key]
        base = dict(file=path, line=line, func=f["name"] if f else None, view=view.names[0],
                    expr=" ".join(operand.split())[:120])
        if cands:
            for real, how in cands:
                bad = []
                try:
                    rr = self.retail.find(real.key[1], real.key[0]) or real
                    self.retail.layout(rr)
                    self.host.layout(real)
                except Unknown:
                    continue
                for nm, ty, ro, ho in fl:
                    mp = map_offset(self.host_pair(real), rr if False else real, ro) if False else self.map_pair(real, ro)
                    if mp is None:
                        continue
                    if mp[0] != ho:
                        bad.append((nm, ro, ho, mp))
                if bad:
                    nm, ro, ho, mp = bad[0]
                    widens = ho != ro
                    note = "view widens too (view_audit V-cast/V-param domain)" if widens else \
                        ("record" if how == "record" else "")
                    if len(cands) > 1:
                        note += (" " if note else "") + f"ambiguous ({len(cands)} types)"
                    out.append(dict(base, cls="P-pad", rank="info" if widens else
                                    ("medium" if len(cands) > 1 else "high"), real=real.names[0], how=how,
                                    field=nm, retail_off=ro, view_host_off=ho, real_host_off=mp[0], leaf=mp[1],
                                    note=note))
            return out
        # `&obj->member` of a scalar/array member: the view covers the tail of obj from that member
        if r and r["rec"] is None and r["member"] and r["member"][0] is not None and \
                operand.lstrip().startswith("&") and not str(r.get("mtype") or "").rstrip().endswith("*"):
            owner, mname = r["member"]
            bad = self.interior(owner, mname, fl)
            if bad is not None:
                if bad:
                    nm, ro, ho, mp = bad[0]
                    out.append(dict(base, cls="P-pad", rank="high", real=owner.names[0], how=f"interior from {mname}",
                                    field=nm, retail_off=ro, view_host_off=ho, real_host_off=mp[0], leaf=mp[1],
                                    note="view laid over the tail of a record"))
                return out
        # unresolved
        if r and r["rec"] is not None:
            return out
        if view.key[0] == "":  # a shared header type: the canonical layout, not a private guess
            return out
        wide = [nm for nm, ty, ro, ho in fl if ty[0] == "p"]
        offs_differ = [nm for nm, ty, ro, ho in fl if ro != ho]
        if wide:
            out.append(dict(base, cls="P-unknown", rank="low" if r and r["member"] else "info", real="?", how="unresolved operand",
                            field=wide[0], retail_off=[ro for nm, ty, ro, ho in fl if nm == wide[0]][0],
                            view_host_off=[ho for nm, ty, ro, ho in fl if nm == wide[0]][0], real_host_off=None,
                            leaf="", note="view itself shifts" if offs_differ else ""))
        return out

    def stride(self, path, line, f, view, operand, real):
        """View record cast over a record: pointer members at the same retail offset whose pointees keep
        the retail size but not the host size (the walked array drifts)."""
        out = []
        try:
            vr = self.retail.layout(self.retail.find(view.key[1], view.key[0]) or view)
            ur = self.retail.layout(self.retail.find(real.key[1], real.key[0]) or real)
        except Unknown:
            return out
        umap = {off: ty for nm, ty, off in ur[0][2]}

        def pointee(ty):
            if ty[0] == "p":
                ty = ty[1]
                while ty[0] == "a":
                    ty = ty[1]
                if ty[0] == "r":
                    return ty[1]
            return None
        for nm, ty, off in vr[0][2]:
            pv, pu = pointee(ty), pointee(umap.get(off, ("b", 1, 1)))
            if pv is None or pu is None or pv is pu:
                continue
            try:
                rv = self.retail.find(pv.key[1], pv.key[0]) or pv
                ru = self.retail.find(pu.key[1], pu.key[0]) or pu
                sv = (self.retail.size_align(("r", rv), 0)[0], self.host.size_align(("r", pv), 1)[0])
                su = (self.retail.size_align(("r", ru), 0)[0], self.host.size_align(("r", pu), 1)[0])
            except Unknown:
                continue
            if sv[0] == su[0] and sv[1] != su[1]:
                out.append(dict(file=path, line=line, func=f["name"] if f else None, view=view.names[0],
                                expr=" ".join(operand.split())[:100], cls="P-stride", rank="high",
                                real=real.names[0], how=f"pointee {pv.names[0]} vs {pu.names[0]}",
                                field=nm, retail_off=off, view_host_off=sv[1], real_host_off=su[1], leaf="sizeof",
                                note=f"entry size retail 0x{sv[0]:X}, host 0x{sv[1]:X} (view) vs 0x{su[1]:X}"))
        return out

    def interior(self, owner, mname, fl):
        """A view laid over `&owner->mname`: its fields (retail offset ro, host ho) against owner's own layout.
        -> list of mismatches, or None when the layouts cannot be compared."""
        try:
            rl = self.retail.layout(self.retail.find(owner.key[1], owner.key[0]) or owner)[0][2]
            hl = self.host.layout(owner)[1][2]
        except Unknown:
            return None
        mo = [ro for nm, _, ro in rl if nm == mname]
        mh = [ho for nm, _, ho in hl if nm == mname]
        if not mo or not mh:
            return None
        bad = []
        for nm, ty, ro, ho in fl:
            mp = self.map_pair(owner, mo[0] + ro)
            if mp is None:
                return None
            if mp[0] != mh[0] + ho:
                bad.append((nm, ro, ho, mp))
        return bad

    def map_pair(self, real, roff):
        """Retail offset roff of `real` -> host (offset, leaf)."""
        try:
            rl = self.retail.layout(self.retail.find(real.key[1], real.key[0]) or real)
            hl = self.host.layout(real)
        except Unknown:
            return None
        # walk the two layouts in parallel through the retail one
        return walk(self.retail, self.host, self.retail.find(real.key[1], real.key[0]) or real, real, roff)

    def host_pair(self, real):
        return self.host

    def param_calls(self, texts, member_types):
        out = []
        vparams = {}
        for path, t in texts.items():
            for f in self.functions(path, t):
                for k, p in enumerate(split_top(f["params"])):
                    pm = re.match(r"\s*(?:const\s+)?((?:struct\s+)?[A-Za-z_]\w*)\s*\*\s*\w*\s*$", p)
                    if pm:
                        v = self.view_of(pm.group(1), path)
                        if v and not path.startswith("include/"):
                            vparams.setdefault(f["name"], []).append((k, v, path, f))
        if not vparams:
            return out
        call_re = re.compile(r"\b(" + "|".join(re.escape(n) for n in vparams) + r")\s*\(")
        import bisect
        for path, t in texts.items():
            if not call_re.search(t):
                continue
            self.file_decls = self.file_decl_table(t, path)
            fns = self.functions(path, t)
            fstarts = [f["start"] for f in fns]
            for m in call_re.finditer(t):
                ob = m.end() - 1
                cb = match_close(t, ob, "(", ")")
                if cb < 0:
                    continue
                pre = t[max(0, m.start() - 10):m.start()]
                if re.search(r"\b(?:void|u32|s32|int|static|extern|f32)\s+$", pre):
                    continue
                args = split_top(t[ob + 1:cb])
                k = bisect.bisect_right(fstarts, m.start()) - 1
                f = fns[k] if k >= 0 and fns[k]["end"] > m.start() else None
                ctx = dict(path=path, decls=f["decl"] if f else {})
                for idx, view, vpath, fdef in vparams[m.group(1)]:
                    if idx >= len(args):
                        continue
                    if self.only and self.only not in path and self.only not in view.names[0] and self.only not in m.group(1):
                        continue
                    r = self.resolve(args[idx], ctx)
                    if not r:
                        continue
                    line = t.count("\n", 0, m.start()) + 1
                    fl = self.views[view.key][1]
                    cands = []
                    if r["rec"] is not None and r["rec"].key != view.key:
                        cands.append(r["rec"])
                    for real in cands:
                        for nm, ty, ro, ho in fl:
                            mp = self.map_pair(real, ro)
                            if mp is not None and mp[0] != ho:
                                out.append(dict(file=path, line=line, func=f["name"] if f else None, view=view.names[0],
                                                expr=f"{m.group(1)}(arg {idx}) <- {' '.join(args[idx].split())[:80]}",
                                                cls="P-param", rank="info" if ho != ro else "high", real=real.names[0], how="argument",
                                                field=nm, retail_off=ro, view_host_off=ho, real_host_off=mp[0],
                                                leaf=mp[1], note=f"param of {fdef['name']}"))
                                break
        return out


def walk(reg_r, reg_h, rrec, hrec, roff, depth=0):
    """Map a retail offset inside the record to (host offset, leaf name)."""
    if depth > 8:
        return None
    try:
        rl = reg_r.layout(rrec)[0][2]
        hl = reg_h.layout(hrec)[1][2]
    except Unknown:
        return None
    if len(rl) != len(hl):
        return None
    for (nm, rty, ro), (_, hty, ho) in zip(rl, hl):
        try:
            rs = reg_r.size_align(rty, 0)[0]
        except Unknown:
            return None
        if not (ro <= roff < ro + max(rs, 1)):
            if hrec.kind != "union":
                continue
        rel = roff - ro
        if hrec.kind == "union" and not (0 <= rel < max(rs, 1)):
            continue
        sub = walk_ty(reg_r, reg_h, rty, hty, rel, depth + 1)
        if sub is not None:
            return (ho + sub[0], nm + sub[1])
    return None


def walk_ty(reg_r, reg_h, rty, hty, rel, depth):
    if rty[0] == "r" and hty[0] == "r":
        r = walk(reg_r, reg_h, rty[1], hty[1], rel, depth)
        return (r[0], "." + r[1]) if r else None
    if rty[0] == "a" and hty[0] == "a":
        es = reg_r.size_align(rty[1], 0)[0]
        if es <= 0:
            return None
        idx, rem = divmod(rel, es)
        eh = reg_h.size_align(hty[1], 1)[0]
        sub = walk_ty(reg_r, reg_h, rty[1], hty[1], rem, depth + 1)
        if sub is None:
            return None
        return (idx * eh + sub[0], f"[{idx}]" + sub[1])
    return (rel, "")


def only_skip(only, path):
    return bool(only) and only not in path


def main(argv):
    if "-h" in argv or "--help" in argv:
        print(__doc__)
        return 0

    def opt(name):
        return argv[argv.index(name) + 1] if name in argv else None

    files = read_tree(opt("--rev"))
    an = Analyzer(files, opt("--only"))
    findings = an.run()
    seen, uniq = set(), []
    for f in findings:
        k = (f["cls"], f["file"], f["line"], f["view"], f.get("real"))
        if k not in seen:
            seen.add(k)
            uniq.append(f)
    findings = sorted(uniq, key=lambda f: (["high", "medium", "low", "info"].index(f["rank"]), f["file"], f["line"]))
    shown = [f for f in findings if "--all" in argv or f["rank"] in ("high", "medium")]
    for f in shown:
        print(f"[{f['rank'].upper()}] {f['cls']} {f['file']}:{f['line']} {f['func']}: view {f['view']} field "
              f"{f['field']} retail 0x{f['retail_off']:X} view-host 0x{f['view_host_off']:X}"
              + (f" real {f['real']} host 0x{f['real_host_off']:X} leaf {f['leaf']} ({f['how']})"
                 if f["real_host_off"] is not None else " (real type unresolved)"))
        print(f"    {f['expr']}" + (f"  [{f['note']}]" if f.get("note") else ""))
    c = defaultdict(int)
    for f in findings:
        c[f["cls"]] += 1
    print(f"{len(an.views)} pad views, {len(findings)} finding(s): " +
          (", ".join(f"{k} {v}" for k, v in sorted(c.items())) or "none"))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(findings, indent=1))
    if opt("--md"):
        md = ["| rank | class | where | view | real | retail | view host | real host | leaf |", "|---|---|---|---|---|---|---|---|---|"]
        for f in findings:
            md.append(f"| {f['rank']} | {f['cls']} | {f['file']}:{f['line']} {f['func'] or ''} | `{f['view']}` | "
                      f"`{f['real']}` | 0x{f['retail_off']:X} | 0x{f['view_host_off']:X} | "
                      f"{'0x%X' % f['real_host_off'] if f['real_host_off'] is not None else ''} | {f['leaf']} |")
        Path(opt("--md")).write_text("\n".join(md) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
