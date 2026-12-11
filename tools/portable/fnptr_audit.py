#!/usr/bin/env python3
"""Function-pointer call audit: a call through a cast or stored function pointer whose signature
disagrees with the function that is really installed, on LP64.

Built from the port's M-116 (avload.c `fn_80070F44`/`fn_80071484` called the loader's callbacks
through `((s32 (*)())(lbl_801A6D24))()` and `((s32 (*)(s32))(lbl_801A6D1C))(h)`: the real open
callback (main_rel's `fn_1_565E8`) returns a pointer to image data, which the s32 result and the s32
`temp_r28` cut to 32 bits; the console loads the image above 4 GiB, Ryujinx below it, so the cut value
worked there). No other audit sees it: the narrowing happens through a function-pointer cast, and the
cast hides the callee from the compiler.

Model. libclang parses every file the GFZE01 build compiles (data units included, host branch).
Call sites: every CALL_EXPR whose callee is not a plain function name (a cast of an integer, `uptr`,
`void *` or another function type to a function type, typedef'd or inline; a variable, table slot or
struct member of function-pointer type). The call-site signature is the callee expression's function
type: its result and parameter types (a no-prototype type `(*)()` takes the actual argument types).
Callees: a value-flow over named locations (global variable, array slot of a global or local,
parameter of a function, `struct.member`) collects every named function assigned or initialised into
a location (`g = (uptr)fn`, `tab[3] = fn`, `{fn0, fn1}`, `s->cb = fn`), through copies between
locations and through parameters: `fn_80070D60(callbacks)` passes a local table whose slots the
caller sets, and the registration function copies `callbacks[0]` into a global (one level of
indirection and more: the flow is a fixpoint). A site resolves to every function of its location.
Each resolved callee's definition (else its prototype) is compared with the call-site signature:
  F-result  the callee returns a pointer and the site receives an integer narrower than a pointer
            (HIGH: the value is cut to 32 bits on LP64);
  F-arg     the callee takes a pointer at position i and the site passes an integer narrower than
            a pointer (declared in the cast type, or the actual argument of a no-prototype call;
            constants are skipped). HIGH when the actual argument is a local that received a
            pointer, MED otherwise;
  F-class   the callee takes/returns float or double where the site uses an integer or the other
            float width, or the reverse (the registers differ on AArch64 too): MED;
  F-local   (no callee needed) a local of integer type narrower than a pointer receives a pointer
            valued call result (a direct call, or an indirect call whose cast says pointer) and is then
            passed on or stored: MED; or receives an unresolved indirect call result and is then passed
            as an argument of another indirect call or of a call that takes a pointer there (the
            `temp_r28` handle shape): LOW.
Sites are reported once per (site, class, callee); `--all` also lists LOW rows.

Not covered: callees stored through casts of non-constant data (a table read from disc), values
reaching a location through pointer arithmetic or memcpy of a table, indirect calls in macros of
headers outside the compiled files, argument-count differences, struct-by-value signatures.
Known false positives: a location also written with functions of unrelated signatures (a union of
every function assigned to a generic slot: each candidate is listed, read the site); a narrow integer
argument that the callee uses as an opaque id and never as a pointer.

Validated: on `git show 1fe5cabb~1:src/dol/av/avload.c` (pass it as `src/dol/av/avload.c=OLD.c`) it
reports `fn_80070F44` and `fn_80071484` (F-result against fn_1_565E8, F-arg, F-local); on HEAD it
does not.

Usage (from the repository root):
    python3 tools/portable/fnptr_audit.py [--only SUBSTR] [--jobs N] [--all] [--json OUT] [--md OUT] [FILE.c ...] [TREE.c=OLDCOPY.c ...]
(TREE.c=OLDCOPY.c scans OLDCOPY.c in place of TREE.c: validation on a pre-fix text; the other files of
the tree are scanned as they are, so the installed callees are still found). `--only SUBSTR` narrows the rows to the files that match;
the callees a site resolves to are read from the whole tree (r790: it used to narrow the parse as well and lost them).
"""
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import _only  # noqa: E402
from _clang import K, ci, rel, scan, source_files, strip  # noqa: E402
from stack_audit import binop, unop  # noqa: E402

TK = ci.TypeKind
SUBST = {}
FN_KINDS = (TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO)


def lab(name):
    return SUBST.get(name) or rel(name)


def cls(t):
    """(class, spelling): P pointer, I<size> integer, F4/D8 float, S<size> record, V void, ? other."""
    c = t.get_canonical()
    k = c.kind
    if k in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY) or k in FN_KINDS:
        return "P", t.spelling
    if k == TK.VOID:
        return "V", t.spelling
    if k == TK.FLOAT:
        return "F4", t.spelling
    if k in (TK.DOUBLE, TK.LONGDOUBLE):
        return "D8", t.spelling
    if k == TK.RECORD:
        return "S%d" % c.get_size(), t.spelling
    if k == TK.ENUM or (TK.BOOL.value <= k.value <= TK.INT128.value):
        return "I%d" % max(c.get_size(), 0), t.spelling
    return "?", t.spelling


def narrow(c):
    return c[0][0] == "I" and int(c[0][1:]) < 8


def inner(c):
    """Strip parentheses, implicit and explicit casts, `&` and `*`: the expression a value comes from."""
    while c is not None:
        if c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR, K.CXX_STATIC_CAST_EXPR):
            kids = list(c.get_children())
            if not kids:
                break
            c = kids[-1]
        elif c.kind == K.UNARY_OPERATOR and unop(c) in ("&", "*"):
            kids = list(c.get_children())
            if len(kids) != 1:
                break
            c = kids[0]
        else:
            break
    return c


def intconst(c):
    c = strip(c)
    while c is not None and c.kind in (K.CSTYLE_CAST_EXPR,):
        c = strip(list(c.get_children())[-1])
    if c is not None and c.kind in (K.INTEGER_LITERAL, K.CHARACTER_LITERAL):
        return True
    return False


def loc_of(c, fn):
    """Named location of an lvalue-ish expression: (base, idx) or None. idx is an int or '*'."""
    c = inner(c)
    if c is None:
        return None
    if c.kind == K.DECL_REF_EXPR:
        r = c.referenced
        if r is None:
            return None
        if r.kind == K.PARM_DECL:
            par = r.semantic_parent
            names = [a.spelling for a in par.get_arguments()] if par is not None else []
            i = names.index(r.spelling) if r.spelling in names else -1
            return (f"P:{par.spelling if par else fn}:{i}", "*")
        if r.kind == K.VAR_DECL:
            if r.semantic_parent is not None and r.semantic_parent.kind == K.TRANSLATION_UNIT:
                return ("G:" + r.spelling, "*")
            return (f"L:{fn}:{r.spelling}", "*")
        return None
    if c.kind == K.MEMBER_REF_EXPR:
        r = c.referenced
        if r is None:
            return None
        par = r.semantic_parent
        return (f"M:{par.spelling if par else '?'}.{r.spelling}", "*")
    if c.kind == K.ARRAY_SUBSCRIPT_EXPR:
        kids = list(c.get_children())
        if len(kids) != 2:
            return None
        b = loc_of(kids[0], fn)
        if b is None:
            return None
        ix = inner(kids[1])
        idx = "*"
        if ix is not None and ix.kind == K.INTEGER_LITERAL:
            try:
                idx = int(next(iter(ix.get_tokens())).spelling.rstrip("uUlL"), 0)
            except Exception:
                idx = "*"
        return (b[0], idx)
    return None


def sources(c, fn):
    """Possible sources of a function-pointer value: [('fn', name) | ('loc', base, idx)]."""
    c = inner(c)
    if c is None:
        return []
    if c.kind == K.CONDITIONAL_OPERATOR:
        kids = list(c.get_children())
        return [s for k in kids[1:] for s in sources(k, fn)]
    if c.kind == K.DECL_REF_EXPR and c.referenced is not None and c.referenced.kind == K.FUNCTION_DECL:
        return [("fn", c.referenced.spelling)]
    lc = loc_of(c, fn)
    return [("loc",) + lc] if lc else []


def sig_of(t):
    """(result class, [param classes] | None for no prototype) of a function or function pointer type."""
    c = t.get_canonical()
    if c.kind == TK.POINTER:
        c = c.get_pointee().get_canonical()
    if c.kind == TK.FUNCTIONPROTO:
        return cls(c.get_result()), [cls(a) for a in c.argument_types()]
    if c.kind == TK.FUNCTIONNOPROTO:
        return cls(c.get_result()), None
    return None


def per_file(tu, path):
    out = {"defs": {}, "decls": {}, "facts": [], "edges": [], "sites": [], "locals": []}
    top = tu.cursor

    def mine(c):
        f = c.location.file
        return f is not None and f.name == path

    def add_flow(dst, expr, fn):
        for s in sources(expr, fn):
            if s[0] == "fn":
                out["facts"].append((dst[0], dst[1], s[1]))
            else:
                out["edges"].append((dst[0], dst[1], s[1], s[2]))

    def init_list(base, t, c, fn):
        """Positional initialiser lists of tables/structs: slot i of an array, member of a record."""
        ct = t.get_canonical()
        kids = list(c.get_children())
        if ct.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            for i, k in enumerate(kids):
                if k.kind == K.INIT_LIST_EXPR:
                    init_list(base, ct.element_type, k, fn)
                else:
                    add_flow((base, i), k, fn)
        elif ct.kind == TK.RECORD:
            fields = list(ct.get_fields())
            pos = 0
            for k in kids:
                if k.kind == K.MEMBER_REF and False:
                    continue
                if pos < len(fields):
                    f = fields[pos]
                    par = f.semantic_parent
                    key = f"M:{par.spelling if par else '?'}.{f.spelling}"
                    if k.kind == K.INIT_LIST_EXPR:
                        init_list(base, f.type, k, fn)
                    else:
                        add_flow((key, "*"), k, fn)
                        add_flow((base, pos), k, fn)   # a table of one function type declared as a struct
                pos += 1

    def visit_decl(c, fn):
        if c.kind == K.VAR_DECL:
            kids = [k for k in c.get_children() if k.kind not in (K.TYPE_REF, K.UNEXPOSED_ATTR)]
            if kids:
                base = (f"L:{fn}:{c.spelling}" if fn else "G:" + c.spelling)
                v = kids[-1]
                if v.kind == K.INIT_LIST_EXPR:
                    init_list(base, c.type, v, fn)
                else:
                    add_flow((base, "*"), v, fn)

    def call_sig(call, fn):
        kids = list(call.get_children())
        if not kids:
            return
        ce = kids[0]
        core = inner(ce)
        if core is None:
            return
        direct = None
        if core.kind == K.DECL_REF_EXPR and core.referenced is not None and core.referenced.kind == K.FUNCTION_DECL:
            direct = core.referenced.spelling
        args = list(call.get_arguments())
        # direct calls: parameter flow (tables handed to registration functions)
        if direct:
            for i, a in enumerate(args):
                add_flow((f"P:{direct}:{i}", "*"), a, fn)
            return
        sg = sig_of(ce.type)
        if sg is None:
            return
        srcs = sources(ce, fn)
        out["sites"].append({
            "file": path, "line": call.location.line, "col": call.location.column, "fn": fn,
            "res": sg[0], "params": sg[1], "srcs": srcs,
            "args": [(cls(a.type), intconst(a), loc_of(a, fn)[0] if loc_of(a, fn) else None,
                      (inner(a).spelling if inner(a) is not None and inner(a).kind == K.DECL_REF_EXPR else None))
                     for a in args],
            "text": core.spelling or "",
            "lhs": None,
        })

    def walk_fn(f):
        fn = f.spelling
        ptr_locals = set()      # narrow int locals that received a pointer valued value
        unres_locals = {}       # narrow int locals that received an indirect call result
        uses = {}               # local name -> list of (kind, call line) where passed on
        locals_t = {}
        for n in f.walk_preorder():
            if n.kind == K.VAR_DECL and n.semantic_parent is not None and n.semantic_parent.kind != K.TRANSLATION_UNIT:
                locals_t[n.spelling] = cls(n.type)
        recs = []
        for n in f.walk_preorder():
            if n.kind == K.VAR_DECL:
                visit_decl(n, fn)
                kids = [k for k in n.get_children() if k.kind not in (K.TYPE_REF, K.UNEXPOSED_ATTR)]
                if kids and narrow(cls(n.type)) and kids[-1].kind != K.INIT_LIST_EXPR:
                    recs.append((n.spelling, kids[-1], n.location.line))
            elif n.kind == K.BINARY_OPERATOR and binop(n) == "=":
                kids = list(n.get_children())
                if len(kids) == 2:
                    lc = loc_of(kids[0], fn)
                    if lc:
                        add_flow(lc, kids[1], fn)
                    d = inner(kids[0])
                    if d is not None and d.kind == K.DECL_REF_EXPR and narrow(cls(kids[0].type)):
                        recs.append((d.spelling, kids[1], n.location.line))
            elif n.kind == K.CALL_EXPR:
                call_sig(n, fn)
        for name, rhs, line in recs:
            e = strip(rhs)
            while e is not None and e.kind == K.CSTYLE_CAST_EXPR:
                e = strip(list(e.get_children())[-1])
            if e is None:
                continue
            if e.kind == K.CALL_EXPR:
                kids = list(e.get_children())
                core = inner(kids[0]) if kids else None
                direct = (core is not None and core.kind == K.DECL_REF_EXPR and core.referenced is not None
                          and core.referenced.kind == K.FUNCTION_DECL)
                if cls(e.type)[0] == "P":
                    ptr_locals.add((name, line))
                elif not direct:
                    unres_locals[(name, line)] = e.location.line
        if recs:
            # passes of the locals as call arguments / stores
            passed = {}
            for n in f.walk_preorder():
                if n.kind == K.CALL_EXPR:
                    kids = list(n.get_children())
                    core = inner(kids[0]) if kids else None
                    direct = (core is not None and core.kind == K.DECL_REF_EXPR and core.referenced is not None
                              and core.referenced.kind == K.FUNCTION_DECL)
                    sg = sig_of(kids[0].type) if kids else None
                    for i, a in enumerate(n.get_arguments()):
                        d = inner(a)
                        if d is not None and d.kind == K.DECL_REF_EXPR:
                            ptrpar = False
                            if sg and sg[1] is not None and i < len(sg[1]) and sg[1][i][0][0] == "P":
                                ptrpar = True
                            passed.setdefault(d.spelling, []).append((n.location.line, direct, ptrpar))
                elif n.kind == K.BINARY_OPERATOR and binop(n) == "=":
                    kids = list(n.get_children())
                    if len(kids) == 2:
                        d = inner(kids[1])
                        if d is not None and d.kind == K.DECL_REF_EXPR:
                            passed.setdefault(d.spelling, []).append((n.location.line, "store", False))
            for (name, line) in ptr_locals:
                p = passed.get(name)
                if p:
                    out["locals"].append({"file": path, "line": line, "fn": fn, "name": name, "kind": "ptr",
                                          "ty": locals_t.get(name, ("?", "?"))[1], "pass": p[0][0]})
            for (name, line), cl in unres_locals.items():
                p = [x for x in passed.get(name, []) if x[0] > cl and (not x[1] or x[2])]
                if p:
                    out["locals"].append({"file": path, "line": line, "fn": fn, "name": name, "kind": "unres",
                                          "ty": locals_t.get(name, ("?", "?"))[1], "pass": p[0][0]})
        # the locals that hold a pointer (for the F-arg rank): recorded per file
        out.setdefault("ptrlocals", []).extend((fn, n) for n, _ in ptr_locals)

    for c in top.get_children():
        if not mine(c):
            continue
        if c.kind == K.FUNCTION_DECL:
            ps = [cls(a.type) for a in c.get_arguments()]
            used = {n.spelling for n in c.walk_preorder() if n.kind == K.DECL_REF_EXPR} if c.is_definition() else set()
            unused = [i for i, a in enumerate(c.get_arguments()) if a.spelling not in used]
            rec = (cls(c.result_type), ps, path, c.location.line, unused)
            if c.is_definition():
                out["defs"][c.spelling] = rec
                walk_fn(c)
            else:
                out["decls"].setdefault(c.spelling, rec)
        elif c.kind == K.VAR_DECL:
            visit_decl(c, None)
    return out


def resolve_all(res):
    facts, edges = {}, {}
    for r in res:
        for base, idx, fn in r["facts"]:
            facts.setdefault((base, idx), set()).add(fn)
        for base, idx, sb, si in r["edges"]:
            edges.setdefault(base, []).append((idx, sb, si))
    bases = {}
    for (b, i), v in facts.items():
        bases.setdefault(b, []).append((i, v))
    memo = {}

    def funcs(base, idx, seen):
        key = (base, idx)
        if key in memo:
            return memo[key]
        if key in seen:
            return set()
        seen = seen | {key}
        out = set()
        for i, v in bases.get(base, []):
            if idx == "*" or i == "*" or i == idx:
                out |= v
        for di, sb, si in edges.get(base, []):
            if idx == "*" or di == "*" or di == idx:
                out |= funcs(sb, idx if (di == "*" and si == "*") else si, seen)
        if len(seen) == 1:
            memo[key] = out
        return out

    return funcs


def classify(site, cal_name, cal, ptrlocals):
    rr, params, _f, _l, unused = cal
    rows = []
    rcs = site["res"]
    if rr[0] == "P" and narrow(rcs):
        rows.append(("F-result", "high", f"callee {cal_name} returns {rr[1]}, site receives {rcs[1]}"))
    elif rr[0] != rcs[0] and "V" not in (rr[0], rcs[0]) and (rr[0][0] in "FD" or rcs[0][0] in "FD"):
        rows.append(("F-class", "med", f"callee {cal_name} returns {rr[1]}, site expects {rcs[1]}"))
    elif rr[0] in ("F4", "D8") and rcs[0] != rr[0]:
        rows.append(("F-class", "med", f"callee {cal_name} returns {rr[1]}, site expects {rcs[1]}"))
    sp = site["params"] if site["params"] is not None else [x[0] for x in site["args"]]
    sargs = site["args"]

    def isf(c):
        return c[0] in ("F4", "D8")
    # integer-class and float-class parameters are numbered separately (x0.. and s0/d0.. on AArch64, r3.. and
    # f1.. on PowerPC): a position-wise comparison would pair an int with a float of another arity
    ci_ = [i for i, c in enumerate(params) if not isf(c)]
    si_ = [i for i, c in enumerate(sp) if not isf(c)]
    for k in range(min(len(ci_), len(si_))):
        pc, sc = params[ci_[k]], sp[si_[k]]
        ac = sargs[si_[k]] if si_[k] < len(sargs) else (sc, False, None, None)
        if pc[0] == "P" and narrow(sc):
            if ac[1] or ci_[k] in unused:
                continue
            high = ac[3] is not None and (site["fn"], ac[3]) in ptrlocals
            rows.append(("F-arg", "high" if high else "med",
                         f"arg {si_[k]}: callee {cal_name} takes {pc[1]}, site passes {sc[1]}"))
    cf = [i for i, c in enumerate(params) if isf(c)]
    sf = [i for i, c in enumerate(sp) if isf(c)]
    for k in range(min(len(cf), len(sf))):
        if params[cf[k]][0] != sp[sf[k]][0] and cf[k] not in unused:
            rows.append(("F-class", "med", f"float arg {k}: callee {cal_name} takes {params[cf[k]][1]}, "
                                           f"site passes {sp[sf[k]][1]}"))
    if len([i for i in cf if i not in unused]) > len(sf) and site["params"] is not None:
        rows.append(("F-class", "med", f"callee {cal_name} takes {len(cf)} float arg(s), site passes {len(sf)}"))
    return rows


def report(res, show_all):
    funcs = resolve_all(res)
    defs, decls = {}, {}
    for r in res:
        defs.update(r["defs"])
        for k, v in r["decls"].items():
            decls.setdefault(k, v)
    ptrlocals = {x for r in res for x in r.get("ptrlocals", [])}
    rows, seen = [], set()
    for r in res:
        for s in r["sites"]:
            names = set()
            for sr in s["srcs"]:
                if sr[0] == "fn":
                    names.add(sr[1])
                else:
                    names |= funcs(sr[1], sr[2], frozenset())
            for nm in sorted(names):
                cal = defs.get(nm) or decls.get(nm)
                if not cal:
                    continue
                for c, sev, d in classify(s, nm, cal, ptrlocals):
                    k = (s["file"], s["line"], s["col"], c, nm, d)
                    if k in seen:
                        continue
                    seen.add(k)
                    rows.append({"cls": c, "sev": sev, "file": lab(s["file"]), "line": s["line"], "fn": s["fn"],
                                 "callee": nm, "detail": d, "slot": s["text"]})
        for l in r["locals"]:
            sev = "med" if l["kind"] == "ptr" else "low"
            d = ("receives a pointer valued call result and is passed on" if l["kind"] == "ptr" else
                 "receives an indirect call result (callee unresolved) and is passed to a pointer/indirect call")
            rows.append({"cls": "F-local", "sev": sev, "file": lab(l["file"]), "line": l["line"], "fn": l["fn"],
                         "callee": "", "detail": f"{l['ty']} {l['name']} {d} (line {l['pass']})", "slot": l["name"]})
    order = {"high": 0, "med": 1, "low": 2}
    rows.sort(key=lambda o: (order[o["sev"]], o["cls"], o["file"], o["line"]))
    if not show_all:
        rows = [o for o in rows if o["sev"] != "low"]
    return rows


def main(argv):
    explicit = [a for a in argv[1:] if a.endswith(".c") and "=" not in a and Path(a).exists()]
    only = _only.value(argv)        # the report only: the callees a site resolves to are installed by other files (r790)
    files = source_files(_only.read_all(argv), data=True)
    for a in argv[1:]:
        if "=" in a and a.split("=")[0].endswith(".c"):
            tree, new = a.split("=", 1)
            new = str(Path(new).resolve())
            SUBST[new] = tree
            files = [f for f in files if f != tree] + [new]
    res = list(scan(files, per_file, label="files", cache=True, salt=sorted(SUBST.items())))
    out = report(res, "--all" in argv)
    if explicit:
        out = [o for o in out if o["file"] in explicit]
    if only:
        out = [o for o in out if only in o["file"]]
    for o in out:
        print(f"{o['sev'].upper():4} {o['cls']:8} {o['file']}:{o['line']} {o['fn']}: "
              f"{o['slot']} -> {o['callee'] or '-'}: {o['detail']}")
    counts = {}
    for o in out:
        counts[(o["cls"], o["sev"])] = counts.get((o["cls"], o["sev"]), 0) + 1
    for c in ("F-result", "F-arg", "F-class", "F-local"):
        print(f"{sum(v for (k, s), v in counts.items() if k == c)} finding(s) {c} "
              f"(high {counts.get((c, 'high'), 0)}, med {counts.get((c, 'med'), 0)}, low {counts.get((c, 'low'), 0)})")
    if "--json" in argv:
        Path(argv[argv.index("--json") + 1]).write_text(json.dumps(out, indent=1))
    if "--md" in argv:
        lines = ["# fnptr_audit", ""]
        for o in out:
            lines.append(f"- `{o['sev']}` `{o['cls']}` {o['file']}:{o['line']} {o['fn']} {o['slot']} -> "
                         f"{o['callee'] or '-'}: {o['detail']}")
        Path(argv[argv.index("--md") + 1]).write_text("\n".join(lines) + "\n")


if __name__ == "__main__":
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__)
        sys.exit(0)
    main(sys.argv)
