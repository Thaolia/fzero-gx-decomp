#!/usr/bin/env python3
"""Fixed-size copy audit: a retail-sized copy over a record whose LP64 layout is not the retail one.

Built from the port's M-110 (car.c CarInitEvent -> effect.c fn_1_58E3C: `memcpy(entry, source, 0xe8)`
copied a caller record whose pointer at +0x38 is 8 bytes on LP64, so the 0xe8-byte window cut the
record's tail and the effect record kept only the low half of the pointer), FontDrawPacket 0x58 vs
0x68, M-097 (bump allocator sizes) and the r130 profile/sel record copies. A constant byte count is a
PowerPC count: it names retail members. On the host the same count covers other members as soon as a
pointer (or `long`, `uptr`, `sptr`) widens an earlier field.

Copies examined: memcpy, memmove, __memcpy, fn_80008BA8 (the decomp's 32-byte-aware copy), the DOL
block copies fn_800791E8/fn_800794F0, plus wrappers one level up: when a source/destination or the
size is a parameter of the enclosing function (fn_1_58E3C), the audit reports per call site of that
function, with the caller's argument type. Pointer expressions are followed through casts (the cast
target and the cast operand are both candidates), `&obj.member`, `&p->member`, `&a[i]`, `p + k`
(typed arithmetic scales, byte arithmetic adds the retail constant to the host and retail offsets
alike), local pointers (initialiser and every assignment) and array decay.

For each candidate (record, host offset, retail offset) the record is flattened to leaves with a host
and a PowerPC layout (pointer, `long`, `uptr`/`sptr` = 4 bytes there). The copy covers the retail
window [roff, roff+N) on the console and the host window [hoff, hoff+N) here. Classes:
  C-src       the source's host window covers different leaves than its retail window
  C-dst       the same for the destination
  C-mismatch  source and destination are different records and a pointer-sized leaf of one window has
              no pointer at the same relative position in the other (a pointer copied into data, or
              data into a pointer)
Rank HIGH: a pointer-like leaf is in either window (cut, shifted or mismatched); MED: a named
non-pad member is cut or shifted; LOW (only with --all): only `pad`-named/byte-array leaves differ.
A size written with `sizeof` is host-consistent: only C-mismatch is checked for it.

Validated: on `git show 4f18cdfd~1:src/rel/main_rel/car.c` (with effect.c) it reports CarInitEvent ->
fn_1_58E3C (C-src high, C-mismatch high); on HEAD it does not.

Not covered: struct assignments through casts (`*(T *)a = *(T *)b`: both sides carry one type, so the
copy is host-consistent by construction), copies whose size is not a constant (or a wrapper parameter
that its callers pass as a constant), and a pointer expression that comes from a call result with no
record pointee.

Known false-positive classes: a copy deliberately of a prefix (flags/ids before the first pointer is
not reported; a prefix that stops inside a record whose tail is irrelevant is MED); a destination
that is a raw `u8` buffer for a record the program never reads field-wise (C-mismatch with a byte
array on one side is HIGH only when the record side has a pointer in the window: check that the
buffer is not read back); candidate casts that are not the object's real type (each candidate is
listed, read the site); a pointer-like leaf that really is 32-bit data (an `uptr` holding a console
address: the copy is then right and the retail size is the host size of that member).

Usage (from the repository root):
    python3 tools/portable/copy_audit.py [--only SUBSTR] [--jobs N] [--all] [--json OUT] [--md OUT] [FILE.c ...] [TREE.c=OLDCOPY.c ...]
(TREE.c=OLDCOPY.c scans OLDCOPY.c in place of TREE.c: validation on a pre-fix text; the other files of
the tree are scanned as they are, so a wrapper defined elsewhere (effect.c) is still found). `--only SUBSTR` and the FILE.c arguments narrow the
rows to those files; the scan is the whole tree (r790: a copy is judged against layouts and wrappers of other files).
"""
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import _only  # noqa: E402
from _clang import K, ci, rel, scan, source_files, strip  # noqa: E402
from stack_audit import binop, intval as _lit, unop  # noqa: E402

TK = ci.TypeKind
# name -> (dst, src, size)
COPIERS = {"memcpy": (0, 1, 2), "memmove": (0, 1, 2), "__memcpy": (0, 1, 2), "fn_80008BA8": (0, 1, 2),
           "fn_800791E8": (0, 1, 2), "fn_800794F0": (0, 1, 2)}
PTRLIKE_TYPEDEFS = ("uptr", "sptr", "intptr_t", "uintptr_t", "size_t", "ptrdiff_t")
SUBST = {}
LEAF_LIMIT = 4096
WRAP_NAMES = None   # names of functions whose parameters feed a copy (phase 2)


def lab(name):
    return SUBST.get(name) or rel(name)


def key(d):
    return (d.spelling, d.location.line, d.location.column)


def alignup(v, a):
    return (v + a - 1) // a * a if a > 1 else v


_layouts = {}


def is_ptrlike_type(t):
    s = t.spelling
    c = t.get_canonical()
    if c.kind == TK.POINTER:
        return True
    return any(s == n or s.endswith(" " + n) for n in PTRLIKE_TYPEDEFS) or \
        any(x.spelling in PTRLIKE_TYPEDEFS for x in _typedef_chain(t))


def _typedef_chain(t):
    out = []
    while t.kind == TK.TYPEDEF:
        d = t.get_declaration()
        out.append(d)
        t = d.underlying_typedef_type
    return out


def layout(t):
    """{'hs','rs','ra','leaves':[(name, ho, hsz, ro, rsz, kind)], 'fields':{name:(ho,ro,type)}} for type t.

    kind: 'ptr' (pointer-like), 'data', 'pad' (byte array / pad-named). Retail sizes: pointer, long,
    uptr/sptr = 4; everything else as the host.
    """
    c = t.get_canonical()
    ck = c.spelling + "#" + str(c.get_size())
    if ck in _layouts:
        return _layouts[ck]
    res = {"hs": max(c.get_size(), 0), "rs": max(c.get_size(), 0), "ra": 1, "leaves": [], "fields": {}}
    _layouts[ck] = res  # recursion guard (self-referential structs go through pointers: no recursion)
    k = c.kind
    if k == TK.RECORD:
        decl = c.get_declaration()
        is_union = decl.kind == K.UNION_DECL
        off = 0
        end = 0
        ra = 1
        leaves = []
        seen_units = set()
        for f in c.get_fields():
            ft = f.type
            fc = ft.get_canonical()
            ho = max(c.get_offset(f.spelling), 0) // 8 if f.spelling else 0
            try:
                ho = f.get_field_offsetof() // 8
            except Exception:
                pass
            if f.is_bitfield():
                us = max(fc.get_size(), 1)
                unit = (ho // us)
                if unit in seen_units:
                    continue
                seen_units.add(unit)
                lo = alignup(off, us)
                leaves.append((f.spelling, ho, us, lo, us, "data"))
                res["fields"][f.spelling] = (ho, lo, None)
                off = lo + us
                end = max(end, off)
                ra = max(ra, min(us, 8))
                continue
            sub = layout(ft)
            fa = sub["ra"]
            ro = 0 if is_union else alignup(off, fa)
            for (n, ho2, hsz, ro2, rsz, kind) in sub["leaves"]:
                nn = (f.spelling + ("." + n if n else "")) if f.spelling else n
                leaves.append((nn, ho + ho2, hsz, ro + ro2, rsz, kind))
            if f.spelling:
                res["fields"][f.spelling] = (ho, ro, ft)
            else:   # anonymous member: expose its fields
                for n, (h2, r2, t2) in sub["fields"].items():
                    res["fields"].setdefault(n, (ho + h2, ro + r2, t2))
            off = ro + sub["rs"]
            end = max(end, off)
            ra = max(ra, fa)
        res["rs"] = alignup(end, ra)
        res["ra"] = ra
        res["leaves"] = leaves
    elif k in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY):
        at = t
        while at.kind == TK.TYPEDEF:   # keep the element's own typedef name (uptr)
            at = at.get_declaration().underlying_typedef_type
        et = at.element_type if at.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY) else c.element_type
        sub = layout(et)
        n = max(c.get_array_size(), 0) if k == TK.CONSTANTARRAY else 0
        res["ra"] = sub["ra"]
        res["rs"] = n * sub["rs"]
        eh = sub["hs"]
        simple_bytes = et.get_canonical().kind in (TK.CHAR_S, TK.SCHAR, TK.UCHAR, TK.CHAR_U) or \
            (not sub["leaves"])
        if n and sub["leaves"] and any(l[5] == "ptr" for l in sub["leaves"]) or \
                (n and sub["leaves"] and n * len(sub["leaves"]) <= 64 and not simple_bytes):
            if n * len(sub["leaves"]) <= LEAF_LIMIT:
                for i in range(n):
                    for (nn, ho2, hsz, ro2, rsz, kind) in sub["leaves"]:
                        res["leaves"].append((f"[{i}]" + ("." + nn if nn else ""), i * eh + ho2, hsz,
                                              i * sub["rs"] + ro2, rsz, kind))
            else:
                res["leaves"].append(("[]", 0, n * eh, 0, n * sub["rs"], "ptr"))
        else:
            kind = "pad" if simple_bytes and et.get_canonical().get_size() == 1 else "data"
            if sub["leaves"] and any(l[5] == "ptr" for l in sub["leaves"]):
                kind = "ptr"
            res["leaves"].append(("", 0, n * eh, 0, n * sub["rs"], kind))
    elif k == TK.POINTER or k == TK.FUNCTIONPROTO or k == TK.FUNCTIONNOPROTO:
        res.update(rs=4, ra=4, hs=8 if k == TK.POINTER else res["hs"])
        res["leaves"] = [("", 0, 8, 0, 4, "ptr")]
    else:
        hs = max(c.get_size(), 0)
        ptrl = is_ptrlike_type(t) and hs == 8
        rs = 4 if (ptrl or (k in (TK.LONG, TK.ULONG) and hs == 8)) else hs
        ra = min(rs, 8) if rs else 1
        res.update(rs=rs, ra=ra)
        if hs:
            res["leaves"] = [("", 0, hs, 0, rs, "ptr" if ptrl else "data")]
    return res


def tinfo(t, types):
    """Intern the layout of t in the per-file type table; return its key."""
    l = layout(t)
    c = t.get_canonical()
    nm = c.spelling
    if "(unnamed" in nm or "(anonymous" in nm:
        d = c.get_declaration()
        nm = f"anon@{lab(d.location.file.name) if d.location.file else ''}:{d.location.line}"
    ck = f"{nm}#{l['hs']}/{l['rs']}/{len(l['leaves'])}"
    if ck not in types:
        types[ck] = {"name": c.spelling if "(unnamed" not in c.spelling else nm, "hs": l["hs"], "rs": l["rs"],
                     "leaves": l["leaves"]}
    return ck


# ---------------------------------------------------------------------------------------------------
# expression resolution
# ---------------------------------------------------------------------------------------------------
def ev_size(e):
    """(value, hostsized) of a constant byte count, or (None, False). hostsized: a sizeof is involved."""
    e = strip(e)
    if e is None:
        return None, False
    k = e.kind
    if k == K.INTEGER_LITERAL:
        v = _lit(e)
        return v, False
    if k == K.CXX_UNARY_EXPR:
        kids = list(e.get_children())
        if kids and kids[0].kind == K.TYPE_REF:
            t = kids[0].type
        elif kids:
            t = kids[0].type
        else:
            return None, True
        s = t.get_canonical().get_size()
        return (s if s > 0 else None), True
    if k == K.DECL_REF_EXPR and e.referenced is not None and e.referenced.kind == K.ENUM_CONSTANT_DECL:
        return e.referenced.enum_value, False
    if k == K.CSTYLE_CAST_EXPR:
        kids = list(e.get_children())
        return ev_size(kids[-1]) if kids else (None, False)
    if k == K.BINARY_OPERATOR:
        kids = list(e.get_children())
        if len(kids) == 2:
            a, ha = ev_size(kids[0])
            b, hb = ev_size(kids[1])
            if a is None or b is None:
                return None, ha or hb
            op = binop(e)
            try:
                v = {"+": a + b, "-": a - b, "*": a * b, "<<": a << b, "|": a | b, "/": a // b if b else None}[op]
            except KeyError:
                return None, ha or hb
            return v, ha or hb
    return None, False


class Resolver:
    def __init__(self, fd, types):
        self.fd = fd
        self.types = types
        self.params = {key(p): i for i, p in enumerate(fd.get_arguments())}
        self.assigns = {}   # var key -> [expr cursors]

    def collect(self, c):
        k = c.kind
        kids = list(c.get_children())
        if k == K.VAR_DECL and c.type.get_canonical().kind == TK.POINTER and kids:
            self.assigns.setdefault(key(c), []).append(kids[-1])
        if k == K.BINARY_OPERATOR and binop(c) == "=" and len(kids) == 2:
            l = strip(kids[0])
            if l is not None and l.kind == K.DECL_REF_EXPR and l.referenced is not None and \
                    l.referenced.type.get_canonical().kind == TK.POINTER:
                self.assigns.setdefault(key(l.referenced), []).append(kids[1])
        for x in kids:
            self.collect(x)

    def side_of(self, t, ho=0, ro=0, tile=True):
        c = t.get_canonical()
        if c.kind == TK.VOID or c.get_size() <= 0 and c.kind not in (TK.INCOMPLETEARRAY,):
            return None
        if c.kind == TK.CONSTANTARRAY and tile:
            # array of records decays to its first element: tile the element
            et = c.element_type
            if et.get_canonical().kind == TK.RECORD:
                t = et
        return ("T", tinfo(t, self.types), ho, ro, tile)

    def ptr(self, e, depth=0):
        """Candidate sides for pointer expression e: ('T', tkey, ho, ro, tile) | ('P', i, ho, ro)."""
        e = strip(e)
        out = []
        if e is None or depth > 4:
            return out
        k = e.kind
        if k == K.CSTYLE_CAST_EXPR:
            kids = list(e.get_children())
            tc = e.type.get_canonical()
            if tc.kind == TK.POINTER:
                pe = tc.get_pointee().get_canonical()
                if pe.kind == TK.RECORD:
                    s = self.side_of(pe)
                    if s:
                        out.append(s)
            inner = self.ptr(kids[-1], depth + 1) if kids else []
            return out + [x for x in inner if x not in out]
        if k == K.DECL_REF_EXPR:
            d = e.referenced
            if d is None or d.kind not in (K.PARM_DECL, K.VAR_DECL):
                return out
            t = d.type.get_canonical()
            if t.kind == TK.POINTER:
                pe = t.get_pointee().get_canonical()
                if pe.kind == TK.RECORD:
                    s = self.side_of(pe)
                    if s:
                        out.append(s)
                kk = key(d)
                if d.kind == K.PARM_DECL and kk in self.params:
                    out.append(("P", self.params[kk], 0, 0))
                for a in self.assigns.get(kk, [])[:6]:
                    for x in self.ptr(a, depth + 1):
                        if x not in out:
                            out.append(x)
                return out
            if t.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
                et = t.element_type.get_canonical()
                if et.kind == TK.RECORD:
                    s = self.side_of(et, tile=True)    # the element, tiled over the array
                else:
                    s = self.side_of(d.type, tile=False)
                if s:
                    out.append(s)
            return out
        if k == K.UNARY_OPERATOR and unop(e) == "&":
            kids = list(e.get_children())
            return self.lv(kids[0], depth + 1) if kids else out
        if k in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) and e.type.get_canonical().kind in (
                TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            return self.lv(e, depth + 1)
        if k == K.BINARY_OPERATOR and binop(e) in ("+", "-"):
            op = binop(e)
            kids = list(e.get_children())
            if len(kids) == 2:
                for a, b in ((kids[0], kids[1]), (kids[1], kids[0])):
                    if op == "-" and a is kids[1]:
                        continue
                    ta = strip(a).type.get_canonical()
                    if ta.kind != TK.POINTER and ta.kind not in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
                        continue
                    base = self.ptr(a, depth + 1)
                    v = _lit_expr(b)
                    pe = ta.get_pointee().get_canonical() if ta.kind == TK.POINTER else ta.element_type.get_canonical()
                    if v is None:
                        # index unknown: element-typed bases stay valid modulo the element size
                        if pe.kind == TK.RECORD:
                            return [x for x in base if x[0] == "T" and x[4]]
                        return []
                    if op == "-":
                        v = -v
                    hs = max(pe.get_size(), 1) if pe.kind != TK.VOID else 1
                    rs = max(layout(pe)["rs"], 1) if pe.kind != TK.VOID else 1
                    for x in base:
                        if x[0] == "T":
                            out.append(("T", x[1], x[2] + v * hs, x[3] + v * rs, x[4]))
                        else:
                            out.append(("P", x[1], x[2] + v * hs, x[3] + v * rs))
                    return out
            return out
        if k == K.CONDITIONAL_OPERATOR:
            kids = list(e.get_children())
            for x in kids[1:]:
                for s in self.ptr(x, depth + 1):
                    if s not in out:
                        out.append(s)
            return out
        if k == K.CALL_EXPR:
            t = e.type.get_canonical()
            if t.kind == TK.POINTER and t.get_pointee().get_canonical().kind == TK.RECORD:
                s = self.side_of(t.get_pointee())
                if s:
                    out.append(s)
            return out
        t = e.type.get_canonical()
        if t.kind == TK.POINTER and t.get_pointee().get_canonical().kind == TK.RECORD:
            s = self.side_of(t.get_pointee())
            if s:
                out.append(s)
        return out

    def lv(self, e, depth):
        """Sides for the address of lvalue e."""
        e = strip(e)
        out = []
        if e is None or depth > 6:
            return out
        k = e.kind
        if k == K.DECL_REF_EXPR:
            d = e.referenced
            if d is None or d.kind not in (K.VAR_DECL, K.PARM_DECL):
                return out
            dc = d.type.get_canonical()
            if dc.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY) and dc.element_type.get_canonical().kind == TK.RECORD:
                s = self.side_of(dc.element_type, tile=True)   # `&arr[0]`-like use of an array of records
            else:
                s = self.side_of(d.type, tile=False)
            if s and s[1] in self.types:
                out.append(s)
            return out
        if k == K.MEMBER_REF_EXPR:
            kids = list(e.get_children())
            f = e.referenced
            if not kids or f is None:
                return out
            bt = strip(kids[0]).type.get_canonical()
            if bt.kind == TK.POINTER:
                bases = self.ptr(kids[0], depth + 1)
                rec = bt.get_pointee()
            else:
                bases = self.lv(kids[0], depth + 1)
                rec = strip(kids[0]).type
            fo = layout(rec)["fields"].get(f.spelling)
            if fo is None:
                return out
            for x in bases:
                if x[0] == "T":
                    out.append(("T", x[1], x[2] + fo[0], x[3] + fo[1], x[4]))
                else:
                    out.append(("P", x[1], x[2] + fo[0], x[3] + fo[1]))
            return out
        if k == K.ARRAY_SUBSCRIPT_EXPR:
            kids = list(e.get_children())
            if len(kids) != 2:
                return out
            bt = strip(kids[0]).type.get_canonical()
            et = e.type.get_canonical()
            hs, rs = max(et.get_size(), 1), max(layout(et)["rs"], 1)
            v = _lit_expr(kids[1])
            if bt.kind == TK.POINTER:
                bases = self.ptr(kids[0], depth + 1)
            else:
                bases = self.lv(kids[0], depth + 1)
            for x in bases:
                ho, ro = (v * hs, v * rs) if v is not None else (0, 0)
                if x[0] == "T":
                    out.append(("T", x[1], x[2] + ho, x[3] + ro, x[4] or bt.kind == TK.POINTER))
                else:
                    out.append(("P", x[1], x[2] + ho, x[3] + ro))
            if bt.kind == TK.POINTER and et.kind == TK.RECORD:
                s = self.side_of(et)
                if s and s not in out:
                    out.append(s)
            return out
        if k == K.UNARY_OPERATOR and unop(e) == "*":
            kids = list(e.get_children())
            return self.ptr(kids[0], depth + 1) if kids else out
        return out


def _lit_expr(e):
    v, _ = ev_size(e)
    return v


# ---------------------------------------------------------------------------------------------------
# checks over a side pair
# ---------------------------------------------------------------------------------------------------
def tiles(info, ho, ro, tile, hn, rn, N):
    """Leaves of the object at (ho, ro) tiled over the host window [ho, ho+N) / retail [ro, ro+N)."""
    out = []
    reps = 1
    if tile:
        reps = max(2, N // max(min(info["hs"], info["rs"]) or 1, 1) + 2)
        reps = min(reps, 64)
    for i in range(reps):
        for (nm, lh, hsz, lr, rsz, kind) in info["leaves"]:
            out.append((("" if i == 0 else f"+{i}:") + nm, i * info["hs"] + lh, hsz, i * info["rs"] + lr, rsz, kind))
    return out


def overlap(a0, a1, b0, b1):
    return max(0, min(a1, b1) - max(a0, b0))


def window_diff(info, ho, ro, tile, N):
    """Leaves whose host-window coverage differs from their retail-window coverage."""
    diffs = []
    for (nm, lh, hsz, lr, rsz, kind) in tiles(info, ho, ro, tile, 0, 0, N):
        ch = overlap(lh, lh + hsz, ho, ho + N)
        cr = overlap(lr, lr + rsz, ro, ro + N)
        if (ch == hsz) != (cr == rsz) or (kind != "pad" and (ch != 0) != (cr != 0)) or \
                (kind == "pad" and ch != cr and (ch == 0 or cr == 0)):
            diffs.append((nm, kind, ch, hsz, cr, rsz))
        elif kind == "ptr" and ch not in (0, hsz):
            diffs.append((nm, kind, ch, hsz, cr, rsz))
    return diffs


def ptr_leaves_rel(info, ho, tile, N):
    out = set()
    for (nm, lh, hsz, lr, rsz, kind) in tiles(info, ho, 0, tile, 0, 0, N):
        if kind == "ptr" and lh >= ho and lh + hsz <= ho + N:
            out.add((lh - ho, hsz))
    return out


def severity(diffs):
    if any(d[1] == "ptr" for d in diffs):
        return "high"
    if any(d[1] == "data" for d in diffs):
        return "med"
    return "low"


def check_site(site, types, hostsized):
    """Findings for one copy with resolved sides: list of dicts."""
    N = site["n"]
    out = []
    srcs = [s for s in site["src"] if s[0] == "T"]
    dsts = [s for s in site["dst"] if s[0] == "T"]
    if N is None:
        return out
    if not hostsized:
        for cls, sides in (("C-src", srcs), ("C-dst", dsts)):
            for s in sides:
                info = types[s[1]]
                d = window_diff(info, s[2], s[3], s[4], N)
                if s[2] == 0 and s[3] == 0 and N == info["rs"] < info["hs"]:
                    # a whole-record copy sized by the retail size stops short of the host record's tail
                    tail = [l for l in info["leaves"] if l[1] + l[2] > N and l[5] != "pad"]
                    d.append(("<tail>", "ptr" if any(l[5] == "ptr" for l in tail) else "data" if tail else "pad",
                              N, info["hs"], N, info["rs"]))
                if d:
                    out.append({"cls": cls, "sev": severity(d), "type": info["name"], "off": (s[2], s[3]),
                                "detail": "; ".join(f"{x[0] or '<elt>'}[{x[1]}] host {x[2]}/{x[3]} retail {x[4]}/{x[5]}"
                                                    for x in d[:4])})
    for a in srcs:
        for b in dsts:
            if a[1] == b[1] and a[2] == b[2]:
                continue
            ia, ib = types[a[1]], types[b[1]]
            pa = ptr_leaves_rel(ia, a[2], a[4], N)
            pb = ptr_leaves_rel(ib, b[2], b[4], N)
            if pa != pb:
                miss = sorted(pa ^ pb)[:4]
                # a host-sized copy (sizeof) into/out of a pointer-free record at least as large moves the
                # pointer bytes unchanged: a raw packet/word buffer (Pkt88, ...). Only a field-wise reader of
                # that buffer would see a cut pointer, so rank it low.
                raw = hostsized and ((not pa and ib["hs"] >= N) or (not pb and ia["hs"] >= N))
                out.append({"cls": "C-mismatch", "sev": "low" if raw else "high", "type": f"{ia['name']} -> {ib['name']}",
                            "off": (a[2], b[2]),
                            "detail": f"pointer-like leaves differ at relative +{', +'.join(hex(m[0]) for m in miss)} "
                                      f"(src {sorted(pa)[:3]} dst {sorted(pb)[:3]})"})
    return out


# ---------------------------------------------------------------------------------------------------
# scan
# ---------------------------------------------------------------------------------------------------
def per_file(tu, path):
    types = {}
    sites = []      # copies: {'file','line','fn','helper','n','nh','src','dst','nparam'}
    calls = []      # calls to wrapper functions: {'callee','file','line','fn','args':[sides], 'consts':[...]}
    fnkeys = {}

    def visit(fd):
        body = [x for x in fd.get_children() if x.kind == K.COMPOUND_STMT]
        if not body:
            return
        rs = Resolver(fd, types)
        rs.collect(body[0])
        file = lab(fd.location.file.name)
        static = fd.storage_class == ci.StorageClass.STATIC
        fkey = (file + "::" if static else "") + fd.spelling
        nparams = len(list(fd.get_arguments()))
        pnames = {key(p): i for i, p in enumerate(fd.get_arguments())}

        def walk(c):
            if c.kind == K.CALL_EXPR:
                callee = c.referenced
                name = callee.spelling if callee is not None else ""
                args = list(c.get_arguments())
                if name in COPIERS and len(args) >= 3:
                    di, si, ni = COPIERS[name]
                    n, hosted = ev_size(args[ni])
                    npar = None
                    a = strip(args[ni])
                    if n is None and a is not None and a.kind == K.DECL_REF_EXPR and a.referenced is not None \
                            and key(a.referenced) in pnames:
                        npar = pnames[key(a.referenced)]
                    dst, src = rs.ptr(args[di]), rs.ptr(args[si])
                    if (n is not None or npar is not None) and (dst or src):
                        sites.append({"file": file, "line": c.location.line, "fn": fd.spelling, "fkey": fkey,
                                      "helper": name, "n": n, "hosted": hosted, "nparam": npar,
                                      "src": src, "dst": dst})
                elif WRAP_NAMES and name in WRAP_NAMES:
                    ca = []
                    for a in args:
                        ca.append({"sides": rs.ptr(a) if strip(a).type.get_canonical().kind in (
                            TK.POINTER, TK.CONSTANTARRAY) or strip(a).kind == K.UNARY_OPERATOR else [],
                            "const": ev_size(a)})
                    cstatic = callee is not None and callee.storage_class == ci.StorageClass.STATIC
                    ck = (lab(callee.location.file.name) + "::" if cstatic and callee.location.file else "") + name
                    calls.append({"callee": name, "ckey": ck, "file": file, "line": c.location.line,
                                  "fn": fd.spelling, "args": ca})
            for x in c.get_children():
                walk(x)

        walk(body[0])
        fnkeys[fkey] = nparams

    for x in tu.cursor.get_children():
        if x.location.file is None:
            continue
        if x.kind == K.FUNCTION_DECL and x.is_definition() and lab(x.location.file.name):
            visit(x)
    return {"types": types, "sites": sites, "calls": calls}


def merge_types(results):
    # keys embed layout; same key => same layout
    types = {}
    for r in results:
        types.update(r["types"])
    return types


def shift(side, ho, ro):
    return (side[0], side[1], side[2] + ho, side[3] + ro) + tuple(side[4:])


def report(r1, r2, show_all):
    types = merge_types(r1 + r2)
    out = []
    seen = set()
    wrappers = {}
    for r in r1:
        for s in r["sites"]:
            direct = [x for x in s["src"] + s["dst"] if x[0] == "T"]
            has_p = any(x[0] == "P" for x in s["src"] + s["dst"]) or s["nparam"] is not None
            fs = s
            findings = check_site(dict(s, src=s["src"], dst=s["dst"]), types, s["hosted"]) if s["n"] is not None else []
            for f in findings:
                k = (s["file"], s["line"], f["cls"], f["type"], f["off"])
                if k not in seen:
                    seen.add(k)
                    out.append(dict(f, file=s["file"], line=s["line"], fn=s["fn"], helper=s["helper"], n=s["n"], via=""))
            if has_p:
                wrappers.setdefault(s["fn"], []).append(s)
    for r in r2:
        for c in r["calls"]:
            for s in wrappers.get(c["callee"], []):
                if c["ckey"].count("::") and s["fkey"] != c["ckey"]:
                    continue
                def expand(sides):
                    o = []
                    for x in sides:
                        if x[0] == "T":
                            o.append(x)
                        else:
                            if x[1] < len(c["args"]):
                                for y in c["args"][x[1]]["sides"]:
                                    if y[0] == "T":
                                        o.append(shift(y, x[2], x[3]))
                    return o
                n, hosted = s["n"], s["hosted"]
                if s["nparam"] is not None:
                    if s["nparam"] < len(c["args"]):
                        n, hosted = c["args"][s["nparam"]]["const"]
                if n is None:
                    continue
                src, dst = expand(s["src"]), expand(s["dst"])
                for f in check_site(dict(s, src=src, dst=dst, n=n), types, hosted):
                    k = (c["file"], c["line"], f["cls"], f["type"], f["off"])
                    if k not in seen:
                        seen.add(k)
                        out.append(dict(f, file=c["file"], line=c["line"], fn=c["fn"], helper=c["callee"], n=n,
                                        via=f"{s['file']}:{s['line']} {s['helper']} in {s['fn']}"))
    order = {"high": 0, "med": 1, "low": 2}
    out = [o for o in out if show_all or o["sev"] != "low"]
    out.sort(key=lambda o: (order[o["sev"]], o["cls"], o["file"], o["line"]))
    return out


def main(argv):
    global WRAP_NAMES
    # FILE.c arguments and --only narrow the rows, not the scan: a copy is judged against the layouts and the wrappers of other files (r790)
    explicit, only = _only.positional(argv), _only.value(argv)
    files = _only.with_explicit(source_files(_only.read_all(argv), data=False), explicit)
    for a in argv[1:]:
        if "=" in a and a.split("=")[0].endswith(".c"):
            tree, new = a.split("=", 1)
            new = str(Path(new).resolve())
            SUBST[new] = tree
            files = [f for f in files if f != tree] + [new]
    show_all = "--all" in argv
    r1 = list(scan(files, per_file, label="files (phase 1)", cache=True, salt=(sorted(SUBST.items()), None)))
    names = {s["fn"] for r in r1 for s in r["sites"]
             if any(x[0] == "P" for x in s["src"] + s["dst"]) or s["nparam"] is not None}
    WRAP_NAMES = names
    if names:
        pat = re.compile(r"\b(" + "|".join(re.escape(n) for n in sorted(names)) + r")\s*\(")
        f2 = [f for f in files if pat.search(Path(f).read_text(errors="replace"))]
        r2 = list(scan(f2, per_file, label="files (phase 2)", cache=True, salt=(sorted(SUBST.items()), sorted(names))))
    else:
        r2 = []
    out = report(r1, r2, show_all)
    if explicit:
        want = _only.rels(explicit)
        out = [o for o in out if _only.listed(o["file"], want)]
    out = [o for o in out if _only.keep(only, o["file"])]
    counts = {}
    for o in out:
        counts[(o["cls"], o["sev"])] = counts.get((o["cls"], o["sev"]), 0) + 1
    for o in out:
        print(f"{o['sev'].upper():4} {o['cls']:10} {o['file']}:{o['line']} {o['fn']}: {o['helper']}"
              f"{'(N=' + hex(o['n']) + ')'} {o['type']} @{o['off']} {o['detail']}"
              + (f"  [wrapper {o['via']}]" if o["via"] else ""))
    for cls in ("C-src", "C-dst", "C-mismatch"):
        print(f"{sum(v for (c, s), v in counts.items() if c == cls)} finding(s) {cls} "
              f"(high {counts.get((cls, 'high'), 0)}, med {counts.get((cls, 'med'), 0)}, low {counts.get((cls, 'low'), 0)})")
    if "--json" in argv:
        Path(argv[argv.index("--json") + 1]).write_text(json.dumps(out, indent=1, default=list))
    if "--md" in argv:
        lines = ["# copy_audit", ""]
        for o in out:
            lines.append(f"- `{o['sev']}` `{o['cls']}` {o['file']}:{o['line']} {o['fn']} {o['helper']} N={o['n']:#x} "
                         f"{o['type']} {o['detail']} {o['via']}")
        Path(argv[argv.index("--md") + 1]).write_text("\n".join(lines) + "\n")


if __name__ == "__main__":
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__)
        sys.exit(0)
    main(sys.argv)
