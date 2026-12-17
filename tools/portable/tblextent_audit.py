#!/usr/bin/env python3
"""A table cleared or filled by a loop over records that hold a pointer, in an object sized for the retail records (class 57, r830).

M-157 (r810): `fn_12_331A8(capacity, objects)` clears `capacity` SFHHandle records, each one 16 bytes on retail and 24 on the host (a pointer member).
Its only caller, `sfd_hds_b.c`, passed `(0x20, lbl_12_bss_7A50)` and `lbl_12_bss_7A50` is the 0x208-byte retail object: 32 x 24 = 0x300 bytes were
cleared, the 0x100 bytes past the object were the work area of the MPS player (its entry count and states went to 0), and the Sofdec create then found
no free entry and returned 0. Nothing static saw it: the caller declares the callee as `(s32, u8 *)` (no record type at the call site), the loop and the
record are in another file, and the object is a plain `u8[520]`. The symptom is far from the cause and depends on the link order.

What the audit reads (libclang, the port's AArch64 parse; the PowerPC parse of the one file that defines a walker, for the retail size of its record):
  walker    a function with an integer parameter N and a pointer-to-record parameter P (the record is wider on the host than on retail: it has a pointer
            or a `long`) whose body has a loop that mentions N in its init / condition / step and subscripts P (`P[i].m = 0`); or a function that passes
            its own parameters to a walker in the same positions (`sfh_ClearHn(objects, capacity)`): the walker set is closed under such calls
  call      `f(.., V, .., G, ..)` where f is a walker, V an integer literal / enumerator in the position of N and G a global object (`G`, `&G`, `(T *)G`)
            in the position of P. The call site's own prototype is never read (it may say `u8 *`): the record comes from the definition
  rule      V * sizeof(record) on the host against the size of G's definition (the largest definition or declaration of the name in the tree)
              R-table  high  host bytes > the object's bytes, and the retail bytes (V * the PowerPC size of the record) fit it: the object is sized for
                             the retail records and the host loop runs past it (M-157)
                       low   host bytes > the object's bytes and retail bytes too: the object is probably a dtk under-sized symbol (a neighbour
                             holds the rest on retail), the host adds its own overrun on top. Listed, not a proof
Not seen: a count that is not a literal (a variable, a `sizeof` expression, a field), a walker that advances a pointer (`*p++`, `p += k`) or calls
`memset(p, 0, n * sizeof(T))`, an object reached through a member or an index (`&G.m`, `&G[k]`, `G + k`), a walker reached through a function pointer,
a record whose host and retail sizes differ only by padding that the PowerPC parse does not reproduce.

  python3 tools/portable/tblextent_audit.py [FILE.c ...] [--only SUBSTR] [--scope SUBSTR[,SUBSTR]] [--jobs N] [--json OUT] [--all]
        [--no-scan-cache] [--regional]
  --scope   NARROW parse: only the files whose path holds one of the substrings (a witness over the files of a request; whole-tree rows may differ)
  --all     also the `low` rows (the default prints high only)
Witness: tblextent-M157 (`0d2b2535~1`: sfd_hds_b.c, sfh_main.c, data/lbl_12_bss_7A50.c).
"""
import ctypes
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
if __name__ == "__main__" and ("-h" in sys.argv[1:] or "--help" in sys.argv[1:]):
    print(__doc__)
    sys.exit(0)
sys.path.insert(0, str(HERE))

import _clang as C  # noqa: E402
import _only  # noqa: E402
from _clang import K, ci  # noqa: E402

TK = ci.TypeKind
sys.setrecursionlimit(20000)
INT_KINDS = {TK.CHAR_U, TK.UCHAR, TK.CHAR_S, TK.SCHAR, TK.USHORT, TK.SHORT, TK.UINT, TK.INT, TK.ULONG, TK.LONG, TK.ULONGLONG, TK.LONGLONG}
LOOPS = (K.FOR_STMT, K.WHILE_STMT, K.DO_STMT)
PPC_ARGS = C.ppc_args(C.ARGS)


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


def peel(c):
    """Parentheses, implicit and explicit casts down to the operand."""
    while c is not None and c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
        kids = [k for k in c.get_children() if k.kind != K.TYPE_REF]
        if len(kids) != 1:
            break
        c = kids[0]
    return c


_lib = ci.conf.lib
_lib.clang_Cursor_Evaluate.argtypes = [ci.Cursor]
_lib.clang_Cursor_Evaluate.restype = ctypes.c_void_p
_lib.clang_EvalResult_getKind.argtypes = [ctypes.c_void_p]
_lib.clang_EvalResult_getKind.restype = ctypes.c_int
_lib.clang_EvalResult_getAsLongLong.argtypes = [ctypes.c_void_p]
_lib.clang_EvalResult_getAsLongLong.restype = ctypes.c_longlong
_lib.clang_EvalResult_dispose.argtypes = [ctypes.c_void_p]
CXEval_Int = 1


def literal(c):
    """The value of a constant integer argument (a literal, a macro that expands to one, an enumerator, an arithmetic of them): clang's own
    evaluator; None for anything that reads a variable."""
    c = peel(c)
    if c is None or c.kind not in (K.INTEGER_LITERAL, K.BINARY_OPERATOR, K.UNARY_OPERATOR, K.DECL_REF_EXPR):
        return None
    if c.kind == K.DECL_REF_EXPR and (c.referenced is None or c.referenced.kind != K.ENUM_CONSTANT_DECL):
        return None
    r = _lib.clang_Cursor_Evaluate(c)
    if not r:
        return None
    try:
        return int(_lib.clang_EvalResult_getAsLongLong(r)) if _lib.clang_EvalResult_getKind(r) == CXEval_Int else None
    finally:
        _lib.clang_EvalResult_dispose(r)


def is_int(t):
    t = t.get_canonical()
    return t.kind in INT_KINDS or t.kind == TK.ENUM


def pointee_record(t):
    """The (spelling, host size) of the record a pointer parameter points to, else None."""
    if t.kind != TK.POINTER:
        t = t.get_canonical()
    if t.kind != TK.POINTER:
        return None
    p = t.get_pointee()      # not canonical: the typedef name (`SFHHandle`) is what the PowerPC parse can be asked for
    if p.get_canonical().kind != TK.RECORD:
        return None
    size = p.get_size()
    return (p.spelling.replace("const ", "").strip(), size) if size > 0 else None


def global_of(c):
    """(name, host size) of the global object a pointer argument names (`G`, `&G`, `(T *)G`, `(T *)&G`), else None."""
    c = peel(c)
    if c is not None and c.kind == K.UNARY_OPERATOR:
        kids = [k for k in c.get_children() if k.kind != K.TYPE_REF]
        c = peel(kids[0]) if len(kids) == 1 else None
    if c is None or c.kind != K.DECL_REF_EXPR:
        return None
    r = c.referenced
    if r is None or r.kind != K.VAR_DECL or r.semantic_parent is None or r.semantic_parent.kind != K.TRANSLATION_UNIT:
        return None
    size = r.type.get_size()
    return (r.spelling, size) if size > 0 else None


def walk(c):
    """Every descendant of `c` (preorder)."""
    for k in c.get_children():
        yield k
        yield from walk(k)


def param_index(c, params):
    """The index of the parameter an argument is (through casts), else None."""
    c = peel(c)
    if c is not None and c.kind == K.DECL_REF_EXPR and c.referenced is not None and c.referenced.kind == K.PARM_DECL:
        for i, p in enumerate(params):
            if p.spelling == c.spelling:
                return i
    return None


def loop_walks(fn, params):
    """{(int param index, pointer param index)} of the loops of `fn` that mention the integer in their header and subscript the pointer."""
    ints = {i for i, p in enumerate(params) if is_int(p.type)}
    ptrs = {i for i, p in enumerate(params) if pointee_record(p.type)}
    out = set()
    if not ints or not ptrs:
        return out
    for lp in (n for n in walk(fn) if n.kind in LOOPS):
        kids = list(lp.get_children())
        if not kids:
            continue
        head, body = (kids[1:], kids[0]) if lp.kind == K.DO_STMT else (kids[:-1], kids[-1])
        mentioned = {i for h in head for n in [h, *walk(h)] if n.kind == K.DECL_REF_EXPR
                     for i in ints if params[i].spelling == n.spelling and n.referenced is not None and n.referenced.kind == K.PARM_DECL}
        if not mentioned:
            continue
        for n in [body, *walk(body)]:
            if n.kind == K.ARRAY_SUBSCRIPT_EXPR:
                kk = list(n.get_children())
                j = param_index(kk[0], params) if kk else None
                if j in ptrs:
                    out.update((i, j) for i in mentioned)
    return out


def ppc_record_sizes(path):
    """{type spelling: size} of the records and typedefs of the PowerPC parse of `path` (retail's layout)."""
    tu = C.parse_memo(str(C.ROOT / path), PPC_ARGS)
    out = {}
    for c in tu.cursor.get_children():
        if c.kind == K.TYPEDEF_DECL:
            nm = c.spelling
        elif c.kind in (K.STRUCT_DECL, K.UNION_DECL) and c.spelling:
            nm = ("struct " if c.kind == K.STRUCT_DECL else "union ") + c.spelling
        else:
            continue
        try:
            s = c.type.get_size()
        except Exception:  # noqa: BLE001
            continue
        if s > 0:
            out.setdefault(nm, s)
    return out


def file_scan(tu, path):
    """One file: its walkers, its calls with a literal and a global in them, the sizes of the globals it declares or defines."""
    walkers, passes, calls, objs = {}, [], [], {}
    ppc = None
    path = C.rel(path) or path        # the scan hands over the absolute path
    for c in tu.cursor.get_children():
        if c.kind == K.VAR_DECL and c.location.file and C.rel(c.location.file.name):
            try:
                s = c.type.get_size()
            except Exception:  # noqa: BLE001
                continue
            if s > 0:
                e = objs.setdefault(c.spelling, [0, 0])
                e[0 if c.is_definition() else 1] = max(e[0 if c.is_definition() else 1], s)
            continue
        if c.kind != K.FUNCTION_DECL or not c.is_definition() or not c.location.file or C.rel(c.location.file.name) != path:
            continue
        f, name = path, c.spelling
        params = list(c.get_arguments())
        for i, j in loop_walks(c, params):
            rec = pointee_record(params[j].type)
            if ppc is None:
                ppc = ppc_record_sizes(path)
            retail = ppc.get(rec[0])
            if retail and retail != rec[1]:
                walkers.setdefault(name, set()).add((i, j, rec[0], rec[1], retail))
        for n in walk(c):
            if n.kind != K.CALL_EXPR or n.referenced is None or n.referenced.kind != K.FUNCTION_DECL:
                continue
            args = list(n.get_arguments())
            desc = []
            for a in args:
                pi = param_index(a, params)
                desc.append(("p", pi) if pi is not None else ("l", literal(a)) if literal(a) is not None else
                            ("g",) + global_of(a) if global_of(a) else None)
            if any(d and d[0] in ("p", "g") for d in desc):
                (calls if any(d and d[0] == "g" for d in desc) else passes).append((n.referenced.spelling, desc, name, f, n.location.line))
    return dict(path=path, walkers={k: sorted(v) for k, v in walkers.items()}, calls=calls, passes=passes, objs=objs)


def analyse(results):
    """The rows: [dict(rank, cls, file, line, fn, obj, callee, rec, msg, detail)]."""
    walkers, objs = {}, {}
    for r in results:
        for nm, ws in r["walkers"].items():
            walkers.setdefault(nm, set()).update(map(tuple, ws))
        for nm, (d, e) in r["objs"].items():
            o = objs.setdefault(nm, [0, 0])
            o[0], o[1] = max(o[0], d), max(o[1], e)
    passes = [p for r in results for p in r["passes"]] + [p for r in results for p in r["calls"]]
    changed = True
    while changed:           # a function that hands its own parameters to a walker is a walker (sfh_ClearHn -> fn_12_331A8)
        changed = False
        for callee, desc, caller, _f, _l in passes:
            for (i, j, rec, host, retail) in sorted(walkers.get(callee, ())):
                if i < len(desc) and j < len(desc) and desc[i] and desc[j] and desc[i][0] == "p" and desc[j][0] == "p":
                    w = (desc[i][1], desc[j][1], rec, host, retail)
                    if w not in walkers.setdefault(caller, set()):
                        walkers[caller].add(w)
                        changed = True
    rows, seen = [], set()
    for callee, desc, caller, f, line in (c for r in results for c in r["calls"]):
        for (i, j, rec, host, retail) in sorted(walkers.get(callee, ())):
            if i >= len(desc) or j >= len(desc) or not desc[i] or not desc[j] or desc[i][0] != "l" or desc[j][0] != "g":
                continue
            n, obj, _s = desc[i][1], desc[j][1], desc[j][2]
            size = objs.get(obj, [0, 0])
            size = size[0] or size[1] or desc[j][2]
            if n <= 0 or n * host <= size:
                continue
            key = (f, caller, obj, callee)
            if key in seen:
                continue
            seen.add(key)
            fits = n * retail <= size
            rows.append(dict(rank="high" if fits else "low", cls="R-table", file=f, line=line, fn=caller, obj=obj, callee=callee, rec=rec,
                             msg="`%s` walked by `%s` as `%s`" % (obj, callee, rec),
                             detail="%d x %s = %d bytes on the host (%d on retail) over %d bytes of `%s`%s" % (
                                 n, rec, n * host, n * retail, size, obj,
                                 "" if fits else ": retail overruns it too (an under-sized symbol?)")))
    rows.sort(key=lambda r: (r["rank"] != "high", r["file"], r["line"], r["fn"]))
    return rows


def main():
    argv = sys.argv[1:]
    pos = _only.positional(sys.argv)
    only = _only.value(argv)
    files = [str(C.ROOT / f) for f in C.source_files(_only.read_all(argv), data=True)]
    if "--scope" in argv:
        subs = opt("--scope").split(",")
        files = [f for f in files if any(s in f for s in subs)]
        print("tblextent_audit: --scope parses %d file(s) only: the rows of the whole tree may differ" % len(files), file=sys.stderr)
    if pos:
        known = [f for f in files if any(f.endswith(p) for p in pos)]
        files = known + [str((C.ROOT / p).resolve()) for p in pos if not any(f.endswith(p) for f in known)]
    results = list(C.scan(files, file_scan, label="files", cache=True))
    rows = analyse(results)
    if only:
        rows = [r for r in rows if _only.keep(only, r["file"], r["fn"], r["obj"], r["callee"])]
    for r in rows:
        if r["rank"] == "high" or "--all" in argv:
            print("[%s] %s %s:%d %s: %s (%s)" % (r["rank"].upper(), r["cls"], r["file"], r["line"], r["fn"], r["msg"], r["detail"]))
    nws = sorted({nm for r in results for nm in r["walkers"]})
    print("%d row(s): %d high, %d low; %d walker function(s) with a record wider on the host (%s), %d file(s)" % (
        len(rows), sum(1 for r in rows if r["rank"] == "high"), sum(1 for r in rows if r["rank"] == "low"), len(nws), ", ".join(nws[:8]), len(results)))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(rows, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
