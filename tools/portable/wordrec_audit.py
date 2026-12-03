#!/usr/bin/env python3
"""Word arrays read as records that mix pointers and scalars (the M-119 class).

A data unit sometimes stores a table of records as a flat array of 32-bit words: `void *t[45] = {0, name,
bytes, 0, ...}` or `u32 t[27] = {...}`, one array element per retail word. MWCC on the 32-bit GameCube reads
it through a record type (`Part92554 { u16; u16; char *; u8 *; f32 x3; Vec3; }`, 0x24 bytes) and everything
lines up. On the 64-bit port the record widens (0x30: its pointers are 8 bytes) while the array keeps its own
element size (a `void *` element is 8 bytes, a `u32` element 4), so record k no longer starts at the words
the data put there: the second record's name is NULL and `strcmp` faults (M-119, console crash after the cup
screen). The same happens when the records are reached through a table of pointers to such arrays.

The script is a fast textual scan (no libclang; ~10 s over the tree):

1. Record types: every `struct` in `src/` and `include/` whose members are all of known size is laid out
   twice, retail (pointer = 4, `uptr`/`sptr`/`long` = 4) and host (8). A record is a candidate when it has a
   pointer-sized member and its retail and host layouts differ (size or some member offset).
2. Word arrays: every definition with an initialiser at file scope whose elements are `void *`, `u32`, `s32`,
   `uptr`, `sptr`, `f32`, `int`, `u16`, `s16` or bytes. A table of pointers to other word arrays is recorded
   with its targets.
3. Readers (code under `#ifdef __MWERKS__` is skipped):
   - R-cast    a cast to `Rec *` applied to the array, `&array[k]`, `array + k` or an element `table[i]`;
   - R-assign  `lhs = table[i]` where `lhs` is a member declared `Rec *name` (any struct) or a variable
               declared `Rec *name` in the same file (this is the fn_1_95238 -> `car->unk_BC[k] = ...` path);
   - R-call    a call that passes the array (or `&array[k]`, `table[i]`) where the callee's prototype or
               definition takes `Rec *`;
   - R-store   a table typed `Rec *name[] = {array, ...}` that points at a word array.
   A table typed `Rec name[]` (the fix) is not a word array and is never reported.
4. Severity: `high` when the record differs retail/host and the array is a pointer table or a word array
   whose element count fits whole retail records; `info` otherwise (the byte length is not a multiple of
   the retail record size: probably a view of one record or a header).

False positives: a record read only through its leading scalar members (identical offsets in both layouts),
a view the host fills itself before use, arrays under `#if FZGX_RETAIL_LAYOUT`. Each is visible on the
reported line (`rec`, retail and host sizes are printed).

Validation: `--rev 6525142a --only lbl_1_data_26728` reports `rob.c` `fn_1_95238` (`car->unk_BC[k] =
lbl_1_data_26728[idx]`, record `Part92554`, 0x24 vs 0x30) and the part tables it points at.

Usage (decomp root):
  python3 tools/portable/wordrec_audit.py [--only SUBSTR] [--rev REV] [--all] [--json OUT] [--md OUT]
  --only SUBSTR   report arrays, records or files whose name contains SUBSTR
  --rev REV       read the sources from a git revision instead of the working tree
  --all           also print `info` rows
  --json/--md     write the findings
Exit status: 0 (findings are a report, not a failure).
"""
import json
import re
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from blobword_audit import read_tree, matching_brace, live_lines, enclosing_function, brace_depths  # noqa: E402

# name -> (retail size, host size) ; alignment equals size except where noted
SCALARS = {}
for _n in ("u8 s8 char bool vu8 unsigned_char").split():
    SCALARS[_n] = (1, 1)
for _n in ("u16 s16 short vu16 wchar_t").split():
    SCALARS[_n] = (2, 2)
for _n in ("u32 s32 int f32 float vu32 vs32 vf32 OSTick GXColor_u32 BOOL size_t unsigned").split():
    SCALARS[_n] = (4, 4)
for _n in ("u64 s64 f64 double vu64 vf64").split():
    SCALARS[_n] = (8, 8)
for _n in ("uptr sptr long").split():
    SCALARS[_n] = (4, 8)
SCALARS["Vec3"] = None  # laid out as 3 f32 below
SCALAR_WORD = {"u32", "s32", "uptr", "sptr", "f32", "int", "u16", "s16", "u8", "s8", "char", "unsigned", "float"}
KNOWN = {"Vec3": [("f32", 3)], "Vec": [("f32", 3)], "Mtx": [("f32", 12)], "Mtx44": [("f32", 16)],
         "Quaternion": [("f32", 4)], "Point3d": [("f32", 3)]}

COMMENT_RE = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)


def strip_comments(text):
    return COMMENT_RE.sub(lambda m: re.sub(r"[^\n]", " ", m.group(0)), text)


STRING_RE = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])+\'')


def depth_map(text):
    """brace_depths over a copy of `text` whose comments, strings and character constants are blanked, so
    the braces inside them do not count."""
    t = strip_comments(text)
    t = STRING_RE.sub(lambda m: " " * len(m.group(0)), t)
    return brace_depths(t)


def split_top(s, sep=","):
    out, depth, cur = [], 0, ""
    for c in s:
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
        if c == sep and depth == 0:
            out.append(cur)
            cur = ""
        else:
            cur += c
    if cur.strip():
        out.append(cur)
    return out


def parse_members(body):
    """[(type_words, is_pointer, name, count)] or None when a member is not understood."""
    members = []
    body = re.sub(r"^\s*#.*$", "", body, flags=re.M)
    for decl in split_top(body, ";"):
        decl = decl.strip()
        if not decl:
            continue
        if "{" in decl or ":" in decl or "union" in decl:
            return None
        m = re.match(r"((?:const\s+|volatile\s+|struct\s+|unsigned\s+|signed\s+)*[A-Za-z_]\w*)\s*(.*)$", decl, re.S)
        if not m:
            return None
        ty = re.sub(r"\b(const|volatile|struct|signed)\b", "", m.group(1)).split()
        base = "_".join(ty) if len(ty) > 1 else (ty[0] if ty else "")
        if base.startswith("unsigned_"):
            base = {"unsigned_char": "u8", "unsigned_short": "u16", "unsigned_int": "u32",
                    "unsigned_long": "uptr"}.get(base, "u32")
        if base == "unsigned":
            base = "u32"
        for d in split_top(m.group(2)):
            d = d.strip()
            fp = re.match(r"\(\s*\*\s*(\w+)\s*\)", d)
            if fp:
                members.append((base, True, fp.group(1), 1))
                continue
            dm = re.match(r"(\*+)?\s*(?:const\s+)?(\w+)\s*((?:\[[^\]]*\]\s*)*)$", d)
            if not dm:
                return None
            count = 1
            for dim in re.findall(r"\[([^\]]*)\]", dm.group(3)):
                dim = dim.strip()
                if not re.fullmatch(r"0[xX][0-9A-Fa-f]+|\d+", dim):
                    return None
                count *= int(dim, 0)
            members.append((base, bool(dm.group(1)), dm.group(2), count))
    return members


def collect_structs(files):
    structs, tags = {}, {}
    pat = re.compile(r"\b(?:typedef\s+)?struct\s*(\w+)?\s*\{")
    for path, text in files.items():
        text = strip_comments(text)
        for m in pat.finditer(text):
            end = matching_brace(text, m.end() - 1)
            if end < 0:
                continue
            tail = re.match(r"\s*(?:\*?\s*(\w+)\s*)?[;,\[]", text[end + 1:end + 80])
            name = tail.group(1) if tail and tail.group(1) else None
            body = text[m.end():end]
            names = [n for n in (name, m.group(1)) if n]
            if not names:
                continue
            ent = dict(body=body, file=path, line=text.count("\n", 0, m.start()) + 1, tag=m.group(1))
            for n in names:
                structs.setdefault(n, ent)
    for n, ent in structs.items():
        ent["members"] = parse_members(ent["body"])
    return structs


def layout(structs, name, host, stack=()):
    """(size, align, offsets) of struct `name`, or None."""
    ent = structs.get(name)
    if not ent or ent["members"] is None or name in stack:
        return None
    off, al, offs = 0, 1, []
    for base, ptr, mname, count in ent["members"]:
        if ptr:
            sz = a = 8 if host else 4
        elif base in SCALARS and SCALARS[base]:
            sz = a = SCALARS[base][1 if host else 0]
            if sz == 8 and not host:
                a = 8
        elif base in KNOWN:
            sz, a = 4, 4
            sz = 4 * sum(c for _, c in KNOWN[base])
        else:
            sub = layout(structs, base, host, stack + (name,))
            if not sub:
                return None
            sz, a = sub[0], sub[1]
        off = (off + a - 1) // a * a
        offs.append((mname, off))
        off += sz * count
        al = max(al, a)
    return (off + al - 1) // al * al, al, offs


def record_types(structs):
    recs = {}
    for name, ent in structs.items():
        if name in KNOWN or ent["members"] is None or not any(p or b in ("uptr", "sptr", "long") for b, p, _, _ in ent["members"]):
            continue
        r, h = layout(structs, name, False), layout(structs, name, True)
        if r and h and (r[0] != h[0] or r[2] != h[2]):
            recs[name] = dict(retail=r[0], host=h[0], file=ent["file"], line=ent["line"])
    return recs


ARR_TYPES = r"(?:void\s*\*|u8|s8|char|u16|s16|u32|s32|f32|int|unsigned\s+int|uptr|sptr)"
ARR_RE = re.compile(r"^(static\s+)?(?:const\s+)?(" + ARR_TYPES + r")\s*(\w+)\s*\[([^\]]*)\]\s*=\s*\{", re.M)
ELEM = {"void *": (4, 8), "void*": (4, 8), "uptr": (4, 8), "sptr": (4, 8), "u8": (1, 1), "s8": (1, 1), "char": (1, 1),
        "u16": (2, 2), "s16": (2, 2)}


def collect_arrays(files):
    arrs = {}
    for path, text in files.items():
        if not path.endswith(".c"):
            continue
        depth_at = depth_map(text)
        for m in ARR_RE.finditer(text):
            if depth_at(m.start()) != 0:
                continue  # a local array, not an object other files reach
            end = matching_brace(text, m.end() - 1)
            if end < 0:
                continue
            init = text[m.end():end]
            if '"' in init:
                continue
            ty = re.sub(r"\s+", " ", m.group(2)).replace("void *", "void *")
            ty = "void *" if ty.startswith("void") else ty
            elems = [e.strip() for e in split_top(init) if e.strip()]
            retail_el = ELEM.get(ty, (4, 4))[0]
            host_el = ELEM.get(ty, (4, 4))[1]
            try:
                n = int(m.group(4), 0) if m.group(4).strip() else len(elems)
            except ValueError:
                n = len(elems)
            arrs[m.group(3)] = dict(name=m.group(3), file=path, line=text.count("\n", 0, m.start()) + 1,
                                    static=bool(m.group(1)), type=ty, n=n, elems=elems,
                                    retail_bytes=n * retail_el, host_el=host_el, retail_el=retail_el)
    names = set(arrs)
    for a in arrs.values():
        syms = [re.sub(r"^\(.*?\)\s*|^&", "", e) for e in a["elems"]]
        tg = [s for s in syms if s in names]
        a["targets"] = tg if a["type"] == "void *" and len(tg) * 2 >= len(syms) and tg else []
    return arrs


def member_decls(structs, recs):
    """member name -> set of record names declared as `Rec *name` somewhere."""
    out = defaultdict(set)
    for ent in structs.values():
        for base, ptr, mname, _ in ent["members"] or []:
            if ptr and base in recs:
                out[mname].add(base)
    return out


def arg_list(text, open_idx):
    depth, i, n = 0, open_idx, len(text)
    while i < n:
        if text[i] == "(":
            depth += 1
        elif text[i] == ")":
            depth -= 1
            if depth == 0:
                return text[open_idx + 1:i]
        i += 1
    return None


def prototypes(files, recs):
    """function name -> {param index: record} for parameters typed `Rec *`."""
    out = defaultdict(dict)
    pat = re.compile(r"^[A-Za-z_][\w\s\*]*?\b(\w+)\s*\(([^()]*)\)\s*[;{]", re.M)
    for path, text in files.items():
        for m in pat.finditer(text):
            if m.group(1) in ("if", "while", "for", "switch", "return"):
                continue
            for k, p in enumerate(split_top(m.group(2))):
                pm = re.match(r"\s*(?:const\s+)?(?:struct\s+)?(\w+)\s*\*\s*\w*\s*$", p)
                if pm and pm.group(1) in recs:
                    out[m.group(1)][k] = pm.group(1)
    return out


def scan(files, arrs, recs, structs, only):
    names = sorted(arrs, key=len, reverse=True)
    if not names or not recs:
        return []
    nameset = set(names)
    callee = prototypes(files, recs)
    members = member_decls(structs, recs)
    findings = []
    rec_use = re.compile(r"\b(\w+)\s*\*\s*(\w+)\b")
    ident = re.compile(r"[A-Za-z_]\w*")

    def add(path, no, lines, a, rec, check, text):
        fits = a["retail_bytes"] % recs[rec]["retail"] == 0
        findings.append(dict(check=check, file=path, line=no, func=enclosing_function(lines, no - 1),
                             array=a["name"], defined=f"{a['file']}:{a['line']}", rec=rec,
                             retail=recs[rec]["retail"], host=recs[rec]["host"],
                             sev="high" if (a["targets"] or fits) else "info", table=bool(a["targets"]), targets=len(a["targets"]),
                             text=text.strip()[:200]))

    for path, text in files.items():
        if not (set(ident.findall(text)) & nameset):
            continue
        lines = text.split("\n")
        file_vars = {}
        for vm in rec_use.finditer(text):
            if vm.group(1) in recs:
                file_vars.setdefault(vm.group(2), vm.group(1))
        for no, line in live_lines(text):
            hit = [n for n in set(ident.findall(line)) if n in nameset]
            if not hit:
                continue
            callees = [f for f in callee if f in line]
            for name in hit:
                a = arrs[name]
                if a["static"] and a["file"] != path:
                    continue
                en = re.escape(name)
                for m in re.finditer(r"\(\s*(?:const\s+)?(?:struct\s+)?(\w+)\s*\*\s*\)\s*([^;,=]{0,40}?)\b" + en + r"\b", line):
                    if m.group(1) not in recs:
                        continue
                    add(path, no, lines, a, m.group(1), "R-cast", line)
                assigns = re.finditer(r"([\w\.\->\[\]\s\*]*?)\s*=\s*" + en + r"\s*\[", line) \
                    if a["type"] == "void *" else ()
                for m in assigns:
                    lhs = m.group(1).strip()
                    lm = re.search(r"(\w+)\s*(?:\[[^\]]*\]\s*)*$", lhs)
                    if not lm:
                        continue
                    var = lm.group(1)
                    decl = re.match(r"^(?:const\s+)?(?:struct\s+)?(\w+)\s*\*", lhs)
                    rec = decl.group(1) if decl and decl.group(1) in recs else None
                    if not rec and re.search(r"(->|\.)\s*" + re.escape(var) + r"\s*(?:\[[^\]]*\]\s*)*$", lhs):
                        cands = members.get(var, set())
                        rec = sorted(cands)[0] if cands else None
                    elif not rec and "->" not in lhs and "." not in lhs:
                        rec = file_vars.get(var)
                    if rec and not re.search(r"\(\s*(?:u8|char|void)\s*\*\s*\)\s*$", lhs):
                        add(path, no, lines, a, rec, "R-assign", line)
                for fname in callees:
                    params = callee[fname]
                    for cm in re.finditer(r"\b" + re.escape(fname) + r"\s*\(", line):
                        args = arg_list(line, cm.end() - 1)
                        if args is None:
                            continue
                        for k, arg in enumerate(split_top(args)):
                            am = re.match(r"\s*(?:\(\s*[\w\s\*]+\)\s*)?&?\s*" + en + r"\b", arg)
                            if am and k in params and not re.search(r"\(\s*(?:u8|char|void)\s*\*", arg):
                                add(path, no, lines, a, params[k], "R-call", line)
        for tm in re.finditer(r"^(?:static\s+)?(?:const\s+)?(\w+)\s*\*\s*(\w+)\s*\[[^\]]*\]\s*=\s*\{",
                              text, re.M):
            if tm.group(1) not in recs:
                continue
            end = matching_brace(text, tm.end() - 1)
            for e in (x.strip() for x in split_top(text[tm.end():end])):
                if e in arrs:
                    no = text.count("\n", 0, tm.start()) + 1
                    add(path, no, lines, arrs[e], tm.group(1), "R-store", text[tm.start():tm.end()] + " ... " + e)
                    break
    seen, out = set(), []
    for f in findings:
        key = (f["check"], f["file"], f["line"], f["array"])
        if key not in seen:
            seen.add(key)
            out.append(f)
    return out


def main(argv):
    if "-h" in argv or "--help" in argv:
        print(__doc__)
        return 0

    def opt(name):
        return argv[argv.index(name) + 1] if name in argv else None

    only, rev = opt("--only"), opt("--rev")
    files = read_tree(rev)
    structs = collect_structs(files)
    recs = record_types(structs)
    arrs = collect_arrays(files)
    findings = scan(files, arrs, recs, structs, only)
    if only:
        findings = [f for f in findings if only in f["array"] or only in f["file"] or only in f["rec"]]
    findings.sort(key=lambda f: (f["sev"] != "high", f["file"], f["line"]))
    shown = [f for f in findings if "--all" in argv or f["sev"] != "info"]
    for f in shown:
        where = f"{f['file']}:{f['line']}" + (f" {f['func']}" if f.get("func") else "")
        kind = f"pointer table, {f['targets']} targets" if f["table"] else "word array"
        print(f"[{f['sev'].upper()}] {f['check']} {where}: {f['array']} ({kind}, defined {f['defined']}) "
              f"as {f['rec']} retail 0x{f['retail']:X} host 0x{f['host']:X}")
        print(f"    {f['text'][:160]}")
    counts = defaultdict(int)
    for f in findings:
        counts[(f["check"], f["sev"])] += 1
    print(f"{len(recs)} pointer-bearing record types, {len(arrs)} word arrays, {len(findings)} finding(s): " +
          ", ".join(f"{c} {s} {n}" for (c, s), n in sorted(counts.items())))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(findings, indent=1))
    if opt("--md"):
        md = ["| sev | check | where | array | record (retail/host) | defined |", "|---|---|---|---|---|---|"]
        md += [f"| {f['sev']} | {f['check']} | {f['file']}:{f['line']} {f.get('func') or ''} | `{f['array']}` | "
               f"{f['rec']} 0x{f['retail']:X}/0x{f['host']:X} | {f['defined']} |" for f in findings]
        Path(opt("--md")).write_text("\n".join(md) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
