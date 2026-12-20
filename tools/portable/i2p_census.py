#!/usr/bin/env python3
"""Census: where do the 32-bit integers that C code casts to pointers come from?

For every `(T *)E` in the GFZE01 C sources where E is an integer narrower than a pointer on LP64
AArch64, classify E by the leftmost leaf of its address arithmetic:
  field     a struct/union member (`p->unk_8`), with the struct's declaring header
  param     a function parameter          local   a function-scope variable
  global    a file-scope variable          call    a function's return value
  subscript an array element               literal an integer constant (hardware/absolute address)
  null      a literal 0, which is portable as it is
  layout-check  `&((T *)0)->field` in an offset-check macro, portable as it is
  other     anything else
`top` says whether E itself is that leaf or arithmetic on it (`(T *)(base + off)`).
Prints a table, and with --json PATH writes every site, for choosing the next codemod.
Run from the decomp root with the system python3:  python3 tools/portable/i2p_census.py [--only S]
"""
import collections
import json
import re
import sys
if __name__ == "__main__":      # r10: an audit that ignored --help ran in full (a __main__ block: not in the cache digest)
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__ or "usage: see the header of %s" % sys.argv[0])
        sys.exit(0)

import clang.cindex as ci

from _clang import K, generated_header, rel, scan, source_files, strip

NARROW = {ci.TypeKind.UINT, ci.TypeKind.INT, ci.TypeKind.USHORT, ci.TypeKind.SHORT,
          ci.TypeKind.UCHAR, ci.TypeKind.CHAR_S, ci.TypeKind.CHAR_U, ci.TypeKind.SCHAR,
          ci.TypeKind.ENUM, ci.TypeKind.BOOL}


def leaf(e):
    """Leftmost operand through +, -, |, & and casts: the value the address is built from."""
    e = strip(e)
    while e is not None:
        if e.kind == K.BINARY_OPERATOR or e.kind == K.CSTYLE_CAST_EXPR:
            kids = list(e.get_children())
            if not kids:
                return e
            e = strip(kids[0] if e.kind == K.BINARY_OPERATOR else kids[-1])
        else:
            return e
    return e


def origin(e):
    if e.kind == K.MEMBER_REF_EXPR:
        d = e.referenced
        parent = d.semantic_parent if d is not None else None
        where = rel(parent.location.file.name) if parent is not None and parent.location.file else None
        kind = "field-generated" if where and where.startswith("include/") and generated_header(where) else "field"
        return kind, f"{parent.spelling if parent else '?'}.{e.spelling}", where
    if e.kind == K.DECL_REF_EXPR and e.referenced is not None:
        d = e.referenced
        if d.kind == K.PARM_DECL:
            return "param", d.spelling, None
        if d.kind == K.VAR_DECL:
            scope = d.semantic_parent.kind if d.semantic_parent is not None else None
            return ("global" if scope == K.TRANSLATION_UNIT else "local"), d.spelling, None
        if d.kind == K.ENUM_CONSTANT_DECL:
            return "literal", d.spelling, None
    if e.kind == K.CALL_EXPR:
        return "call", e.spelling, None
    if e.kind == K.ARRAY_SUBSCRIPT_EXPR:
        return "subscript", "", None
    if e.kind == K.INTEGER_LITERAL:
        toks = [t.spelling for t in e.get_tokens()]
        if toks and (toks[0] == "NULL" or toks[0].rstrip("uUlL") in ("0", "0x0")):
            return "null", "", None            # NULL: portable as it is
        return "literal", toks[0] if toks else "", None
    return "other", e.kind.name, None


def spelled(c, _cache={}):
    """The source text of a one-line cursor extent (a macro use such as `NULL`)."""
    s, e = c.extent.start, c.extent.end
    if s.file is None or s.line != e.line:
        return None
    if s.file.name not in _cache:
        _cache[s.file.name] = open(s.file.name, "rb").read().split(b"\n")
    return _cache[s.file.name][s.line - 1][s.column - 1:e.column - 1].decode("latin-1")


def walk_file(tu, path):
    """Every int-to-pointer cast of one file (header sites included), as plain records."""
    sites = []
    for c in tu.cursor.walk_preorder():
        if c.kind != K.CSTYLE_CAST_EXPR or c.location.file is None:
            continue
        if c.type.get_canonical().kind != ci.TypeKind.POINTER:
            continue
        kids = list(c.get_children())
        op = strip(kids[-1]) if kids else None
        if op is None or op.type.get_canonical().kind not in NARROW:
            continue
        loc = (rel(c.location.file.name), c.location.line, c.location.column)
        if loc[0] is None:
            continue
        lf = leaf(op)
        if not list(c.get_tokens()) and spelled(c) == "NULL":
            kind, name, where = "null", "", None   # a macro expansion has no tokens of its own
        else:
            kind, name, where = origin(lf) if lf is not None else ("other", "", None)
            if kind == "literal" and not name:     # spelled by a macro: name the macro
                m = re.match(r"[A-Za-z_]\w*", spelled(c) or "")
                name = m[0] if m else "?"
                if "offset" in name.lower():
                    kind = "layout-check"          # `&((T *)0)->field`: portable as it is
        sites.append((loc, {"file": loc[0], "line": loc[1], "kind": kind, "name": name, "decl": where,
                            "top": lf is op}))
    return sites


def main():
    files = source_files(sys.argv)
    sites, seen = [], set()
    for found in scan(files, walk_file, label="files (census)"):
        for loc, site in found:
            if loc not in seen:                    # a header site is counted once
                seen.add(loc)
                sites.append(site)
    by = collections.Counter(s["kind"] for s in sites)
    top = collections.Counter(s["kind"] for s in sites if s["top"])
    print(f"{len(sites)} int->pointer casts in {len(files)} files")
    print(f"{'origin':16} {'sites':>6} {'direct':>6}  most frequent")
    for k, v in by.most_common():
        names = collections.Counter(s["name"] for s in sites if s["kind"] == k).most_common(4)
        print(f"{k:16} {v:6} {top[k]:6}  " + ", ".join(f"{a} {b}" for a, b in names))
    decls = collections.Counter(s["decl"] for s in sites if s["kind"].startswith("field"))
    print("struct declared in:", ", ".join(f"{a} {b}" for a, b in decls.most_common(8)))
    if "--json" in sys.argv:
        with open(sys.argv[sys.argv.index("--json") + 1], "w") as fh:
            json.dump(sites, fh, indent=0)


if __name__ == "__main__":
    main()
