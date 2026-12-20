#!/usr/bin/env python3
"""Codemod: u32/s32 parameters and locals that are the base of an address -> uptr/sptr.

Evidence: the variable is the leftmost operand of an integer expression cast to a pointer type,
directly or through + - | & and casts: `(T *)arg0`, `(T *)(arg0 + 0x88)`, `*(u32 *)(v0 + 8)`.
  params  retyped in the definition and in every prototype of the function, in every parsed file
          and hand-written header. A function is left whole when one of its declarations is in a
          generated header, inside a macro, or spells that parameter as another integer or
          float type. A prototype that already declares a pointer there is left as it is, as
          ptrreturns.py does (an unprototyped `f()` declaration has no parameter and is fine).
  locals  function-scope variables. In a one-line list the declaration is split in place, in
          order: `u32 a, b, c;` with evidence for b becomes `u32 a; uptr b; u32 c;`.
Under MWCC uptr/sptr are the very types u32/s32 are (include/types.h), so retail codegen cannot
change. Run from the decomp root with the system python3:
  python3 tools/portable/ptrbases.py [--apply] [--phase params|locals|both] [--only SUBSTRING]
`--only` narrows the files searched for evidence; prototypes are still collected everywhere.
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

from _clang import K, ROOT, declares_alone, generated_header, rel, scan, source_files, strip

REPL = {"u32": "uptr", "s32": "sptr"}
QUALS = {"const", "volatile", "register"}
NARROW = {ci.TypeKind.UINT, ci.TypeKind.INT}      # 32-bit on LP64; long is already uptr/sptr
POINTERS = {ci.TypeKind.POINTER, ci.TypeKind.BLOCKPOINTER}


def leaf(e):
    """Leftmost operand through binary operators and casts."""
    e = strip(e)
    while e is not None and e.kind in (K.BINARY_OPERATOR, K.CSTYLE_CAST_EXPR):
        kids = list(e.get_children())
        if not kids:
            break
        e = strip(kids[0] if e.kind == K.BINARY_OPERATOR else kids[-1])
    return e


def type_token(decl):
    """The single u32/s32 token that spells a declaration's type, or None."""
    toks = list(decl.get_tokens())
    if not toks or decl.location.file is None or toks[0].location.file is None:
        return None
    if toks[0].location.file.name != decl.location.file.name:
        return None                                   # spelled by a macro expansion
    if decl.spelling:
        idx = [i for i, t in enumerate(toks) if t.spelling == decl.spelling]
        if not idx:
            return None
        head, rest = toks[:idx[0]], [t.spelling for t in toks[idx[0] + 1:]]
        if rest and rest[0] in ("[", "("):
            return None                               # an array or function declarator
    else:
        head = toks
    words = [t for t in head if t.spelling not in QUALS]
    if len(words) != 1 or words[0].spelling not in REPL:
        return None
    return words[0]


_DECLARATOR = r"\w+(?:\s*=\s*[^,;(){}\[\]]+?)?"
_LIST = re.compile(r"(?:^|(?<=[;{]))(?P<sp>\s*)(?P<type>u32|s32)\s+(?P<list>" + _DECLARATOR
                   + r"(?:\s*,\s*" + _DECLARATOR + r")+)\s*;")


def split_lists(text, names):
    """Rewrite each `u32 a, b, c;` on one line so that the declarators in `names` become
    uptr/sptr: `u32 a; uptr b; u32 c;`. Declaration order is kept, and neighbours of the same type
    stay one declaration. Returns (new text, rewritten names)."""
    done = set()

    def one(m):
        parts = [x.strip() for x in m["list"].split(",")]
        ids = [re.match(r"\w+", x)[0] for x in parts]
        if not any(i in names for i in ids):
            return m[0]
        types = [REPL[m["type"]] if i in names else m["type"] for i in ids]
        groups = []
        for t, x in zip(types, parts):
            if groups and groups[-1][0] == t:
                groups[-1][1].append(x)
            else:
                groups.append((t, [x]))
        done.update(i for i in ids if i in names)
        return m["sp"] + " ".join(f"{t} {', '.join(xs)};" for t, xs in groups)

    return _LIST.sub(one, text), done


def editable(r):
    return r is not None and (r.startswith("src/") or (r.startswith("include/") and not generated_header(r)))


def macro_line(f, line, cache={}):
    if f not in cache:
        cache[f] = (ROOT / f).read_bytes().split(b"\n")
    text = cache[f][line - 1]
    return text.lstrip().startswith(b"#") or text.rstrip().endswith(b"\\")


PHASES = {"params", "locals"}
EVIDENCE_FILES = set()


def plain(tok):
    return None if tok is None else (tok.spelling, tok.location.line, tok.location.column)


def walk_file(tu, f):
    """One file's declarations and evidence, as plain data."""
    param_evidence = set()                 # (function usr, parameter index)
    local_evidence = {}                    # (file, line, col) of a local's type token -> spelling
    decls = collections.defaultdict(dict)  # usr -> {(file, line, col): [(type token, type spelling)]}
    multi_evidence = set()                 # (file, line, name) of a local in a `u32 a, b;` list
    stats = collections.Counter()
    for c in tu.cursor.walk_preorder():
        if c.location.file is None:
            continue
        if c.kind == K.FUNCTION_DECL and "params" in PHASES:
            r = rel(c.location.file.name)
            decls[c.get_usr()][(r, c.location.line, c.location.column)] = [
                (plain(type_token(a)), a.type.spelling, a.type.get_canonical().kind in POINTERS)
                for a in c.get_arguments()]
            continue
        if c.kind != K.CSTYLE_CAST_EXPR or f not in EVIDENCE_FILES:
            continue
        if c.type.get_canonical().kind != ci.TypeKind.POINTER:
            continue
        kids = list(c.get_children())
        op = strip(kids[-1]) if kids else None
        if op is None or op.type.get_canonical().kind not in NARROW:
            continue
        lf = leaf(op)
        if lf is None or lf.kind != K.DECL_REF_EXPR or lf.referenced is None:
            continue
        d = lf.referenced
        if lf.type.get_canonical().kind not in NARROW:
            continue
        if d.kind == K.PARM_DECL and "params" in PHASES:
            fn = d.semantic_parent
            if fn is None or fn.kind != K.FUNCTION_DECL:
                continue
            args = [a.hash for a in fn.get_arguments()]
            if d.hash in args:
                param_evidence.add((fn.get_usr(), args.index(d.hash)))
        elif (d.kind == K.VAR_DECL and "locals" in PHASES and d.semantic_parent is not None
              and d.semantic_parent.kind == K.FUNCTION_DECL):
            r = rel(d.location.file.name) if d.location.file else None
            if not editable(r):
                continue
            if not declares_alone(d):
                multi_evidence.add((r, d.location.line, d.spelling))
                continue
            tok = type_token(d)
            if tok is None:
                # the last declarator of `u32 a, b;` carries no type token of its own
                multi_evidence.add((r, d.location.line, d.spelling))
                continue
            local_evidence[(r, tok.location.line, tok.location.column)] = tok.spelling
    return param_evidence, local_evidence, multi_evidence, dict(decls), stats


def main():
    global PHASES, EVIDENCE_FILES
    apply_ = "--apply" in sys.argv
    phase = sys.argv[sys.argv.index("--phase") + 1] if "--phase" in sys.argv else "both"
    PHASES = {"params", "locals"} if phase == "both" else {phase}
    EVIDENCE_FILES = set(source_files(sys.argv))
    files = source_files([])
    param_evidence, local_evidence = set(), {}
    decls = collections.defaultdict(dict)
    stats = collections.Counter()
    multi_evidence = set()
    for pe, le, me, dc, st in scan(files, walk_file, label="files (bases)"):
        param_evidence |= pe
        local_evidence.update(le)
        multi_evidence |= me
        for usr, places in dc.items():
            decls[usr].update(places)
        stats.update(st)

    edits = {}                               # (file, line, col) -> old spelling
    for usr, i in sorted(param_evidence):
        plan, why = [], "param-skipped-no-declaration"
        for (r, line, col), args in decls.get(usr, {}).items():
            if not args:
                continue                     # `f()` / `f(void)`: no parameter to change
            if i >= len(args):
                plan, why = None, "param-skipped-arity"
                break
            tok, spelled, pointer = args[i]
            if pointer:
                continue                     # a prototype that already says pointer is right
            if not editable(r):
                plan, why = None, "param-skipped-generated"
                break
            if tok is None or macro_line(r, tok[1]):
                plan, why = None, f"param-skipped-spelled:{spelled}"
                break
            plan.append((r, tok[1], tok[2], tok[0]))
        if not plan:
            stats[why] += 1
            continue
        stats["params"] += 1
        for r, line, col, old in plan:
            edits[(r, line, col)] = old
    for key, old in local_evidence.items():
        if not macro_line(key[0], key[1]):
            edits[key] = old
            stats["locals"] += 1

    by_file = collections.defaultdict(list)
    for (r, line, col), old in edits.items():
        by_file[r].append((line, col, old))
    lists = collections.defaultdict(lambda: collections.defaultdict(set))   # file -> line -> names
    for r, line, name in multi_evidence:
        if "locals" in PHASES and not macro_line(r, line):
            lists[r][line].add(name)
    for r in lists:
        by_file.setdefault(r, [])
    done, changed = 0, 0
    for r, items in by_file.items():
        lines = (ROOT / r).read_bytes().split(b"\n")
        before = done
        for line, col, old in sorted(items, reverse=True):
            raw = lines[line - 1]
            if raw[col - 1:col - 1 + len(old)] != old.encode():
                print(f"skip {r}:{line}:{col}", file=sys.stderr)
                continue
            lines[line - 1] = raw[:col - 1] + REPL[old].encode() + raw[col - 1 + len(old):]
            done += 1
        for line, names in sorted(lists.get(r, {}).items()):
            text = lines[line - 1].decode("latin-1")
            new_text, split = split_lists(text, names)
            stats["list-locals"] += len(split)
            stats["list-locals-skipped-or-unspelled"] += len(names - split)
            if split:
                lines[line - 1] = new_text.encode("latin-1")
                done += 1
        changed += done > before
        if apply_ and done > before:
            (ROOT / r).write_bytes(b"\n".join(lines))
    print(f"{len(files)} files parsed; {dict(stats)}; {'applied' if apply_ else 'would apply'} "
          f"{done} declaration edits in {changed} files")


if __name__ == "__main__":
    main()
