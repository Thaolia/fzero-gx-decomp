#!/usr/bin/env python3
"""Pointer truncation value-flow audit: a pointer kept in an integer narrower than a pointer on LP64
and, when the value is read back, converted to a pointer again.

Built from the port's M-116 (avload.c: the loader's open callback returns a pointer to image data and
the caller kept it in an `s32`, `temp_r28`, then handed it to the size/read/close callbacks) and the
older handle fixes (M-110 car.c `CarInitEvent.runtime`, M-096, M-100). On the console the image
(.data/.bss/.rodata, string literals, functions) is loaded above 4 GiB with ASLR and the heap/arena is
also above 4 GiB; Ryujinx loads the image below 4 GiB, so a cut image pointer worked there and
crashes on the console. Every pointer that round-trips through a 32-bit integer without
FZGX_MMU_HANDLE/FZGX_MMU_ADDR is a console crash.

Model. libclang parses every file the GFZE01 build compiles (data units included, host branch).
Each expression becomes a small descriptor (leaves: a pointer value with an origin, or a read of a
named location); a fixpoint over named locations (global, local, `struct.member`, array slot, parameter
`P:fn:i`, result `R:fn`) computes which locations hold a pointer (state P) and which hold a pointer
already cut to fewer than 64 bits (state N, tagged with the site that cut it and the pointer's origin).
Origins: `image` (address of a global, an array, a string literal, a function), `heap` (result of an
allocator-named call), `stack`, `call` (any other pointer-returning call), `ptr` (a pointer variable of
unknown provenance). Indirect calls are resolved with fnptr_audit's function-pointer flow, so a cast
`((s32 (*)())(slot))()` whose installed callee returns a pointer cuts it at the call.
  T-roundtrip (HIGH)  an N value reaches a conversion integer -> pointer (explicit or implicit), an
                      argument of FZGX_MMU_ADDR (it returns an unregistered value unchanged), or an
                      argument of an indirect call whose resolved callee takes a pointer there. The row
                      names both ends (cut site, use site) and the origin; `image` ranks first.
  T-narrow (MED/LOW)  a pointer-valued expression is converted to an integer narrower than a pointer
                      (explicit cast, implicit conversion, unprototyped argument to a narrow
                      parameter) and no read-back was found. MED when the value lands in a global, a
                      member, an array slot, a parameter, a result or an argument of a call; LOW when it
                      stays in a local or an expression (`--all` lists LOW).
Not tracked (handled as cleaned): FZGX_MMU_HANDLE/FZGX_MMU_ADDR (calls: the pointer is not narrowed in
the host branch), constants (hardware registers, FZGX_ADDR_*), pointer differences, `& small-mask`
alignments, comparisons, products, quotients, remainders and conditions of tests.
Known false positives (every one met in the whole-tree triage, see the report): a register variable
that holds a pointer and later an integer (the lifter's `v0`; the solver orders the assignments of a
local by source position and lets an unconditional assignment of the same block overwrite the older
ones, branches and loops are not followed); one union-like field or command argument carrying a
pointer for one command type and an integer for another (`LoadCommand.arg0`); an integer carried in
a `void *`/`uptr` variable (the sound car index, SND_CAR_INDEX); a value cut and then overwritten;
code the port replaces (src/dol/os/OSLink.c, the page-table functions of src/dol/av/mmu.c) and the
AR/ARQ, VI, EXI, DSP-mail and GX FIFO code that hands physical or ARAM addresses to hardware
(skipped by name).
Not covered: values read back through raw offsets (`*(u32 *)((u8 *)p + 8)` against a member store),
through `*p` of an untyped pointer, memcpy of a record, disc data, callbacks stored in non-constant
data. A conversion of an N value that goes back to an integer is not a use.
Overlap with the older audits (measured on HEAD, 81 rows with --all): 50 rows sit on a line lp64_audit.py B
(clang's -Wshorten-64-to-32 and pointer casts) also reports and 47 on a handle_audit.py H-narrow row:
those audits report the narrowing conversion itself; they do not pair it with the read-back, do not
follow an installed function pointer's result (M-116's `temp_r28` is `s32 x = ((s32 (*)())slot)()`: no
pointer expression in the text, neither sees it), and do not tell image from heap. trunc_audit adds the
paired T-roundtrip rows, the cuts through indirect-call results and unprototyped arguments, and drops
what those two list as noise (a `uptr` that only ever holds integers, address halves for DMA registers).

Validated: `git show 1fe5cabb~1:src/dol/av/avload.c` (pass `src/dol/av/avload.c=OLD.c`) reports
`fn_80070F44` and `fn_80071484` (T-roundtrip: the cut of the open callback's result, the use as the
pointer parameter of the size/read/close callbacks); HEAD does not. `git show 4f18cdfd~1:src/rel/main_rel/car.c`
is not found: M-110 was a retail-sized record copy (copy_audit.py), the pointer was never narrowed in
the text. M-100 (`fn_1_DCBF4(s32 type, s32 data)` called through a hook table with a pointer) needs the
hook's caller: handle_audit.py H-hook.

Usage (from the repository root):
    python3 tools/portable/trunc_audit.py [--only SUBSTR] [--jobs N] [--all] [--json OUT] [--md OUT]
        [--raw OUT.pickle | --from-raw IN.pickle] [FILE.c ...] [TREE.c=OLDCOPY.c ...]
(--raw saves the per-file facts, --from-raw re-runs the solver only: a whole-tree parse takes minutes.
TREE.c=OLDCOPY.c scans OLDCOPY.c in place of TREE.c: validation on a pre-fix text; FILE.c arguments
narrow the report, the whole tree is still parsed for the cross-file flow.)
"""
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import fnptr_audit as FA  # noqa: E402
import _only  # noqa: E402
from _clang import K, ci, rel, scan, source_files  # noqa: E402
from stack_audit import binop, unop  # noqa: E402

TK = ci.TypeKind
SUBST = FA.SUBST
ALLOC_RE = re.compile(r"[Aa]lloc|Heap|^new_|Create|Dup")
MMU_ADDR = "fzgx_platform_mmu_address"
MMU_HANDLE = "fzgx_platform_mmu_handle"
VALUE_BIN = {"+", "-", "Or", "Xor", "And", "Shl", "Shr", ","}
PRINT_RE = re.compile(r"printf|OSReport|OSPanic|Report|Printf|puts|DEBUG|debug")
ORIGIN_RANK = {"image": 0, "heap": 1, "stack": 2, "call": 3, "ptr": 4, "restored": 5}


def tcls(t):
    """'ptr', 'i<size>' (integer, enum), 'f', 'b' (bool) or '?'."""
    c = t.get_canonical()
    k = c.kind
    if k in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY, TK.FUNCTIONPROTO,
             TK.FUNCTIONNOPROTO):
        return "ptr"
    if k == TK.BOOL:
        return "b"
    if k == TK.ENUM or TK.CHAR_U.value <= k.value <= TK.INT128.value:
        return "i%d" % max(c.get_size(), 0)
    if k in (TK.FLOAT, TK.DOUBLE, TK.LONGDOUBLE):
        return "f"
    return "?"


def narrow_c(c):
    return c[0] == "i" and 0 < int(c[1:]) < 8


def wide_int(c):
    return c[0] == "i" and int(c[1:]) >= 8


def intlit(c):
    """Integer value of a literal/negated literal/cast of one, else None."""
    c = FA.strip(c) if hasattr(FA, "strip") else c
    while c is not None and c.kind in (K.CSTYLE_CAST_EXPR, K.PAREN_EXPR, K.UNEXPOSED_EXPR):
        kids = list(c.get_children())
        if not kids:
            return None
        c = kids[-1]
    if c is not None and c.kind in (K.INTEGER_LITERAL, K.CHARACTER_LITERAL):
        for t in c.get_tokens():
            try:
                return int(t.spelling.rstrip("uUlL"), 0)
            except ValueError:
                return None
    return None


def kids_of(c):
    return [k for k in c.get_children() if k.kind not in (K.TYPE_REF, K.UNEXPOSED_ATTR)]


_FILE = {"path": "", "statics": set()}


def fkey(kind, name, i=None):
    """Location key of a parameter (`P`) or result (`R`) of a function: a static function is per file."""
    base = f"{_FILE['path']}:{name}" if name in _FILE["statics"] else name
    return f"{kind}:{base}" + (f":{i}" if i is not None else "")


def null_based(c):
    """True for `((T *)0)->member...` (an lvalue based on the null pointer)."""
    while c is not None and c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR, K.MEMBER_REF_EXPR,
                                       K.ARRAY_SUBSCRIPT_EXPR):
        ks = list(c.get_children())
        if not ks:
            return False
        c = ks[-1] if c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR) else ks[0]
    return c is not None and c.kind in (K.INTEGER_LITERAL,)


def strip_lit(c):
    """True when the expression is a string literal (possibly parenthesised or cast)."""
    while c is not None and c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
        ks = list(c.get_children())
        if not ks:
            return False
        c = ks[-1]
    return c is not None and c.kind == K.STRING_LITERAL


def epos(c):
    """(line, column) of the start of an expression: order of an assignment against a read."""
    s = c.extent.start
    return (s.line, s.column)


def site_of(c):
    f = c.location.file
    name = f.name if f else ""
    return (FA.lab(name) or name, c.location.line, c.location.column)


def root_object(c):
    """('image'|'stack'|'ptr', name) of the object an lvalue designates."""
    while c is not None:
        if c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
            ks = list(c.get_children())
            c = ks[-1] if ks else None
        elif c.kind == K.MEMBER_REF_EXPR:
            ks = list(c.get_children())
            if not ks:
                return ("ptr", "")
            b = ks[0]
            if tcls(b.type) == "ptr":
                return ("ptr", c.spelling)
            c = b
        elif c.kind == K.ARRAY_SUBSCRIPT_EXPR:
            ks = list(c.get_children())
            if not ks:
                return ("ptr", "")
            if tcls(ks[0].type) == "ptr" and ks[0].type.get_canonical().kind == TK.POINTER:
                return ("ptr", "")
            c = ks[0]
        elif c.kind == K.DECL_REF_EXPR:
            r = c.referenced
            if r is None:
                return ("ptr", "")
            if r.kind == K.FUNCTION_DECL:
                return ("image", r.spelling)
            if r.kind == K.VAR_DECL:
                if r.semantic_parent is not None and r.semantic_parent.kind == K.TRANSLATION_UNIT or \
                        r.storage_class == ci.StorageClass.STATIC:
                    return ("image", r.spelling)
                return ("stack", r.spelling)
            return ("ptr", r.spelling)
        elif c.kind == K.UNARY_OPERATOR and unop(c) == "*":
            return ("ptr", "")
        else:
            return ("ptr", "")
    return ("ptr", "")


def key_of(c, path, fn):
    """Named location of an lvalue: (key, isptr, narrow) or None."""
    while c is not None and c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
        ks = list(c.get_children())
        if len(ks) != 1:
            break
        c = ks[0]
    if c is None:
        return None
    t = tcls(c.type)
    if c.kind == K.DECL_REF_EXPR:
        r = c.referenced
        if r is None:
            return None
        if r.kind == K.PARM_DECL:
            par = r.semantic_parent
            names = [a.spelling for a in par.get_arguments()] if par is not None else []
            i = names.index(r.spelling) if r.spelling in names else -1
            return (fkey("P", par.spelling if par else fn, i), t)
        if r.kind == K.VAR_DECL:
            if (r.semantic_parent is not None and r.semantic_parent.kind == K.TRANSLATION_UNIT):
                return ("G:" + r.spelling, t)
            if r.storage_class == ci.StorageClass.STATIC:
                return (f"S:{fn}:{r.spelling}", t)
            return (f"L:{path}:{fn}:{r.spelling}@{r.location.line}", t)
        return None
    if c.kind == K.MEMBER_REF_EXPR:
        r = c.referenced
        if r is None:
            return None
        par = r.semantic_parent
        pn = (par.spelling or par.type.spelling) if par is not None else "?"
        return (f"M:{pn}.{r.spelling}", t)
    if c.kind == K.ARRAY_SUBSCRIPT_EXPR:
        ks = list(c.get_children())
        if len(ks) != 2:
            return None
        base = ks[0]
        while base is not None and base.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
            bk = list(base.get_children())
            if len(bk) != 1:
                break
            base = bk[0]
        if base is None or base.kind not in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR):
            return None
        if base.type.get_canonical().kind == TK.POINTER or (
                base.kind == K.DECL_REF_EXPR and base.referenced is not None
                and base.referenced.kind == K.PARM_DECL):
            return None      # p[i] is a load through the pointer, not a slot of the named object
        b = key_of(base, path, fn)
        return (b[0], t) if b else None
    return None


def per_file(tu, path):
    out = FA.per_file(tu, path)         # function-pointer flow: defs/decls/facts/edges/sites
    out["path"] = path
    _FILE["path"] = path
    _FILE["statics"] = {c.spelling for c in tu.cursor.get_children()
                        if c.kind == K.FUNCTION_DECL and c.storage_class == ci.StorageClass.STATIC}
    out["statics"] = set(_FILE["statics"])
    out.update({"flows": [], "narrows": [], "uses": [], "icargs": [], "returns": {}, "inl": set()})
    fpath = FA.lab(path)

    def desc(c, ctx):
        """Descriptor of the value of expression c (None when it carries no pointer)."""
        path_, fn = ctx
        if c is None:
            return None
        k = c.kind
        if k == K.PAREN_EXPR:
            ks = list(c.get_children())
            return desc(ks[-1], ctx) if ks else None
        if k in (K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
            ks = kids_of(c)
            if not ks:
                return None
            kid = ks[-1]
            tt, st = tcls(c.type), tcls(kid.type)
            sub = desc(kid, ctx)
            if sub is None:
                return None
            if narrow_c(tt) and (st == "ptr" or wide_int(st)):
                return ("N", sub, site_of(c))
            if tt == "ptr" and st[0] == "i":
                return ("U", sub, site_of(c))
            return sub
        if k == K.DECL_REF_EXPR:
            r = c.referenced
            if r is None:
                return None
            if r.kind == K.FUNCTION_DECL:
                return ("P", "image", r.spelling)
            if r.kind in (K.VAR_DECL, K.PARM_DECL):
                if tcls(c.type) == "ptr" and c.type.get_canonical().kind in (
                        TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY):
                    o = root_object(c)
                    return ("P", o[0], o[1])
                kk = key_of(c, path_, fn)
                return ("K", kk[0], kk[1] == "ptr", epos(c)) if kk else None
            return None
        if k in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
            if tcls(c.type) == "ptr" and c.type.get_canonical().kind in (
                    TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY):
                o = root_object(c)
                return ("P", o[0], o[1])
            kk = key_of(c, path_, fn)
            return ("K", kk[0], kk[1] == "ptr", epos(c)) if kk else None
        if k == K.STRING_LITERAL:
            return ("P", "image", "string")
        if k == K.UNARY_OPERATOR:
            op = unop(c)
            ks = list(c.get_children())
            if op == "&" and ks:
                if null_based(ks[0]):
                    return None      # `&((T *)0)->member`: an offsetof spelling, a constant
                o = root_object(ks[0])
                return ("P", o[0], o[1])
            return None
        if k in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR):
            op = binop(c)
            ks = list(c.get_children())
            if len(ks) != 2:
                return None
            l, r = ks
            if op == "=":
                return desc(r, ctx)
            if op in ("+=", "-=", "|=", "^="):
                return desc(r, ctx)
            if op == ",":
                return desc(r, ctx)
            if op not in VALUE_BIN:
                return None
            if op == "And":
                a, b = intlit(l), intlit(r)
                if (a is not None and 0 <= a <= 0xFFFF) or (b is not None and 0 <= b <= 0xFFFF):
                    return None
            if op == "-":
                lc, rc = tcls(l.type), tcls(r.type)
                dl, dr = desc(l, ctx), desc(r, ctx)
                if lc == "ptr" and rc == "ptr":
                    return None
                if dl is not None and dr is not None and lc != "ptr":
                    return ("D", dl, dr)
                return dl
            if op in ("Shl", "Shr"):
                return None      # a half of an address (DMA registers) or a scaled index, not the address
            parts = [x for x in (desc(l, ctx), desc(r, ctx)) if x is not None]
            return ("A", parts) if parts else None
        if k == K.CONDITIONAL_OPERATOR:
            ks = list(c.get_children())
            parts = [x for x in (desc(q, ctx) for q in ks[1:]) if x is not None]
            return ("A", parts) if parts else None
        if k == K.CALL_EXPR:
            return call_desc(c, ctx)
        return None

    def call_desc(c, ctx):
        path_, fn = ctx
        ks = list(c.get_children())
        if not ks:
            return None
        callee = c.referenced
        core = ks[0]
        while core is not None and core.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
            kk = list(core.get_children())
            if not kk:
                break
            core = kk[-1]
        name = None
        if core is not None and core.kind == K.DECL_REF_EXPR and core.referenced is not None \
                and core.referenced.kind == K.FUNCTION_DECL:
            name = core.referenced.spelling
        rt = tcls(c.type)
        if name == MMU_ADDR:
            for a in c.get_arguments():
                d = desc(a, ctx)
                if d is not None:
                    out["uses"].append({"site": site_of(c), "fn": fn, "d": d, "kind": "FZGX_MMU_ADDR argument"})
            return None
        if name == MMU_HANDLE:
            return None
        if name is not None:
            parts = []
            if rt == "ptr":
                parts.append(("P", "heap" if ALLOC_RE.search(name) else "call", name))
            parts.append(("K", fkey("R", name), False, None))
            return ("A", parts)
        # indirect call: resolved later through the function-pointer flow
        parts = []
        args = list(c.get_arguments())
        for i, a in enumerate(args):
            d = desc(a, ctx)
            if d is not None:
                out["icargs"].append({"site": site_of(c), "key": (fpath, c.location.line, c.location.column),
                                      "i": i, "d": d, "fn": fn})
        return ("IC", (fpath, c.location.line, c.location.column), narrow_c(rt), site_of(c))

    def landing(anc):
        """What the value finally lands in: (kind, label). anc is the ancestor list, innermost last."""
        i = len(anc) - 1
        while i >= 0:
            a = anc[i]
            if a.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
                i -= 1
                continue
            if a.kind == K.BINARY_OPERATOR:
                op = binop(a)
                ks = list(a.get_children())
                if op == "And" and any((intlit(q) is not None and 0 <= intlit(q) <= 0xFFFF) for q in ks):
                    return ("drop", "alignment mask")
                if op in VALUE_BIN or op == "=":
                    if op == "=" and ks:
                        kk = key_of(ks[0], None, "")
                        if kk is None:
                            return ("expr", "store through a pointer")
                        return (kk[0].split(":")[0], kk[0])
                    i -= 1
                    continue
                return ("drop", "arithmetic/comparison")
            if a.kind == K.COMPOUND_ASSIGNMENT_OPERATOR:
                return ("expr", "compound assignment")
            if a.kind == K.CONDITIONAL_OPERATOR:
                i -= 1
                continue
            if a.kind == K.VAR_DECL:
                scope = "G" if (a.semantic_parent is not None and a.semantic_parent.kind == K.TRANSLATION_UNIT) else "L"
                return (scope, a.spelling)
            if a.kind == K.CALL_EXPR:
                ref = a.referenced
                nm = a.spelling or ""
                if PRINT_RE.search(nm):
                    return ("drop", "print argument")
                return ("arg", nm or "indirect call")
            if a.kind == K.RETURN_STMT:
                return ("R", "return")
            if a.kind in (K.INIT_LIST_EXPR,):
                return ("init", "initializer")
            if a.kind in (K.IF_STMT, K.WHILE_STMT, K.DO_STMT, K.FOR_STMT, K.SWITCH_STMT):
                return ("drop", "condition")
            return ("expr", a.kind.name)
        return ("expr", "")

    stmtinfo = {"v": (None, None)}

    def stmt_info(n, anc):
        """(block extent, end of statement) when n is a statement of a compound block: it runs unconditionally."""
        par = anc[-1] if anc else None
        if n.kind == K.VAR_DECL and par is not None and par.kind == K.DECL_STMT:
            par = anc[-2] if len(anc) > 1 else None
        end = (n.extent.end.line, n.extent.end.column)
        if par is not None and par.kind == K.COMPOUND_STMT:
            e = par.extent
            return ((e.start.line, e.start.column), (e.end.line, e.end.column)), end
        return None, end

    def record_flow(dst, expr, ctx, c, narrow_dst, plain=False):
        d = desc(expr, ctx)
        if d is not None:
            out["flows"].append((dst, d, site_of(c), narrow_dst, epos(c)) + stmtinfo["v"])
        elif plain and dst[:2] in ("L:", "S:"):
            out["flows"].append((dst, ("Z",), site_of(c), narrow_dst, epos(c)) + stmtinfo["v"])   # a non-pointer assignment: mixed use

    def init_list(base, t, node, ctx, c):
        ct = t.get_canonical()
        ks = list(node.get_children())
        if ct.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            et = ct.element_type
            for q in ks:
                if q.kind == K.INIT_LIST_EXPR:
                    init_list(base, et, q, ctx, c)
                else:
                    record_flow(base, q, ctx, c, narrow_c(tcls(et)))
        elif ct.kind == TK.RECORD:
            fields = list(ct.get_fields())
            for pos, q in enumerate(ks):
                if pos >= len(fields):
                    break
                f = fields[pos]
                par = f.semantic_parent
                key = f"M:{(par.spelling or par.type.spelling) if par is not None else '?'}.{f.spelling}"
                if q.kind == K.INIT_LIST_EXPR:
                    init_list(key, f.type, q, ctx, c)
                else:
                    record_flow(key, q, ctx, c, narrow_c(tcls(f.type)))

    def visit(n, anc, path_, fn):
        ctx = (path_, fn)
        k = n.kind
        if k in (K.VAR_DECL, K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR, K.CALL_EXPR, K.RETURN_STMT):
            stmtinfo["v"] = stmt_info(n, anc)
        if k == K.FUNCTION_DECL and n.is_definition() and n.location.file is not None:
            fn = n.spelling
            ctx = (path_, fn)
            for i, p in enumerate(n.get_arguments()):
                pass
        if k == K.VAR_DECL:
            ks = [q for q in n.get_children() if q.kind not in (K.TYPE_REF, K.UNEXPOSED_ATTR, K.PARM_DECL)]
            if ks and ks[-1].kind not in (K.TYPE_REF,):
                top = n.semantic_parent is not None and n.semantic_parent.kind == K.TRANSLATION_UNIT
                key = (("G:" + n.spelling) if top else
                       (f"S:{fn}:{n.spelling}" if n.storage_class == ci.StorageClass.STATIC
                        else f"L:{path_}:{fn}:{n.spelling}@{n.location.line}"))
                v = ks[-1]
                if tcls(n.type) == "ptr" and n.type.get_canonical().kind in (
                        TK.CONSTANTARRAY, TK.INCOMPLETEARRAY) and strip_lit(v):
                    pass            # `char buf[] = "text"` copies characters, no address is stored
                elif v.kind == K.INIT_LIST_EXPR:
                    init_list(key, n.type, v, ctx, n)
                else:
                    et = n.type
                    record_flow(key, v, ctx, n, narrow_c(tcls(et)), True)
        elif k == K.BINARY_OPERATOR and binop(n) == "=":
            ks = list(n.get_children())
            if len(ks) == 2:
                kk = key_of(ks[0], path_, fn)
                if kk:
                    record_flow(kk[0], ks[1], ctx, n, narrow_c(tcls(ks[0].type)), True)
        elif k == K.COMPOUND_ASSIGNMENT_OPERATOR and binop(n) in ("+=", "-=", "|=", "^="):
            ks = list(n.get_children())
            if len(ks) == 2:
                kk = key_of(ks[0], path_, fn)
                stmtinfo["v"] = (None, stmtinfo["v"][1])      # `v += x` keeps the older value of v
                if kk and binop(n) == "-=" and tcls(ks[1].type) == "ptr" or (
                        kk and binop(n) == "-=" and desc(ks[1], ctx) is not None):
                    # `v -= address`: v becomes a distance, not an address
                    out["flows"].append((kk[0], ("Z",), site_of(n), False, epos(n), None, stmtinfo["v"][1]))
                elif kk:
                    record_flow(kk[0], ks[1], ctx, n, narrow_c(tcls(ks[0].type)))
        elif k == K.CALL_EXPR:
            ks = list(n.get_children())
            core = ks[0] if ks else None
            while core is not None and core.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
                kk = list(core.get_children())
                if not kk:
                    break
                core = kk[-1]
            if core is not None and core.kind == K.DECL_REF_EXPR and core.referenced is not None \
                    and core.referenced.kind == K.FUNCTION_DECL and core.referenced.spelling not in (MMU_ADDR, MMU_HANDLE):
                nm = core.referenced.spelling
                for i, a in enumerate(n.get_arguments()):
                    record_flow(fkey("P", nm, i), a, ctx, n, None)
            if core is not None and core.kind == K.DECL_REF_EXPR and core.referenced is not None \
                    and core.referenced.spelling == MMU_ADDR:
                call_desc(n, ctx)
            if core is not None and not (core.kind == K.DECL_REF_EXPR and core.referenced is not None
                                         and core.referenced.kind == K.FUNCTION_DECL):
                call_desc(n, ctx)
                if narrow_c(tcls(n.type)):
                    out["narrows"].append({"site": site_of(n), "fn": fn, "land": landing(anc),
                                           "d": ("IC", (fpath, n.location.line, n.location.column), False, site_of(n)),
                                           "text": " ".join(t.spelling for t in n.get_tokens())[:80],
                                           "ty": n.type.spelling})
        elif k == K.RETURN_STMT and fn:
            ks = list(n.get_children())
            if ks:
                record_flow(fkey("R", fn), ks[0], ctx, n, None)
        if k in (K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
            ks = kids_of(n)
            if ks:
                tt, st = tcls(n.type), tcls(ks[-1].type)
                if narrow_c(tt) and (st == "ptr" or wide_int(st)):
                    d = desc(ks[-1], ctx)
                    if d is not None:
                        land = landing(anc)
                        out["narrows"].append({"site": site_of(n), "fn": fn, "d": d, "land": land,
                                               "text": " ".join(t.spelling for t in n.get_tokens())[:80],
                                               "ty": n.type.spelling})
                elif tt == "ptr" and st[0] == "i":
                    d = desc(ks[-1], ctx)
                    if d is not None:
                        out["uses"].append({"site": site_of(n), "fn": fn, "d": d, "kind": "integer converted to pointer",
                                            "text": " ".join(t.spelling for t in n.get_tokens())[:80]})
        anc.append(n)
        for q in n.get_children():
            visit(q, anc, path_, fn)
        anc.pop()

    def in_tree(c):
        f = c.location.file
        if f is None:
            return False
        r = rel(f.name)
        return f.name == path or bool(r and r.startswith(("src/", "include/")))

    for c in tu.cursor.get_children():
        if not in_tree(c):
            continue
        if c.kind == K.FUNCTION_DECL and not c.is_definition():
            continue
        visit(c, [], path, None)
    return out


def desc_keys(d):
    """Named locations a descriptor reads."""
    if d is None:
        return
    if d[0] == "K":
        yield d[1]
    elif d[0] in ("N", "U"):
        yield from desc_keys(d[1])
    elif d[0] == "A":
        for x in d[1]:
            yield from desc_keys(x)
    elif d[0] == "D":
        yield from desc_keys(d[1])
        yield from desc_keys(d[2])


# Platform-bridged SDK code (src/dol/os/OSLink.c is replaced by the port's os_module.c, see its
# probe_build.py PORT_REPLACED; src/dol/av/mmu.c's page-table functions by its os_mmu.c): the port's AR/ARQ layer takes ARAM offsets and host addresses in the same
# `uptr` request fields, and hardware register blocks take physical addresses.
SKIP_FILE_RE = re.compile(r"^src/dol/(ar/|fn_800206FC\.c|SetExiInterruptMask\.c|VI\.c|os/OSLink\.c|av/mmu\.c)")
HW_SINK_RE = re.compile(r"Regs?\b|__piReg|__DSPRegs|__EXI|__SIRegs|__VIRegs")


def short(key):
    """A location key without the file path of a local."""
    p = key.split(":")
    return ":".join([p[0]] + [x.split("/")[-1] for x in p[1:]]) if p[0] in ("L",) else key


def eval_desc(d, taint, icres, depth=0):
    """Set of ('P', origin, name) / ('N', origin, name, site) entries a descriptor evaluates to."""
    if d is None or depth > 40:
        return set()
    t = d[0]
    if t == "P":
        return {("P", d[1], d[2])}
    if t == "K":
        v = taint.get(d[1], ())
        if isinstance(v, dict):    # a local: the assignments written before the read (source order) that a later
            # unconditional assignment of the same block has not overwritten
            vis = [(p, ent, blk, end) for p, (ent, blk, end) in v.items()
                   if d[3] is None or p is None or p <= d[3]]
            kill = None
            if d[3] is not None:
                ks = [p for p, ent, blk, end in vis if blk and p is not None and end < d[3] and blk[0] <= d[3] <= blk[1]]
                kill = max(ks) if ks else None
            r = set()
            for p, ent, blk, end in vis:
                if kill is None or p is None or p >= kill:
                    r |= ent
        else:
            r = set(v)
        if d[2]:
            r.add(("P", "ptr", ""))
        return r
    if t == "N":
        sub = eval_desc(d[1], taint, icres, depth + 1)
        return {("N", e[1], e[2], d[2], 0, ()) if e[0] == "P" else e for e in sub}
    if t == "U":
        sub = eval_desc(d[1], taint, icres, depth + 1)
        r = {e for e in sub if e[0] == "P"}
        return r or {("P", "restored", "")}
    if t == "A":
        r = set()
        for x in d[1]:
            r |= eval_desc(x, taint, icres, depth + 1)
        return r
    if t == "D":
        a, b = eval_desc(d[1], taint, icres, depth + 1), eval_desc(d[2], taint, icres, depth + 1)
        return set() if (a and b) else a | b
    if t == "IC":
        res = icres.get(d[1])
        if not res:
            return set()
        r = set()
        for name, retptr in res:
            if retptr:
                o = "heap" if ALLOC_RE.search(name) else "call"
                r.add(("N", o, name, d[3], 0, ()) if d[2] else ("P", o, name))
            r |= {e for e in taint.get("R:" + name, ())}
        return r
    return set()


def solve(res):
    """Resolve the indirect calls, run the fixpoint, return (rows)."""
    funcs = FA.resolve_all(res)
    defs, decls = {}, {}
    for r in res:
        defs.update(r["defs"])
        for k, v in r["decls"].items():
            decls.setdefault(k, v)
    icres = {}       # site key -> [(callee name, returns pointer)]
    icpar = {}       # site key -> {callee: set(pointer param indexes)}
    for r in res:
        for s in r["sites"]:
            names = set()
            for sr in s["srcs"]:
                if sr[0] == "fn":
                    names.add(sr[1])
                else:
                    names |= funcs(sr[1], sr[2], frozenset())
            key = (FA.lab(s["file"]), s["line"], s["col"])
            lst = []
            for nm in sorted(names):
                cal = defs.get(nm) or decls.get(nm)
                if not cal:
                    continue
                lst.append((nm, cal[0][0] == "P"))
                icpar.setdefault(key, {})[nm] = {i for i, p in enumerate(cal[1]) if p[0] == "P"}
            if lst:
                icres[key] = lst
    flows, narrows, uses, icargs = [], [], [], []
    for r in res:
        flows += r["flows"]
        narrows += r["narrows"]
        uses += r["uses"]
        icargs += r["icargs"]
    pnarrow = {}
    for r in res:       # a static function name can exist in several files: narrow only when all agree
        for nm, cal in list(r["decls"].items()) + list(r["defs"].items()):
            for i, p in enumerate(cal[1]):
                k = (f"P:{r['path']}:{nm}:{i}" if nm in r["statics"] else f"P:{nm}:{i}")
                v = narrow_c(("i" + p[0][1:]) if p[0][0] == "I" else "?")
                pnarrow[k] = v if k not in pnarrow else (pnarrow[k] and v)
    taint = {}
    mixed = {f[0] for f in flows if f[1] == ("Z",)}   # locals also assigned non-pointer values
    flowcuts = {}    # flow site -> {(origin, name, destination key)}: a pointer stored into a narrow location
    dyn = []     # flows into the parameters of resolved indirect callees
    spaths = {}
    for r in res:
        for nm in r["statics"]:
            spaths.setdefault(nm, []).append(r["path"])
    for a in icargs:
        for nm, _ in icres.get(a["key"], []):
            for k in [f"P:{nm}:{a['i']}"] + [f"P:{pa}:{nm}:{a['i']}" for pa in spaths.get(nm, [])]:
                dyn.append((k, a["d"], a["site"], None, None, None, None))
    allflows = flows + dyn
    # return-value flows into R: keys are ordinary flows; an N flow into a narrow R:/P: key from P entries
    # without a conversion node (unprototyped call, K&R) is cut at the flow's site
    kn_sites = []
    for it in range(30):
        changed = False
        for dst, d, site, nd, fpos, fblk, fend in allflows:
            if dst[:2] in ("L:", "S:"):
                ent = taint.setdefault(dst, {}).setdefault(fpos, [set(), fblk, fend])
            e = eval_desc(d, taint, icres)
            if not e:
                continue
            narrow_key = nd if nd is not None else pnarrow.get(dst, False)
            if narrow_key:
                for x in e:
                    if x[0] == "P" and x[1] != "restored":
                        flowcuts.setdefault(site, set()).add((x[1], x[2], dst))
                e = {("N", x[1], x[2], site, 0, ()) if x[0] == "P" else x for x in e}
            hop = 1 if dst[:2] in ("P:", "R:") else 0
            e = {("N", x[1], x[2], x[3], min(x[4] + hop, 3), (x[5] + (dst,))[-4:]) if x[0] == "N" else x for x in e}
            if dst[:2] in ("L:", "S:"):
                cur = ent[0]
            else:
                cur = taint.setdefault(dst, set())
            for x in sorted(e - cur, key=lambda y: (y[0], y[1], y[4] if y[0] == "N" else 0, repr(y))):
                # bounded: one pointer per origin class, two cut values per origin class (fewest hops kept)
                same = [y for y in cur if y[0] == x[0] and y[1] == x[1]]
                if len(same) < (1 if x[0] == "P" else 2):
                    cur.add(x)
                    changed = True
                elif x[0] == "N":
                    worst = max(same, key=lambda y: y[4])
                    if x[4] < worst[4]:
                        cur.discard(worst)
                        cur.add(x)
                        changed = True
        if not changed:
            break
    rows, seen = [], set()
    n_sites_used = set()
    cutinfo = {n["site"]: (n["ty"], n["text"]) for n in narrows}
    cutkeys = {}
    for n in narrows:
        cutkeys.setdefault(n["site"], set()).update(desc_keys(n["d"]))
    for u in uses:
        e = eval_desc(u["d"], taint, icres)
        for x in e:
            if x[0] != "N":
                continue
            k = (u["site"], x[3], x[2])
            if k in seen:
                continue
            seen.add(k)
            n_sites_used.add(x[3])
            mx = (any(v in mixed for v in x[5]) or any(v in mixed for v in desc_keys(u["d"]))
                  or any(v in mixed for v in cutkeys.get(x[3], ())))
            rows.append({"cls": "T-roundtrip", "sev": "high" if x[4] <= 1 and not mx else "med", "origin": x[1],
                         "src": x[2], "cut": x[3], "hops": x[4], "via": x[5], "mixed": mx, "site": u["site"],
                         "fn": u["fn"], "detail": u["kind"], "text": u.get("text", "")})
    for a in icargs:
        e = eval_desc(a["d"], taint, icres)
        for nm, ptrs in icpar.get(a["key"], {}).items():
            if a["i"] not in ptrs:
                continue
            for x in e:
                if x[0] != "N":
                    continue
                k = (a["site"], x[3], x[2], nm)
                if k in seen:
                    continue
                seen.add(k)
                n_sites_used.add(x[3])
                mx = (any(v in mixed for v in x[5]) or any(v in mixed for v in desc_keys(a["d"]))
                      or any(v in mixed for v in cutkeys.get(x[3], ())))
                rows.append({"cls": "T-roundtrip", "sev": "high" if x[4] <= 1 and not mx else "med", "origin": x[1],
                             "src": x[2], "cut": x[3], "hops": x[4], "via": x[5], "mixed": mx, "site": a["site"],
                             "fn": a["fn"],
                             "detail": f"argument {a['i']} of an indirect call; installed callee {nm} takes a "
                             f"pointer there", "text": ""})
    # narrowings: explicit/implicit conversion sites and the indirect-call result cuts
    nseen = set()
    for n in narrows:
        e = eval_desc(n["d"], taint, icres)
        ps = [x for x in e if x[0] == "P"]
        if not ps:
            continue
        land = n["land"]
        if land[0] == "drop" or HW_SINK_RE.search(str(land[1])) or SKIP_FILE_RE.match(n["site"][0]):
            continue
        site = n["site"]
        if site in n_sites_used or site in nseen:
            continue
        nseen.add(site)
        best = min(ps, key=lambda x: ORIGIN_RANK.get(x[1], 9))
        sev = "low" if land[0] in ("L", "S", "expr") else "med"
        if any(v in mixed for v in desc_keys(n["d"])):
            sev = "low"      # a register variable also assigned integers: flow-insensitive, read the text
        if best[1] == "restored":
            continue
        rows.append({"cls": "T-narrow", "sev": sev, "origin": best[1], "src": best[2], "cut": site, "site": site,
                     "fn": n["fn"], "detail": f"{n['ty']} <- pointer, lands in {land[0]} {land[1]}", "text": n["text"]})
    # a pointer stored into a narrow location without a conversion node (unprototyped call, resolved
    # indirect call whose pointer reaches a narrow parameter, initialiser of a narrow slot)
    for site, items in flowcuts.items():
        if site in n_sites_used or site in nseen:
            continue
        if SKIP_FILE_RE.match(site[0]):
            continue
        for origin, name, dst in sorted(items, key=lambda it: ORIGIN_RANK.get(it[0], 9))[:1]:
            kind = {"P": "param", "R": "result", "M": "member", "G": "global", "L": "local", "S": "local"}.get(dst[:1], "?")
            rows.append({"cls": "T-narrow", "sev": "low" if kind == "local" else "med", "origin": origin, "src": name,
                         "cut": site, "site": site, "fn": "", "detail": f"pointer stored in narrow {kind} {dst} "
                         f"(no conversion in the text)", "text": ""})
    # one row per cut site: its read-backs are listed (a cut result feeds many callers)
    grouped = {}
    rest = []
    for o in rows:
        if o["cls"] != "T-roundtrip":
            rest.append(o)
            continue
        g = grouped.setdefault(o["cut"][:2], dict(o, uses=[], origins=set()))
        g["uses"].append((o["site"], o["fn"], o["detail"], o["hops"], o["via"]))
        g["origins"].add(o["origin"])
        if (o["sev"] != "high", o["hops"]) < (g["sev"] != "high", g["hops"]):
            for k in ("hops", "via", "sev", "src", "mixed"):
                g[k] = o[k]
    for g in grouped.values():
        g["uses"].sort(key=lambda u: (u[3], u[0][0] != g["cut"][0], u[0]))
        c = cutinfo.get(g["cut"])
        g["text"] = f"{c[0]} <- {c[1]}" if c else "(indirect call result)"
        g["origin"] = min(g["origins"], key=lambda x: ORIGIN_RANK.get(x, 9))
        g["origins"] = sorted(g["origins"], key=lambda x: ORIGIN_RANK.get(x, 9))
        g["site"], g["fn"], g["detail"] = g["uses"][0][:3]
        for k in ("text",):
            g.setdefault(k, "")
    rows = rest + list(grouped.values())
    rows = [o for o in rows if not (SKIP_FILE_RE.match(o["cut"][0]) and SKIP_FILE_RE.match(o["site"][0]))]
    order = {"high": 0, "med": 1, "low": 2}
    rows.sort(key=lambda o: (order[o["sev"]], ORIGIN_RANK.get(o["origin"], 9), o["site"]))
    return rows


def main(argv):
    explicit = [a for a in argv[1:] if a.endswith(".c") and "=" not in a and Path(a).exists()]
    files = source_files(_only.read_all(argv), data=True)     # --only narrows the rows, not the parse: a cut and its read back are in different files (r790)
    for a in argv[1:]:
        if "=" in a and a.split("=")[0].endswith(".c"):
            tree, new = a.split("=", 1)
            new = str(Path(new).resolve())
            SUBST[new] = tree
            files = [f for f in files if f != tree] + [new]
    sys.setrecursionlimit(20000)
    if "--from-raw" in argv:
        import pickle
        res = pickle.loads(Path(argv[argv.index("--from-raw") + 1]).read_bytes())
    else:
        res = list(scan(files, per_file, label="files", cache=True, salt=sorted(SUBST.items())))
    if "--raw" in argv:
        import pickle
        Path(argv[argv.index("--raw") + 1]).write_bytes(pickle.dumps(res))
    if "--from-raw" in argv and SUBST:
        # pre-fix copies: parse only them and swap them in for the tree's file
        index = ci.Index.create()
        from _clang import ARGS
        for new, tree in SUBST.items():
            fresh = per_file(index.parse(new, args=ARGS), new)
            res = [fresh if r.get("path") == tree else r for r in res]
    rows = solve(res)
    if explicit:
        rows = [o for o in rows if o["site"][0] in explicit or o["cut"][0] in explicit
                or any(u[0][0] in explicit for u in o.get("uses", ()))]
    elif "--only" in argv:
        sub = argv[argv.index("--only") + 1]
        rows = [o for o in rows if sub in o["site"][0] or sub in o["cut"][0]]
    if "--all" not in argv:
        rows = [o for o in rows if o["sev"] != "low"]
    for o in rows:
        s, c = o["site"], o["cut"]
        if o["cls"] == "T-narrow":
            print(f"{o['sev'].upper():4} {o['cls']:11} {o['origin']:7} {s[0]}:{s[1]} {o['fn']}: {o['detail']}"
                  f" [{o['src']}] {o['text']}")
        else:
            more = "".join(f"; {u[0][0]}:{u[0][1]} {u[1]}" for u in o["uses"][1:3])
            print(f"{o['sev'].upper():4} {o['cls']:11} {','.join(o['origins'])} cut {c[0]}:{c[1]} {o['text']} "
                  f"[{o['src']}] hops {o['hops']} via {' > '.join(short(v) for v in o['via'])}\n      read back {len(o['uses'])}x: "
                  f"{s[0]}:{s[1]} {o['fn']} ({o['detail']}){more}")
    for c in ("T-roundtrip", "T-narrow"):
        print(f"{sum(1 for o in rows if o['cls'] == c)} finding(s) {c}"
              + "".join(f" {sv} {sum(1 for o in rows if o['cls'] == c and o['sev'] == sv)}" for sv in ("high", "med", "low")))
    if "--json" in argv:
        Path(argv[argv.index("--json") + 1]).write_text(json.dumps(rows, indent=1, default=list))
    if "--md" in argv:
        lines = ["# trunc_audit", ""]
        for o in rows:
            lines.append(f"- `{o['sev']}` `{o['cls']}` `{o['origin']}` {o['site'][0]}:{o['site'][1]} {o['fn']}: "
                         f"{o['detail']} (cut {o['cut'][0]}:{o['cut'][1]}) [{o['src']}]"
                         + (f" reads={len(o['uses'])}" if 'uses' in o else ""))
        Path(argv[argv.index("--md") + 1]).write_text("\n".join(lines) + "\n")


if __name__ == "__main__":
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__)
        sys.exit(0)
    main(sys.argv)
