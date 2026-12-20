#!/usr/bin/env python3
"""Codemod: memory views that load an address as a 32-bit integer -> uptr/sptr views.

Evidence: an integer cast to a pointer type whose value is built (through + - | & and casts)
from a load through a u32/s32 view: `(T *)*(u32 *)(p + 0x10)`, `(T *)(*(u32 *)p + 8)`. The
word that view reads holds an address, so the view is retyped `*(uptr *)(p + 0x10)`. Only the
view's type token changes; the load stays where it is. An indexed view, `((u32 *)p)[i]`, is
retyped the same way, and so is a local `u32 *p` (declared alone, `u32 *name`) whose elements
`p[i]` are cast to pointers: it becomes `uptr *p`.
Under MWCC uptr/sptr are the very types u32/s32 are (include/types.h), so retail codegen cannot
change. The offsets of such views still describe the retail layout: typing the data they read
is R2 work. Edits only src/ and hand-written include/ headers, never a generated header, never
inside a macro expansion or definition. Run from the decomp root with the system python3:
  python3 tools/portable/ptrviews.py [--apply] [--only SUBSTRING]
Then verify with tools/portable/mwcc_objs.py (docs/PORTABLE_TYPES.md).
"""
import collections
import sys
if __name__ == "__main__":      # r10: an audit that ignored --help ran in full (a __main__ block: not in the cache digest)
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__ or "usage: see the header of %s" % sys.argv[0])
        sys.exit(0)

import clang.cindex as ci

from _clang import K, declares_alone, scan, source_files, strip
from i2p_census import NARROW, leaf
from ptrcast import REPL, Edits, in_macro, type_tokens


def narrow_pointer(t):
    t = t.get_canonical()
    return t.kind == ci.TypeKind.POINTER and t.get_pointee().get_canonical().kind in NARROW


def subscript_base(e):
    if e is None or e.kind != K.ARRAY_SUBSCRIPT_EXPR:
        return None
    kids = list(e.get_children())
    return strip(kids[0]) if kids else None


def local_pointer(e):
    """The local `u32 *p` of a `p[i]` load, or None."""
    b = subscript_base(e)
    if b is None or b.kind != K.DECL_REF_EXPR or b.referenced is None:
        return None
    d = b.referenced
    if d.kind != K.VAR_DECL or d.semantic_parent is None or d.semantic_parent.kind == K.TRANSLATION_UNIT:
        return None
    return d if narrow_pointer(d.type) else None


def view_cast(e):
    """The `(u32 *)` cast of a `*(u32 *)X` or `((u32 *)X)[i]` load, or None."""
    if e is None:
        return None
    if e.kind == K.ARRAY_SUBSCRIPT_EXPR:
        inner = subscript_base(e)
        if inner is not None and inner.kind == K.CSTYLE_CAST_EXPR and narrow_pointer(inner.type):
            return inner
        return None
    if e.kind != K.UNARY_OPERATOR:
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
        lf = leaf(op)
        local = local_pointer(lf)
        if local is not None:
            head = [t for t in local.get_tokens()]
            names = [i for i, t in enumerate(head) if t.spelling == local.spelling]
            base = head[:names[0]] if names else []
            words = [t for t in base if t.spelling not in ("const", "volatile", "register")]
            if not declares_alone(local) or len(words) != 2 or words[1].spelling != "*" \
                    or words[0].spelling not in REPL or in_macro(local, base):
                stats["skipped:local"] += 1
            elif edits.add([words[0]], REPL[words[0].spelling], "local"):
                stats["local"] += 1
            continue
        view = view_cast(lf)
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
