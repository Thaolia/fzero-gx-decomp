#!/usr/bin/env python3
"""Bitfield allocation order: MWCC (PowerPC big-endian) allocates bit-fields from the MSB of the storage unit, GCC and clang
(AArch64 little-endian) from the LSB (the r390 class, found by the pad-map lot).

`struct { u8 pad:6; u8 increase:1; u8 decrease:1; }` laid over a byte another code reads by mask (camera_b.c `ABACByteFlags` over
`lbl_1_bss_CC0[port]`: retail increase = 0x02, decrease = 0x01; the host read 0x40 and 0x80, the boost-Y and side-attack bits) or
filled from a buffer (sound.c `BssA88/BssCC0`: retail b4 = 0x08, host 0x10) reads ANOTHER bit on the host. A bit-field that is only
ever accessed by name on an object nothing serialises is harmless by construction (both sides use the same bits); the defect is
the bit-field that shares its storage with something that is not a bit-field of the same record.

What the audit does (every C unit of GFZE01; `--regional` adds the PAL/JP fragment units):

  1. inventory: every struct/union with a bit-field member (width > 0, unnamed padding fields included) with, per field, the bit
     offset clang allocates (the same number for both targets: it is the allocation order) and the mask of the field in its storage
     unit under MWCC (MSB-first: `unit - offset - width` as the shift) and under AArch64 (LSB-first: `offset` as the shift). The
     powerpc mask is checked against `clang --target=powerpc-none-eabi -fdump-record-layouts` (CGBitFieldInfo.Offset is the LSB
     shift there: ABACByteFlags increase 1 -> 0x02, decrease 0 -> 0x01, BssCC0 b4 3 -> 0x08) and a second parse for powerpc
     compares the offsets and sizes (`--inventory` prints the table and every record whose powerpc layout differs). A field as wide
     as its storage unit has no order; a record whose fields all sit on the same bits (symmetric) is not sensitive.
  2. sharing: for every sensitive record, every place where its storage is reached through another type:
       B-cast    `(BF *)expr`, an implicit pointer conversion to a BF-bearing type (void */u8 */other struct -> BF *), an integer
                 address cast to one (a record is BF-bearing when it holds a bit-field by value, also through members/arrays)
       B-raw     the reverse: `(u8 *)&obj`, `*(u32 *)&obj`, a BF-bearing pointer handed as void */u8 * to a memcpy/read/write/
                 memcard/ARQ/DVD/EXI/OSBlockMove style callee (HIGH), to any other untyped parameter (MED); `memset(&obj, 0|0xFF)`,
                 `memcpy` between two objects of the same type, alloc/free and DC*Range are harmless (LOW)
       B-union   a union member that holds a bit-field record next to an integer/array/struct view of the same bytes (HIGH), or
                 next to a bit-field view with another partition (MED)
       B-sizeof  `sizeof(BF)` as an argument of a copy/read/write callee (MED; any other use LOW)
       B-mask    a file-scope object of BF type that another file declares with another type (HIGH); the other code that reads the
                 global a B-cast lays the record over with `&`/`>>` masks is appended to the B-cast row
  3. ranks: HIGH = proved (B-cast, B-union with a raw view, explicit B-raw, B-raw to a copy/IO callee, B-mask clash), MED = likely
     (B-sizeof of a copy, B-raw to an untyped parameter, a union of two bit-field views), LOW = a record accessed by name only
     (`--all`), coincidence = a record whose fields change nothing (symmetric) or a harmless site, triaged = a HIGH/MED row listed in
     tools/portable/bitfield_triage.json ([{file, rec?, fn? (a name or a list), cls?, expr?, why}], `why` mandatory; `rec` a substring of the record
     name, `expr` of the site text). Rows are keyed `class|file|fn|record` (no line numbers: the sites of a function are one row).

  python3 tools/portable/bitfield_audit.py [FILE.c ...] [--only SUBSTR] [--all] [--inventory] [--regional] [--rev REV]
        [--jobs N] [--json OUT] [--md OUT] [--triage F | --no-triage] [--no-scan-cache]

--rev REV audits the tree of a git revision (`git archive` into a scratch directory, `build/GFZE01/include` linked from the live
tree, a private scan cache): `--rev HEAD --only camera_b.c` reports `ABACByteFlags` before the r390 fix.
Not handled: `--rev` with `--regional` (regunits reads the live fragments), the readers of a raw union view (the B-union row names
the declaration; the `half[0]` read of setvbuf was found by grepping the view), a bit-field read through a pointer whose type was lost on the way (a `void *` field cast elsewhere is a B-cast of that
site, not of its readers), retail asm masks (`andi.`/`extrwi` on the same global are only found as C masks in the tree text),
MWCC's own straddling rule for a field that does not fit the unit (the retail value of a site is the powerpc clang one: confirm it
on the retail bytes before fixing).
"""
import collections
import fnmatch
import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
if __name__ == "__main__" and ("-h" in sys.argv[1:] or "--help" in sys.argv[1:]):
    print(__doc__)
    sys.exit(0)

sys.path.insert(0, str(HERE))


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


def _rev_reexec():
    """--rev REV: extract the revision and run this script again with the copy as the current directory."""
    rev = opt("--rev")
    if not rev or os.environ.get("BITFIELD_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="bitfield_rev_")).resolve()
    subprocess.run("git archive %s include src config | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=live)
    (tmp / "build/GFZE01").mkdir(parents=True)
    (tmp / "build/GFZE01/include").symlink_to(live / "build/GFZE01/include")
    args = []
    for i, a in enumerate(sys.argv[1:], 1):
        if a == "--rev" or sys.argv[i - 1] == "--rev":
            continue
        if sys.argv[i - 1] in ("--json", "--md", "--triage"):
            a = str((live / a).resolve())
        args.append(a)
    env = dict(os.environ, BITFIELD_REV_CHILD="1", FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args:
        args += ["--triage", str(HERE / "bitfield_triage.json")]
    r = subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env)
    sys.exit(r.returncode)


if __name__ == "__main__":
    _rev_reexec()

import _clang as C  # noqa: E402
from _clang import K, ci, scan, source_files, strip  # noqa: E402

TK = ci.TypeKind
ROOT = C.ROOT
RANKS = ("HIGH", "MED", "triaged", "LOW", "coincidence")
RANKORDER = {r: i for i, r in enumerate(RANKS)}
SEV = {"HIGH": "high", "MED": "med", "triaged": "info", "LOW": "low", "coincidence": "low"}
CLASSES = ("B-cast", "B-union", "B-raw", "B-sizeof", "B-mask", "B-name")
sys.setrecursionlimit(20000)

PPC_ARGS = C.ppc_args() + ["-D__MWERKS__", "-ferror-limit=0"]
ARRAYS = {TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY}
RECORDS = {K.STRUCT_DECL, K.UNION_DECL}
INTEGERS = {TK.INT, TK.UINT, TK.LONG, TK.ULONG, TK.LONGLONG, TK.ULONGLONG, TK.SHORT, TK.USHORT}
PASS = {K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR}
KEYWORDS = {"return", "goto", "case", "else", "if", "while", "for", "do", "switch", "sizeof", "default", "break", "continue"}

# callees that copy, serialise or move raw bytes: a bit-field record handed to one of them is shared storage
COPY_IO = re.compile(r"(?i)^(_*memcpy|_*memmove|bcopy|OSBlockMove|OSBlockCopy|__copy_longs\w*|memcmp|fread|fwrite|read|write|"
                     r"CARD\w+|DVD\w*|ARQ\w+|AR[A-Z]\w+|EXI\w+|SI[A-Z]\w+|\w*memcard\w*|\w*_read\w*|\w*_write\w*|\w*load\w*|"
                     r"\w*save\w*|\w*copy\w*|\w*serial\w*|\w*send\w*|\w*recv\w*|\w*blit\w*)$")
COPY_SAME = re.compile(r"^(_*memcpy|_*memmove|bcopy|OSBlockMove|OSBlockCopy|memcmp)$")
ZERO_FILL = re.compile(r"^(_*memset|bzero|memclr|OSBlockSet|__fill_mem)$")
HARMLESS = re.compile(r"(?i)alloc|free|^DC(Store|Flush|Invalidate|Zero)Range|^IC\w*Range|^(sizeof|OSReport|printf)$")
FILL_TOKENS = ([["0"], ["0x00"], ["0x0"], ["0xFF"], ["0xff"], ["-", "1"], ["(", "0", ")"]])


def lib_text(c, limit=100):
    s = re.sub(r"\s+", " ", " ".join(t.spelling for t in c.get_tokens()))
    s = s.split(" # ")[0]
    return s if len(s) <= limit else s[:limit - 3] + "..."


def tkey(t):
    s = t.get_canonical().spelling
    return re.sub(r"\b(const|volatile)\b\s*", "", s).strip()


def pointee(t):
    """the object type a pointer or array type designates (arrays of arrays stripped), else None"""
    t = t.get_canonical()
    if t.kind == TK.POINTER:
        return t.get_pointee().get_canonical()
    if t.kind in ARRAYS:
        while t.kind in ARRAYS:
            t = t.element_type.get_canonical()
        return t
    return None


def rec_key(decl):
    """file:line:col of a record's definition; a PAL/JP fragment unit keeps its own path (the lines are the unit's)"""
    d = decl.get_definition() or decl
    loc = d.location
    if not loc.file:
        return "?"
    raw = loc.file.name
    f = raw if "/regfrag/" in raw else (C.rel(raw) or raw)
    return "%s:%d:%d" % (f, loc.line, loc.column)


_bf = {}


def has_bitfield(decl):
    return any(f.is_bitfield() and f.get_bitfield_width() > 0 for f in decl.type.get_fields())


def bf_in(t):
    """frozenset of the keys of the bit-field records a type holds by value (the record itself, members, array elements)"""
    t = t.get_canonical()
    while t.kind in ARRAYS:
        t = t.element_type.get_canonical()
    if t.kind != TK.RECORD:
        return frozenset()
    decl = t.get_declaration()
    if decl is None or decl.kind not in RECORDS:
        return frozenset()
    key = rec_key(decl)
    if key in _bf:
        return _bf[key]
    _bf[key] = frozenset()           # a record cannot hold itself by value
    s = set()
    if has_bitfield(decl):
        s.add(key)
    for f in t.get_fields():
        s |= bf_in(f.type)
    _bf[key] = frozenset(s)
    return _bf[key]


def is_null(e):
    e = strip(e)
    if e is None:
        return False
    if e.kind == K.INTEGER_LITERAL:
        return all(t.spelling in ("0", "0x0", "0L", "0U") for t in e.get_tokens())
    if e.kind == K.CSTYLE_CAST_EXPR:
        ks = [k for k in e.get_children() if k.kind != K.TYPE_REF]
        return bool(ks) and is_null(ks[-1])
    return False


def root_global(e):
    """the file-scope variable an address/element/member expression starts from, else ''"""
    e = strip(e)
    for _ in range(40):
        if e is None:
            return ""
        k = e.kind
        if k == K.DECL_REF_EXPR:
            d = e.referenced
            if d is not None and d.kind == K.VAR_DECL and d.semantic_parent is not None \
                    and d.semantic_parent.kind == K.TRANSLATION_UNIT:
                return d.spelling
            return ""
        ks = [x for x in e.get_children() if x.kind != K.TYPE_REF]
        if not ks:
            return ""
        if k in (K.ARRAY_SUBSCRIPT_EXPR, K.MEMBER_REF_EXPR, K.BINARY_OPERATOR):
            e = strip(ks[0])
        elif k in (K.UNARY_OPERATOR, K.CSTYLE_CAST_EXPR, K.PAREN_EXPR, K.UNEXPOSED_EXPR):
            e = strip(ks[-1])
        else:
            return ""
    return ""


def fields_of(decl):
    """[(name, width, bit offset, storage bits)] of the direct bit-fields of a record"""
    out = []
    for f in decl.type.get_fields():
        if f.is_bitfield() and f.get_bitfield_width() > 0:
            out.append((f.spelling, f.get_bitfield_width(), f.get_field_offsetof(), f.type.get_canonical().get_size() * 8))
    return out


def masks(w, off, csz):
    """(MWCC value mask, AArch64 value mask) of a field inside its storage unit"""
    o = off % csz if csz else off
    return ((1 << w) - 1) << (csz - o - w), ((1 << w) - 1) << o


def callee_name(n):
    if n.spelling:
        return n.spelling
    r = n.referenced
    return r.spelling if r is not None else ""


class Walker:
    def __init__(self, tu):
        self.tu = tu
        self.sites, self.unions, self.globals = [], [], []
        self.fn = "<file scope>"
        self.typedefs, self.records = {}, {}

    def where(self, n):
        loc = n.location
        f = C.rel(loc.file.name) if loc.file else None
        if f is None or not (f.startswith("src/") or f.startswith("include/")):
            return None
        return f, loc.line

    def add(self, n, cls, recs, how, **kw):
        w = self.where(n)
        if w is None or not recs:
            return
        self.sites.append(dict(cls=cls, file=w[0], line=w[1], fn=self.fn, recs=sorted(recs), how=how, expr=lib_text(n), **kw))

    def benign(self, ctx):
        """why a pointer handed to the callee of `ctx` is harmless, or None"""
        if ctx is None:
            return None
        name, args, i = ctx
        if HARMLESS.search(name):
            return "allocation / free / cache call `%s`" % name
        if ZERO_FILL.match(name) and i == 0 and len(args) >= 2 and [t.spelling for t in args[1].get_tokens()] in FILL_TOKENS:
            return "`%s` with a constant 0/-1 fill is bit-symmetric" % name
        if COPY_SAME.match(name) and i in (0, 1) and len(args) >= 2:
            ts = []
            for a in args[:2]:
                p = pointee(strip(a).type)
                ts.append(tkey(p) if p is not None else None)
            if ts[0] is not None and ts[0] == ts[1]:
                return "`%s` between two objects of the same type" % name
        return None

    def cast(self, n, ctx, explicit):
        ks = [k for k in n.get_children() if k.kind != K.TYPE_REF]
        if not ks:
            return
        src_e = ks[-1]
        pd, ps = pointee(n.type), pointee(src_e.type)
        if pd is None:
            return
        dset = bf_in(pd)
        if ps is None:                       # an integer address becoming a pointer to a bit-field record
            if dset and explicit and not is_null(src_e) and src_e.type.get_canonical().kind in INTEGERS:
                self.add(n, "B-cast", dset, "integer address cast to `%s *`" % tkey(pd), src="", implicit=False)
            return
        if tkey(pd) == tkey(ps) or is_null(src_e):
            return
        se = strip(src_e)
        if se is not None and se.kind == K.CALL_EXPR and HARMLESS.search(callee_name(se)):
            return
        sset = bf_in(ps)
        verb = "cast" if explicit else "implicit conversion"
        new, lost = dset - sset, sset - dset      # what the other side already holds by value is not a reinterpretation
        if new:
            self.add(n, "B-cast", new, "%s `%s *` -> `%s *`" % (verb, tkey(ps), tkey(pd)), src=root_global(src_e), implicit=not explicit)
        if lost:
            self.add(n, "B-raw", lost, "%s `%s *` -> `%s *`%s" % (verb, tkey(ps), tkey(pd), " (argument of `%s`)" % ctx[0] if ctx else ""),
                     callee=ctx[0] if ctx else "", implicit=not explicit, benign=self.benign(ctx), src="")

    def walk(self, n, ctx=None):
        k = n.kind
        if k == K.CALL_EXPR:
            ks = list(n.get_children())
            name = callee_name(n)
            args = [a for a in ks[1:] if a.kind != K.TYPE_REF]
            if ks:
                self.walk(ks[0])
            for i, a in enumerate(args):
                self.walk(a, (name, args, i))
            return
        if k == K.CSTYLE_CAST_EXPR:
            self.cast(n, ctx, True)
        elif k == K.UNEXPOSED_EXPR:
            ks = list(n.get_children())
            if len(ks) == 1 and n.type.get_canonical().kind == TK.POINTER and ks[0].type.kind != TK.INVALID:
                self.cast(n, ctx, False)
        elif k == K.CXX_UNARY_EXPR:
            toks = [t.spelling for t in n.get_tokens()]
            ks = list(n.get_children())
            if toks and toks[0] == "sizeof" and ks:
                s = bf_in(ks[0].type)
                if s:
                    self.add(n, "B-sizeof", s, "sizeof(%s)" % tkey(ks[0].type), callee=ctx[0] if ctx else "")
        pass_ctx = k in PASS or (k == K.UNARY_OPERATOR and next((t.spelling for t in n.get_tokens()), "") == "&")
        for c in n.get_children():
            self.walk(c, ctx if pass_ctx else None)

    def top(self):
        for top in self.tu.cursor.get_children():
            loc = top.location
            f = C.rel(loc.file.name) if loc.file else None
            if f is None or not (f.startswith("src/") or f.startswith("include/")):
                continue
            gen = f.startswith("include/") and C.generated_header(f)
            self.fn = "<file scope>"
            if top.kind == K.FUNCTION_DECL and top.is_definition():
                self.fn = top.spelling
                if not gen:
                    self.walk(top)
            elif top.kind == K.VAR_DECL:
                s = bf_in(top.type)
                if s:
                    self.globals.append(dict(name=top.spelling, file=f, line=loc.line, recs=sorted(s), type=top.type.spelling))
                if not gen:
                    self.walk(top)
        self.fn = "<file scope>"
        for n in self.tu.cursor.walk_preorder():
            loc = n.location
            f = C.rel(loc.file.name) if loc.file else None
            if f is None or not (f.startswith("src/") or f.startswith("include/")):
                continue
            if n.kind == K.TYPEDEF_DECL:
                d = n.underlying_typedef_type.get_canonical().get_declaration()
                if d is not None and d.kind in RECORDS:
                    self.typedefs.setdefault(rec_key(d), n.spelling)
            elif n.kind in RECORDS and n.is_definition():
                key = rec_key(n)
                if key not in self.records:
                    self.records[key] = n
                if n.kind == K.UNION_DECL:
                    self.union(n, f)
        return self

    def union(self, n, f):
        members = [(fd.spelling, fd.type.spelling, bf_in(fd.type)) for fd in n.type.get_fields()]
        for name, ts, s in members:
            if not s:
                continue
            others = [m for m in members if (m[0], m[1]) != (name, ts)]
            raw = [m[0] + ":" + m[1] for m in others if not m[2]]
            views = [m[0] or "<anon>" for m in others if m[2] and m[2] != s]
            if raw or views:
                self.unions.append(dict(file=f, line=n.location.line, union=rec_key(n), recs=sorted(s), member=name or "<anon>",
                                        raw=raw, views=views, fn="<declaration>"))


def describe(records, typedefs):
    """{key: info} of the bit-field records of one parse: name (tag, typedef or the field that holds an anonymous one), layout"""
    out = {}
    for key, n in records.items():
        if not has_bitfield(n):
            continue
        loc = n.location
        name = n.spelling if n.spelling and not n.spelling.startswith("(") and " " not in n.spelling else ""
        out[key] = dict(key=key, name=name, typedef=typedefs.get(key, ""), kind="union" if n.kind == K.UNION_DECL else "struct",
                        file=C.rel(loc.file.name), line=loc.line, size=n.type.get_size(), fields=fields_of(n))
    for key, n in records.items():      # a record without a name takes the name of the field that holds it
        for fd in n.type.get_fields():
            d = fd.type.get_canonical().get_declaration()
            if d is not None and d.kind in RECORDS:
                r = out.get(rec_key(d))
                if r is not None and not r["name"] and not r["typedef"] and fd.spelling:
                    pn = typedefs.get(key) or (n.spelling if n.spelling and not n.spelling.startswith("(") else "")
                    r["anon_of"] = (pn + "." if pn else "") + fd.spelling
    return out


def retail_infos(path):
    """the bit-field records as MWCC sees the file: powerpc, big-endian, `__MWERKS__` defined (a host-only reordering under
    `#else` is not part of it). {(file, name): [info by line]}"""
    tu = ci.Index.create().parse(path, args=PPC_ARGS, options=0)
    records, typedefs = {}, {}
    for n in tu.cursor.walk_preorder():
        loc = n.location
        f = C.rel(loc.file.name) if loc.file else None
        if f is None or not (f.startswith("src/") or f.startswith("include/")):
            continue
        if n.kind == K.TYPEDEF_DECL:
            d = n.underlying_typedef_type.get_canonical().get_declaration()
            if d is not None and d.kind in RECORDS:
                typedefs.setdefault(rec_key(d), n.spelling)
        elif n.kind in RECORDS and n.is_definition():
            records.setdefault(rec_key(n), n)
    out = collections.defaultdict(list)
    for r in describe(records, typedefs).values():
        out[(r["file"], rec_name(r))].append(r)
    for v in out.values():
        v.sort(key=lambda r: r["line"])
    return out


def per_file(tu, path):
    _bf.clear()
    res = dict(errors=sum(1 for d in tu.diagnostics if d.severity >= ci.Diagnostic.Error), recs={}, sites=[], unions=[], globals=[])
    w = Walker(tu).top()
    res["sites"], res["unions"], res["globals"] = w.sites, w.unions, w.globals
    host = describe(w.records, w.typedefs)
    if not host:
        return res
    try:
        retail = retail_infos(path)
    except Exception:   # noqa: BLE001 - without the MWCC view every record is read as declared (MSB-first)
        retail = {}
    seen = collections.Counter()
    for key, r in sorted(host.items(), key=lambda x: x[1]["line"]):
        ident = (r["file"], rec_name(r))
        cand = retail.get(ident, [])
        rr = cand[seen[ident]] if seen[ident] < len(cand) else None
        seen[ident] += 1
        rf = {f[0]: f for f in rr["fields"] if f[0]} if rr else {}
        fields = []
        for name, wd, off, csz in r["fields"]:
            if name in rf and rf[name][3]:
                _, wr, orr, cr = rf[name]
                retail_mask = ((1 << wr) - 1) << (cr - orr % cr - wr)
            else:
                retail_mask = ((1 << wd) - 1) << (csz - off % csz - wd) if csz else 0
            host_mask = ((1 << wd) - 1) << (off % csz) if csz else 0
            fields.append((name, wd, off, csz, retail_mask, host_mask))
        res["recs"][key] = dict(r, fields=fields, size_ppc=rr["size"] if rr else None, retail=bool(rr),
                                same_layout=rr is None or rr["size"] == r["size"])
    return res


def rec_name(r):
    return r["name"] or r["typedef"] or r.get("anon_of") or "<anon@%s>" % r["key"]


def sensitive(r):
    """the named fields (narrower than their storage unit) that MWCC and the host put on different bits"""
    return [(name, w, off, csz, pm, am) for name, w, off, csz, pm, am in r["fields"]
            if name and csz and w < csz and off >= 0 and pm != am]


def fmt_field(f):
    name, w, off, csz, pm, am = f
    return "%s:%d retail 0x%0*X host 0x%0*X" % (name, w, csz // 4, pm, csz // 4, am)


_tree = []


def tree():
    """[(relative path, lines)] of every C/H file under src and include, read once"""
    if not _tree:
        for base in ("src", "include"):
            for p in sorted((ROOT / base).rglob("*.[ch]")):
                try:
                    _tree.append((str(p.relative_to(ROOT)), p.read_text(errors="replace").splitlines()))
                except OSError:
                    pass
    return _tree


MASKRX = re.compile(r"[&|]\s*(?:0x[0-9a-fA-F]+|\d+)\b|>>\s*\d|<<\s*\d")


def mask_uses(name, skip):
    """lines of the tree that name the global and mask/shift it (the readers of the shared bits)"""
    rx = re.compile(r"\b%s\b" % re.escape(name))
    return ["%s:%d" % (rel, i) for rel, lines in tree() for i, ln in enumerate(lines, 1)
            if rx.search(ln) and MASKRX.search(ln) and not ln.lstrip().startswith(("extern", "//", "/*")) and (rel, i) not in skip]


ALIAS = re.compile(r"^\s*typedef\s+(?:struct\s+|union\s+)?(\w+)\s+(\w+)\s*;")
QUALIFIER = re.compile(r"\b(?:extern|static|const|volatile|struct|union)\b")


def spelled(type_text, lines):
    """the type name of a declaration without qualifiers and array bounds, a `typedef A B;` of the declaring file followed to A"""
    t = " ".join(QUALIFIER.sub(" ", type_text.split("[")[0]).split())
    aliases = {m.group(2): m.group(1) for m in map(ALIAS.match, lines) if m}
    seen = set()
    while t in aliases and t not in seen:
        seen.add(t)
        t = aliases[t]
    return t


def defines(lines, name):
    """does the file define the type `name` itself (`} name;` of a typedef, `struct name {`)? Two files may then mean two layouts."""
    rx = re.compile(r"\}\s*%s\s*;|\b(?:struct|union)\s+%s\s*(?:\{|$)" % (re.escape(name), re.escape(name)))
    return any(map(rx.search, lines))


def decl_clashes(g, names):
    """declarations of a BF-typed global in other files whose type does not mention the record. A declaration of the same type
    of a shared header (`FILE __files[4]`, or `AnsiFile __files[4]` with `typedef FILE AnsiFile;`: the record is a member of FILE, the
    type name does not mention it) is not one (r910: every file that declared __files raised a HIGH row against every other); a
    type name that one of the two files defines for itself stays a clash."""
    rx = re.compile(r"^\s*(?:extern\s+)?([A-Za-z_][\w \t\*]*?)\s*\b%s\b\s*(?:\[[^\]]*\])*\s*(?:;|=)" % re.escape(g["name"]))
    out = []
    mine = next((lines for rel, lines in tree() if rel == g["file"]), [])
    own = spelled(g["type"], mine)
    private = defines(mine, own)
    for rel, lines in tree():
        if rel == g["file"]:
            continue
        for i, ln in enumerate(lines, 1):
            m = rx.match(ln)
            if m and m.group(1).split()[0] not in KEYWORDS and not any(nm and nm in m.group(1) for nm in names) \
                    and (private or spelled(m.group(1), lines) != own or defines(lines, own)):
                out.append("%s:%d `%s`" % (rel, i, ln.strip()[:70]))
    return out


def load_triage(path):
    p = Path(path)
    if not p.exists():
        return []
    out = json.loads(p.read_text())
    for r in out:
        if not r.get("why"):
            raise SystemExit("bitfield_triage: every entry needs a `why`: %r" % (r,))
    return out


def main():
    valued = {"--only", "--jobs", "--json", "--md", "--rev", "--triage"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    files = explicit if explicit else source_files(sys.argv, data=True)
    results = list(scan(files, per_file, label="files", cache=True))
    errors = sum(r["errors"] for r in results)
    recs, sites, unions, gl = {}, [], {}, {}
    for res in results:
        for k, r in res["recs"].items():
            recs.setdefault(k, r)
        sites += res["sites"]
        for u in res["unions"]:
            unions[(u["union"], u["member"])] = u
        for g in res["globals"]:
            gl[(g["name"], g["file"], g["line"])] = g
    sens = {k: sensitive(r) for k, r in recs.items()}
    name = {k: rec_name(r) for k, r in recs.items()}
    rows = {}

    def row(cls, rank, file, line, fn, ks, msg, expr=""):
        ks = [k for k in ks if k in recs]
        if not ks:
            return
        if not any(sens[k] for k in ks) and rank != "LOW":
            rank = "coincidence"
        rn = "+".join(sorted(name[k] for k in ks))
        key = "%s|%s|%s|%s" % (cls, file, fn, rn)
        r = rows.get(key)
        if r is None:
            rows[key] = dict(cls=cls, rank=rank, file=file, line=line, fn=fn, rec=rn, recs=ks, expr=expr, msg=msg, key=key, count=1,
                             fields=[fmt_field(f) for k in ks for f in sens[k][:6]])
        else:
            r["count"] += 1
            if RANKORDER[rank] < RANKORDER[r["rank"]]:
                r.update(rank=rank, msg=msg, expr=expr, line=line)

    for s in sites:
        ks = [k for k in s["recs"] if k in recs]
        if not ks:
            continue
        cls, how, nm = s["cls"], s["how"], name[ks[0]]
        if cls == "B-cast":
            row(cls, "HIGH", s["file"], s["line"], s["fn"], ks, "%s: the bytes are reinterpreted as `%s` (MWCC fills bit-fields from "
                "the MSB, the host from the LSB)" % (how, nm), s["expr"])
        elif cls == "B-raw":
            if s.get("benign"):
                row(cls, "coincidence", s["file"], s["line"], s["fn"], ks, "%s: harmless, %s" % (how, s["benign"]), s["expr"])
            elif not s["implicit"] or (s["callee"] and COPY_IO.match(s["callee"])):
                row(cls, "HIGH", s["file"], s["line"], s["fn"], ks, "%s: the bytes of `%s` are read/written raw (copy, I/O or an "
                    "integer view): the bit positions differ" % (how, nm), s["expr"])
            else:
                row(cls, "MED", s["file"], s["line"], s["fn"], ks, "%s: handed to an untyped parameter, serialised there?" % how, s["expr"])
        elif cls == "B-sizeof":
            if s["callee"] and COPY_IO.match(s["callee"]):
                row(cls, "MED", s["file"], s["line"], s["fn"], ks, "%s sizes a copy (`%s`)" % (how, s["callee"]), s["expr"])
            else:
                row(cls, "coincidence", s["file"], s["line"], s["fn"], ks, "%s outside a copy" % how, s["expr"])
    for u in unions.values():
        ks = [k for k in u["recs"] if k in recs]
        if u["raw"]:
            row("B-union", "HIGH", u["file"], u["line"], u["fn"], ks, "union member `%s` holds the bit-field record next to the raw view(s) "
                "%s of the same bytes" % (u["member"], ", ".join(u["raw"])), "union@%s" % u["union"])
        else:
            row("B-union", "MED", u["file"], u["line"], u["fn"], ks, "union member `%s` is one of %d bit-field views of the same bytes "
                "(other partitions: %s)" % (u["member"], len(u["views"]) + 1, ", ".join(u["views"])), "union@%s" % u["union"])
    for g in gl.values():
        ks = [k for k in g["recs"] if k in recs and sens[k]]
        clash = decl_clashes(g, [name[k] for k in ks] + [recs[k]["typedef"] for k in ks]) if ks else []
        if clash:
            row("B-mask", "HIGH", g["file"], g["line"], g["name"], ks, "`%s` (%s) is declared with another type elsewhere: %s"
                % (g["name"], g["type"], "; ".join(clash[:3])), g["name"])
    seen = set()
    for r in list(rows.values()):          # the masks that read the bytes a B-cast lays a record over
        if r["cls"] != "B-cast":
            continue
        for s in sites:
            if s["cls"] == "B-cast" and s.get("src") and s["file"] == r["file"] and s["fn"] == r["fn"] and (s["src"], r["key"]) not in seen \
                    and set(s["recs"]) & set(r["recs"]):
                seen.add((s["src"], r["key"]))
                mu = mask_uses(s["src"], {(s["file"], s["line"])})
                if mu:
                    r["msg"] += " | `%s` is also masked at %s%s" % (s["src"], ", ".join(mu[:4]), " (+%d)" % (len(mu) - 4) if len(mu) > 4 else "")
    hit = {k for r in rows.values() for k in r["recs"]}
    for k, r in recs.items():
        if k not in hit:
            if sens[k]:
                row("B-name", "LOW", r["file"], r["line"], rec_name(r), [k], "accessed by name only: no cast, union view, raw copy or "
                    "declaration clash reaches its storage")
            else:
                row("B-name", "coincidence", r["file"], r["line"], rec_name(r), [k], "no field changes position (symmetric / full-width)")
    rows = list(rows.values())
    only = opt("--only")
    if only and not explicit:
        rows = [r for r in rows if only in r["file"] or only in r["fn"] or only in r["rec"]]
    triage = [] if "--no-triage" in sys.argv else load_triage(opt("--triage", HERE / "bitfield_triage.json"))
    for r in rows:
        r["msg"] = re.sub(r"\((?:unnamed|anonymous) [a-z]+ at [^)]*\)", "(anonymous)", r["msg"])
        for t in triage:
            if r["rank"] in ("HIGH", "MED") and fnmatch.fnmatch(r["file"], t["file"]) and r["fn"] in (lambda f: f if isinstance(f, list) else [f])(t.get("fn", r["fn"])) \
                    and t.get("cls", r["cls"]) == r["cls"] and (not t.get("rec") or t["rec"] in r["rec"]) \
                    and (not t.get("expr") or t["expr"] in r["expr"]):
                r["rank"] = "triaged"
                r["msg"] += " | triaged: " + t["why"]
                break
        r["sev"] = SEV[r["rank"]]
    rows.sort(key=lambda r: (RANKORDER[r["rank"]], r["cls"], r["file"], r["line"]))
    counts = collections.Counter(r["rank"] for r in rows)
    shown = RANKS if "--all" in sys.argv else ("HIGH", "MED")
    for r in rows:
        if r["rank"] in shown:
            print("%-11s %-8s %s:%d %s [%s]: %s%s" % (r["rank"], r["cls"], r["file"], r["line"], r["fn"], r["rec"], r["msg"],
                                                     " (x%d)" % r["count"] if r["count"] > 1 else ""))
    print(", ".join("%s %d" % (k, counts.get(k, 0)) for k in RANKS))
    bycls = collections.Counter((r["cls"], r["rank"]) for r in rows)
    print("; ".join("%s: %s" % (c, " ".join("%s %d" % (k, bycls.get((c, k), 0)) for k in RANKS)) for c in CLASSES))
    print("files %d, libclang error diagnostics %d, bit-field records %d (%d with a field that changes position), sites %d"
          % (len(files), errors, len(recs), sum(1 for k in recs if sens[k]), len(sites)))
    if "--inventory" in sys.argv:
        print("\nbit-field records (retail = MWCC MSB-first mask in the storage unit, host = LSB-first mask):")
        for k, r in sorted(recs.items(), key=lambda x: (x[1]["file"], x[1]["line"])):
            if only and only not in r["file"] and only not in name[k]:
                continue
            print("  %s:%d %s %s size %s%s%s" % (r["file"], r["line"], r["kind"], name[k], r["size"],
                                                  "" if r["same_layout"] else " (RETAIL SIZE %s)" % r["size_ppc"],
                                                  "" if sens[k] else " [no field changes position]"))
            for f in r["fields"]:
                print("      %-14s :%-2d bit %-3d unit %-2d retail 0x%0*X host 0x%0*X%s" % (
                    f[0] or "<pad>", f[1], f[2], f[3], f[3] // 4, f[4], f[3] // 4, f[5], " (same)" if f[4] == f[5] else ""))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps({"counts": dict(counts), "errors": errors, "findings": rows,
                                                   "records": {k: dict(v, name=name[k]) for k, v in recs.items()}},
                                                  indent=1, default=list) + "\n")
    if opt("--md"):
        md = ["# bitfield_audit (tools/portable/bitfield_audit.py)", ""]
        md += ["- %s: %d" % (k, counts.get(k, 0)) for k in RANKS]
        for rk in ("HIGH", "MED", "triaged"):
            md += ["", "## " + rk, "", "| file:line | function | class | record | what |", "|---|---|---|---|---|"]
            md += ["| %s:%d | %s | %s | %s | %s |" % (r["file"], r["line"], r["fn"], r["cls"], r["rec"], r["msg"].replace("|", "\\|"))
                   for r in rows if r["rank"] == rk]
        Path(opt("--md")).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    main()
