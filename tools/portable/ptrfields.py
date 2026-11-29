#!/usr/bin/env python3
"""Codemod: u32/s32 struct and union fields that hold an address -> uptr/sptr.

Evidence, in any parsed file:
  cast     the field is the leftmost operand of an integer expression cast to a pointer type,
           directly or through + - | & and casts: `(T *)p->unk_8`, `(T *)(s.unk_0 + 0x10)`.
           Not when another term is a pointer cast to an integer: in
           `(T *)(bank->levelOffset + (uptr)bank)` the field is an offset and `bank` the base.
  store    a pointer is assigned to the field, cast or not: `p->unk_8 = (uptr)q;`, `p->unk_8 = q;`
The field is retyped where it is declared, in `src/` or a hand-written header, only when it is
declared alone (`u32 a, b;` is left whole), is neither an array nor a bit-field, and is not spelled
by a macro. Fields declared in generated headers (`include/`) are reported, not edited: their types come from
typedefs.json. `include/dolphin/os/OSModule.h` is left alone: its offsets describe the REL file
format, which OSLink rewrites in place into addresses, and a port links statically instead.
Under MWCC uptr/sptr are the very types u32/s32 are (include/types.h), so retail codegen cannot
change. Run from the decomp root with the system python3:
  python3 tools/portable/ptrfields.py [--apply] [--only SUBSTRING]
`--only` narrows the files searched for evidence. Then verify with tools/portable/mwcc_objs.py
(docs/PORTABLE_TYPES.md).
"""
import collections
import re
import sys
from types import SimpleNamespace

import clang.cindex as ci

from _clang import K, PTRISH, ROOT, declares_alone, generated_header, rel, scan, source_files, strip

REPL = {"u32": "uptr", "s32": "sptr"}
QUALS = {"const", "volatile"}
NARROW = {ci.TypeKind.UINT, ci.TypeKind.INT}       # 32-bit on LP64; long is already uptr/sptr
WIDE = {ci.TypeKind.ULONG, ci.TypeKind.LONG}           # uptr/sptr: a field an earlier run retyped
FILE_FORMATS = {"include/dolphin/os/OSModule.h"}


def leaf(e):
    """Leftmost operand through binary operators and casts."""
    e = strip(e)
    while e is not None and e.kind in (K.BINARY_OPERATOR, K.CSTYLE_CAST_EXPR):
        kids = list(e.get_children())
        if not kids:
            break
        e = strip(kids[0] if e.kind == K.BINARY_OPERATOR else kids[-1])
    return e


def terms(e, out=None):
    """The operands of a chain of + and -: `a + b - c` gives [a, b, c]."""
    out = [] if out is None else out
    e = strip(e)
    if e is not None and e.kind == K.BINARY_OPERATOR and \
            e.binary_operator in (ci.BinaryOperator.Add, ci.BinaryOperator.Sub):
        left, right = list(e.get_children())
        terms(left, out)
        terms(right, out)
    else:
        out.append(e)
    return out


def pointer_cast(e):
    """A pointer cast to an integer, `(uptr)p`: in `(T *)(off + (uptr)p)` that, not off, is the base."""
    e = strip(e)
    if e is None or e.kind != K.CSTYLE_CAST_EXPR:
        return False
    kids = list(e.get_children())
    op = strip(kids[-1]) if kids else None
    return op is not None and op.type.get_canonical().kind in PTRISH


def narrow_field(e):
    """The FIELD_DECL a member expression names, when its type is a 32-bit integer."""
    if e is None or e.kind != K.MEMBER_REF_EXPR or e.referenced is None:
        return None
    d = e.referenced
    if d.kind != K.FIELD_DECL:
        return None
    if d.type.get_canonical().kind not in NARROW and d.type.spelling not in ("uptr", "sptr"):
        return None
    return d


def holds_pointer(e):
    """A pointer value, or a pointer cast to an integer (`(uptr)q`)."""
    e = strip(e)
    if e is None:
        return False
    if e.type.get_canonical().kind in PTRISH:
        return True
    if e.kind == K.CSTYLE_CAST_EXPR:
        kids = list(e.get_children())
        op = strip(kids[-1]) if kids else None
        return op is not None and op.type.get_canonical().kind in PTRISH
    return False


def type_token(decl):
    """The single u32/s32 token that spells a field's type, or a reason it cannot be edited."""
    toks = list(decl.get_tokens())
    if not toks or decl.location.file is None or toks[0].location.file is None:
        return None, "unspelled"
    if toks[0].location.file.name != decl.location.file.name:
        return None, "macro"
    idx = [i for i, t in enumerate(toks) if t.spelling == decl.spelling]
    if not idx:
        return None, "unspelled"
    head, rest = toks[:idx[0]], [t.spelling for t in toks[idx[0] + 1:]]
    if rest and rest[0] in ("[", "(", ":"):
        return None, "array-or-bitfield"
    words = [t for t in head if t.spelling not in QUALS]
    if len(words) != 1 or words[0].spelling not in REPL:
        return None, "spelled:" + " ".join(t.spelling for t in head)
    return words[0], None


class _Tok:
    def __init__(self, spelling, line, column):
        self.spelling = spelling
        self.location = SimpleNamespace(line=line, column=column)


def _bodies(text, parent):
    """(start, end) offsets of every `{...}` body defining struct/union `parent` in `text`:
    `struct parent {...}` or `typedef struct [tag] {...} parent;`."""
    out = []
    for m in re.finditer(r"\b(?:struct|union)\s+(\w+\s*)?\{", text):
        depth, i = 0, m.end() - 1
        while i < len(text):
            depth += {"{": 1, "}": -1}.get(text[i], 0)
            if depth == 0:
                break
            i += 1
        tag = (m[1] or "").strip()
        after = re.match(r"\s*(\w+)\s*;", text[i + 1:])
        if tag == parent or (after and after[1] == parent and "typedef" in text[max(0, m.start() - 40):m.start()]):
            out.append((m.end(), i))
    return out


def repeated_fields(key, parent, field, _cache={}):
    """Every other `u32 field;` / `s32 field;` (or one an earlier run retyped) in a repeated
    definition of `parent` in the same file, as (file, line, column) of the field name."""
    r = key[0]
    if not parent or parent.startswith(("struct (", "union (")) or not r.startswith("src/"):
        return []
    if r not in _cache:
        _cache[r] = (ROOT / r).read_bytes().decode("latin-1")
    text = _cache[r]
    found = []
    for a, b in _bodies(text, parent):
        for m in re.finditer(r"\b(?:u32|s32|uptr|sptr)\s+(" + re.escape(field) + r")\s*;", text[a:b]):
            at = a + m.start(1)
            line = text.count("\n", 0, at) + 1
            col = at - (text.rfind("\n", 0, at) + 1) + 1
            if line != key[1]:
                found.append((r, line, col))
    return found


def copy_token(loc):
    """The type token before a repeated field name: `u32 name;` alone, not in a macro."""
    r, line, col = loc
    text = (ROOT / r).read_bytes().split(b"\n")[line - 1].decode("latin-1")
    head = text[:col - 1].rstrip()
    if re.search(r"(?:^|[{;\s])(uptr|sptr)$", head):
        return None, "already"
    m = re.search(r"(?:^|[{;\s])(u32|s32)$", head)
    if not m:
        return None, "repeat-spelled"
    if macro_line(r, line):
        return None, "macro"
    return _Tok(m[1], line, m.start(1) + 1), None


def macro_line(r, line, cache={}):
    if r not in cache:
        cache[r] = (ROOT / r).read_bytes().split(b"\n")
    text = cache[r][line - 1]
    return text.lstrip().startswith(b"#") or text.rstrip().endswith(b"\\")


def walk_file(tu, path):
    """One file's field evidence and plan, as plain data."""
    evidence = collections.Counter()           # field location -> sites
    plan = {}                                  # field location -> (token, reason, name)
    for c in tu.cursor.walk_preorder():
        if c.location.file is None:
            continue
        d = None
        if c.kind == K.CSTYLE_CAST_EXPR and c.type.get_canonical().kind == ci.TypeKind.POINTER:
            kids = list(c.get_children())
            op = strip(kids[-1]) if kids else None
            if op is not None and op.type.get_canonical().kind in NARROW | WIDE \
                    and not any(pointer_cast(t) for t in terms(op)[1:]):
                d = narrow_field(leaf(op))
        elif c.kind == K.BINARY_OPERATOR and c.binary_operator == ci.BinaryOperator.Assign:
            kids = list(c.get_children())
            if len(kids) == 2 and holds_pointer(kids[1]):
                d = narrow_field(strip(kids[0]))
        if d is None or d.location.file is None:
            continue
        r = rel(d.location.file.name)
        key = (r, d.location.line, d.location.column)
        evidence[key] += 1
        if key in plan:
            continue
        name = f"{d.semantic_parent.spelling if d.semantic_parent else '?'}.{d.spelling}"
        if d.type.spelling in ("uptr", "sptr"):
            plan[key] = (None, "already", name)    # an earlier run; its copies still count
        elif r is None or not (r.startswith("src/") or r.startswith("include/")):
            plan[key] = (None, "outside-tree", name)
        elif r.startswith("include/") and generated_header(r):
            plan[key] = (None, "generated-header", name)
        elif r in FILE_FORMATS:
            plan[key] = (None, "file-format", name)
        elif not declares_alone(d):
            plan[key] = (None, "declarator-list", name)
        else:
            tok, why = type_token(d)
            if tok is not None and macro_line(r, tok.location.line):
                tok, why = None, "macro"
            if tok is not None:
                tok = _Tok(tok.spelling, tok.location.line, tok.location.column)
            plan[key] = (tok, why, name)
    return evidence, plan


def main():
    apply_ = "--apply" in sys.argv
    files = source_files(sys.argv)
    evidence = collections.Counter()
    plan = {}
    for ev, pl in scan(files, walk_file, label="files (fields)"):
        evidence.update(ev)
        for key, v in pl.items():
            plan.setdefault(key, v)

    # A block may repeat a struct definition another block of the same file has (each block also
    # compiles alone). clang drops the redefinition and binds every reference to the first one, so
    # find the repeats in the file text and give each the same edit.
    for key, (tok, why, name) in list(plan.items()):
        if tok is None and why != "already":
            continue
        parent, _, field = name.rpartition(".")
        for other in repeated_fields(key, parent, field):
            if other not in plan:
                tok2, why2 = copy_token(other)
                plan[other] = (tok2, why2, name + " (repeat)")
    stats = collections.Counter()
    by_file = collections.defaultdict(list)
    for key, (tok, why, name) in plan.items():
        if tok is None and why == "already":
            stats["already"] += 1
            continue
        if tok is None:
            stats["skipped:" + why.split(":")[0]] += 1
            stats["skipped-sites:" + why.split(":")[0]] += evidence[key]
            if "--verbose" in sys.argv:
                print(f"skip {why}: {key[0]}:{key[1]} {name} ({evidence[key]} sites)")
            continue
        stats["fields"] += 1
        stats["sites"] += evidence[key]
        by_file[key[0]].append((tok.location.line, tok.location.column, tok.spelling))
    done = 0
    for r, items in by_file.items():
        lines = (ROOT / r).read_bytes().split(b"\n")
        for line, col, old in sorted(set(items), reverse=True):
            raw = lines[line - 1]
            if raw[col - 1:col - 1 + len(old)] != old.encode():
                print(f"skip {r}:{line}:{col}", file=sys.stderr)
                continue
            lines[line - 1] = raw[:col - 1] + REPL[old].encode() + raw[col - 1 + len(old):]
            done += 1
        if apply_:
            (ROOT / r).write_bytes(b"\n".join(lines))
    print(f"{len(files)} files parsed; {dict(sorted(stats.items()))}; "
          f"{'applied' if apply_ else 'would apply'} {done} field edits in {len(by_file)} files")


if __name__ == "__main__":
    main()
