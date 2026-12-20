#!/usr/bin/env python3
"""Codemod: integer casts of pointers -> uptr/sptr, and u32/s32 locals that hold pointers -> uptr/sptr.

Parses each C file the GFZE01 matching build compiles with libclang (AArch64, LP64), then:
  casts   `(u32|unsigned long)E` / `(s32|long|signed long)E` where E is a pointer, array or
          function -> `(uptr)E` / `(sptr)E`; also `(T *)(u32)E` where E is already uptr/sptr
          (a no-op under MWCC, a truncation on LP64) -> `(T *)(uptr)E`; and `(int)(void *)(E)` where
          E is already an integer (a lifter round trip through a pointer) -> `(int)(E)`
  locals  a function-scope variable declared `u32`/`s32` that is (a) cast to a pointer or
          (b) assigned/initialised from a pointer-to-integer cast -> `uptr`/`sptr`
Under MWCC uptr/sptr are the very types u32/s32 are (include/types.h), so retail codegen cannot
change. Edits only src/ and hand-written include/ headers, never a generated header, never inside a
macro expansion or definition. Run from the decomp root with the system python3:
  python3 tools/portable/ptrcast.py [--apply] [--phase casts|locals|both] [--only SUBSTRING]
Then verify with tools/portable/mwcc_objs.py (docs/PORTABLE_TYPES.md).
"""
import collections
import sys
if __name__ == "__main__":      # r10: an audit that ignored --help ran in full (a __main__ block: not in the cache digest)
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__ or "usage: see the header of %s" % sys.argv[0])
        sys.exit(0)
from pathlib import Path

import clang.cindex as ci

from _clang import K, PTRISH, declares_alone, generated_header, rel, scan, source_files, strip

UNSIGNED = {"u32": "uptr", "unsigned long": "uptr", "unsigned long int": "uptr"}
SIGNED = {"s32": "sptr", "long": "sptr", "signed long": "sptr", "long int": "sptr",
          "signed long int": "sptr"}
REPL = {**UNSIGNED, **SIGNED}
INTEGERS = {ci.TypeKind.UINT, ci.TypeKind.INT, ci.TypeKind.ULONG, ci.TypeKind.LONG, ci.TypeKind.USHORT,
            ci.TypeKind.SHORT, ci.TypeKind.UCHAR, ci.TypeKind.SCHAR, ci.TypeKind.CHAR_S, ci.TypeKind.CHAR_U}


def editable(path: str) -> bool:
    r = rel(path)
    if r is None:
        return False
    return r.startswith("src/") or (r.startswith("include/") and not r.startswith("include/rel/")
                                    and not generated_header(r))


def type_tokens(cast):
    """Tokens of the type name of a C-style cast: between its '(' and the matching ')'."""
    toks = list(cast.get_tokens())
    if not toks or toks[0].spelling != "(":
        return None
    depth, out = 0, []
    for t in toks:
        if t.spelling == "(":
            depth += 1
            if depth == 1:
                continue
        elif t.spelling == ")":
            depth -= 1
            if depth == 0:
                return out
        out.append(t)
    return None


def in_macro(cursor, toks) -> bool:
    # A token range from a macro expansion does not spell the cast at its own location.
    ext = cursor.extent
    return not toks or ext.start.file is None or ext.start.file.name != toks[0].location.file.name


class Edits:
    def __init__(self):
        self.by_file = collections.defaultdict(dict)   # file -> {(line, col): (old, new)}
        self.cache = {}

    def line(self, f, n):
        if f not in self.cache:
            self.cache[f] = Path(f).read_bytes().split(b"\n")
        return self.cache[f][n - 1]

    def add(self, toks, new, why):
        f = toks[0].location.file.name
        if not editable(f):
            return False
        key = (toks[0].location.line, toks[0].location.column)
        old = " ".join(t.spelling for t in toks)
        end = (toks[-1].extent.end.line, toks[-1].extent.end.column)
        if toks[0].location.line != end[0]:
            return False
        text = self.line(f, toks[0].location.line)
        if text.lstrip().startswith(b"#") or text.rstrip().endswith(b"\\"):
            return False          # a macro definition: its other expansions may not be pointers
        self.by_file[str(Path(f).resolve())][key] = (old, new, end[1], why)
        return True

    def apply(self, write):
        n = 0
        for f, edits in self.by_file.items():
            data = Path(f).read_bytes()
            lines = data.split(b"\n")
            for (line, col), (old, new, endcol, _) in sorted(edits.items(), reverse=True):
                raw = lines[line - 1]
                seg = raw[col - 1:endcol - 1].decode("utf-8", "surrogateescape")
                if "".join(seg.split()) != "".join(old.split()):
                    print(f"skip {f}:{line}:{col}: {seg!r} != {old!r}", file=sys.stderr)
                    continue
                lines[line - 1] = raw[:col - 1] + new.encode() + raw[endcol - 1:]
                n += 1
            if write:
                Path(f).write_bytes(b"\n".join(lines))
        return n


def walk(tu, edits, phases, stats):
    locals_ = {}            # decl hash -> (decl cursor, why)
    for c in tu.cursor.walk_preorder():
        loc = c.location
        if loc.file is None or not editable(loc.file.name):
            continue
        if c.kind == K.CSTYLE_CAST_EXPR:
            toks = type_tokens(c)
            kids = list(c.get_children())
            operand = strip(kids[-1]) if kids else None
            if toks is None or operand is None or in_macro(c, toks):
                continue
            spelled = " ".join(t.spelling for t in toks)
            optype = operand.type.get_canonical().kind
            if spelled in REPL and optype in PTRISH and "casts" in phases:
                if edits.add(toks, REPL[spelled], "cast"):
                    stats["cast"] += 1
            # (T *)(u32)x  where x is already uptr/sptr: the inner cast truncates on LP64 only
            if c.type.get_canonical().kind == ci.TypeKind.POINTER and operand.kind == K.CSTYLE_CAST_EXPR \
                    and "casts" in phases:
                itoks = type_tokens(operand)
                ikids = list(operand.get_children())
                inner = strip(ikids[-1]) if ikids else None
                if itoks is not None and inner is not None and not in_macro(operand, itoks):
                    ispelled = " ".join(t.spelling for t in itoks)
                    if ispelled in REPL and inner.type.get_canonical().kind in (ci.TypeKind.ULONG, ci.TypeKind.LONG):
                        if edits.add(itoks, REPL[ispelled], "narrowed-address"):
                            stats["narrowed-address"] += 1
            # (int)(void *)(E) with E an integer: drop the round trip through a pointer
            if c.type.get_canonical().kind in INTEGERS and operand.kind == K.CSTYLE_CAST_EXPR \
                    and operand.type.get_canonical().kind == ci.TypeKind.POINTER and "casts" in phases:
                ikids = list(operand.get_children())
                inner = strip(ikids[-1]) if ikids else None
                otoks = list(operand.get_tokens())
                itoks = type_tokens(operand)
                if inner is not None and inner.type.get_canonical().kind in INTEGERS and itoks \
                        and otoks and otoks[0].spelling == "(" and not in_macro(operand, otoks):
                    span = otoks[:len(itoks) + 2]          # `(` type `)`
                    if span[-1].spelling == ")" and edits.add(span, "", "round-trip"):
                        stats["round-trip"] += 1
            # (T *)local  where local is a u32/s32 function-scope variable
            if c.type.get_canonical().kind == ci.TypeKind.POINTER and operand.kind == K.DECL_REF_EXPR:
                d = operand.referenced
                if d is not None and d.kind == K.VAR_DECL:
                    locals_.setdefault(d.hash, (d, "cast-to-pointer"))
        elif c.kind in (K.BINARY_OPERATOR, K.VAR_DECL) and "locals" in phases:
            kids = list(c.get_children())
            if c.kind == K.VAR_DECL:
                if not kids:
                    continue
                target, value = c, strip(kids[-1])
            else:
                toks = [t.spelling for t in c.get_tokens()]
                if len(kids) != 2 or "=" not in toks:
                    continue
                lhs = strip(kids[0])
                if lhs is None or lhs.kind != K.DECL_REF_EXPR or lhs.referenced is None:
                    continue
                # the operator itself must be a plain '=' at top level: compare to lhs extent
                after = [t for t in c.get_tokens() if t.location.offset >= lhs.extent.end.offset]
                if not after or after[0].spelling != "=":
                    continue
                target, value = lhs.referenced, strip(kids[1])
            if value is not None and value.kind == K.CSTYLE_CAST_EXPR:
                inner = list(value.get_children())
                op = strip(inner[-1]) if inner else None
                if op is not None and op.type.get_canonical().kind in PTRISH and target.kind == K.VAR_DECL:
                    locals_.setdefault(target.hash, (target, "holds-pointer"))
    if "locals" not in phases:
        return
    for d, why in locals_.values():
        if d.semantic_parent is None or d.semantic_parent.kind != K.FUNCTION_DECL:
            continue          # globals have declarations in generated headers: not here
        toks = [t for t in d.get_tokens()]
        # the declared type is the token(s) before the variable name
        names = [i for i, t in enumerate(toks) if t.spelling == d.spelling]
        if not names:
            continue
        head = toks[:names[0]]
        if len(head) == 1 and head[0].spelling in ("u32", "s32"):
            # `u32 a, b;` shares the type token: only rewrite when this is its only declarator
            if not declares_alone(d):
                stats["local-multi-skipped"] += 1
                continue
            if edits.add(head, REPL[head[0].spelling], why):
                stats["local"] += 1


PHASES = {"casts", "locals"}


def walk_file(tu, path):
    edits, stats = Edits(), collections.Counter()
    walk(tu, edits, PHASES, stats)
    return dict(edits.by_file), stats


def main():
    global PHASES
    apply_ = "--apply" in sys.argv
    phase = sys.argv[sys.argv.index("--phase") + 1] if "--phase" in sys.argv else "both"
    PHASES = {"casts", "locals"} if phase == "both" else {phase}
    files = source_files(sys.argv)
    edits, stats = Edits(), collections.Counter()
    for by_file, st in scan(files, walk_file, ci.TranslationUnit.PARSE_DETAILED_PROCESSING_RECORD):
        for f, items in by_file.items():
            edits.by_file[f].update(items)
        stats.update(st)
    done = edits.apply(apply_)
    print(f"{len(files)} files parsed; candidates {dict(stats)}; "
          f"{'applied' if apply_ else 'would apply'} {done} edits in {len(edits.by_file)} files")

if __name__ == "__main__":
    main()
