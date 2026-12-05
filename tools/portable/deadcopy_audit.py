#!/usr/bin/env python3
"""Audit: file-scope declarations that nothing in the file references (dead copies of retail layouts).

  python3 tools/portable/deadcopy_audit.py [--only SUBSTR] [--jobs N] [--json OUT] [--md OUT] [--show]
                                           [--keep-used] [--no-header] [FILE.c ...]
  python3 tools/portable/deadcopy_audit.py --fix --backup-dir DIR [--skip SUBSTR ...] [--own LIST] [--only SUBSTR] [FILE.c ...]
  python3 tools/portable/deadcopy_audit.py --block-comments [--dry-run | --fix --backup-dir DIR] [--show] [--only SUBSTR] [FILE.c ...]

Dead `extern` objects, `extern` prototypes, typedefs, structs, unions and enums keep the retail layout of a
function that was later rewritten. They never change the MWCC object, but they trap the next reader and
feed every audit that looks at declarations (ctxview, extsize, twin, decl, padptr...).

Algorithm. libclang (`_clang.scan(cache=True)`, the GFZE01/host parse, the way every portable audit
reads a file) lists the top-level declarations whose location is the file itself and merges those whose
extents overlap into one *group* (`typedef struct S {..} S;`, `extern u32 a, b;`). A group is a candidate
when every member is an extern object without initialiser, a non-static prototype, a typedef, or a
struct/union/enum declaration. An identifier is *referenced* when it occurs in the file's text (comments
removed; strings, `#if`-disabled branches of every version and of `__MWERKS__`/host, `#define` bodies and
`asm` text all count, so a use under one version only is never dead) outside the extents of the groups
still assumed dead, or when libclang resolves a reference to it from a macro expansion. The assumption is
solved as a greatest fixpoint: a group that only another dead group mentions (a typedef used by a dead
extern, two copies of the same extern) is dead as well. Declarations the host parse does not see (the
`__MWERKS__` branch, another version's branch) are never candidates.

Ranks (one row per group; `names` are the identifiers it declares):
  SAFE    unreferenced, whole lines, outside every `#if`, no preprocessor line inside, no `fzgx:` /
          `WARNING: compiler-diff device` marker in it, no other comment directly above (a one-line comment
          naming the group's own identifiers, or a bare `/* label */`, goes with it, and so does a trailing
          `fzgx-allow:` lint pragma; a `/* --- x --- */` or `/* === x === */` banner stays). A candidate: only `--fix` proves it (below).
  KEEP    referenced ("<name> used"), or dead but not removable by whole lines (reason: marker, comment
          above, preprocessor line inside, mixed line...). Used rows are only listed with --keep-used.
  HEADER  a group of a header under include/ (rel/, game/, dol/, top level) that no file of src/ or include/
          mentions outside the dead groups: reported, never edited (shared or generated header).

`--json` rows carry no line numbers: {tool, class, kind, file, names, reason} (`--show`/`--md` print lines).

--fix (needs --backup-dir DIR; every original is written there before the edit, never `git checkout`):
for each file with SAFE rows that `git status` reports unmodified (modified files are listed and skipped,
and so are files whose unmodified text already fails the checks, and data units (`src/**/data/*.c`, lint D1)
that state/dataimports/hand_owned.json does not list) the SAFE groups are deleted by whole lines, then
`unitcheck.py` (MWCC objects byte-identical, at least one unit), for a file of fzgx blocks `fzgx tu-check`
(same status, compiler text and object hash as before) and `gccone.sh` must pass; otherwise the groups
are bisected and the failing ones restored from the backup text. A *_regional.c file (PAL/JP only: no
GFZE01 unit, no whole-file compile) is judged by `regcheck.py` (the GFZP01/GFZJ01 fragment objects
byte-identical with HEAD's, at least one) and `gccone.sh` (every fragment, both regions) instead. `--own LIST` names the files an earlier pass
edited (a second pass finds the declarations that only the first cut made dead).

--block-comments (a text pass, no libclang; combines with --fix/--backup-dir/--skip/--own/--only; with no FILE it
reads every src/rel and src/dol *.c, regional files and data units included): the label comments INSIDE the
`/* fzgx:begin X */ ... /* fzgx:end X */` blocks that the passes above never look at, the leftovers of declarations a
block no longer carries: `/* fn: block-private types (p0b) */` and `/* X: see X */`. A run of consecutive such lines is
one chain. SAFE: the line after the chain is blank, the block's end marker, or code naming none of the chain's `see`
names. KEEP: that line is a comment or names one (the chain labels a live declaration), a `see` line names two
different identifiers, or the label has extra text. A comment that carries information (`conflict 0x..`, free text,
`WARNING`, a device name, a `fzgx:` marker) is no label and is never touched, nor are the markers themselves. Whole
lines go; a blank line the cut would leave doubled, or right after the begin marker / before the end marker, goes
with them. Report mode (the default, `--dry-run` says so) prints the SAFE/KEEP lines per file (`--show`: each chain);
`--fix` applies the same unitcheck/regcheck + tu-check + gccone gate as above. Labels outside the blocks are the
business of the declaration passes (`_orphan_labels`).
"""
import argparse
import bisect
import hashlib
import json
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, __file__.rsplit("/", 1)[0])
from _clang import K, ROOT, ci, generated_header, scan, source_files  # noqa: E402

DECL_KINDS = {K.VAR_DECL: "extern", K.FUNCTION_DECL: "proto", K.TYPEDEF_DECL: "typedef", K.STRUCT_DECL: "struct",
              K.UNION_DECL: "union", K.ENUM_DECL: "enum"}
HEADER_DIRS = ("include/rel/", "include/game/", "include/dol/")
LEX = re.compile(rb'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|//[^\n]*|/\*.*?\*/', re.S)
IDENT = re.compile(rb"[A-Za-z_]\w*")
MARKERS = (b"fzgx:", b"WARNING", b"compiler-diff")


def blank_comments(src):
    """The text with every comment replaced by spaces (newlines kept), offsets unchanged."""
    def sub(m):
        t = m.group(0)
        return t if t[:1] in b"\"'" else re.sub(rb"[^\n]", b" ", t)
    return LEX.sub(sub, src)


def _line_start(src, off):
    return src.rfind(b"\n", 0, off) + 1


def _line_end(src, off):
    i = src.find(b"\n", off)
    return len(src) if i < 0 else i


def _decls(tu, want):
    """(file, start, end, kind, names, candidate) of the top-level declarations in the files `want(name)` accepts."""
    out = []
    for c in tu.cursor.get_children():
        f = c.location.file
        if f is None or c.kind not in DECL_KINDS:
            continue
        name = want(f.name)
        if not name:
            continue
        cand = True
        if c.kind == K.VAR_DECL:
            cand = c.storage_class == ci.StorageClass.EXTERN and not c.is_definition()
            names = [c.spelling]
        elif c.kind == K.FUNCTION_DECL:
            cand = not c.is_definition() and c.storage_class != ci.StorageClass.STATIC
            names = [c.spelling]
        elif c.kind == K.TYPEDEF_DECL:
            names = [c.spelling]
        else:
            sp = c.spelling
            names = [sp] if sp and "unnamed" not in sp and "anonymous" not in sp else []
            if c.kind == K.ENUM_DECL:
                names += [e.spelling for e in c.get_children() if e.kind == K.ENUM_CONSTANT_DECL]
        out.append((name, c.extent.start.offset, c.extent.end.offset, DECL_KINDS[c.kind], names, cand))
    return out


def _groups(recs, src):
    """Merge overlapping extents of one file; a group is a candidate when all its members are."""
    groups = []
    for _, s, e, k, names, cand in sorted(recs, key=lambda r: (r[1], -r[2])):
        if groups and s < groups[-1]["e"]:
            g = groups[-1]
            g["e"] = max(g["e"], e)
            g["kinds"].append(k)
            g["names"] += names
            g["cand"] = g["cand"] and cand
        else:
            groups.append({"s": s, "e": e, "kinds": [k], "names": list(names), "cand": cand})
    for g in groups:
        i = g["e"]                      # extend over the closing `;`, nothing but blanks between
        while i < len(src) and src[i:i + 1] in b" \t\r\n":
            i += 1
        if src[i:i + 1] == b";":
            g["e"] = i + 1
        else:
            g["cand"] = False
        body = src[g["s"]:g["e"]]
        g["names"] = sorted(set(g["names"]))
        if not g["names"] or not all(re.search(rb"\b" + re.escape(n.encode()) + rb"\b", body) for n in g["names"]):
            g["cand"] = False           # nameless, or the name comes from a macro
        g["kind"] = "+".join(sorted(set(g["kinds"])))
        del g["kinds"]
    return groups


def _refs(tu, path, src):
    """(offset, name) of references to this file's own declarations that the text does not spell (macros)."""
    refs = set()
    st = [c for c in tu.cursor.get_children() if c.location.file is not None and c.location.file.name == path]
    while st:
        c = st.pop()
        r = c.referenced
        if r is not None and r != c and r.location.file is not None and r.location.file.name == path:
            n = r.spelling.encode()
            o = c.location.offset
            if n and src[o:o + len(n)] != n:
                refs.add((o, r.spelling))
        st.extend(c.get_children())
    return sorted(refs)


def _cond_depth(clean):
    """(directive offsets, `#if` nesting depth after each): lets a group be tested for an enclosing conditional."""
    starts, depths, d = [], [], 0
    for m in re.finditer(rb"^[ \t]*#[ \t]*(\w+)", clean, re.M):
        w = m.group(1)
        d += 1 if w in (b"if", b"ifdef", b"ifndef") else -1 if w == b"endif" else 0
        starts.append(m.start())
        depths.append(d)
    return starts, depths


def _removable(g, src, cd, stale):
    """(why a dead group cannot be cut out by whole lines or None, offset where the cut starts).

    The cut starts at the first of the single-line comments directly above that name the group's own
    identifiers (`// lbl_X: .data size 0x28, 17 refs`), are a bare label (`/* strcpy */`, `/* f (renamed) */`)
    or lead with an identifier that only dead groups still mention (`stale`): they describe the declaration."""
    s, e = g["s"], g["e"]
    ls, le = _line_start(src, s), _line_end(src, e)
    i = bisect.bisect_right(cd[0], s) - 1
    if i >= 0 and cd[1][i] > 0:
        return "conditional (inside #if: another branch or version may rely on it)", ls
    if src[ls:s].strip():
        return "mixed line (code before the declaration)", ls
    rest = src[e:le]
    if rest.strip():
        if not re.fullmatch(rb"\s*(//.*|/\*.*?\*/\s*)", rest, re.S):
            return "mixed line (code after the declaration)", ls
        if not re.fullmatch(rb"\s*(//|/\*)\s*fzgx-allow: [^\n]*?(\*/)?\s*", rest):
            return "trailing comment", ls       # a lint pragma (`fzgx-allow: S2 ...`) only justified the declaration
    if re.search(rb"^[ \t]*#", src[s:e], re.M):
        return "preprocessor line inside", ls
    if any(m in src[ls:le] for m in MARKERS):
        return "marker (fzgx:/WARNING/compiler-diff device)", ls
    cs = ls
    names = [n.encode() for n in g["names"]]
    adjacent = True
    j = ls
    while j > 0:
        ps = src.rfind(b"\n", 0, j - 1) + 1
        prev = src[ps:j - 1]
        if prev.strip():
            if re.match(rb"\s*/\* (fzgx:(begin|end) |(---|===).*\3 \*/\s*$)", prev):
                break               # a block marker or the `--- origin.c ---` banner of a merged file
            if any(m in prev for m in MARKERS):
                return "marker above", ls
            if cd[2][ps:j - 1].strip():
                break               # a code line with a trailing comment, not a comment of its own
            p = prev.strip()
            one = re.fullmatch(rb"//.*|/\*(?:(?!\*/).)*\*/", p)
            lead = re.match(rb"(?://|/\*)\s*([A-Za-z_]\w*):", p)
            if adjacent and one and (re.fullmatch(rb"/\*\s*\w+(\s*\(renamed\))?\s*\*/", p)
                                     or any(re.search(rb"\b" + re.escape(n) + rb"\b", p) for n in names)
                                     or (lead and stale(lead.group(1)))):
                cs = ps
                j = ps
                continue
            if adjacent and (p.endswith(b"*/") or p.startswith((b"//", b"/*"))) and cs == ls:
                return "comment above", ls      # (after a label was taken, a comment further up belongs to the section)
            break
        adjacent = False
        j = ps
    return None, cs


def per_file(tu, path):
    """Pure function of (tu, path): the file's groups with their local rank, and the header groups."""
    src = Path(path).read_bytes()
    clean = blank_comments(src)
    mine = _decls(tu, lambda n: "main" if n == path else None)

    def hdr(n):
        try:
            r = str(Path(n).resolve().relative_to(ROOT))
        except ValueError:
            return None
        return r if r.startswith(HEADER_DIRS) or (r.startswith("include/") and r.count("/") == 1) else None
    heads = [] if "--no-header" in sys.argv else _decls(tu, hdr)
    groups = _groups(mine, src)
    cd = (*_cond_depth(clean), clean)
    names = {n for g in groups if g["cand"] for n in g["names"]}
    occ = {}
    for m in IDENT.finditer(clean):
        n = m.group(0).decode()
        if n in names:
            occ.setdefault(n, []).append(m.start())
    for o, n in _refs(tu, path, src) if names else ():
        if n in names:
            occ.setdefault(n, []).append(o)
    for v in occ.values():
        v.sort()
    pinned = {}             # dead but not removable by whole lines: still in the file, so what they mention is used

    def solve():
        """Greatest fixpoint: the candidate groups that no text outside the still-dead groups mentions."""
        alive = [g for g in groups if g["cand"] and id(g) not in pinned]
        why = {}
        changed = True
        while changed:
            changed = False
            starts = [g["s"] for g in alive]
            for g in alive:
                for n in g["names"]:
                    for o in occ.get(n, ()):
                        i = bisect.bisect_right(starts, o) - 1
                        if not (i >= 0 and alive[i]["s"] <= o < alive[i]["e"]):
                            why[id(g)] = f"{n} used"
                            break
                    else:
                        continue
                    break
                if id(g) in why:
                    alive.remove(g)
                    changed = True
                    break
        return alive, why

    while True:
        alive, why = solve()
        live = {id(g) for g in alive}
        ends = sorted((g["s"], g["e"]) for g in alive)

        def stale(ident):
            """True when every code occurrence of `ident` lies inside a group that is dead."""
            if b"_" not in ident or not re.search(rb"\d", ident):
                return False                # `Note:`, `FIXME:`: prose, not the name of a symbol
            for m in re.finditer(rb"\b" + re.escape(ident) + rb"\b", clean):
                k = bisect.bisect_right(ends, (m.start(), len(src))) - 1
                if not (k >= 0 and ends[k][0] <= m.start() < ends[k][1]):
                    return False
            return True
        rows, stuck = [], False
        for g in groups:
            if not g["cand"]:
                continue
            r, cs = _removable(g, src, cd, stale) if id(g) in live else (None, g["s"])
            if id(g) in live and r and id(g) not in pinned:
                pinned[id(g)] = r
                stuck = True
            cls = "SAFE" if id(g) in live and not r else "KEEP"
            rows.append({"cls": cls, "kind": g["kind"], "names": g["names"], "reason": why.get(id(g)) or r or pinned.get(id(g)) or "unreferenced",
                         "s": g["s"], "e": g["e"], "cs": cs, "line": src.count(b"\n", 0, g["s"]) + 1})
        if not stuck:
            break
    hrows = []
    by = {}
    for r in heads:
        by.setdefault(r[0], []).append(r)
    for h, rs in by.items():
        hsrc = (ROOT / h).read_bytes()
        for g in _groups(rs, hsrc):
            if g["cand"]:
                hrows.append({"file": h, "kind": g["kind"], "names": g["names"], "s": g["s"], "e": g["e"],
                              "line": hsrc.count(b"\n", 0, g["s"]) + 1})
    return {"rows": rows, "header": hrows}


def tree_tokens(want):
    """{name: {file: [offsets]}} of the identifiers in `want` over every src/ and include/ text (comments removed)."""
    out = {}
    for base in ("src", "include"):
        for p in sorted((ROOT / base).rglob("*")):
            if p.suffix not in (".c", ".h") or not p.is_file():
                continue
            f = str(p.relative_to(ROOT))
            for m in IDENT.finditer(blank_comments(p.read_bytes())):
                n = m.group(0).decode()
                if n in want:
                    out.setdefault(n, {}).setdefault(f, []).append(m.start())
    return out


def header_rows(per):
    """Header groups that no text mentions outside the dead groups (global greatest fixpoint)."""
    groups = {}
    for r in per:
        for h in r["header"]:
            groups[(h["file"], h["s"])] = h
    if not groups:
        return []
    tok = tree_tokens({n for g in groups.values() for n in g["names"]})
    ext = {}                   # file -> [(start, end, owner)]: a group assumed dead, header or SAFE source row
    for g in groups.values():
        ext.setdefault(g["file"], []).append((g["s"], g["e"], id(g)))
    for r in per:
        for x in r["rows"]:
            if x["cls"] == "SAFE":
                ext.setdefault(r["file"], []).append((x["s"], x["e"], id(x)))
    for v in ext.values():
        v.sort()
    starts = {f: [a for a, _, _ in v] for f, v in ext.items()}
    alive = {o for v in ext.values() for _, _, o in v}

    def owner(f, o):
        i = bisect.bisect_right(starts.get(f, []), o) - 1
        return ext[f][i][2] if i >= 0 and ext[f][i][0] <= o < ext[f][i][1] else None
    changed = True
    while changed:
        changed = False
        for g in groups.values():
            if id(g) in alive and any(owner(f, o) not in alive for n in g["names"]
                                      for f, offs in tok.get(n, {}).items() for o in offs):
                alive.discard(id(g))
                changed = True
    return [{"cls": "HEADER", "kind": g["kind"], "file": g["file"], "names": g["names"], "line": g["line"],
             "reason": "generated header" if generated_header(g["file"]) else "shared header"}
            for g in groups.values() if id(g) in alive]


def run(cmd):
    p = subprocess.run(cmd, capture_output=True, text=True)
    return p.returncode, (p.stdout + p.stderr).strip()


def tail(out):
    return out.splitlines()[-1][:160] if out else "no output"


def tu_state(f):
    """(exit status, object hash) of `fzgx tu-check` for a TU file made of fzgx blocks, else None."""
    if is_regional(f) or b"fzgx:begin" not in (ROOT / f).read_bytes():
        return None
    rc, _ = run(["python3", "tools/fzgx.py", "tu-check", f.removeprefix("src/")])
    o = ROOT / "build/GFZE01/gen/tu_check" / (Path(f).stem + ".o")
    return rc, hashlib.sha1(o.read_bytes()).hexdigest() if rc == 0 and o.exists() else None


def is_regional(f, regional_tus=None):
    """A PAL/JP fragment file: *_regional.c, or a TU that regional_fragments.json names."""
    return f.endswith("_regional.c") or f.removeprefix("src/") in (regional_tus or ())


def has_unit(f, units, frags=()):
    """Same selection as unitcheck.py: does a GFZE01 MWCC unit compile this file? (a regional file: a fragment)"""
    f = f.removeprefix("src/")
    if is_regional(f, {x.get("tu") for x in frags}):
        return any(x.get("tu") == f for x in frags)
    return any(not u.get("asm") and u.get("status") == "matching" and "GFZE01" in u.get("matching_for", ["GFZE01"])
               and ((u.get("tu") or u.get("compile_source") or u["source"]) == f
                    or u["source"].startswith(f[:-2] + "/") or u["source"] == f) for u in units)


def unit_check(files):
    """The MWCC objects are byte-identical: unitcheck for GFZE01 units, regcheck for the PAL/JP fragments of
    the *_regional.c files (HEAD against the working tree; the file must be unmodified before the cut)."""
    reg = [f for f in files if is_regional(f)]
    rest = [f for f in files if f not in reg]
    if rest:
        rc, out = run(["python3", "tools/portable/unitcheck.py"] + rest)
        m = re.search(r"(\d+) units checked, (\d+) differ or fail", out)
        if rc or not m or m.group(2) != "0" or int(m.group(1)) == 0:
            return False, "unitcheck: " + tail(out)
    if reg:
        rc, out = run(["python3", "tools/portable/regcheck.py"] + reg)
        m = re.search(r"(\d+) regional objects compared, (\d+) differ or fail", out)
        if rc or not m or m.group(2) != "0" or int(m.group(1)) == 0:
            return False, "regcheck: " + tail(out)
    return True, ""


def gcc_check(files, version=None):
    rc, out = run(["tools/portable/gccone.sh"] + (["--version", version] if version else []) + files)
    if rc or re.search(r"^FAIL ", out, re.M) or len(re.findall(r"^OK ", out, re.M)) < len(files):
        return False, "gccone: " + out[:200]
    return True, ""


def extras(f, tu0):
    """The checks that are per file: whole-file compile of an fzgx-block TU (a TU that did not compile before
    is judged by its block units alone), the other regions' GCC build of a file that selects on the version."""
    if tu0 is not None and tu0[0] == 0 and tu_state(f) != tu0:
        return False, "tu-check: the whole-file object changed"
    if not is_regional(f) and re.search(rb"VERSION_GFZ|BUILD_VERSION", (ROOT / f).read_bytes()):
        for v in ("GFZP01", "GFZJ01"):
            ok, why = gcc_check([f], v)
            if not ok:
                return False, v + " " + why
    return True, ""


def check_one(f, tu0):
    ok, why = unit_check([f])
    if ok:
        ok, why = gcc_check([f])
    return (ok, why) if not ok else extras(f, tu0)


# A one-line comment that only labels the declaration below it: `/* fn_1_2C97C */`, `/* Racer: see Racer */`,
# `/* fn_1_2E3B4: block-private types (p0b) */`.
LABEL = re.compile(rb"[ \t]*/\*\s*(?:(?=\w*[_0-9])\w+(?:\s*\(renamed\))?|\w+: (?:see\b|block-private types)[^\n]*?)\s*\*/[ \t]*")


def _orphan_labels(before, after):
    """`before` without the label comments that would be left over a blank line (or the end) by a cut."""
    if after.strip(b" \t") and not after.startswith((b"\n", b"\r\n")):
        return before
    lines = before.split(b"\n")
    last = len(lines) - 1           # the text after the final newline (empty: the cut starts a line)
    if lines[last].strip():
        return before
    i = last
    while i > 0 and LABEL.fullmatch(lines[i - 1]):
        i -= 1
    return b"\n".join(lines[:i] + [b""]) if i < last else before


BEGIN = re.compile(rb"/\* fzgx:begin (\S+) \*/")
END = re.compile(rb"/\* fzgx:end (\S+) \*/")
HEAD_C = re.compile(rb"[ \t]*/\* (\w+): block-private types \(p0b\) \*/[ \t]*")
SEE_C = re.compile(rb"[ \t]*/\* (\w+): see (\w+) \*/[ \t]*")
LOOSE_C = re.compile(rb"[ \t]*/\*\s*\w+: (?:see|block-private types)\b[^\n]*\*/[ \t]*")


def _label(line):
    """A strict label line: the head `fn: block-private types (p0b)` or `X: see X` (the same name twice)."""
    if HEAD_C.fullmatch(line):
        return True
    m = SEE_C.fullmatch(line)
    return bool(m) and m.group(1) == m.group(2)


def block_chains(src):
    """The label chains inside the fzgx blocks of `src` (bytes): rows {cls, kind, names, reason, line, lines, s, e,
    raw} where [s, e) is the byte range to cut (whole lines, the blank line the cut would double included)."""
    lines = src.split(b"\n")
    start = [0]
    for l in lines:
        start.append(start[-1] + len(l) + 1)
    rows, inside, i = [], None, 0

    def blank(k):
        return not lines[k].strip()
    while i < len(lines):
        m = BEGIN.fullmatch(lines[i].strip())
        if m:
            inside = m.group(1)
        elif END.fullmatch(lines[i].strip()):
            inside = None
        elif inside is None or not LOOSE_C.fullmatch(lines[i]):
            pass
        else:
            j = i
            while j < len(lines) and _label(lines[j]):
                j += 1
            if j == i:                      # a label with extra text or two names: information
                rows.append({"cls": "KEEP", "kind": "blockcomment", "names": [], "line": i + 1, "lines": 1,
                             "reason": "label with extra text or two different names"})
                i += 1
                continue
            see = [SEE_C.fullmatch(lines[k]).group(1).decode() for k in range(i, j) if SEE_C.fullmatch(lines[k])]
            nxt = lines[j] if j < len(lines) else b""
            end_of_block = j >= len(lines) or END.fullmatch(nxt.strip()) is not None
            idents = {x.decode() for x in IDENT.findall(nxt)}
            if blank(j) if j < len(lines) else True:
                why = None
            elif end_of_block:
                why = None
            elif nxt.lstrip().startswith((b"/*", b"//")):
                why = "followed by another comment"
            elif idents & set(see):
                why = "the next line names " + ", ".join(sorted(idents & set(see)))
            else:
                why = None
            row = {"cls": "KEEP" if why else "SAFE", "kind": "blockcomment", "names": see or ["p0b"],
                   "reason": why or "label chain over nothing", "line": i + 1, "lines": j - i}
            if not why:
                a, b = i, j                 # cut lines [a, b); b is the line after the chain
                after_blank = b < len(lines) and blank(b) and not end_of_block
                before_blank = a > 0 and (blank(a - 1) or BEGIN.fullmatch(lines[a - 1].strip()) is not None)
                if after_blank and before_blank:
                    b += 1
                elif end_of_block and a > 0 and blank(a - 1):
                    a -= 1
                row.update(raw=True, s=start[a], e=min(start[b], len(src)))
            rows.append(row)
            i = j
            continue
        i += 1
    return rows


def cut(src, rows):
    """`src` without the whole lines of `rows`; a blank line left doubled by the cut is dropped too.
    The label comments the cut leaves over nothing (a blank line, the end) go with it.
    A row with `raw` (a --block-comments chain) is the byte range [s, e), cut as is."""
    for r in sorted(rows, key=lambda r: -r["s"]):
        if r.get("raw"):
            src = src[:r["s"]] + src[r["e"]:]
            continue
        ls, le = _line_start(src, r.get("cs", r["s"])), min(_line_end(src, r["e"]) + 1, len(src))
        before, after = _orphan_labels(src[:ls], src[le:]), src[le:]
        if before.endswith(b"\n\n") and after.startswith(b"\n"):
            after = after[1:]
        src = before + after
    return src


def dirty(f, own=()):
    """Modified in the working tree. A file of `--own` (written by an earlier pass of this tool) counts as clean
    while `git diff` shows nothing but deleted lines (and blank ones) against HEAD."""
    if not subprocess.run(["git", "status", "--short", "--", f], capture_output=True, text=True).stdout.strip():
        return False
    if f not in own:
        return True
    d = subprocess.run(["git", "diff", "-U0", "--", f], capture_output=True, text=True).stdout.splitlines()
    return any(l.startswith("+") and not l.startswith("+++") and l[1:].strip() for l in d)


def restore(path, mine, orig):
    """Put the original text back, unless somebody else wrote the file since."""
    if path.read_bytes() == mine:
        path.write_bytes(orig)
        return True
    return False


def fix_single(f, rows, orig, tu0, log):
    path = ROOT / f
    st = {"applied": [], "disk": orig, "stop": False, "failed": []}

    def attempt(rs):
        if path.read_bytes() != st["disk"]:
            st["stop"] = True
            return log("abort", f, "file changed by someone else")
        text = cut(orig, st["applied"] + rs)
        path.write_bytes(text)
        good, w = check_one(f, tu0)
        if good:
            st["applied"] += rs
            st["disk"] = text
            return True
        restore(path, text, st["disk"])
        return w

    def go(rs, first=False):
        if st["stop"]:
            return
        r = attempt(rs)
        if r is True or st["stop"]:
            return
        if first:
            good, w = check_one(f, tu0)          # the unmodified text itself
            if not good:
                st["stop"] = True
                return log("skip", f, "the unmodified text fails the checks: " + w)
        if len(rs) == 1:
            st["failed"].append((rs[0], r))
            return
        h = len(rs) // 2
        go(rs[:h])
        go(rs[h:])
    go(rows, True)
    # A bisection halves the list blindly: a typedef whose only user (another dead group) sits in the other
    # half fails alone and is restored although the pair is removable. Retry the restored groups while that
    # makes progress; what still fails is the real culprit.
    while st["failed"] and not st["stop"]:
        retry, st["failed"], n = [r for r, _ in st["failed"]], [], len(st["applied"])
        go(retry)
        if len(st["applied"]) == n:
            break
    for r, why in st["failed"]:
        log("restored", f, f"{' '.join(r['names'])}: {why}")
    if st["applied"]:
        log("fixed", f, f"{len(st['applied'])} of {len(rows)} groups")
    return st["applied"]


def fix_all(per, backup, skip, frags, log, own=(), chunk=25):
    units = [u for u in json.loads((ROOT / "config/GFZE01/units.json").read_text())]
    owned = set(json.loads((ROOT / "state/dataimports/hand_owned.json").read_text()).get("sources", []))
    backup.mkdir(parents=True, exist_ok=True)
    todo = []
    for r in per:
        f = r["file"]
        safe = [x for x in r["rows"] if x["cls"] == "SAFE"]
        if not safe:
            continue
        if any(s in f for s in skip):
            log("skip", f, "--skip")
        elif "/data/" in f and f.removeprefix("src/") not in owned:
            log("skip", f, "data unit not in hand_owned.json (lint D1)")
        elif not has_unit(f, units, frags):
            log("skip", f, "no GFZE01 MWCC unit (regional file: no PAL/JP fragment): the object cannot be proven")
        else:
            todo.append((f, safe))
    for i in range(0, len(todo), chunk):
        state, retry = {}, []
        for f, rows in todo[i:i + chunk]:
            path = ROOT / f
            if dirty(f, own):
                log("skip", f, "modified in the working tree")
                continue
            orig = path.read_bytes()
            (backup / f.replace("/", "__")).write_bytes(orig)
            tu0 = tu_state(f)
            text = cut(orig, rows)
            path.write_bytes(text)
            state[f] = (orig, text, rows, tu0)
        if not state:
            continue
        files = list(state)
        ok, why = unit_check(files)
        if ok:
            ok, why = gcc_check(files)
        for f, (orig, text, rows, tu0) in state.items():
            if ok:
                good, w = extras(f, tu0)
                if good:
                    log("fixed", f, f"{len(rows)} groups (batch)")
                    continue
            if not restore(ROOT / f, text, orig):
                log("abort", f, "file changed by someone else")
                continue
            retry.append((f, rows, orig, tu0))
        for f, rows, orig, tu0 in retry:
            if dirty(f, own):
                log("skip", f, "modified in the working tree")
                continue
            fix_single(f, rows, orig, tu0, log)


def block_main(a):
    if a.files:
        files = sorted(set(a.files))
    else:
        files = sorted(str(p.relative_to(ROOT)) for d in ("src/rel", "src/dol") for p in (ROOT / d).rglob("*.c"))
        if a.only:
            files = [f for f in files if a.only in f]
    per, tot = [], {"SAFE": 0, "KEEP": 0}
    for f in files:
        rows = block_chains((ROOT / f).read_bytes())
        if not rows:
            continue
        per.append({"file": f, "rows": rows})
        n = {k: sum(r["lines"] for r in rows if r["cls"] == k) for k in tot}
        for k in tot:
            tot[k] += n[k]
        print(f"{f}: {n['SAFE']} SAFE lines, {n['KEEP']} KEEP lines")
        if a.show:
            for r in rows:
                print(f'  {r["cls"]:5} {f}:{r["line"]} {r["lines"]} line(s) {" ".join(r["names"])}: {r["reason"]}')
    if a.json:
        Path(a.json).write_text(json.dumps([{"tool": "deadcopy", "class": r["cls"], "kind": r["kind"], "file": p["file"],
                                             "names": r["names"], "reason": r["reason"], "lines": r["lines"]}
                                            for p in per for r in p["rows"]], indent=1))
    print(f"deadcopy_audit --block-comments: {tot['SAFE']} SAFE lines, {tot['KEEP']} KEEP lines, "
          f"{len(per)} of {len(files)} files")
    if not a.fix:
        return 0
    frags = json.loads((ROOT / "config/GFZE01/regional_fragments.json").read_text())

    def log(kind, f, msg):
        print(f"{kind.upper():9} {f}: {msg}", flush=True)
    for p in per:
        p["rows"] = [r for r in p["rows"] if r["cls"] == "SAFE"]
    fix_all(per, Path(a.backup_dir), a.skip, frags, log, set(Path(a.own).read_text().split()) if a.own else ())
    return 0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("files", nargs="*")
    ap.add_argument("--only")
    ap.add_argument("--jobs")
    ap.add_argument("--json")
    ap.add_argument("--md")
    ap.add_argument("--show", action="store_true")
    ap.add_argument("--keep-used", action="store_true", help="also list the referenced (KEEP) groups")
    ap.add_argument("--fix", action="store_true")
    ap.add_argument("--backup-dir")
    ap.add_argument("--no-header", action="store_true")
    ap.add_argument("--no-scan-cache", action="store_true")
    ap.add_argument("--own", help="file listing files an earlier --fix pass edited: a second pass may edit them again")
    ap.add_argument("--skip", action="append", default=[], help="substring of a file to leave alone under --fix")
    ap.add_argument("--block-comments", action="store_true",
                    help="dead label comments inside the fzgx blocks (see the docstring) instead of the declaration groups")
    ap.add_argument("--dry-run", action="store_true", help="report only (the default without --fix)")
    a = ap.parse_args()
    if a.fix and not a.backup_dir:
        sys.exit("--fix needs --backup-dir")
    if a.dry_run and a.fix:
        sys.exit("--dry-run and --fix exclude each other")
    if a.block_comments:
        return block_main(a)
    files = sorted(set(a.files)) if a.files else source_files(sys.argv[1:], data=True)
    files = [f for f in files if (ROOT / f).exists()]
    # the scan cache is keyed by the command line: keep only what changes the result (not --fix, --json, --show...)
    sys.argv = [sys.argv[0]] + (["--jobs", a.jobs] if a.jobs else []) + (["--no-header"] if a.no_header else [])
    per = [{"file": f, **r} for f, r in zip(files, scan(files, per_file, cache=True))]
    rows = [{"cls": x["cls"], "kind": x["kind"], "file": r["file"], "names": x["names"], "reason": x["reason"],
             "line": x["line"]} for r in per for x in r["rows"]]
    if not a.no_header and not a.files:
        rows += header_rows(per)
    used = lambda r: r["cls"] == "KEEP" and r["reason"].endswith(" used")    # noqa: E731
    count = {k: sum(1 for r in rows if r["cls"] == k and not used(r)) for k in ("SAFE", "KEEP", "HEADER")}
    shown = sorted((r for r in rows if a.keep_used or not used(r)), key=lambda r: (r["cls"], r["file"], r["line"]))
    if a.json:
        out = [{"tool": "deadcopy", "class": r["cls"], "kind": r["kind"], "file": r["file"], "names": r["names"],
                "reason": r["reason"]} for r in shown]
        Path(a.json).write_text(json.dumps(out, indent=1))
    if a.md:
        with open(a.md, "w") as fh:
            fh.write("| rank | file:line | kind | names | reason |\n|---|---|---|---|---|\n")
            for r in shown:
                fh.write(f'| {r["cls"]} | {r["file"]}:{r["line"]} | {r["kind"]} | `{" ".join(r["names"])}` | {r["reason"]} |\n')
    if a.show:
        for r in shown:
            print(f'{r["cls"]:6} {r["file"]}:{r["line"]} [{r["kind"]}] {" ".join(r["names"])}: {r["reason"]}')
    print(f"deadcopy_audit: {count['SAFE']} SAFE, {count['KEEP']} KEEP (not-removable), {count['HEADER']} HEADER; "
          f"{sum(1 for r in rows if used(r))} groups referenced, {len(files)} files")
    if not a.fix:
        return 0
    frags = json.loads((ROOT / "config/GFZE01/regional_fragments.json").read_text())

    def log(kind, f, msg):
        print(f"{kind.upper():9} {f}: {msg}", flush=True)
    fix_all(per, Path(a.backup_dir), a.skip, frags, log,
            set(Path(a.own).read_text().split()) if a.own else ())
    return 0


if __name__ == "__main__":
    sys.exit(main())
