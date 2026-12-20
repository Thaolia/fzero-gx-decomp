#!/usr/bin/env python3
"""Audit pool-order: word-initialised data read through a sub-word view (byte order on a little-endian host).

Retail data copied into the sources is often written as big-endian `u32` words (`0x57494E4E`, `0x8080`).
Under MWCC the bytes come out in retail order. On a little-endian host the same words are laid out
byte-reversed, so a *view* of the same storage with members narrower than a word (`u8 v[]`, `s16 v[]`,
`char v[]`, a struct holding `s16`/`u8`/`char[]` fields) reads different values than retail. Two shapes are found:

  union   a `union { ... }` whose FIRST member (the one a brace initialiser fills) is not itself the sub-word
          view, while a later member is (the M-081 fix puts the byte view first and initialises it bytewise);
  cast    a word-initialised object (`u32`/pointer members only) read through `*(u8 *)&obj`, `(char *)obj`, ...

Layout primers (`s = *(u8 *)&obj;` in `.fzgxpool` code, never executed) are not reads.
A word initialiser written `FZGX_BE32_WORD(0x...)` (include/fzgx_endian.h) holds retail's bytes on any host
and counts as fixed. Only definitions the host compiles are considered (text under `#ifdef __MWERKS__` without `#else` is skipped).
Each finding says whether code outside the definition reads the sub-word view (`read`), only names the object
otherwise (`named`), or never uses it (`unused`). Typedef'd unions have no object name: their users are
counted by type name (`typedef-users`).

A narrow view reached through a macro counts too: `#define BYTE(p, n) (*(u8 *)((u8 *)(p) + (n)))` makes every
`BYTE(obj, i)` a read of `obj`, and an object-like `#define VIEW ((u8 *)obj)` makes every use of `VIEW` a read of `obj`
(macros that expand to another such macro are followed).

  python3 tools/portable/pool_order_audit.py [--only SUBSTR] [--all] [--harmless] [--file OLD.c=REL.c] [--json OUT.json]
Verdicts (union/cast findings): `defect` = the sub-word view is read by game code (usage `read`); `harmless` with a reason
`dead` (never used), `named-only` (named but its view is never read), `handle` (a `u8 v[]` blob only handed to a callee
whose own types decide), `zero-data` (all-zero initialiser: byte order cannot matter). The list shows defects only;
`--harmless` adds the harmless union/cast rows, `--all` also the fixed (byte view first) and word-only unions.
`--file OLD.c=REL.c` audits an old revision of REL.c (`git show <fix>~1:path > OLD.c`). Exit status is 0.
"""
import json
import re
import sys
if __name__ == "__main__":      # r10: an audit that ignored --help ran in full (a __main__ block: not in the cache digest)
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__ or "usage: see the header of %s" % sys.argv[0])
        sys.exit(0)
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SUBWORD = {"u8", "s8", "char", "u16", "s16", "bool", "unsigned char", "signed char", "short",
           "unsigned short", "BOOL8", "vu8", "vu16"}
WORD = {"u32", "s32", "uptr", "sptr", "int", "unsigned int", "unsigned", "f32", "float", "u64", "s64"}


def strip_comments(t):
    t = re.sub(r"/\*.*?\*/", lambda m: re.sub(r"[^\n]", " ", m.group(0)), t, flags=re.S)
    return re.sub(r"//[^\n]*", lambda m: " " * len(m.group(0)), t)


def host_text(t):
    """Blank the `#ifdef __MWERKS__` branch (keeping newlines); keep `#else`/`#ifndef` branches."""
    out, stack = [], []   # stack of (is_mwerks_cond, in_mwerks_branch)
    for ln in t.split("\n"):
        s = ln.strip()
        if s.startswith("#"):
            d = re.sub(r"^#\s*", "", s)
            if re.match(r"ifdef\s+__MWERKS__\b|if\s+defined\(__MWERKS__\)", d):
                stack.append([True, True]); out.append(""); continue
            if re.match(r"ifndef\s+__MWERKS__\b|if\s+!defined\(__MWERKS__\)", d):
                stack.append([True, False]); out.append(""); continue
            if re.match(r"if", d):
                stack.append([False, False]); out.append(ln); continue
            if d.startswith("else") and stack:
                if stack[-1][0]:
                    stack[-1][1] = not stack[-1][1]
                out.append(""); continue
            if d.startswith("endif") and stack:
                stack.pop(); out.append(""); continue
        out.append("" if any(c and m for c, m in stack) else ln)
    return "\n".join(out)


def match_brace(t, i):
    """t[i] == '{' -> index after its matching '}'."""
    d = 0
    n = len(t)
    while i < n:
        c = t[i]
        if c == "{":
            d += 1
        elif c == "}":
            d -= 1
            if d == 0:
                return i + 1
        i += 1
    return n


def split_members(body):
    mem, d, cur = [], 0, ""
    for c in body:
        if c in "{(":
            d += 1
        elif c in "})":
            d -= 1
        if c == ";" and d == 0:
            mem.append(cur.strip()); cur = ""
        else:
            cur += c
    return [m for m in mem if m]


class Types:
    def __init__(self, texts):
        self.defs = {}
        for t in texts:
            for m in re.finditer(r"\b(?:typedef\s+)?(struct|union)\s*(\w*)\s*\{", t):
                e = match_brace(t, m.end() - 1)
                tail = re.match(r"\s*(\w+)\s*;", t[e:]) if t[m.start():m.start() + 7] == "typedef" else None
                body = t[m.end():e - 1]
                for nm in {m.group(2), tail.group(1) if tail else ""} - {""}:
                    self.defs.setdefault(nm, body)
            for m in re.finditer(r"typedef\s+(?:unsigned\s+|signed\s+)?(\w+)\s+(\w+)\s*;", t):
                self.defs.setdefault("=" + m.group(2), m.group(1))
        self.memo = {}

    def subword_type(self, ty, depth=0):
        """True/False/None (unresolved): does a value of type `ty` hold members narrower than a word?"""
        ty = " ".join(ty.replace("const", "").replace("volatile", "").split())
        if "*" in ty:
            return False
        if ty in SUBWORD:
            return True
        if ty in WORD:
            return False
        if ty in self.memo:
            return self.memo[ty]
        self.memo[ty] = False
        res = None
        base = re.sub(r"^(struct|union|enum)\s+", "", ty)
        if "=" + base in self.defs and base not in self.defs:
            res = self.subword_type(self.defs["=" + base], depth + 1)
        elif base in self.defs and depth < 8:
            res = self.subword_body(self.defs[base], depth + 1)
        elif base in WORD or base.startswith("fzgx_"):
            res = False
        self.memo[ty] = res
        return res

    def subword_body(self, body, depth=0):
        unk = False
        for m in split_members(body):
            if "{" in m:
                inner = m[m.index("{") + 1:m.rindex("}")]
                r = self.subword_body(inner, depth + 1)
            else:
                m2 = re.sub(r"\[[^\]]*\]", "", m)
                m2 = re.sub(r":\s*\d+", "", m2)
                mm = re.match(r"(.*?)(\**)\s*(\w+)\s*$", m2.strip())
                if not mm:
                    continue
                ty = (mm.group(1) + mm.group(2)).strip()
                if re.search(r"\(\s*\*", m):
                    continue
                if re.search(r":\s*\d+", m):
                    return True
                r = self.subword_type(ty, depth)
            if r:
                return True
            if r is None:
                unk = True
        return None if unk else False


def member_info(m):
    """-> (type text, name, has_array) of one union member declaration."""
    if "{" in m:
        name = re.search(r"\}\s*\**\s*(\w+)\s*(\[[^\]]*\])*\s*$", m)
        return m[:m.index("{")].strip() + " {...}", name.group(1) if name else "?", "[" in m[m.rindex("}"):], m
    if re.search(r"\(\s*\*\s*(\w+)", m):
        return "fnptr", re.search(r"\(\s*\*\s*(\w+)", m).group(1), False, m
    nm = re.search(r"(\w+)\s*(\[[^\]]*\])*\s*$", m)
    ty = m[:nm.start()].strip() if nm else m
    return ty, nm.group(1) if nm else "?", "[" in m, m


def classify(types, members):
    """Per member: 'sub' (sub-word view), 'word' or '?'."""
    out = []
    for m in members:
        ty, name, arr, full = member_info(m)
        if "{" in full:
            inner = full[full.index("{") + 1:full.rindex("}")]
            r = types.subword_body(inner)
        else:
            r = types.subword_type(ty)
        out.append((name, "sub" if r else ("?" if r is None else "word"), ty))
    return out


def scan_file(path, types, rel, only, t):
    findings = []
    for m in re.finditer(r"\bunion\s*(\w*)\s*\{", t):
        e = match_brace(t, m.end() - 1)
        body = t[m.end():e - 1]
        members = split_members(body)
        if len(members) < 2:
            continue
        cls = classify(types, members)
        td = re.search(r"\btypedef\s*$", t[max(0, m.start() - 12):m.start()])
        tail = re.match(r"\s*(?:const\s+)?(\w+)\s*(\[[^\]]*\])*\s*(=|;)", t[e:])
        name = tail.group(1) if tail else None
        if td and name is None:
            continue
        line = t.count("\n", 0, m.start()) + 1
        first = cls[0]
        sub = [c for c in cls[1:] if c[1] == "sub"]
        unk = [c for c in cls[1:] if c[1] == "?"]
        init_text = ""
        if tail and tail.group(3) == "=":
            j = t.index("=", e)
            k = t.find("{", j)
            init_text = t[j:match_brace(t, k)] if k >= 0 else ""
        if first[1] == "sub" or "FZGX_BE32_WORD" in init_text:
            kind = "fixed"
        elif sub:
            kind = "union"
        elif unk:
            kind = "unresolved"
        else:
            kind = "wordonly"
        if only and only not in name_or(name, m.group(1)):
            continue
        if not scope_ok(name_or(name, m.group(1))):
            continue
        findings.append(dict(file=rel, line=line, name=name, tag=m.group(1), kind=kind, typedef=bool(td),
                             init=first[0], views=[c[0] for c in sub], view_types=[c[2] for c in sub],
                             unresolved=[c[0] for c in unk], has_init=bool(tail and tail.group(3) == "="),
                             zero=bool(init_text) and all_zero(init_text)))
    for m in re.finditer(r"\bstatic\s+(?:const\s+)?struct\s*\{", t):
        e = match_brace(t, m.end() - 1)
        tail = re.match(r"\s*(\w+)\s*(\[[^\]]*\])*\s*=", t[e:])
        if not tail:
            continue
        body = t[m.end():e - 1]
        if types.subword_body(body):
            continue
        line = t.count("\n", 0, m.start()) + 1
        if only and only not in tail.group(1):
            continue
        if not scope_ok(tail.group(1)):
            continue
        j = t.index("=", e)
        k = t.find("{", j)
        findings.append(dict(file=rel, line=line, name=tail.group(1), tag="", kind="cast", typedef=False,
                             init="struct", views=[], view_types=[], unresolved=[], has_init=True,
                             zero=k >= 0 and all_zero(t[j:match_brace(t, k)])))
    return findings, t


def all_zero(init):
    """True when an initialiser holds no value but zeros (`{0}`, `{{0x0, 0x0}}`): byte order cannot matter."""
    body = init.split("=", 1)[-1]
    toks = re.findall(r"[\w.]+", body)
    return all(re.fullmatch(r"0[xX]0+[uUlL]*|0[uUlL]*|NULL", x) for x in toks)


def view_uses(text, name, views):
    """How the sub-word views of union `name` are used: 'index' (subscripted, member access or cast to a narrow
    pointer: the code reads sub-word values), 'handle' (handed on / assigned without being read here)."""
    kinds = set()
    for m in re.finditer(r"\b" + re.escape(name) + r"\s*\.\s*(\w+)\s*(.?)", text):
        if m.group(1) not in views:
            continue
        before = text[max(0, m.start() - 40):m.start()]
        if m.group(2) in ("[", ".") or re.search(r"\(\s*(?:const\s+)?(?:char|s16|u16|short|unsigned short)\s*\*\s*\)\s*$", before) \
                or re.search(r"\*\s*$", before):
            kinds.add("index")
        else:
            kinds.add("handle")
    return kinds


def scope_ok(text):
    """Per-function data copies and pool unions only (retail data written as word initialisers)."""
    return bool(re.search(r"fzgx_pool|fzgx_obj|__fzgx_offset_|pool_init", text))


NARROW = r"(?:u8|s8|char|u16|s16|unsigned\s+char|signed\s+char|short|unsigned\s+short)"
NARROW_CAST = re.compile(r"\(\s*(?:const\s+|volatile\s+)*" + NARROW + r"\s*\*\s*\)|\(\s*\*\s*\)\s*\[|"
                         r"\(\s*(?:const\s+)?" + NARROW + r"\s*\(\s*\*\s*\)\s*\[[^\]]*\]\s*\)")


def call_args(text, start):
    """text[start] == '(' -> the top-level comma-separated argument texts, or None when unbalanced."""
    depth, cur, args = 0, "", []
    for i in range(start, min(len(text), start + 4000)):   # an argument list is short; stop on a stray '('
        c = text[i]
        if c in "([{":
            depth += 1
            if depth == 1:
                continue
        elif c in ")]}":
            depth -= 1
            if depth == 0:
                args.append(cur)
                return args
        elif c == "," and depth == 1:
            args.append(cur)
            cur = ""
            continue
        cur += c
    return None


def macro_views(alltext):
    """Objects read through a sub-word view that a #define hides: function-like macros whose body casts a
    parameter to a narrow pointer (the argument is the object), object-like ones that name an object under such a
    cast. Returns the set of object identifiers."""
    fn, obj = {}, {}
    defs = re.findall(r"(?m)^[ \t]*#[ \t]*define[ \t]+(\w+)(\([^)]*\))?[ \t]+(.*)$", alltext)
    for _ in range(3):   # a macro that expands to another narrow macro is narrow too
        known = set(fn) | set(obj)
        for name, params, body in defs:
            narrow = bool(NARROW_CAST.search(body)) or bool(known & set(re.findall(r"\w+", body)))
            if not narrow:
                continue
            if params:
                plist = [x.strip() for x in params[1:-1].split(",") if x.strip()]
                idx = {i for i, pn in enumerate(plist) if re.search(r"\b" + re.escape(pn) + r"\b", body)}
                fn.setdefault(name, set()).update(idx)
            else:
                obj.setdefault(name, set()).update(re.findall(r"\b[A-Za-z_]\w*\b", body))
    body_text = re.sub(r"(?m)^[ \t]*#[ \t]*(define|undef)[^\n]*$", "", alltext)
    seen = set()
    for m in re.finditer(r"\b([A-Za-z_]\w*)\s*\(", body_text):
        idx = fn.get(m.group(1))
        if idx:
            args = call_args(body_text, m.end() - 1)
            for i in idx:
                if args and i < len(args):
                    seen.update(re.findall(r"\b[A-Za-z_]\w*\b", args[i]))
    for _ in range(3):   # object macros naming other object macros
        for name, ids in obj.items():
            for i in list(ids):
                if i in obj and i != name:
                    ids |= obj[i]
    words = set(re.findall(r"\b[A-Za-z_]\w*\b", body_text))
    for name, ids in obj.items():
        if name in words:
            seen.update(ids)
    return seen


def name_or(name, tag):
    return (name or "") + " " + (tag or "")


def main():
    only = sys.argv[sys.argv.index("--only") + 1] if "--only" in sys.argv else ""
    show_all = "--all" in sys.argv
    files = sorted(list((ROOT / "src").rglob("*.c")) + list((ROOT / "include").rglob("*.h")))
    repl = {}   # `--file OLD.c=REL.c`: audit an old revision of REL.c in place of the current one
    for i, a in enumerate(sys.argv):
        if a == "--file":
            old, _, rel = sys.argv[i + 1].partition("=")
            repl[ROOT / rel] = Path(old)
    texts = {f: host_text(strip_comments(repl.get(f, f).read_text(errors="replace"))) for f in files}
    types = Types(texts.values())
    res = []
    for f in files:
        if "/data/" in str(f) or f.suffix == ".h":
            pass
        fs, _ = scan_file(f, types, str(f.relative_to(ROOT)), only, texts[f])
        res += fs
    alltext = "\n".join(texts[f] for f in files if f.suffix == ".c")
    alltext = re.sub(r"(?m)^\s*s\s*=\s*[^;=]*;\s*$", "", alltext)   # layout primers (volatile sink reads)
    macro_read = macro_views(alltext)
    alias = {}
    for m in re.finditer(r"(?m)^\s*#\s*define\s+(\w+)\s+\(?(\w+)\s*\.\s*(\w+)", alltext):
        alias.setdefault(m.group(2), []).append((m.group(1), m.group(3)))
    alltext = re.sub(r"(?m)^\s*#\s*(define|undef)[^\n]*$", "", alltext)
    count, dots, casts = {}, {}, set()
    for m in re.finditer(r"(\w+)(\s*\.\s*(\w+))?", alltext):
        count[m.group(1)] = count.get(m.group(1), 0) + 1
        if m.group(3):
            dots.setdefault(m.group(1), set()).add(m.group(3))
    narrow = r"(?:u8|s8|char|u16|s16|unsigned char)"
    for m in re.finditer(r"(?<!\bs = )(?<!\bs=)\*\s*\(\s*(?:const\s+)?" + narrow + r"\s*\*\s*\)\s*&?\s*(\w+)|"
                         r"\(\s*\(\s*(?:const\s+)?" + narrow + r"\s*\*\s*\)\s*&?\s*(\w+)\s*\)\s*\[", alltext):
        casts.add(m.group(1) or m.group(2))
    # any narrow-pointer cast of the object itself (`(char *)obj`, `(u8 *)(obj)`, `((u8 *)&obj.v)`), not only a
    # dereference; `(char *)obj.p_0[i]` casts an element value, not the object, and does not count
    cast_head = r"\(\s*(?:const\s+)?" + narrow + r"\s*\*\s*\)\s*\(*\s*&?\s*"
    # `(T *)((u8 *)&obj)` / `(T **)(...)` only uses the byte cast as an address base for a wider type: not a narrow read
    wide = r"\(\s*(?:const\s+)?(?:[\w ]*\*\s*\*+|(?:void|u32|s32|f32|f64|int|uptr|sptr|u64|s64|unsigned int|\w*[A-Z]\w*)\s*\*+)\s*\)"
    based = re.sub(wide + r"\s*\(+\s*" + r"\(\s*(?:const\s+)?" + narrow + r"\s*\*\s*\)", "(", alltext)
    for m in re.finditer(cast_head + r"(\w+)\b(?!\s*(?:\.|->|\[))|" + cast_head + r"(\w+)\s*\.\s*\w+\s*\)", based):
        casts.add(m.group(1) or m.group(2))
    casts |= macro_read
    for r in res:
        n = r["name"]
        key = r["tag"] if (r["typedef"] or not n) else n
        total = count.get(key, 0) - 1
        if r["typedef"] or not n:
            r["usage"] = "typedef-users:%d" % max(total, 0)
        elif r["kind"] == "union":
            al = [a for a, mem in alias.get(n, []) if mem in r["views"] and count.get(a, 0) > 0]
            r["usage"] = "read" if (dots.get(n, set()) & set(r["views"]) or al) else ("named" if total > 0 else "unused")
            if r["usage"] == "read" and not al:
                kinds = view_uses(alltext, n, set(r["views"]))
                # a byte blob (`u8 v[N]`) only handed to a callee: the callee's own types decide, nothing is read here
                if kinds == {"handle"} and all(re.fullmatch(r"(?:const\s+)?(?:u8|s8|unsigned char)", ty) for ty in r["view_types"]):
                    r["usage"] = "handle"
        elif r["kind"] == "cast":
            r["usage"] = "read" if n in casts else ("named" if total > 0 else "unused")
        else:
            r["usage"] = "named" if total > 0 else "unused"
    bad = [r for r in res if r["kind"] in ("union", "cast")]
    for r in res:
        r["harmless"] = ""
        if r["kind"] in ("union", "cast"):
            if r["zero"]:
                r["harmless"] = "zero-data"
            elif r["usage"] == "unused":
                r["harmless"] = "dead"
            elif r["usage"] == "named":
                r["harmless"] = "named-only"
            elif r["usage"] == "handle":
                r["harmless"] = "handle"
            elif r["usage"].startswith("typedef-users:0"):
                r["harmless"] = "dead"
        r["verdict"] = "harmless" if r["harmless"] or r["kind"] not in ("union", "cast") else "defect"
    counts = {}
    for r in res:
        counts[r["kind"]] = counts.get(r["kind"], 0) + 1
    print("findings by kind:", dict(sorted(counts.items())))
    defects = [r for r in bad if r["verdict"] == "defect"]
    print("union/cast total: %d; read: %d; named: %d; unused: %d; handle: %d" % (
        len(bad), sum(r["usage"] == "read" for r in bad), sum(r["usage"] == "named" for r in bad),
        sum(r["usage"] == "unused" for r in bad), sum(r["usage"] == "handle" for r in bad)))
    reasons = {}
    for r in bad:
        reasons[r["harmless"] or "defect"] = reasons.get(r["harmless"] or "defect", 0) + 1
    print("verdicts: %d defects, harmless by reason: %s" % (len(defects), dict(sorted(reasons.items()))))
    for r in (res if show_all else (bad if "--harmless" in sys.argv else defects)):
        print("%-8s %-10s %s:%d %s init=%s views=%s%s%s" % (
            r["kind"], r["usage"], r["file"], r["line"], r["name"] or ("typedef " + r["tag"]),
            r["init"], ",".join(r["views"]), (" ?" + ",".join(r["unresolved"])) if r["unresolved"] else "",
            (" [harmless: %s]" % r["harmless"]) if r["harmless"] else ""))
    if "--json" in sys.argv:
        Path(sys.argv[sys.argv.index("--json") + 1]).write_text(json.dumps(res, indent=1))


if __name__ == "__main__":
    main()
