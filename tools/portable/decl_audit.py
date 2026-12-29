#!/usr/bin/env python3
"""Audit: an object declared in one TU with a type whose LP64 layout differs from its definition's.

The port links each data definition alone, so a local `extern T sym;` in a .c file whose T is larger
(or laid out differently) than the type the definition uses reads and writes the neighbours of
`sym` on the host (M-047, M-050, M-110). The tool parses every C file of the build, data units
included, for AArch64 LP64 (`_clang.py` flags), collects every file-scope variable declaration and
compares each declaration made in a `.c` file (header declarations are the generated-header lot's)
with the definition of the declaring file's version (declpick.py: its own region's, else USA's, r940):

  D-size    the declared type is larger than the defined one on LP64 (reads/writes past the object)
  D-shape   same-or-smaller size but a member the TU actually accesses through `sym` sits at another
            LP64 offset in the definition's type, or does not exist there (members listed with the
            accessing functions)
  D-stride  both are arrays of records whose element sizes differ on LP64 (indexing walks off)
  D-def     (r720) two definitions of one object in different files (a code TU and a data unit, or two code TUs;
            under -fcommon every tentative definition is a common symbol and ld keeps the largest): a leaf of the
            smaller one sits at another LP64 offset, width or pointer-ness in the larger. linkcheck L-size compares
            the sizes of such pairs only; this compares the layouts. Reported `bad`; a pair whose layouts agree is not
            listed. Pairs with a byte-array definition (`u8[N]`, a data unit's placeholder in retail layout) are skipped. Measured on HEAD fae5a6c7: 35
            such objects, 6 typed pairs, 0 rows; lbl_801A3220 (`AvDispMatState` / `fn_800756B0_State`) is the one with two code TUs.

Declarations whose canonical type spelling equals the definition's are skipped. Only declarations
whose TU accesses the object (any use) are reported; the accessing functions and the accessed member
paths are listed. Verdicts: `bad` (D-size or D-shape with an accessed member) / `info` (D-size with
no member access, plain whole-object use).

Only the address of the object used (`(whole)` notes: passed on or cast, never read through
the declared type) is `info`.

False-positive classes seen: an `extern` redeclaration of a `static` of the same TU (skipped); a declaration of an `extern u8 x[]` incomplete array (never flagged);
a definition split into several objects that the retail link keeps adjacent while the extern views the
cluster (flagged D-size; the fix is one owner, M-043/M-050); a definition in a data unit that is
`#if`-selected away on the host; same-named statics of different TUs (statics are ignored); a
definition type that is itself an opaque `u8[N]` blob while the extern is the real record (D-shape
cannot resolve members: reported as `opaque`, size-compared only).

Also FP: a definition that is the untyped blob of a data unit (`u8[N]`) whose only user declares the
typed record (internal offsets are self-consistent); a definition selected by `#if FZGX_RETAIL_LAYOUT`
(reported `info`, the two parses see different definitions); an over-declared extern whose accessed
members all lie inside the definition (harmless, `bad` only by size). Validated (r720) on the tree
b58578e00 (before M-036's third pass, the port's abi-check `pointer_storage` list): D-size reports 32 of its 34 rows (25 `bad`,
7 `info`: u8[4] / u32 words declared as pointers), the 2 others are header declarations (hdr_audit H-size).

Usage (decomp root): python3 tools/portable/decl_audit.py [--only SUBSTR] [--jobs N] [--json OUT] [--cache PICKLE]
"""
import json
import sys
import tempfile
if __name__ == "__main__":      # r10: an audit that ignored --help ran in full (a __main__ block: not in the cache digest)
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__ or "usage: see the header of %s" % sys.argv[0])
        sys.exit(0)

sys.path.insert(0, __file__.rsplit("/", 1)[0])
import _only  # noqa: E402
import declpick  # noqa: E402
from _clang import ARGS, K, ROOT, parse_memo, ppc_args, rel, scan, slotted, source_files  # noqa: E402
import clang.cindex as ci  # noqa: E402


def _tkind(t):
    return t.get_canonical().kind


def _elem(t):
    t = t.get_canonical()
    while t.kind in (ci.TypeKind.CONSTANTARRAY, ci.TypeKind.INCOMPLETEARRAY):
        t = t.element_type.get_canonical()
    return t


def _record_fields(t):
    t = _elem(t)
    if t.kind != ci.TypeKind.RECORD:
        return None
    return {f.spelling: f for f in t.get_fields() if f.spelling}


def _root_chain(c):
    """For a MEMBER_REF_EXPR, return (var name, [member names root first]) or None."""
    names = []
    while c is not None:
        if c.kind == K.MEMBER_REF_EXPR:
            names.append(c.spelling)
        elif c.kind == K.DECL_REF_EXPR:
            return c.spelling, list(reversed(names))
        elif c.kind not in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.ARRAY_SUBSCRIPT_EXPR, K.UNARY_OPERATOR,
                            K.CSTYLE_CAST_EXPR):
            return None
        kids = list(c.get_children())
        if not kids:
            return None
        c = kids[0]
    return None


def per_file(tu, path):
    decls, uses = [], {}
    main = path
    for c in tu.cursor.walk_preorder():
        if c.kind == K.VAR_DECL and c.semantic_parent.kind == K.TRANSLATION_UNIT:
            if c.storage_class == ci.StorageClass.STATIC:
                if c.location.file and rel(c.location.file.name) == path:
                    decls.append(dict(name=c.spelling, static=True))
                continue
            t = c.type
            incomplete = t.get_canonical().kind == ci.TypeKind.INCOMPLETEARRAY
            size = -1 if incomplete else t.get_size()
            hasdef = c.is_definition()
            ext = c.storage_class == ci.StorageClass.EXTERN
            f = c.location.file
            decls.append(dict(name=def_name(c), ext=ext and not hasdef, file=rel(f.name) if f else None,
                              line=c.location.line, ty=t.get_canonical().spelling, size=size,
                              incomplete=incomplete, tspell=t.spelling))
        elif c.kind == K.DECL_REF_EXPR and c.location.file and c.location.file.name == main:
            ref = c.referenced
            if ref is not None and ref.kind == K.VAR_DECL and ref.semantic_parent.kind == K.TRANSLATION_UNIT:
                uses.setdefault(c.spelling, set())
    # per-variable member paths and functions, with the declared type's offsets
    mem = {}
    for fn in tu.cursor.get_children():
        if fn.kind != K.FUNCTION_DECL or not fn.is_definition():
            continue
        if not fn.location.file or fn.location.file.name != main:
            continue
        for c in fn.walk_preorder():
            if c.kind == K.DECL_REF_EXPR:
                ref = c.referenced
                if ref is not None and ref.kind == K.VAR_DECL and ref.semantic_parent.kind == K.TRANSLATION_UNIT:
                    mem.setdefault(c.spelling, {}).setdefault(fn.spelling, set()).add(())
            if c.kind == K.MEMBER_REF_EXPR:
                r = _root_chain(c)
                if r:
                    var, chain = r
                    ref = None
                    d = mem.setdefault(var, {}).setdefault(fn.spelling, set())
                    d.add(tuple(chain))
    # declared-type offsets for accessed paths, keyed by var
    ty = {}
    for c in tu.cursor.get_children():
        if c.kind == K.VAR_DECL and c.spelling in mem:
            ty[c.spelling] = c.type
    paths = {}
    for var, fns in mem.items():
        t = ty.get(var)
        if t is None:
            continue
        for fn, ps in fns.items():
            for p in ps:
                paths.setdefault(var, []).append((fn, ".".join(p)))
    return path, decls, paths


PPC_ARGS = ppc_args(ARGS)


def def_name(c):
    """The link name of a variable: for a definition `T obj __asm__("lbl_x") = ...` (the host-branch object that owns the retail
    symbol `lbl_x`: load.c's LoadStream, sel_static_disp.c's format string) the label, which is what every header and every other
    file spells; else the spelling. An extern alias (`X__fzgx_offset_N __asm__("lbl_x")`) keeps its own name: it is no definition."""
    if c.storage_class != ci.StorageClass.EXTERN or c.is_definition():
        for x in c.get_children():
            if x.kind == K.ASM_LABEL_ATTR:
                return x.spelling
    return c.spelling


def _flatten(t, base, path, out, budget=2000):
    t = t.get_canonical()
    if len(out) > budget:
        return
    if t.kind == ci.TypeKind.RECORD:
        for f in t.get_fields():
            off = base + f.get_field_offsetof() // 8
            _flatten(f.type, off, path + ("." + f.spelling if f.spelling else ""), out, budget)
    elif t.kind == ci.TypeKind.CONSTANTARRAY:
        e = t.element_type.get_canonical()
        n = t.get_array_size()
        if e.kind in (ci.TypeKind.RECORD, ci.TypeKind.CONSTANTARRAY):
            for i in range(min(n, 4)):
                _flatten(e, base + i * e.get_size(), path + f"[{i}]", out, budget)
        else:
            out.append((path, base, e.get_size(), n, e.kind == ci.TypeKind.POINTER))
    else:
        out.append((path, base, t.get_size(), 1, t.kind == ci.TypeKind.POINTER))


def _leaves(file, name, args, definition):
    """Leaves of the variable's type as this file sees it: its definition, or the declaration the
    file itself makes (a header's declaration of the same name is not the one under test)."""
    tu = parse_memo(str(ROOT / file), args)
    for c in tu.cursor.get_children():
        if c.kind != K.VAR_DECL or def_name(c) != name:
            continue
        if definition and c.storage_class == ci.StorageClass.EXTERN and not c.is_definition():
            continue
        if not definition and (not c.location.file or rel(c.location.file.name) != file):
            continue
        out = []
        _flatten(c.type, 0, "", out)
        return out
    return None


def _strip(path):
    import re
    return re.sub(r"\[\d+\]", "", path)


@slotted
def _judge_job(a):
    try:
        return judge(*a)
    except Exception as e:  # noqa: BLE001
        return None, [f"error {e}"]


def judge(file, name, decl_file, uses):
    """(verdict, notes) for the declaration in `file` against the definition in `decl_file`."""
    dl, dp = _leaves(file, name, ARGS, False), _leaves(file, name, PPC_ARGS, False)
    fl, fp = _leaves(decl_file, name, ARGS, True), _leaves(decl_file, name, PPC_ARGS, True)
    if not (dl and dp and fl and fp):
        return None, ["leaves unavailable"]
    if {p[0] for p in fp} != {q[0] for q in fl}:
        return "info", ["definition is #if FZGX_RETAIL_LAYOUT-selected: PowerPC and host types differ"]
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
        for key, (fpl, fll) in fpp.items():
            if fpl[1] <= pp[1] < fpl[1] + fpl[2] * fpl[3]:
                hit = (fpl, fll)
                break
        if hit is None:
            notes.append(f"{q[0] or '(whole)'}: ppc+{pp[1]:#x} past the definition")
            continue
        fpl, fll = hit
        idx, within = divmod(pp[1] - fpl[1], fpl[2])
        defoff = fll[1] + idx * fll[2] + within
        # a pointer slot over a bare scalar word (or the reverse) is the handle classes' business;
        # a pointer over a byte/word array that is large enough is plain storage
        if defoff != q[1] or (q[4] != fll[4] and fll[3] == 1 and q[2] != fll[2]):
            notes.append(f"{q[0] or '(whole)'}: ppc+{pp[1]:#x} host+{q[1]:#x} here, host+{defoff:#x}"
                         f"{' (pointer slot vs word)' if q[4] != fll[4] else ''} in the definition")
    return ("bad" if notes else "ok"), notes


def selftest(script=__file__):
    """A name defined by the USA, PAL and JP files with a type each: every declaration is judged against its own version's (r940).
    The paths sort so that the wrong definition is the first one scanned, and `aa_japan.c` carries no `_jp`."""
    usa = {"rel/m/data/def_usa.c": "int x[2];\nint z[4];\nint w[4];\n",
           "rel/m/use_usa.c": "extern int x[2];\nextern int z[4];\nint f_usa(void) { return x[1] + z[3]; }\n"}
    pal = {"rel/m/aa_pal.c": "int x[4];\nint z[1];\n",
           "rel/m/use_pal.c": "extern int x[4];\nextern int z[4];\nextern int w[4];\nint f_pal(void) { return x[3] + z[3] + w[3]; }\n"}
    jp = {"rel/m/aa_japan.c": "short x[1];\nint w[1];\n",
          "rel/m/use_jp.c": "extern short x[1];\nextern int w[1];\nint f_jp(void) { return x[0] + w[0]; }\n"}
    with tempfile.TemporaryDirectory(prefix="decl_selftest_") as tmp:
        declpick.mini_tree(tmp, usa, pal, jp)
        rows = declpick.run_on_tree(script, tmp, "--regional")
    got = sorted((r["file"], r["sym"]) for r in rows if r["kind"] != "D-def")
    want = [("src/rel/m/use_pal.c", "z")]       # PAL defines z[1] and declares z[4]; w has no PAL definition: USA's, not JP's
    return declpick.report("decl_audit", 1, [] if got == want else [f"rows {got}, expected {want}"])


def main(argv):
    if "--selftest" in argv:
        return selftest()
    only = _only.value(argv)      # the report only: a declaration is judged against the definition, which another file holds (r790)
    files = source_files(_only.read_all(argv), data=True)
    defs, exts, acc = {}, [], {}
    import pickle
    cache = argv[argv.index("--cache") + 1] if "--cache" in argv else None
    import os
    if cache and os.path.exists(cache):
        scanned = pickle.load(open(cache, "rb"))
    else:
        scanned = list(scan(files, per_file, label="files", cache=True))
        if cache:
            pickle.dump(scanned, open(cache, "wb"))
    statics = {(path, d["name"]) for path, decls, _ in scanned for d in decls if d.get("static")}
    picker = declpick.Picker(ROOT)
    for path, decls, paths in scanned:
        for d in decls:
            if d.get("static"):
                continue
            if d["ext"]:
                if d["file"] == path and path.endswith(".c"):
                    exts.append((path, d))
            elif d["file"]:
                defs.setdefault(d["name"], []).append((path, d))    # the unit that was parsed: d["file"] drops its version
        for var, lst in paths.items():
            acc[(path, var)] = lst
    res, seen, todo = [], set(), []
    # D-def: the same object defined in several files with different types
    by_def, static_names = {}, {n for _, n in statics}
    for path, decls, _ in scanned:
        for d in decls:
            if not d.get("static") and not d["ext"] and d.get("file") and d["file"].endswith(".c") \
                    and d["name"] not in static_names and not d["incomplete"]:
                by_def.setdefault(d["name"], {}).setdefault(d["file"], d)
    pairs = []

    def blob(d):
        return d["ty"].startswith(("char[", "unsigned char[", "signed char["))

    for name, files_ in sorted(by_def.items()):
        if len(files_) < 2 or len({d["ty"] for d in files_.values()}) < 2:
            continue
        ds = sorted(files_.values(), key=lambda d: (d["size"], d["file"]))
        for i, a in enumerate(ds):
            for b in ds[i + 1:]:
                if a["ty"] != b["ty"] and not blob(a) and not blob(b):  # a byte array is a data unit's placeholder (retail layout)
                    pairs.append((a, b))
                    if a["size"] == b["size"]:
                        pairs.append((b, a))
    for path, d in exts:
        name = d["name"]
        if (path, name) in seen or (path, name) in statics:
            continue  # an extern redeclaration of a file-local static is that static
        seen.add((path, name))
        if name not in defs or d["incomplete"]:
            continue
        unit, df = picker.best(defs[name], path, lambda c: c[0])[0]
        if df["incomplete"] or df["ty"] == d["ty"]:
            continue
        uses = sorted(set(acc.get((path, name), [])))
        o = dict(file=path, line=d["line"], sym=name, declared=d["tspell"], dsize=d["size"],
                 defined=df["tspell"], defsize=df["size"], deffile=df["file"], uses=uses, kind="D-shape",
                 verdict="ok", notes=[])
        if not uses:
            if d["size"] > df["size"]:
                o.update(kind="D-size", verdict="info", notes=["declared, never used in the TU"])
            else:
                continue
        else:
            if d["size"] > df["size"]:
                o["kind"] = "D-size"
            todo.append((o, (path, name, unit, uses), d["size"] > df["size"]))
            continue
        res.append(o)
    import multiprocessing
    jobs = int(argv[argv.index("--jobs") + 1]) if "--jobs" in argv else os.cpu_count() or 1
    print(f"{len(todo)} declarations to judge", file=sys.stderr)
    with multiprocessing.get_context("fork").Pool(jobs) as pool:
        verdicts = pool.map(_judge_job, [t[1] for t in todo], chunksize=1)
    for (o, _, larger), (v, notes) in zip(todo, verdicts):
        o["notes"] = notes
        o["verdict"] = v or "info"
        if o["verdict"] == "bad" and notes and all(n.startswith("(whole)") for n in notes):
            o["verdict"] = "info"  # only the address of the object is used: the layouts never meet
        if larger and o["verdict"] == "ok":
            o["verdict"] = "bad"
            o["notes"].append("declared larger than the definition")
        if o["verdict"] != "ok":
            res.append(o)
    if pairs:
        print(f"{len(pairs)} definition pair(s) to compare", file=sys.stderr)
        with multiprocessing.get_context("fork").Pool(jobs) as pool:
            pv = pool.map(_judge_job, [(a["file"], a["name"], b["file"], []) for a, b in pairs], chunksize=1)
        merged = {}
        for (a, b), (v, notes) in zip(pairs, pv):
            if v != "bad":
                continue
            k = (a["name"], a["file"], b["file"])
            merged.setdefault(k, (a, b, []))[2].extend(notes)
        for (name, fa, fb), (a, b, notes) in merged.items():
            res.append(dict(file=fa, line=a["line"], sym=name, declared=a["tspell"], dsize=a["size"], defined=b["tspell"],
                            defsize=b["size"], deffile=fb, uses=[], kind="D-def", verdict="bad", notes=sorted(set(notes))))
    if only:
        res = [o for o in res if only in o["file"]]
    if "--json" in argv:
        open(argv[argv.index("--json") + 1], "w").write(json.dumps(res, indent=1))
    for o in sorted(res, key=lambda r: (r["verdict"], r["file"], r["line"])):
        fns = sorted({u[0] for u in o["uses"]})
        print(f"{o['verdict']:4} {o['kind']:7} {o['file']}:{o['line']} {o['sym']}: {o['declared']} ({o['dsize']}) "
              f"vs {o['defined']} ({o['defsize']}) @ {o['deffile']} fns={fns[:5]}")
        for n in o["notes"][:4]:
            print("       " + n)
    print(f"{len(res)} finding(s)")


if __name__ == "__main__":
    sys.exit(main(sys.argv))
