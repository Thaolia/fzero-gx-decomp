#!/usr/bin/env python3
"""Audit: a table indexed by the language word or the machine class has fewer host rows than the version's index range.

Retail lays tables back to back, so a read past the end of one lands in the next; the port links every data object alone, so
the host reads another object. Seen with the story-mode stock table `lbl_1_rodata_DCD4` (4 rows, Story uses classes 5 to 7;
found by comparing with upstream, no audit reported it). The neighbours look elsewhere: `idxext` follows literals into a
table of known size, `idxdomain` bounds an index by its type, `shortarr` member arrays of 0..2 elements, `idxunder`
negative values, `rowindex` a PAL retail object larger than USA's.

`SOURCES` states, per version, the largest value each index takes, with where that comes from. An index is a source when it
is the source's expression through casts and parentheses, a local or a file-local value assigned from it, or a parameter that
a caller fills with it (followed to a fixed point). A dimension is the declared one, or for an `extern T x[]` the element
count of the definition (data units included). Arithmetic on the value (`x - 1`, `x * 3`) is another audit's.

  R-rows    the subscripted dimension is <= the source's largest value (candidate)
  R-guarded the same, and the function orders that index (`<`, `>=`, `switch`) somewhere (info: read the test)

A row is a candidate, not a proof: the class is 0..3 outside one mode, so a table read only by that mode's code is fine; say
so in `rowcount_triage.json` (`[{"file", "fn", "table", "why"}]`). Run once per version: the dimension may differ.

  python3 tools/portable/rowcount_audit.py [--version GFZE01|GFZP01|GFZJ01] [--all] [--json OUT] [--jobs N] [--only SUBSTR]
        [--no-triage] [--no-scan-cache] [--selftest]

Exit 1 while a candidate is open. Not seen: a pointer alias taken in a struct or passed as a parameter, a pointer walk `*(table + i)`, a table behind a pointer (no dimension), a value
kept in a struct member or a global other than the sources, a constant index that a version numbers differently (the PAL
profile constants: `twin_audit.py` / asmcheck).
"""
import json
import sys
from pathlib import Path

if __name__ == "__main__":
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__)
        sys.exit(0)

sys.path.insert(0, str(Path(__file__).resolve().parent))
import _clang  # noqa: E402
import _only  # noqa: E402
import portflags  # noqa: E402
from _clang import K, rel, scan, source_files  # noqa: E402
import clang.cindex as ci  # noqa: E402

TK = ci.TypeKind
CLASS_OBJECT = "lbl_1_bss_8B3A0"
SOURCES = {
    "class": {
        "calls": ("fn_1_3FC9C",), "globals": (), "member": (CLASS_OBJECT, 8),
        "max": {"GFZE01": 7, "GFZP01": 7, "GFZJ01": 7},
        "why": "fn_1_C3A0C keeps the class in 5..7 when lbl_1_bss_960 == 9 (story), in 0..3 otherwise",
    },
    "language": {
        "calls": (), "globals": ("lbl_801A66B4",), "member": None,
        "max": {"GFZE01": 0, "GFZP01": 4, "GFZJ01": 5},
        "why": "USA sets 0 (game_main.c), PAL the five languages of fn_1_A08, JP 0 or 5 by the font encoding",
    },
}
WRAP = (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR)


def unwrap(e):
    """The expression behind casts and parentheses (same value)."""
    while e is not None and e.kind in WRAP:
        kids = list(e.get_children())
        if not kids:
            break
        e = kids[-1]
    return e


def variable_key(ref, here, fn):
    """A node of the flow for a local, a parameter or a file-scope variable (None for anything else)."""
    if ref is None or ref.kind not in (K.VAR_DECL, K.PARM_DECL):
        return None
    parent = ref.semantic_parent
    if parent is not None and parent.kind == K.TRANSLATION_UNIT:
        return f"static:{here}:{ref.spelling}" if ref.storage_class == ci.StorageClass.STATIC else f"global:{ref.spelling}"
    return f"local:{here}:{fn}:{ref.spelling}"


def atom(e, here, fn):
    """The node an expression takes its value from: a source name, a variable, a call result, or None."""
    e = unwrap(e)
    if e is None:
        return None
    if e.kind == K.UNARY_OPERATOR:
        # `*(u32 *)&lbl_801A66B4`, and a pointer alias `u32 *p = &lbl_801A66B4; *p`: the node of what is addressed
        op = next(iter(e.get_tokens()), None)
        if op is not None and op.spelling in ("*", "&"):
            return atom(next(iter(e.get_children()), None), here, fn)
        return None
    if e.kind == K.CALL_EXPR:
        ref = e.referenced
        name = ref.spelling if ref is not None else ""
        for source, spec in SOURCES.items():
            if name in spec["calls"]:
                return source
        return f"ret:{name}" if name else None
    if e.kind == K.DECL_REF_EXPR:
        ref = e.referenced
        for source, spec in SOURCES.items():
            if ref is not None and ref.spelling in spec["globals"]:
                return source
        return variable_key(ref, here, fn)
    if e.kind == K.MEMBER_REF_EXPR:
        field = e.referenced
        if field is None or field.kind != K.FIELD_DECL:
            return None
        for source, spec in SOURCES.items():
            member = spec["member"]
            if member and field.get_field_offsetof() == member[1] * 8:
                base = next(iter(e.get_children()), None)
                if base is None:
                    continue
                t = base.type.get_canonical()
                record = t.get_pointee().get_canonical() if t.kind == TK.POINTER else t
                if member[0].split("lbl_")[-1] in record.spelling:      # `Obj_1_bss_8B3A0 *state; state->unk_8`
                    return source
                while base is not None and base.kind in WRAP + (K.UNARY_OPERATOR,):
                    kids = list(base.get_children())
                    base = kids[-1] if kids else None
                if base is not None and base.kind == K.DECL_REF_EXPR and base.spelling == member[0]:
                    return source
    return None


def array_extent(t):
    t = t.get_canonical()
    return t.element_count if t.kind == TK.CONSTANTARRAY else None


def table_of(e):
    """(name, declared dimension or None, is an incomplete extern, subscript depth) of the array a subscript indexes."""
    base = e
    while base is not None and base.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
        kids = list(base.get_children())
        if len(kids) != 1:
            break
        base = kids[0]
    if base is None:
        return None
    t = base.type.get_canonical()
    depth, walk = 0, base
    while walk is not None and walk.kind in (K.ARRAY_SUBSCRIPT_EXPR,) + WRAP:
        kids = list(walk.get_children())
        if walk.kind == K.ARRAY_SUBSCRIPT_EXPR:
            depth += 1
        walk = kids[0] if kids else None
    if t.kind == TK.POINTER and t.get_pointee().get_canonical().kind == TK.CONSTANTARRAY:
        inner = unwrap(base)
        source = inner.type.get_canonical() if inner is not None else None
        row = t.get_pointee().get_size()
        if source is not None and source.kind == TK.CONSTANTARRAY and row > 0:
            return inner.spelling, source.get_size() // row, False, depth
        return None
    if t.kind == TK.CONSTANTARRAY:
        name = walk.spelling if walk is not None else "?"
        return name, t.element_count, False, depth
    if t.kind == TK.INCOMPLETEARRAY and base.kind == K.DECL_REF_EXPR:
        return base.spelling, None, True, depth
    return None


def per_file(tu, path):
    errors = sum(1 for d in tu.diagnostics if d.severity >= ci.Diagnostic.Error)
    here = rel(path)
    flows, subscripts, sizes, compared = [], [], {}, []

    def flow(dst, expr, fn):
        src = atom(expr, here, fn)
        if src and dst:
            flows.append((dst, src))

    def walk(c, fn):
        k = c.kind
        kids = list(c.get_children())
        if k == K.VAR_DECL and fn and kids:
            flow(f"local:{here}:{fn}:{c.spelling}", kids[-1], fn)
        elif k == K.BINARY_OPERATOR and len(kids) == 2:
            op = c.binary_operator
            if op == ci.BinaryOperator.Assign:
                left = unwrap(kids[0])
                if left.kind == K.DECL_REF_EXPR:
                    flow(variable_key(left.referenced, here, fn), kids[1], fn)
            elif op in (ci.BinaryOperator.LT, ci.BinaryOperator.GT, ci.BinaryOperator.LE, ci.BinaryOperator.GE):
                # `==` / `!=` bound nothing (`lang == 5` picks a scale, then the table is read with any language)
                for side in kids:
                    got = atom(side, here, fn)
                    if got:
                        compared.append((fn, got))
        elif k == K.SWITCH_STMT and kids:
            got = atom(kids[0], here, fn)
            if got:
                compared.append((fn, got))
        elif k == K.RETURN_STMT and kids:
            flow(f"ret:{fn}", kids[0], fn)
        elif k == K.CALL_EXPR:
            ref = c.referenced
            if ref is not None and ref.kind == K.FUNCTION_DECL:
                for i, a in enumerate(c.get_arguments()):
                    src = atom(a, here, fn)
                    if src:
                        flows.append((f"param:{ref.spelling}:{i}", src))
        elif k == K.ARRAY_SUBSCRIPT_EXPR and len(kids) == 2:
            table = table_of(kids[0])
            index = atom(kids[1], here, fn)
            if table and index:
                name, dim, extern, depth = table
                subscripts.append({"file": here, "line": c.location.line, "fn": fn, "table": name, "dim": dim,
                                   "extern": extern, "depth": depth, "index": index})
        for child in kids:
            walk(child, fn)

    for top in tu.cursor.get_children():
        if top.location.file is None:
            continue
        if top.kind == K.VAR_DECL:
            n = array_extent(top.type)
            if n is not None and top.is_definition():
                sizes[top.spelling] = n
        if rel(top.location.file.name) != here:
            continue
        if top.kind == K.FUNCTION_DECL and top.is_definition():
            fn = top.spelling
            for i, p in enumerate(top.get_arguments()):
                flows.append((f"local:{here}:{fn}:{p.spelling}", f"param:{fn}:{i}"))
            for child in top.get_children():
                walk(child, fn)
    return {"flows": flows, "subscripts": subscripts, "sizes": sizes, "compared": compared, "errors": errors,
            "path": here}


def analyse(results, version):
    into = {}
    for r in results:
        for dst, src in r["flows"]:
            into.setdefault(dst, set()).add(src)
    reach = {name: {name} for name in SOURCES}
    changed = True
    while changed:
        changed = False
        for dst, srcs in into.items():
            got = set()
            for s in srcs:
                got |= reach.get(s, set())
            if got - reach.get(dst, set()):
                reach.setdefault(dst, set()).update(got)
                changed = True
    sizes = {}
    for r in results:
        for name, n in r["sizes"].items():
            sizes[name] = max(n, sizes.get(name, 0))
    compared = {(r["path"], fn, a) for r in results for fn, a in r["compared"]}
    rows = {}
    for r in results:
        for s in r["subscripts"]:
            dim = sizes.get(s["table"]) if s["extern"] else s["dim"]
            if dim is None:
                continue
            for source in sorted(reach.get(s["index"], ())):
                top = SOURCES[source]["max"][version]
                if dim > top:
                    continue
                guarded = (s["file"], s["fn"], s["index"]) in compared
                check = "R-guarded" if guarded else "R-rows"
                table = s["table"] + "[]" * s["depth"]
                why = f"`{table}` has {dim} row(s), the {source} index goes to {top}"
                key = f"{check}|{s['file']}|{s['fn']}|{why}"
                rows.setdefault(key, {"key": key, "check": check, "file": s["file"], "line": s["line"], "fn": s["fn"],
                                      "table": s["table"], "dim": dim, "source": source, "why": why,
                                      "severity": "info" if guarded else "high"})
    return sorted(rows.values(), key=lambda x: (x["severity"], x["file"], x["line"], x["key"]))


def set_version(version):
    """The parse defines and include directory of `version` (`_clang.ARGS` is GFZE01's)."""
    if version == "GFZE01":
        return
    old = portflags.version_defines("GFZE01", declspec=False)
    args = [a for a in _clang.ARGS if a not in old] + portflags.version_defines(version, declspec=False)
    _clang.ARGS[:] = [a.replace("build/GFZE01/include", f"build/{version}/include") for a in args]


def files_of(version, argv):
    files = source_files(_only.read_all([a for a in argv if a != "--regional"]), data=True)
    if version != "GFZE01":
        import regunits
        files = sorted(set(files) | {str(u) for u in regunits.dedupe_units(regunits.all_units(version))})
    return files


def triage(rows, path):
    entries = json.loads(path.read_text()) if path.exists() else []
    used = set()
    for r in rows:
        for n, e in enumerate(entries):
            if e["file"] == r["file"] and e["fn"] == r["fn"] and e["table"] == r["table"]:
                r["severity"], r["why_triaged"] = "info", e["why"]
                used.add(n)
                break
    return [e for n, e in enumerate(entries) if n not in used]


SELFTEST = {
    "data.c": "const unsigned short short_table[4] = {5, 4, 3, 1};\nconst unsigned short long_table[8] = {1};\n",
    "use.c": """
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
struct { u32 pad[2]; u8 unk_8; } lbl_1_bss_8B3A0;
u32 lbl_801A66B4;
extern u8 fn_1_3FC9C(void);
extern const u16 short_table[];
extern const u16 long_table[];
int two[2][3]; int five[5]; u16 out;
static void helper(int n) { out = short_table[n]; }
void stock(void) { out = short_table[fn_1_3FC9C()]; }
void enough(void) { out = long_table[fn_1_3FC9C()]; }
void local(void) { int cup = (u8) lbl_1_bss_8B3A0.unk_8; out = two[cup][0]; }
void caller(void) { helper(fn_1_3FC9C()); }
void guarded(void) { u32 c = fn_1_3FC9C(); if (c < 4) out = short_table[c]; }
void spoken(void) { out = five[lbl_801A66B4]; out = two[1][lbl_801A66B4]; }
void other(int k) { out = short_table[k]; }
void deref_cast(void) { out = two[*(u32 *)&lbl_801A66B4][0]; }
void deref_alias(void) { u32 *p = &lbl_801A66B4; out = two[*p][0]; }
void equal(void) { u32 c = fn_1_3FC9C(); if (c == 5) out = 0; out = short_table[c]; }
typedef struct { u32 pad[2]; u8 unk_8; } Obj_1_bss_8B3A0;
void through(Obj_1_bss_8B3A0 *state) { struct { u32 a[24]; } choices; out = ((u32 (*)[6])choices.a)[state->unk_8][0]; }
int kept;
void keep_class(void) { kept = fn_1_3FC9C(); }
void draw_kept(void) { out = two[0][kept]; out = two[kept][0]; }
""",
}


def selftest():
    index = ci.Index.create()
    results = []
    import tempfile
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp).resolve()
        old = _clang.ROOT
        _clang.ROOT = root
        _clang._rel_memo.clear()
        try:
            for name, text in SELFTEST.items():
                (root / name).write_text(text)
                results.append(per_file(index.parse(str(root / name), args=_clang.ARGS), str(root / name)))
            usa = {(r["check"], r["fn"], r["table"]) for r in analyse(results, "GFZE01")}
            pal = {(r["check"], r["fn"], r["table"]) for r in analyse(results, "GFZP01")}
        finally:
            _clang.ROOT = old
            _clang._rel_memo.clear()
    want_usa = {("R-rows", "stock", "short_table"), ("R-rows", "local", "two"), ("R-rows", "helper", "short_table"),
                ("R-guarded", "guarded", "short_table"), ("R-rows", "through", "a"), ("R-rows", "draw_kept", "two"), ("R-rows", "equal", "short_table")}
    want_pal = want_usa | {("R-rows", "spoken", "two"), ("R-rows", "deref_cast", "two"), ("R-rows", "deref_alias", "two")}
    ok = usa == want_usa and pal == want_pal
    if not ok:
        print("USA", sorted(usa ^ want_usa), "PAL", sorted(pal ^ want_pal))
    print(f"selftest: USA {len(usa & want_usa)}/{len(want_usa)}, PAL {len(pal & want_pal)}/{len(want_pal)}: "
          + ("OK" if ok else "FAIL"))
    return 0 if ok else 1


def main(argv):
    if "--selftest" in argv:
        return selftest()
    version = argv[argv.index("--version") + 1] if "--version" in argv else "GFZE01"
    set_version(version)
    files = files_of(version, argv)
    results = list(scan(files, per_file, label="files", cache=True, salt=version))
    bad = [r["path"] for r in results if r["errors"]]
    rows = analyse(results, version)
    stale = [] if "--no-triage" in argv else triage(rows, Path(__file__).resolve().with_name("rowcount_triage.json"))
    only = _only.value(argv)
    rows = [r for r in rows if _only.keep(only, r["file"], r["fn"])]
    if "--json" in argv:
        Path(argv[argv.index("--json") + 1]).write_text(json.dumps(rows, indent=1))
    for r in rows:
        if "--all" in argv or r["severity"] != "info":
            print(f"{r['severity']:4} {r['check']:9} {r['file']}:{r['line']} {r['fn']}: {r['why']}")
    opened = sum(1 for r in rows if r["severity"] != "info")
    print(f"{version}: {len(files)} files, {len(bad)} with parse errors, {len(rows)} rows, {opened} open")
    if stale and not only:
        print(f"{len(stale)} triage entr(ies) match no row")
    return 1 if opened else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
