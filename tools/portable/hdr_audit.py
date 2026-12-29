#!/usr/bin/env python3
"""Audit: an object declared by a generated header with a size or layout its definition does not have.

`fzgx headers` writes `extern <T> sym;` declarations sized from the dtk symbol table and the PowerPC
accesses. The port links every data definition alone and compiles for AArch64 LP64, so such a
declaration disagrees with the object the data unit or the owning .c file really defines:

  H-blob    the header declares the object smaller than the definition on LP64 while both have the
            same size on PowerPC (`u8 t[0x18]` over a table of six pointers, 0x30 bytes on LP64).
            Code reaches the table through casts, so the host reads and writes past the declared
            object. Fix: a `"type"` in `config/GFZE01/<module>/typedefs.json` sized with `sizeof`
            (`"u8[6 * sizeof(void *)]"`), then `fzgx headers --only SYM --write`.
  H-small   declared smaller than the definition on both targets (the dtk size is stale and the
            header under-declares the object): `info`, harmless unless a cast reaches past it.
  H-size    declared larger than the definition on LP64: a header struct sized by the furthest
            PowerPC access (`Obj_..` of 10 bytes over a one-byte `u8`), or a cluster of retail
            objects the port links one by one. Reads and writes past the definition hit neighbours.
            Reported `bad` when an accessed member lies past the definition, `info` otherwise.
  H-shape   same size, but a member the TUs access sits at another LP64 offset in the definition's
            type (pointer slot vs word, a pointer member changing the offsets after it).

Every extern declared in a header under include/rel/ or include/dol/ is compared with the
definition of the version of the files that include it (declpick.py, r940), data units included, once per header and symbol; the
verdict uses the member paths accessed by every TU that includes the header (`bad`), or only the
declaration itself (`info`). Declarations the TU redeclares itself (local `extern`) and
declarations of equal canonical type are skipped; so are `static`s.

False positives seen: a definition selected by `#if FZGX_RETAIL_LAYOUT` (the two parses see
different types: reported `info`); a header record laid out for a symbol whose definition is a
`u8[N]` blob of the same host size (not reported); `extern u8 x[]` (incomplete, never reported);
a one-element access of a cluster the definition really owns (`info`: members inside the object);
a string declared `u32` over a `char[7]` that is only passed on by address.

Validated on b954c88a^ (the tree before round r140): `spline.h` declared `lbl_1_bss_718E0` as a
23016-byte `Obj_1_bss_718E0` over the 23008-byte `u8` array `memcard.c` defines (H-size, `info`:
the accessed members lie inside the definition); b954c88a resized it and the row is gone. The
same run reports the 0x18-byte pointer tables of the title/main_rel headers as H-blob (declared 24
bytes over 48-byte `Data_*` definitions), fixed in round r145. A `static` definition (b954c88a's
`lbl_1_bss_6D83C`, a `static Car *` in car.c) is not a definition the port links: not reported.

`--extent` runs two further classes over the definitions themselves (not the header declarations);
every expression that reaches one global through constant steps is resolved to (object, byte offset,
type): members, constant subscripts, `*(T *)((u8 *)&x + k)`, `(uptr)&x + k`, and local pointers bound
once to such a value (then the offset is a lower bound, as pointer arithmetic with a variable or a
loop step only moves forward):

  D-extent    a definition whose host size ends before an access (`bad`: constant offset; `medium`:
              through a local pointer, lower bound; `info`: only a pointer value reaches past it, as a
              base register such as `(u8 *)&x + 0x10000` later indexed with a negative offset). The dtk
              symbol sizes of `fzgx headers --oversize` are the usual cause: the port links each definition
              alone, so an access past the end reads a neighbour or the section's end. Objects the port
              redirects to one host cluster (`#define`, `SEL_BSS`) are not visible past the macro.
  B-padword   an initialised object holding u8/char array leaves (a generated `pad_8[0x4A8]` after two typed
              words) that a 2+ byte int/float/pointer read reaches: the bytes are the disc's big-endian data,
              so the host reads them swapped (M-117, `lbl_1_data_67F0`: `(s32 *)&obj.unk_0 + index * 20`).
              `bad`: a constant offset inside a byte leaf; `medium`: pointer arithmetic from the address of a
              scalar member (variable or loop step) reaching a byte leaf. Retype the data (`typedefs.json`
              `"type"`/`"fields"`, hand-owned data unit with the numbers) or read through FZGX_BE*_FIELD.
              Not seen: reads through a pointer parameter, and zero bytes (endian-neutral: false positives
              where the leaf holds zeros or a word copied between two byte-order-equal buffers).

Validated on 9623a099~1 (`load.c` `fn_1_479F0`/`fn_1_47A60` read `lbl_1_data_67F0`'s u8 pad through
`entry[0]`/`entry[i * 2]`): `B-padword` `medium` x5; on 9623a099 (FZGX_BE32_FIELD reads) the rows are gone. D-extent is validated on
fca87d12~1's sel.c, which defined the dtk-undersized `lbl_10_bss_0` as an 8-byte `void *` and indexed it through
`base = &lbl_10_bss_0 + 0x50000` (`medium`, ends at +0x51744 or later); fca87d12 gave every use its own object (`SEL_BSS`) and the
row is gone. The tree's first full pass reported `lbl_1_data_40BD8` (archive.c's lane table of big-endian floats), `lbl_1_data_35C8`
(camera.c gains) and `lbl_1_data_3D544` (four flag words), fixed in r160.

Usage (decomp root): python3 tools/portable/hdr_audit.py [--only SUBSTR] [--jobs N] [--json OUT]
                      [--md OUT] [--cache PICKLE]
                      python3 tools/portable/hdr_audit.py --extent [--only SUBSTR] [--jobs N] [--json OUT]
                      [--cache PICKLE]   (D-extent and B-padword; its own cache file)
  --only SUBSTR  report only symbols or headers containing SUBSTR (the whole tree is still parsed
                 unless --cache points at a previous scan)
  --jobs N       parser processes (default every core)
  --json OUT     write the findings as JSON; --md OUT: a Markdown table
  --cache FILE   pickle of the per-file scan: reused when present, written otherwise
"""
import json
import os
import pickle
import re
import sys
import tempfile

sys.path.insert(0, __file__.rsplit("/", 1)[0])
from _clang import ARGS, K, ROOT, parse_memo, rel, scan, slotted, source_files  # noqa: E402
import clang.cindex as ci  # noqa: E402
import declpick  # noqa: E402
from decl_audit import PPC_ARGS, _flatten, _strip, def_name, per_file  # noqa: E402

HEADER_PREFIXES = ("include/rel/", "include/dol/")
# r930: files of one definition or of one declaration's users are taken in scan order; JP-only ones go last
JP_ONLY_RE = re.compile(r"/jp/|/GFZJ01/|_jp(_r\d+|\d+)?\.c$")


def _leaves(tu_file, name, args, decl_file=None):
    """(leaves, size) of the variable: the declaration made in `decl_file` (a header, or None for the
    definition) as `tu_file` sees it."""
    tu = parse_memo(str(ROOT / tu_file), args)
    for c in tu.cursor.get_children():
        if c.kind != K.VAR_DECL or def_name(c) != name:
            continue
        if decl_file is None:
            if c.storage_class == ci.StorageClass.EXTERN and not c.is_definition():
                continue
        elif not c.location.file or rel(c.location.file.name) != decl_file:
            continue
        out = []
        _flatten(c.type, 0, "", out)
        return out, c.type.get_size()
    return None, 0


def judge(tu_file, name, decl_file, def_file, uses):
    """(kind, verdict, notes, sizes) for the header declaration against the definition."""
    dl, dsz = _leaves(tu_file, name, ARGS, decl_file)
    dp, dpz = _leaves(tu_file, name, PPC_ARGS, decl_file)
    fl, fsz = _leaves(def_file, name, ARGS)
    fp, fpz = _leaves(def_file, name, PPC_ARGS)
    sizes = (dsz, dpz, fsz, fpz)
    if not (dl and dp and fl and fp):
        return "H-shape", "info", ["leaves unavailable"], sizes
    if {p[0] for p in fp} != {q[0] for q in fl}:
        return "H-shape", "info", ["definition is #if FZGX_RETAIL_LAYOUT-selected: PowerPC and host types differ"], sizes
    if dsz < fsz:
        kind = "H-blob" if dpz == fpz else "H-small"
        # a stale PowerPC size only matters to code that reaches past the declared members
        return kind, "bad" if dpz == fpz else "info", [f"declared {dsz} bytes on LP64, defined {fsz} (PowerPC {dpz}/{fpz})"], sizes
    dpp = {p[0]: p for p in dp}
    fpp = {p[0]: (p, q) for p, q in zip(fp, fl) if p[0] == q[0]}
    want = {u[1] for u in uses if u[1]}
    notes = []
    for q in dl:
        pp = dpp.get(q[0])
        if pp is None:
            continue
        sp = _strip(q[0]).lstrip(".")
        if want and not any(sp == w or sp.startswith(w + ".") or w.startswith(sp + ".") or sp.startswith(w) for w in want):
            continue
        hit = None
        for fpl, fll in fpp.values():
            if fpl[1] <= pp[1] < fpl[1] + fpl[2] * fpl[3]:
                hit = (fpl, fll)
                break
        if hit is None:
            notes.append(f"{q[0] or '(whole)'}: ppc+{pp[1]:#x} past the definition")
            continue
        fpl, fll = hit
        idx, within = divmod(pp[1] - fpl[1], fpl[2])
        defoff = fll[1] + idx * fll[2] + within
        if defoff != q[1] or (q[4] != fll[4] and fll[3] == 1 and q[2] != fll[2]):
            notes.append(f"{q[0] or '(whole)'}: ppc+{pp[1]:#x} host+{q[1]:#x} here, host+{defoff:#x}"
                         f"{' (pointer slot vs word)' if q[4] != fll[4] else ''} in the definition")
    kind = "H-size" if dsz > fsz else "H-shape"
    if not notes:
        return kind, ("info" if dsz > fsz else "ok"), (["accessed members lie inside the definition"] if dsz > fsz else []), sizes
    if all(n.startswith("(whole)") for n in notes) and dsz == fsz:
        return kind, "info", notes, sizes
    return kind, "bad", notes, sizes


@slotted
def _job(a):
    try:
        return judge(*a)
    except Exception as e:  # noqa: BLE001
        return "H-shape", "info", [f"error {e}"], (0, 0, 0, 0)


# ---- D-extent: the host size of a definition against the furthest constant offset the tree accesses ----

TK = ci.TypeKind


def _csize(t):
    try:
        s = t.get_size()
    except Exception:  # noqa: BLE001
        return -1
    return s if s > 0 else -1


def _cint(c):
    """Integer constant value of an expression (literals, enumerators, + - * << | and casts) or None."""
    if c is None:
        return None
    k = c.kind
    if k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
        kids = list(c.get_children())
        return _cint(kids[-1]) if kids else None
    if k == K.INTEGER_LITERAL:
        for t in c.get_tokens():
            s = t.spelling.rstrip("uUlL")
            try:
                return int(s, 0)
            except ValueError:
                return None
        return None
    if k == K.DECL_REF_EXPR and c.referenced is not None and c.referenced.kind == K.ENUM_CONSTANT_DECL:
        return c.referenced.enum_value
    if k == K.UNARY_OPERATOR:
        kids = list(c.get_children())
        toks = [t.spelling for t in c.get_tokens()]
        v = _cint(kids[0]) if kids else None
        if v is not None and toks and toks[0] == "-":
            return -v
        return v if toks and toks[0] == "+" else None
    if k == K.BINARY_OPERATOR:
        kids = list(c.get_children())
        a, b = (_cint(x) for x in kids[:2])
        if a is None or b is None:
            return None
        op = {"+": a + b, "-": a - b, "*": a * b, "<<": a << b if 0 <= b < 64 else None, "|": a | b}
        return op.get(_binop(c))
    return None


def _binop(c):
    bo = c.binary_operator
    n = getattr(bo, "name", None) or str(bo)
    return {"Add": "+", "Sub": "-", "Mul": "*", "Shl": "<<", "Or": "|", "Assign": "="}.get(n, n)


class _Ev:
    """Resolve an expression to (kind, object key, byte offset, type, var, scal): `lv` an lvalue of, `pv` a
    pointer to, `iv` an integer address of a byte of one global. `var`: the offset is a lower bound (a
    non-constant index or step, or a local pointer bound to such a value); `scal`: the pointer came from
    `&member` of a scalar member (arithmetic on it leaves that member)."""

    def __init__(self, path):
        self.path = path
        self.locals = {}
        self.dropped = set()

    def key(self, d):
        return d.spelling if d.storage_class != ci.StorageClass.STATIC else f"{self.path}:{d.spelling}"

    def bind(self, d, r):
        """Bind a local pointer to the object it is first assigned from; a second, different assignment (any
        other object, or an unresolved value) drops the binding: the walk is flow-insensitive."""
        if d.hash in self.dropped:
            return
        v = ("pv", r[1], r[2], r[3], True, r[5]) if r and r[0] == "pv" else None
        cur = self.locals.get(d.hash)
        if v is None or (cur and cur[1] != v[1]):
            self.locals.pop(d.hash, None)
            self.dropped.add(d.hash)
        else:
            self.locals[d.hash] = v if not cur or v[2] < cur[2] else cur

    def ev(self, c):
        k = c.kind
        kids = list(c.get_children())
        if k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
            if len(kids) != 1:
                return None
            r = self.ev(kids[0])
            if r and r[0] == "lv" and r[3].get_canonical().kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY) \
                    and c.type.get_canonical().kind == TK.POINTER:
                return ("pv", r[1], r[2], r[3].get_canonical().element_type, r[4], False)
            return r
        if k == K.DECL_REF_EXPR:
            d = c.referenced
            if d is None or d.kind != K.VAR_DECL:
                return None
            if d.semantic_parent.kind == K.TRANSLATION_UNIT:
                return ("lv", self.key(d), 0, c.type, False, False)
            if d.hash in self.locals:
                return ("lv_local", d.hash, 0, c.type, True, False)
            return None
        if k == K.ARRAY_SUBSCRIPT_EXPR and len(kids) == 2:
            b = self.ev(kids[0])
            if b and b[0] == "lv_local":
                b = self.locals[b[1]]
            i = _cint(kids[1])
            if not b:
                return None
            if b[0] == "lv" and b[3].get_canonical().kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
                e = b[3].get_canonical().element_type
            elif b[0] == "pv":
                e = b[3]
            else:
                return None
            sz = _csize(e)
            if sz <= 0:
                return None
            return ("lv", b[1], b[2] + (i or 0) * sz, e, b[4] or i is None, b[5])
        if k == K.MEMBER_REF_EXPR and kids:
            b = self.ev(kids[0])
            f = c.referenced
            if not b or f is None or f.kind != K.FIELD_DECL or b[0] not in ("lv", "pv"):
                return None
            arrow = kids[0].type.get_canonical().kind == TK.POINTER  # tokens are unreliable inside macros
            if arrow != (b[0] == "pv"):
                return None
            return ("lv", b[1], b[2] + f.get_field_offsetof() // 8, c.type, b[4], False)
        if k == K.UNARY_OPERATOR and kids:
            b = self.ev(kids[0])
            if b and b[0] == "lv_local":
                b = self.locals[b[1]]
            if not b:
                return None
            ct, kt = c.type.get_canonical(), kids[0].type.get_canonical()
            addr = ct.kind == TK.POINTER and ct.get_pointee() == kt
            deref = kt.kind in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY) and not addr
            if deref:
                if b[0] == "pv":
                    return ("lv", b[1], b[2], b[3], b[4], b[5])
                if b[0] == "lv" and b[3].get_canonical().kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
                    return ("lv", b[1], b[2], b[3].get_canonical().element_type, b[4], False)
            elif addr and b[0] == "lv":
                scal = b[3].get_canonical().kind not in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.RECORD)
                return ("pv", b[1], b[2], b[3], b[4], scal)
            return None
        if k == K.CSTYLE_CAST_EXPR and kids:
            b = self.ev(kids[-1])
            if b and b[0] == "lv_local":
                b = self.locals[b[1]]
            t = c.type.get_canonical()
            if not b:
                return None
            if b[0] == "lv" and b[3].get_canonical().kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
                b = ("pv", b[1], b[2], b[3].get_canonical().element_type, b[4], False)
            if t.kind == TK.POINTER and b[0] in ("pv", "iv"):
                return ("pv", b[1], b[2], t.get_pointee(), b[4], b[5])
            if t.kind in (TK.UINT, TK.INT, TK.ULONG, TK.LONG, TK.ULONGLONG, TK.LONGLONG) and b[0] in ("pv", "iv"):
                return ("iv", b[1], b[2], t, b[4], b[5])
            return None
        if k == K.BINARY_OPERATOR and len(kids) == 2:
            op = _binop(c)
            if op not in ("+", "-"):
                return None
            a, v = self.ev(kids[0]), _cint(kids[1])
            vv = False
            if a is None and op == "+":
                a, v = self.ev(kids[1]), _cint(kids[0])
            if a and a[0] == "lv_local":
                a = self.locals[a[1]]
            if not a or a[0] == "lv":
                return None
            if v is None:
                v, vv = 0, True
            if op == "-":
                v = -v
            if a[0] == "pv":
                sz = _csize(a[3]) if a[3].get_canonical().kind != TK.VOID else 1
                return ("pv", a[1], a[2] + v * sz, a[3], a[4] or vv, a[5]) if sz > 0 else None
            return ("iv", a[1], a[2] + v, a[3], a[4] or vv, a[5])
        return None


def _byteleaves(t, base, out, budget=4000):
    """(offset, size) of every u8/s8/char array leaf of an object of type `t`."""
    t = t.get_canonical()
    if len(out) > budget:
        return
    if t.kind == TK.CONSTANTARRAY:
        e = t.element_type.get_canonical()
        if e.kind in (TK.UCHAR, TK.SCHAR, TK.CHAR_U, TK.CHAR_S):
            out.append((base, t.get_size()))
        elif _csize(e) > 0:
            for i in range(min(t.get_array_size(), 512)):
                _byteleaves(e, base + i * _csize(e), out, budget)
    elif t.kind == TK.RECORD:
        for f in t.get_fields():
            _byteleaves(f.type, base + f.get_field_offsetof() // 8, out, budget)


def extent_scan(tu, path):
    """(definitions, accesses, wide) of one file. definitions: (key, host size, file, line, type, byte leaves,
    initialised); accesses: per object the one reaching furthest; wide: per object the 2+ byte scalar accesses
    (offset, size, variable, file, line) for the byte-array check."""
    defs, acc, wide = [], {}, {}
    ev = _Ev(path)

    def note(key, end, c, kind):
        f = c.location.file
        if f is None:
            return
        cur = acc.get(key)
        if cur is None or end > cur[0]:
            acc[key] = (end, rel(f.name) or f.name, c.location.line, kind)

    def collect_binds(fn):
        for c in fn.walk_preorder():
            kids = list(c.get_children())
            if c.kind == K.VAR_DECL and c.type.get_canonical().kind == TK.POINTER and kids and kids[-1].kind.is_expression():
                ev.bind(c, ev.ev(kids[-1]))
            elif c.kind == K.BINARY_OPERATOR and len(kids) == 2 and _binop(c) == "=":
                lhs = kids[0]
                while lhs.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR) and lhs.get_children():
                    lhs = list(lhs.get_children())[0]
                if lhs.kind == K.DECL_REF_EXPR and lhs.referenced is not None and lhs.referenced.kind == K.VAR_DECL \
                        and lhs.referenced.semantic_parent.kind != K.TRANSLATION_UNIT:
                    ev.bind(lhs.referenced, ev.ev(kids[1]))

    def visit(c):
        if c.kind == K.CXX_UNARY_EXPR:
            return
        r = ev.ev(c) if c.kind not in (K.CALL_EXPR, K.COMPOUND_STMT) else None
        if r and r[0] == "lv_local":
            r = None
        if r and r[0] != "iv":
            if r[0] == "lv":
                ct = r[3].get_canonical()
                if ct.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
                    return
                sz = _csize(r[3])
                if sz > 0:
                    note(r[1], r[2] + sz, c, "lbaccess" if r[4] else "access")
                    scalar = ct.kind in (TK.SHORT, TK.USHORT, TK.INT, TK.UINT, TK.LONG, TK.ULONG, TK.LONGLONG,
                                         TK.ULONGLONG, TK.FLOAT, TK.DOUBLE, TK.POINTER, TK.ENUM)
                    if sz >= 2 and scalar and c.location.file:
                        w = wide.setdefault(r[1], set())
                        if len(w) < 64:
                            w.add((r[2], sz, bool(r[4]), r[5], rel(c.location.file.name) or "", c.location.line))
                return
            if not r[4]:
                note(r[1], r[2], c, "ptr")
            return
        for k in c.get_children():
            visit(k)

    for c in tu.cursor.get_children():
        if c.kind == K.VAR_DECL and c.location.file and rel(c.location.file.name) \
                and c.storage_class != ci.StorageClass.EXTERN:  # a tentative definition (`T x;`) counts
            t = c.type.get_canonical()
            if t.kind != TK.INCOMPLETEARRAY and _csize(t) > 0:
                key = def_name(c) if c.storage_class != ci.StorageClass.STATIC else f"{path}:{c.spelling}"
                leaves = []
                _byteleaves(t, 0, leaves)
                init = any(k.kind in (K.INIT_LIST_EXPR, K.STRING_LITERAL) for k in c.get_children())
                defs.append((key, _csize(t), rel(c.location.file.name), c.location.line, c.type.spelling, leaves, init))
        elif c.kind == K.FUNCTION_DECL and c.is_definition() and c.location.file \
                and rel(c.location.file.name) == path:
            ev.locals, ev.dropped = {}, set()
            collect_binds(c)
            for k in c.get_children():
                visit(k)
    return path, defs, (acc, wide)


def extent_main(argv, arg):
    """D-extent and B-padword over the whole tree (see the module docstring)."""
    cache = arg("--cache")
    if cache and os.path.exists(cache):
        scanned = pickle.load(open(cache, "rb"))
    else:
        scanned = list(scan(source_files([], data=True), extent_scan, label="files", cache=True))
        if cache:
            pickle.dump(scanned, open(cache, "wb"))
    scanned.sort(key=lambda r: bool(JP_ONLY_RE.search(r[0])))
    defs, best, wide = {}, {}, {}
    for path, d, _a in scanned:
        for key, size, f, line, ty, leaves, init in d:
            defs.setdefault(key, []).append((path, (size, f, line, ty, leaves, init)))
    picker = declpick.Picker(ROOT)
    for path, _d, (a, w) in scanned:
        # an access is measured against the definition of its own version: (name, index of that definition)
        mine = {key: defs[key].index(picker.best(defs[key], path, lambda c: c[0])[0]) if key in defs else 0 for key in set(a) | set(w)}
        for key, v in a.items():
            k = key, mine[key]
            if k not in best or v[0] > best[k][0]:
                best[k] = v + (path,)
        for key, s in w.items():
            wide.setdefault((key, mine[key]), set()).update(s)
    only = arg("--only")
    res = []
    for (key, i), (end, f, line, kind, tu) in sorted(best.items()):
        d = defs[key][i][1] if key in defs else None
        if d is None or end <= d[0] or (only and only not in key):
            continue
        res.append(dict(kind="D-extent", verdict={"access": "bad", "lbaccess": "medium"}.get(kind, "info"), sym=key,
                        defined=d[3], defsize=d[0], deffile=d[1], defline=d[2], end=end, at=f"{f}:{line}", tu=tu,
                        how={"access": "an access ends at +%#x", "lbaccess": "an access through a local pointer ends at +%#x or later",
                             "ptr": "a pointer reaches +%#x"}[kind] % end))
    for key, i, d in ((key, i, c[1]) for key, cands in sorted(defs.items()) for i, c in enumerate(cands)):
        if not d[5] or not d[4] or (only and only not in key):
            continue
        for off, sz, var, scal, f, line in sorted(wide.get((key, i), ())):
            hit = [(lo, n) for lo, n in d[4] if (lo <= off < lo + n) or (var and off < lo)]
            if not hit or (var and not scal):
                continue
            lo, n = hit[0]
            if not var and off + sz > lo + n:
                continue
            res.append(dict(kind="B-padword", verdict="bad" if not var else "medium", sym=key, defined=d[3],
                            defsize=d[0], deffile=d[1], defline=d[2], end=off + sz, at=f"{f}:{line}", tu="",
                            how=(f"a {sz}-byte word read at +{off:#x}" if not var else
                                 f"pointer arithmetic from a scalar member reaches byte field +{lo:#x}[{n:#x}] (from +{off:#x})")
                            + f" of byte data initialised in disc order ({lo:#x}..{lo + n:#x})"))
    if arg("--json"):
        open(arg("--json"), "w").write(json.dumps(res, indent=1))
    for o in sorted(res, key=lambda r: (r["kind"], r["verdict"], r["sym"], r["at"])):
        print(f"{o['verdict']:6} {o['kind']} {o['sym']}: {o['defined']} ({o['defsize']} bytes) @ {o['deffile']}:{o['defline']}"
              f" -- {o['how']} at {o['at']}")
    print(f"{len(res)} finding(s)")


def selftest(script=__file__):
    """A header declaration and an access are judged against the definition of the version of the file that uses them (r940), for
    the declaration rows and for `--extent`. `aa_pal.c` / `aa_japan.c` are scanned before the USA definition and JP has no `_jp`."""
    head = {"rel/m/h.h": "extern int hy[4];\nextern int hz[2];\nextern int hp[4];\n"}
    usa = {"rel/m/data/def_usa.c": "int hy[4];\nint hz[2];\nint hp[4];\nint e[4];\nint g[4];\n",
           "rel/m/use_usa.c": '#include "rel/m/h.h"\nextern int e[];\nextern int g[];\nint f_usa(void) { return hy[3] + hz[1] + e[3] + g[0]; }\n'}
    pal = {"rel/m/aa_pal.c": "int hz[4];\nint hp[1];\nint e[1];\nint g[1];\n",
           "rel/m/use_pal.c": '#include "rel/m/h.h"\nextern int e[];\nextern int g[];\nint g_pal(void) { return hy[3] + hp[0] + e[0] + g[2]; }\n'}
    jp = {"rel/m/aa_japan.c": "int hy[1];\n"}
    failed = []
    with tempfile.TemporaryDirectory(prefix="hdr_selftest_") as tmp:
        declpick.mini_tree(tmp, usa, pal, jp, head)
        rows = declpick.run_on_tree(script, tmp, "--regional")
        got = sorted((r["sym"], r["deffile"]) for r in rows)
        want = [("hp", "src/rel/m/aa_pal.c")]       # PAL defines hp[1] under a header's int[4]
        if got != want:
            failed.append(f"declarations: rows {got}, expected {want}")
        rows = declpick.run_on_tree(script, tmp, "--extent", "--regional")
        got = sorted((r["sym"], r["deffile"]) for r in rows if r["kind"] == "D-extent")
        want = [("g", "src/rel/m/aa_pal.c")]        # PAL reads g[2] of its int[1]; USA's e[3] and PAL's e[0] fit their own
        if got != want:
            failed.append(f"--extent: rows {got}, expected {want}")
    return declpick.report("hdr_audit", 2, failed)


def main(argv):
    if "--selftest" in argv:
        return selftest()
    if "-h" in argv or "--help" in argv:
        print(__doc__)
        return
    arg = lambda f: argv[argv.index(f) + 1] if f in argv else None  # noqa: E731
    if "--extent" in argv:
        return extent_main(argv, arg)
    cache = arg("--cache")
    if cache and os.path.exists(cache):
        scanned = pickle.load(open(cache, "rb"))
    else:
        scanned = list(scan(source_files([], data=True), per_file, label="files", cache=True))
        if cache:
            pickle.dump(scanned, open(cache, "wb"))
    scanned.sort(key=lambda r: bool(JP_ONLY_RE.search(r[0])))
    defs, statics, local = {}, set(), set()
    for path, decls, _ in scanned:
        for d in decls:
            if d.get("static"):
                statics.add((path, d["name"]))
            elif d["ext"]:
                if d["file"] == path:
                    local.add((path, d["name"]))
            elif d["file"]:
                defs.setdefault(d["name"], []).append((path, d))    # the unit that was parsed: d["file"] drops its version
    picker = declpick.Picker(ROOT)
    groups = {}  # (header, name, unit of the definition) -> [first TU, decl, uses, definition]
    for path, decls, paths in scanned:
        for d in decls:
            if not (d.get("ext") and d["file"] and d["file"].startswith(HEADER_PREFIXES) and not d.get("static")):
                continue
            name = d["name"]
            if name not in paths or (path, name) in local or (path, name) in statics:
                continue
            if name not in defs or d["incomplete"]:
                continue
            unit, df = picker.best(defs[name], path, lambda c: c[0])[0]
            if df["incomplete"] or df["ty"] == d["ty"]:
                continue
            blob = ("char[", "u8[", "s8[", "u8 [", "const char[")
            if d["size"] == df["size"] and (df["tspell"].startswith(blob) or d["tspell"].startswith(blob)):
                continue
            g = groups.setdefault((d["file"], name, unit), [path, d, set(), df])
            g[2].update(paths[name])
    only = arg("--only")
    todo = [(k, g) for k, g in sorted(groups.items()) if not only or only in k[0] or only in k[1]]
    import multiprocessing
    jobs = int(arg("--jobs") or os.cpu_count() or 1)
    print(f"{len(todo)} header declarations to judge", file=sys.stderr)
    work = [(g[0], k[1], k[0], k[2], sorted(g[2])) for k, g in todo]
    with multiprocessing.get_context("fork").Pool(jobs) as pool:
        verdicts = pool.map(_job, work, chunksize=1)
    res, rows = [], {}
    for ((hdr, name, _unit), g), (kind, verdict, notes, sizes) in zip(todo, verdicts):
        if verdict == "ok":
            continue
        df = g[3]
        row = dict(kind=kind, verdict=verdict, header=hdr, line=g[1]["line"], sym=name, declared=g[1]["tspell"],
                   dsize=g[1]["size"], defined=df["tspell"], defsize=df["size"], deffile=df["file"], tu=g[0],
                   fns=sorted({u[0] for u in g[2]}), notes=notes)
        # two versions whose definitions read the same give one row, with the worse verdict
        same = rows.setdefault((hdr, name, kind, df["tspell"], df["size"], tuple(notes)), row)
        if same is row:
            res.append(row)
        elif verdict == "bad":
            same.update(verdict="bad", fns=sorted(set(same["fns"]) | set(row["fns"])))
    if arg("--json"):
        open(arg("--json"), "w").write(json.dumps(res, indent=1))
    if arg("--md"):
        with open(arg("--md"), "w") as f:
            f.write("| verdict | class | header | symbol | declared | defined | users |\n|---|---|---|---|---|---|---|\n")
            for o in res:
                f.write(f"| {o['verdict']} | {o['kind']} | {o['header']}:{o['line']} | {o['sym']} | {o['declared']} ({o['dsize']}) "
                        f"| {o['defined']} ({o['defsize']}) @ {o['deffile']} | {', '.join(o['fns'][:4])} |\n")
    for o in sorted(res, key=lambda r: (r["verdict"], r["kind"], r["header"], r["line"])):
        print(f"{o['verdict']:4} {o['kind']:7} {o['header']}:{o['line']} {o['sym']}: {o['declared']} ({o['dsize']}) "
              f"vs {o['defined']} ({o['defsize']}) @ {o['deffile']} fns={o['fns'][:5]}")
        for n in o["notes"][:4]:
            print("       " + n)
    print(f"{len(res)} finding(s)")


if __name__ == "__main__":
    sys.exit(main(sys.argv))
