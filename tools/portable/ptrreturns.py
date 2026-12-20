#!/usr/bin/env python3
"""Codemod: functions declared to return u32/s32 that return an address -> uptr/sptr.

Evidence, in any file: a caller casts the result to a pointer type, directly or through
arithmetic (`(T *)f()`, `(T *)(f() + 8)`), or the function itself returns a pointer cast to an
integer (`return (uptr)p;`). The return type is rewritten in the definition and every prototype.
A function is left whole when one of its integer-returning declarations is in a generated header,
inside a macro, does not spell the return type as a single `u32`/`s32`, or is an `asm` function
(lint A3 hashes its reviewed signature; a port replaces it anyway). Prototypes that already
return a pointer are left as they are: they are correct for a port, and reconciling them with
the others is the TU pass's job.
Under MWCC uptr/sptr are the very types u32/s32 are (include/types.h), so retail codegen cannot
change. Run from the decomp root with the system python3:
  python3 tools/portable/ptrreturns.py [--apply] [--only SUBSTRING]
Then verify with tools/portable/mwcc_objs.py (docs/PORTABLE_TYPES.md).
"""
import collections
import re
import sys
if __name__ == "__main__":      # r10: an audit that ignored --help ran in full (a __main__ block: not in the cache digest)
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__ or "usage: see the header of %s" % sys.argv[0])
        sys.exit(0)

import clang.cindex as ci

from _clang import K, PTRISH, ROOT, generated_header, rel, scan, source_files, strip

REPL = {"u32": "uptr", "s32": "sptr"}
SKIP = {"extern", "static", "inline", "__inline", "__inline__", "const", "volatile"}
NARROW = {ci.TypeKind.UINT, ci.TypeKind.INT}


def leaf(e):
    e = strip(e)
    while e is not None and e.kind in (K.BINARY_OPERATOR, K.CSTYLE_CAST_EXPR):
        kids = list(e.get_children())
        if not kids:
            break
        e = strip(kids[0] if e.kind == K.BINARY_OPERATOR else kids[-1])
    return e


def editable(r):
    return r is not None and (r.startswith("src/") or (r.startswith("include/") and not generated_header(r)))


def line_text(r, line, cache={}):
    if r not in cache:
        cache[r] = (ROOT / r).read_bytes().split(b"\n")
    return cache[r][line - 1]


def macro_line(r, line):
    text = line_text(r, line)
    return text.lstrip().startswith(b"#") or text.rstrip().endswith(b"\\")


def return_token(tu, fn):
    """The single u32/s32 token spelling a function declaration's return type, or a reason."""
    if fn.location.file is None or fn.extent.start.file is None:
        return None, "no-location"
    if fn.extent.start.file.name != fn.location.file.name:
        return None, "macro"
    rng = ci.SourceRange.from_locations(fn.extent.start, fn.location)
    head = [t for t in tu.get_tokens(extent=rng)]
    if head and head[-1].spelling == fn.spelling:
        head = head[:-1]
    if any(t.spelling == "asm" for t in head):
        return None, "asm"                          # a reviewed asm body (docs/ASM_POLICY.md)
    words = [t for t in head if t.spelling not in SKIP and not t.spelling.startswith("__declspec")]
    if len(words) != 1:
        return None, "spelled:" + " ".join(t.spelling for t in head)
    if words[0].spelling not in REPL:
        return None, "spelled:" + words[0].spelling
    # clang does not count a leading CodeWarrior `asm` in the declaration's extent: read the line
    tok = words[0].location
    r = rel(tok.file.name) if tok.file else None
    if r is not None and re.search(rb"\basm\b", line_text(r, tok.line)[:tok.column - 1]):
        return None, "asm"
    return words[0], None


EVIDENCE_FILES = set()


def walk_file(tu, f):
    """One file's integer-returning declarations and evidence, as plain data."""
    evidence = collections.Counter()
    decls = collections.defaultdict(dict)    # usr -> {(file, line, col): ((spelling, line, col) | None, reason)}
    for c in tu.cursor.walk_preorder():
        if c.location.file is None:
            continue
        if c.kind == K.FUNCTION_DECL:
            if c.result_type.get_canonical().kind not in NARROW:
                continue
            r = rel(c.location.file.name)
            key = (r, c.location.line, c.location.column)
            if key in decls[c.get_usr()]:
                continue
            tok, why = return_token(tu, c)
            if tok is not None and (not editable(r) or macro_line(r, tok.location.line)):
                tok, why = None, "not-editable"
            decls[c.get_usr()][key] = (
                None if tok is None else (tok.spelling, tok.location.line, tok.location.column), why)
            continue
        if f not in EVIDENCE_FILES:
            continue
        if c.kind == K.CSTYLE_CAST_EXPR and c.type.get_canonical().kind == ci.TypeKind.POINTER:
            kids = list(c.get_children())
            op = strip(kids[-1]) if kids else None
            if op is None or op.type.get_canonical().kind not in NARROW:
                continue
            lf = leaf(op)
            if lf is not None and lf.kind == K.CALL_EXPR and lf.referenced is not None \
                    and lf.referenced.kind == K.FUNCTION_DECL \
                    and lf.type.get_canonical().kind in NARROW:
                evidence[lf.referenced.get_usr()] += 1
        elif c.kind == K.RETURN_STMT:
            kids = list(c.get_children())
            e = strip(kids[0]) if kids else None
            if e is None or e.kind != K.CSTYLE_CAST_EXPR:
                continue
            inner = list(e.get_children())
            op = strip(inner[-1]) if inner else None
            if op is None or op.type.get_canonical().kind not in PTRISH:
                continue
            fn = c.semantic_parent
            while fn is not None and fn.kind != K.FUNCTION_DECL:
                fn = fn.semantic_parent
            if fn is not None:
                evidence[fn.get_usr()] += 1
    return evidence, dict(decls)


def main():
    global EVIDENCE_FILES
    apply_ = "--apply" in sys.argv
    EVIDENCE_FILES = set(source_files(sys.argv))
    files = source_files([])
    evidence = collections.Counter()
    decls = collections.defaultdict(dict)
    for ev, dc in scan(files, walk_file, label="files (returns)"):
        evidence.update(ev)
        for usr, places in dc.items():
            for key, v in places.items():
                decls[usr].setdefault(key, v)      # the first file to see a declaration decides

    stats = collections.Counter()
    edits = {}
    for usr, sites in evidence.items():
        places = decls.get(usr, {})
        bad = [why for tok, why in places.values() if tok is None]
        if not places or bad:
            stats["skipped:" + (bad[0].split(":")[0] if bad else "no-declaration")] += 1
            stats["skipped-sites"] += sites
            continue
        stats["functions"] += 1
        stats["sites"] += sites
        for (r, _line, _col), (tok, _) in places.items():
            edits[(r, tok[1], tok[2])] = tok[0]

    by_file = collections.defaultdict(list)
    for (r, line, col), old in edits.items():
        by_file[r].append((line, col, old))
    done = 0
    for r, items in by_file.items():
        lines = (ROOT / r).read_bytes().split(b"\n")
        for line, col, old in sorted(items, reverse=True):
            raw = lines[line - 1]
            if raw[col - 1:col - 1 + len(old)] != old.encode():
                print(f"skip {r}:{line}:{col}", file=sys.stderr)
                continue
            lines[line - 1] = raw[:col - 1] + REPL[old].encode() + raw[col - 1 + len(old):]
            done += 1
        if apply_:
            (ROOT / r).write_bytes(b"\n".join(lines))
    print(f"{len(files)} files parsed; {dict(stats)}; {'applied' if apply_ else 'would apply'} "
          f"{done} declaration edits in {len(by_file)} files")


if __name__ == "__main__":
    main()
