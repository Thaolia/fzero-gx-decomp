#!/usr/bin/env python3
"""Audit: a function prototype written in one file that disagrees with the function's definition
in how it passes or returns a pointer (M-055 family: wrong local `extern`).

`lp64_audit.py` P-decl already compares the AArch64 argument classes of every prototype with its
definition (pointer against 32-bit integer, float classes, struct by value) but only for the files a
GFZE01 unit compiles, skips the return check when either side is `void`, and cannot see two
pointers of different record types. This tool does not replace P-decl; it reads the same facts on
every `.c` file of the tree, `*_regional.c` fragments (PAL/JP only, never a GFZE01 unit) included,
and reports the pointer/integer cases with stable keys:

  R-int      a pointer is returned through a 32-bit integer (or the reverse): the host truncates it
  R-void     the prototype returns a value but the definition returns `void` (x0 is whatever the callee
             left there; info: harmless while no caller reads the value, `lp64_audit.py` P-ret decides that)
  R-record   both return pointers but their pointee records differ (`Object *` against `void *`):
             the fake type travels to the callers (info: same register)
  R-uptr     a pointer returned as a 64-bit integer (`uptr`, `u64`): same register, kept to align (info)
  P-int      a pointer parameter declared as a 32-bit integer (or the reverse) (defect)
  P-class    a floating or struct-by-value class against another one (defect)
  P-uptr     a pointer parameter declared as a 64-bit integer (`uptr`) (info)
  P-count    a different number of parameters between two prototypes (info; unprototyped
             declarations and variadic functions are `lp64_audit.py` P's)

A parameter is compared by AArch64 class (`pointer`, 32-bit, 64-bit, float, double, record), so
`const char *` against `u8 *` or `void *` is not a finding. Declarations in headers are reported
once (`include/...`); generated headers are the generated-header lot's, marked `generated`.
The definition is searched in the same module first (`src/rel/<module>/`), then anywhere; a name
defined in several modules without one in the declaring module is skipped.

Keys are `file|function|check|param|declared signature|occurrence` (no line numbers), so a triage
file survives edits of unrelated lines.

Usage (decomp root): python3 tools/portable/protomatch_audit.py [--only SUBSTR] [--jobs N]
                     [--defects-only] [--json OUT] [--no-scan-cache]
"""
import json
import re
import sys
if __name__ == "__main__":      # r10: an audit that ignored --help ran in full (a __main__ block: not in the cache digest)
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__ or "usage: see the header of %s" % sys.argv[0])
        sys.exit(0)

sys.path.insert(0, __file__.rsplit("/", 1)[0])
import _only  # noqa: E402
from _clang import ARGS, K, ROOT, generated_header, rel, scan, source_files  # noqa: E402
import clang.cindex as ci  # noqa: E402

TK = ci.TypeKind
INT_KINDS = {TK.BOOL, TK.CHAR_U, TK.UCHAR, TK.CHAR16, TK.CHAR32, TK.USHORT, TK.UINT, TK.ULONG, TK.ULONGLONG,
             TK.UINT128, TK.CHAR_S, TK.SCHAR, TK.WCHAR, TK.SHORT, TK.INT, TK.LONG, TK.LONGLONG, TK.INT128,
             TK.ENUM}
PTR_KINDS = {TK.POINTER, TK.BLOCKPOINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY,
             TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO}
SEVERITY = {"R-int": "defect", "R-void": "info", "P-int": "defect", "P-class": "defect",
            "R-record": "info", "R-uptr": "info", "P-uptr": "info", "P-count": "info"}


def cls(t):
    t = t.get_canonical()
    k = t.kind
    if k in PTR_KINDS:
        return "ptr"
    if k in INT_KINDS:
        return "i8" if t.get_size() == 8 else "i4"
    if k == TK.FLOAT:
        return "f4"
    if k in (TK.DOUBLE, TK.LONGDOUBLE):
        return "f8"
    if k == TK.RECORD:
        return "rec"
    if k == TK.VOID:
        return "void"
    return k.name.lower()


def pointee(t):
    """Record name a pointer type points at ('' when it is not a record: void, char, scalars)."""
    t = t.get_canonical()
    if t.kind == TK.POINTER:
        p = t.get_pointee().get_canonical()
        while p.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            p = p.element_type.get_canonical()
        if p.kind == TK.RECORD:
            return re.sub(r"\b(const|volatile)\b\s*", "", p.spelling).strip()
    return ""


def sig(c):
    t = c.type
    ps = [a.type.spelling for a in c.get_arguments()] if t.kind == TK.FUNCTIONPROTO else ["?"]
    return f"{c.result_type.spelling} {c.spelling}({', '.join(ps)})"


def describe(c, path, definition):
    t = c.type.get_canonical()
    proto = t.kind == TK.FUNCTIONPROTO
    args = list(c.get_arguments()) if proto else []
    f = c.location.file
    return {"name": c.spelling, "file": rel(f.name) if f else path, "def": definition, "proto": proto,
            "variadic": bool(proto and t.is_function_variadic()), "sig": sig(c),
            "rcls": cls(t.get_result()), "rtype": c.result_type.spelling, "rrec": pointee(t.get_result()),
            "pcls": [cls(a.type) for a in args], "ptype": [a.type.spelling for a in args],
            "static": c.storage_class == ci.StorageClass.STATIC}


def per_file(tu, path):
    out = []
    for c in tu.cursor.walk_preorder():
        if c.kind != K.FUNCTION_DECL or c.location.file is None or c.spelling.startswith("__builtin"):
            continue
        where = rel(c.location.file.name)
        if where is None:
            continue
        isdef = c.is_definition()
        if isdef and (where != path or c.storage_class == ci.StorageClass.STATIC):
            continue
        out.append(describe(c, path, isdef))
    return out


def module_of(path):
    m = re.match(r"src/rel/([^/]+)/", path)
    return m.group(1) if m else "dol" if path.startswith("src/dol/") else path.split("/")[0]


def judge(d, f):
    """List of (check, param index or -1, why) for declaration d against definition f."""
    rows = []
    r, s = d["rcls"], f["rcls"]
    if r != s and "void" not in (r, s):
        if {r, s} == {"ptr", "i4"}:
            rows.append(("R-int", -1, f"returns `{d['rtype']}` here, `{f['rtype']}` in the definition: an address "
                         "crosses a 32-bit return"))
        elif {r, s} == {"ptr", "i8"}:
            rows.append(("R-uptr", -1, f"returns `{d['rtype']}` here, `{f['rtype']}` in the definition"))
        elif "f4" in (r, s) or "f8" in (r, s) or "rec" in (r, s):
            rows.append(("P-class", -1, f"return class `{r}` here, `{s}` in the definition"))
    elif s == "void" and r != "void":
        rows.append(("R-void", -1, f"returns `{d['rtype']}` here, the definition returns void"))
    elif r == s == "ptr" and d["rrec"] != f["rrec"] and (d["rrec"] or f["rrec"]):
        rows.append(("R-record", -1, f"returns `{d['rtype']}` here, `{f['rtype']}` in the definition"))
    if d["proto"] and f["proto"] and not d["variadic"] and not f["variadic"]:
        if len(d["pcls"]) != len(f["pcls"]):
            rows.append(("P-count", -1, f"{len(d['pcls'])} parameters here, {len(f['pcls'])} in the definition"))
        for i, (a, b) in enumerate(zip(d["pcls"], f["pcls"])):
            if a == b:
                continue
            why = f"parameter {i + 1} is `{d['ptype'][i]}` here, `{f['ptype'][i]}` in the definition"
            if {a, b} == {"ptr", "i4"}:
                rows.append(("P-int", i, why + ": an address crosses a 32-bit parameter"))
            elif {a, b} == {"ptr", "i8"}:
                rows.append(("P-uptr", i, why))
            elif a[0] in "fr" or b[0] in "fr":
                rows.append(("P-class", i, why))
    return rows


def main(argv):
    only = _only.value(argv)      # the report only: a declaration is compared with a definition that another file holds (r790)
    files = source_files(_only.read_all(argv), data=True)
    files = sorted(set(files) | {str(p.relative_to(ROOT)) for p in (ROOT / "src").rglob("*_regional.c")})
    decls, defs = [], {}
    for path, rows in zip(files, scan(files, per_file, label="files", cache=True)):
        for d in rows:
            (defs.setdefault(d["name"], []).append(d) if d["def"] else decls.append((path, d)))
    # a regional definition is the PAL/JP copy of a function a GFZE01 unit may define too: it only
    # answers for itself when no other definition exists
    seen, res, occ = set(), [], {}
    for path, d in decls:
        cands = defs.get(d["name"])
        if not cands or d["static"]:
            continue
        mod = module_of(path)
        same = [x for x in cands if module_of(x["file"]) == mod]
        pool = same or cands
        pool_main = [x for x in pool if not x["file"].endswith("_regional.c")] or pool
        if len({x["sig"] for x in pool_main}) != 1 and not same:
            continue
        f = pool_main[0]
        if d["file"] == f["file"] and d["sig"] == f["sig"]:
            continue
        for check, idx, why in judge(d, f):
            base = (d["file"], d["name"], check, idx, d["sig"])
            if base in seen and d["file"].startswith("include/"):
                continue   # a header declaration is seen from every includer
            seen.add(base)
            n = occ[base] = occ.get(base, -1) + 1
            res.append({"key": f"{d['file']}|{d['name']}|{check}|{idx}|{d['sig']}|{n}", "check": check,
                        "severity": SEVERITY[check], "file": d["file"], "function": d["name"], "why": why,
                        "declared": d["sig"], "definition": f["sig"], "defined_in": f["file"],
                        "generated": d["file"].startswith("include/") and generated_header(d["file"])})
    if only:
        res = [r for r in res if only in r["file"]]
    if "--defects-only" in argv:
        res = [r for r in res if r["severity"] == "defect"]
    res.sort(key=lambda r: (r["severity"], r["check"], r["file"], r["function"], r["key"]))
    if "--json" in argv:
        open(argv[argv.index("--json") + 1], "w").write(json.dumps(res, indent=1))
    for r in res:
        print(f"{r['severity']:6} {r['check']:8} {r['file']} {r['function']}: {r['why']}")
        print(f"         {r['declared']}  vs  {r['definition']} @ {r['defined_in']}")
    by = {}
    for r in res:
        by[r["check"]] = by.get(r["check"], 0) + 1
    print(f"{len(res)} finding(s)  " + " ".join(f"{k}={v}" for k, v in sorted(by.items())))


if __name__ == "__main__":
    main(sys.argv)
