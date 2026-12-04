#!/usr/bin/env python3
"""Pointer members behind an odd-word offset in a view cast over a record that widens on LP64 (the M-123 shape).

M-123 (coli.c `ModelRef`): the placed-object model reference was `{ u8 pad_0[0xC]; Model *model; }` and was
read through `((ModelRef *)obj->unk_8)->model`, a cast from a MEMBER of a record. The real object
(`ColiModelEntry { u32; s32; ColiModelFrame *frames; ColiCollModel *model; }`) keeps `model` at 0xC on the
console and at 0x10 on LP64 because `frames` widens; the view only reached the right byte because
`pad_0[0xC]` plus 8-byte alignment lands on 0x10. padview_audit.py compares the view's host offset with the
real one and finds nothing when they agree, and it does not notice that the view stands for a record with a
widening member hidden behind its pad. This audit looks at the pointer itself.

A pointer-sized member (`T *`, `void *`, function pointer, `uptr`/`sptr`) whose RETAIL offset is 4 modulo 8
sits at +4 on the host unless something before it widens. A view that covers the bytes before it with pad
arrays (`pad*`, `unk*`, `unused*`, `dummy*`, `_*` arrays of bytes/words) is right only when the real object
widens by exactly that much; whatever lays out the real object differently (a member added, a pointer made
typed) moves the real pointer and the view silently reads the wrong bytes.

The script is a textual scan like padview_audit.py, whose layout engine (retail ILP32 / host LP64 parse of
every struct, `#if FZGX_RETAIL_LAYOUT` and `__MWERKS__` branches apart), operand resolution (typed variable,
member, call to an inline reader, cast, the type the same member is cast to elsewhere in the tree) and
revision reader it imports and does not modify. It follows three routes to a view: `(View *)expr` casts,
locals/parameters declared `View *` that are assigned an expression, and calls that pass a record to a
`View *` parameter.

Per view V and pointer member F of V at retail offset RO (RO % 8 == 4) with host offset HO, and per resolved
real record R whose retail offset RO is at host offset HR (kind of the finding):
  mismatch    HO != HR: the view reads another field on the host.
  hidden      HO == HR but V covers the bytes before F with pad arrays while R has a member there that widens
              and V has no member of its own at that offset: right only by alignment (ModelRef: RO 0xC,
              HR = HO = 0x10, `frames` hidden behind pad_0[0xC]).
  unresolved  R is not known (the operand is opaque): only for views that cover F with a pad.
Ranks:
  HIGH    R resolved from the operand (typed variable, member, call, cast, every other typing of the
          member), one candidate only, F is read (`->F` on the cast, or on the variable the cast/assignment
          feeds, or in the callee of a call) and the real offset is a member, not an opaque pad.
  MEDIUM  R is unresolved and F is read through a private view that adds only the bare alignment shift
          (HO-RO == 4).
  LOW     F is not read here, several types are candidates (every "typed elsewhere" cast is another view
          of the object), the real offset lies in an opaque pad of R (no member to compare), or the view
          already carries a host-specific offset (--all).
Skipped as the same type or not a record: `typedef A B;` aliases of the view and the real type, the address
of a pointer slot (`(View *)&global_pointer`), arrays whose pad length differs between the retail and the
host branch of the real record (nothing to map linearly). Members are paired by name, so a layout written
separately under `#if FZGX_RETAIL_LAYOUT` may reorder them.
Each finding prints the view, the pointer member, both retail/host offsets of view and real, and why.
A report is a lead: a cast over a freshly allocated byte buffer or a view only copied is not wrong.

Validation: `--rev 382ae005^` (the tree before M-123's fix; `771051ea^` already has it) reports ModelRef in
coli.c fn_1_15578 and fn_1_163BC as HIGH/hidden (RO 0xC, host 0x10); the working tree reports nothing for it.

Usage (decomp root):
  python3 tools/portable/padptr_audit.py [--only SUBSTR] [--rev REV] [--all] [--json OUT] [--md OUT]
  --only SUBSTR   report findings whose file, function or view name contains SUBSTR
  --rev REV       read src/ and include/ from a git revision instead of the working tree
  --all           also print LOW rows
  --json/--md     write the findings (all ranks)
  --no-scan-cache scan again (FZGX_SCAN_CACHE=0 and --rev do too)
The findings of the whole tree are kept in .fzgx/portable/scan_cache/padptr-<hash>.json, keyed by every src/
and include/ text and the sources of this script and padview_audit.py, so a second run is instant; `--only`
filters the report afterwards.
Exit status: 0 (findings are a report, not a failure). A scan takes about 2-3 minutes over the tree.
"""
import bisect
import hashlib
import json
import os
import re
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import padview_audit as pv  # noqa: E402

Unknown = pv.Unknown
RANKS = ["high", "medium", "low"]
OPAQUE_LEAF = re.compile(r"(?:^|\.)(?:pad|unk|unused|dummy|_|unknown|reserved)\w*\[\d+\]$")


def ptrish(ty):
    """A pointer-sized member: a pointer type (function pointers parse as `void *`) or uptr/sptr/size_t."""
    return ty[0] == "p" or (ty[0] == "b" and (ty[1], ty[2]) == (4, 8))


def is_pad(nm, ty):
    return ty[0] == "a" and bool(pv.PAD_NAME.match(nm or "_")) and ty[1][0] == "b" and ty[1][1] in (1, 4)


def find_ptr_views(host, retail):
    """key -> (rec, fields, modeled); fields are pointer members at a retail offset of 4 modulo 8:
    (name, type, retail offset, host offset, covered by a pad array); modeled: retail offsets of the view's
    non-pad members."""
    views = {}
    seen = set()
    for recs in host.byname.values():
        for rec in recs:
            if id(rec) in seen or rec.kind == "union":
                continue
            seen.add(id(rec))
            try:
                mems = host.layout(rec)[1][2]
                rl = retail.layout(retail.find(rec.key[1], rec.key[0]) or rec)
            except Unknown:
                continue
            rmems = rl[0][2]
            if len(rmems) != len(mems):
                continue
            # members are paired by name: a layout written separately under `#if FZGX_RETAIL_LAYOUT` may reorder them
            rname = {nm: off for nm, _, off in rmems}
            if len(rname) == len(rmems) and set(rname) == {m[0] for m in mems}:
                rmems = [(nm, ty, rname[nm]) for nm, ty, _ in mems]
            fields = []
            modeled = set()
            covered = False
            for j, (nm, ty, ho) in enumerate(mems):
                if is_pad(nm, ty):
                    covered = True
                    continue
                ro = rmems[j][2]
                modeled.add(ro)
                if ptrish(ty) and ro % 8 == 4:
                    fields.append((nm, ty, ro, ho, covered))
            if fields:
                views[rec.key] = (rec, fields, modeled)
    return views


def walk(reg_r, reg_h, rrec, hrec, roff, depth=0):
    """padview_audit.walk, except that an array whose length differs between the two layouts (a pad written
    separately under `#if FZGX_RETAIL_LAYOUT`) is not mapped linearly: there is no member to follow."""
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
        if rty[2] != hty[2]:
            return None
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


class PtrPad(pv.Analyzer):
    def __init__(self, files, only):
        super().__init__(files, only)
        self.pviews = find_ptr_views(self.host, self.retail)

    # --- a record named by a type text, if it is one of the views
    def pview_of(self, name, path):
        t = self.host.norm(name)
        for _ in range(6):
            r = self.host.find(t, path)
            if r:
                return r if r.key in self.pviews else None
            td = self.host.typedefs.get((path, t)) or self.host.typedefs.get(("", t))
            if not td:
                return None
            t = self.host.norm(td)
            if t.endswith("*"):
                return None
        return None

    def prepare(self):
        """Function index of single-return readers, per-file texts and every record cast (padview's passes 1-2)."""
        member_types = defaultdict(lambda: defaultdict(list))
        self.hdr_decls = {}
        self.fn_index = {}
        texts = {p: pv.strip_comments(pv.preprocess(t, False)) for p, t in self.files.items()}
        for path, t in texts.items():
            if path.startswith("include/"):
                for m in re.finditer(r"(?m)^(?:extern\s+)?((?:struct\s+)?[A-Za-z_]\w*)\s*(\*+)?\s*([A-Za-z_]\w*)\s*"
                                     r"(\[[^\]]*\])?\s*;", t):
                    if m.group(1) not in pv.KEYWORDS:
                        self.hdr_decls.setdefault(m.group(3), m.group(1) + (m.group(2) or "") + (m.group(4) or ""))
        for path, t in texts.items():
            if "return" not in t:
                continue
            for f in self.functions(path, t):
                body = t[f["body_start"] + 1:f["end"]]
                if len(body) < 200 and re.fullmatch(r"\s*return\s+[^;]+;\s*", body):
                    self.fn_index.setdefault(f["name"], (t, f))
        casted = []
        for path, t in texts.items():
            self.file_decls = self.file_decl_table(t, path)
            fns = self.functions(path, t)
            fstarts = [f["start"] for f in fns]
            for m in pv.CAST_RE.finditer(t):
                s = m.start()
                pre = t[max(0, s - 12):s].rstrip()
                if pre and (pre[-1].isalnum() or pre[-1] in "_)]") and not re.search(r"\b(return|else|case)$", pre):
                    continue
                rec = self.rec_of_type(m.group(1) + m.group(2), path)
                if not rec:
                    continue
                k = bisect.bisect_right(fstarts, s) - 1
                f = fns[k] if k >= 0 and fns[k]["end"] > s else None
                ctx = dict(path=path, decls=f["decl"] if f else {})
                end = pv.parse_unary(t, m.end())
                operand = t[m.end():end]
                if re.search(r"->|\.", operand):
                    r = self.resolve(operand, ctx)
                    if r and r["member"] and r["member"][0] is not None:
                        owner, mem = r["member"]
                        if m.group(2) == "*" or operand.lstrip().startswith("&"):
                            member_types[(owner.key, mem)][rec.key].append((path, t.count("\n", 0, s) + 1, rec))
                casted.append((path, s, m, rec, operand, f, ctx, end))
        return texts, casted, member_types

    def wanted(self, path, view, f):
        return not self.only or self.only in path or self.only in view.names[0] or bool(f and self.only in f["name"])

    @staticmethod
    def reads_of(body, var, fields):
        names = {f[0] for f in fields}
        got = set()
        for m in re.finditer(r"\b" + re.escape(var) + r"\s*(?:->|\.)\s*([A-Za-z_]\w*)", body):
            if m.group(1) in names:
                got.add(m.group(1))
        return got

    def run(self):
        texts, casted, member_types = self.prepare()
        findings = []
        # 1. casts
        for path, s, m, rec, operand, f, ctx, end in casted:
            if m.group(2) != "*" or rec.key not in self.pviews:
                continue
            if not self.wanted(path, rec, f):
                continue
            t = texts[path]
            line = t.count("\n", 0, s) + 1
            fields = self.pviews[rec.key][1]
            read = set()
            im = re.match(r"\s*\)\s*(?:->|\.)\s*([A-Za-z_]\w*)", t[end:end + 80])
            if im:
                read.add(im.group(1))
            var = re.search(r"([A-Za-z_]\w*)\s*=\s*\(?\s*$", t[max(0, s - 80):s])
            if var and f:
                read |= self.reads_of(t[f["body_start"]:f["end"]], var.group(1), fields)
            if pv.passthrough(t, s, end) and not read:
                continue
            self.file_decls = self.file_decl_table(t, path)
            r = self.resolve(operand, ctx)
            findings += self.judge(path, line, f, rec, "cast", operand, r, read, member_types)
        # 2. locals and parameters declared `View *` that are assigned a resolved expression
        for path, t in texts.items():
            if not path.startswith("src/"):
                continue
            self.file_decls = self.file_decl_table(t, path)
            for f in self.functions(path, t):
                body = t[f["body_start"]:f["end"]]
                for var, ty in f["decl"].items():
                    if not ty.endswith("*") or ty.count("*") != 1:
                        continue
                    view = self.pview_of(ty[:-1], path)
                    if view is None or not self.wanted(path, view, f):
                        continue
                    fields = self.pviews[view.key][1]
                    read = self.reads_of(body, var, fields)
                    ctx = dict(path=path, decls=f["decl"])
                    for am in re.finditer(r"(?<![\w.>])" + re.escape(var) + r"\s*=(?!=)\s*([^;]+);", body):
                        expr = am.group(1)
                        if pv.CAST_RE.match(expr.strip()):
                            continue
                        r = self.resolve(expr, ctx)
                        if not r or (r["rec"] is not None and r["rec"].key == view.key):
                            continue
                        if r["rec"] is None and not r["member"]:
                            continue
                        line = t.count("\n", 0, f["body_start"] + am.start()) + 1
                        findings += self.judge(path, line, f, view, "assigned", expr, r, read, member_types)
        # 3. calls passing a record to a `View *` parameter
        findings += self.param_calls_ptr(texts, member_types)
        return findings

    def param_calls_ptr(self, texts, member_types):
        out = []
        vparams = {}
        for path, t in texts.items():
            if path.startswith("include/"):
                continue
            for f in self.functions(path, t):
                for k, p in enumerate(pv.split_top(f["params"])):
                    pm = re.match(r"\s*(?:const\s+)?((?:struct\s+)?[A-Za-z_]\w*)\s*\*\s*(\w*)\s*$", p)
                    if pm and pm.group(2):
                        v = self.pview_of(pm.group(1), path)
                        if v:
                            body = t[f["body_start"]:f["end"]]
                            read = self.reads_of(body, pm.group(2), self.pviews[v.key][1])
                            vparams.setdefault(f["name"], []).append((k, v, f, read))
        if not vparams:
            return out
        call_re = re.compile(r"\b(" + "|".join(re.escape(n) for n in vparams) + r")\s*\(")
        for path, t in texts.items():
            if not call_re.search(t):
                continue
            self.file_decls = self.file_decl_table(t, path)
            fns = self.functions(path, t)
            fstarts = [f["start"] for f in fns]
            for m in call_re.finditer(t):
                cb = pv.match_close(t, m.end() - 1, "(", ")")
                if cb < 0:
                    continue
                if re.search(r"\b(?:void|u32|s32|int|static|extern|f32)\s+$", t[max(0, m.start() - 10):m.start()]):
                    continue
                args = pv.split_top(t[m.end():cb])
                k = bisect.bisect_right(fstarts, m.start()) - 1
                f = fns[k] if k >= 0 and fns[k]["end"] > m.start() else None
                ctx = dict(path=path, decls=f["decl"] if f else {})
                for idx, view, fdef, read in vparams[m.group(1)]:
                    if idx >= len(args) or not self.wanted(path, view, f or fdef):
                        continue
                    if pv.CAST_RE.match(args[idx].strip()):
                        continue  # the cast is judged as a cast
                    r = self.resolve(args[idx], ctx)
                    if not r or (r["rec"] is not None and r["rec"].key == view.key):
                        continue
                    line = t.count("\n", 0, m.start()) + 1
                    out += self.judge(path, line, f, view, f"argument {idx} of {fdef['name']}", args[idx], r, read,
                                      member_types)
        return out

    def map_pair(self, real, roff):
        try:
            self.retail.layout(self.retail.find(real.key[1], real.key[0]) or real)
            self.host.layout(real)
        except Unknown:
            return None
        return walk(self.retail, self.host, self.retail.find(real.key[1], real.key[0]) or real, real, roff)

    def aliased(self, view, real, path):
        """`typedef A B;` makes the two names one type (the file or a header re-spells a generated name)."""
        for a, b in ((view, real), (real, view)):
            for n in a.names:
                for sc in (path, ""):
                    td = self.host.typedefs.get((sc, n))
                    if td and self.host.norm(td) in b.names:
                        return True
        return False

    def widens_before(self, real, ro, modeled):
        """Does a member of `real` that starts before retail offset `ro` change size on the host while the view
        has no member of its own at that offset (its pad covers it)?"""
        try:
            rl = self.retail.layout(self.retail.find(real.key[1], real.key[0]) or real)[0][2]
            for nm, ty, off in rl:
                if off < ro and off not in modeled and \
                        self.retail.size_align(ty, 0)[0] != self.host.size_align(ty, 1)[0]:
                    return True
        except Unknown:
            return False
        return False

    def judge(self, path, line, f, view, route, operand, r, read, member_types):
        out = []
        fields = self.pviews[view.key][1]
        if r and operand.lstrip().startswith("&") and str(r.get("mtype") or "").rstrip().endswith("*"):
            return out  # the address of a pointer slot (`(View *)&global_pointer`), not of the record it points to
        cands = []
        if r and r["rec"] is not None and r["rec"].key != view.key:
            cands.append((r["rec"], "record" if not r["member"] else "member declared"))
        elif r and r["member"] and r["member"][0] is not None:
            ev = member_types.get((r["member"][0].key, r["member"][1]), {})
            for k, sites in ev.items():
                if k != view.key and k not in self.pviews:
                    cands.append((sites[0][2], f"typed elsewhere ({len(sites)} cast(s), e.g. {sites[0][0]}:{sites[0][1]})"))
        base = dict(file=path, line=line, func=f["name"] if f else None, view=view.names[0], route=route,
                    expr=" ".join(operand.split())[:120])
        resolved = False
        for real, how in cands:
            if self.aliased(view, real, path):
                continue
            try:
                self.retail.layout(self.retail.find(real.key[1], real.key[0]) or real)
                self.host.layout(real)
            except Unknown:
                continue
            for nm, ty, ro, ho, covered in fields:
                mp = self.map_pair(real, ro)
                if mp is None:
                    continue
                resolved = True
                hr, leaf = mp
                mismatch = hr != ho
                hidden = covered and self.widens_before(real, ro, self.pviews[view.key][2])
                if not mismatch and not hidden:
                    continue
                isread = nm in read
                opaque = bool(OPAQUE_LEAF.search(leaf))
                rank = "high" if isread and len(cands) == 1 and not opaque else ("medium" if isread and not opaque else "low")
                if len(cands) > 1 and all(c[1].startswith("typed elsewhere") for c in cands):
                    rank = "low"  # the "real" types are other views of the same object
                note = "view and real host offsets differ" if mismatch else \
                    "pad hides widening member (right only by alignment)"
                if len(cands) > 1:
                    note += f"; ambiguous ({len(cands)} types)"
                if opaque:
                    note += "; real offset lies in an opaque pad (no member to compare)"
                if not isread:
                    note += "; member not read here"
                out.append(dict(base, rank=rank, kind="mismatch" if mismatch else "hidden", real=real.names[0], how=how,
                                field=nm, retail_off=ro, view_host_off=ho, real_host_off=hr, leaf=leaf, note=note))
        if resolved:
            return out
        if r and r["rec"] is not None:
            return out  # the operand is a record already (padview/view_audit domain), nothing mappable
        for nm, ty, ro, ho, covered in fields:
            if not covered:
                continue
            isread = nm in read
            shared = view.key[0] == ""
            adapted = ho - ro != 4  # the view already carries a host-specific offset (not the bare alignment shift)
            rank = "medium" if isread and not shared and not adapted else "low"
            note = "real type not resolved" + ("; shared header view" if shared else "") + \
                   ("; view already host-sized" if adapted else "") + ("" if isread else "; member not read here")
            out.append(dict(base, rank=rank, kind="unresolved", real="?", how="unresolved operand", field=nm,
                            retail_off=ro, view_host_off=ho, real_host_off=None, leaf="", note=note))
        return out


CACHE_DIR = pv.ROOT / ".fzgx/portable/scan_cache"


def analyse(files, only, use_cache):
    """The findings of the whole tree (the scan is not per file). With the cache on, they are kept in
    .fzgx/portable/scan_cache/padptr-<hash>.json, keyed by every src/ and include/ text and this script."""
    cache = None
    if use_cache:
        h = hashlib.sha1(Path(__file__).read_bytes())
        h.update(Path(pv.__file__).read_bytes())
        for path in sorted(files):
            h.update(path.encode() + b"\0" + files[path].encode("utf-8", "replace") + b"\0")
        cache = CACHE_DIR / f"padptr-{h.hexdigest()[:24]}.json"
        if cache.exists():
            return json.loads(cache.read_text())
    findings = PtrPad(files, None if use_cache else only).run()
    seen, uniq = set(), []
    for f in findings:
        k = (f["file"], f["line"], f["view"], f["field"], f.get("real"), f["route"])
        if k not in seen:
            seen.add(k)
            uniq.append(f)
    uniq.sort(key=lambda f: (RANKS.index(f["rank"]), f["kind"] != "mismatch", f["file"], f["line"]))
    if cache is not None:
        CACHE_DIR.mkdir(parents=True, exist_ok=True)
        cache.write_text(json.dumps(uniq))
    return uniq


def main(argv):
    if "-h" in argv or "--help" in argv:
        print(__doc__)
        return 0

    def opt(name):
        return argv[argv.index(name) + 1] if name in argv else None

    rev, only = opt("--rev"), opt("--only")
    use_cache = not (rev or "--no-scan-cache" in argv or os.environ.get("FZGX_SCAN_CACHE") == "0")
    files = pv.read_tree(rev)
    findings = analyse(files, only, use_cache)
    if only:
        findings = [f for f in findings if only in f["file"] or only in f["view"] or only in (f["func"] or "")]
    shown = [f for f in findings if "--all" in argv or f["rank"] != "low"]
    for f in shown:
        print(f"[{f['rank'].upper()}/{f['kind']}] {f['file']}:{f['line']} {f['func']}: view {f['view']} field {f['field']} "
              f"retail 0x{f['retail_off']:X} view-host 0x{f['view_host_off']:X}"
              + (f" real {f['real']} host 0x{f['real_host_off']:X} leaf {f['leaf']} ({f['how']})"
                 if f["real_host_off"] is not None else " (real type unresolved)"))
        print(f"    {f['route']}: {f['expr']}  [{f['note']}]")
    c = defaultdict(int)
    for f in findings:
        c[f["rank"] + "/" + f["kind"]] += 1
    print(f"{len(findings)} finding(s): " + (", ".join(f"{k} {v}" for k, v in sorted(c.items())) or "none"))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(findings, indent=1))
    if opt("--md"):
        md = ["| rank | kind | where | view | field | retail | view host | real | real host | note |",
              "|---|---|---|---|---|---|---|---|---|---|"]
        for f in findings:
            md.append(f"| {f['rank']} | {f['kind']} | {f['file']}:{f['line']} {f['func'] or ''} | `{f['view']}` | "
                      f"{f['field']} | 0x{f['retail_off']:X} | 0x{f['view_host_off']:X} | `{f['real']}` | "
                      f"{'0x%X' % f['real_host_off'] if f['real_host_off'] is not None else ''} | {f['note']} |")
        Path(opt("--md")).write_text("\n".join(md) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
