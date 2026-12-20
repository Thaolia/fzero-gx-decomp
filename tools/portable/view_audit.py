#!/usr/bin/env python3
"""Audit: struct/union VIEWS whose LP64 layout disagrees with the object they are laid over.

The port compiles the matching sources for AArch64 LP64. A local view struct (PowerPC pads, `u32`
where the owner holds a pointer, a different record size) laid over a global or a record that holds
pointers agrees with the object on PowerPC and disagrees on the host (M-080, M-082, M-085, M-086,
M-088, M-089, M-091). lp64_audit's A-view only sees `(T *)&typed_object` casts of a typed object
whose layout varies. This tool parses every file twice (`powerpc-none-eabi` and `aarch64-none-elf`,
the port's flags) and compares, for every place where a pointer to record U becomes a pointer to
another record T, the two layouts leaf by leaf (leaves matched by PowerPC offset):

  V-cast    `(T *)expr`: C-style cast of a pointer, of `&global`, of `&global.member...` (the
            member's offset is applied), of `p + n`, of a global/local/parameter pointer.
  V-conv    the same conversion without a cast: `T *p = u;`, `p = u;`, `return u;`, where clang sees
            two different record pointees.
  V-ret     the cast/conversion source is a call to a function whose DEFINITION returns a pointer
            to (or into) a record while the declaration in scope says `void *`/`u8 *`/`f32 *`
            (fn_1_14F04 returned `&radius`, its callers viewed the area through their own struct).
  V-param   a view cast of a pointer parameter (`void *`, `u8 *`...), compared with the record
            every caller passes; and a record argument compared with a record-typed parameter of
            the DEFINITION (callers' local `extern f(void *, ...)` hide the mismatch: fn_1_9D420).
  V-decl    an object declared (header or local `extern`) with a type whose LP64 size exceeds the
            size of its definition while the PowerPC sizes agree (vtable defined as 15 function
            pointers + u32 words, read as 26 function pointers), or declared/defined with record
            types whose leaves conflict.
  V-hole    (data units `src/**/data/*.c`, flat initialisers) a 32-bit integer slot initialised to 0
            between two pointer-sized slots (`bad`) or next to one (`info`): a NULL pointer on the
            console, half of one on the host (CvFsInterface vtables M-091, M-084 list).
  V-twin    two records with the same name, the same PowerPC size and different LP64 layouts (a
            header type and a file-local copy of it): callers and callee disagree on the host.

A view used only as a whole object (`*(T *)&x` copied or passed by value) is compared by size only.
A conflict between wide leaves (arrays/word blocks over 8 bytes on PowerPC) is `opaque`: `info`.
Per conversion the verdicts are `bad` and `info`:
  conflict  a leaf of T and a leaf of U sit at the same PowerPC offset but at different LP64
            offsets, or one is a pointer slot (8 bytes) and the other a 32-bit word
  stride    PowerPC sizeof(T) == sizeof(U) but LP64 sizes differ and the result is iterated
            (`p++`, `p[i]`, `p + i`, `p += n`; a parameter the callee iterates): `bad`; else `info`
  overflow  T is no larger than U on PowerPC and larger on LP64 (the view reads past the object)
Offsets inside arrays of scalars, bitfields and pad members (`pad_`, `unused`...) are not compared.

Measured false-positive classes the tool filters (r110):
  - members present on one ABI only (`#if FZGX_RETAIL_LAYOUT` / `#else`) do not shift the pairing:
    the two layouts' fields are aligned by name when their lists differ (HostLayouts.pairs; a
    renamed stand-in of equal length, SFD_SLOT `x` / `x_slot`, still pairs);
  - a byte-pointer sum `(T *)((u8 *)src + K)` (also through a macro) views the source from byte K on
    both ABIs (src_info shifts the PowerPC and host bases by the literal), not from offset 0;
  - `(u8 *)&table + i * STRIDE + K` (variable index below a constant) is K bytes into entry i, whose
    position is unknown: no source record is derived (archive.c ARCHIVE_FILE_OFF, r140);
  - calls through a member/variable function pointer (`p->interface->destroy(p)`) are never
    resolved to a same-named function of another TU (callee_name);
  - a pointer that is only stored in the function (never dereferenced, indexed, advanced, passed on or
    returned) downgrades a `bad` conversion to `info` (note "only stored");
  - V-twin (homonym records) is reported only when some pointer flows between the two records
    (conversion, call argument against the definition's parameter, declaration vs definition).

Usage (run from the decomp root with the system python3; needs python3-clang):
  python3 tools/portable/view_audit.py [--only SUBSTR] [--jobs N] [--json OUT.json] [--md OUT.md]
      [--verdict bad|info|all (default all)] [--file COPY.c=REL/PATH.c]... [--index RAW.pickle] [--all-files]
      [--raw OUT.pickle] [--port PORT_ROOT] [--root DIR]
The port checkout is `--port`, `$FZGX_PORT` or `.fzgx/portable/port` (its `src/compat` and
`build/probe/include`). `--raw` saves the per-file extraction of a whole-tree run; `--index` loads
it and replaces the entries named by `--file` (an old revision of a file extracted with
`git show REV:path`, reported as REL/PATH), so a historic defect is judged against the current rest
of the tree; with `--file` only the given files' findings are printed (`--all-files` for every
file). `--root` takes headers from DIR/include (an old revision's include/). `--only` narrows the
rows to the files that match (the whole tree is parsed for the cross-file indexes: r790; it used to narrow the parse). Code under `#ifdef __MWERKS__` is not seen.
Exit status is 0; findings are for review.
"""
import collections
import difflib
import json
import multiprocessing
import os
import pickle
import re
import sys
if __name__ == "__main__":      # r10: an audit that ignored --help ran in full (a __main__ block: not in the cache digest)
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__ or "usage: see the header of %s" % sys.argv[0])
        sys.exit(0)
from pathlib import Path

import clang.cindex as ci

sys.path.insert(0, str(Path(__file__).resolve().parent))
import _clang  # noqa: E402,F401  (sets up the libclang library)
import portflags  # noqa: E402
import lp64_audit as la  # noqa: E402
from _clang import K, ROOT  # noqa: E402

TK = ci.TypeKind
BO = ci.BinaryOperator
UO_INC = (1, 2, 3, 4)
canon, strip_arrays, tkey, is_ptr = la.canon, la.strip_arrays, la.tkey, la.is_ptr
opt, opts = la.opt, la.opts
PAD = la.PAD_RE


# ---------------------------------------------------------------------------------------------
# Extraction (per file, in a worker)

class HostLayouts(la.Layouts):
    """Layouts whose fields are paired by name when the PowerPC and LP64 field lists differ (members
    that exist on one ABI only, `#if FZGX_RETAIL_LAYOUT`): zip() would shift every later leaf."""

    def pairs(self, key):
        pf, af = self.ppc[key]["fields"], self.a64[key]["fields"]
        if len(pf) == len(af) and all(a["name"] == b["name"] for a, b in zip(pf, af)):
            return list(zip(pf, af))
        out = []
        sm = difflib.SequenceMatcher(None, [f["name"] for f in pf], [f["name"] for f in af], autojunk=False)
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            # equal names, or a renamed host stand-in of the same slot (SFD_SLOT: `x` / `x_slot`)
            if tag == "equal" or (tag == "replace" and i2 - i1 == j2 - j1):
                out.extend(zip(pf[i1:i2], af[j1:j2]))
        return out

    def leaves(self, key, ppc_base=0, a64_base=0, path="", depth=0, out=None):
        out = [] if out is None else out
        if not self.both(key) or depth > 6:
            return out
        for fp, fa in self.pairs(key):
            if fp["bits"] or fa["bits"]:
                continue
            po, ao = ppc_base + fp["off"] // 8, a64_base + fa["off"] // 8
            name = f"{path}{fp['name']}"
            if fp["rec"] and self.both(fp["rec"]):
                ep, ea = self.sizes(fp["rec"])
                for k in range(min(fp["count"] or 1, 2)):
                    sub = f"{name}[{k}]." if fp["count"] else name + "."
                    self.leaves(fp["rec"], po + k * ep, ao + k * ea, sub, depth + 1, out)
            else:
                out.append((po, ao, name, fp["size"], fa["size"],
                            bool(fa["count"] and not fa["rec"] and fa["esize"] == 1 and not fa["ptr"])))
        return out


def callee_name(n):
    """Name of a directly called function; calls through a member or variable function pointer
    (`p->interface->destroy(p)`) are not resolved by name."""
    if n.k != K.CALL_EXPR:
        return ""
    f = la.strip_all(n.ch[0]) if n.ch else None
    if f is None or f.k != K.DECL_REF_EXPR:
        return ""
    r = f.c.referenced
    return f.c.spelling if r is not None and r.kind == K.FUNCTION_DECL else ""


def key_info(lay, key, out):
    if key in out or key is None or not lay.both(key):
        return
    ps, as_ = lay.sizes(key)
    out[key] = {"name": lay.name(key), "ps": ps, "as": as_, "leaves": lay.leaves(key)}


def rec_of(t):
    """Record key of a pointer's/array's pointee (arrays and typedefs resolved), else None."""
    t = canon(t)
    if t.kind == TK.POINTER:
        t = t.get_pointee()
    elif t.kind not in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
        return None
    return tkey(strip_arrays(t))


def member_chain(n, lay):
    """`G.m1.m2` (member chain on a global object): (record key of the outermost object, ppc offset,
    host offset of the member, member's own record key or None), else None."""
    chain = []
    cur = la.strip(n)
    while cur is not None and cur.k == K.MEMBER_REF_EXPR and cur.ch:
        chain.append(cur.c.spelling)
        cur = la.strip(cur.ch[0])
    if not chain or cur is None:
        return None
    key0 = key = tkey(strip_arrays(cur.t)) or rec_of(cur.t)   # `g.m`, `p->m`, `g[i].m`, `f()->m`
    if key is None or not lay.both(key):
        return None
    po = ao = 0
    last = None
    for name in reversed(chain):
        if key is None or not lay.both(key):
            return None
        pf = {f["name"]: f for f in lay.ppc[key]["fields"]}.get(name)
        af = {f["name"]: f for f in lay.a64[key]["fields"]}.get(name)
        if pf is None or af is None or pf["bits"]:
            return None
        po += pf["off"] // 8
        ao += af["off"] // 8
        last = pf["rec"] if pf["rec"] and lay.both(pf["rec"]) and not pf["count"] else None
        key = last
    return (key0, po, ao, last)


def parm_index(fn, r):
    for i, p in enumerate(fn.c.get_arguments()):
        if p.hash == r.hash:
            return i
    return -1


def offsetof_pair(n, lay):
    """`__builtin_offsetof(R, m)` (alone): (PowerPC offset, host offset) of member m of R, else None."""
    n = la.strip_all(n)
    if n is None or len(n.ch) != 2 or n.ch[0].k != K.TYPE_REF or n.ch[1].k != K.MEMBER_REF:
        return None
    key = tkey(n.ch[0].t)
    if key is None or not lay.both(key):
        return None
    name = n.ch[1].c.spelling
    pf = {f["name"]: f for f in lay.ppc[key]["fields"]}.get(name)
    af = {f["name"]: f for f in lay.a64[key]["fields"]}.get(name)
    if pf is None or af is None or pf["bits"]:
        return None
    return (pf["off"] // 8, af["off"] // 8, key)


def run_object(n):
    """`FZGX_RUN(access, object)` outside MWCC expands to `(*(typeof(access) (*)[1])&(object))[0]`:
    the value is `object`, whatever type `access` names (the retail view). Returns the object
    expression, else None."""
    n = la.strip(n)
    if n is None or n.k != K.ARRAY_SUBSCRIPT_EXPR or len(n.ch) != 2 or la.const(n.ch[1]) != 0:
        return None
    d = la.strip_all(n.ch[0])
    if d is None or d.k != K.UNARY_OPERATOR or la.uop(d) != la.UO_DEREF or not d.ch:
        return None
    a = la.strip_all(d.ch[0])
    if a is None or a.k != K.UNARY_OPERATOR or la.uop(a) != la.UO_ADDROF or not a.ch:
        return None
    t = canon(d.t)
    if t.kind != TK.CONSTANTARRAY or t.get_array_size() != 1:
        return None
    return la.strip(a.ch[0])


def src_info(n, lay, fn):
    """What a pointer expression points into: ('rec', key, ppc base, host base) |
    ('call', name) | ('param', function, index) | None."""
    cur = n
    for _ in range(40):
        cur = la.strip(cur)
        if cur is None:
            return None
        ro = run_object(cur)
        if ro is not None:
            cur = ro
            continue
        if cur.k == K.UNARY_OPERATOR and la.uop(cur) == la.UO_ADDROF and cur.ch:
            inner = la.strip(cur.ch[0])
            if inner is None:
                return None
            ro = run_object(inner)
            if ro is not None:
                inner = ro
            mc = member_chain(inner, lay)
            if mc is not None:
                gkey, po, ao, mkey = mc
                return ("rec", mkey, 0, 0) if mkey else ("rec", gkey, po, ao)
            if inner.k == K.ARRAY_SUBSCRIPT_EXPR and inner.ch:
                base = la.strip(inner.ch[0])
                k = rec_of(base.t) if base is not None else None
                return ("rec", k, 0, 0) if k else None
            k = tkey(strip_arrays(inner.t))
            return ("rec", k, 0, 0) if k else None
        if cur.k == K.BINARY_OPERATOR and la.bop(cur) in (BO.Add, BO.Sub) and len(cur.ch) == 2:
            a, b = la.strip(cur.ch[0]), la.strip(cur.ch[1])
            pa = a is not None and canon(a.t).kind in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY)
            side, other = (a, b) if pa else (b, a)
            if la.bop(cur) == BO.Add and side is not None and canon(side.t).kind == TK.POINTER \
                    and canon(side.t).get_pointee().get_size() == 1:
                off = la.const(other)
                oo = offsetof_pair(other, lay) if off is None else None
                so = la.strip_all(other)
                if la.bop(cur) == BO.Add and off is None and oo is None and so is not None \
                        and so.k.name in ("UNARY_EXPR", "CXX_UNARY_EXPR"):
                    return None   # `(u8 *)p + sizeof(T)`: the view starts after the record, in another object
                if oo is not None or (off and off > 0):   # `(T *)((u8 *)src + K)`: the view starts K bytes into src
                    inner = la.strip(side)
                    if inner is not None and inner.k == K.BINARY_OPERATOR and la.bop(inner) in (BO.Add, BO.Sub) \
                            and len(inner.ch) == 2:
                        ia, ib = la.strip(inner.ch[0]), la.strip(inner.ch[1])
                        iside, iother = (ia, ib) if ia is not None and canon(ia.t).kind == TK.POINTER else (ib, ia)
                        if iside is not None and canon(iside.t).kind == TK.POINTER and la.const(iother) is None \
                                and offsetof_pair(iother, lay) is None:
                            return None   # `(u8 *)&table + i * STRIDE + K`: K bytes into entry i, not into the table
                    base = src_info(side, lay, fn)
                    if base is None or base[0] != "rec" or not base[1] or not lay.both(base[1]):
                        return base
                    if oo is not None:   # `+ offsetof(R, m)`: the member sits at each ABI's own offset
                        if base[1] != oo[2]:
                            return None   # the base is typed as another record than the one the offset names
                        return ("rec", base[1], base[2] + oo[0], base[3] + oo[1])
                    return ("rec", base[1], base[2] + off, base[3] + off)   # the byte count is the same on both ABIs
            cur = side
            continue
        if cur.k == K.CALL_EXPR:
            k = rec_of(cur.t)
            if k:
                return ("rec", k, 0, 0)
            name = callee_name(cur)
            return ("call", name) if name else None
        if cur.k == K.CSTYLE_CAST_EXPR and cur.ch and rec_of(cur.t):
            up = cur.p
            while up is not None and up.k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
                up = up.p
            if up is not None and up.k == K.CSTYLE_CAST_EXPR and is_ptr(up.t) and rec_of(up.t) is None:
                cur = la.operand(cur)   # `(void *)(T *)p`: the record cast is dropped at once
                continue
        k = rec_of(cur.t)
        if k:
            return ("rec", k, 0, 0)
        if cur.k == K.DECL_REF_EXPR:
            r = cur.c.referenced
            if r is not None and r.kind == K.PARM_DECL:
                return ("param", fn.c.spelling, parm_index(fn, r))
            return None
        if cur.k == K.CSTYLE_CAST_EXPR and cur.ch:
            cur = la.operand(cur)
            continue
        return None
    return None


def var_key(c):
    return c.get_usr() or f"{c.location.line}:{c.location.column}:{c.spelling}"


def iterated_vars(fn):
    """Variables used as an iterated pointer: `p++`, `p[i]`, `p + n`, `p += n`."""
    out = set()
    for x in la.walk(fn):
        if x.k == K.UNARY_OPERATOR and la.uop(x) in UO_INC and x.ch:
            v = la.var_of(x.ch[0])
            if v:
                out.add(v)
        elif x.k == K.ARRAY_SUBSCRIPT_EXPR and x.ch:
            v = la.var_of(x.ch[0])
            if v:
                out.add(v)
        elif x.k == K.BINARY_OPERATOR and la.bop(x) in (BO.Add, BO.Sub) and len(x.ch) == 2:
            for side in x.ch:
                v = la.var_of(side)
                if v and is_ptr(la.strip(side).t):
                    out.add(v)
        elif x.k == K.COMPOUND_ASSIGNMENT_OPERATOR and x.ch:
            v = la.var_of(x.ch[0])
            if v:
                out.add(v)
    return out


def up(n):
    """The parent of a node, past parentheses and implicit casts."""
    n = n.p
    while n is not None and n.k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
        n = n.p
    return n


def member_of(n):
    """Name of the member a pointer value `n` is dereferenced for (`n->m`, `(*n).m`, `n[i].m`), else None."""
    p = up(n)
    if p is not None and p.k == K.ARRAY_SUBSCRIPT_EXPR and p.ch and la.strip(p.ch[0]) is la.strip(n):
        p = up(p)
    elif p is not None and p.k == K.UNARY_OPERATOR and la.uop(p) == la.UO_DEREF:
        p = up(p)
    return p.c.spelling if p is not None and p.k == K.MEMBER_REF_EXPR else None


def var_members(fn, var):
    """Top-level members read or written through the pointer variable `var`; None when it is also
    used any other way (passed on, copied, compared...)."""
    out = set()
    for x in la.walk(fn):
        if x.k != K.DECL_REF_EXPR or la.var_of(x) != var:
            continue
        p = up(x)
        if p is None:
            return None
        if (p.k == K.BINARY_OPERATOR and la.bop(p) == BO.Assign and p.ch and la.strip(p.ch[0]) is x) or \
                (p.k == K.UNARY_OPERATOR and la.uop(p) in UO_INC) or \
                (p.k == K.COMPOUND_ASSIGNMENT_OPERATOR and p.ch and la.strip(p.ch[0]) is x):
            continue
        m = member_of(x)
        if m is None:
            return None
        out.add(m)
    return out


def dst_key_of(t):
    """Record key of a pointer type `T *`, else None."""
    t = canon(t)
    if t.kind != TK.POINTER:
        return None
    pt = canon(t.get_pointee())
    return tkey(pt) if pt.kind == TK.RECORD else None


def data_holes(tu, lay):
    """Zero-initialised 32-bit integer slots next to pointer slots in a data unit's record objects
    (flat initialisers only: one initialiser per field)."""
    out = []
    for c in tu.cursor.get_children():
        if c.kind != K.VAR_DECL or not c.is_definition():
            continue
        key = tkey(canon(c.type)) if canon(c.type).kind == TK.RECORD else None
        if key is None or not lay.both(key):
            continue
        fa, fp = lay.a64[key]["fields"], lay.ppc[key]["fields"]
        inits = [x for x in c.get_children() if x.kind == K.INIT_LIST_EXPR]
        if not inits:
            continue
        vals = list(inits[0].get_children())
        if len(vals) != len(fa) or any(f["rec"] or f["count"] or f["bits"] for f in fa):
            continue
        for i, f in enumerate(fa):
            if f["ptr"] or f["size"] != 4 or fp[i]["size"] != 4 or "int" not in f["type"] and f["type"] not in ("u32", "s32"):
                continue
            before = i > 0 and fa[i - 1]["ptr"]
            after = i + 1 < len(fa) and fa[i + 1]["ptr"]
            if not (before or after) or la.const(la.build(vals[i])) != 0:
                continue
            out.append({"key": key, "record": lay.name(key), "field": f["name"], "type": f["type"],
                        "both": bool(before and after), "before": before, "object": c.spelling,
                        "line": c.location.line})
    return out


def per_file(job):
    path, report_as, a64_args, ppc_args = job
    if "index" not in la._worker:
        la._worker["index"] = ci.Index.create()
    idx = la._worker["index"]
    res = {"path": report_as, "events": [], "calls": [], "funcs": {}, "decls": [], "refs": set(), "keys": {},
           "holes": [], "error": None}
    try:
        ppc_tu = idx.parse(path, args=ppc_args)
        a64_tu = idx.parse(path, args=a64_args)
    except ci.TranslationUnitLoadError as e:
        res["error"] = str(e)
        return res
    lay = HostLayouts(la.record_layouts(a64_tu, path), la.record_layouts(ppc_tu, path))
    keys = res["keys"]
    for c in a64_tu.cursor.get_children():
        if c.kind != K.VAR_DECL or c.location.file is None:
            continue
        if c.storage_class == ci.StorageClass.STATIC:
            continue   # internal linkage: not the object another file declares under that name
        t = canon(c.type)
        if t.kind in (TK.INCOMPLETEARRAY, TK.VARIABLEARRAY) or t.get_size() <= 0:
            continue
        rk = tkey(t)
        key_info(lay, rk, keys)
        fname = c.location.file.name
        res["decls"].append({"name": c.spelling, "def": c.is_definition(), "line": c.location.line,
                             "file": report_as if fname == path else (_clang.rel(fname) or fname),
                             "as": t.get_size(), "ps": la.psize(lay, t), "key": rk, "type": c.type.spelling})
    if "/data/" in report_as:
        res["holes"] = data_holes(a64_tu, lay)
    res["named"] = {}
    for key in lay.a64:
        nm = lay.name(key)
        if lay.variant(key) and nm and re.fullmatch(r"\w+", nm) and "unnamed" not in nm:
            key_info(lay, key, keys)
            res["named"][key] = nm
    for c in a64_tu.cursor.get_children():
        if c.kind != K.FUNCTION_DECL or not c.is_definition() or c.location.file is None:
            continue
        if c.location.file.name != path or "fzgx_" in c.spelling:
            continue
        extract_function(la.build(c), lay, res)
        for x in c.walk_preorder():
            if x.kind == K.DECL_REF_EXPR and x.referenced is not None and x.referenced.kind == K.VAR_DECL:
                res["refs"].add(x.spelling)
    return res


per_file = _clang.job_cached(per_file)


STMT_PARENTS = (K.COMPOUND_STMT, K.IF_STMT, K.WHILE_STMT, K.DO_STMT, K.FOR_STMT, K.SWITCH_STMT,
                K.CASE_STMT, K.DECL_STMT, K.NULL_STMT)


class Uses:
    """How the pointers of one function are used: `deref` (member access, `*`, `[]`, arithmetic),
    `escape` (call argument, return, address-of, other expressions); an empty set means the value is
    only stored (or compared). A store into another variable/member carries that destination's uses."""

    def __init__(self, fn):
        self.var, self.mem, self.busy = collections.defaultdict(set), collections.defaultdict(set), set()
        self.nodes = {}
        for x in la.walk(fn):
            if x.k == K.DECL_REF_EXPR and is_ptr(x.t):
                v = la.var_of(x)
                if v:
                    self.nodes.setdefault(("v", v), []).append(x)
            elif x.k == K.MEMBER_REF_EXPR and is_ptr(x.t):
                self.nodes.setdefault(("m", x.c.spelling, dst_key_of(x.t)), []).append(x)

    def of(self, key):
        if key in self.busy:
            return set()
        self.busy.add(key)
        out = set()
        for x in self.nodes.get(key, []):
            out |= self.climb(x)
        self.busy.discard(key)
        return out

    def dest(self, d):
        d = la.strip(d)
        if d is None:
            return {"escape"}
        if d.k == K.DECL_REF_EXPR:
            v = la.var_of(d)
            return self.of(("v", v)) if v else {"escape"}
        if d.k == K.MEMBER_REF_EXPR:
            return self.of(("m", d.c.spelling, dst_key_of(d.t)))
        return {"escape"}

    def climb(self, x):
        cur = x
        while True:
            p = cur.p
            if p is None:
                return {"escape"}
            k = p.k
            if k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
                cur = p
                continue
            if k == K.MEMBER_REF_EXPR or k == K.ARRAY_SUBSCRIPT_EXPR:
                return {"deref"}
            if k == K.UNARY_OPERATOR:
                u = la.uop(p)
                return {"deref"} if u == la.UO_DEREF or u in UO_INC else {"escape"} if u == la.UO_ADDROF else set()
            if k == K.COMPOUND_ASSIGNMENT_OPERATOR:
                return {"deref"} if p.ch and p.ch[0] is cur else {"escape"}
            if k == K.BINARY_OPERATOR:
                b = la.bop(p)
                if b in (BO.Add, BO.Sub):
                    return {"deref"}
                if b == BO.Assign:
                    return set() if p.ch and p.ch[0] is cur else self.dest(p.ch[0])
                if b in (BO.EQ, BO.NE, BO.LT, BO.GT, BO.LE, BO.GE, BO.LAnd, BO.LOr):
                    return set()
                return {"escape"}
            if k == K.VAR_DECL:
                return self.of(("v", var_key(p.c)))
            if k in STMT_PARENTS:
                return set()
            return {"escape"}   # call argument, return, conditional, initialiser list...

    def kind(self, uses):
        return "deref" if "deref" in uses else "escape" if "escape" in uses else "store"


def extract_function(fn, lay, res):
    keys, name = res["keys"], fn.c.spelling
    it = iterated_vars(fn)
    uses = Uses(fn)
    ret_t = canon(fn.c.result_type)
    params = []
    for p in fn.c.get_arguments():
        k = dst_key_of(p.type)
        key_info(lay, k, keys)
        params.append({"key": k, "iter": var_key(p) in it,
                       "use": "deref" if var_key(p) in it else uses.kind(uses.of(("v", var_key(p))))})
    rets = []

    def event(kind, dst_t, src, node, var=None, iter_=False, whole=False, use=None, acc=None):
        dk = dst_key_of(dst_t)
        if dk is None or src is None:
            return
        if src[0] == "rec":
            if src[1] == dk:   # same record (also a byte step through an array of it: `(T *)((u8 *)p + 4)`)
                return
            key_info(lay, src[1], keys)
        key_info(lay, dk, keys)
        if dk not in keys:
            return
        res["events"].append({"kind": kind, "dst": dk, "src": src, "line": node.c.location.line,
                              "func": name, "acc": None if acc is None else sorted(acc),
                              "iter": iter_ or (var is not None and var in it), "whole": whole,
                              "use": "deref" if iter_ or whole or (var is not None and var in it) else use})

    def plain(n):
        s = la.strip(n)
        return s is not None and s.k != K.CSTYLE_CAST_EXPR

    for x in la.walk(fn):
        k = x.k
        if k == K.CSTYLE_CAST_EXPR and x.ch and is_ptr(x.t):
            parent = x.p
            while parent is not None and parent.k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
                parent = parent.p
            iter_, var = False, None
            if parent is not None and parent.k == K.CSTYLE_CAST_EXPR and is_ptr(parent.t) \
                    and rec_of(parent.t) is None:
                continue   # `(void *)(T *)p`: the record cast is dropped at once, nothing reads through it
            if parent is not None and parent.k == K.CALL_EXPR and callee_name(parent) and x is not parent.ch[0]:
                continue   # `f((T *)p)`: the cast only satisfies a prototype; V-param compares the object with f's definition
            if parent is not None:
                if parent.k == K.ARRAY_SUBSCRIPT_EXPR or (
                        parent.k == K.BINARY_OPERATOR and la.bop(parent) in (BO.Add, BO.Sub)) or (
                        parent.k == K.UNARY_OPERATOR and la.uop(parent) in UO_INC):
                    iter_ = True
                elif parent.k == K.VAR_DECL:
                    var = var_key(parent.c)
                elif parent.k == K.BINARY_OPERATOR and la.bop(parent) == BO.Assign and parent.ch \
                        and parent.ch[-1] is x:
                    var = la.var_of(parent.ch[0])
            whole = False
            if parent is not None and parent.k == K.UNARY_OPERATOR and la.uop(parent) == la.UO_DEREF:
                up_ = parent.p
                while up_ is not None and up_.k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
                    up_ = up_.p
                whole = up_ is not None and up_.k not in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR)
            acc = None
            if parent is not None:
                m = member_of(x)
                if m is not None:
                    acc = {m}
                elif var is not None and parent.k in (K.VAR_DECL, K.BINARY_OPERATOR):
                    acc = var_members(fn, var)
            event("cast", x.t, src_info(la.operand(x), lay, fn), x, var, iter_, whole,
                  uses.kind(uses.climb(x)), acc)
        elif k == K.VAR_DECL and x.ch and x.ch[-1].k.is_expression() and is_ptr(x.t) and plain(x.ch[-1]):
            event("init", x.t, src_info(x.ch[-1], lay, fn), x, var_key(x.c),
                  use=uses.kind(uses.of(("v", var_key(x.c)))))
        elif k == K.BINARY_OPERATOR and la.bop(x) == BO.Assign and len(x.ch) == 2 and is_ptr(x.ch[0].t) \
                and plain(x.ch[1]):
            event("assign", x.ch[0].t, src_info(x.ch[1], lay, fn), x, la.var_of(x.ch[0]),
                  use=uses.kind(uses.dest(x.ch[0])))
        elif k == K.RETURN_STMT and x.ch:
            s = src_info(x.ch[0], lay, fn)
            if ret_t.kind == TK.POINTER and plain(x.ch[0]):
                event("return", ret_t, s, x, use="escape")
            if s is not None and s[0] == "rec":
                key_info(lay, s[1], keys)
                rets.append(s)
        elif k == K.CALL_EXPR:
            cn = callee_name(x)
            if not cn:
                continue
            args = list(x.c.get_arguments())
            for i, a in enumerate(x.ch[len(x.ch) - len(args):]):
                if canon(a.t).kind not in (TK.POINTER, TK.CONSTANTARRAY):
                    continue
                b = a
                while True:   # casts at the call site do not change the object passed
                    b0 = la.strip(b)
                    if b0 is None or b0.k != K.CSTYLE_CAST_EXPR or not b0.ch:
                        break
                    b = la.operand(b0)
                s = src_info(b, lay, fn)
                if s is not None and s[0] == "rec":
                    key_info(lay, s[1], keys)
                    res["calls"].append({"callee": cn, "idx": i, "src": s, "line": x.c.location.line,
                                         "func": name})
    res["funcs"][name] = {"params": params, "rets": rets, "line": fn.c.location.line}


# ---------------------------------------------------------------------------------------------
# Evaluation

def compare(U, pb, hb, T, it, whole=False, acc=None):
    """(verdict, notes, conflict, stride, overflow) of viewing record U (the view starts at PowerPC
    offset pb / host offset hb inside it) as T; None when the layouts agree."""
    src = collections.defaultdict(list)
    for po, ao, path, psz, asz, *rest in U["leaves"]:
        if not PAD.search(path.rsplit(".", 1)[-1].split("[")[0]):
            src[po].append((ao, path, psz, asz, bool(rest and rest[0])))
    conflicts, opaque = [], []
    spans = [(l[1], l[1] + l[4]) for l in U["leaves"] if not PAD.search(l[2].rsplit(".", 1)[-1].split("[")[0])]

    def absorbed(c, ao, asz):
        """A pointer slot over a narrower word that sits at the same host offset: the slot's upper half
        lands in alignment padding when no other leaf of U starts inside it."""
        end = c[0] + asz
        return asz > c[3] and not any(s < end and e > c[0] + c[3] for s, e in spans)

    tleaves = [] if whole else T["leaves"]

    def agrees(po, ao, psz, asz, trest):
        cands = src.get(pb + po)
        # an offset agrees, and so does pointer-ness: widths of plain data never differ
        # a byte array whose length follows the ABI (`u8 event[ROB_VIEW_OFF(..)]`) is a filler that
        # holds the words of the other record at the same offset: its width says nothing
        opaque_bytes = bool(trest and trest[0])
        return not cands or any(c[0] - hb == ao and ((c[3] != c[2]) == (asz != psz) or c[4] or opaque_bytes
                                                     or absorbed(c, ao + hb, asz))
                                for c in cands)

    for po, ao, path, psz, asz, *trest in tleaves:
        if PAD.search(path.rsplit(".", 1)[-1].split("[")[0]):
            continue
        if acc is not None and path.split(".")[0].split("[")[0] not in acc:
            continue   # a member this function never touches through the view
        cands = src.get(pb + po)
        if agrees(po, ao, psz, asz, trest):
            continue
        # members of a union overlap: one of them agreeing with the object settles the others
        if any(l[0] == po and l[1] == ao and l is not None and agrees(l[0], l[1], l[3], l[4], l[5:])
               for l in tleaves if l[2] != path):
            continue
        c = cands[0]
        why = (f"`{path}` (+{po:#x}) at {ao:#x}/{asz} in the view, `{c[1]}` at {c[0] - hb:#x}/{c[3]} "
               f"in `{U['name']}`")
        # a wide leaf is an opaque word array, except a pointer slot placed inside plain words of an
        # interior view (`(T *)((u8 *)&g + K)`): the words cannot hold it on the host
        wide = max(psz, c[2]) > 8 and not (pb and asz != psz and c[3] == c[2])
        (opaque if wide else conflicts).append(why)
    pu, au, pt, at = U["ps"], U["as"], T["ps"], T["as"]
    if pb or hb:
        stride, overflow = False, pb + pt <= pu and hb + at > au
    else:
        stride, overflow = pu == pt and au != at, pt <= pu and at > au
    notes = []
    if conflicts:
        notes.append(f"{len(conflicts)} leaf(s) at the same PowerPC offset differ on LP64: "
                     + "; ".join(conflicts[:3]))
    if opaque:
        notes.append(f"{len(opaque)} opaque (array/word) leaf(s) differ, e.g. " + opaque[0])
    if stride:
        notes.append(f"same PowerPC size {pu:#x}, LP64 {au:#x} vs {at:#x}")
    if overflow:
        notes.append(f"the view is {at:#x} bytes on LP64 and fits the object ({au:#x}) only on PowerPC")
    if not notes:
        return None
    # a whole-object copy through a smaller host view moves a prefix (retail's template over a
    # struct that grew pointers) and stays inside both objects
    return ("bad" if conflicts or overflow or (stride and (it or (whole and at > au))) else "info"), notes, bool(conflicts), stride, overflow


def evaluate(results, report_files=None):
    keys, funcs, calls = {}, {}, collections.defaultdict(list)
    for r in results:
        for k, v in r["keys"].items():
            keys.setdefault(k, v)
        for n, f in r["funcs"].items():
            funcs.setdefault(n, (r["path"], f))
        for c in r["calls"]:
            c["file"] = r["path"]
            calls[c["callee"]].append(c)
    findings, seen = [], set()

    def add(check, path, line, func, verdict, msg, **kw):
        sig = (check, path, line, msg)
        if sig not in seen:
            seen.add(sig)
            findings.append({"check": check, "file": path, "line": line, "func": func,
                             "verdict": verdict, "msg": msg, **kw})

    def view_msg(pre, U, s, T, iterated, notes):
        return (f"{pre}`{U['name']}`{' + ' + hex(s[2]) if s[2] else ''} ({U['ps']:#x}/{U['as']:#x}) viewed as "
                f"`{T['name']}` ({T['ps']:#x}/{T['as']:#x}){' [iterated]' if iterated else ''}: " + "; ".join(notes))

    flows = set()   # pairs of record keys a pointer travels between (conversion, argument, declaration)

    def flow(a, b):
        if a and b and a != b:
            flows.add(frozenset((a, b)))

    def only_stored(v, use):
        """A conversion whose result is only stored in this function is `info`: nothing reads it here."""
        if v is not None and v[0] == "bad" and use == "store" and not v[3]:
            return ("info", v[1] + ["the converted pointer is only stored in this function, never dereferenced"],
                    v[2], v[3], v[4])
        return v

    for r in results:
        for e in r["events"]:
            srcs = []
            if e["src"][0] == "rec":
                srcs.append(("V-cast" if e["kind"] == "cast" else "V-conv", e["src"], ""))
            elif e["src"][0] == "call" and e["src"][1] in funcs:
                for s in funcs[e["src"][1]][1]["rets"]:
                    srcs.append(("V-ret", s, f"`{e['src'][1]}` returns "))
            elif e["src"][0] == "param":
                done = set()
                for c in calls.get(e["src"][1], []):
                    if c["idx"] == e["src"][2] and c["src"][1:3] not in done:
                        done.add(c["src"][1:3])
                        srcs.append(("V-param", c["src"], f"argument {e['src'][2]} of `{e['src'][1]}` is "))
            T = keys.get(e["dst"])
            for check, s, pre in srcs:
                U = keys.get(s[1])
                if U is None or T is None or (s[1] == e["dst"] and not s[2]):
                    continue
                flow(s[1], e["dst"])
                v = only_stored(compare(U, s[2], s[3], T, e["iter"], e.get("whole", False), e.get("acc")), e.get("use"))
                if v is None:
                    continue
                add(check, r["path"], e["line"], e["func"], v[0], view_msg(pre, U, s, T, e["iter"], v[1]),
                    src_type=U["name"], view_type=T["name"], via=e["kind"], conflict=v[2], stride=v[3],
                    overflow=v[4], iterated=bool(e["iter"]))
    done = set()
    for name, cs in calls.items():
        if name not in funcs:
            continue
        path, f = funcs[name]
        for c in cs:
            if c["idx"] >= len(f["params"]):
                continue
            p = f["params"][c["idx"]]
            if not p["key"] or (p["key"] == c["src"][1] and not c["src"][2]):
                continue
            sig = (name, c["idx"], c["src"][1], c["src"][2])
            U, T = keys.get(c["src"][1]), keys.get(p["key"])
            if sig in done or U is None or T is None:
                continue
            done.add(sig)
            flow(c["src"][1], p["key"])
            v = only_stored(compare(U, c["src"][2], c["src"][3], T, p["iter"]), p.get("use"))
            if v is None:
                continue
            add("V-param", c["file"], c["line"], c["func"], v[0],
                f"argument {c['idx']} of `{name}` is `{U['name']}` ({U['ps']:#x}/{U['as']:#x}) but the definition "
                f"({path}:{f['line']}) takes `{T['name']}` ({T['ps']:#x}/{T['as']:#x})"
                f"{' [iterated]' if p['iter'] else ''}: " + "; ".join(v[1]),
                src_type=U["name"], view_type=T["name"], via="argument", conflict=v[2], stride=v[3],
                overflow=v[4], iterated=bool(p["iter"]), def_file=path)
    decls = collections.defaultdict(list)
    refs = {r["path"]: r.get("refs") for r in results if r.get("refs") is not None}
    for r in results:
        for d in r["decls"]:
            decls[d["name"]].append(d)
    for name, ds in decls.items():
        defs = [d for d in ds if d["def"]]
        if not defs:
            continue
        D = defs[0]
        for e in ds:
            if e["def"] or D["ps"] < 0:
                continue
            if e["file"] in refs and name not in refs[e["file"]]:
                continue   # a local extern no function of the file names: nothing reads it through that type
            if e["as"] > D["as"] and e["ps"] <= D["ps"]:
                add("V-decl", e["file"], e["line"], "", "bad",
                    f"`{name}` is declared as `{e['type']}` ({e['ps']:#x}/{e['as']:#x}) but defined as "
                    f"`{D['type']}` ({D['ps']:#x}/{D['as']:#x}) at {D['file']}:{D['line']}: the definition is "
                    f"{e['as'] - D['as']:#x} bytes shorter than its readers' type on LP64",
                    src_type=D["type"], view_type=e["type"], via="decl", conflict=False, stride=False,
                    overflow=True, iterated=False)
            elif e["key"] and D["key"] and e["key"] != D["key"]:
                flow(e["key"], D["key"])
                U, T = keys.get(D["key"]), keys.get(e["key"])
                v = compare(U, 0, 0, T, True) if U and T else None
                if v is not None and v[2]:
                    add("V-decl", e["file"], e["line"], "", v[0],
                        f"`{name}` is declared as `{T['name']}` but defined as `{U['name']}` "
                        f"({D['file']}:{D['line']}): " + "; ".join(v[1]), src_type=U["name"],
                        view_type=T["name"], via="decl", conflict=True, stride=v[3], overflow=v[4],
                        iterated=False)
    twins = collections.defaultdict(dict)
    for r in results:
        for key, nm in r.get("named", {}).items():
            if key in keys:
                twins[nm].setdefault(key, r["path"])
    for nm, ks in twins.items():
        if len(ks) < 2:
            continue
        sigs = {}
        for key, path in ks.items():
            sigs.setdefault(tuple((l[0], l[1], l[3] != l[4]) for l in keys[key]["leaves"]) + (keys[key]["as"],),
                            []).append((key, path))
        groups = sorted(sigs.values(), key=lambda g: sorted(g, key=lambda kp: kp[1])[0][1])
        reps = [sorted(g, key=lambda kp: kp[1])[0] for g in groups]
        for i, (k1, p1) in enumerate(reps):
            for j in range(i + 1, len(reps)):
                k2, p2 = reps[j]
                U, T = keys[k1], keys[k2]
                if U["ps"] != T["ps"]:
                    continue   # unrelated records sharing a common name
                if not any(frozenset((a[0], b[0])) in flows for a in groups[i] for b in groups[j]):
                    continue   # homonyms that never exchange a pointer
                v = compare(U, 0, 0, T, True) or compare(T, 0, 0, U, True)
                if v is None or not (v[2] or v[3]):
                    continue
                line = int(k2.rsplit(":", 2)[1])
                add("V-twin", _clang.rel(k2.rsplit(":", 2)[0]) or k2, line, nm, "bad",
                    f"two records named `{nm}`: {k1.rsplit(':', 2)[0].replace(str(ROOT) + '/', '')}:{k1.rsplit(':', 2)[1]} "
                    f"({U['ps']:#x}/{U['as']:#x}) and {p2}:{line} ({T['ps']:#x}/{T['as']:#x}) agree on PowerPC "
                    "and not on LP64: " + "; ".join(v[1]), src_type=nm, view_type=nm, via="twin",
                    conflict=v[2], stride=v[3], overflow=v[4], iterated=False)
    holes = {}
    for r in results:
        for h in r["holes"]:
            holes.setdefault((h["object"], h["field"]), (r["path"], h))
    for (obj, field), (path, h) in sorted(holes.items()):
        add("V-hole", path, h["line"], obj, "bad" if h["both"] else "info",
            f"`{obj}.{field}` ({h['type']}, initialised to 0) sits "
            + ("between two pointer slots" if h["both"] else
               "right after a pointer slot" if h["before"] else "right before a pointer slot")
            + ": a NULL pointer slot typed as a 32-bit word is 4 bytes on the console, 8 on LP64",
            src_type=h["record"], view_type=h["type"], via="data", conflict=True, stride=False,
            overflow=False, iterated=False)
    if report_files is not None:
        findings = [f for f in findings if f["file"] in report_files or f.get("def_file") in report_files]
    findings.sort(key=lambda f: (f["verdict"] != "bad", not f.get("iterated"), f["check"], f["file"], f["line"]))
    return findings


# ---------------------------------------------------------------------------------------------

def main():
    port = Path(opt("--port") or os.environ.get("FZGX_PORT") or ROOT / ".fzgx/portable/port")
    root = Path(opt("--root", str(ROOT))).resolve()
    port_inc = opt("--port-include", str(port / "build/probe/include"))
    common = portflags.clang_front(port) + ["-I", str(root / "include"), "-I", port_inc, *portflags.version_defines("GFZE01"), "-ferror-limit=0", "-w"]
    extra, index = opts("--file"), opt("--index")
    jobs, results, report_files = [], [], None
    if extra:
        if index:
            results = pickle.loads(Path(index).read_bytes())
            report_files = set()
        repl = {}
        for spec in extra:
            src, _, as_ = spec.partition("=")
            as_ = as_ or _clang.rel(str(Path(src).resolve())) or src
            repl[as_] = str(Path(src).resolve())
            REAL[as_] = repl[as_]
        if index:
            report_files = set(repl)
        results = [r for r in results if r["path"] not in repl]
        for as_, src in repl.items():
            inc = ["-I", str(ROOT / "src" / Path(as_).parent)]
            jobs.append((src, as_, ["--target=aarch64-none-elf"] + common + inc,
                         ["--target=powerpc-none-eabi"] + common + inc))
    else:
        rels = _clang.source_files([], data=True)        # --only narrows the rows, not the parse: a view is judged against the definition in another file (r790)
        for r in rels:
            if (ROOT / r).exists():
                jobs.append((str(ROOT / r), r, ["--target=aarch64-none-elf"] + common,
                             ["--target=powerpc-none-eabi"] + common))
    if "--all-files" in sys.argv:
        report_files = None
    njobs = int(opt("--jobs", os.cpu_count() or 1))
    pool = None
    if njobs <= 1 or len(jobs) <= 1:
        it = map(per_file, jobs)
    else:
        pool = multiprocessing.get_context("fork").Pool(njobs)
        it = pool.imap(per_file, jobs, chunksize=2)
    try:
        for n, r in enumerate(it, 1):
            if n % 250 == 0:
                print(f"{n}/{len(jobs)} files", file=sys.stderr)
            if r.get("error"):
                print(f"parse error {r['path']}: {r['error']}", file=sys.stderr)
            results.append(r)
    finally:
        if pool is not None:
            pool.close()
            pool.join()
    if opt("--raw"):
        Path(opt("--raw")).write_bytes(pickle.dumps(results))
    findings = evaluate(results, report_files)
    if opt("--only") and not extra:
        findings = [f for f in findings if opt("--only") in f["file"]]
    want = opt("--verdict", "all")
    if want != "all":
        findings = [f for f in findings if f["verdict"] == want]
    report(findings)


REAL = {}   # reported path -> file actually parsed (--file copies)


def snippet(f):
    for p in ([Path(REAL[f["file"]])] if f["file"] in REAL else []) + [ROOT / f["file"], ROOT / "src" / f["file"]]:
        if p.exists():
            try:
                return p.read_text(errors="replace").splitlines()[f["line"] - 1].strip()[:140]
            except IndexError:
                return ""
    return ""


def report(findings):
    for f in findings:
        f["code"] = snippet(f)
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(findings, indent=1))
    by = collections.Counter((f["check"], f["verdict"]) for f in findings)
    lines = ["# view_audit", "", f"{len(findings)} finding(s): "
             + ", ".join(f"{c}/{v} {n}" for (c, v), n in sorted(by.items())), ""]
    for f in findings:
        lines.append(f"- [{f['check']}/{f['verdict']}] {f['file']}:{f['line']} {f['func']}: {f['msg']}"
                     + (f"\n    `{f['code']}`" if f["code"] else ""))
    text = "\n".join(lines) + "\n"
    if opt("--md"):
        Path(opt("--md")).write_text(text)
    print(text if len(findings) <= 60 else "\n".join(lines[:3]) + "\n... (see --md/--json)")


if __name__ == "__main__":
    main()
