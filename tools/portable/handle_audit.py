#!/usr/bin/env python3
"""Find 32-bit handle values crossing into pointer space (and pointers squeezed into 32 bits).

Built from the port's handle crashes: M-104 (background.c fn_1_9D93C stored a 32-bit stage object
handle into a `uptr` slot that fn_1_9DB04 dereferences), the bg_san.c `fn_1_D7274`/`fn_1_D8F4C`
pair (a `u32` model handle widened with `(void *)(uptr)` without FZGX_MMU_ADDR) and M-096/M-100
(a pointer passed as `s32` and stored in a 32-bit slot; cloth.c later read 0x009xxxxx).

Classes (confidence high/med/low per finding, ranked):
  H-widen   an expression of 32-bit integer type (member, `*p`, `a[i]`, global, parameter, local),
            implicitly or explicitly converted to a pointer or to `uptr`/`sptr`, without passing
            through FZGX_MMU_ADDR. High when the member/global is also fed to FZGX_MMU_ADDR
            elsewhere or is written from another 32-bit memory word (a disc/handle record);
            low when the source is a parameter/local of unknown origin.
  H-narrow  a pointer or `uptr` value converted to a 32-bit integer and stored into memory
            (member, array element, `*p`, global), or passed as an argument to a function whose
            32-bit parameter is stored/widened in its body (the M-096 shape). High when the slot is
            also read as a pointer elsewhere (an H-widen on the same member/global).
  H-hook    a function without direct callers that stores a 32-bit parameter into memory while the tree
            has indirect calls of that arity passing a pointer at that position. Medium only when the
            function sits in a hook table (its address or its `__fzgx_offset_0` alias is referenced) (hook tables call through casts): the M-096 shape,
            where the callee takes `s32` and the caller passes a pointer. Medium when the function's
            address is taken.
  H-mixed   the same global declared as a pointer in one translation unit and as a 32-bit integer
            in another; a member widened without FZGX_MMU_ADDR in one place and converted with it
            in another (reported only).

  H-viewptr a local struct view declares a POINTER (or `uptr`/`sptr`) member at a retail (PowerPC) offset where
            another view of the same record holds a 32-bit handle: an integer member passed to FZGX_MMU_ADDR, or
            assigned from FZGX_MMU_HANDLE (typed, or raw `*(u32 *)((u8 *)p + K)`). On LP64 the 8-byte pointer
            swallows the next field and shifts every later member (M-107 #3, M-108 `SelfObj_64388.node`, M-109
            `BurnerEntry.name`). Views are grouped into one record by a union-find over casts, assignments, typed
            calls and returns, handler tables, registration calls, `x->cb = handler`, `*(T **)&global` and equal
            pointer slots of one family; the logic is in handle_viewptr.py (see its docstring). High when the
            pointer is read or the evidence is a typed MMU_ADDR argument; medium otherwise (an unused pointer
            still shifts later members). Misses records linked only through untyped (`void *`) parameters.
            Validated on pre-fix copies: effect.c at 9f3b062f~1 (16 views), d3a2fdd9~1 (SelfObj_64388.node),
            background.c + mdlload.c at 3306fa94~1 (BurnerEntry.name); none of them on HEAD.
            Needs the whole family in the parsed set: name every file of the record, or run without file args.

Known false positives: widened 32-bit values that are real counts/offsets used as `uptr` arithmetic
operands (the chain climbs through + - | ^ & only), values already converted by a macro the tool
does not know, console constants held in `u32` fields that the game itself dereferences through
fixed hardware windows, H-hook matches by position only (the callee of a hook is not resolved).

Usage: handle_audit.py [FILE.c ...] [--only SUBSTR] [--json OUT] [--md OUT] [--jobs N]
                       [--min-conf low|med|high] [--all] [--context-all] [--incdir DIR] [--slots-evidence]
--slots-evidence: H-viewptr rows whose path rides a nearly full slot node keep their confidence (default: `low`, see handle_viewptr.py).
With explicit files, only those files are parsed and reported; `--context-all` also parses the
whole tree for the cross-file evidence (needed for H-hook and the slot-read cross-checks) and
still reports only the named files. Validation on a pre-fix copy: put it anywhere, name it as
an argument and pass `--incdir` for its original directory.
"""
import collections
import json
import sys
from pathlib import Path

import clang.cindex as ci

sys.path.insert(0, str(Path(__file__).resolve().parent))
import _clang  # noqa: E402
import _only  # noqa: E402
import handle_viewptr  # noqa: E402
from _clang import K, scan, source_files  # noqa: E402
from _clang import rel as _rel  # noqa: E402

_rel_cache = {}


def rel(path):
    """_clang.rel with a cache: it resolves the path on every call, once per AST node otherwise."""
    if path not in _rel_cache:
        _rel_cache[path] = _rel(path)
    return _rel_cache[path]

T = ci.TypeKind
I32 = {T.UINT, T.INT}
I64 = {T.ULONG, T.LONG, T.ULONGLONG, T.LONGLONG}
CHAIN = (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR)
ADDOPS = {"Add", "Sub", "Or", "Xor", "And"}
PTRTYPES = ("uptr", "sptr")
MMU_ADDR = "fzgx_platform_mmu_address"
MMU_HANDLE = "fzgx_platform_mmu_handle"
CONF = {"low": 0, "med": 1, "high": 2}


def canon(t):
    return t.get_canonical().kind


def is_ptrish(t):
    """A pointer, or an integer the port spells as an address holder."""
    k = canon(t)
    if k == T.POINTER:
        return True
    return k in I64 and t.spelling.replace("const ", "").strip() in PTRTYPES


def binop(n):
    try:
        return n.binary_operator.name
    except Exception:
        return ""


def tokens(n, limit=100):
    return " ".join(t.spelling for t in n.get_tokens())[:limit]


def unop_deref(n):
    if n.kind != K.UNARY_OPERATOR:
        return False
    t = [x.spelling for x in n.get_tokens()]
    return bool(t) and t[0] == "*"


def decl_key(r):
    if r is None:
        return None
    if r.kind == K.FIELD_DECL:
        p = r.semantic_parent
        pn = p.spelling or (p.type.spelling if p is not None else "")
        return "%s.%s" % (pn, r.spelling)
    if r.kind == K.VAR_DECL and r.semantic_parent.kind == K.TRANSLATION_UNIT:
        return r.spelling
    return None


def strip_all(c):
    while c is not None and c.kind in CHAIN:
        kids = list(c.get_children())
        if len(kids) != 1:
            break
        c = kids[0]
    return c


def base_key(n):
    kids = list(n.get_children())
    b = strip_all(kids[0]) if kids else None
    if b is not None and b.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR):
        return decl_key(b.referenced)
    return None


def memkey(n):
    """(kind, key) of a 32-bit memory-like source, or (None, None)."""
    if canon(n.type) not in I32:
        return None, None
    if n.kind == K.MEMBER_REF_EXPR:
        return "field", decl_key(n.referenced)
    if n.kind == K.ARRAY_SUBSCRIPT_EXPR:
        return "index", base_key(n)
    if unop_deref(n):
        return "deref", None
    if n.kind == K.DECL_REF_EXPR and n.referenced is not None:
        r = n.referenced
        if r.kind == K.VAR_DECL:
            if r.semantic_parent.kind == K.TRANSLATION_UNIT:
                return "global", r.spelling
            return "local", None
        if r.kind == K.PARM_DECL:
            return "param", None
    return None, None


def lhs_store(lhs):
    """(key, kind) when `lhs` is a memory lvalue (member, element, deref, global)."""
    lhs = strip_all(lhs)
    if lhs is None:
        return None
    if lhs.kind == K.MEMBER_REF_EXPR:
        return decl_key(lhs.referenced) or "?", "field"
    if lhs.kind == K.ARRAY_SUBSCRIPT_EXPR:
        return base_key(lhs) or "?", "index"
    if unop_deref(lhs):
        return "?", "deref"
    if lhs.kind == K.DECL_REF_EXPR and lhs.referenced is not None and lhs.referenced.kind == K.VAR_DECL \
            and lhs.referenced.semantic_parent.kind == K.TRANSLATION_UNIT:
        return lhs.referenced.spelling, "global"
    return None


def climb(anc, widen=False):
    """Index of the first ancestor above the value chain, plus the chain nodes passed.

    Returns (None, chain) when a 32-bit value only reaches a pointer/`uptr` sum as its addend
    (`base + offset`, no explicit address cast first): that is an offset, not a handle, and when a
    pointer difference (`a - b`) is narrowed: that is a distance."""
    i = len(anc) - 1
    chain = []
    explicit = False
    while i >= 0:
        a = anc[i]
        if a.kind in CHAIN:
            if a.kind == K.CSTYLE_CAST_EXPR and is_ptrish(a.type):
                explicit = True
            chain.append(a)
            i -= 1
            continue
        if a.kind == K.BINARY_OPERATOR and binop(a) in ADDOPS and canon(a.type) in I32 | I64 | {T.POINTER}:
            if widen and is_ptrish(a.type) and not explicit:
                return None, chain
            if not widen and binop(a) == "Sub":
                return None, chain
            chain.append(a)
            i -= 1
            continue
        break
    return i, chain


def per_file(tu, path):
    out = {"widen": [], "narrow": [], "mmu_keys": [], "stores": [], "pstore": [], "pwide": [],
           "indirect": [], "gdecl": [], "taken": [], "called": [], "gref32": []}
    seen = set()
    vp = handle_viewptr.make(rel, tu, path)

    def where(n):
        l = n.location
        if not l.file:
            return (None, l.line)
        return (rel(l.file.name) or (path if l.file.name == path else None), l.line)

    def in_tree(n):
        l = n.location
        if not l.file:
            return False
        r = rel(l.file.name)
        return l.file.name == path or (bool(r) and r.startswith(("src/", "include/")))

    def callee_node(call):
        kids = list(call.get_children())
        return strip_all(kids[0]) if kids else None

    def visit(n, anc, fn, params):
        if n.kind == K.FUNCTION_DECL and n.is_definition():
            fn = n.spelling
            params = {p.spelling: i for i, p in enumerate(n.get_arguments())}
            params["\0n"] = len(params)
        if in_tree(n):
            if n.kind == K.VAR_DECL and n.semantic_parent.kind == K.TRANSLATION_UNIT:
                out["gdecl"].append((n.spelling, canon(n.type).name, n.type.spelling, where(n)[0], where(n)[1]))
            mmu_anc = any(a.kind == K.CALL_EXPR and a.spelling == MMU_ADDR for a in anc)
            if n.kind == K.CALL_EXPR and n.spelling == MMU_ADDR:
                for a in n.get_arguments():
                    o = strip_all(a)
                    if o is not None:
                        key = memkey(o)[1]
                        if key:
                            out["mmu_keys"].append(key)
            if n.kind == K.DECL_REF_EXPR and n.referenced is not None and n.referenced.kind == K.FUNCTION_DECL:
                is_callee = any(a.kind == K.CALL_EXPR and callee_node(a) is not None
                                and callee_node(a).hash == n.hash for a in anc[-4:])
                if not is_callee:
                    out["taken"].append(n.spelling)
            if n.kind == K.DECL_REF_EXPR and n.spelling.endswith("__fzgx_offset_0"):
                out["taken"].append(n.spelling[:-len("__fzgx_offset_0")])  # hook tables name functions this way
            if n.kind == K.DECL_REF_EXPR and n.referenced is not None and n.referenced.kind == K.VAR_DECL \
                    and n.referenced.semantic_parent.kind == K.TRANSLATION_UNIT and canon(n.type) in I32:
                out["gref32"].append((n.spelling, where(n)[0], where(n)[1]))
            if n.kind == K.CALL_EXPR and n.referenced is not None and n.referenced.kind == K.FUNCTION_DECL:
                out["called"].append(n.spelling)
            if n.kind == K.CALL_EXPR and n.spelling != MMU_ADDR:
                ref = n.referenced
                if ref is None or ref.kind != K.FUNCTION_DECL:
                    args = list(n.get_arguments())
                    pos = tuple(i for i, a in enumerate(args) if canon(a.type) == T.POINTER)
                    if pos:
                        out["indirect"].append((len(args), pos, where(n)[0], where(n)[1]))
            if not mmu_anc:
                handle_widen(n, anc, fn, params)
            handle_narrow(n, anc, fn)
            handle_stores(n, fn, params)
            vp.visit(n, anc, fn, params, where)
        anc.append(n)
        for c in n.get_children():
            visit(c, anc, fn, params)
        anc.pop()

    def aram_dest(call, top):
        """r820: the `dest` of an ARQPostRequest of type ARQ_TYPE_MRAM_TO_ARAM (0) is an ARAM offset, a 32-bit
        address of the sound chip's own memory, not a host pointer: a u32 handed there is no handle."""
        if call.spelling != "ARQPostRequest":
            return False
        args = list(call.get_arguments())
        if len(args) < 6:
            return False
        a = args[5]
        if not (a.extent.start.offset <= top.extent.start.offset and top.extent.end.offset <= a.extent.end.offset):
            return False
        t = strip_all(args[2])
        return t is not None and t.kind == K.INTEGER_LITERAL and "".join(x.spelling for x in t.get_tokens()) == "0"

    def handle_widen(n, anc, fn, params):
        sk, key = memkey(n)
        if sk is None:
            return
        i, chain = climb(anc, True)
        if i is None:
            return
        top = None
        for a in chain:
            if is_ptrish(a.type):
                top = a
        if top is None:
            return
        ctx = anc[i] if i >= 0 else None
        if ctx is None:
            return
        ck = ctx.kind.name
        detail = ""
        if ctx.kind == K.BINARY_OPERATOR:
            if binop(ctx) != "Assign":
                return
            kids = list(ctx.get_children())
            if not is_ptrish(kids[0].type):
                return
            ck = "assign"
            detail = "-> " + tokens(kids[0], 60)
            if lhs_store(kids[0]) is None:
                ck = "assign-local"
        elif ctx.kind == K.CALL_EXPR:
            if aram_dest(ctx, top):
                return
            ck = "arg"
            detail = "-> %s(...)" % ctx.spelling
        elif ctx.kind == K.RETURN_STMT:
            ck = "return"
        elif ctx.kind == K.VAR_DECL:
            if not is_ptrish(ctx.type):
                return
            ck = "init"
            detail = "-> %s" % ctx.spelling
        elif ctx.kind == K.INIT_LIST_EXPR:
            ck = "initlist"
        elif ctx.kind in (K.UNARY_OPERATOR, K.ARRAY_SUBSCRIPT_EXPR, K.MEMBER_REF_EXPR):
            ck = "deref"
        else:
            return
        l = n.location
        k = ("w", l.file.name if l.file else "", l.line, l.column)
        if k in seen:
            return
        seen.add(k)
        if sk == "param" and params is not None and n.spelling in params:
            out["pwide"].append((fn, params[n.spelling], where(n)[0], where(n)[1]))
        out["widen"].append({"file": where(n)[0], "line": where(n)[1], "fn": fn, "src": sk, "key": key,
                             "srctype": n.type.spelling, "dst": top.type.spelling, "ctx": ck, "detail": detail,
                             "text": tokens(top)})

    def handle_narrow(n, anc, fn):
        if n.kind not in CHAIN or canon(n.type) not in I32:
            return
        kids = list(n.get_children())
        if len(kids) != 1:
            return
        c = kids[0]
        if not is_ptrish(c.type):
            return
        o = strip_all(c)
        if o is None or canon(o.type) in I32 or o.kind == K.INTEGER_LITERAL:
            return
        i, chain = climb(anc)
        if i is None or any(is_ptrish(a.type) for a in chain):
            return
        if all(not t.spelling[:1].isalpha() and t.spelling[:1] != "_" for t in c.get_tokens()):
            return
        ctx = anc[i] if i >= 0 else None
        if ctx is None:
            return
        l = n.location
        k = ("n", l.file.name if l.file else "", l.line, l.column)
        if k in seen:
            return
        seen.add(k)
        rec = {"file": where(n)[0], "line": where(n)[1], "fn": fn, "src": c.type.spelling,
               "text": tokens(n), "sink": None, "key": None, "callee": None, "idx": None, "detail": ""}
        if ctx.kind == K.BINARY_OPERATOR and binop(ctx) == "Assign":
            kids2 = list(ctx.get_children())
            ls = lhs_store(kids2[0])
            if ls is None:
                return
            rec["sink"] = "store"
            rec["key"] = ls[0]
            rec["detail"] = "-> " + tokens(kids2[0], 60)
        elif ctx.kind == K.CALL_EXPR and ctx.spelling not in (MMU_HANDLE, MMU_ADDR):
            top = chain[-1] if chain else n
            ai = None
            for idx, a in enumerate(ctx.get_arguments()):
                if a.extent.start.offset <= top.extent.start.offset and top.extent.end.offset <= a.extent.end.offset:
                    ai = idx
                    break
            if ai is None:
                return
            rec["sink"] = "arg"
            rec["callee"] = ctx.spelling
            rec["idx"] = ai
            rec["detail"] = "-> %s arg %d" % (ctx.spelling, ai)
        elif ctx.kind == K.VAR_DECL:
            rec["sink"] = "local"
            rec["detail"] = "-> local %s" % ctx.spelling
        elif ctx.kind == K.RETURN_STMT:
            rec["sink"] = "return"
            rec["detail"] = "-> return of %s" % fn
        elif ctx.kind == K.INIT_LIST_EXPR:
            rec["sink"] = "initlist"
            rec["detail"] = "-> initializer"
        else:
            return
        out["narrow"].append(rec)

    def local_from_memory(ref):
        """A local initialised from a 32-bit memory word (`u32 v = data->unk_24;`)."""
        d = ref.referenced
        kids = [k for k in d.get_children() if k.kind not in (K.TYPE_REF,)]
        init = strip_all(kids[-1]) if kids else None
        return init is not None and memkey(init)[0] in ("field", "deref", "index", "global")

    def handle_stores(n, fn, params):
        if n.kind != K.BINARY_OPERATOR or binop(n) != "Assign":
            return
        kids = list(n.get_children())
        ls = lhs_store(kids[0])
        if ls is None or canon(kids[0].type) not in I32:
            return
        r = strip_all(kids[1])
        if params and r is not None and r.kind == K.DECL_REF_EXPR and r.referenced is not None \
                and r.referenced.kind == K.PARM_DECL and canon(r.type) in I32 and r.spelling in params:
            out["pstore"].append((fn, params[r.spelling], ls[0], where(n)[0], where(n)[1], params["\0n"]))
        if ls[0] != "?":
            kind = "other"
            if r is not None:
                if r.kind == K.CALL_EXPR and r.spelling == MMU_HANDLE:
                    kind = "handle"
                elif memkey(r)[0] in ("field", "deref", "index", "global"):
                    kind = "mem32"
                elif memkey(r)[0] == "local" and local_from_memory(r):
                    kind = "mem32"
                elif r.kind == K.INTEGER_LITERAL:
                    kind = "const"
            out["stores"].append((ls[0], kind))

    for c in tu.cursor.get_children():
        f = c.location.file
        if f is not None and (f.name == path or (rel(f.name) or "").startswith(("src/", "include/"))):
            visit(c, [], None, None)
    out["viewptr"] = vp.finish()
    return out


def score_widen(w, ctxs):
    s, why = 0, []
    key = w["key"]
    if w["src"] in ("field", "deref", "index", "global"):
        s += 1
        if w["srctype"].replace("const ", "").strip() in ("u32", "unsigned int", "vu32"):
            s += 1
    elif w["src"] in ("param", "local"):
        s -= 1
    if key and key in ctxs["mmu_keys"]:
        s += 3
        why.append("also fed to FZGX_MMU_ADDR")
    kinds = ctxs["stores"].get(key, set()) if key else set()
    if "handle" in kinds:
        s += 2
        why.append("written from FZGX_MMU_HANDLE")
    if "mem32" in kinds:
        s += 2
        why.append("written from another 32-bit word")
    if w["ctx"] == "deref" or w["src"] == "deref":
        s += 1
    if w["ctx"] in ("return", "initlist"):
        s -= 1
    if w["ctx"] == "assign-local" or (w["ctx"] == "init" and w["src"] != "field"):
        s -= 2  # a lifter register variable reloaded with a word: not a stored handle
    if key and any(t in key.lower() for t in ("offset", ".len", "size", "count", "width", "height", "stride", "dist")):
        s -= 2
    return s, why


def level(s):
    return "high" if s >= 5 else "med" if s >= 3 else "low"


def main(argv):
    if "--incdir" in argv:
        _clang.ARGS += ["-I", argv[argv.index("--incdir") + 1]]
    valued = ("--only", "--json", "--md", "--jobs", "--min-conf", "--incdir")
    skip = {i + 1 for i, a in enumerate(argv) if a in valued}
    explicit = [a for i, a in enumerate(argv[1:], 1) if i not in skip and a.endswith(".c")]
    report_only = None
    only = _only.value(argv)        # the report only: the stores and the widened sites that give a row its confidence are in other files (r790)
    if explicit:
        base = source_files(_only.read_all(argv)) if "--context-all" in argv else []
        files = base + [e for e in explicit if e not in base]
        report_only = {rel(str(Path(e).resolve())) or e for e in explicit}
        report_only |= set(explicit)
    else:
        files = source_files(_only.read_all(argv))
    results = list(scan(files, per_file, 0, cache=True))

    ctxs = {"mmu_keys": set(), "stores": collections.defaultdict(set)}
    widen, narrow, indirect, pstore, pwide, taken, called = [], [], [], [], [], set(), set()
    gdecl = collections.defaultdict(set)
    gwhere = {}
    gref32 = {}
    for r in results:
        ctxs["mmu_keys"].update(r["mmu_keys"])
        for k, kind in r["stores"]:
            ctxs["stores"][k].add(kind)
        widen += r["widen"]
        narrow += r["narrow"]
        indirect += r["indirect"]
        pstore += r["pstore"]
        pwide += r["pwide"]
        taken.update(r["taken"])
        called.update(r["called"])
        for name, fl, ln in r["gref32"]:
            gref32.setdefault(name, (fl, ln))
        for name, ck, ts, fl, ln in r["gdecl"]:
            gdecl[name].add((ck, ts))
            gwhere.setdefault((name, ck), (fl, ln))
    widen_keys = collections.defaultdict(list)
    for w in widen:
        if w["key"]:
            widen_keys[w["key"]].append(w)

    def keep(path):
        return (report_only is None or path in report_only) and _only.keep(only, path)

    rows, seen = [], set()
    for w in widen:
        if not keep(w["file"]) or (w["file"], w["line"], "W") in seen:
            continue
        seen.add((w["file"], w["line"], "W"))
        s, why = score_widen(w, ctxs)
        rows.append({"class": "H-widen", "conf": level(s), "score": s, "file": w["file"], "line": w["line"], "fn": w["fn"],
                     "what": "%s %s (%s) -> %s [%s]" % (w["src"], w["key"] or "", w["srctype"], w["dst"], w["ctx"]),
                     "text": w["text"], "why": why})
    ps = {(f, i): (key, fl, ln) for f, i, key, fl, ln, _ in pstore}
    arity = {(f, i): na for f, i, _, _, _, na in pstore}
    pw = {(f, i): (fl, ln) for f, i, fl, ln in pwide}
    for nr in narrow:
        if not keep(nr["file"]) or nr["sink"] == "local" or (nr["file"], nr["line"], "N") in seen:
            continue
        seen.add((nr["file"], nr["line"], "N"))
        s, why = 0, []
        if nr["sink"] == "store":
            s += 2
            if nr["key"] in widen_keys:
                w0 = widen_keys[nr["key"]][0]
                s += 3
                why.append("slot read as pointer at %s:%d" % (w0["file"], w0["line"]))
        elif nr["sink"] == "arg":
            tgt = (nr["callee"], nr["idx"])
            if tgt in ps:
                s += 4
                why.append("callee stores the parameter into %s (%s:%d)" % ps[tgt])
            elif tgt in pw:
                s += 4
                why.append("callee widens the parameter back (%s:%d)" % pw[tgt])
        rows.append({"class": "H-narrow", "conf": level(s), "score": s, "file": nr["file"], "line": nr["line"], "fn": nr["fn"],
                     "what": "%s -> 32-bit %s" % (nr["src"], nr["detail"]), "text": nr["text"], "why": why})
    ind = collections.defaultdict(list)
    for n, pos, fl, ln in indirect:
        for p in pos:
            ind[(n, p)].append((fl, ln))
    for (fnn, i), (key, fl, ln) in ps.items():
        site = ind.get((arity[(fnn, i)], i))
        if fnn is None or not keep(fl) or not site:
            continue
        if fnn in called or key == "?":
            continue
        s = 1 + (2 if fnn in taken else 0)
        rows.append({"class": "H-hook", "conf": "med" if s >= 3 else "low", "score": s, "file": fl, "line": ln, "fn": fnn,
                     "what": "param %d stored into %s; %d indirect calls of arity %d pass a pointer there" % (i, key, len(site), arity[(fnn, i)]),
                     "text": "", "why": ["no direct caller (hook table)"] + (["address taken"] if fnn in taken else [])})
    for name, kinds in sorted(gdecl.items()):
        ks = {ck for ck, ts in kinds}
        if T.POINTER.name in ks and ks & {T.UINT.name, T.INT.name}:
            fl, ln = gwhere.get((name, T.INT.name)) or gwhere.get((name, T.UINT.name)) or (None, 0)
            used = gref32.get(name)
            if used:
                fl, ln = used
            if keep(fl) and (used or "--all" in argv):
                rows.append({"class": "H-mixed", "conf": "med" if used else "low", "score": 3 if used else 1, "file": fl, "line": ln, "fn": None,
                             "what": "global %s declared as %s" % (name, sorted(ts for ck, ts in kinds)), "text": "", "why": []})
    rows += handle_viewptr.aggregate([r["viewptr"] for r in results], keep, soft="--slots-evidence" not in argv)
    for key in sorted(widen_keys):
        if key in ctxs["mmu_keys"]:
            w = widen_keys[key][0]
            if keep(w["file"]):
                rows.append({"class": "H-mixed", "conf": "high", "score": 6, "file": w["file"], "line": w["line"], "fn": w["fn"],
                             "what": "%s widened without FZGX_MMU_ADDR here and with it elsewhere" % key,
                             "text": w["text"], "why": []})

    mn = CONF[argv[argv.index("--min-conf") + 1]] if "--min-conf" in argv else 0
    rows = [r for r in rows if CONF[r["conf"]] >= mn]
    rows.sort(key=lambda r: (-r["score"], r["file"] or "", r["line"]))
    counts = collections.Counter((r["class"], r["conf"]) for r in rows)
    for r in rows:
        if r["conf"] == "low" and "--all" not in argv and mn == 0 and len(rows) > 300:
            continue
        print("%-8s %-4s %s:%s %s | %s | %s %s" % (r["class"], r["conf"], r["file"], r["line"], r["fn"] or "", r["what"],
                                                  r["text"], "; ".join(r["why"])))
    for cl in ("H-widen", "H-narrow", "H-hook", "H-mixed", "H-viewptr"):
        tot = sum(v for (c, _), v in counts.items() if c == cl)
        print("%s: %d finding(s) (high %d, med %d, low %d)" % (cl, tot, counts[(cl, "high")], counts[(cl, "med")], counts[(cl, "low")]))
    if "--json" in argv:
        Path(argv[argv.index("--json") + 1]).write_text(json.dumps(rows, indent=1))
    if "--md" in argv:
        with open(argv[argv.index("--md") + 1], "w") as f:
            f.write("| class | conf | where | function | what | why |\n|---|---|---|---|---|---|\n")
            for r in rows:
                f.write("| %s | %s | %s:%s | %s | %s | %s |\n" % (
                    r["class"], r["conf"], r["file"], r["line"], r["fn"] or "",
                    (r["what"] + " `" + r["text"] + "`").replace("|", "/"), "; ".join(r["why"])))


if __name__ == "__main__":
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__)
        sys.exit(0)
    main(sys.argv)
