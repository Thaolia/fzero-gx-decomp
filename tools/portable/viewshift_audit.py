#!/usr/bin/env python3
"""A view laid over a record that a pointer widens on the host (the M-138 class, r360).

M-138 (95b107f4): `ranking_c.c RankingModel { u32 flags; u8 pad_4[8]; RankingVector position; s16 angle_x ... }` was a view of a
course placement `ColiSub54` (`u32 flags, unk_4; ColiModelEntry *unk_8; Vec3 pos; s16 rx, ry, rz; ...`). Retail: the pointer is 4
bytes at 0x8 and `pos` starts at 0xC. Host: the pointer is 8 bytes at 0x8..0xF and `pos` starts at 0x10, so the view's
`position.x` (at 0xC) wrote over the high half of the pointer and the next reader of the placement followed a garbage pointer.
sel_static_disp_c.c `DispObject` (pads `u8 pad0[12]`, `u8 pad1[32]`) and bg_cas.c `DrawRecord` (`u32 unk8` for the pointer) had the
same shape; bg_cas_c.c `FD844_Slot` (M-135: a layout-dependent pad kept `unk_4104` where `Texture::unk_40E4` is not) and
rep_memcard.c (`*((u8 *)state + 0x34 + i)` against a host `unk_34` at 0x40) were the same family. rawoff, namedoff, padview,
rawgaps and ptrwalk each see something else: none compares the layout of a view with the layout of the record it is laid over,
and the link between the two is rarely a cast (the placement arrives as a `void *`, a `u32 *` parameter, a field another module fills).

Every file is parsed twice with libclang (aarch64-none-elf = host, powerpc-none-eabi = retail's layout; the port's flags, so
`#if FZGX_RETAIL_LAYOUT` follows pointer width) and the parses are paired by position. Both layouts of every record a file declares or
names are flattened to leaves `(path, retail offset/size, host offset/size, kind)`: nested records and the elements of arrays of
records/pointers (up to 64) are expanded, a union and a nested array are one leaf, a scalar array is one leaf (a pad when it is
bytes). The check runs over the whole tree at once (a view and its record are usually in different files).

  Evidence (which record T a view V is laid over):
    flow    `(V *)e` or an implicit conversion to `V *` where `e` is, or points into, a record T: a `T *`, `&t->m` / an array
            member (`&slot->pad_0[0x20]`: the view starts at K inside T), `(u8 *)t + K`; an incomplete `struct V` in the casting file
            is joined to the definition by its tag. The same object is also seen the other way round (T's members against V).
    named   no cast, but the retail layouts agree (every typed member of V from T's first widened member on sits on a leaf of T of
            the same size and kind, at least two, weight 4.5: f32/pointer 1.5, s16 1, u32 .5; no more than 3 distinct records fit)
            and T's name appears in V's file (`sizeof(ColiSub54)`, a `LAYOUT_OFFSETOF(ColiSub54, ..)` of a sibling view, a comment): the
            author knew the record. This is how the link is found when another module hands the pointer over (DrawRecord pre-fix:
            `sizeof(ColiSub54)`; RankingModel pre-fix: a sibling view of the same file); without the name the same shape is a
            coincidence, so a view of an unnamed record that arrives through `void *` is not found (limit of the tool);
    slot    a view P whose pads name a record Q (`__builtin_offsetof(CarBody, unk_49C)`, the member named) holds a `V *` at the
            retail offset where Q declares a `T *` (top-level members): the pointer P reads is the one Q holds, so V is laid over
            T. This finds a view of a record that no cast and no name connects (get_line.c `LineEntry` over `CarProgress`);
    struct  the same match without T's name: coincidence, and only listed when it is rich (weight 6, two kinds of member; `--weak`
            lists the rest): font packets, matrices and particle records share shapes. The match must also agree on the members
            before T's first widened one (no member of V sits on a leaf of another shape), must not be homogeneous (all members of
            one kind and size: vectors, tables of words), only the best-fitting records of a view count (the one the file names
            first) and at most 3 distinct records may fit it.
    A record that no pointer, parameter, variable or cast ever points to (nor one that embeds it) is storage, not a view, and is
    left out.
  R-shift  the byte a member of V holds at retail offset `base + o` is, on the host, where T keeps that retail byte
           (`map_T(base + o)`), but the view reaches another one (`position.x` on the high half of `unk_8`). Only a member that the
           view keeps at its retail address (or a lone pointer that its own alignment moved by 4) is wrong; a view that moved it by
           its own widening is the host-true type, and T, a retail-literal copy, is checked the other way round. A member that
           widens itself over a non-pointer of T and a pad that nothing reads are not reported. Views whose pads come from
           LAYOUT_OFFSETOF/offsetof(T, m) land right by construction, so the fixed M-138 views drop out by computation, not by a
           token test: a protected view that still mismatches is a regression and is listed.
  R-pad    a literal `u8 pad[K]` of V holds, on retail, a whole widened member of T whose host extent leaves the pad's host extent
           (the pad hides a pointer and the next member overlaps it). Only listed when a member of the pair is shifted, likely only when
           that member is used.
  R-raw    `*((u8 *)t + K)` (a byte pointer to a record T, a constant K, dereferenced): the host adds K where T keeps the retail
           byte at another offset (rep_memcard.c `unk_34`/`unk_35` pre-fix).

Severity from the access of the shifted member: HIGH written (assignment, `++`, compound), MED read, LOW only its address is taken
(`&v->m`, an array member decaying to a pointer: the callee may write, a person looks) or no access in the tree. Rank from the
evidence: proved (flow, slot, or R-raw on a member start), likely (named struct, R-pad of a used pair), coincidence (`--all`).
`triaged` = a row of any rank in tools/portable/viewshift_triage.json ([{file, view, member?, record?, rank, why}]; `view`, `member`
and `record` may be lists; `view` is the function for R-raw and `member` its `+0xK`; `why` and the severity `rank` (HIGH/MED/LOW) it was written for are mandatory: a row that
comes back at a higher severity stays visible). Keys are stable (`R-shift|file|view|member`, `R-pad|file|view|pad`,
`R-raw|file|fn|record|0xK`; no line numbers), the row's record is the best-evidenced one (`also` lists its copies).

  python3 tools/portable/viewshift_audit.py [FILE.c ...] [--only SUBSTR] [--scope SUBSTR] [--all] [--list-views] [--rev REV]
        [--jobs N] [--json OUT] [--md OUT] [--triage F | --no-triage] [--no-scan-cache] [--regional] [--weak]
        [--raw OUT.pkl | --from-raw IN.pkl]

--only SUBSTR   report rows whose file, view or record contains SUBSTR (the whole tree is still scanned: a view and its record are in
                different files; the per-file results are cached in .fzgx/portable/scan_cache like the other audits')
--scope SUBSTR  scan only the sources whose path contains SUBSTR; records that no scanned file names are unknown to the scan, so a
                view of a record from elsewhere is not seen (FILE.c arguments since r790 narrow the rows to those files, the scan is the whole tree)
--rev REV       audit a git revision (`git archive` into a scratch copy, a private scan cache; the whole tree is scanned cold, about 6
                minutes): `--rev 95b107f4~1 --only ranking_c` reports RankingModel (HIGH, named struct), `--only sel_static_disp_c`
                DispObject.value HIGH / .children MED (flow from AurObj), `--only bg_cas.c` DrawRecord (MED, named struct);
                `--rev af37513e~1 --scope sel_static_disp_c` Display151054.unk_10 HIGH / .unk_34 MED before the r361 fix;
                `--rev ccc9f1f2 --only get_line` LineEntry.unk_100 / .rel_xpos MED, proved (slot) before the get_line.c fix;
                `--rev 5aa8e4b5~1 --scope bg_cas_c` FD844_Slot.unk_4104 HIGH / Texture.unk_40E4/40E8 MED (flow);
                `--rev 910cb4e8~1 --scope rep_memcard` R-raw unk_34/unk_35 (HIGH)
--all           also print triaged and coincidence rows (and the sites of every row); --list-views prints every (view, record) pair
Not seen: a view whose record shares no leaf shape with it and has no cast (rawoff_audit/rawgaps_audit's raw offsets), a pointer
handed over through `void *`/`uptr` to a record that the view's file does not name (struct evidence without the name is
coincidence), accesses through a union or an anonymous record, a view reached only by memcpy/struct copy, a constant offset that
is not a byte-pointer sum (`*(u32 *)((uptr)t + K)`: R-raw reads `(u8 *)` pointers only), members named in a macro the parse expands
to a call. Known false-positive shape: a cast whose source expression is declared `T *` but points at another object (a table
of untyped pointers; alloc_b.c `p_lbl_1_bss_F68[2]`) or that only runs on one branch (mix.c `fn_80026EAC`): triage them.
Exit status 0 (rows are a report).
"""
import bisect
import collections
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
    if not rev or os.environ.get("VIEWSHIFT_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="viewshift_rev_")).resolve()
    subprocess.run("git archive %s include src config | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=live)
    (tmp / "build/GFZE01").mkdir(parents=True)
    (tmp / "build/GFZE01/include").symlink_to(live / "build/GFZE01/include")
    args = []
    for i, a in enumerate(sys.argv[1:], 1):
        if a == "--rev" or sys.argv[i - 1] == "--rev":
            continue
        if sys.argv[i - 1] in ("--json", "--md", "--triage", "--port", "--raw", "--from-raw"):
            a = str((live / a).resolve())
        args.append(a)
    env = dict(os.environ, VIEWSHIFT_REV_CHILD="1", FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args:
        args += ["--triage", str(HERE / "viewshift_triage.json")]
    if "--port" not in args:
        args += ["--port", str(Path(os.environ.get("FZGX_PORT") or live / ".fzgx/portable/port").resolve())]
    r = subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env)
    sys.exit(r.returncode)


if __name__ == "__main__":
    _rev_reexec()

import ctypes  # noqa: E402
import fnmatch  # noqa: E402
import multiprocessing  # noqa: E402

import _clang as C  # noqa: E402
import _only  # noqa: E402
import portflags  # noqa: E402
from _clang import K, ci  # noqa: E402

TK = ci.TypeKind
ROOT = C.ROOT
sys.setrecursionlimit(20000)

lib = ci.conf.lib
lib.clang_Cursor_Evaluate.argtypes = [ci.Cursor]
lib.clang_Cursor_Evaluate.restype = ctypes.c_void_p
lib.clang_EvalResult_getKind.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsLongLong.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsLongLong.restype = ctypes.c_longlong
lib.clang_EvalResult_dispose.argtypes = [ctypes.c_void_p]
lib.clang_getCursorUnaryOperatorKind.argtypes = [ci.Cursor]
UO_POSTINC, UO_POSTDEC, UO_PREINC, UO_PREDEC, UO_ADDR, UO_DEREF = 1, 2, 3, 4, 5, 6

LIBDIRS = ("include/dolphin/", "include/dolphin.h", "include/sofdec/", "include/adx/", "include/msl/", "include/runtime/",
           "include/sasnd/", "include/platform/")
INTS = {TK.CHAR_U, TK.UCHAR, TK.CHAR_S, TK.SCHAR, TK.USHORT, TK.SHORT, TK.UINT, TK.INT, TK.ULONG, TK.LONG, TK.ULONGLONG,
        TK.LONGLONG, TK.BOOL, TK.ENUM, TK.WCHAR}
BYTES = {TK.CHAR_U, TK.UCHAR, TK.CHAR_S, TK.SCHAR}
MAXEXPAND = 64


def is_lib(path):
    return bool(path) and path.startswith(LIBDIRS)


def kids(c):
    return [k for k in c.get_children() if k.kind not in (K.TYPE_REF, K.UNEXPOSED_ATTR)]


def const_of(c):
    try:
        r = lib.clang_Cursor_Evaluate(c)
    except Exception:   # noqa: BLE001
        return None
    if not r:
        return None
    try:
        if lib.clang_EvalResult_getKind(r) == 1:
            return int(lib.clang_EvalResult_getAsLongLong(r))
    finally:
        lib.clang_EvalResult_dispose(r)
    return None


def op_of(c):
    try:
        return c.binary_operator.name
    except Exception:   # noqa: BLE001
        return None


def unop(c):
    return lib.clang_getCursorUnaryOperatorKind(c) if c.kind == K.UNARY_OPERATOR else 0


def rel_of(f):
    return C.rel(f) if f else None


def rec_decl(t):
    """The definition of the struct a type names (None when it is not one)."""
    t = t.get_canonical()
    if t.kind != TK.RECORD:
        return None
    d = t.get_declaration()
    if d is None or d.kind != K.STRUCT_DECL:
        return None
    return d.get_definition() or d


def rid_of(d):
    """Stable id of a record across the two ABIs: file + typedef name (or the struct tag, or its position)."""
    f = rel_of(d.location.file.name) if d.location.file else None
    sp = d.type.spelling or d.spelling
    name = re.sub(r"^(struct|union) ", "", sp)
    if not name or "(" in name or "unnamed" in name or "anonymous" in name:
        name = "anon@%d:%d" % (d.location.line, d.location.column)
    return "%s:%s" % (f, name)


def kind_of(t):
    k = t.get_canonical().kind
    if k == TK.POINTER:
        return "p"
    if k in (TK.FLOAT, TK.DOUBLE, TK.LONGDOUBLE):
        return "f"
    if k in INTS:
        return "i"
    return "?"


def leaves(t, out, base=0, path="", depth=0, meta=None):
    """Fill out {path: (offset, size, kind)} with the leaves of a record type of this parse; `meta` collects the records the
    pointer leaves point to (meta["ptrs"][path] = record id) and the records embedded by value (meta["emb"])."""
    if depth > 6:
        return
    for f in t.get_fields():
        if f.is_bitfield():
            continue
        ft = f.type.get_canonical()
        off = base + f.get_field_offsetof() // 8
        name = f.spelling or "<anon@%d>" % off
        add_type(ft, off, (path + "." + name) if path else name, out, depth, meta)


def add_type(ft, off, name, out, depth, meta=None):
    k = ft.kind
    sz = ft.get_size()
    if sz <= 0:
        return
    if k == TK.RECORD:
        d = ft.get_declaration()
        if d.kind == K.UNION_DECL:
            out[name] = (off, sz, "u")
        else:
            if meta is not None:
                meta["emb"].add(rid_of(d.get_definition() or d))
            leaves(ft, out, off, name, depth + 1, meta)
    elif k == TK.CONSTANTARRAY:
        et = ft.element_type.get_canonical()
        n = ft.element_count
        esz = et.get_size()
        if et.kind in (TK.RECORD, TK.POINTER, TK.LONG, TK.ULONG) and 0 < n <= MAXEXPAND:
            for i in range(n):
                add_type(et, off + i * esz, "%s[%d]" % (name, i), out, depth + 1, meta)
        elif et.kind == TK.CONSTANTARRAY:
            out[name] = (off, sz, "x")
        else:
            if meta is not None and et.kind == TK.RECORD:
                d = et.get_declaration()
                meta["emb"].add(rid_of(d.get_definition() or d))
            out[name] = (off, sz, "b" if et.kind in BYTES else "a" + kind_of(et))
    elif k == TK.POINTER:
        out[name] = (off, sz, "p")
        if meta is not None:
            d = rec_decl(ft.get_pointee())
            if d is not None:
                meta["ptrs"][name] = rid_of(d)
    else:
        kd = kind_of(ft)
        if kd != "?":
            out[name] = (off, sz, kd)


class Extractor:
    def __init__(self, tu, main):
        self.tu, self.main = tu, main
        self.recs = {}      # rid -> (name, file, line, size, {path: (off, size, kind)})
        self.want = {}      # rid -> record decl whose layout is emitted
        self.flows = {}     # (file, line, col, vrid, trid) -> dict(base, fn, how)
        self.acc = {}       # (rid, member, mode, file, fn) -> line
        self.raws = {}      # (file, line, col, trid) -> dict(c, base, fn, mode)
        self.ptrt = set()   # ids and names of the records some pointer, parameter, variable or cast points to
        self.fn = ""

    def note(self, d):
        rid = rid_of(d)
        self.want.setdefault(rid, d)
        return rid

    def layout(self, d):
        t = d.type
        lv = {}
        meta = dict(ptrs={}, emb=set())
        leaves(t.get_canonical(), lv, meta=meta)
        f = rel_of(d.location.file.name) if d.location.file else None
        return (re.sub(r"^(struct|union) ", "", d.type.spelling or d.spelling), f, d.location.line, t.get_size(), lv,
                meta["ptrs"], sorted(meta["emb"]))

    def target(self, t, depth=0):
        """note the record a pointer type (or an array of them) points to"""
        t = t.get_canonical()
        while t.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY) and depth < 4:
            t, depth = t.element_type.get_canonical(), depth + 1
        if t.kind == TK.POINTER:
            d = rec_decl(t.get_pointee())
            if d is not None:
                self.ptrt.add(rid_of(d))
                self.ptrt.add(re.sub(r"^(struct|union) ", "", d.type.spelling or d.spelling))

    def top_records(self):
        """records declared in the main file (view candidates and local sources)"""
        for c in self.tu.cursor.get_children():
            f = c.location.file
            if f is None or f.name != self.main:
                continue
            d = None
            if c.kind == K.STRUCT_DECL and c.is_definition():
                d = c
            elif c.kind == K.TYPEDEF_DECL:
                d = rec_decl(c.underlying_typedef_type)
            if d is not None and d.get_definition() is not None and d.type.get_size() > 0:
                self.note(d)

    def run(self):
        self.top_records()
        for c in self.tu.cursor.get_children():
            if c.kind == K.VAR_DECL:
                self.target(c.type)
            elif c.kind == K.FUNCTION_DECL:
                for a in c.get_arguments():
                    self.target(a.type)
                self.target(c.result_type)
            if c.kind == K.FUNCTION_DECL and c.is_definition():
                f = c.location.file
                if f is None or rel_of(f.name) is None:
                    continue
                self.fn = c.spelling
                self.walk(c, "r")
        for rid, d in list(self.want.items()):
            try:
                if d.type.get_size() > 0:
                    self.recs[rid] = self.layout(d)
            except Exception:   # noqa: BLE001
                pass

    def access(self, n, mode):
        fld = n.referenced
        if fld is None or fld.kind != K.FIELD_DECL:
            return
        if mode.startswith("D"):
            mode = "r"          # the member is a pointer that is read; what it points to is written
        p = fld.semantic_parent
        if p is None or p.kind != K.STRUCT_DECL or not p.location.file:
            return
        pf = rel_of(p.location.file.name)
        if is_lib(pf):
            return
        d = p.get_definition() or p
        rid = self.note(d)
        loc = n.location
        key = (rid, fld.spelling, mode, rel_of(loc.file.name) if loc.file else "", self.fn)
        if key not in self.acc:
            self.acc[key] = loc.line

    def walk(self, n, mode):
        k = n.kind
        if k in (K.VAR_DECL, K.PARM_DECL):
            self.target(n.type)
        if k == K.MEMBER_REF_EXPR:
            self.access(n, mode)
            ks = kids(n)
            if ks:
                bt = ks[0]
                arrow = bt.type.get_canonical().kind == TK.POINTER
                self.walk(bt, "r" if arrow else mode)
            return
        if k == K.ARRAY_SUBSCRIPT_EXPR:
            ks = kids(n)
            if len(ks) == 2:
                core = ks[0]
                while core.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR) and len(kids(core)) == 1:
                    core = kids(core)[0]
                self.walk(core, mode if core.type.get_canonical().kind == TK.CONSTANTARRAY else "D" + ("w" if mode == "w" else "r"))
                self.walk(ks[1], "r")
                return
        if k in (K.PAREN_EXPR, K.CSTYLE_CAST_EXPR):
            if k == K.CSTYLE_CAST_EXPR:
                self.flow(n)
            for c in kids(n):
                self.walk(c, mode)
            return
        if k == K.UNEXPOSED_EXPR:
            self.flow(n)
            cs = kids(n)
            m = mode
            if len(cs) == 1 and n.type.get_canonical().kind == TK.POINTER \
                    and cs[0].type.get_canonical().kind == TK.CONSTANTARRAY:
                m = "a"
            for c in cs:
                self.walk(c, m)
            return
        if k == K.UNARY_OPERATOR:
            u = unop(n)
            m = {UO_ADDR: "a", UO_POSTINC: "w", UO_POSTDEC: "w", UO_PREINC: "w", UO_PREDEC: "w"}.get(u, "r")
            if u == UO_DEREF:
                m = "D" + ("w" if mode == "w" else "r")
            for c in kids(n):
                self.walk(c, m)
            return
        if k in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR) and (k == K.COMPOUND_ASSIGNMENT_OPERATOR
                                                                         or op_of(n) == "Assign"):
            ks = kids(n)
            if len(ks) == 2:
                self.walk(ks[0], "w")
                self.walk(ks[1], "r")
                return
        if k == K.BINARY_OPERATOR and op_of(n) in ("Add", "Sub") and mode.startswith("D") \
                and n.type.get_canonical().kind == TK.POINTER:
            self.raw(n, mode[1])
            for c in kids(n):
                self.walk(c, mode if c.type.get_canonical().kind == TK.POINTER else "r")
            return
        for c in n.get_children():
            self.walk(c, "r")

    def raw(self, n, mode):
        """`*((u8 *)t + K)`: a constant byte offset K into a record T that a dereference reaches"""
        cs = kids(n)
        if len(cs) != 2 or op_of(n) != "Add":
            return
        a, b = cs
        c = const_of(b)
        if c is None or c == 0 or a.type.get_canonical().kind != TK.POINTER:
            return
        src = self.origin(a, 0)
        if src is None or src[0].get_definition() is None:
            return
        pt = a.type.get_canonical().get_pointee().get_canonical()
        if rec_decl(pt) is not None or pt.get_size() != 1:
            return      # a typed record pointer: C scales K, the access is by member; only byte pointers are raw
        loc = n.location
        key = (rel_of(loc.file.name) if loc.file else "", loc.line, loc.column, self.note(src[0]))
        self.raws[key] = dict(c=c, base=src[1], fn=self.fn, mode=mode)

    def flow(self, n):
        t = n.type.get_canonical()
        if t.kind != TK.POINTER:
            return
        v = rec_decl(t.get_pointee())
        if v is None:
            return
        self.ptrt.add(rid_of(v))
        self.ptrt.add(re.sub(r"^(struct|union) ", "", v.type.spelling or v.spelling))
        cs = kids(n)
        if not cs:
            return
        src = self.origin(cs[-1], 0)
        if src is None:
            return
        td, base = src
        if td.get_definition() is None or rid_of(td) == rid_of(v):
            return
        vrid, trid = self.note(v), self.note(td)
        loc = n.location
        key = (rel_of(loc.file.name) if loc.file else "", loc.line, loc.column, vrid, trid)
        self.flows[key] = dict(base=base, fn=self.fn, how="cast" if n.kind == K.CSTYLE_CAST_EXPR else "implicit")

    def origin(self, e, depth):
        """(record decl, byte offset) of the object a pointer-valued expression points into, or None."""
        if e is None or depth > 12:
            return None
        k = e.kind
        t = e.type.get_canonical()
        if k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
            cs = kids(e)
            if not cs:
                return None
            inner = cs[-1]
            if t.kind == TK.POINTER and inner.type.get_canonical().kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
                return self.lvalue(inner, 0)
            return self.origin(inner, depth + 1)
        if k == K.UNARY_OPERATOR and unop(e) == UO_ADDR:
            cs = kids(e)
            return self.lvalue(cs[0], 0) if cs else None
        if k == K.BINARY_OPERATOR and op_of(e) in ("Add", "Sub"):
            cs = kids(e)
            if len(cs) == 2:
                a, b = cs
                if a.type.get_canonical().kind not in (TK.POINTER, TK.CONSTANTARRAY) \
                        and b.type.get_canonical().kind in (TK.POINTER, TK.CONSTANTARRAY):
                    a, b = b, a
                c = const_of(b)
                if c is None or a.type.get_canonical().kind not in (TK.POINTER, TK.CONSTANTARRAY):
                    return None
                at = a.type.get_canonical()
                pt = at.get_pointee() if at.kind == TK.POINTER else at.element_type
                stride = max(pt.get_size(), 1) if pt.kind != TK.VOID else 1
                sub = self.origin(a, depth + 1)
                if sub is None:
                    return None
                return sub[0], sub[1] + (c if op_of(e) == "Add" else -c) * stride
            return None
        if k in (K.MEMBER_REF_EXPR, K.DECL_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
            if t.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
                return self.lvalue(e, 0)
            if t.kind == TK.POINTER:
                d = rec_decl(t.get_pointee())
                if d is not None:
                    return d, 0
            return None
        if t.kind == TK.POINTER:
            d = rec_decl(t.get_pointee())
            if d is not None:
                return d, 0
        return None

    def lvalue(self, e, depth):
        """(record decl, byte offset inside it) of an lvalue that is, or is a member of, an object of a record type."""
        while e is not None and e.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR) and len(kids(e)) == 1:
            e = kids(e)[0]
        if e is None or depth > 8:
            return None
        k = e.kind
        if k == K.MEMBER_REF_EXPR:
            fld = e.referenced
            cs = kids(e)
            if fld is None or fld.kind != K.FIELD_DECL or not cs or fld.semantic_parent.kind != K.STRUCT_DECL:
                return None
            off = fld.get_field_offsetof() // 8
            bt = cs[0].type.get_canonical()
            if bt.kind == TK.POINTER:
                d = rec_decl(bt.get_pointee())
                return (d, off) if d is not None else None
            sub = self.lvalue(cs[0], depth + 1)
            if sub is None:
                d = rec_decl(bt)
                return (d, off) if d is not None else None
            return sub[0], sub[1] + off
        if k == K.DECL_REF_EXPR:
            d = rec_decl(e.type)
            return (d, 0) if d is not None else None
        if k == K.ARRAY_SUBSCRIPT_EXPR:
            cs = kids(e)
            idx = const_of(cs[1]) if len(cs) == 2 else None
            if idx is None:
                return None
            sub = self.lvalue(cs[0], depth + 1)
            return (sub[0], sub[1] + idx * max(e.type.get_canonical().get_size(), 1)) if sub is not None else None
        if k == K.UNARY_OPERATOR and unop(e) == UO_DEREF:
            cs = kids(e)
            if cs and cs[0].type.get_canonical().kind == TK.POINTER:
                d = rec_decl(cs[0].type.get_canonical().get_pointee())
                return (d, 0) if d is not None else None
        return None


def pair(name, h, r, hrecs=None, rrecs=None):
    """The per-file result of viewshift from the host (`h`) and retail (`r`) extractors of one file. `hrecs`/`rrecs`: the layouts
    of the records the walk itself noted, when the extractor is cbview_audit's (it notes more, for its own passes)."""
    hrecs = h.recs if hrecs is None else hrecs
    rrecs = r.recs if rrecs is None else rrecs
    out = dict(path=name, recs={}, flows={}, acc=[], raws={}, ptrt=[])
    for rid, hv in hrecs.items():
        rv = rrecs.get(rid)
        if rv is None:
            continue
        paths = list(dict.fromkeys(list(rv[4]) + list(hv[4])))
        lv = tuple((p, rv[4].get(p), hv[4].get(p)) for p in paths)
        out["recs"][rid] = (hv[0], hv[1], hv[2], rv[3], hv[3], lv, hv[5], hv[6])
    for key, fv in h.flows.items():
        rv = r.flows.get(key)
        if rv is not None:
            out["flows"][key] = (rv["base"], fv["base"], fv["fn"], fv["how"])
    out["acc"] = [k + (v,) for k, v in h.acc.items()]
    out["ptrt"] = sorted(h.ptrt)
    out["raws"] = {k: (rv["c"], rv["base"], h.raws[k]["c"], h.raws[k]["base"], h.raws[k]["fn"], h.raws[k]["mode"])
                   for k, rv in r.raws.items() if k in h.raws}
    return out


def per_file(job):
    """Read from the one pass cbview_audit.per_file makes of the file for the three audits that parse it for both layouts
    (cbview, cbsize, viewshift: one cache entry, `job_cached(shared=True)`); its walk is this module's Extractor."""
    import cbview_audit     # lazy: it imports this module
    res = cbview_audit.per_file(job)
    return {"path": res["path"], "error": res["error"]} if res.get("error") else res["vs"]


PAD = re.compile(r"^(pad|_pad|unused|fill|gap|reserved|dummy|_)", re.I)
TYPED = ("f", "p", "i")
RANKORDER = {"proved": 0, "likely": 1, "triaged": 2, "coincidence": 3}
SEVORDER = {"HIGH": 0, "MED": 1, "LOW": 2}
MODESEV = {"w": "HIGH", "r": "MED", "a": "LOW"}
SEVLOW = {"HIGH": "high", "MED": "med", "LOW": "low"}
WEAK = 6.0              # an unnamed record must fit V with this weight and two kinds of member to be listed at all
MAXCLASSES = 3          # a view that fits more distinct records than this is a generic shape (a position and three angles)


def top(path):
    return re.split(r"[.\[]", path, maxsplit=1)[0]


class Rec:
    def __init__(self, rid, v):
        self.rid = rid
        self.name, self.file, self.line, self.rsize, self.hsize, self.leaves, self.ptrs, self.emb = v
        self.rl = sorted((r[0], r[1], r[2], p, h) for p, r, h in self.leaves if r)
        self.rk = [x[0] for x in self.rl]
        self.hl = sorted((h[0], h[1], h[2], p) for p, r, h in self.leaves if h)
        self.hk = [x[0] for x in self.hl]
        shifted = [r[0] for _, r, h in self.leaves if r and h and r[0] != h[0]]
        self.z = min(shifted) if shifted else None      # retail offset of the first member that moves on the host
        self.widens = self.rsize != self.hsize or any(r and h and (r[0] != h[0] or r[1] != h[1]) for _, r, h in self.leaves)
        self.cls = hash(tuple((o, s, k) for o, s, k, _, _ in self.rl))

    def rleaf(self, ro):
        """retail leaf covering byte `ro`: (off, size, kind, path, host triple) or None"""
        i = bisect.bisect_right(self.rk, ro) - 1
        if i >= 0:
            x = self.rl[i]
            if x[0] <= ro < x[0] + x[1]:
                return x
        return None

    def hleaf(self, ho):
        i = bisect.bisect_right(self.hk, ho) - 1
        if i >= 0:
            x = self.hl[i]
            if x[0] <= ho < x[0] + x[1]:
                return x
        return None

    def to_host(self, ro):
        """host offset of the byte that retail keeps at `ro` (None: padding, or retail-only)"""
        x = self.rleaf(ro)
        if x is None or x[4] is None:
            return None
        if x[1] != x[4][1] and x[2] != "p":     # a union or an array that was not expanded: its bytes do not map one to one
            return None
        return x[4][0] + (ro - x[0])


def compat(a, b, size):
    return a == b or (size == 4 and {a, b} == {"p", "i"})


def load(results):
    recs, flows, acc = {}, collections.defaultdict(list), collections.defaultdict(list)
    raws, ptrt = [], set()
    for r in results:
        ptrt.update(r.get("ptrt", ()))
        for (f, line, col, trid), (cr, br, ch, bh, fn, md) in r.get("raws", {}).items():
            raws.append((f, line, col, trid, cr, br, ch, bh, fn, md))
        for rid, v in r["recs"].items():
            if rid not in recs:
                recs[rid] = Rec(rid, v)
        for (f, line, col, vrid, trid), (br, bh, fn, how) in r["flows"].items():
            flows[(vrid, trid)].append((br, bh, f, line, fn, how))
        for (rid, member, mode, f, fn, line) in r["acc"]:
            acc[(rid, member)].append((mode, f, fn, line))
    return recs, flows, acc, raws, ptrt


_TEXT = {}


def file_text(f):
    if f not in _TEXT:
        try:
            _TEXT[f] = (ROOT / f).read_text("utf-8", "replace")
        except OSError:
            _TEXT[f] = ""
    return _TEXT[f]


def typed_leaves(v):
    return [(p, r, h) for p, r, h in v.leaves if r and r[2] in TYPED and not PAD.match(top(p))]


WEIGHT = {"f": 1.5, "p": 1.5}


def prefix_fits(v, t, tl):
    """the typed members of V before T's first widened member sit on leaves of T of the same shape too (retail layouts agree
    on the whole view, not only on the part that moves)"""
    for p, r, h in tl:
        if r[0] >= t.z:
            break
        x = t.rleaf(r[0])
        if x is None or x[0] != r[0] or x[1] != r[1] or not compat(x[2], r[2], r[1]):
            return False
    return True


def structural(recs):
    """{V rid: [(score, matched, T rid)]}: records whose retail layout carries V's members on leaves of the same shape, from T's
    first widened member on. Every typed member of V in that zone must sit on a leaf of T of its size and kind (a 4-byte integer
    for a pointer counts half), at least two, with a total weight of 3 (f32 and pointer 1.5, s16 1, u32 .5, byte .25)."""
    sig = collections.defaultdict(list)
    for t in recs.values():
        if t.z is not None and not is_lib(t.file) and t.rsize > 8:
            for off, size, kind, path, h in t.rl:
                if kind in TYPED and off >= t.z:
                    sig[(off, size)].append((t.rid, kind))
    out = {}
    for v in recs.values():
        if is_lib(v.file):
            continue
        tl = typed_leaves(v)
        if len(tl) < 2:
            continue
        if len({(r[2], r[1]) for _, r, _ in tl}) <= 1:
            continue        # a homogeneous view (vectors, matrices, tables of words) fits anything
        offs = sorted(r[0] for _, r, _ in tl)
        score = collections.defaultdict(float)
        cnt = collections.Counter()
        kinds = collections.defaultdict(set)
        for p, r, h in tl:
            for trid, tk in sig.get((r[0], r[1]), ()):
                if trid == v.rid:
                    continue
                if tk == r[2]:
                    w = WEIGHT.get(tk, 1.0 if r[1] == 2 else 0.5 if r[1] == 4 else 0.25)
                elif compat(tk, r[2], r[1]):
                    w = 0.5
                else:
                    continue
                score[trid] += w
                cnt[trid] += 1
                kinds[trid].add((tk, r[1]))
        for trid, sc in score.items():
            t = recs[trid]
            zone = len(offs) - bisect.bisect_left(offs, t.z)
            if cnt[trid] >= 2 and cnt[trid] == zone and sc >= 3.0 and prefix_fits(v, t, tl):
                out.setdefault(v.rid, []).append((sc, cnt[trid], trid, len(kinds[trid])))
    return out


def check_pair(v, t, br, bh, acc):
    """members of V that land, on the host, on another byte of T than on retail:
    {member: [(leaf path, V's retail offset, expected host offset, actual host offset, agrees on retail, T's retail leaf)]}"""
    bad = collections.defaultdict(list)
    for p, r, h in v.leaves:
        if not r or not h:
            continue
        e = t.to_host(br + r[0])
        if e is None:
            continue
        if r[2] == "b" and not acc.get((v.rid, top(p))):
            continue        # a pad nobody reads
        if h[1] != r[1]:
            x = t.rleaf(br + r[0])
            if not (x is not None and x[2] == "p" and x[1] == r[1]):
                continue    # a member that widens itself over a non-pointer of T: V is host-true, T the retail-literal copy
        actual = bh + h[0]
        # only a view that keeps the member at its retail address is wrong when T moved it; a view that moved it with its own
        # widening is the host-true type and T (a retail-literal copy) is the one to look at: its own pair covers that
        if e != actual and (actual == br + r[0] or (r[0] == v.z and r[2] == "p" and 0 < actual - (br + r[0]) <= 4)):
            x = t.rleaf(br + r[0])
            agree = (x[0] == br + r[0] and x[1] == r[1] and compat(x[2], r[2], r[1])) if r[2] in TYPED else True
            bad[top(p)].append((p, r[0], e, actual, agree, x[3]))
    return bad


def check_pads(v, t, br, bh):
    """literal pads of V holding, on retail, a whole widened leaf of T whose host extent does not fit the pad's host extent"""
    out = []
    for p, r, h in v.leaves:
        if not r or not h or r[2] not in ("b", "ab", "ai", "af", "ap") or "." in p or "[" in p:
            continue
        lo, hi = br + r[0], br + r[0] + r[1]
        ph0, ph1 = bh + h[0], bh + h[0] + h[1]
        for off, size, kind, path, th in t.rl:
            if th is None or th[1] == size or off < lo or off + size > hi:
                continue
            if th[0] < ph0 or th[0] + th[1] > ph1:
                out.append((p, path, off, th[0], th[1]))
                break
    return out


def evaluate(results):
    recs, flows, acc, raws, ptrt = load(results)
    spairs = structural(recs)
    cand = {}       # (V, T) -> dict(ev, bases, ...)
    byname = collections.defaultdict(set)
    for r in recs.values():
        byname[r.name].add(r.rid)
    for (vr, tr), sites in flows.items():
        if vr not in recs:          # an incomplete `struct V` of the casting file: the definition is in another file
            names = byname.get(vr.rsplit(":", 1)[-1], ())
            vr = next(iter(names)) if len(names) == 1 else None
        if vr in recs and tr in recs:
            c = cand.setdefault((vr, tr), dict(ev="flow", bases=[], match=None, classes=0))
            c["bases"] = sorted(set(c["bases"]) | {(s[0], s[1]) for s in sites})
            # the same object seen the other way round: T's members against V's layout
            c2 = cand.setdefault((tr, vr), dict(ev="flow", bases=[], match=None, classes=0))
            c2["bases"] = sorted(set(c2["bases"]) | {(-s[0], -s[1]) for s in sites})
    for vr, lst in spairs.items():
        classes = {}
        for sc, m, tr, nk in sorted(lst, key=lambda z: (-z[0], z[2])):
            classes.setdefault(recs[tr].cls, (sc, m, tr))
        if len(classes) > MAXCLASSES:
            continue
        vtext = file_text(recs[vr].file)
        keep = [x for x in lst if re.search(r"\b%s\b" % re.escape(recs[x[2]].name), vtext)] or lst   # the record the file names
        top = max(x[0] for x in keep)
        for sc, m, tr, nk in keep:
            if sc >= top - 0.5 and (vr, tr) not in cand:
                cand[(vr, tr)] = dict(ev="struct", bases=[(0, 0)], match=(sc, m, nk), classes=len(classes))
    # a view P whose pads name a record Q (`__builtin_offsetof(CarBody, unk_49C)`) and that holds a `V *` at the retail offset
    # where Q declares a `T *`: the pointer P reads is the one Q holds, so V is laid over T (fn_1_106EB0_Obj.line over
    # CarBody.unk_49C = CarProgress *). Top-level members only; the offsetof must name that member.
    slotmap = collections.defaultdict(list)
    for q in recs.values():
        if q.ptrs and not is_lib(q.file):
            ql = {pth: r for pth, r, h in q.leaves if r}
            for pth, trid in q.ptrs.items():
                if pth in ql and trid in recs and not re.search(r"[.\[]", pth):
                    slotmap[ql[pth][0]].append((q.name, trid, pth))
    for pr in recs.values():
        if not pr.ptrs or is_lib(pr.file):
            continue
        ptext = file_text(pr.file)
        rl = {pth: r for pth, r, h in pr.leaves if r}
        for pth, vrid in pr.ptrs.items():
            if pth not in rl or re.search(r"[.\[]", pth):
                continue
            for qname, tr, qpath in slotmap.get(rl[pth][0], ()):
                if not re.search(r"offsetof\(\s*%s\s*,\s*%s\b" % (re.escape(qname), re.escape(qpath)), ptext):
                    continue
                if vrid not in recs:
                    names = byname.get(vrid.rsplit(":", 1)[-1], ())
                    vrid = next(iter(names)) if len(names) == 1 else None
                if vrid in recs and vrid != tr and cand.get((vrid, tr), {}).get("ev") != "flow":
                    cand[(vrid, tr)] = dict(ev="slot", bases=[(0, 0)], match=None, classes=0,
                                            via="%s.%s = %s.%s" % (pr.name, pth, qname, qpath))
    # a record that no pointer, parameter, variable or cast ever points to (nor one that embeds it) is storage, not a view
    tgt = set(ptrt)
    grew = True
    while grew:
        grew = False
        for r in recs.values():
            if r.rid in tgt or r.name in tgt:
                for e in r.emb:
                    if e not in tgt:
                        tgt.add(e)
                        grew = True
                        if e in recs:
                            tgt.add(recs[e].name)
    cand = {k: c for k, c in cand.items() if recs[k[0]].rid in tgt or recs[k[0]].name in tgt}
    rows, pairs = {}, []
    for (vr, tr), c in sorted(cand.items()):
        v, t = recs[vr], recs[tr]
        if not (v.widens or t.widens):
            continue
        named = bool(re.fullmatch(r"[A-Za-z_]\w*", t.name)) and bool(re.search(r"\b%s\b" % re.escape(t.name), file_text(v.file)))
        if c["ev"] in ("flow", "slot"):
            rank = "proved"
        elif c["match"][0] >= 4.5 and c["match"][2] >= 2 and named:
            rank = "likely"
        else:
            rank = "coincidence"
        c["named"] = named
        if c["ev"] == "struct" and not named and (c["match"][0] < WEAK or c["match"][2] < 2) and "--weak" not in sys.argv:
            continue        # a shape that poor fits anything (a few integers and floats): not listed without --weak
        for br, bh in c["bases"]:
            bad = check_pair(v, t, br, bh, acc)
            padrows = check_pads(v, t, br, bh) if bad else []
            pairs.append((v, t, c, br, bh, bad, padrows))
            hot = any(acc.get((vr, mem)) for mem in bad)        # a member that is shifted and used
            for mem, lst in bad.items():
                a = acc.get((vr, mem), [])
                lf = lst[0]
                rk = rank if all(x[4] for x in lst) else "coincidence"
                sev = min((MODESEV[md] for md, *_ in a), key=SEVORDER.get) if a else "LOW"
                if not a:
                    rk = "coincidence"
                hl = t.hleaf(lf[3])
                key = "R-shift|%s|%s|%s" % (v.file, v.name, mem)
                row = dict(check="R-shift", file=v.file, line=v.line, view=v.name, member=mem, record=t.name, record_file=t.file,
                           fn=sorted(a)[0][2] if a else "", rank=rk, sev=sev, key=key, evidence=c["ev"], named=named,
                           base=br, leaf=lf[0], retail=br + lf[1], expected=lf[2], actual=lf[3], lands_on=hl[3] if hl else None,
                           should=lf[5], used=bool(a), sites=sorted({(f, ln, fn, md) for md, f, fn, ln in a})[:8],
                           match=c["match"], classes=c["classes"])
                row["msg"] = ("`%s.%s` is retail 0x%X of `%s` (`%s`), the host puts it at 0x%X where `%s` keeps %s, not %s"
                              % (v.name, lf[0], br + lf[1], t.name, lf[5], lf[3], t.name,
                                 "`%s`" % hl[3] if hl else "padding", "0x%X" % lf[2]) +
                              " [%s%s%s]" % (c["ev"], " " + c["via"] if c.get("via") else "", ", named" if named else ""))
                row["also"] = []
                old = rows.get(key)
                if old is None:
                    rows[key] = row
                else:       # the same view fits several copies of the record: the best evidence names the row
                    best = (RANKORDER[rk], c["ev"] not in ("flow", "slot"), not named, t.name) < \
                        (RANKORDER[old["rank"]], old["evidence"] not in ("flow", "slot"), not old["named"], old["record"])
                    new_row, other = (row, old) if best else (old, row)
                    new_row["also"] = sorted(set(new_row["also"]) | set(other["also"]) | {other["record"]})
                    new_row["also"] = [x for x in new_row["also"] if x != new_row["record"]]
                    rows[key] = new_row
            for (p, path, ro, ho, hs) in padrows:
                key = "R-pad|%s|%s|%s" % (v.file, v.name, p)
                if key not in rows:
                    rows[key] = dict(check="R-pad", file=v.file, line=v.line, view=v.name, member=p, record=t.name,
                                     record_file=t.file, fn="", rank="likely" if hot and rank != "coincidence" else "coincidence",
                                     sev="LOW", key=key, evidence=c["ev"], named=named, base=br, leaf=path, retail=br + ro,
                                     expected=ho, actual=None, lands_on=None, should=path, used=False, sites=[],
                                     match=c["match"], classes=c["classes"], also=[],
                                     msg="pad `%s` holds `%s.%s` (retail 0x%X) whose host extent 0x%X..0x%X leaves the pad [%s]"
                                     % (p, t.name, path, ro, ho, ho + hs, c["ev"]))
    for (f, line, col, trid, cr, br, ch, bh, fn, md) in sorted(set(raws)):
        t = recs.get(trid)
        if t is None:
            continue
        e = t.to_host(br + cr)
        x = t.rleaf(br + cr)
        if e is None or e == bh + ch or x is None:
            continue
        hl = t.hleaf(bh + ch)
        key = "R-raw|%s|%s|%s|0x%X" % (f, fn, t.name, cr)
        if key in rows:
            continue
        exact = x[0] == br + cr
        sev = MODESEV.get(md, "LOW")
        rows[key] = dict(check="R-raw", file=f, line=line, view=fn, member="+0x%X" % cr, record=t.name, record_file=t.file, fn=fn,
                         rank="proved" if exact else "likely", sev=sev, key=key, evidence="raw", named=True, base=br, leaf=x[3],
                         retail=br + cr, expected=e, actual=bh + ch, lands_on=hl[3] if hl else None, should=x[3], used=True,
                         sites=[(f, line, fn, md)], match=None, classes=0, also=[],
                         msg="`(u8 *)%s + 0x%X` is `%s` (retail 0x%X) but the host adds 0x%X where `%s` keeps %s, not 0x%X [raw offset]"
                         % (t.name, cr, x[3], br + cr, bh + ch, t.name, "`%s`" % hl[3] if hl else "padding", e))
    return list(rows.values()), pairs, recs


def as_list(x):
    return x if isinstance(x, list) else [x]


def load_triage(path):
    p = Path(path)
    if not p.exists():
        return []
    out = json.loads(p.read_text())
    for r in out:
        if not r.get("why") or r.get("rank") not in SEVORDER or not r.get("file") or not r.get("view"):
            raise SystemExit("viewshift_triage: every entry needs file, view, `why` and the `rank` (HIGH/MED/LOW) it was written "
                             "for (a row that comes back at a higher severity is a regression the entry must not hide): %r" % (r,))
    return out


def main():
    port = Path(opt("--port") or os.environ.get("FZGX_PORT") or ROOT / ".fzgx/portable/port")
    valued = {"--only", "--scope", "--jobs", "--json", "--md", "--rev", "--triage", "--port", "--raw", "--from-raw"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    common = portflags.clang_front(port) + ["-I", str(ROOT / "include"), "-I", str(ROOT / "build/GFZE01/include"), "-I", str(port / "build/probe/include"),
              *portflags.version_defines("GFZE01"), "-ferror-limit=0", "-w"]
    # FILE.c arguments narrow the rows, not the scan (r790); --scope is the form that narrows the scan
    files = C.source_files([], data=True)
    if opt("--scope"):
        files = [f for f in files if opt("--scope") in f]
        print("viewshift_audit: --scope narrows the scan: a view of a record that no scanned file names is not seen, the rows are not the whole tree's", file=sys.stderr)
    files = _only.with_explicit(files, explicit)
    jobs = []
    for f in files:
        p = ROOT / f
        if p.exists():
            inc = ["-I", str(p.parent)]
            jobs.append((str(p), f, ["--target=aarch64-none-elf"] + common + inc, ["--target=powerpc-none-eabi"] + common + inc))
    results = []
    import pickle
    if opt("--from-raw"):
        results = pickle.loads(Path(opt("--from-raw")).read_bytes())
    else:
        njobs = int(opt("--jobs", os.cpu_count() or 1))
        if njobs <= 1 or len(jobs) <= 1:
            it, pool = map(per_file, jobs), None
        else:
            pool = multiprocessing.get_context("fork").Pool(njobs)
            it = pool.imap(per_file, jobs, chunksize=2)
        try:
            for n, r in enumerate(it, 1):
                if n % 250 == 0:
                    print(f"{n}/{len(jobs)} files", file=sys.stderr)
                if r.get("error"):
                    print(f"extract error {r['path']}: {r['error']}", file=sys.stderr)
                    continue
                results.append(r)
        finally:
            if pool is not None:
                pool.close()
                pool.join()
        if opt("--raw"):
            Path(opt("--raw")).write_bytes(pickle.dumps(results))
    rows, pairs, recs = evaluate(results)
    if explicit:
        want = _only.rels(explicit)
        rows = [r for r in rows if _only.listed(r["file"], want)]
    only = opt("--only")
    if only:
        rows = [r for r in rows if only in r["file"] or only in r["view"] or only in r["record"]]
        pairs = [x for x in pairs if only in x[0].file or only in x[0].name or only in x[1].name]
    triage = [] if "--no-triage" in sys.argv else load_triage(opt("--triage", HERE / "viewshift_triage.json"))
    for r in rows:
        r["sev_name"] = r["sev"]
        if r["rank"] != "triaged":
            for t in triage:
                if fnmatch.fnmatch(r["file"], t["file"]) and r["view"] in as_list(t["view"]) \
                        and r["member"] in as_list(t.get("member", r["member"])) and r["record"] in as_list(t.get("record", r["record"])) \
                        and SEVORDER[r["sev"]] >= SEVORDER[t["rank"]]:
                    r["was"] = r["rank"]
                    r["rank"] = "triaged"
                    r["msg"] += " | triaged: " + t["why"]
                    break
        r["sev"] = SEVLOW[r["sev_name"]] if r["rank"] in ("proved", "likely") else ("info" if r["rank"] == "triaged" else "low")
    rows.sort(key=lambda r: (RANKORDER[r["rank"]], SEVORDER[r["sev_name"]], r["check"], r["file"], r["view"], r["member"]))
    shown = ("proved", "likely", "triaged", "coincidence") if "--all" in sys.argv else ("proved", "likely")
    for r in rows:
        if r["rank"] in shown and (r["rank"] in ("proved", "likely") and r["sev_name"] in ("HIGH", "MED") or "--all" in sys.argv
                                   or only):
            print("%-4s %-9s %-7s %s:%d %s: %s" % (r["sev_name"], r["rank"], r["check"], r["file"], r["line"], r["fn"] or "-",
                                                     r["msg"]))
            if only or "--all" in sys.argv:
                for f, ln, fn, md in r["sites"][:3]:
                    print("        %s %s:%d %s" % ({"w": "write", "r": "read", "a": "address"}[md], f, ln, fn))
    counts = collections.Counter(r["rank"] for r in rows)
    cs = collections.Counter(r["sev_name"] for r in rows if r["rank"] in ("proved", "likely"))
    print("HIGH %d, MED %d, LOW %d (proved %d, likely %d); triaged %d, coincidence %d"
          % (cs["HIGH"], cs["MED"], cs["LOW"], counts["proved"], counts["likely"], counts["triaged"], counts["coincidence"]))
    bycheck = collections.Counter((r["check"], r["rank"]) for r in rows)
    print("; ".join("%s: %s" % (c, " ".join("%s %d" % (k, bycheck.get((c, k), 0)) for k in ("proved", "likely", "triaged",
                                                                                           "coincidence")))
                    for c in ("R-shift", "R-pad", "R-raw")))
    print("files %d, records %d, view/record pairs %d" % (len(files), len(recs), len(pairs)))
    if "--list-views" in sys.argv:
        for v, t, c, br, bh, bad, padrows in sorted(pairs, key=lambda x: (x[0].file, x[0].name, x[1].name)):
            print("%s %s ~ %s (%s%s%s) base 0x%X/0x%X: %d shifted members, %d pads" % (
                v.file, v.name, t.name, c["ev"], " named" if c.get("named") else "", " %s" % (c["match"],) if c["match"] else "",
                br, bh, len(bad), len(padrows)))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps({"counts": dict(counts), "findings": rows}, indent=1, default=list) + "\n")
    if opt("--md"):
        md = ["# viewshift_audit (tools/portable/viewshift_audit.py)", ""]
        md += ["- %s: %d" % (k, counts.get(k, 0)) for k in ("proved", "likely", "triaged", "coincidence")]
        for rk in ("proved", "likely", "triaged"):
            md += ["", "## " + rk, "", "| sev | file:line | view.member | record | what |", "|---|---|---|---|---|"]
            md += ["| %s | %s:%d | %s.%s | %s | %s |" % (r["sev_name"], r["file"], r["line"], r["view"], r["member"], r["record"],
                                                         r["msg"].replace("|", "\\|")) for r in rows if r["rank"] == rk]
        Path(opt("--md")).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    main()
