#!/usr/bin/env python3
"""A pointer that shares its storage with integers or floats (the M-138 class: 4 bytes on PowerPC, 8 on the LP64 host) (r450).

On PowerPC a pointer has the size of a `u32`/`s32`/`f32`; on the host it is 8 bytes, so every place that gave a pointer and a
number the same bytes now shares only the low half. M-138 (`RankingModel`): an `f32` written at the retail offset of a pointer
overwrote its high word and one pass later the pointer was garbage. The same shapes without a record view are:

  `union { void *p; u32 w; }`, `union { Node *next; s32 index; f32 value; }`   (a variant record whose members get mixed)
  `union { void *p; struct { u32 a; u32 b; } s; }`   (retail: `b` at 4 does not touch `p`; host: `b` is the high half of `p`)
  `obj->unk_8 = (u32)ptr; ... (T *)obj->unk_8`        (a 32-bit field written with an address and read back as a pointer)
  `*(T **)&obj->unk_8`                                (8 bytes read over a 4-byte field)

Every file is parsed twice with libclang (aarch64-none-elf = host, powerpc-none-eabi = retail's layout; the port's flags, so
`#if FZGX_RETAIL_LAYOUT` follows pointer width). The layouts of every union a file defines are compared (the two parses are paired
by position, else by name; a union only one parse defines is host-only). A union is flattened to leaves (offset, size, kind):
pointers, function pointers and `uptr`/`sptr` are `p`; integers, floats, doubles, byte arrays and the fields of embedded records
are the others; arrays of records or pointers are expanded (up to 64 elements), nested unions are flattened at their own base.
The check runs over the whole tree at once (a union and its users are in different files).

Unions (those with a pointer leaf next to a non-pointer leaf of another member; `--list-unions` prints them):
  U-overlap  a non-pointer leaf of one member and a pointer leaf of another share bytes and the integer does not cover the pointer
             on the host: `half` = retail's integer covers the whole 4-byte pointer (`u32 w` over `void *p`), `new` = retail's
             leaves are disjoint but the host's overlap (the second word of a `struct {u32 a, b;}` over `p`: `b` is the high half),
             `host` = no retail layout was found. One row per (integer member, pointer member).
  U-grow     the union is bigger on the host and no leaf overlaps partially (coincidence, `--all`: the size matters only to a
             record that fixes it, a raw copy or a view, which the other classes find)
Sites of a union (every access to a member `m` of a union by `.`/`->`, an anonymous member too; modes read/written/address; a
constant element index and the sub-fields named after the member are kept, so `u.words[3]` and `u.packet.pixels` reach only the
leaves they name; a variable index reaches every element of the array):
  HIGH    a U-overlap pair where one member is written and the other read on leaves that share bytes, anywhere in the tree
          (`u.w = x; ... u.p`, or the reverse; the row says `in one function on one base` when one function does both on one base
          expression); U-raw below
  MED     both members are used on the overlapping bytes but never one written and the other read; U-cast; U-sizeof
  LOW     only one member is used on the overlapping bytes, or none by name
  `coincidence`: U-grow, and what a person reads as a variant record or a guarded index (triage them with the reason)
  U-raw    a record that holds the union passed to a copy/read/write/disc/memcard/DVD/ARQ/EXI callee whose parameter is not typed
           with that record (HIGH for the device callees, MED for `memcpy`-like ones with another type; two objects of the same type
           are not reported)
  U-cast   a pointer to a record holding the union cast to a pointer of another type that is not a byte/void pointer, or a record
           pointer cast to a record holding the union (a view laid over another record) (MED)
  U-sizeof `sizeof(record)` as an argument of a copy callee (MED)
Fields (the struct form of the same defect; any record or union): an integer field of 4 bytes or less that is
  U-trunc  written with a pointer (`x->f = (u32)p`, an implicit pointer-to-integer conversion) and read back as a pointer
           (`(T *)x->f`, `x->f` passed to a pointer parameter, `(T *)(x->f + 4)`) [HIGH]; the same with an FZGX_MMU_HANDLE value
           read as a pointer without FZGX_MMU_ADDR [HIGH]; read as a pointer only or written with a pointer only (the other side
           is a data unit, a memcpy, another type) [MED]. A read through FZGX_MMU_ADDR does not count (the intended conversion).
  U-view   `(T **)&x->f`: 8 bytes are read or written over a 4-byte field [HIGH]
`triaged` = a row listed in tools/portable/unionview_triage.json ([{file, name?, cls?, member?, rank, why}]; `file` a glob, `name`
the union or `Record.field` and `member` the pair `int~ptr` / the field / the function (substrings, or lists of them); `rank` the
severity the entry was written for: a row that comes back at a higher severity stays visible; `why` mandatory). Keys are
stable: `class|file|name|detail`, no line numbers (a union without a name is `Parent.member` or `anon{first members}`).

  python3 tools/portable/unionview_audit.py [FILE.c ...] [--only SUBSTR] [--all] [--list-unions] [--events] [--rev REV] [--jobs N]
        [--json OUT] [--md OUT] [--triage F | --no-triage] [--no-scan-cache] [--regional] [--port DIR]

--only SUBSTR   rows whose file, union or field contains SUBSTR (the whole tree is still scanned; the per-file results are cached
                in .fzgx/portable/scan_cache)
--rev REV       audit a git revision (`git archive` into a scratch copy, a private scan cache, scanned cold); explicit FILE.c
                arguments narrow the scan. On the trees before the fixes: `--rev 9bfb0a13~1 src/rel/main_rel/live_camera.c
                src/rel/main_rel/ghost.c` reports U-trunc HIGH for fn_1_F6A8_Bss1148.unk_67C/680/684 (written with `(uptr)fn_1_4630(..)`,
                read as `(void *)st->unk_67C`) and U-view HIGH for the `(T **)&work->unk_16B4` family of ghost.c (the ptrfields.py
                retyping of those fields to uptr); `--rev ca022ea9~1 src/rel/movie_module/mpv_lib.c src/rel/movie_module/mpv_dec.c` reports
                MPVConditionState conditions~decoder HIGH (conditions[9] written over callback_argument; the same row stays on the
                fixed tree because a variable index hides the `index == 9` guard: triaged)
--all           also print LOW, triaged and coincidence rows (and every row's sites)
--events        also print every pointer event on a 32-bit field (W-cast, W-handle, R-ptr, A-view), before they are matched into rows
Not seen: a pointer kept in a `u32` local, parameter or return (lp64_audit B, trunc_audit), an offset access over an untyped base
(rawoff_audit), a union reached only through a pointer of another type that no cast names (viewshift's `flow`), a union written by
`memcpy`, initialisers of union members in data units, a union defined inside a function body, a guard that keeps a variable index
off the pointer elements (`if (index == 8) .. else u.conditions[index]`: a row to triage), pointer events on locals and
parameters, accesses reached through a macro the parse expands to a call. Arrays of more than 64 elements are one leaf.
Exit status 0 (rows are a report).
"""
import collections
import ctypes
import fnmatch
import json
import multiprocessing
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
    if not rev or os.environ.get("UNIONVIEW_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="unionview_rev_")).resolve()
    subprocess.run("git archive %s include src config | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=live)
    (tmp / "build/GFZE01").mkdir(parents=True)
    (tmp / "build/GFZE01/include").symlink_to(live / "build/GFZE01/include")
    args = []
    for i, a in enumerate(sys.argv[1:], 1):
        if a == "--rev" or sys.argv[i - 1] == "--rev":
            continue
        if sys.argv[i - 1] in ("--json", "--md", "--triage", "--port"):
            a = str((live / a).resolve())
        args.append(a)
    env = dict(os.environ, UNIONVIEW_REV_CHILD="1", FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args:
        args += ["--triage", str(HERE / "unionview_triage.json")]
    if "--port" not in args:
        args += ["--port", str(Path(os.environ.get("FZGX_PORT") or live / ".fzgx/portable/port").resolve())]
    r = subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env)
    sys.exit(r.returncode)


if __name__ == "__main__":
    _rev_reexec()

import _clang as C  # noqa: E402
import portflags  # noqa: E402
from _clang import K, ci  # noqa: E402

TK = ci.TypeKind
ROOT = C.ROOT
sys.setrecursionlimit(20000)

lib = ci.conf.lib
lib.clang_getCursorUnaryOperatorKind.argtypes = [ci.Cursor]
lib.clang_Cursor_Evaluate.argtypes = [ci.Cursor]
lib.clang_Cursor_Evaluate.restype = ctypes.c_void_p
lib.clang_EvalResult_getKind.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsLongLong.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsLongLong.restype = ctypes.c_longlong
lib.clang_EvalResult_dispose.argtypes = [ctypes.c_void_p]
UO_POSTINC, UO_POSTDEC, UO_PREINC, UO_PREDEC, UO_ADDR, UO_DEREF = 1, 2, 3, 4, 5, 6

INTS = {TK.CHAR_U, TK.UCHAR, TK.CHAR_S, TK.SCHAR, TK.USHORT, TK.SHORT, TK.UINT, TK.INT, TK.ULONG, TK.LONG, TK.ULONGLONG,
        TK.LONGLONG, TK.BOOL, TK.ENUM, TK.WCHAR}
ARRAYS = {TK.CONSTANTARRAY, TK.INCOMPLETEARRAY}
BYTEVOID = {TK.VOID, TK.CHAR_U, TK.UCHAR, TK.CHAR_S, TK.SCHAR}     # a byte pointer is slot arithmetic, not a view
PTRLIKE = {TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO}
ADDRNAMES = {"uptr", "sptr", "uintptr_t", "intptr_t", "size_t", "ptrdiff_t"}
MAXEXPAND = 64
MAXDEPTH = 8
RECORDS = {K.STRUCT_DECL, K.UNION_DECL}
ASSIGN = {"Assign", "MulAssign", "DivAssign", "RemAssign", "AddAssign", "SubAssign", "ShlAssign", "ShrAssign", "AndAssign",
          "XorAssign", "OrAssign"}
MMU_HANDLE = "fzgx_platform_mmu_handle"
OFFSETOF = re.compile(r"&\s*\(\s*\(.*?\*\s*\)\s*0\s*\)\s*->")

# callees that copy or serialise raw bytes (the bitfield audit's list)
COPY = re.compile(r"(?i)^(_*memcpy|_*memmove|bcopy|OSBlockMove|OSBlockCopy|__copy_longs\w*|memcmp)$")
IO = re.compile(r"(?i)^(fread|fwrite|read|write|CARD\w+|DVD\w*|ARQ\w+|AR[A-Z]\w+|EXI\w+|SI[A-Z]\w+|\w*memcard\w*|\w*_read\w*|"
                r"\w*_write\w*|\w*load\w*|\w*save\w*|\w*serial\w*|\w*send\w*|\w*recv\w*|\w*blit\w*)$")
HARMLESS = re.compile(r"(?i)alloc|free|^DC(Store|Flush|Invalidate|Zero)Range|^IC\w*Range|^(sizeof|OSReport|printf)$|^_*memset$|bzero")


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


def text(c, limit=90):
    s = re.sub(r"\s+", " ", " ".join(t.spelling for t in c.get_tokens()))
    return s if len(s) <= limit else s[:limit - 3] + "..."


_rel = {}


def rel_of(f):
    if not f:
        return None
    if f not in _rel:
        _rel[f] = C.rel(f)
    return _rel[f]


def in_tree(path):
    return bool(path) and (path.startswith("src/") or path.startswith("include/"))


def strip(e):
    while e is not None and e.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
        ks = kids(e)
        if len(ks) != 1:
            break
        e = ks[0]
    return e


def is_const(e):
    e = strip(e)
    while e is not None and e.kind == K.CSTYLE_CAST_EXPR and kids(e):
        e = strip(kids(e)[-1])
    return e is not None and e.kind in (K.INTEGER_LITERAL, K.CHARACTER_LITERAL)


def is_addr_int(t):
    """True for `uptr`/`sptr` (and the C names of the same): a typedef that holds an address, 8 bytes on the host"""
    for _ in range(8):
        if t.kind == TK.ELABORATED:
            t = t.get_named_type()
        if t.kind != TK.TYPEDEF:
            return False
        if t.spelling.replace("const ", "").replace("volatile ", "").strip() in ADDRNAMES:
            return True
        t = t.get_declaration().underlying_typedef_type
    return False


def kind_of(t):
    """p (a pointer, function pointer or uptr/sptr), i (integer), f (f32), d (f64), ? (other)"""
    if is_addr_int(t):
        return "p"
    c = t.get_canonical()
    if c.kind == TK.POINTER:
        return "p"
    if c.kind == TK.FLOAT:
        return "f"
    if c.kind in (TK.DOUBLE, TK.LONGDOUBLE):
        return "d"
    if c.kind in INTS:
        return "i"
    return "?"


def rec_key(d):
    d = d.get_definition() or d
    loc = d.location
    if not loc.file:
        return "?"
    raw = loc.file.name
    f = raw if "/regfrag/" in raw else (rel_of(raw) or raw)
    return "%s:%d:%d" % (f, loc.line, loc.column)


def fname(f, idx):
    """the name of a field; an unnamed one is `<anon#index among the record's fields>` (stable, no position)"""
    return f.spelling if f.spelling and "(" not in f.spelling else "<anon#%d>" % idx


def tag_name(d):
    sp = d.spelling
    if not sp or "(" in sp or "unnamed" in sp or "anonymous" in sp or " " in sp:
        return ""
    return sp


class Leaves:
    """flatten a record type of one parse to {path: (offset, size, kind, top member)}"""

    def __init__(self):
        self.out = {}

    def add(self, t, off, path, top, depth):
        if depth > MAXDEPTH:
            return
        c = t.get_canonical()
        sz = c.get_size()
        if sz <= 0:
            return
        if c.kind == TK.RECORD:
            self.record(c, off, path, top, depth + 1)
        elif c.kind in ARRAYS:
            et = c.element_type
            ec = et.get_canonical()
            n = c.element_count if c.kind == TK.CONSTANTARRAY else 0
            esz = ec.get_size()
            if ec.kind == TK.RECORD or kind_of(et) == "p" or (esz >= 2 and kind_of(et) != "?"):
                if 0 < n <= MAXEXPAND and esz > 0:
                    for i in range(n):
                        self.add(et, off + i * esz, "%s[%d]" % (path, i), top, depth + 1)
                elif n > MAXEXPAND:
                    k = kind_of(et)
                    self.out[path] = (off, sz, "p" if k == "p" else (k if k != "?" else "i"), top)
            else:
                k = kind_of(et)
                self.out[path] = (off, sz, k if k != "?" else "i", top)
        else:
            k = kind_of(t)
            if k != "?":
                self.out[path] = (off, sz, k, top)

    def record(self, c, base, path, top, depth):
        for idx, f in enumerate(c.get_fields()):
            name = fname(f, idx)
            if f.is_bitfield():
                w = f.get_bitfield_width()
                csz = f.type.get_canonical().get_size()
                if w <= 0 or csz <= 0:
                    continue
                off = base + (f.get_field_offsetof() // (8 * csz)) * csz
                p = (path + "." + name) if path else name
                self.out[p] = (off, csz, "i", top or name)
                continue
            off = base + f.get_field_offsetof() // 8
            p = (path + "." + name) if path else name
            self.add(f.type, off, p, top if top else name, depth)


def leaves_of(decl):
    lv = Leaves()
    lv.record(decl.type.get_canonical(), 0, "", "", 0)
    return lv.out


def mixed_leaves(lv):
    ps = [v for v in lv.values() if v[2] == "p"]
    return bool(ps) and any(v[2] != "p" and v[3] != p[3] for v in lv.values() for p in ps)


class Extractor:
    """one parse (host or retail): the layouts of the unions; the host parse also walks the function bodies for the sites"""

    def __init__(self, tu, host):
        self.tu, self.host = tu, host
        self.unions = {}        # key -> dict(name, file, line, size, leaves)
        self.acc = {}           # (uid, member, mode, fn, base, file) -> line
        self.fev = {}           # (rec key, field, ev, fn, file) -> (line, expr, recname)
        self.raw = {}           # (cls, uid, fn, file, how) -> (line, expr, callee, sev)
        self.fn = ""
        self.cand = {}          # record key -> frozenset of mixed union keys held by value
        self.rnames = {}        # record key -> display name
        self.errors = sum(1 for d in tu.diagnostics if d.severity >= ci.Diagnostic.Error)

    def records(self):
        """walk the tree's declarations once: every record definition, its typedef name, the field that holds an anonymous one"""
        decls, typedefs, parent = {}, {}, {}

        def visit(n):
            loc = n.location
            f = rel_of(loc.file.name) if loc.file else None
            if not in_tree(f):
                return
            if n.kind == K.TYPEDEF_DECL:
                d = n.underlying_typedef_type.get_canonical().get_declaration()
                if d is not None and d.kind in RECORDS:
                    typedefs.setdefault(rec_key(d), n.spelling)
            if n.kind in RECORDS and n.is_definition():
                key = rec_key(n)
                if key in decls:
                    return
                decls[key] = n
                for idx, fd in enumerate(n.type.get_fields()):
                    d = fd.type.get_canonical().get_declaration()
                    if d is not None and d.kind in RECORDS:
                        parent.setdefault(rec_key(d), (key, fname(fd, idx)))
            if n.kind == K.VAR_DECL:
                d = n.type.get_canonical()
                while d.kind in ARRAYS:
                    d = d.element_type.get_canonical()
                d = d.get_declaration() if d.kind == TK.RECORD else None
                if d is not None and d.kind in RECORDS:
                    parent.setdefault(rec_key(d), (None, "var " + n.spelling))
            if n.kind in RECORDS or n.kind in (K.TYPEDEF_DECL, K.VAR_DECL, K.FIELD_DECL):
                for ch in n.get_children():
                    visit(ch)

        for top in self.tu.cursor.get_children():
            visit(top)
        names = {}

        def name_of(key, depth=0):
            if key in names:
                return names[key]
            d = decls.get(key)
            n = typedefs.get(key) or (tag_name(d) if d is not None else "")
            if not n and key in parent and depth < 5:
                if parent[key][0] is None:
                    n = parent[key][1]
                elif parent[key][0] in decls:
                    n = "%s.%s" % (name_of(parent[key][0], depth + 1), parent[key][1])
            if not n and d is not None:
                mem = [f.spelling for f in d.type.get_fields() if f.spelling and "(" not in f.spelling][:3]
                n = "anon{%s}" % ",".join(mem)
            names[key] = n or "anon"
            return names[key]
        for key in decls:
            name_of(key)
        return decls, names

    def run(self):
        decls, self.rnames = self.records()
        for key, d in decls.items():
            if d.kind != K.UNION_DECL:
                continue
            try:
                sz = d.type.get_size()
                lv = leaves_of(d)
            except Exception:   # noqa: BLE001
                continue
            if sz <= 0 or not lv:
                continue
            f = rel_of(d.location.file.name) if d.location.file else None
            self.unions[key] = dict(name=self.rnames[key], file=f, line=d.location.line, size=sz, leaves=lv)
        if not self.host:
            return
        for top in self.tu.cursor.get_children():
            f = rel_of(top.location.file.name) if top.location.file else None
            if not in_tree(f):
                continue
            if top.kind == K.FUNCTION_DECL and top.is_definition():
                self.fn = top.spelling
                if not (f.startswith("include/") and C.generated_header(f)):
                    self.walk(top, "r")
        self.fn = ""

    # ---- helpers on the AST of the host parse
    def union_of_field(self, fld):
        """(union key, top-level member name, the field is a member of an anonymous record) of the member a field belongs to, or None"""
        p = fld.semantic_parent
        if p is None:
            return None
        if p.kind == K.UNION_DECL:
            return rec_key(p), (fld.spelling if fld.spelling and "(" not in fld.spelling else self.anon_name(p, fld)), False
        if p.kind == K.STRUCT_DECL and not tag_name(p):
            pp = p.semantic_parent
            if pp is not None and pp.kind == K.UNION_DECL:
                return rec_key(pp), self.anon_name(pp, None, p), True
        return None

    def anon_name(self, parent, fld, rec=None):
        for idx, f in enumerate(parent.type.get_fields()):
            if fld is not None and f == fld:
                return "<anon#%d>" % idx
            if rec is not None:
                d = f.type.get_canonical().get_declaration()
                if d is not None and rec_key(d) == rec_key(rec):
                    return fname(f, idx)
        return "<anon>"

    def access(self, n, mode, tail, idx):
        fld = n.referenced
        if fld is None or fld.kind != K.FIELD_DECL:
            return False
        u = self.union_of_field(fld)
        if u is None:
            return False
        loc = n.location
        f = rel_of(loc.file.name) if loc.file else None
        if in_tree(f):
            if u[2]:
                tail = (fld.spelling,) + tail
            ks = kids(n)
            self.acc.setdefault((u[0], u[1], idx, tail, mode, self.fn, text(ks[0], 80) if ks else "", f), loc.line)
        return True

    def field_ev(self, ev, mref, expr_node):
        """a pointer event on an integer field of 4 bytes or less"""
        fld = mref.referenced
        loc = mref.location
        f = rel_of(loc.file.name) if loc.file else None
        if not in_tree(f):
            return
        p = fld.semantic_parent
        d = (p.get_definition() or p) if p is not None else None
        if d is None or d.kind not in RECORDS:
            return
        rk = rec_key(d)
        key = (rk, fld.spelling, ev, self.fn, f)
        if key not in self.fev:
            df = rel_of(d.location.file.name) if d.location.file else None
            self.fev[key] = (loc.line, text(expr_node), self.rnames.get(rk) or tag_name(d) or "anon", df or f)

    def int_member(self, e, depth=0):
        """the MEMBER_REF_EXPR of an integer field (4 bytes or less, not uptr) that an expression is, or is the cast / subscript of,
        or is combined with a constant by + - & |"""
        for _ in range(12):
            if e is None:
                return None
            k = e.kind
            if k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
                ks = kids(e)
                if len(ks) != 1:
                    return None
                e = ks[0]
            elif k == K.CSTYLE_CAST_EXPR:
                ks = kids(e)
                if not ks or e.type.get_canonical().kind == TK.POINTER:
                    return None
                e = ks[-1]
            elif k == K.BINARY_OPERATOR and op_of(e) in ("Add", "Sub", "And", "Or"):
                ks = kids(e)
                if len(ks) != 2:
                    return None
                if is_const(ks[1]):
                    e = ks[0]
                elif is_const(ks[0]) and op_of(e) != "Sub":
                    e = ks[1]
                else:
                    return None     # field + variable: an offset into a base, not an address
            elif k == K.ARRAY_SUBSCRIPT_EXPR:
                ks = kids(e)
                if not ks:
                    return None
                e = ks[0]
            elif k == K.MEMBER_REF_EXPR:
                fld = e.referenced
                if fld is None or fld.kind != K.FIELD_DECL or fld.is_bitfield():
                    return None
                t = fld.type
                c = t.get_canonical()
                while c.kind in ARRAYS:
                    t = c.element_type
                    c = t.get_canonical()
                if kind_of(t) == "i" and 0 < c.get_size() <= 4 and not is_addr_int(t):
                    return e
                return None
            else:
                return None
        return None

    def addr_like(self, e):
        """an expression that is an address: a pointer, a uptr/sptr, or a pointer converted to an integer"""
        e = strip(e)
        if e is None:
            return False
        t = e.type
        return t.get_canonical().kind in PTRLIKE or is_addr_int(t) or bool(self.ptr_source(e))

    def ptr_source(self, e, depth=0):
        """`cast` when an expression is a pointer converted to an integer, `handle` for FZGX_MMU_HANDLE, else None.
        A difference of two addresses is a number, and `&((T *)0)->m` (the offsetof idiom) is a constant."""
        if e is None or depth > 6:
            return None
        k = e.kind
        if k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
            ks = kids(e)
            if not ks:
                return None
            inner = ks[-1]
            if k != K.PAREN_EXPR and e.type.get_canonical().kind in INTS and inner.type.get_canonical().kind in PTRLIKE:
                return None if OFFSETOF.search(text(inner, 200)) else "cast"
            return self.ptr_source(inner, depth + 1)
        if k == K.CALL_EXPR:
            return "handle" if e.spelling == MMU_HANDLE else None
        if k == K.BINARY_OPERATOR and op_of(e) in ("Add", "Sub", "And", "Or"):
            ks = kids(e)
            if len(ks) == 2:
                a, b = self.ptr_source(ks[0], depth + 1), self.ptr_source(ks[1], depth + 1)
                if op_of(e) == "Sub" and (a or b) and self.addr_like(ks[0]) and self.addr_like(ks[1]):
                    return None
                if a and b:
                    return None
                return a or b
        if k == K.CONDITIONAL_OPERATOR:
            for x in kids(e)[1:]:
                r = self.ptr_source(x, depth + 1)
                if r:
                    return r
        return None

    # ---- raw copies/casts of a record that holds a union with a pointer and a number
    def holds(self, t, depth=0):
        """keys of the mixed unions (pointer next to a non-pointer member) that a type holds by value"""
        c = t.get_canonical()
        while c.kind in ARRAYS:
            c = c.element_type.get_canonical()
        if c.kind != TK.RECORD or depth > 5:
            return frozenset()
        d = c.get_declaration()
        if d is None or d.kind not in RECORDS:
            return frozenset()
        key = rec_key(d)
        if key in self.cand:
            return self.cand[key]
        self.cand[key] = frozenset()
        s = set()
        if d.kind == K.UNION_DECL:
            try:
                if mixed_leaves(leaves_of(d.get_definition() or d)):
                    s.add(key)
            except Exception:   # noqa: BLE001
                pass
        for f in c.get_fields():
            s |= self.holds(f.type, depth + 1)
        self.cand[key] = frozenset(s)
        return self.cand[key]

    def pointee(self, t):
        c = t.get_canonical()
        if c.kind == TK.POINTER:
            return c.get_pointee()
        if c.kind in ARRAYS:
            return c.element_type
        return None

    def raw_site(self, cls, n, ks, how, callee="", sev=""):
        loc = n.location
        f = rel_of(loc.file.name) if loc.file else None
        if not in_tree(f):
            return
        for k in ks:
            key = (cls, k, self.fn, f, how)
            if key not in self.raw:
                self.raw[key] = (loc.line, text(n), callee, sev)

    def cast(self, n, explicit):
        src = kids(n)
        if not src:
            return
        e = src[-1]
        dt, st = n.type.get_canonical(), e.type.get_canonical()
        if dt.kind == TK.POINTER:
            pt = dt.get_pointee()
            if pt.get_canonical().kind == TK.POINTER or is_addr_int(pt):
                u = e
                while u.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR) and kids(u):
                    u = kids(u)[-1]
                if u.kind == K.UNARY_OPERATOR and unop(u) == UO_ADDR and kids(u):
                    m = self.int_member(kids(u)[0])
                    if m is not None:
                        self.field_ev("A-view", m, n)
        if dt.kind == TK.POINTER and st.kind in INTS:
            m = self.int_member(e)
            if m is not None:
                self.field_ev("R-ptr", m, n)
        if dt.kind == TK.POINTER and st.kind == TK.POINTER and explicit:
            pd, ps = self.pointee(n.type), self.pointee(e.type)
            if pd is None or ps is None:
                return
            sset, dset = self.holds(ps), self.holds(pd)
            how = "cast `%s *` -> `%s *`" % (ps.get_canonical().spelling, pd.get_canonical().spelling)
            if sset and sset != dset and pd.get_canonical().kind not in BYTEVOID:
                self.raw_site("U-cast", n, sorted(sset), how)
            elif dset and dset != sset and ps.get_canonical().kind == TK.RECORD:
                self.raw_site("U-cast", n, sorted(dset), how)    # a view laid over another record (a byte/void pointer is slot arithmetic)

    def call(self, n):
        name = n.spelling or (n.referenced.spelling if n.referenced is not None else "")
        args = kids(n)[1:]
        io, cp = bool(IO.match(name)), bool(COPY.match(name))
        if HARMLESS.search(name) or not (io or cp):
            return
        decl = n.referenced
        ptypes = list(decl.type.argument_types()) if decl is not None and decl.type.kind == TK.FUNCTIONPROTO else []
        ts = []
        for a in args:
            e = a
            while e.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR) and kids(e):
                e = kids(e)[-1]
            p = self.pointee(e.type)
            ts.append((self.holds(p) if p is not None else frozenset(), p.get_canonical().spelling if p is not None else None))
        for i, (s, ps) in enumerate(ts):
            if not s:
                continue
            pp = self.pointee(ptypes[i]) if i < len(ptypes) else None
            if pp is not None and (self.holds(pp) & s):
                continue            # the parameter is typed with the record: not raw bytes
            if cp and not io and len(ts) >= 2 and i < 2 and ts[0][1] == ts[1][1]:
                continue            # memcpy between two objects of the same type
            self.raw_site("U-raw", n, sorted(s), "argument %d `%s *` of `%s`" % (i + 1, ps, name), name, "HIGH" if io else "MED")
        for a in args:
            for x in a.walk_preorder():
                if x.kind == K.CXX_UNARY_EXPR:
                    tk = [t.spelling for t in x.get_tokens()]
                    xs = kids(x)
                    if tk and tk[0] == "sizeof" and xs:
                        s = self.holds(xs[0].type)
                        if s:
                            self.raw_site("U-sizeof", n, sorted(s), "sizeof(%s) in `%s`" % (xs[0].type.get_canonical().spelling, name), name)

    # ---- the walk: modes as in viewshift_audit (r read, w written, a address taken)
    def walk(self, n, mode, tail=(), idx=None):
        k = n.kind
        if k == K.MEMBER_REF_EXPR:
            ks = kids(n)
            arrow = bool(ks) and ks[0].type.get_canonical().kind == TK.POINTER
            if not self.access(n, mode, tail, idx):
                fld = n.referenced
                tail = ((fld.spelling,) + tail) if fld is not None and fld.spelling and not arrow else ()
            else:
                tail = ()
            idx = None
            if ks:
                self.walk(ks[0], "r" if arrow else mode, () if arrow else tail)
            return
        if k == K.ARRAY_SUBSCRIPT_EXPR:
            ks = kids(n)
            if len(ks) == 2:
                core = ks[0]
                while core.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR) and len(kids(core)) == 1:
                    core = kids(core)[0]
                if core.type.get_canonical().kind == TK.CONSTANTARRAY:
                    self.walk(core, mode, tail, const_of(ks[1]) if idx is None else idx)
                else:
                    self.walk(core, "r")
                self.walk(ks[1], "r")
                return
        if k in (K.PAREN_EXPR,) or (k == K.UNEXPOSED_EXPR and len(kids(n)) == 1 and n.type.get_canonical().kind != TK.POINTER):
            for c in kids(n):
                self.walk(c, mode, tail, idx)
            return
        if k in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR):
            ks = kids(n)
            op = op_of(n)
            if len(ks) == 2 and (op in ASSIGN or k == K.COMPOUND_ASSIGNMENT_OPERATOR):
                lhs = strip(ks[0])
                m = self.int_member(lhs) if lhs is not None and lhs.kind in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) else None
                if m is not None:
                    src = self.ptr_source(ks[1])
                    if src:
                        self.field_ev("W-" + src, m, n)
                self.walk(ks[0], "w")
                self.walk(ks[1], "r")
                return
        if k == K.CSTYLE_CAST_EXPR:
            self.cast(n, True)
        elif k == K.UNEXPOSED_EXPR:
            ks = kids(n)
            if len(ks) == 1 and n.type.get_canonical().kind == TK.POINTER:
                sk = ks[0].type.get_canonical().kind
                if sk in INTS:
                    m = self.int_member(ks[0])
                    if m is not None:
                        self.field_ev("R-ptr", m, n)
                elif sk == TK.POINTER:
                    self.cast(n, False)
            m = mode
            if len(ks) == 1 and n.type.get_canonical().kind == TK.POINTER and ks[0].type.get_canonical().kind == TK.CONSTANTARRAY:
                m = "a"
            for c in ks:
                self.walk(c, m)
            return
        elif k == K.CALL_EXPR:
            self.call(n)
        if k == K.UNARY_OPERATOR:
            u = unop(n)
            m = {UO_ADDR: "a", UO_POSTINC: "w", UO_POSTDEC: "w", UO_PREINC: "w", UO_PREDEC: "w"}.get(u, "r")
            for c in kids(n):
                self.walk(c, m)
            return
        for c in kids(n):
            self.walk(c, "r" if k in (K.CALL_EXPR, K.BINARY_OPERATOR) else mode)


def per_file(job):
    path, name, argsa, argsp = job
    idx = ci.Index.create()
    res = {}
    for abi, args in (("h", argsa), ("r", argsp)):
        tu = idx.parse(path, args=args, options=0)
        ex = Extractor(tu, abi == "h")
        try:
            ex.run()
        except Exception as e:  # noqa: BLE001 - one odd construct must not drop the file
            return {"path": name, "error": "%s: %r" % (abi, e)}
        res[abi] = ex
    h, r = res["h"], res["r"]
    out = dict(path=name, errors=h.errors, unions={})
    by_name = collections.defaultdict(list)
    for k, u in r.unions.items():
        by_name[(u["file"], u["name"])].append(k)
    for key, u in h.unions.items():
        if not mixed_leaves(u["leaves"]):
            continue
        ru = r.unions.get(key)
        if ru is None or ru["name"] != u["name"]:
            cand = by_name.get((u["file"], u["name"]), [])
            ru = r.unions[cand[0]] if len(cand) == 1 else None
        out["unions"][key] = dict(name=u["name"], file=u["file"], line=u["line"], hsize=u["size"], hleaves=u["leaves"],
                                  rsize=ru["size"] if ru else None, rleaves=ru["leaves"] if ru else None)
    mixed = set(out["unions"])
    out["acc"] = [k + (v,) for k, v in h.acc.items() if k[0] in mixed]
    out["raw"] = [k + v for k, v in h.raw.items()]
    out["fev"] = [k + v for k, v in h.fev.items()]
    return out


per_file = C.job_cached(per_file)

RANKS = ("HIGH", "MED", "LOW", "triaged", "coincidence")
RANKORDER = {r: i for i, r in enumerate(RANKS)}
SEV = {"HIGH": "high", "MED": "med", "LOW": "low", "triaged": "info", "coincidence": "info"}
CLASSES = ("U-overlap", "U-grow", "U-raw", "U-cast", "U-sizeof", "U-trunc", "U-view")
MODE = {"r": "read", "w": "write", "a": "address"}


def span(l):
    return l[0], l[0] + l[1]


def overlap_pairs(u):
    """[(integer leaf path, pointer leaf path, kind)] of the leaves of two different members that share bytes on the host where
    the integer does not cover the pointer: `half` (retail's integer covers the 4-byte pointer, the host's does not), `new`
    (retail's leaves are disjoint, the host's overlap), `host` (no retail layout to compare)"""
    out = []
    hl, rl = u["hleaves"], u["rleaves"]
    for pp, p in hl.items():
        if p[2] != "p":
            continue
        for ip, i in hl.items():
            if i[2] == "p" or i[3] == p[3]:
                continue
            ps, pe = span(p)
            is_, ie = span(i)
            if ie <= ps or is_ >= pe or (is_ <= ps and ie >= pe):
                continue            # no shared bytes on the host, or the integer covers the whole pointer
            rp, ri = (rl.get(pp), rl.get(ip)) if rl is not None else (None, None)
            if rp is None or ri is None:
                out.append((ip, pp, "host"))
                continue
            rps, rpe = span(rp)
            ris, rie = span(ri)
            shared = not (rie <= rps or ris >= rpe)
            if shared and ris <= rps and rie >= rpe:
                out.append((ip, pp, "half"))
            elif not shared:
                out.append((ip, pp, "new"))
    return out


def load_triage(path):
    p = Path(path)
    if not p.exists():
        return []
    out = json.loads(p.read_text())
    for r in out:
        if not r.get("why") or r.get("rank") not in RANKORDER or not r.get("file"):
            raise SystemExit("unionview_triage: every entry needs file, `why` and the `rank` it was written for (a row that comes "
                             "back at a higher severity stays visible): %r" % (r,))
    return out


def as_list(x):
    return x if isinstance(x, list) else [x]


def evaluate(results):
    unions = {}
    for res in results:
        for key, u in res["unions"].items():
            cur = unions.get(key)
            if cur is None or (cur["rleaves"] is None and u["rleaves"] is not None):
                unions[key] = dict(u)
    for u in unions.values():
        u["pairs"] = overlap_pairs(u)
        u["grow"] = u["rsize"] is not None and u["hsize"] > u["rsize"]
    acc = collections.defaultdict(list)     # uid -> [(member, idx, tail, mode, fn, base, file, line)]
    for res in results:
        for uid, member, idx, tail, mode, fn, base, f, line in res["acc"]:
            if uid in unions:
                acc[uid].append((member, idx, tuple(tail), mode, fn, base, f, line))
    rows = {}

    def row(cls, rank, file, line, name, detail, msg, sites=()):
        key = "%s|%s|%s|%s" % (cls, file, name, detail)
        r = rows.get(key)
        if r is None:
            rows[key] = dict(cls=cls, rank=rank, file=file, line=line, name=name, detail=detail, msg=msg, key=key, fn=detail,
                             sites=list(sites), count=1)
        else:
            r["count"] += 1
            r["sites"] += list(sites)
            if RANKORDER[rank] < RANKORDER[r["rank"]]:
                r.update(rank=rank, msg=msg, line=line)

    def site(x):
        return "%s %s:%d %s `%s`.%s%s%s" % (MODE[x[3]], x[6], x[7], x[4], x[5], x[0], "[%d]" % x[1] if x[1] is not None else "",
                                          "".join("." + t for t in x[2]))

    def touches(x, leaf, top):
        """does the access x (member, element, sub-fields) reach the leaf `leaf` of the member `top`"""
        if x[0] != top:
            return False
        rest = leaf[len(top):]
        m = re.match(r"\[(\d+)\]", rest)
        if x[1] is not None and m and int(m.group(1)) != x[1]:
            return False
        names = re.findall(r"\.([^.\[]+)", rest)
        return all(a == b for a, b in zip(x[2], names))

    for uid, u in unions.items():
        a = acc.get(uid, [])
        if u["pairs"]:
            byname = collections.defaultdict(list)
            for pr in u["pairs"]:
                byname[(u["hleaves"][pr[0]][3], u["hleaves"][pr[1]][3])].append(pr)
            for (im, pm), prs in sorted(byname.items()):
                kind = ",".join(sorted({x[2] for x in prs}))
                ia = [x for x in a if x[0] == im and any(touches(x, ip, im) for ip, _, _ in prs)]
                pa = [x for x in a if x[0] == pm and any(touches(x, pp, pm) for _, pp, _ in prs)]

                def hits(x, y):
                    return any(touches(x, ip, im) and touches(y, pp, pm) for ip, pp, _ in prs)
                crossing = [(w, r) for w in ia if w[3] == "w" for r in pa if r[3] in ("r", "a") and hits(w, r)] + \
                           [(w, r) for w in pa if w[3] == "w" for r in ia if r[3] in ("r", "a") and hits(r, w)]
                same = [(w, r) for w, r in crossing if w[4] == r[4] and w[6] == r[6] and w[5] == r[5]]
                if crossing:
                    if same:
                        w, r = same[0]
                        msg = "written as `%s` and read as `%s` in one function on one base (%s:%d %s, `%s`)" % (
                            w[0], r[0], w[6], w[7], w[4], w[5])
                    else:
                        w, r = crossing[0]
                        msg = "written as `%s` (%s:%d %s) and read as `%s` (%s:%d %s)" % (w[0], w[6], w[7], w[4], r[0], r[6], r[7], r[4])
                    rank, sites = "HIGH", [site(w), site(r)] + [site(x) for x in (ia + pa)[:3]]
                elif ia and pa:
                    rank, msg = "MED", "both members are used on the overlapping bytes, none written to be read as the other"
                    sites = [site(x) for x in (ia + pa)[:6]]
                elif ia or pa:
                    rank, msg = "LOW", "only `%s` is used on the overlapping bytes" % (im if ia else pm)
                    sites = [site(x) for x in (ia + pa)[:4]]
                else:
                    rank, msg = "LOW", "neither member is accessed by name on the overlapping bytes"
                    sites = []
                row("U-overlap", rank, u["file"], u["line"], u["name"], "%s~%s" % (im, pm),
                    "integer `%s` shares bytes with the pointer `%s` [%s]: %s" % (im, pm, kind, msg), sites)
        elif u["grow"]:
            row("U-grow", "coincidence", u["file"], u["line"], u["name"], "size", "union grows %d -> %d bytes on the host and holds a "
                "pointer next to a non-pointer member (no leaf overlaps partially)" % (u["rsize"], u["hsize"]))
    for res in results:
        for cls, uid, fn, f, how, line, expr, callee, sev in res["raw"]:
            u = unions.get(uid)
            if u is None or not u["pairs"]:
                continue
            nm = u["name"]
            pr = "/".join(sorted({x[0] + "~" + x[1] for x in u["pairs"]}))[:60]
            if cls == "U-raw":
                rank = "HIGH" if sev == "HIGH" else "MED"
                msg = "%s: the bytes of a record holding `%s` (%s) are copied raw%s" % (how, nm, pr, " to or from the device" if sev == "HIGH" else "")
            elif cls == "U-cast":
                rank, msg = "MED", "%s reinterprets a record holding `%s` (%s)" % (how, nm, pr)
            else:
                rank, msg = "MED", "%s sizes a copy of a record holding `%s` (%s)" % (how, nm, pr)
            row(cls, rank, f, line, nm, fn, msg, ["%s:%d %s" % (f, line, expr)])
    fev = collections.defaultdict(list)
    for res in results:
        for rk, field, ev, fn, f, line, expr, recname, rfile in res["fev"]:
            fev[(rk, field)].append((ev, fn, f, line, expr, recname, rfile))
    for (rk, field), evs in fev.items():
        recname = evs[0][5]
        rfile = evs[0][6]
        name = "%s.%s" % (recname, field)

        def st(e):
            return "%s %s:%d %s: %s" % (e[0], e[2], e[3], e[1], e[4])
        wc = [e for e in evs if e[0] == "W-cast"]
        wh = [e for e in evs if e[0] == "W-handle"]
        rd = [e for e in evs if e[0] == "R-ptr"]
        for e in [e for e in evs if e[0] == "A-view"]:
            row("U-view", "HIGH", e[2], e[3], name, e[1], "8 bytes of a pointer are read or written over the 32-bit field `%s` "
                "through `%s`" % (name, e[4]), [st(e)])
        if wc and rd:
            row("U-trunc", "HIGH", rfile, rd[0][3], name, field, "32-bit field written with a pointer (%s) and read back as a pointer "
                "(%s): the high half is lost" % (st(wc[0]), st(rd[0])), [st(e) for e in wc[:3] + rd[:3]])
        elif wh and rd:
            row("U-trunc", "HIGH", rfile, rd[0][3], name, field, "FZGX_MMU_HANDLE value (%s) read as a pointer without FZGX_MMU_ADDR "
                "(%s)" % (st(wh[0]), st(rd[0])), [st(e) for e in wh[:3] + rd[:3]])
        elif rd:
            row("U-trunc", "MED", rfile, rd[0][3], name, field, "32-bit field read as a pointer (%s); no pointer is written to it by "
                "name in the tree (data unit, memcpy, disc?)" % st(rd[0]), [st(e) for e in rd[:4]])
        elif wc:
            row("U-trunc", "MED", rfile, wc[0][3], name, field, "32-bit field written with a pointer (%s); nothing reads it back as a "
                "pointer by name in the tree" % st(wc[0]), [st(e) for e in wc[:4]])
    return list(rows.values()), unions


def main():
    port = Path(opt("--port") or os.environ.get("FZGX_PORT") or ROOT / ".fzgx/portable/port")
    valued = {"--only", "--jobs", "--json", "--md", "--rev", "--triage", "--port"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    common = portflags.clang_front(port) + ["-I", str(ROOT / "include"), "-I", str(ROOT / "build/GFZE01/include"), "-I", str(port / "build/probe/include"),
              *portflags.version_defines("GFZE01"), "-ferror-limit=0", "-w"]
    files = explicit or C.source_files(["--regional"] if "--regional" in sys.argv else [], data=True)
    jobs = []
    for f in files:
        p = ROOT / f
        if p.exists():
            inc = ["-I", str(p.parent)]
            jobs.append((str(p), f, ["--target=aarch64-none-elf"] + common + inc, ["--target=powerpc-none-eabi"] + common + inc))
    saved = sys.argv
    # the scan cache is keyed by the command line: presentation flags must not invalidate it
    sys.argv = [saved[0]] + [a for a in saved[1:] if a in ("--regional", "--no-scan-cache")]
    results = []
    try:
        njobs = int(opt("--jobs", os.cpu_count() or 1)) if "--jobs" in saved else (os.cpu_count() or 1)
        if "--jobs" in saved:
            njobs = int(saved[saved.index("--jobs") + 1])
        if njobs <= 1 or len(jobs) <= 1:
            it, pool = map(per_file, jobs), None
        else:
            pool = multiprocessing.get_context("fork").Pool(min(njobs, len(jobs)))
            it = pool.imap(per_file, jobs, chunksize=2)
        try:
            for n, r in enumerate(it, 1):
                if n % 500 == 0:
                    print(f"{n}/{len(jobs)} files", file=sys.stderr)
                if r.get("error"):
                    print(f"extract error {r['path']}: {r['error']}", file=sys.stderr)
                    continue
                results.append(r)
        finally:
            if pool is not None:
                pool.close()
                pool.join()
    finally:
        sys.argv = saved
    if "--events" in saved:
        for res in results:
            for rk, field, ev, fn, f, line, expr, recname, rfile in res["fev"]:
                print("event %-8s %s.%s %s:%d %s: %s" % (ev, recname, field, f, line, fn, expr))
    rows, unions = evaluate(results)
    only = opt("--only")
    if only:
        rows = [r for r in rows if only in r["file"] or only in r["name"]]
    triage = [] if "--no-triage" in sys.argv else load_triage(opt("--triage", HERE / "unionview_triage.json"))
    for r in rows:
        r["sev_name"] = r["rank"]
        if r["rank"] in ("HIGH", "MED", "LOW"):
            for t in triage:
                if fnmatch.fnmatch(r["file"], t["file"]) and any(x in r["name"] for x in as_list(t.get("name", r["name"]))) \
                        and r["cls"] in as_list(t.get("cls", r["cls"])) \
                        and any(x in r["detail"] for x in as_list(t.get("member", r["detail"]))) \
                        and RANKORDER[r["rank"]] >= RANKORDER[t["rank"]]:
                    r["was"] = r["rank"]
                    r["rank"] = "triaged"
                    r["msg"] += " | triaged: " + t["why"]
                    break
        r["sev"] = SEV[r["rank"]]
    rows.sort(key=lambda r: (RANKORDER[r["rank"]], r["cls"], r["file"], r["name"], r["detail"]))
    counts = collections.Counter(r["rank"] for r in rows)
    was = collections.Counter(r.get("was", "") for r in rows if r["rank"] == "triaged")
    shown = RANKS if "--all" in sys.argv else ("HIGH", "MED")
    for r in rows:
        if r["rank"] in shown:
            print("%-11s %-9s %s:%d %s [%s]: %s" % (r["rank"], r["cls"], r["file"], r["line"], r["name"], r["detail"], r["msg"]))
            if only or "--all" in sys.argv:
                for s in r["sites"][:4]:
                    print("        %s" % s)
    print("HIGH %d, MED %d, LOW %d; triaged %d (HIGH %d, MED %d, LOW %d), coincidence %d" % (
        counts["HIGH"], counts["MED"], counts["LOW"], counts["triaged"], was["HIGH"], was["MED"], was["LOW"], counts["coincidence"]))
    bycls = collections.Counter((r["cls"], r["rank"]) for r in rows)
    print("; ".join("%s: %s" % (c, " ".join("%s %d" % (k, bycls.get((c, k), 0)) for k in RANKS)) for c in CLASSES))
    print("files %d, mixed unions %d (overlapping on the host: %d), libclang error diagnostics %d"
          % (len(jobs), len(unions), sum(1 for u in unions.values() if u["pairs"]), sum(r.get("errors", 0) for r in results)))
    if "--list-unions" in sys.argv:
        for key, u in sorted(unions.items(), key=lambda x: (x[1]["file"], x[1]["line"])):
            if not only or only in u["file"] or only in u["name"]:
                print("  %s:%d %s host %d retail %s%s pairs %s" % (u["file"], u["line"], u["name"], u["hsize"], u["rsize"],
                                                                   " GROWS" if u["grow"] else "",
                                                                   ", ".join("%s~%s(%s)" % x for x in u["pairs"]) or "-"))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps({"counts": dict(counts), "findings": [dict(r, sites=r["sites"][:8]) for r in rows]},
                                                  indent=1, default=list) + "\n")
    if opt("--md"):
        md = ["# unionview_audit (tools/portable/unionview_audit.py)", ""]
        md += ["- %s: %d" % (k, counts.get(k, 0)) for k in RANKS]
        for rk in ("HIGH", "MED", "triaged"):
            md += ["", "## " + rk, "", "| class | file:line | name | detail | what |", "|---|---|---|---|---|"]
            md += ["| %s | %s:%d | %s | %s | %s |" % (r["cls"], r["file"], r["line"], r["name"], r["detail"], r["msg"].replace("|", "\\|"))
                   for r in rows if r["rank"] == rk]
        Path(opt("--md")).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    main()
