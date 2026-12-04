#!/usr/bin/env python3
"""Raw word/byte accesses at a retail offset over a typed record that widens on LP64 (the M-124 class).

M-124: enemy_ctrl_c.c `fn_1_D123C` ended with `entry2[4] &= ~1` (`entry2` a `u32 *`), the "storage supplied,
do not free" flag at byte 0x10 of the model table `fn_80071100` fills. The table has a pointer at +8: it is 4
bytes on the console and 8 on the LP64 host, so the flag lives at 0x14 there and the write hit another field.
The same family as M-120 / M-122, but the access is a RAW index or byte offset over a typed object:
`p[k]` (p a `u32`/`s32`/`u16`/`u8`/`f32` pointer), `((T *)p)[k]`, `*(T *)((u8 *)p + K)`, `*(T *)(base + K)`
with `base` an integer address, `*(p + k)`.

The script is a textual scan (no libclang; about 2-4 minutes over the tree: it reuses the layout engine of
padview_audit.py, which parses every record twice, retail ILP32 and host LP64, and keeps the `#if
FZGX_RETAIL_LAYOUT` / `__MWERKS__` branches apart; only the host branch is read for code). For each access with
a constant offset K (index * element size, or byte offset), `R-raw` resolves the record the base points to and
looks up the member that lives at retail offset K:

  record of the base (strongest evidence first)
    - the declaration of the base (`Rec *p`: the raw access is a view over a typed pointer);
    - what is assigned to it: a cast `(Rec *)x`, a call whose declared return type is `Rec *`, a member typed
      `Rec *` (or typed so elsewhere in the tree, as padview_audit does), another local with a record;
    - a cast of the base to `Rec *` in the same function;
    - a call that passes the base to a callee parameter typed `Rec *`, or whose body casts that parameter to
      `Rec *` (`void *arg1` ... `((Rec *)arg1)->field_10`: this is how `entry2` of fn_1_D123C is typed),
      followed through up to three pass-through callees;
    - for a parameter of the function: the records its callers pass (one level).

Classes (rank):
  R-raw HIGH    one record resolved (or several that all put the member at the same host offset), K is the
                start of a member (array element, nested member included, not a pad array) and its host
                offset differs from K: the raw access hits the member that lives at host offset K instead.
                Printed: record, retail member, host offset, member at host K, then every record resolved.
  R-raw MEDIUM  several records resolved and they disagree, K falls inside a member or lands in a pad array
                (a private signature struct that pads up to the real field: look at the real object).
  R-raw LOW     no record resolved from the evidence above, but a record the function itself names (a
                declaration or a cast) has a member at retail K whose host offset differs (shown with --all).
                Weak by construction: about 390 rows over the tree, all triaged false positives so far (the
                named record is unrelated to the base). Use it only to look for a base the evidence missed.

The evidence is position-sensitive: for a local or parameter only what lies between the assignments that
change its value around the access counts (`v = expr` other than a plain integer, `v += n`, `v++`, `&v`
passed on); a pointer reused for another object later in the function does not carry its first record.
A call whose return type is declared with different records in different files, or a record found only
through a stale prototype, is not used (the definition's return type wins). Word-for-word copies
(`((u32 *)dst)[k] = ((u32 *)src)[k]`) and `&p[k]` address computations are skipped.

Overlap with lp64_audit.py: check A reads additive address expressions (`(u8 *)p + K`, `(T *)(p + K)`) whose
base is typed, or an integer address that `iroot` traces to ONE parameter or global; check I follows only a
parameter or a global through a local one-field view, and types it from callee PROTOTYPES that take `Rec *`.
fn_1_D123C was missed by both: `entry2[4]` is an array subscript, not an additive expression, `entry2` is a
local filled from an allocator and from a table of `void *` (not a parameter), and the record is known only
because the callee (`fn_80071100(void *, void *, void *)`) casts its `arg1` to `struct fn_800711A8_Arg0 *`.
DVDGetDriveStatus (`(u8 *)v1 + 12`, v1 a local assigned from `executing`, -1, 8, 0 and 1) escapes A's root
trace for the same reason: several assignments, no unique root (lp64_audit's B reports that v1 is a pointer
kept in an integer, not the offset). Sites that A or I already report can show up here too; they are the
same defect. padview_audit.py covers padded VIEWS cast over a widening object; view_audit.py covers record
against record casts; this tool covers the accesses with no view type at all.
Limits: a base hidden behind a macro (`(*(u8 * (*)[8])&lbl)[0] + 0x88`: interview.c fn_17_3A28) or a call
result, a non-constant index and a record only known through a field of another record are not followed.

Not reported: K == 0, accesses with a non-constant index, elements wider than the base's scalar (pointer
elements), bases that are arrays or records.
A report is a lead: a raw access over a buffer that holds a console-layout FILE image (disc data converted
elsewhere), or over a record that is a register/GX packet, is not wrong. Each row shows the record and the
member the retail offset lands on.

Validation: `--rev a74aac41~1 --only enemy_ctrl_c.c` reports `fn_1_D123C` (HIGH: `entry2[4]`, record
`struct fn_800711A8_Arg0`, field_10 at host 0x14); the working tree reports nothing for it. `--rev 4905c63f`
(r175's base) also reports the four r175 sites: dvd.c DVDGetDriveStatus, interview.c fn_17_3A28, ghost_regional.c
fn_1_F1B94, font_b_regional.c fn_1_51990. Whole tree: 3-4 minutes.

Usage (decomp root):
  python3 tools/portable/rawoff_audit.py [--only SUBSTR] [--rev REV] [--all] [--json OUT] [--md OUT]
  --only SUBSTR   report findings whose file or function contains SUBSTR
  --rev REV       read src/ and include/ from a git revision instead of the working tree
  --all           also print LOW rows
  --json/--md     write the findings
Exit status: 0 (findings are a report, not a failure).
"""
import bisect
import json
import re
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import padview_audit as pv  # noqa: E402  (layout engine; read-only reuse)

SCALAR_SIZES = (1, 2, 4, 8)
INT_CAST_RE = re.compile(r"\(\s*(?:unsigned\s+int|unsigned|signed|u8|s8|u16|s16|u32|s32|int|short|char|uptr|sptr|"
                         r"size_t|long|u64|s64)\s*\)")
IDENT_CHAIN = r"[A-Za-z_]\w*(?:\s*(?:->|\.)\s*[A-Za-z_]\w*)*"
CHAIN_RE = re.compile(r"^" + IDENT_CHAIN + r"$")
SUB_RE = re.compile(r"\[\s*([^\[\]]+?)\s*\]")
MAX_K = 0x20000


def split_additive(e):
    """Top-level `+`/`-` terms of e: [(sign, text)]; None when e has a top-level ?: or comparison."""
    terms, depth, cur, sign = [], 0, [], 1
    i, n = 0, len(e)
    while i < n:
        ch = e[i]
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        elif depth == 0 and ch in "+-" and cur and "".join(cur).strip() and not (
                ch == "-" and e.startswith("->", i)) and (i + 1 >= n or e[i + 1] != e[i]):
            prev = "".join(cur).rstrip()
            if prev and prev[-1] not in "*/%&|^<>=!?:,":
                terms.append((sign, "".join(cur).strip()))
                sign = 1 if ch == "+" else -1
                cur = []
                i += 1
                continue
        elif depth == 0 and ch in "?:<>=,&|^/%" and not (ch == "&" and not "".join(cur).strip()) \
                and not e.startswith("->", i - 1):
            if ch in "?:<>=,|^/%" or (ch == "&" and e[i - 1:i + 1] == "&&"):
                return None
        cur.append(ch)
        i += 1
    if "".join(cur).strip():
        terms.append((sign, "".join(cur).strip()))
    return terms


class RawAudit(pv.Analyzer):
    def __init__(self, files, only):
        super().__init__(files, only)
        self.texts = {}
        self.defs = defaultdict(list)       # name -> [(path, f)]
        self.sigs = defaultdict(list)       # name -> [(ret text, [param types], [param names], path)]
        self.member_evidence = defaultdict(lambda: defaultdict(list))
        self.prepare()

    # ------------------------------------------------------------------ index
    def prepare(self):
        for path, text in self.files.items():
            self.texts[path] = pv.strip_comments(pv.preprocess(text, False))
        self.hdr_decls = {}
        self.fn_index = {}
        for path, t in self.texts.items():
            if path.startswith("include/"):
                for m in re.finditer(r"(?m)^(?:extern\s+)?((?:struct\s+)?[A-Za-z_]\w*)\s*(\*+)?\s*([A-Za-z_]\w*)"
                                     r"\s*(\[[^\]]*\])?\s*;", t):
                    if m.group(1) not in pv.KEYWORDS:
                        self.hdr_decls.setdefault(m.group(3), m.group(1) + (m.group(2) or "") + (m.group(4) or ""))
        for path, t in self.texts.items():
            for f in self.functions(path, t):
                body = t[f["body_start"] + 1:f["end"]]
                if "return" in body and len(body) < 200 and re.fullmatch(r"\s*return\s+[^;]+;\s*", body):
                    self.fn_index.setdefault(f["name"], (t, f))
                ret = t[f["start"]:self.name_pos(t, f)].strip()
                ptypes, pnames = self.parse_params(f["params"])
                f["ret"] = ret
                f["ptypes"], f["pnames"] = ptypes, pnames
                self.defs[f["name"]].append((path, f))
                self.sigs[f["name"]].append((ret, ptypes, pnames, path))
            for m in re.finditer(r"(?m)^[ \t]*(?:extern\s+)?([A-Za-z_][\w \t\*]*?)\b([A-Za-z_]\w*)\s*\(([^;{}()]*"
                                 r"(?:\([^;{}()]*\)[^;{}()]*)*)\)\s*;", t):
                if m.group(2) in pv.KEYWORDS or "typedef" in m.group(1):
                    continue
                ptypes, pnames = self.parse_params(m.group(3))
                self.sigs[m.group(2)].append((m.group(1).strip(), ptypes, pnames, path))
        self.build_member_evidence()

    @staticmethod
    def name_pos(t, f):
        m = re.compile(r"\b" + re.escape(f["name"]) + r"\s*\(").search(t, f["start"])
        return m.start() if m else f["start"]

    @staticmethod
    def parse_params(ptext):
        types, names = [], []
        for p in pv.split_top(ptext):
            p = p.strip()
            if not p or p == "void":
                continue
            m = re.match(r"^(.*?)([A-Za-z_]\w*)\s*(\[[^\]]*\])?\s*$", p, re.S)
            if m and m.group(1).strip() and not re.search(r"\(\s*\*", p):
                types.append(m.group(1).strip() + (m.group(3) or ""))
                names.append(m.group(2))
            else:
                types.append(p)
                names.append("")
        return types, names

    def build_member_evidence(self):
        """Members typed as a record elsewhere: `(Rec *)x->m`, `(Rec **)&x->m` (padview_audit pass 2)."""
        for path, t in self.texts.items():
            if "->" not in t and "." not in t:
                continue
            fns = self.functions(path, t)
            fstarts = [f["start"] for f in fns]
            self.file_decls = self.file_decl_table(t, path)
            for m in pv.CAST_RE.finditer(t):
                s = m.start()
                pre = t[max(0, s - 12):s].rstrip()
                if pre and (pre[-1].isalnum() or pre[-1] in "_)]") and not re.search(r"\b(return|else|case)$", pre):
                    continue
                rec = self.rec_ptr(m.group(1) + m.group(2), path)
                if not rec:
                    continue
                end = pv.parse_unary(t, m.end())
                operand = t[m.end():end]
                if not re.search(r"->|\.", operand):
                    continue
                k = bisect.bisect_right(fstarts, s) - 1
                f = fns[k] if k >= 0 and fns[k]["end"] > s else None
                r = self.resolve(operand, dict(path=path, decls=f["decl"] if f else {}))
                if r and r["member"] and r["member"][0] is not None and \
                        (m.group(2) == "*" or operand.lstrip().startswith("&")):
                    owner, mem = r["member"]
                    self.member_evidence[(owner.key, mem)][rec.key].append(rec)

    # ------------------------------------------------------------------ types
    def rec_ptr(self, tt, path):
        """Record R of a `R *` / `R[]` type text, else None."""
        try:
            ty = self.host.parse_type(tt, path)
        except pv.Unknown:
            return None
        if ty[0] in ("p", "a") and ty[1][0] == "r":
            return ty[1][1]
        return None

    def classify(self, tt, path):
        """Declared type text -> ('rec', Rec) | ('ptr', size) | ('int', 1) | None."""
        if not tt:
            return None
        try:
            ty = self.host.parse_type(tt, path)
        except pv.Unknown:
            return None
        if ty[0] == "p":
            if ty[1][0] == "r":
                return ("rec", ty[1][1])
            if ty[1][0] == "b" and ty[1][1] == ty[1][2] and ty[1][1] in SCALAR_SIZES:
                return ("ptr", ty[1][1])
            return None
        if ty[0] == "b":
            return ("int", 1) if ty[1] == 4 and ty[2] in (4, 8) else None
        return None

    def vdecl(self, name, ctx):
        return ctx["decls"].get(name) or self.file_decls.get(name) or self.hdr_decls.get(name)

    def ctx_of(self, path, f):
        return dict(path=path, decls=f["decl"] if f else {})

    def resolve_in(self, expr, ctx):
        self.file_decls = self.file_decl_table(self.texts[ctx["path"]], ctx["path"])
        try:
            return self.resolve(expr, ctx)
        except (RecursionError, pv.Unknown, IndexError):
            return None

    # ------------------------------------------------------------------ address expressions
    def esize_of(self, base, ctx):
        """Element size of the pointer value `base` (identifier chain) is typed with; 0 for a record pointer."""
        if "->" in base or "." in base:
            r = self.resolve_in(base, ctx)
            if not r or not r.get("mtype"):
                return None
            c = self.classify(r["mtype"], ctx["path"])
        else:
            c = self.classify(self.vdecl(base, ctx), ctx["path"])
        if c is None:
            return None
        return 0 if c[0] == "rec" else c[1]

    def addr(self, e, ctx):
        """Address expression -> (base text, byte offset, element size of its type) or None.
        Only a base identifier (member chain) plus constants through casts and `+`/`-`."""
        e = e.strip()
        while e.startswith("(") and pv.match_close(e, 0, "(", ")") == len(e) - 1:
            e = e[1:-1].strip()
        if not e:
            return None
        terms = split_additive(e)
        if not terms:
            return None
        sign0, first = terms[0]
        if sign0 < 0:
            return None
        r = self.addr_term(first, ctx)
        if r is None:
            return None
        base, off, es = r
        for sg, tx in terms[1:]:
            try:
                c = self.evalc(tx)
            except pv.Unknown:
                return None
            if es is None or es == 0:
                return None
            off += sg * c * es
        return base, off, es

    def evalc(self, tx):
        return self.host.evalc(tx.strip())

    def addr_term(self, t, ctx):
        t = t.strip()
        while t.startswith("(") and pv.match_close(t, 0, "(", ")") == len(t) - 1:
            t = t[1:-1].strip()
            if "+" in t or "-" in t.replace("->", ""):
                return self.addr(t, ctx)
        cm = pv.CAST_RE.match(t)
        if cm:
            if pv.parse_unary(t, cm.end()) < len(t.rstrip()):
                return None
            inner = self.addr(t[cm.end():], ctx)
            if inner is None:
                return None
            ty = cm.group(1) + cm.group(2)
            try:
                pt = self.host.parse_type(ty, ctx["path"])
            except pv.Unknown:
                return inner
            if pt[0] == "p" and pt[1][0] == "b" and pt[1][1] == pt[1][2]:
                return inner[0], inner[1], pt[1][1]
            if pt[0] == "p" and pt[1][0] == "r":
                return inner[0], inner[1], 0
            return inner[0], inner[1], None
        im = INT_CAST_RE.match(t)
        if im:
            inner = self.addr(t[im.end():], ctx)
            return (inner[0], inner[1], 1) if inner else None
        if CHAIN_RE.match(t):
            base = re.sub(r"\s+", "", t)
            es = self.esize_of(base, ctx)
            return base, 0, es
        return None

    # ------------------------------------------------------------------ access finder
    def accesses(self, path, t, f, ctx):
        """Raw accesses with a constant offset in the function body: [(pos, base, K, width, kind)]."""
        body = t[f["body_start"] + 1:f["end"]]
        base0 = f["body_start"] + 1
        out = {}
        # subscripts: X[C]
        for m in SUB_RE.finditer(body):
            try:
                idx = self.evalc(m.group(1))
            except pv.Unknown:
                continue
            j = m.start()
            while j > 0 and body[j - 1] in " \t":
                j -= 1
            if j == 0:
                continue
            if body[j - 1] == ")":
                o = j - 1
                depth = 0
                while o >= 0:
                    if body[o] == ")":
                        depth += 1
                    elif body[o] == "(":
                        depth -= 1
                        if depth == 0:
                            break
                    o -= 1
                if o < 0:
                    continue
                if o > 0 and (body[o - 1].isalnum() or body[o - 1] == "_"):
                    continue  # a call result
                obj = body[o:j]
            elif body[j - 1].isalnum() or body[j - 1] == "_":
                o = j
                while o > 0 and (body[o - 1].isalnum() or body[o - 1] == "_" or body[o - 1] in " \t>.-"):
                    if body[o - 1] in " \t" and not re.match(r"\s*(->|\.)", body[o:j]) and \
                            not (o >= 2 and body[o - 2:o] == "->"):
                        break
                    o -= 1
                obj = body[o:j].strip()
                if o > 0 and body[o - 1] in "]":
                    continue
                if re.match(r"^(?:return|else|case|sizeof)\b", obj):
                    continue
                if not CHAIN_RE.match(re.sub(r"\s+", "", obj)):
                    continue
            else:
                continue
            if re.search(r"&\s*$", body[:o]):
                continue  # `&p[k]`: an address, not an access
            r = self.addr(obj, ctx)
            if r is None or not r[2]:
                continue
            base, off, es = r
            K = off + idx * es
            out[(m.start(), base, K)] = (base0 + o, base, K, es, "subscript")
        # dereferences: *(T *)(addr) and *(addr)
        for m in re.finditer(r"\*", body):
            i = m.start()
            p = body[:i].rstrip()
            if p and (p[-1].isalnum() or p[-1] in "_)]") and not re.search(r"\b(return|else|case)$", p):
                continue
            j = i + 1
            end = pv.parse_unary(body, j)
            operand = body[j:end].strip()
            if not operand:
                continue
            width = None
            cm = pv.CAST_RE.match(operand)
            if cm:
                try:
                    pt = self.host.parse_type(cm.group(1) + cm.group(2), ctx["path"])
                    if pt[0] == "p" and pt[1][0] == "b" and pt[1][1] == pt[1][2]:
                        width = pt[1][1]
                except pv.Unknown:
                    pass
            if re.match(r"^\(\s*\w+\s*\*+\s*\)\s*\*", operand):
                continue
            r = self.addr(operand, ctx)
            if r is None:
                continue
            base, off, es = r
            if width is None:
                width = es
            if not width:
                continue
            out.setdefault((i, base, off), (base0 + i, base, off, width, "deref"))
        res = [v for v in out.values() if 0 < v[2] < MAX_K]
        return sorted(res)

    # ------------------------------------------------------------------ record evidence
    def param_recs(self, callee, i, depth=0):
        """Records the callee's parameter i is typed or cast to (declaration, then casts in the body)."""
        out = {}
        if depth > 3:
            return out
        for ret, ptypes, pnames, path in self.sigs.get(callee, ()):
            if i < len(ptypes):
                rec = self.rec_ptr(ptypes[i], path)
                if rec:
                    out[rec.key] = (rec, f"parameter {i} of {callee} is typed {rec.names[0]} *")
        if out:
            return out
        for path, f in self.defs.get(callee, ()):
            if i >= len(f["pnames"]) or not f["pnames"][i]:
                continue
            pn = f["pnames"][i]
            t = self.texts[path]
            body = t[f["body_start"] + 1:f["end"]]
            ctx = self.ctx_of(path, f)
            for rec, how in self.var_recs_body(pn, body, ctx, depth + 1, with_assign=False).values():
                out[rec.key] = (rec, f"{callee} treats its parameter {i} as {rec.names[0]} ({how})")
        return out

    def calls_with_arg(self, name, body, with_pos=False):
        """[(callee, index)] ([(pos, callee, index)]) of calls in body that pass the plain identifier `name`."""
        out = []
        for m in re.finditer(r"\b([A-Za-z_]\w*)\s*\(", body):
            if m.group(1) in pv.KEYWORDS or m.group(1) in ("sizeof", "if", "while", "for", "switch"):
                continue
            ob = m.end() - 1
            cb = pv.match_close(body, ob, "(", ")")
            if cb < 0:
                continue
            args = pv.split_top(body[ob + 1:cb])
            for k, a in enumerate(args):
                a = a.strip()
                while True:
                    cm = pv.CAST_RE.match(a) or INT_CAST_RE.match(a)
                    if not cm:
                        break
                    a = a[cm.end():].strip()
                if a == name:
                    out.append((m.start(), m.group(1), k) if with_pos else (m.group(1), k))
        return out

    def var_recs_body(self, v, body, ctx, depth, with_assign=True):
        """Records evidenced for identifier v inside one function body: {key: (Rec, how)}."""
        out = {}
        if depth > 4:
            return out
        ve = re.escape(v)
        for m in re.finditer(r"\(\s*((?:const\s+|volatile\s+)*(?:struct\s+|union\s+)?[A-Za-z_]\w*)\s*\*\s*\)\s*\(?\s*"
                             + ve + r"\b(?!\s*(?:->|\.|\[|\())", body):
            rec = self.rec_ptr(m.group(1) + "*", ctx["path"])
            if rec:
                out.setdefault(rec.key, (rec, f"cast of {v}"))
        if with_assign:
            for m in re.finditer(r"(?<![\w.>])" + ve + r"\s*=(?!=)\s*([^;]+?)\s*;", body):
                for rec, how in self.expr_recs(m.group(1), ctx, depth + 1).values():
                    out.setdefault(rec.key, (rec, f"{v} = {how}"))
        for callee, k in self.calls_with_arg(v, body):
            for rec, how in self.param_recs(callee, k, depth).values():
                out.setdefault(rec.key, (rec, how))
        return out

    def segment_recs(self, v, body, apos, ctx):
        """Records evidenced for local/parameter v at body offset apos: only the evidence between the
        two events that change v's value (assignment, `+=`, `++`, `&v` passed on) around the access.
        -> ({key: (Rec, how)}, starts_at_function_entry)."""
        ve = re.escape(v)
        ev = []   # (pos, kind, payload)
        for m in re.finditer(r"\(\s*((?:const\s+|volatile\s+)*(?:struct\s+|union\s+)?[A-Za-z_]\w*)\s*\*\s*\)\s*\(?\s*"
                             + ve + r"\b(?!\s*(?:->|\.|\[|\())", body):
            rec = self.rec_ptr(m.group(1) + "*", ctx["path"])
            if rec:
                ev.append((m.start(), "ev", (rec, f"cast of {v}")))
        for m in re.finditer(r"(?<![\w.>])" + ve + r"\s*=(?!=)\s*([^;]+?)\s*;", body):
            # the new value takes effect after the statement; a plain integer (NULL, a status code)
            # does not change what the pointer is a view of
            if not re.fullmatch(r"-?(?:0[xX][0-9a-fA-F]+|\d+)[uUlL]*", m.group(1).strip()):
                ev.append((m.end(), "kill", None))
            for rec, how in self.expr_recs(m.group(1), ctx, 1).values():
                ev.append((m.end() + 0.5, "ev", (rec, f"{v} = {how}")))
        for m in re.finditer(r"(?<![\w.>])" + ve + r"\s*(?:[-+*|&^]=|\+\+|--)|(?:\+\+|--)\s*" + ve + r"\b", body):
            semi = body.find(";", m.end())
            ev.append((semi if semi >= 0 else m.end(), "kill", None))
        for m in re.finditer(r"(?<!&)&\s*" + ve + r"\b(?!\s*[\[.\-])", body):
            ev.append((m.start(), "kill", None))
        for pos, callee, k in self.calls_with_arg(v, body, True):
            for rec, how in self.param_recs(callee, k, 0).values():
                ev.append((pos, "ev", (rec, how)))
        ev.sort(key=lambda e: e[0])
        lo = max([e[0] for e in ev if e[1] == "kill" and e[0] < apos] or [-1])
        hi = min([e[0] for e in ev if e[1] == "kill" and e[0] > apos] or [len(body) + 1])
        out = {}
        for pos, kind, pay in ev:
            if kind == "ev" and lo < pos < hi:
                out.setdefault(pay[0].key, pay)
        return out, lo < 0

    def expr_recs(self, e, ctx, depth):
        """Records an expression is typed with: {key: (Rec, how)}."""
        out = {}
        e = e.strip()
        if depth > 5 or not e:
            return out
        while e.startswith("(") and pv.match_close(e, 0, "(", ")") == len(e) - 1:
            e = e[1:-1].strip()
        cm = pv.CAST_RE.match(e)
        if cm:
            rec = self.rec_ptr(cm.group(1) + cm.group(2), ctx["path"])
            if rec:
                out[rec.key] = (rec, f"cast ({rec.names[0]} *)")
                return out
            return self.expr_recs(e[cm.end():], ctx, depth + 1)
        im = INT_CAST_RE.match(e)
        if im:
            return self.expr_recs(e[im.end():], ctx, depth + 1)
        cm2 = re.match(r"([A-Za-z_]\w*)\s*\(", e)
        if cm2 and cm2.group(1) not in pv.KEYWORDS:
            # the definition's return type wins; prototypes count only when they all agree (a stale
            # prototype of an allocator that returns another record must not type every caller)
            sigs = [(d["ret"], pth) for pth, d in self.defs.get(cm2.group(1), ())] or \
                [(r[0], r[3]) for r in self.sigs.get(cm2.group(1), ())]
            recs = {(self.rec_ptr(ret, pth).key if self.rec_ptr(ret, pth) else None) for ret, pth in sigs}
            if len(recs) == 1 and None not in recs:
                rec = self.rec_ptr(*sigs[0])
                out[rec.key] = (rec, f"result of {cm2.group(1)}")
            return out
        if e.startswith("&"):
            inner = e[1:].strip()
            if CHAIN_RE.match(re.sub(r"\s+", "", inner)) and "->" not in inner and "." not in inner:
                d = self.vdecl(inner, ctx)
                if d:
                    try:
                        ty = self.host.parse_type(d, ctx["path"])
                    except pv.Unknown:
                        return out
                    if ty[0] == "r":
                        out[ty[1].key] = (ty[1], f"&{inner}")
            return out
        ec = re.sub(r"\s+", "", e)
        if CHAIN_RE.match(ec):
            if "->" in ec or "." in ec:
                r = self.resolve_in(ec, ctx)
                if r and r.get("rec") is not None:
                    out[r["rec"].key] = (r["rec"], f"member {ec}")
                elif r and r.get("member") and r["member"][0] is not None:
                    ev = self.member_evidence.get((r["member"][0].key, r["member"][1]), {})
                    for k, recs in ev.items():
                        out[k] = (recs[0], f"member {ec} typed {recs[0].names[0]} elsewhere")
            else:
                c = self.classify(self.vdecl(ec, ctx), ctx["path"])
                if c and c[0] == "rec":
                    out[c[1].key] = (c[1], f"{ec}")
        return out

    def base_recs(self, base, f, path, ctx, apos):
        """-> ({key: (Rec, how)}, declared?, at function entry)."""
        t = self.texts[path]
        body = t[f["body_start"] + 1:f["end"]]
        if "->" in base or "." in base:
            return self.expr_recs(base, ctx, 0), False, False
        c = self.classify(self.vdecl(base, ctx), path)
        if c and c[0] == "rec":
            return {c[1].key: (c[1], "declared")}, True, False
        recs, entry = self.segment_recs(base, body, apos, ctx)
        return recs, False, entry

    def locate(self, real, K):
        """Retail offset K of `real` -> (host offset, leaf path, exact member start) or None."""
        rr = self.retail.find(real.key[1], real.key[0]) or real
        try:
            return self._loc(rr, real, K, 0)
        except (pv.Unknown, RecursionError):
            return None

    def _loc(self, rrec, hrec, roff, depth):
        if depth > 8:
            return None
        rl = self.retail.layout(rrec)[0][2]
        hl = self.host.layout(hrec)[1][2]
        if len(rl) != len(hl):
            return None
        for (nm, rty, ro), (_, hty, ho) in zip(rl, hl):
            rs = self.retail.size_align(rty, 0)[0]
            if hrec.kind == "union":
                rel = roff
                if not (0 <= rel < max(rs, 1)):
                    continue
            else:
                if not (ro <= roff < ro + max(rs, 1)):
                    continue
                rel = roff - ro
            sub = self._loc_ty(rty, hty, rel, depth + 1)
            if sub is not None:
                return ho + sub[0], nm + sub[1], sub[2]
        return None

    def _loc_ty(self, rty, hty, rel, depth):
        if rty[0] == "r" and hty[0] == "r":
            r = self._loc(rty[1], hty[1], rel, depth)
            return (r[0], "." + r[1], r[2]) if r else None
        if rty[0] == "a" and hty[0] == "a":
            es = self.retail.size_align(rty[1], 0)[0]
            if es <= 0:
                return None
            idx, rem = divmod(rel, es)
            eh = self.host.size_align(hty[1], 1)[0]
            sub = self._loc_ty(rty[1], hty[1], rem, depth + 1)
            if sub is None:
                return None
            return idx * eh + sub[0], f"[{idx}]" + sub[1], sub[2]
        return rel, "", rel == 0

    def host_leaf(self, real, H):
        """Name of the member of `real` that lives at host byte H."""
        try:
            hl = self.host.layout(real)[1][2]
            for nm, ty, off in hl:
                sz = self.host.size_align(ty, 1)[0]
                if off <= H < off + max(sz, 1):
                    return nm
        except (pv.Unknown, RecursionError):
            pass
        return "?"

    # ------------------------------------------------------------------ scan
    def scan(self):
        items = []   # accesses whose base is a parameter without local evidence (resolved from the callers)
        findings = []
        for path, t in sorted(self.texts.items()):
            if not path.startswith(("src/", "include/")):
                continue
            if self.only and self.only not in path and not any(self.only in f["name"] for f in self.functions(path, t)):
                continue
            self.file_decls = self.file_decl_table(t, path)
            for f in self.functions(path, t):
                if self.only and self.only not in path and self.only not in f["name"]:
                    continue
                ctx = self.ctx_of(path, f)
                accs = self.accesses(path, t, f, ctx)
                for pos, base, K, w, kind in accs:
                    if self.is_copy(t, pos, base, K, accs):
                        continue
                    line = t.count("\n", 0, pos) + 1
                    snippet = " ".join(t[pos:pos + 70].split())
                    row = dict(file=path, line=line, func=f["name"], base=base, K=K, width=w, kind=kind,
                               expr=snippet)
                    recs, declared, entry = self.base_recs(base, f, path, ctx, pos - f["body_start"] - 1)
                    if not recs and entry and base in f["pnames"]:
                        items.append((row, f, path, f["pnames"].index(base)))
                        continue
                    findings += self.judge(row, recs, f, path, ctx)
        # phase 2: callers of the parameters
        findings += self.judge_params(items)
        return findings

    @staticmethod
    def is_copy(t, pos, base, K, accs):
        """The statement holds another access at the same offset over another base: a word-for-word copy
        of two objects of one layout (`((u32 *)dst)[1] = ((u32 *)src)[1]`), right on both targets."""
        s0 = max(t.rfind(";", 0, pos), t.rfind("{", 0, pos), t.rfind("}", 0, pos)) + 1
        s1 = t.find(";", pos)
        return any(o[1] != base and o[2] == K and s0 <= o[0] < s1 for o in accs)

    def judge(self, row, recs, f, path, ctx):
        K = row["K"]
        if not recs:
            return self.judge_low(row, f, path, ctx)
        located = []
        for rec, how in recs.values():
            loc = self.locate(rec, K)
            if loc is not None:
                located.append((rec, how, loc))
        bad = [x for x in located if x[2][0] != K]
        if not bad:
            return []
        hosts = {h for _, _, (h, _, _) in bad}
        agree = len(bad) == len(located) and len(hosts) == 1
        rec, how, (H, leaf, exact) = bad[0]
        inpad = bool(re.search(r"(?:^|\.)(?:pad|_)\w*(?:\[\d+\])*$", leaf))
        notes = []
        if not exact:
            notes.append("K is inside a member")
        if inpad:
            notes.append("K lands in a pad array")
        if len(located) > 1:
            notes.append(f"{len(located)} records resolved, {len(bad)} disagree" + (", all agree" if agree else ""))
        rank = "high" if ((len(located) == 1 or agree) and exact and not inpad) else "medium"
        return [dict(row, cls="R-raw", rank=rank, record=rec.names[0], how=how, leaf=leaf, host_off=H,
                     host_leaf=self.host_leaf(rec, K), note="; ".join(notes),
                     records=[f"{r.names[0]}.{lf} host 0x{h:X} <- {hw}" for r, hw, (h, lf, _) in located])]

    def judge_low(self, row, f, path, ctx):
        K = row["K"]
        t = self.texts[path]
        body = t[f["body_start"] + 1:f["end"]]
        seen = {}
        for d in ctx["decls"].values():
            r = self.rec_ptr(d, path)
            if r:
                seen[r.key] = r
        for m in pv.CAST_RE.finditer(body):
            r = self.rec_ptr(m.group(1) + m.group(2), path)
            if r:
                seen.setdefault(r.key, r)
        out = []
        for rec in seen.values():
            loc = self.locate(rec, K)
            if loc and loc[0] != K and loc[2]:
                out.append(dict(row, cls="R-raw", rank="low", record=rec.names[0], how="named in the function",
                                leaf=loc[1], host_off=loc[0], host_leaf=self.host_leaf(rec, K), note="",
                                records=[]))
        return out

    def judge_params(self, items):
        if not items:
            return []
        names = sorted({f["name"] for _, f, _, _ in items})
        call_re = re.compile(r"\b(" + "|".join(re.escape(n) for n in names) + r")\s*\(")
        cands = defaultdict(lambda: defaultdict(dict))   # (fname, idx) -> key -> (rec, how)
        for path, t in self.texts.items():
            if not call_re.search(t):
                continue
            fns = self.functions(path, t)
            fstarts = [f["start"] for f in fns]
            for m in call_re.finditer(t):
                pre = t[max(0, m.start() - 12):m.start()]
                if re.search(r"\b(?:void|u32|s32|int|static|extern|f32|u8|s8|u16|s16|char|s16)\s*\**\s*$", pre):
                    continue
                ob = m.end() - 1
                cb = pv.match_close(t, ob, "(", ")")
                if cb < 0:
                    continue
                args = pv.split_top(t[ob + 1:cb])
                k = bisect.bisect_right(fstarts, m.start()) - 1
                cf = fns[k] if k >= 0 and fns[k]["end"] > m.start() else None
                ctx = self.ctx_of(path, cf)
                wanted = {idx for _, f, _, idx in items if f["name"] == m.group(1)}
                for idx in wanted:
                    if idx >= len(args):
                        continue
                    for rec, how in self.expr_recs(args[idx], ctx, 0).values():
                        cands[(m.group(1), idx)][rec.key] = (rec, f"caller {cf['name'] if cf else '?'} "
                                                                  f"({path.split('/')[-1]}) passes {how}")
                    # a plain identifier typed in the caller by its own evidence
                    a = re.sub(r"\s+", "", args[idx])
                    while pv.CAST_RE.match(a) is None and INT_CAST_RE.match(a):
                        a = a[INT_CAST_RE.match(a).end():]
                    if cf and CHAIN_RE.match(a) and "->" not in a and "." not in a:
                        body = t[cf["body_start"] + 1:cf["end"]]
                        for rec, how in self.var_recs_body(a, body, ctx, 1).values():
                            cands[(m.group(1), idx)][rec.key] = (rec, f"caller {cf['name']} ({path.split('/')[-1]}) "
                                                                      f"passes {a}: {how}")
        out = []
        for row, f, path, idx in items:
            recs = dict(cands.get((f["name"], idx), {}))
            ctx = self.ctx_of(path, f)
            self.file_decls = self.file_decl_table(self.texts[path], path)
            out += self.judge(row, recs, f, path, ctx)
        return out


def main(argv):
    if "-h" in argv or "--help" in argv:
        print(__doc__)
        return 0

    def opt(name):
        return argv[argv.index(name) + 1] if name in argv else None

    files = pv.read_tree(opt("--rev"))
    an = RawAudit(files, opt("--only"))
    findings = an.scan()
    seen, uniq = set(), []
    for f in findings:
        k = (f["file"], f["line"], f["base"], f["K"])
        if k not in seen:
            seen.add(k)
            uniq.append(f)
    order = ["high", "medium", "low"]
    findings = sorted(uniq, key=lambda f: (order.index(f["rank"]), f["file"], f["line"]))
    show_all = "--all" in argv
    for f in findings:
        if f["rank"] == "low" and not show_all:
            continue
        print(f"[{f['rank'].upper()}] R-raw {f['file']}:{f['line']} {f['func']}: {f['base']} +0x{f['K']:X} "
              f"(w{f['width']}) -> {f['record']}.{f['leaf']} retail, host 0x{f['host_off']:X}; host 0x{f['K']:X} is "
              f"{f['host_leaf']} ({f['how']})")
        print(f"    {f['expr']}" + (f"  [{f['note']}]" if f.get("note") else ""))
        if len(f.get("records") or []) > 1:
            print("    records: " + "; ".join(f["records"]))
    c = defaultdict(int)
    for f in findings:
        c[f["rank"]] += 1
    print(f"{len(findings)} finding(s): " + (", ".join(f"{k} {c[k]}" for k in order if c[k]) or "none"))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(findings, indent=1))
    if opt("--md"):
        md = ["| rank | where | base | K | record.member (retail) | host | host K is |", "|---|---|---|---|---|---|---|"]
        for f in findings:
            md.append(f"| {f['rank']} | {f['file']}:{f['line']} {f['func']} | `{f['base']}` | 0x{f['K']:X} | "
                      f"`{f['record']}.{f['leaf']}` | 0x{f['host_off']:X} | {f['host_leaf']} |")
        Path(opt("--md")).write_text("\n".join(md) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
