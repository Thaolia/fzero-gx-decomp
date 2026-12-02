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

  python3 tools/portable/pool_order_audit.py [--only SUBSTR] [--all] [--json OUT.json]
`--all` also lists fixed (byte view first) and word-only unions. Exit status is 0.
"""
import json
import re
import sys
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


def scan_file(path, types, rel, only):
    raw = path.read_text(errors="replace")
    t = host_text(strip_comments(raw))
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
                             init=first[0], views=[c[0] for c in sub], unresolved=[c[0] for c in unk],
                             has_init=bool(tail and tail.group(3) == "=")))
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
        findings.append(dict(file=rel, line=line, name=tail.group(1), tag="", kind="cast", typedef=False,
                             init="struct", views=[], unresolved=[], has_init=True))
    return findings, t


def scope_ok(text):
    """Per-function data copies and pool unions only (retail data written as word initialisers)."""
    return bool(re.search(r"fzgx_pool|fzgx_obj|__fzgx_offset_|pool_init", text))


def name_or(name, tag):
    return (name or "") + " " + (tag or "")


def main():
    only = sys.argv[sys.argv.index("--only") + 1] if "--only" in sys.argv else ""
    show_all = "--all" in sys.argv
    files = sorted(list((ROOT / "src").rglob("*.c")) + list((ROOT / "include").rglob("*.h")))
    texts = {f: host_text(strip_comments(f.read_text(errors="replace"))) for f in files}
    types = Types(texts.values())
    res = []
    for f in files:
        if "/data/" in str(f) or f.suffix == ".h":
            pass
        fs, _ = scan_file(f, types, str(f.relative_to(ROOT)), only)
        res += fs
    alltext = "\n".join(texts[f] for f in files if f.suffix == ".c")
    alltext = re.sub(r"(?m)^\s*s\s*=\s*[^;=]*;\s*$", "", alltext)   # layout primers (volatile sink reads)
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
    for r in res:
        n = r["name"]
        key = r["tag"] if (r["typedef"] or not n) else n
        total = count.get(key, 0) - 1
        if r["typedef"] or not n:
            r["usage"] = "typedef-users:%d" % max(total, 0)
        elif r["kind"] == "union":
            al = [a for a, mem in alias.get(n, []) if mem in r["views"] and count.get(a, 0) > 0]
            r["usage"] = "read" if (dots.get(n, set()) & set(r["views"]) or al) else ("named" if total > 0 else "unused")
        elif r["kind"] == "cast":
            r["usage"] = "read" if n in casts else ("named" if total > 0 else "unused")
        else:
            r["usage"] = "named" if total > 0 else "unused"
    bad = [r for r in res if r["kind"] in ("union", "cast")]
    counts = {}
    for r in res:
        counts[r["kind"]] = counts.get(r["kind"], 0) + 1
    print("findings by kind:", dict(sorted(counts.items())))
    print("union/cast total: %d; read: %d; named: %d; unused: %d" % (
        len(bad), sum(r["usage"] == "read" for r in bad),
        sum(r["usage"] == "named" for r in bad), sum(r["usage"] == "unused" for r in bad)))
    print("typedef-users unions: %d" % sum(r["usage"].startswith("typedef") for r in bad))
    for r in (res if show_all else bad):
        print("%-8s %-10s %s:%d %s init=%s views=%s%s" % (
            r["kind"], r["usage"], r["file"], r["line"], r["name"] or ("typedef " + r["tag"]),
            r["init"], ",".join(r["views"]), (" ?" + ",".join(r["unresolved"])) if r["unresolved"] else ""))
    if "--json" in sys.argv:
        Path(sys.argv[sys.argv.index("--json") + 1]).write_text(json.dumps(res, indent=1))


if __name__ == "__main__":
    main()
