#!/usr/bin/env python3
"""Audit: several struct VIEWS laid over one global block whose members collide on LP64.

Built from M-098 (ed783c3b, 0eaede7a): `lbl_801A66CC` is one work block that ord_tbl.c / sprite.c
view as OrdTblWork, coli.c as ColiWork, frustum.c as FrustumWork, objput.c as ObjPutWork. Retail
packs the members without overlap; on LP64 the structs grow (pointers widen) and one view's members
land on another's (OrdTblWork.initSize on ColiWork.radius, the sprite order list on ColiWork's
probes and ctx pointer). The same shape appears with one object read as consecutive records
(M-106, lbl_80199670: the controller entry grew, the data unit did not).

For every external (or file-static) global the tool collects each VIEW (file, record type, byte
offset) from
  - typed declarations `extern T g;` / `extern T *g;` / `T g[N]` (headers, locals, definitions),
  - casts `(T *)expr` whose operand is `g`, `&g`, `&g.member[...]`, `g + C`, `(u8 *)&g + C` (C is
    evaluated by clang, so macros and offsetof work; a non-constant offset is skipped).
A pointer variable's pointee is a block of unknown size; an array/record variable is an object whose
host size is its definition's LP64 sizeof. Every file is parsed for powerpc-none-eabi and
aarch64-none-elf (the port's flags), views are matched by source position, and members are
flattened (filler arrays of bytes named unk_/pad_ are ignored).

  O-overlap  members of two views of different types are disjoint on PowerPC and overlap on LP64
             (members that exist on one ABI only are ignored)
  O-shift    two views of one object put the member at one PowerPC offset at two different LP64
             offsets (a hand-padded local record without the pointer the object holds: the sel
             lbl_1_bss_8B3A0 views, whose unk_140 sat at 0x140 while the object's was at 0x148)
  O-size     a view fits the object on PowerPC and extends past the definition's LP64 size
             Also a record viewed through a byte-array member of another record
             (`(LGFFData *)entry->data_50`, M-106): the slot is the member's size.
  O-decl     two declarations of one object agree in PowerPC size and differ in LP64 size

Known false positives (measured on the whole tree, 2026-12): views that exist only for MWCC while the
host names each object (interview.c IV_BSS, ghost.c GHOST_OFS views, sel_static_disp_c.c primers) and
rodata templates copied into local records (symbols named `_rodata_` are skipped by O-shift; word
blocks covering 80% of their view are ignored); unused `extern T *g;` declarations are not views; a
pointer variable's own storage and the block it points at are never compared. Also: a view whose base is moved at run time (`(T *)((u8 *)g + var)` is skipped,
so a constant base followed by a different stride is not seen); two views that alias on purpose with
a union-like cast; pointer-typed locals copied from a global are not followed. Code under
`#ifdef __MWERKS__` is not seen.
A view cast stored into a local that the host build never reads (every reference is the left side of an assignment or sits under a cast to void: the
view macros IV_BSS / CB4_* / EPILOG_STR_* whose host arm names the separate objects) is not a view (`dead_views`, r820: 8 PAL rows and the USA interview rows).

Usage (run from the decomp root, system python3 with python3-clang):
  python3 tools/portable/overlay_audit.py [FILE.c ...] [--only SUBSTR] [--jobs N] [--json OUT]
      (--only: the rows whose file contains SUBSTR, the whole tree is parsed; FILE.c: exactly those files are the views compared)
      [--md OUT] [--raw OUT.pickle] [--load RAW.pickle] [--rev REV] [--port PORT_ROOT]
`--rev REV` reads the named files and the whole include/ tree from git revision REV (a historic
defect, e.g. `--rev ed783c3b~1 src/rel/main_rel/ord_tbl.c src/rel/main_rel/coli.c ...`); the files
listed are all the views compared. Exit status is 0.
"""
import collections
import ctypes
import json
import multiprocessing
import os
import pickle
import re
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import _clang  # noqa: E402
import _only  # noqa: E402
import portflags  # noqa: E402

ci, K, ROOT = _clang.ci, _clang.K, _clang.ROOT
TK = ci.TypeKind
lib = ci.conf.lib
lib.clang_Cursor_Evaluate.argtypes = [ci.Cursor]
lib.clang_Cursor_Evaluate.restype = ctypes.c_void_p
lib.clang_EvalResult_getKind.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsLongLong.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsLongLong.restype = ctypes.c_longlong
lib.clang_EvalResult_dispose.argtypes = [ctypes.c_void_p]

FILLER = re.compile(r"^(unk|pad|_pad|unused|fill|gap|reserved|dummy)", re.I)
BO = ci.BinaryOperator
lib.clang_getCursorUnaryOperatorKind.argtypes = [ci.Cursor]
UO_ADDR, UO_DEREF = 5, 6  # CXUnaryOperator_AddrOf / Deref


def unop(c):
    return lib.clang_getCursorUnaryOperatorKind(c) if c.kind == K.UNARY_OPERATOR else 0
REV_TMP = []


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


def const(c):
    r = lib.clang_Cursor_Evaluate(c)
    if not r:
        return None
    try:
        return lib.clang_EvalResult_getAsLongLong(r) if lib.clang_EvalResult_getKind(r) == 1 else None
    finally:
        lib.clang_EvalResult_dispose(r)


def strip(c):
    while c is not None:
        kids = list(c.get_children())
        if c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR) and kids:
            c = kids[-1]
        else:
            return c
    return c


def where(c):
    loc = c.location
    return (loc.file.name if loc.file else "?", loc.line, loc.column)


def _real(f):
    r = _clang.rel(f)
    if r:
        return r
    for tmp in REV_TMP:
        try:
            return str(Path(f).resolve().relative_to(tmp))
        except ValueError:
            pass
    return f


class Extractor:
    """Views of one translation unit under one ABI."""

    def __init__(self, tu, main):
        self.tu, self.main = tu, main
        self.views = {}      # (sym, file, line, col, kind) -> dict
        self.defs = {}       # sym -> size of its definition (complete types only)
        self.layouts = {}
        self.used = set()    # globals the file's own code names (an unused extern is no view)
        self.dead = set()    # hashes of the casts stored into a local the host never reads (dead_views)

    def layout(self, t):
        """(tid, name, size, leaves) of a record or array-of-record type, else None."""
        t = t.get_canonical()
        count = 1
        while t.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            if t.kind == TK.INCOMPLETEARRAY:
                return None
            count *= max(t.element_count, 1)
            t = t.element_type.get_canonical()
        if t.kind != TK.RECORD:
            return None
        d = t.get_declaration()
        if d is None or t.get_size() <= 0:
            return None
        tid = "%s:%d:%s" % (_real(d.location.file.name) if d.location.file else "?", d.location.line, d.spelling)
        key = (tid, count)
        if key not in self.layouts:
            out = []
            for k in range(min(count, 8)):
                self.flatten(t, k * t.get_size(), "[%d]" % k if count > 1 else "", out, 0)
            self.layouts[key] = (tid, d.spelling or "?", t.get_size() * count, out)
        return self.layouts[key]

    def flatten(self, t, base, path, out, depth):
        if depth > 8:
            return
        for f in t.get_fields():
            if f.is_bitfield():
                continue
            ft = f.type.get_canonical()
            off = base + f.get_field_offsetof() // 8
            name = (path + "." + f.spelling if path else f.spelling) if f.spelling else path
            n, et = 1, ft
            while et.kind == TK.CONSTANTARRAY:
                n *= max(et.element_count, 1)
                et = et.element_type.get_canonical()
            if et.kind == TK.RECORD and n == 1:
                self.flatten(et, off, name, out, depth + 1)
            elif et.kind == TK.RECORD:
                out.append((off, ft.get_size(), name + "[]"))
            elif ft.kind == TK.CONSTANTARRAY and et.get_size() == 1 and FILLER.match(f.spelling or ""):
                continue
            elif ft.get_size() > 0:
                out.append((off, ft.get_size(), name))

    def add(self, c, var, off, kind, t):
        lay = self.layout(t)
        if lay is None:
            return
        if var.linkage == ci.LinkageKind.EXTERNAL:
            sym = var.spelling
        elif var.linkage == ci.LinkageKind.INTERNAL and var.semantic_parent.kind == K.TRANSLATION_UNIT:
            sym = "%s@%s" % (var.spelling, self.main)
        else:
            return
        key = (sym, *where(c), kind)
        self.views[key] = dict(sym=sym, file=_real(key[1]), line=key[2], tid=lay[0], tname=lay[1], off=off,
                               size=lay[2], leaves=lay[3], kind=kind)

    def declared(self, v):
        t = v.type.get_canonical()
        if t.kind == TK.POINTER:
            self.add(v, v, 0, "ptr-decl", t.get_pointee())
            return
        lay = self.layout(v.type)
        if lay is None:
            return
        isdef = v.is_definition() and v.storage_class != ci.StorageClass.EXTERN
        self.add(v, v, 0, "obj-def" if isdef else "obj-decl", v.type)
        if isdef:
            sym = v.spelling if v.linkage == ci.LinkageKind.EXTERNAL else "%s@%s" % (v.spelling, self.main)
            self.defs[sym] = lay[2]

    def lvalue(self, e):
        """(var, offset, kind) of the storage an lvalue expression names, or None."""
        e = strip(e)
        if e is None:
            return None
        if e.kind == K.DECL_REF_EXPR:
            r = e.referenced
            if r is not None and r.kind == K.VAR_DECL and r.linkage != ci.LinkageKind.NO_LINKAGE:
                return r, 0, "obj"
            return None
        if e.kind == K.MEMBER_REF_EXPR:
            kids = list(e.get_children())
            ref = e.referenced
            if not kids or ref is None or ref.kind != K.FIELD_DECL:
                return None
            fo = ref.get_field_offsetof() // 8
            if kids[0].type.get_canonical().kind == TK.POINTER:
                a = self.addr(kids[0])
                return (a[0], a[1] + fo, a[2]) if a else None
            b = self.lvalue(kids[0])
            return (b[0], b[1] + fo, b[2]) if b else None
        if e.kind == K.ARRAY_SUBSCRIPT_EXPR:
            kids = list(e.get_children())
            i = const(kids[1]) if len(kids) == 2 else None
            a = self.addr(kids[0]) if i is not None else None
            return (a[0], a[1] + i * e.type.get_size(), a[2]) if a else None
        if unop(e) == UO_DEREF:
            return self.addr(list(e.get_children())[0])
        return None

    def addr(self, e):
        """(var, byte offset, kind) the pointer value of `e` points at; kind obj (the variable's own
        storage) or ptr (the block a pointer variable points to)."""
        e = strip(e)
        if e is None:
            return None
        if e.kind == K.DECL_REF_EXPR:
            r = e.referenced
            if r is None or r.kind != K.VAR_DECL or r.linkage == ci.LinkageKind.NO_LINKAGE:
                return None
            t = r.type.get_canonical()
            if t.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.RECORD):
                return r, 0, "obj"
            return (r, 0, "ptr") if t.kind == TK.POINTER else None
        if unop(e) == UO_ADDR:
            return self.lvalue(list(e.get_children())[0])
        if e.kind in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
            lv = self.lvalue(e)
            return lv if lv and e.type.get_canonical().kind in (TK.CONSTANTARRAY, TK.RECORD) else None
        if e.kind == K.BINARY_OPERATOR and e.binary_operator in (BO.Add, BO.Sub):
            kids = list(e.get_children())
            if len(kids) != 2:
                return None
            a, n = self.addr(kids[0]), const(kids[1])
            if a is None or n is None:
                return None
            pt = kids[0].type.get_canonical()
            sz = pt.get_pointee().get_size() if pt.kind == TK.POINTER else 1
            sz = sz if sz > 0 else 1
            return a[0], a[1] + (n if e.binary_operator == BO.Add else -n) * sz, a[2]
        return None

    def member_addr(self, e):
        """(field cursor, byte offset) when `e` is the address of a byte-array member (`s->data`,
        `&s->data[4]`, `s->data + 4`): a slot of a record that a cast then views as a larger record."""
        e = strip(e)
        if e is None:
            return None
        if e.kind == K.MEMBER_REF_EXPR:
            ref = e.referenced
            if ref is not None and ref.kind == K.FIELD_DECL and ref.type.get_canonical().kind == TK.CONSTANTARRAY:
                return ref, 0
            return None
        if unop(e) == UO_ADDR:
            sub = strip(list(e.get_children())[0])
            if sub is not None and sub.kind == K.ARRAY_SUBSCRIPT_EXPR:
                kids = list(sub.get_children())
                i = const(kids[1]) if len(kids) == 2 else None
                m = self.member_addr(kids[0]) if i is not None else None
                return (m[0], m[1] + i * sub.type.get_size()) if m else None
            return None
        if e.kind == K.BINARY_OPERATOR and e.binary_operator == BO.Add:
            kids = list(e.get_children())
            n = const(kids[1]) if len(kids) == 2 else None
            m = self.member_addr(kids[0]) if n is not None else None
            return (m[0], m[1] + n * max(kids[0].type.get_canonical().get_pointee().get_size(), 1)) if m else None
        return None

    def add_member(self, c, field, off, t):
        lay = self.layout(t)
        parent = field.semantic_parent
        if lay is None or parent is None:
            return
        sym = "%s.%s" % (parent.spelling or "?", field.spelling)
        key = (sym, *where(c), "member")
        self.views[key] = dict(sym=sym, file=_real(key[1]), line=key[2], tid=lay[0], tname=lay[1], off=off,
                               size=lay[2], leaves=lay[3], kind="member")
        # the slot runs to the end of the record: a host-only tail member (FONT_PACKET_HOST_TAIL) extends it
        self.defs[sym] = parent.type.get_size() - field.get_field_offsetof() // 8

    def dead_views(self, fn):
        """Casts `v = (T *)&g;` / `T *v = (T *)&g;` whose local `v` the host build never reads: every reference is the left side of an
        assignment or sits under a cast to void (a view macro whose host arm names the objects: interview.c IV_BSS, customize CB4_* and
        EPILOG_*; the view exists for MWCC only). Their hashes go to self.dead. r820: 8 PAL rows of that shape."""
        live, store = {}, {}

        def cast_of(e):
            while e is not None and e.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
                k = list(e.get_children())
                e = k[-1] if k else None
            return e if e is not None and e.kind == K.CSTYLE_CAST_EXPR else None

        def walk(n, parents):
            if n.kind == K.DECL_REF_EXPR:
                r = n.referenced
                if r is not None and r.kind == K.VAR_DECL and r.linkage == ci.LinkageKind.NO_LINKAGE and \
                        r.storage_class != ci.StorageClass.STATIC and r.type.get_canonical().kind == TK.POINTER:
                    i = len(parents) - 1
                    while i >= 0 and parents[i].kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
                        i -= 1
                    p = parents[i] if i >= 0 else None
                    pk = list(p.get_children()) if p is not None else []
                    if p is not None and p.kind == K.BINARY_OPERATOR and p.binary_operator == BO.Assign and len(pk) == 2 and \
                            strip(pk[0]) is not None and strip(pk[0]).hash == n.hash:
                        store.setdefault(r.hash, []).append(cast_of(pk[1]))
                        live.setdefault(r.hash, 0)
                    elif p is not None and p.kind == K.CSTYLE_CAST_EXPR and p.type.get_canonical().kind == TK.VOID:
                        live.setdefault(r.hash, 0)
                    else:
                        live[r.hash] = live.get(r.hash, 0) + 1
            elif n.kind == K.VAR_DECL and n.linkage == ci.LinkageKind.NO_LINKAGE and n.type.get_canonical().kind == TK.POINTER:
                init = [k for k in n.get_children() if k.kind != K.TYPE_REF]
                if init:
                    store.setdefault(n.hash, []).append(cast_of(init[-1]))
                live.setdefault(n.hash, 0)
            for k in n.get_children():
                walk(k, parents + [n])

        walk(fn, [])
        for h, casts in store.items():
            if live.get(h, 0) == 0:
                self.dead.update(e.hash for e in casts if e is not None)

    def visit(self, c):
        if c.kind == K.FUNCTION_DECL and c.is_definition():
            self.dead_views(c)
        if c.kind == K.DECL_REF_EXPR:
            r = c.referenced
            if r is not None and r.kind == K.VAR_DECL:
                self.used.add(r.spelling)
        if c.kind == K.CSTYLE_CAST_EXPR and c.hash not in self.dead:
            t = c.type.get_canonical()
            kids = list(c.get_children())
            if t.kind == TK.POINTER and kids and self.layout(t.get_pointee()) is not None:
                a = self.addr(kids[-1])
                if a is not None:
                    self.add(c, a[0], a[1], a[2], t.get_pointee())
                else:
                    m = self.member_addr(kids[-1])
                    if m is not None:
                        self.add_member(c, m[0], m[1], t.get_pointee())
        elif c.kind == K.VAR_DECL and c.storage_class == ci.StorageClass.EXTERN:
            self.declared(c)
        for k in c.get_children():
            self.visit(k)

    def run(self):
        for c in self.tu.cursor.get_children():
            f = c.location.file
            if c.kind == K.VAR_DECL and f is not None:
                self.declared(c)
            if f is not None and f.name == self.main and c.kind in (K.FUNCTION_DECL, K.VAR_DECL):
                self.visit(c)
        self.views = {k: v for k, v in self.views.items()
                      if v["kind"] not in ("obj-decl", "ptr-decl") or v["sym"].split("@")[0] in self.used}


def per_file(job):
    path, name, argsa, argsp = job
    idx = ci.Index.create()
    res = {}
    for abi, args in (("a64", argsa), ("ppc", argsp)):
        tu = idx.parse(path, args=args, options=0)
        ex = Extractor(tu, path)
        try:
            ex.run()
        except Exception as e:  # noqa: BLE001 - one odd construct must not drop the file
            return {"path": name, "error": "%s: %r" % (abi, e), "views": [], "defs": {}}
        res[abi] = ex
    views = []
    for key, a in res["a64"].views.items():
        p = res["ppc"].views.get(key)
        if p is not None:
            views.append(dict(a, unit=name, ppc=dict(off=p["off"], size=p["size"], leaves=p["leaves"])))
    defs = {s: (n, res["ppc"].defs.get(s)) for s, n in res["a64"].defs.items()}
    return {"path": name, "views": views, "defs": defs}


per_file = _clang.job_cached(per_file)


def overlaps(la, lb):
    """Pairs of leaves (abs_off, size, name) whose byte ranges intersect."""
    ia, ib = sorted(la), sorted(lb)
    out, j0 = [], 0
    for x in ia:
        while j0 < len(ib) and ib[j0][0] + ib[j0][1] <= x[0]:
            j0 += 1
        j = j0
        while j < len(ib) and ib[j][0] < x[0] + x[1]:
            out.append((x, ib[j]))
            j += 1
    return out


def abs_leaves(v, abi):
    """Leaves at absolute offsets; a leaf covering most of its view on PowerPC is an opaque word block
    (a rodata template read whole) that overlaps every member by construction: dropped on both ABIs."""
    p = v["ppc"]
    opaque = {n for _, s, n in p["leaves"] if s >= 16 and s * 5 >= p["size"] * 4}
    src = v if abi == "a64" else p
    return [(src["off"] + o, s, n) for o, s, n in src["leaves"] if n not in opaque]


def by_ppc(v):
    """{(PowerPC absolute offset, size): (LP64 absolute offset, name)} of the members both ABIs have."""
    host = {n: o for o, _, n in abs_leaves(v, "a64")}
    return {(o, sz): (host[n], n) for o, sz, n in abs_leaves(v, "ppc") if n in host}


def evaluate(results):
    by, defs = collections.defaultdict(dict), {}
    for r in results:
        for v in r["views"]:
            by[v["sym"]][(v["file"], v["line"], v["kind"], v["tid"], v["off"])] = v
        defs.update(r["defs"])
    findings = []
    for sym, vs in sorted(by.items()):
        views = list(vs.values())
        for i, a in enumerate(views):
            for b in views[i + 1:]:
                if (a["kind"].startswith("ptr")) != (b["kind"].startswith("ptr")):
                    continue   # a pointer variable's own storage is not the block it points at
                if a["tid"] == b["tid"]:   # one type at two offsets is a stride question, not an overlay
                    continue
                ppc_pairs = overlaps(abs_leaves(a, "ppc"), abs_leaves(b, "ppc"))
                on_ppc = {(x[2], y[2]) for x, y in ppc_pairs}
                # views that coincide on most of their bytes on PowerPC are two spellings of the same data
                # (a local copy of a record), the V-twin class of view_audit; an overlay is mostly disjoint
                shared = sum(min(x[0] + x[1], y[0] + y[1]) - max(x[0], y[0]) for x, y in ppc_pairs)
                small = min(sum(l[1] for l in abs_leaves(a, "ppc")), sum(l[1] for l in abs_leaves(b, "ppc")))
                if small and shared * 2 > small:
                    continue
                names_a = {n for _, _, n in a["ppc"]["leaves"]}
                names_b = {n for _, _, n in b["ppc"]["leaves"]}
                # a member that exists on the host only (host_tail_, host-only fields) is placed on purpose
                bad = [(x, y) for x, y in overlaps(abs_leaves(a, "a64"), abs_leaves(b, "a64"))
                       if (x[2], y[2]) not in on_ppc and x[2] in names_a and y[2] in names_b]
                if bad:
                    findings.append(dict(
                        check="O-overlap", sym=sym, file=a["file"], line=a["line"], other=f"{b['file']}:{b['line']}",
                        ident=(a["tname"], a["off"], b["tname"], b["off"], tuple((x[2], y[2]) for x, y in bad)),
                        msg="%s:%d %s@0x%X vs %s:%d %s@0x%X, %d member pair(s) overlap on LP64 only: %s" % (
                            a["file"], a["line"], a["tname"], a["off"], b["file"], b["line"], b["tname"], b["off"],
                            len(bad), "; ".join("%s.%s [0x%X+%d] x %s.%s [0x%X+%d]" % (
                                a["tname"], x[2], x[0], x[1], b["tname"], y[2], y[0], y[1]) for x, y in bad[:3]))))
        # O-shift: the same PowerPC byte, two LP64 places
        if not sym.endswith("_rodata_26F8") and "_rodata_" not in sym:
            for i, a in enumerate(views):
                for b in views[i + 1:]:
                    if (a["kind"].startswith("ptr")) != (b["kind"].startswith("ptr")) or a["tid"] == b["tid"]:
                        continue
                    pa, pb = by_ppc(a), by_ppc(b)
                    diff = [(k, pa[k], pb[k]) for k in pa.keys() & pb.keys() if pa[k][0] != pb[k][0]]
                    if diff:
                        diff.sort()
                        findings.append(dict(
                            check="O-shift", sym=sym, file=a["file"], line=a["line"], other=f"{b['file']}:{b['line']}",
                            ident=(a["tname"], a["off"], b["tname"], b["off"], tuple(k for k, _, _ in diff)),
                            msg="%s:%d %s vs %s:%d %s, %d member(s) at one PPC offset but two LP64 offsets: %s" % (
                                a["file"], a["line"], a["tname"], b["file"], b["line"], b["tname"], len(diff),
                                "; ".join("PPC 0x%X: %s@0x%X vs %s@0x%X" % (k[0], x[1], x[0], y[1], y[0]) for k, x, y in diff[:3]))))
        d = defs.get(sym)
        for v in views:
            if d is not None and d[1] is not None and v["kind"] not in ("obj-def", "ptr", "ptr-decl"):
                if v["off"] + v["size"] > d[0] and v["ppc"]["off"] + v["ppc"]["size"] <= d[1]:
                    findings.append(dict(
                        check="O-size", sym=sym, file=v["file"], line=v["line"], other="",
                        ident=(v["file"], v["tname"], v["off"]),
                        msg="%s view %s@0x%X ends at 0x%X on LP64, the definition is 0x%X (PPC: view ends 0x%X, "
                            "definition 0x%X)" % (v["kind"], v["tname"], v["off"], v["off"] + v["size"], d[0],
                                                  v["ppc"]["off"] + v["ppc"]["size"], d[1])))
        decls = [v for v in views if v["kind"] == "obj-decl" and v["off"] == 0]
        for i, a in enumerate(decls):
            for b in decls[i + 1:]:
                if a["ppc"]["size"] == b["ppc"]["size"] and a["size"] != b["size"]:
                    findings.append(dict(
                        check="O-decl", sym=sym, file=a["file"], line=a["line"], other=f"{b['file']}:{b['line']}",
                        ident=tuple(sorted((a["tname"], b["tname"]))),
                        msg="%s declares %s (LP64 0x%X), %s:%d declares %s (LP64 0x%X); PPC sizes equal 0x%X" % (
                            a["file"], a["tname"], a["size"], b["file"], b["line"], b["tname"], b["size"],
                            a["ppc"]["size"])))
    groups = {}
    for f in findings:
        k = (f["check"], f["sym"], f["ident"])
        if k in groups:
            groups[k]["sites"] += 1
        else:
            groups[k] = dict(f, sites=1)
    out = list(groups.values())
    for f in out:
        del f["ident"]
    for f in out:
        if f["sites"] > 1:
            f["msg"] += " (%d sites)" % f["sites"]
    return out


def main():
    port = Path(opt("--port") or os.environ.get("FZGX_PORT") or ROOT / ".fzgx/portable/port")
    rev = opt("--rev")
    valued = {"--raw", "--load", "--only", "--jobs", "--json", "--md", "--rev", "--port"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    root, tmp = ROOT, None
    if rev:
        tmp = Path(tempfile.mkdtemp(prefix="overlay_rev_")).resolve()
        REV_TMP.append(tmp)
        subprocess.run("git archive %s include | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=ROOT)
        root = tmp
    common = portflags.clang_front(port) + ["-I", str(root / "include"), "-I", str(port / "build/probe/include"), *portflags.version_defines("GFZE01"), "-ferror-limit=0", "-w"]
    # --only narrows the rows, not the parse: a view is compared with the other definitions of its object, which are in other files (r790);
    # the FILE.c arguments stay the set of views compared (`--rev` on a historic defect)
    files = explicit or _clang.source_files(_only.read_all(sys.argv), data=True)
    jobs = []
    for f in files:
        real = ROOT / f
        if rev:
            r = subprocess.run(["git", "show", "%s:%s" % (rev, f)], capture_output=True, cwd=ROOT)
            if r.returncode:
                continue
            real = tmp / f
            real.parent.mkdir(parents=True, exist_ok=True)
            real.write_bytes(r.stdout)
        if real.exists():
            inc = ["-I", str(real.parent)]
            jobs.append((str(real), f, ["--target=aarch64-none-elf"] + common + inc,
                         ["--target=powerpc-none-eabi"] + common + inc))
    if opt("--load"):
        jobs = []
    njobs = int(opt("--jobs", os.cpu_count() or 1))
    if njobs <= 1 or len(jobs) <= 1:
        it, pool = map(per_file, jobs), None
    else:
        pool = multiprocessing.get_context("fork").Pool(njobs)
        it = pool.imap(per_file, jobs, chunksize=2)
    results = pickle.loads(Path(opt("--load")).read_bytes()) if opt("--load") else []
    try:
        for n, r in enumerate(it, 1):
            if n % 250 == 0:
                print(f"{n}/{len(jobs)} files", file=sys.stderr)
            if r.get("error"):
                print(f"extract error {r['path']}: {r['error']}", file=sys.stderr)
            results.append(r)
    finally:
        if pool is not None:
            pool.close()
            pool.join()
    if opt("--raw"):
        Path(opt("--raw")).write_bytes(pickle.dumps(results))
    findings = sorted(evaluate(results), key=lambda f: (f["check"], f["sym"], f["file"], f["line"]))
    if opt("--only") and not explicit:
        findings = [f for f in findings if _only.keep(opt("--only"), f["file"])]
    by = collections.Counter(f["check"] for f in findings)
    lines = ["# overlay_audit", "", f"{len(findings)} finding(s): " + ", ".join(f"{c} {n}" for c, n in sorted(by.items())), ""]
    lines += [f"- [{f['check']}] {f['sym']}: {f['msg']}" for f in findings]
    text = "\n".join(lines) + "\n"
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(findings, indent=1))
    if opt("--md"):
        Path(opt("--md")).write_text(text)
    print(text if len(findings) <= 60 else "\n".join(lines[:3]) + "\n... (see --md/--json)")


if __name__ == "__main__":
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__)
        sys.exit(0)
    main()
