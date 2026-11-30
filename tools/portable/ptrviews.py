#!/usr/bin/env python3
"""Codemod: memory views that load an address as a 32-bit integer -> uptr/sptr views.

Evidence: an integer cast to a pointer type whose value is built (through + - | & and casts)
from a load through a u32/s32 view: `(T *)*(u32 *)(p + 0x10)`, `(T *)(*(u32 *)p + 8)`. The
word that view reads holds an address, so the view is retyped `*(uptr *)(p + 0x10)`. Only the
view's type token changes; the load stays where it is.
Under MWCC uptr/sptr are the very types u32/s32 are (include/types.h), so retail codegen cannot
change. The offsets of such views still describe the retail layout: typing the data they read
is R2 work. Edits only src/ and hand-written include/ headers, never a generated header, never
inside a macro expansion or definition. Run from the decomp root with the system python3:
  python3 tools/portable/ptrviews.py [--apply] [--only SUBSTRING]
Then verify with tools/portable/mwcc_objs.py (docs/PORTABLE_TYPES.md).
"""
import collections
import sys

import clang.cindex as ci

from _clang import K, scan, source_files, strip
from i2p_census import NARROW, leaf
from ptrcast import REPL, Edits, in_macro, type_tokens


def view_cast(e):
    """The `(u32 *)` cast of a `*(u32 *)X` load, or None."""
    if e is None or e.kind != K.UNARY_OPERATOR:
        return None
    toks = list(e.get_tokens())
    if not toks or toks[0].spelling != "*":
        return None
    kids = list(e.get_children())
    inner = strip(kids[0]) if kids else None
    if inner is None or inner.kind != K.CSTYLE_CAST_EXPR:
        return None
    t = inner.type.get_canonical()
    if t.kind != ci.TypeKind.POINTER or t.get_pointee().kind not in NARROW:
        return None
    return inner


def walk_file(tu, path):
    edits, stats = Edits(), collections.Counter()
    for c in tu.cursor.walk_preorder():
        if c.kind != K.CSTYLE_CAST_EXPR or c.location.file is None:
            continue
        if c.type.get_canonical().kind != ci.TypeKind.POINTER:
            continue
        kids = list(c.get_children())
        op = strip(kids[-1]) if kids else None
        if op is None or op.type.get_canonical().kind not in NARROW:
            continue
        view = view_cast(leaf(op))
        if view is None:
            continue
        toks = type_tokens(view)
        if toks is None or in_macro(view, toks):
            stats["skipped:macro"] += 1
            continue
        base = [t for t in toks if t.spelling not in ("const", "volatile", "*")]
        if len(base) != 1 or base[0].spelling not in REPL:
            stats["skipped:spelled"] += 1
            continue
        if edits.add(base, REPL[base[0].spelling], "view"):
            stats["view"] += 1
    return dict(edits.by_file), stats


def main():
    apply_ = "--apply" in sys.argv
    files = source_files(sys.argv)
    edits, stats = Edits(), collections.Counter()
    for by_file, st in scan(files, walk_file, label="files (views)"):
        for f, items in by_file.items():
            edits.by_file[f].update(items)
        stats.update(st)
    done = edits.apply(apply_)
    print(f"{len(files)} files parsed; candidates {dict(stats)}; "
          f"{'applied' if apply_ else 'would apply'} {done} edits in {len(edits.by_file)} files")


if __name__ == "__main__":
    main()
