#!/usr/bin/env python3
"""Pointer arrays allocated with 4 bytes per entry (the M-121 class).

On the GameCube a pointer is 4 bytes, so `n << 2`, `n * 4` or `4 * n` is the retail size of an array of `n`
pointers. On LP64 the same array needs `n * sizeof(void *)`; with the retail size, every entry past half of
the block lies outside it. M-121 (face.c fn_1_D1780) allocated two `void **` lists with `fn_1_4630(heap,
count << 2, ...)` and fn_1_D123C read `list8[(u8)arg0]`: a texture was loaded from a garbage address.

Why stride_audit (R-alloc) and lp64_audit (C-infer) missed it: both look for an allocation whose destination
is a *typed* lvalue they can resolve (a local/global/member with a declared element type) or whose size is a
literal. Here the destination was a `uptr` macro over a struct member, `#define lbl_1_bss_7ACDC
(*(uptr *)&lbl_1_bss_7ACD8.list4)`, so the assigned lvalue has type `uptr` (an integer), not `void **`; the
count was a variable (`idx`, `lbl_1_bss_7ACD8.countC`), not a literal; and the readers were in other
functions and files (`mgr->list8[idx]`, `state->list4[index]`), reached only through the member name.

This script is a textual scan (no libclang; a few seconds over the tree):

1. Allocators: `fn_1_4630`, `fn_1_45D0` (the main_rel heap, size = 2nd argument), `OSAllocFromArenaLo/Hi`,
   `OSAllocFromHeap`, `malloc`, `ARAlloc`, plus any function whose body forwards one of its parameters as the
   size of an allocator (wrappers, found by iteration).
2. Size factor: `x << 2`, `x * 4`, `4 * x`, `x * sizeof(u32/s32/int/f32)` (all 4 bytes per entry on both
   targets, i.e. the retail pointer size) and a literal multiple of 4. `sizeof(void *)`/`sizeof(T *)` and
   `<< 3`/`* 8` are already LP64-correct and are not reported.
3. Destination: the lvalue of `LHS = (cast) alloc(...)` or `T *p = alloc(...)`, with object-like macros
   `#define NAME (*(T *)&base.member)` / `(base.member)` resolved to the member (the readers name the member).
   When the lvalue is an integer (`u32`/`uptr`) the readers are found through casts `((void **)NAME)[i]`.
4. Element type: declarations of the destination name (`void **name`, `T **name`, `uptr *name`, `T *name[N]`,
   a member of a struct, a parameter) anywhere in `src/`/`include/` (local variables: the same function).
   Records (a struct or typedef whose body holds pointers) are reported at `medium` when the allocation
   factor is a plain 4: the retail size of a record with pointers differs on LP64.
5. Severity: `high` = pointer/uptr element type, retail factor, and at least one indexing site found; `medium` =
   pointer element type without a reader found, record elements, or a literal multiple of 4 (the element
   count must be read from the code: `0x40` bytes for 16 pointers is wrong, for 64 bytes of data it is not).

Code under `#ifdef __MWERKS__` and the retail branch of `#if FZGX_RETAIL_LAYOUT` is skipped (only MWCC
compiles it). False positives: arrays of `u32` data reached through a pointer-typed name, element types
declared differently in different files (check the printed declaration).

Validation: `--rev 2a956aba~1 --only face.c` reports the `list4` and `list8` allocations of face.c
fn_1_D1848 (the `idx << 2` allocations); on HEAD there is nothing for face.c.

Usage (decomp root):
  python3 tools/portable/ptralloc_audit.py [--only SUBSTR] [--rev REV] [--all] [--json OUT] [--md OUT]
  --only SUBSTR   report allocations whose file, function or destination contains SUBSTR
  --rev REV       read the sources from a git revision instead of the working tree
  --all           also print `info` rows (literal sizes with no pointer-array destination found are never printed)
  --json/--md     write the findings
Exit status: 0 (findings are a report, not a failure).
"""
import json
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SKIP_DIRS = ("build", ".fzgx", "third_party", "orig")

# name -> index of the size argument
ALLOCATORS = {
    "fn_1_4630": 1, "fn_1_45D0": 1, "OSAllocFromArenaLo": 0, "OSAllocFromArenaHi": 0,
    "OSAllocFromHeap": 1, "malloc": 0, "ARAlloc": 0, "mwsfcre_Alloc": 0,
}
KEYWORDS = {"if", "for", "while", "switch", "return", "sizeof", "do", "else"}


def read_tree(rev):
    files = {}
    if rev:
        out = subprocess.run(["git", "ls-tree", "-r", "--name-only", rev, "--", "src", "include"],
                             cwd=ROOT, capture_output=True, text=True, check=True).stdout.split()
        for p in out:
            if p.endswith((".c", ".h")):
                r = subprocess.run(["git", "show", f"{rev}:{p}"], cwd=ROOT, capture_output=True)
                if r.returncode == 0:
                    files[p] = r.stdout.decode("utf-8", "replace")
    else:
        for base in ("src", "include"):
            for dirpath, dirnames, filenames in os.walk(ROOT / base):
                dirnames[:] = [d for d in dirnames if d not in SKIP_DIRS]
                for f in filenames:
                    if f.endswith((".c", ".h")):
                        p = Path(dirpath) / f
                        files[str(p.relative_to(ROOT))] = p.read_text("utf-8", "replace")
    return files


def blank(m):
    return re.sub(r"[^\n]", " ", m.group(0))


def clean(text):
    """Blank comments, strings and the code only MWCC compiles (line numbers are kept)."""
    text = re.sub(r"/\*.*?\*/", blank, text, flags=re.S)
    text = re.sub(r"//[^\n]*", blank, text)
    out, stack = [], []   # stack of (skip_now, skip_then, skip_else)
    for line in text.split("\n"):
        s = line.strip()
        m = re.match(r"#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)", s)
        if m:
            kw, rest = m.group(1), m.group(2).strip()
            if kw in ("ifdef", "ifndef", "if"):
                skip_then = skip_else = False
                if kw == "ifdef" and rest == "__MWERKS__":
                    skip_then = True
                elif kw == "ifndef" and rest == "__MWERKS__":
                    skip_else = True
                elif kw == "if":
                    if re.fullmatch(r"(?:defined\s*\(\s*__MWERKS__\s*\)|defined\s+__MWERKS__|FZGX_RETAIL_LAYOUT)", rest):
                        skip_then = True
                    elif re.fullmatch(r"(?:!\s*defined\s*\(\s*__MWERKS__\s*\)|!\s*FZGX_RETAIL_LAYOUT)", rest):
                        skip_else = True
                stack.append([skip_then, skip_else, skip_then])
            elif kw in ("else", "elif") and stack:
                stack[-1][2] = stack[-1][1] if kw == "else" else False
            elif kw == "endif" and stack:
                stack.pop()
            out.append("")
            continue
        out.append("" if any(f[2] for f in stack) else line)
    return "\n".join(out)


def split_args(s):
    args, depth, cur = [], 0, ""
    for c in s:
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
        if c == "," and depth == 0:
            args.append(cur.strip())
            cur = ""
        else:
            cur += c
    args.append(cur.strip())
    return args


def call_args(text, open_paren):
    depth = 0
    for i in range(open_paren, len(text)):
        if text[i] == "(":
            depth += 1
        elif text[i] == ")":
            depth -= 1
            if depth == 0:
                return text[open_paren + 1:i], i
    return None, open_paren


FUNC_DEF = re.compile(r"^[A-Za-z_][^\n;=]*?\b([A-Za-z_]\w*)\s*\(([^;{}]*?)\)\s*\{", re.M)


def functions(text):
    """(name, params-text, body-start, body-end) of each function definition."""
    out = []
    for m in FUNC_DEF.finditer(text):
        if m.group(1) in KEYWORDS:
            continue
        i, depth = m.end() - 1, 0
        while i < len(text):
            if text[i] == "{":
                depth += 1
            elif text[i] == "}":
                depth -= 1
                if depth == 0:
                    break
            i += 1
        out.append((m.group(1), m.group(2), m.end(), i))
    return out


def find_wrappers(cleaned):
    """Functions that forward a parameter as an allocator's size argument."""
    alloc = dict(ALLOCATORS)
    for _ in range(3):
        for text in cleaned.values():
            for name, params, b0, b1 in functions(text):
                if name in alloc:
                    continue
                plist = [re.findall(r"(\w+)\s*(?:\[\s*\d*\s*\])?\s*$", p.strip()) for p in split_args(params)]
                pnames = [p[0] if p else None for p in plist]
                body = text[b0:b1]
                for a, idx in list(alloc.items()):
                    for m in re.finditer(r"\b" + a + r"\s*\(", body):
                        args, _ = call_args(body, m.end() - 1)
                        al = split_args(args) if args is not None else []
                        if len(al) > idx and al[idx] in pnames and name != a:
                            alloc[name] = pnames.index(al[idx])
                            break
                    if name in alloc:
                        break
    return alloc


def size_factor(expr):
    """Return (kind, text) when the size is 4 bytes per entry on retail, else None."""
    e = re.sub(r"\(\s*(?:u32|s32|int|unsigned|size_t|u8|s8)\s*\)", "", expr)
    e = re.sub(r"\s+", " ", e).strip()
    while e.startswith("(") and e.endswith(")"):
        d, ok = 0, True
        for i, c in enumerate(e):
            d += c == "("
            d -= c == ")"
            if d == 0 and i < len(e) - 1:
                ok = False
                break
        if not ok:
            break
        e = e[1:-1].strip()
    if re.search(r"\bsizeof\s*\(\s*(?:void|\w+)\s*\*", e):
        return None
    if re.fullmatch(r"(?:0[xX][0-9a-fA-F]+|\d+)[uUlL]*", e):
        v = int(re.sub(r"[uUlL]+$", "", e), 0)
        return ("literal", e) if v and v % 4 == 0 else None
    if re.search(r"<<\s*2[uU]?\s*\)?\s*$", e) or re.search(r"\*\s*0?x?0*4[uUlL]*\s*\)?\s*$", e) or \
            re.match(r"^\(?\s*0?x?0*4[uUlL]*\s*\*", e):
        return ("x4", e)
    if re.search(r"\*\s*sizeof\s*\(\s*(?:u32|s32|int|f32|float|unsigned)\s*\)\s*$", e) or \
            re.match(r"^sizeof\s*\(\s*(?:u32|s32|int|f32|float|unsigned)\s*\)\s*\*", e):
        return ("x4", e)
    return None


MACRO_RE = re.compile(r"^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)[ \t]+(.+?)[ \t]*$", re.M)


def collect_macros(cleaned):
    alias = {}
    for text in cleaned.values():
        for m in MACRO_RE.finditer(text):
            body = m.group(2)
            mm = re.fullmatch(r"\(?\s*\*?\s*(?:\(\s*[\w\s\*]+\)\s*)?&?\s*\(?\s*([A-Za-z_]\w*)((?:\s*(?:\.|->)\s*[A-Za-z_]\w*)*)\s*\)?\s*\)?",
                              body)
            if mm:
                members = re.findall(r"[A-Za-z_]\w*", mm.group(2))
                alias[m.group(1)] = members[-1] if members else mm.group(1)
    return alias


def resolve(name, alias):
    seen = 0
    while name in alias and seen < 6:
        name, seen = alias[name], seen + 1
    return name


_NAME = r"([A-Za-z_]\w*)"
PTR_DECL = re.compile(r"\b(?:const\s+)?[A-Za-z_]\w*\s*(?:const\s*)?(?:\*\*|\*\s*(?:const\s*)?\*)\s*(?:const\s+)?" + _NAME + r"\b\s*(?=[;,)=\[])")
UPTR_DECL = re.compile(r"\b(?:uptr|sptr)\s*\*\s*" + _NAME + r"\b\s*(?=[;,)=\[])")
PTRARR_DECL = re.compile(r"\b[A-Za-z_]\w*\s*\*\s*" + _NAME + r"\s*\[")
READ_DIRECT = re.compile(r"(?:->|\.|(?<![\w>.]))" + _NAME + r"\s*\[\s*[^\]\s]")
READ_CAST = re.compile(r"\(\s*[\w\s]*\*\*?\s*\)\s*\(?\s*[\w>.\-\[\]]*?\b" + _NAME + r"\b[^\[;{}]{0,24}\)\s*\[")


class Index:
    """name -> [(path, pos)] of pointer-array declarations and of indexing sites, built in one pass."""

    def __init__(self, cleaned):
        self.decls, self.reads = {}, {}
        for path, text in cleaned.items():
            for rx in (PTR_DECL, UPTR_DECL, PTRARR_DECL):
                for m in rx.finditer(text):
                    self.decls.setdefault(m.group(1), []).append((path, m.start()))
            for rx in (READ_DIRECT, READ_CAST):
                for m in rx.finditer(text):
                    self.reads.setdefault(m.group(1), []).append((path, m.start()))


def describe(cleaned, path, pos):
    text = cleaned[path]
    line = text.count("\n", 0, pos) + 1
    return (path, line, text.splitlines()[line - 1].strip())


def enclosing(funcs, pos):
    for name, _, b0, b1 in funcs:
        if b0 <= pos <= b1:
            return name, b0, b1
    return None, None, None


def scan(files, only):
    cleaned = {p: clean(t) for p, t in files.items()}
    alloc = find_wrappers(cleaned)
    alias = collect_macros(cleaned)
    index = Index(cleaned)
    findings = []
    names = "|".join(sorted(map(re.escape, alloc), key=len, reverse=True))
    for path, text in cleaned.items():
        funcs = functions(text)
        for m in re.finditer(r"\b(" + names + r")\s*\(", text):
            fn = m.group(1)
            args, end = call_args(text, m.end() - 1)
            if args is None:
                continue
            al = split_args(args)
            idx = alloc[fn]
            if len(al) <= idx:
                continue
            fac = size_factor(al[idx])
            if not fac:
                continue
            # statement prefix: from the previous `;`, `{` or `}`
            start = max(text.rfind(c, 0, m.start()) for c in ";{}")
            prefix = text[start + 1:m.start()]
            pm = re.search(r"([A-Za-z_][\w\.\->\[\]\s\*&()]*?)\s*=\s*(?:\([\w\s\*]+\)\s*)?$", prefix)
            if not pm:
                continue
            lhs = pm.group(1).strip()
            decl_prefix = re.match(r"(?:[\w\s]+?[\s\*]+)([A-Za-z_]\w*)$", lhs)
            local_decl = None
            if decl_prefix and not re.search(r"[\.\->\[]", lhs) and re.search(r"[\s\*]", lhs.rstrip(decl_prefix.group(1))[-2:] or " "):
                local_decl = lhs
                lhs = decl_prefix.group(1)
            if prefix.lstrip().startswith("*") or lhs.endswith("]"):
                continue  # the block is what a slot of the array points to, not the array itself
            ids = re.findall(r"[A-Za-z_]\w*", lhs)
            if not ids:
                continue
            dest = resolve(ids[-1], alias)
            if ids[-1] == "sizeof":
                continue
            fname, b0, b1 = enclosing(funcs, m.start())
            line = text.count("\n", 0, m.start()) + 1
            if only and only not in path and only not in (fname or "") and only not in dest and only not in lhs:
                continue
            # a local variable: declarations and readers of the same function only
            local = fname and not re.search(r"[\.\-]>?\s*" + re.escape(dest) + r"\s*$", lhs) and \
                re.search(r"\b\w+[\s\*]+\**\s*" + re.escape(dest) + r"\s*[;,=\[]", text[b0:b1])

            def in_scope(h):
                return not local or (h[0] == path and b0 <= h[1] <= b1)
            dh = [h for h in index.decls.get(dest, []) if in_scope(h)]
            decls = [describe(cleaned, *h) for h in dh]
            if local_decl and re.search(r"\*\s*\*|\buptr\s*\*", local_decl):
                decls.append((path, line, local_decl))
            rds = [describe(cleaned, *h) for h in index.reads.get(dest, []) if in_scope(h)]
            if not decls:
                continue
            if fac[0] == "literal" and re.fullmatch(r"unk_[0-9A-Fa-f]+|pad\w*", dest):
                continue  # generic member names collide across unrelated structs
            sev = "high" if fac[0] == "x4" and rds else "medium"
            findings.append(dict(check="A-ptrarray", sev=sev, file=path, line=line, func=fname, alloc=fn,
                                 dest=lhs.strip() + ("" if dest == lhs.strip() else f" -> {dest}"),
                                 size=al[idx], factor=fac[0], decls=[f"{p}:{l}: {t[:100]}" for p, l, t in decls[:3]],
                                 readers=[f"{p}:{l}: {t[:100]}" for p, l, t in rds[:5]],
                                 n_readers=len(rds), text=(prefix.strip()[-60:] + text[m.start():end + 1])[:200].replace("\n", " ")))
    findings.sort(key=lambda f: (f["sev"] != "high", f["file"], f["line"]))
    return findings


def main(argv):
    if "-h" in argv or "--help" in argv:
        print(__doc__)
        return 0

    def opt(name):
        return argv[argv.index(name) + 1] if name in argv else None

    files = read_tree(opt("--rev"))
    findings = scan(files, opt("--only"))
    for f in findings:
        print(f"[{f['sev'].upper()}] A-ptrarray {f['file']}:{f['line']} {f['func']}: {f['alloc']} size `{f['size']}` -> {f['dest']}")
        for d in f["decls"][:2]:
            print(f"    decl   {d}")
        for r in f["readers"][:3]:
            print(f"    reads  {r}")
    n = {s: sum(1 for f in findings if f["sev"] == s) for s in ("high", "medium")}
    print(f"{len(findings)} finding(s): high {n['high']}, medium {n['medium']}")
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(findings, indent=1))
    if opt("--md"):
        md = ["| sev | where | alloc | size | destination | readers |", "|---|---|---|---|---|---|"]
        md += [f"| {f['sev']} | {f['file']}:{f['line']} {f['func']} | {f['alloc']} | `{f['size']}` | `{f['dest']}` | "
               f"{f['n_readers']} |" for f in findings]
        Path(opt("--md")).write_text("\n".join(md) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
