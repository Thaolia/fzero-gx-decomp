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
by a macro. Fields declared in generated headers (`include/`) are not edited: their types come from
typedefs.json, so the field is recorded there instead (`"fields"` for the symbol's own struct,
`"target_fields"` for `<T>_Target`, what a pointer symbol addresses, `"at_<hex>_fields"` for
`<T>_At<hex>`, what its pointer member addresses), and the `fzgx headers --only` commands that
regenerate those declaration blocks are printed. `include/dolphin/os/OSModule.h` is left alone: its offsets describe the REL file
format, which OSLink rewrites in place into addresses, and a port links statically instead.
Under MWCC uptr/sptr are the very types u32/s32 are (include/types.h), so retail codegen cannot
change. Run from the decomp root with the system python3:
  python3 tools/portable/ptrfields.py [--apply] [--only SUBSTRING]
`--only` narrows the files searched for evidence. Then verify with tools/portable/mwcc_objs.py
(docs/PORTABLE_TYPES.md).
"""
import collections
import json
import re
import sys
if __name__ == "__main__":      # r10: an audit that ignored --help ran in full (a __main__ block: not in the cache digest)
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__ or "usage: see the header of %s" % sys.argv[0])
        sys.exit(0)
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


TYPEDEF = re.compile(r"^(Obj|Jt)_(\w+?)(?:_Target|_At([0-9A-F]+))?$")
PREFIX = {"Obj": "lbl_", "Jt": "jumptable_"}


def generated_owner(r, parent, field):
    """(module, symbol, typedefs.json key, offset) for a field of a generated header, or a reason."""
    m = re.fullmatch(r"include/rel/(\w+)/\w+\.h", r)
    if not m:
        return None, "not-a-module-header"
    module = m.group(1)
    om = re.fullmatch(r"unk_([0-9A-F]+)", field)
    if not om:
        return None, "named-field"
    names = typedefs(module)
    for sym, roles in names.items():               # a typedef name chosen in typedefs.json
        if not isinstance(roles, dict):
            continue
        for role, tname in roles.items():
            if tname == parent and (role in ("self", "target") or role.startswith("at_")):
                key = {"self": "fields", "target": "target_fields"}.get(role, role + "_fields")
                return (module, sym, key, int(om.group(1), 16)), None
    tm = TYPEDEF.match(parent)
    if not tm:
        return None, "unknown-typedef"
    sym = PREFIX[tm.group(1)] + tm.group(2)
    if parent.endswith("_Target"):
        key = "target_fields"
    elif tm.group(3):
        key = f"at_{int(tm.group(3), 16):X}_fields"
    else:
        key = "fields"
    return (module, sym, key, int(om.group(1), 16)), None


def typedefs_path(module):
    return ROOT / "config/GFZE01" / module / "typedefs.json"       # Project.module_config_dir


def typedefs(module, cache={}):
    if module not in cache:
        path = typedefs_path(module)
        cache[module] = json.loads(path.read_text()) if path.exists() else {}
    return cache[module]


def stale_blocks(module):
    """{(module, header): symbols} for each generated-header block of a symbol whose typedefs.json
    field entries say uptr/sptr while the block still declares that offset u32/s32. A symbol's
    block is repeated in every TU header that uses it, and clang binds a field to one copy only."""
    want = collections.defaultdict(set)
    for sym, roles in typedefs(module).items():
        if isinstance(roles, dict):
            for k, spec in roles.items():
                if k.endswith("fields") and isinstance(spec, dict):
                    want[sym] |= {off for off, t in spec.items() if t in ("uptr", "sptr")}
    out = collections.defaultdict(set)
    for header in sorted((ROOT / "include/rel" / module).glob("*.h")):
        for blk in header.read_text(errors="replace").split("\n\n"):
            m = re.search(r"(?m)^// (\w+):", blk)
            if m and m.group(1) in want and any(
                    re.search(rf"\b[us]32 unk_{off};", blk) for off in want[m.group(1)]):
                out[(module, header.name)].add(m.group(1))
    return out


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
    records = collections.defaultdict(dict)         # (module, symbol, key) -> {offset: type}
    refresh = collections.defaultdict(set)          # (module, header) -> symbols
    for key, (tok, why, name) in plan.items():
        if tok is None and why == "already":
            stats["already"] += 1
            continue
        if tok is None and why == "generated-header":
            parent, _, field = name.rpartition(".")
            owner, reason = generated_owner(key[0], parent, field)
            if owner is None:
                why = "generated-header:" + reason
            else:
                module, sym, tkey, off = owner
                signed = re.search(rb"\bs32\b", (ROOT / key[0]).read_bytes().split(b"\n")[key[1] - 1])
                records[(module, sym, tkey)][f"{off:X}"] = "sptr" if signed else "uptr"
                refresh[(module, key[0].rsplit("/", 1)[1])].add(sym)
                stats["typedefs-fields"] += 1
                stats["typedefs-sites"] += evidence[key]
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
    added = 0
    for module in sorted({m for m, _, _ in records}):
        names = typedefs(module)
        changed = False
        for (m, sym, tkey), offs in sorted(records.items()):
            if m != module:
                continue
            spec = names.setdefault(sym, {}).setdefault(tkey, {})
            for off, t in offs.items():
                if spec.get(off) != t:
                    spec[off] = t
                    changed = True
                    added += 1
        if apply_ and changed:
            typedefs_path(module).write_text(json.dumps(names, indent=1) + "\n")
    for module in sorted({m for m, _, _ in records} | {m for m, _ in refresh}):
        refresh.update(stale_blocks(module))
    for (module, header), syms in sorted(refresh.items()):
        tu = "" if header == "globals.h" else f" --tu {header[:-2]}.c"
        print(f"uv run tools/fzgx.py headers --module {module}{tu} --only {','.join(sorted(syms))} --write")
    print(f"{len(files)} files parsed; {dict(sorted(stats.items()))}; "
          f"{'applied' if apply_ else 'would apply'} {done} field edits in {len(by_file)} files; "
          f"typedefs.json field entries {added}")


if __name__ == "__main__":
    main()
