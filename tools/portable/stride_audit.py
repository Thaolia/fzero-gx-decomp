#!/usr/bin/env python3
"""Audit stride: a PowerPC record size written as a literal where the host record is larger.

A record that holds pointers is smaller on PowerPC (ILP32) than on the port's LP64 target. Retail code
addresses arrays of such records with the PowerPC size as a number: `base + i * 0x1248`, `off += 0x1248`,
`alloc(heap, 0xA20)`, `memset(p, 0, 0x58)`, `u8 pad[0x11F8]`. On the host the record is bigger, so the
literal walks into the next record, the allocation is too small, and the data unit is too short
(M-106 lg.c / lbl_80199670, M-097 ord_tbl nodes, the 0xA20 static display sets of a1646b47, FontDrawPacket 0x58,
CustomizeMachineSlot, Rob objects, CarPanel). lp64_audit's C-infer only sees allocations that reach a typed callee;
this tool starts from the literal.

  1. Every struct/union of the tree (src + include) is parsed for aarch64 and for powerpc32 (the retail layout);
     those whose sizes differ form the table, keyed by the PowerPC size. A byte-array member whose size equals
     such a type's PowerPC size (`u8 data_50[0x11F8]` holding an LGFFData) makes its struct a derived container
     of that size (0x1248 for the lg.c entry).
  2. In the aarch64 parse (so `#if FZGX_RETAIL_LAYOUT` branches are the host ones) constant operands are matched
     against k * size (k = 1..8; k > 1 needs size >= 0x20):
       R-stride  `x * C`, `x / C`, `x % C`, `x += C`, `x -= C`, `ptr + C` / `ptr - C` (the last needs strong evidence, or a weaker one from 0x100);
       R-alloc   a constant argument of an allocator / memset / memcpy / DC* call (other calls are not looked at; `--alloc NAME` adds an allocator);
       R-buffer  a u8/u16/u32 array (variable, member, data unit) whose byte size is k * size.
     Constant operands that contain `sizeof` are skipped (the author already used the host size).
     R-elem    a record type stepped by element (`p[i]`, `p++`, `p + n`, `p -= n`) whose PowerPC size is also the size of
               a record that is larger on the host (the smaller one walks into its neighbour; M-092 `Racer` 0x628 over `CarBody` 0x640; the machine-body
               array of car.c, whose partial views must never be an array element with another sizeof than the
               canonical type: retail strides can only agree through equal PowerPC sizes). Evidence: direct = the
               two types share 3 or more named members at the same retail offset; strong = the function names the
               other type; weak (`--all`) = same retail size only. The report names the sibling types and sizes.
  3. Evidence: direct = the candidate type is the type of the expression, its operands or its enclosing cast /
     assignment / pointer sum (for a buffer: a cast to it reaches the buffer's name somewhere in the scanned files);
     strong = named elsewhere in the same function; medium = the name occurs in the file text; rare = a value of
     0x400 or more that at most three record sizes explain; weak = size match only. Shown by default: direct; strong
     from 0x40; medium from 0x100; rare from 0x400 (stride and alloc); `--all` shows everything.
     Candidates are printed when ambiguous.

  python3 tools/portable/stride_audit.py [--only SUBSTR] [--all] [--first-reader] [--jobs N] [--alloc NAME ...]
        [--file OLD.c=REL.c ...] [--json OUT.json] [--md OUT.md] [FILE.c ...]
Both phases are cached per file (scan cache), so a rerun after a small change parses only the files that include what changed.
The declarations of a header are those of every file that includes it: a record that only some of the includers declare, under
their own macros (`Obj_3_bss_7EBA4_Target` of customize.h: the row `fn_3_368C 5736`, rare), counts. `--first-reader` takes a
header's declarations from the first file (in file order) that includes it, as a single worker would read them (what
`--jobs 1` used to give): that record is then seen only when that file declares it, and a TU added before it can change the rows.
Neither depends on --jobs (a header was read by the first file of each worker: the rows did).
`--file OLD.c=REL.c` audits an old revision (`git show <fix>~1:path > OLD.c`) instead of the tree: only those files
are scanned, REL.c names them in the report. `--only SUBSTR` and explicit paths narrow the rows to those files (an explicit path also reports every row of `include/`, which belongs to no .c); the scan is the whole tree
(r790: the sizes of the other files' records and their casts are evidence).
Known false positives: a literal that happens to equal a record size but is a field offset or a count of another
object (medium evidence); a retail-only constant under `#ifdef __MWERKS__` is not seen (host branch parsed).
Exit status is 0.
"""
import ctypes
import hashlib
import json
import os
import pickle
import re
import sys
import zlib
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import _clang as C  # noqa: E402
import _only  # noqa: E402

ci, K = C.ci, C.K
ROOT = C.ROOT
sys.setrecursionlimit(20000)

lib = ci.conf.lib
lib.clang_Cursor_Evaluate.argtypes = [ci.Cursor]
lib.clang_Cursor_Evaluate.restype = ctypes.c_void_p
lib.clang_EvalResult_getKind.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsLongLong.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsLongLong.restype = ctypes.c_longlong
lib.clang_EvalResult_dispose.argtypes = [ctypes.c_void_p]

PPC_ARGS = C.ppc_args()
ALLOC_RE = re.compile(r"alloc|memset|memcpy|memmove|memclr|bzero|DCFlush|DCInvalidate|DCStore|DCZero|"
                      r"Zero|Fill|Clear|Copy", re.I)
ALLOC_NAMES = {"fn_1_4630", "fn_1_548AC"}
INTEGRAL = {ci.TypeKind.CHAR_U, ci.TypeKind.UCHAR, ci.TypeKind.CHAR_S, ci.TypeKind.SCHAR, ci.TypeKind.USHORT,
            ci.TypeKind.SHORT, ci.TypeKind.UINT, ci.TypeKind.INT, ci.TypeKind.ULONG, ci.TypeKind.LONG}
WATCHED_OPS = {"Mul", "Div", "Rem", "Add", "Sub", "AddAssign", "SubAssign"}
# operand kinds that can be constant expressions (a member read or a call never is)
CONST_KINDS = {K.INTEGER_LITERAL, K.BINARY_OPERATOR, K.UNARY_OPERATOR, K.CSTYLE_CAST_EXPR, K.CXX_UNARY_EXPR,
               K.DECL_REF_EXPR, K.CONDITIONAL_OPERATOR}
GENERIC = {"data", "value", "buffer", "bytes", "words", "state", "entry", "entries", "table", "work"}
RANK = {"direct": 4, "strong": 3, "medium": 2, "rare": 1, "weak": 0}
MIN_SIZE = 8
KMAX = 8
ELEM_MIN = 0x100  # R-elem: smaller records are too common (a same-size coincidence says nothing)
ELEM = set()      # record keys whose PowerPC size is shared with a record of another host size, set before phase 2 forks


EXTRA_DIRS = []
FIRST_READER = "--first-reader" in sys.argv     # take a header's declarations from the first file that includes it (merge_types)


_RELX = {}


def relx(path):
    """Tree-relative path; copies of old revisions outside the tree keep their absolute path."""
    if path not in _RELX:
        r = C.rel(path)
        if r is None and any(str(Path(path).resolve()).startswith(d) for d in EXTRA_DIRS):
            r = str(Path(path).resolve())
        _RELX[path] = r
    return _RELX[path]


def cvalue(c):
    """Integer value of a constant expression, or None."""
    r = lib.clang_Cursor_Evaluate(c)
    if not r:
        return None
    try:
        return lib.clang_EvalResult_getAsLongLong(r) if lib.clang_EvalResult_getKind(r) == 1 else None
    finally:
        lib.clang_EvalResult_dispose(r)


def key_of(decl):
    f = decl.location.file
    rf = relx(f.name) if f else None
    if rf is None:
        return None
    usr = decl.get_usr()
    return f"{rf}|{usr or decl.location.line}"


def rec_key(t):
    t = t.get_canonical()
    while t.kind in (ci.TypeKind.POINTER, ci.TypeKind.CONSTANTARRAY, ci.TypeKind.INCOMPLETEARRAY):
        t = t.get_pointee() if t.kind == ci.TypeKind.POINTER else t.element_type
        t = t.get_canonical()
    if t.kind == ci.TypeKind.RECORD:
        return key_of(t.get_declaration())
    return None


def has_sizeof(c):
    if c.kind == K.CXX_UNARY_EXPR:
        toks = [t.spelling for t in c.get_tokens()]
        if toks and toks[0] in ("sizeof", "_Alignof", "__alignof__"):
            return True
    return any(has_sizeof(k) for k in c.get_children())


def array_bytes(t):
    """(bytes, elem_size) of a constant array of integers, else None. Multi-dimensional: total."""
    t = t.get_canonical()
    if t.kind != ci.TypeKind.CONSTANTARRAY:
        return None
    n, e = t.element_count, t.element_type.get_canonical()
    while e.kind == ci.TypeKind.CONSTANTARRAY:
        n *= e.element_count
        e = e.element_type.get_canonical()
    if e.kind not in INTEGRAL:
        return None
    return n * e.get_size(), e.get_size()


def callee_name(c):
    for k in c.get_children():
        kk = C.strip(k)
        if kk is not None and kk.kind == K.DECL_REF_EXPR:
            return kk.spelling
        return k.spelling or None
    return None


def types_file(tu, path):
    """Worker, phase 1 (bodies skipped): record sizes on both targets and byte-array members (powerpc).

    A pure function of the translation unit, so that it can be cached per file (`C.scan(cache=True)`) and does not depend on
    the number of workers: every declaration of every header is reported, and `claim_lp` / `claim_ppc` list the headers that
    this file reads, for `merge_types` (it used to be only the headers this worker process had not read before, `_DONE`: a header
    that declares a record only under the macros of some of the files that include it gave another table, and so other rows,
    with the number of workers). The result is compressed: the declarations of a header are in the result of every file that
    includes it, and the scan cache holds them all at once."""
    idx = C._worker["index"]
    try:
        pt = idx.parse(path, args=PPC_ARGS, options=ci.TranslationUnit.PARSE_SKIP_FUNCTION_BODIES)
    except Exception:
        pt = None
    lp, nlist, ppc, fields, members = {}, [], {}, defaultdict(list), {}
    claim_lp, claim_ppc = set(), set()
    mainrel = relx(path) or path
    for d in tu.cursor.get_children():
        f = d.location.file
        rf = relx(f.name) if f else None
        if rf is None:
            continue
        claim_lp.add(rf)
        if d.kind == K.TYPEDEF_DECL:
            u = d.underlying_typedef_type.get_canonical()
            if u.kind == ci.TypeKind.RECORD:
                rk = key_of(u.get_declaration())
                if rk:
                    nlist.append((rf, rk, d.spelling))
        elif d.kind in (K.STRUCT_DECL, K.UNION_DECL) and d.is_definition():
            rk = key_of(d)
            if rk:
                lp[rk] = (d.type.get_size(), d.spelling or "", rf, d.location.line)
    if pt is not None:
        for d in pt.cursor.get_children():
            f = d.location.file
            rf = relx(f.name) if f else None
            if rf is None or d.kind not in (K.STRUCT_DECL, K.UNION_DECL):
                continue
            claim_ppc.add(rf)
            if not d.is_definition():
                continue
            rk = key_of(d)
            if not rk:
                continue
            ppc[rk] = d.type.get_size()
            for fd in d.get_children():
                if fd.kind == K.FIELD_DECL:
                    ab = array_bytes(fd.type)
                    if ab:
                        fields[rk].append((fd.spelling, fd.get_field_offsetof() // 8, ab[0], ab[1]))
                    if ppc[rk] >= ELEM_MIN and fd.spelling and not fd.spelling.startswith(("pad", "unused", "_")):
                        members.setdefault(rk, []).append((fd.spelling, fd.get_field_offsetof() // 8))
    return zlib.compress(pickle.dumps(
        {"main": mainrel, "lp": lp, "ppc": ppc, "nlist": nlist, "fields": dict(fields), "members": members,
         "claim_lp": sorted(claim_lp - {mainrel}), "claim_ppc": sorted(claim_ppc - {mainrel})}, pickle.HIGHEST_PROTOCOL), 6)


def merge_types(blobs):
    """The type tables of phase 1 from the per-file results (decompressed one at a time). By default every file's declarations
    count, in file order (the first one to declare a record gives its size). With `--first-reader` the declarations of a header
    come from the first file that reads it only, those of a file itself always: the table a single worker made."""
    seen_lp, seen_ppc = set(), set()
    for blob in blobs:
        r = pickle.loads(zlib.decompress(blob))
        main = r["main"]
        if not FIRST_READER:
            take_lp = take_ppc = None
        else:
            take_lp = {rf for rf in r["claim_lp"] if rf not in seen_lp} | {main}
            take_ppc = {rf for rf in r["claim_ppc"] if rf not in seen_ppc} | {main}
            seen_lp.update(r["claim_lp"])
            seen_ppc.update(r["claim_ppc"])
        names = {}
        for rf, rk, n in r["nlist"]:
            if take_lp is None or rf in take_lp:
                names.setdefault(rk, set()).add(n)
        yield {"lp": {k: v for k, v in r["lp"].items() if take_lp is None or v[2] in take_lp},
               "ppc": {k: v for k, v in r["ppc"].items() if take_ppc is None or k.split("|", 1)[0] in take_ppc},
               "names": names,
               "fields": {k: v for k, v in r["fields"].items() if take_ppc is None or k.split("|", 1)[0] in take_ppc},
               "members": {k: v for k, v in r["members"].items() if take_ppc is None or k.split("|", 1)[0] in take_ppc}}


VALUES = set()  # every k * size of the type table, set before phase 2 forks its workers


def sites_file(tu, path):
    """Worker, phase 2 (aarch64, bodies parsed): constant operands equal to a table value. A pure function of the file given
    VALUES, ELEM and ALLOC_NAMES (the `salt` of its cache): `hdrs` lists the headers whose arrays were looked at, `merge_sites`
    keeps those of the first file that reads a header."""
    sites, casts, objs, elems, hdrs = [], [], [], [], set()
    mainrel = relx(path) or path
    walk_top(tu.cursor, mainrel, sites, casts, objs, elems, hdrs)
    return {"main": mainrel, "sites": sites, "casts": casts, "objs": objs, "elems": elems, "hdrs": sorted(hdrs)}


def merge_sites(res):
    """`res` of phase 2 with the sites of each header (R-buffer: an array of the header) taken from the first file that reads the
    header, as one worker would have; the other sites are the file's own."""
    seen = set()
    for r in res:
        take = {rf for rf in r["hdrs"] if rf not in seen} | {r["main"]}
        seen.update(r["hdrs"])
        if FIRST_READER:
            r["sites"] = [s for s in r["sites"] if s["file"] in take]
    return res


def mentions(fn):
    """Record keys named anywhere in a function (types of every node, casts, members, locals)."""
    out = set()
    stack = [fn]
    while stack:
        c = stack.pop()
        try:
            k = rec_key(c.type)
        except Exception:
            k = None
        if k:
            out.add(k)
        stack.extend(c.get_children())
    return out


def walk_top(top, mainrel, sites, casts, objs, elems, hdrs):
    for d in top.get_children():
        f = d.location.file
        if f is None:
            continue
        rf = relx(f.name)
        if rf is None:
            continue
        if rf != mainrel:
            hdrs.add(rf)
        if d.kind == K.FIELD_DECL or d.kind == K.VAR_DECL and d.storage_class != ci.StorageClass.EXTERN:
            note_array(d, rf, "", sites, objs)
        elif d.kind in (K.STRUCT_DECL, K.UNION_DECL) and d.is_definition():
            for fd in d.get_children():
                if fd.kind == K.FIELD_DECL:
                    note_array(fd, rf, d.spelling or "", sites, objs)
        elif d.kind == K.FUNCTION_DECL and d.is_definition() and rf == mainrel:
            walk_fn(d, rf, sites, casts, elems)
        if d.kind in (K.VAR_DECL,) and rf == mainrel:
            t = rec_key(d.type)
            if t:
                objs.append((d.spelling, t))


def note_array(d, rf, owner, sites, objs):
    ab = array_bytes(d.type)
    if not ab or ab[0] not in VALUES:
        return
    loc = d.location
    sites.append({"cls": "R-buffer", "file": rf, "line": loc.line, "col": loc.column, "value": ab[0],
                  "name": d.spelling, "owner": owner, "fn": "", "elem": ab[1], "fkey": None})


def operand_info(c):
    c = C.strip(c)
    v = cvalue(c)
    return c, v


def near_keys(c, chain):
    """Record keys of the expression itself, its operands and the enclosing expressions (cast target,
    assignment target, the pointer a stride is added to): what the value is used as."""
    out = set()

    def add(n):
        try:
            k = rec_key(n.type)
        except Exception:
            k = None
        if k:
            out.add(k)

    add(c)
    for ch in c.get_children():
        add(ch)
    hops = 0
    while chain is not None and hops < 6:
        a, chain = chain
        if not (a.kind.is_expression() or a.kind in (K.VAR_DECL, K.PARM_DECL)):
            break
        add(a)
        for ch in a.get_children():
            add(ch)
        hops += 1
    return sorted(out)


def elem_key(t):
    """Record key of what a pointer or array type points to, when that is a record of a PowerPC-size family (ELEM)."""
    try:
        t = t.get_canonical()
        if t.kind == ci.TypeKind.POINTER:
            t = t.get_pointee().get_canonical()
        elif t.kind in (ci.TypeKind.CONSTANTARRAY, ci.TypeKind.INCOMPLETEARRAY):
            t = t.element_type.get_canonical()
        else:
            return None
        if t.kind != ci.TypeKind.RECORD:
            return None
        k = key_of(t.get_declaration())
    except Exception:
        return None
    return k if k in ELEM else None


def walk_fn(fn, rf, sites, casts, elems):
    raw = []
    elem_raw = []
    stack = [(fn, None)]
    while stack:
        c, up = stack.pop()
        par = up
        k = c.kind
        if k == K.BINARY_OPERATOR or k == K.COMPOUND_ASSIGNMENT_OPERATOR:
            ops = list(c.get_children())
            if len(ops) == 2:
                op = c.binary_operator.name
                a, b = C.strip(ops[0]), C.strip(ops[1])
                if ELEM and op in ("Add", "Sub", "AddAssign", "SubAssign"):
                    ek = elem_key(a.type) or elem_key(b.type)
                    if ek:
                        elem_raw.append((ek, "step", c))
                if op in WATCHED_OPS:
                    va = cvalue(a) if a.kind in CONST_KINDS else None
                    vb = cvalue(b) if b.kind in CONST_KINDS else None
                    if op in ("AddAssign", "SubAssign"):
                        if vb is not None and not has_sizeof(b):
                            raw.append(("R-stride", c, vb, op, b, a, up))
                    elif vb is not None and va is None and not has_sizeof(b):
                        raw.append(("R-stride", c, vb, op, b, a, up))
                    elif va is not None and vb is None and op in ("Mul", "Add") and not has_sizeof(a):
                        raw.append(("R-stride", c, va, op, a, b, up))
        elif k == K.CALL_EXPR:
            name = callee_name(c)
            args = list(c.get_arguments())
            # size argument: (heap,) size of an allocator; (dst, fill|src, size) of memset/memcpy; (ptr, size) of DC*
            alloc = name in ALLOC_NAMES or bool(name and "alloc" in name.lower())
            for i, a in enumerate(args):
                if i > (1 if alloc else 2) or (i == 0 and not alloc):
                    continue
                aa = C.strip(a)
                v = cvalue(aa)
                if v is not None and not has_sizeof(aa):
                    raw.append(("R-alloc", c, v, name or "?", aa, None, up))
        elif k == K.ARRAY_SUBSCRIPT_EXPR and ELEM:
            ops = list(c.get_children())
            ek = elem_key(ops[0].type) if ops else None
            if ek:
                elem_raw.append((ek, "index", c))
        elif k == K.UNARY_OPERATOR and ELEM:
            ops = list(c.get_children())
            ek = elem_key(ops[0].type) if len(ops) == 1 else None
            if ek:
                toks = [t.spelling for t in c.get_tokens()]
                if toks and ("++" in (toks[0], toks[-1]) or "--" in (toks[0], toks[-1])):
                    elem_raw.append((ek, "step", c))
        elif k == K.CSTYLE_CAST_EXPR:
            tk = rec_key(c.type)
            if tk:
                names = set()
                for n in c.walk_preorder():
                    if n.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR) and n.spelling:
                        names.add(n.spelling)
                casts.append((tk, sorted(names)))
        for ch in c.get_children():
            stack.append((ch, (c, up)))
    raw = [r for r in raw if r[2] in VALUES]
    if elem_raw:
        em = sorted(mentions(fn))
        seen_e = set()
        for ek, kind, c in elem_raw:
            if (ek, c.location.line) in seen_e:
                continue
            seen_e.add((ek, c.location.line))
            elems.append({"key": ek, "kind": kind, "file": rf, "line": c.location.line, "fn": fn.spelling, "mset": em})
    if not raw:
        return
    mset = sorted(mentions(fn))
    for cls, c, v, op, operand, other, chain in raw:
        loc = c.location
        ptr = other is not None and other.type.get_canonical().kind in (ci.TypeKind.POINTER,)
        sites.append({"cls": cls, "file": rf, "line": loc.line, "col": loc.column, "value": v, "op": op,
                      "fn": fn.spelling, "ptr": bool(ptr), "mset": mset, "akeys": near_keys(c, chain), "name": "", "owner": "", "fkey": None})


def main():
    argv = sys.argv[1:]

    def opt(name):
        return argv[argv.index(name) + 1] if name in argv else None

    show_all = "--all" in argv
    for i, a in enumerate(argv):
        if a == "--alloc":
            ALLOC_NAMES.add(argv[i + 1])
    filemap = {}
    for i, a in enumerate(argv):
        if a == "--file":
            old, relname = argv[i + 1].split("=", 1)
            filemap[str(Path(old).resolve())] = relname
    skip = {"--only", "--json", "--md", "--jobs", "--alloc", "--file"}
    explicit = [a for j, a in enumerate(argv) if not a.startswith("--") and (j == 0 or argv[j - 1] not in skip)]
    only = opt("--only")
    explicit_abs = [str(Path(a).resolve()) for a in explicit]
    if filemap:
        files = list(filemap)
    else:
        # the record sizes and the casts that name a record come from the whole tree: `--only` and the explicit files narrow the rows, not the scan
        # (r790: car.c fn_1_83694 `car + 0x1fc` was a medium CarProgress row of a one-file run and no row of the whole tree)
        files = [str(ROOT / f) for f in C.source_files(_only.read_all(argv), data=True)]
        files += [f for f in explicit_abs if f not in files]
    EXTRA_DIRS.extend(str(Path(f).resolve().parent) + "/" for f in files if not Path(f).resolve().is_relative_to(ROOT))
    sizes, names, fields, members = {}, defaultdict(set), defaultdict(list), {}
    for r in merge_types(C.scan(files, types_file, options=ci.TranslationUnit.PARSE_SKIP_FUNCTION_BODIES, label="files (types)",
                                cache=True, salt=sorted(EXTRA_DIRS))):
        for k, (s, tag, rf, line) in r["lp"].items():
            sizes.setdefault(k, {"lp": s, "tag": tag, "file": rf, "line": line})
        for k, s in r["ppc"].items():
            sizes.setdefault(k, {"lp": None, "tag": "", "file": k.split("|")[0], "line": 0})["ppc"] = s
        for k, n in r["names"].items():
            names[k] |= n
        for k, fl in r["fields"].items():
            if k not in fields:
                fields[k] = fl
        for k, ml in r["members"].items():
            members.setdefault(k, ml)

    dnames = {}     # the name of a record: asked tens of millions of times below, a sort each time was a third of a warm run

    def dname(k):
        if k not in dnames:
            n = sorted(names.get(k, ()))
            dnames[k] = n[0] if n else (sizes.get(k, {}).get("tag") or k.split("|")[-1])
        return dnames[k]

    by_size = defaultdict(list)
    differing = {}
    for k, s in sizes.items():
        if s.get("ppc") and s.get("lp") and s["ppc"] != s["lp"] and s["ppc"] >= MIN_SIZE:
            differing[k] = s
            by_size[s["ppc"]].append((k, f"{dname(k)} (PPC {s['ppc']:#x}, host {s['lp']:#x})", None))
    for k, fl in fields.items():
        if k in differing or not sizes.get(k, {}).get("ppc"):
            continue
        for (fname, off, nbytes, _el) in fl:
            # the tail member of a record, as long as a differing type (M-106: LGFFData in the lg.c controller entry)
            if nbytes < 0x40 or off + nbytes != sizes[k]["ppc"]:
                continue
            for tk, ts in differing.items():
                if ts["ppc"] == nbytes and tk != k:
                    by_size[sizes[k]["ppc"]].append(
                        (k, f"{dname(k)} (PPC {sizes[k]['ppc']:#x}, holds {dname(tk)} in {fname})", (fname, tk)))
    for p_ in by_size:
        for kk in range(1, KMAX + 1):
            if kk == 1 and p_ >= 0x10 or kk > 1 and p_ >= 0x20:
                VALUES.add(p_ * kk)
    fam = defaultdict(list)   # PowerPC size -> records (R-elem: a family with more than one host size)
    for k, s_ in sizes.items():
        if s_.get("ppc") and s_.get("lp") and s_["ppc"] >= ELEM_MIN:
            fam[s_["ppc"]].append(k)
    for p_, ks in fam.items():
        if len({sizes[k]["lp"] for k in ks}) > 1:
            ELEM.update(ks)
    # sites_file reads what phase 1 computed: the table values, the record families and the allocators are part of its cache key
    pool_key = hashlib.sha1(repr((sorted(VALUES), sorted(ELEM), sorted(ALLOC_NAMES), sorted(EXTRA_DIRS))).encode()).hexdigest()
    res = merge_sites(list(C.scan(files, sites_file, label="files (sites)", cache=True, salt=pool_key)))
    cast_by_name = defaultdict(set)
    for r in res:
        for tk, ns in r["casts"]:
            for n in ns:
                cast_by_name[n].add(tk)
        for n, tk in r["objs"]:
            cast_by_name[n].add(tk)
    filetext = {}

    def text_of(rf):
        if rf not in filetext:
            p = ROOT / rf
            filetext[rf] = p.read_text(errors="replace") if p.exists() else ""
        return filetext[rf]

    wordsets = {}

    def words_of(rf):
        if rf not in wordsets:
            wordsets[rf] = set(re.findall(r"\w+", text_of(rf)))
        return wordsets[rf]

    findings, seen = [], set()
    by_value = {}           # value -> the records it can be k times of: a function of the value alone

    def candidates(v):
        cands = []
        for kk in range(1, KMAX + 1):
            if v % kk or v // kk not in by_size:
                continue
            p = v // kk
            if (kk > 1 and p < 0x20) or v < 0x10:
                continue
            for tk, desc, need in by_size[p]:
                if need and need[1] not in cast_by_name.get(need[0], ()):
                    continue  # a byte tail nothing casts to the type: a coincidence of sizes
                hs = sizes[tk]["lp"]
                if hs and hs != p and v % hs == 0 and v // hs <= KMAX:
                    continue  # the value is also a whole number of host records: already the host size
                cands.append((kk, tk, desc, dname(tk), "unnamed" in dname(tk)))
        return cands

    for r in res:
        for s in r["sites"]:
            v = s["value"]
            rfile = s["file"]
            # what no evidence can show: decided before the candidates are weighed
            op = s.get("op", "")
            if not show_all and s["cls"] == "R-alloc" and not (ALLOC_RE.search(op) or op in ALLOC_NAMES):
                continue    # any other call: its constant is a count, a flag, a coordinate...
            if v not in by_value:
                by_value[v] = candidates(v)
            cands = by_value[v]
            if not cands:
                continue
            ev, shown = "weak", []
            # what a value alone and a file alone decide, once for the site: a common size has thousands of candidates
            coincides = v & (v - 1) == 0 or v % 0x400 == 0       # power-of-two buffers coincide with sizes all the time
            few = v >= 0x400 and len(cands) <= 3 and not coincides   # a large value only a few record sizes explain
            words = words_of(rfile)
            buffer, akeys, mset = s["cls"] == "R-buffer", s.get("akeys", ()), s.get("mset", ())
            nm = s["name"] if buffer else ""
            by_name = cast_by_name.get(nm, ()) if buffer and len(nm) > 4 and nm not in GENERIC \
                and not nm.startswith(("fzgx_pool", "unk_", "pad_", "arr_")) else ()
            base = {"R-buffer": "direct"}.get(s["cls"], "direct" if v < 0x40 else "strong" if v < 0x100 else "medium" if v < 0x400 else "rare")
            least = 0 if show_all else RANK[base]                # a candidate below it never reaches a row
            top = 0
            for kk, tk, desc, dn, anon in cands:
                if buffer:
                    lvl = "direct" if tk in by_name else "weak"
                elif tk in akeys:
                    lvl = "direct"
                elif tk in mset:
                    lvl = "strong"
                else:
                    lvl = "weak"
                if lvl == "strong" and (coincides or anon):
                    lvl = "weak"  # anonymous types coincide with sizes all the time
                if lvl == "weak" and not anon:
                    if not coincides and dn in words:
                        lvl = "medium"
                    elif few:
                        lvl = "rare"
                rank = RANK[lvl]
                if rank >= least:
                    shown.append((lvl, kk, desc))
                if rank > top:
                    top, ev = rank, lvl
            # what is worth a look by default: direct always, a type named in the function from 0x40, a type named
            # in the file from 0x100 (stride/alloc only); --all adds the rest
            floor = base
            if s["cls"] == "R-stride" and s["op"] in ("Add", "Sub") and RANK[ev] < RANK["strong"] and not (
                    ev in ("medium", "rare") and v >= 0x100 and s["ptr"]):
                floor = "never"
            if s["cls"] == "R-alloc" and not (ALLOC_RE.search(s["op"]) or s["op"] in ALLOC_NAMES):
                floor = "never"  # --all (the others left above)
            if not show_all and (floor == "never" or RANK[ev] < RANK[floor]):
                continue
            shown = [x for x in shown if show_all or RANK[x[0]] >= RANK[floor]] or shown
            key = (rfile, s["line"], s["col"], s["cls"], v)
            if key in seen:
                continue
            seen.add(key)
            shown.sort(key=lambda x: (-RANK[x[0]], x[1]))
            src = text_of(rfile).split("\n")
            snip = src[s["line"] - 1].strip()[:110] if 0 < s["line"] <= len(src) else ""
            findings.append({"class": s["cls"], "src": snip, "file": None, "rawfile": rfile, "line": s["line"], "value": v,
                             "evidence": ev, "fn": s["fn"], "op": s.get("op", ""), "name": s["name"],
                             "owner": s["owner"],
                             "candidates": [f"{'' if kk == 1 else str(kk) + ' x '}{d} [{lvl}]"
                                            for lvl, kk, d in shown[:4]]})
    seen_e = set()
    for r in res:
        for e in sorted(r["elems"], key=lambda e: (e["file"], e["line"])):
            k = e["key"]
            ppc_size, host = sizes[k]["ppc"], sizes[k]["lp"]
            mine = {(n, o) for n, o in members.get(k, ())}
            sib = []
            for t in fam[ppc_size]:
                if sizes[t]["lp"] <= host:
                    continue    # only a type smaller on the host than a sibling of its retail size can walk into a neighbour
                shared = len(mine & {(n, o) for n, o in members.get(t, ())})
                lvl = "direct" if shared >= 3 else "strong" if t in e["mset"] else "weak"
                sib.append((lvl, t, shared))
            if not sib:
                continue
            sib.sort(key=lambda x: (-RANK[x[0]], -x[2]))
            ev = sib[0][0]
            if ev == "weak" and not show_all:
                continue
            key = (e["file"], e["fn"], k)   # one row per function and type, at its first site
            if key in seen_e:
                continue
            seen_e.add(key)
            src = text_of(e["file"]).split("\n")
            snip = src[e["line"] - 1].strip()[:110] if 0 < e["line"] <= len(src) else ""
            shown = [x for x in sib if x[0] == ev][:2]
            findings.append({"class": "R-elem", "src": snip, "file": None, "rawfile": e["file"], "line": e["line"],
                             "value": ppc_size, "evidence": ev, "fn": e["fn"], "op": e["kind"], "name": "", "owner": "",
                             "candidates": [f"{dname(k)} (host {host:#x}) stepped by element, retail {ppc_size:#x} like "
                                            f"{dname(t)} (host {sizes[t]['lp']:#x}) [{lv}, {sh} shared members]"
                                            for lv, t, sh in shown]})
    out = []
    explicit_rel = {C.rel(f) or f for f in explicit_abs}       # a regional unit reads as the `*_regional.c` it was cut from
    for f in findings:
        rawfile = f["rawfile"]
        if explicit and not filemap and not _only.listed(rawfile, explicit_rel) and str(ROOT / rawfile) not in explicit_abs:
            continue
        if filemap:
            if rawfile not in filemap:
                continue
            f["file"] = filemap[rawfile]
        else:
            if not explicit and not (rawfile.startswith("src/") or rawfile.startswith("include/")):
                continue
            f["file"] = rawfile
        if only and only not in f["file"]:
            continue
        out.append(f)
    out.sort(key=lambda f: (f["class"], f["file"], f["line"]))
    counts = defaultdict(lambda: defaultdict(int))
    for f in out:
        counts[f["class"]][f["evidence"]] += 1
        where = f"{f['file']}:{f['line']}"
        what = (f["fn"] and f"in {f['fn']}") or (f["owner"] and f"{f['owner']}.{f['name']}") or f["name"]
        extra = f" {f['op']}" if f["op"] else ""
        print(f"{where}: [{f['class']}] [{f['evidence']}] {f['value']:#x}{extra} {what}: " + "; ".join(f["candidates"]) + f"  | {f['src']}")
    for cls in ("R-stride", "R-alloc", "R-buffer", "R-elem"):
        n = sum(counts[cls].values())
        det = ", ".join(f"{e} {c}" for e, c in sorted(counts[cls].items()))
        print(f"{cls}: {n} finding(s)" + (f" ({det})" if det else ""))
    j = opt("--json")
    if j:
        Path(j).write_text(json.dumps(out, indent=1))
    m = opt("--md")
    if m:
        lines = ["# stride_audit", ""]
        for f in out:
            lines.append(f"- `{f['file']}:{f['line']}` **{f['class']}** ({f['evidence']}) `{f['value']:#x}` "
                         f"{f['fn'] or f['name']}: {'; '.join(f['candidates'])}")
        Path(m).write_text("\n".join(lines) + "\n")


if __name__ == "__main__":
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__)
        sys.exit(0)
    main()
