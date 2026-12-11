#!/usr/bin/env python3
"""Byte-initialised objects read as wider values (the M-117 / M-118 class).

Data units and data imports store some objects as `u8` arrays (or structs with `u8 pad_*` leaves) initialised
in disc byte order. MWCC on the big-endian GameCube reads such bytes as words and gets the retail value; the
port's little-endian host reads the same bytes byte-swapped (0x94 -> 0x94000000). Two crashes came from this:
M-117 (load.c read `lbl_1_data_67F0`, `{u32 unk_0; u32 unk_4; u8 pad_8[0x4A8];}`, as s32 words) and M-118
(sel_static_disp.c read `const u8 lbl_1_rodata_85AC[60]` as `((u32 *)lbl_1_rodata_85AC)[i]`).

The script is a fast textual scan (no libclang; ~10 s over the tree):

1. Objects: every definition in `src/` with an initialiser that holds byte values, either a plain
   `u8`/`s8`/`char`/`unsigned char`/`signed char` array of numbers (string literals are skipped) or any other
   object whose initialiser contains a brace list of `0x..U` byte constants (a generated `pad_*` leaf). All-zero
   byte data is ignored: zeros read the same in either byte order.
2. Readers, in every `src/` and `include/` file (code under `#ifdef __MWERKS__` / `#if defined(__MWERKS__)` /
   the `#if` branch of `#ifndef __MWERKS__ ... #else` is skipped, since only MWCC compiles it):
   - W-cast     a cast to a pointer to a wider scalar type (16/32/64-bit integers, f32/f64, `Vec`, arrays of them)
                applied to the object, `&object`, `object + k`, `&object.member` or `(u8 *)object + k` within
                the same expression;
   - W-extern   an `extern` declaration of the object with a wider element type (the TU then reads words
                natively whatever its code looks like).
   A line whose reading expression goes through `FZGX_BE*`, `GCMF_*`, `__builtin_bswap*` or a `*_swap` helper
   is not reported.
3. W-float (object side, r660): a `u8`/`s8`/`char` array whose aligned 4-byte groups, read big-endian, decode as plausible
   floats (finite, 1e-5..1e7 or zero; at least 3 non-zero groups, 80% of them plausible, not text) and whose definition the host
   compiles. The reader needs no cast the audit can see: a pointer table (`{lbl_x, ...}`, `(uptr)lbl_x`), a `void *`/`const u8 *`
   argument, a plain pointer variable or a struct cast later read as `f32` all read the bytes natively, the enemy_ctrl.c
   `lbl_1_rodata_579C` shape (a `u8` table of big-endian floats read through `f32 *`: wrong on a little-endian host). One row per
   object (`fn` = the object): `med` when some reference outside its own definition is not written through FZGX_BE*/GCMF_*/
   `*_to_host`/`*TO_HOST*` (the row lists them; the reader is still to be proved), `low` when every reference is, `low` too when
   nothing references it (a pool the MWCC code reads as literals). Not reported: a `char` array (a string: the Shift-JIS format
   primers of camera_c.c decode as plausible floats) and a definition under `#ifdef __MWERKS__` (the host never compiles it).
   D-blob (r780, byteorder_audit.py, not this script): the reader that W-cast cannot see because the cast is not in the
   expression: the table held in a pointer variable (local, global, record member), put in a pointer table (`{lbl_x, ...}`,
   `(uptr)lbl_x`), passed as `const void *` to a function that reads it wider, returned, or cast to a record with f32 members.
   `tools/portable/byteshapes_fixture.c` has one positive per shape and the negatives; `byteshapes_check.py` runs both audits on it.
4. Severity: `high` when some aligned group of the object's bytes changes value when byte-swapped (a W-cast or
   W-extern then reads a wrong value on the host), `info` when every aligned group is a palindrome (00 00 00 00,
   FF FF FF FF: same value either way), so the read is correct by accident.

False positives: a cast whose value is only copied byte for byte (`memcpy`-like loops writing to another byte
buffer of the same order), a reader that converts after the read in a later statement, objects whose bytes the
host converts in place at start-up. Each is easy to see on the reported line.

Validation: `--rev 9623a099~1 --only lbl_1_data_67F0` reports load.c `fn_1_479F0`/`fn_1_47A60` (M-117);
`--rev fc6b07e5 --only lbl_1_rodata_85AC` reports sel_static_disp.c `fn_1_140EE8` (M-118).

Usage (decomp root):
  python3 tools/portable/blobword_audit.py [--only SUBSTR] [--rev REV] [--all] [--json OUT] [--md OUT]
  --only SUBSTR   report objects or files whose name contains SUBSTR
  --rev REV       read the sources from a git revision instead of the working tree
  --files F.c ... scan exactly these files (the fixture tools/portable/byteshapes_fixture.c); last option on the line
  --all           also print `info` rows
  --json/--md     write the findings
Exit status: 0 (findings are a report, not a failure).
"""
import json
import math
import os
import re
import struct
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]

BYTE_TYPES = r"(?:u8|s8|char|unsigned\s+char|signed\s+char)"
WIDE_TYPES = (r"(?:u16|s16|u32|s32|u64|s64|f32|f64|uptr|sptr|int|unsigned(?:\s+int)?|short|unsigned\s+short|"
              r"long|unsigned\s+long|float|double|Vec|Vec3|Mtx|BOOL|vu16|vu32)")
CAST_RE = re.compile(r"\(\s*(?:const\s+)?(?:volatile\s+)?(" + WIDE_TYPES + r")\s*(?:const\s*)?(?:\*|\(\s*\*\s*\)\s*\[)")
DEF_RE = re.compile(
    r"^[^\n;{}]*?\b(" + r"[A-Za-z_][\w\s\*]*?" + r")\s+\b([A-Za-z_]\w*)\s*(\[[^\]=;]*\])?\s*"
    r"(?:__attribute__\s*\(\(.*?\)\)\s*)?=\s*\{", re.M)
BYTE_DEF_RE = re.compile(r"\b" + BYTE_TYPES + r"\s+([A-Za-z_]\w*)\s*\[")
NUM_RE = re.compile(r"\b(0[xX][0-9a-fA-F]+|\d+)[uUlL]*\b")
BYTE_LIST_RE = re.compile(r"\{\s*(?:0x[0-9A-Fa-f]{1,2}U\s*,\s*){3,}")
EXTERN_RE = re.compile(r"\bextern\s+(?:const\s+)?(?:volatile\s+)?(" + WIDE_TYPES + r")\s+([A-Za-z_]\w*)\s*\[")
SAFE_RE = re.compile(r"FZGX_BE|GCMF_|__builtin_bswap|_swap\b|bswap")
SKIP_DIRS = ("build", ".fzgx", "third_party", "orig")


def read_tree(rev, only_files=None):
    files = {}
    if only_files:
        for f in only_files:
            p = Path(f).resolve()
            files[str(p.relative_to(ROOT)) if p.is_relative_to(ROOT) else str(p)] = p.read_text("utf-8", "replace")
    elif rev:
        out = subprocess.run(["git", "ls-tree", "-r", "--name-only", rev, "--", "src", "include"],
                             cwd=ROOT, capture_output=True, text=True, check=True).stdout.split()
        paths = [p for p in out if p.endswith((".c", ".h"))]
        for p in paths:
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


def matching_brace(text, i):
    depth = 0
    n = len(text)
    while i < n:
        c = text[i]
        if c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                return i
        elif c in "\"'":
            q = c
            i += 1
            while i < n and text[i] != q:
                i += 2 if text[i] == "\\" else 1
        i += 1
    return -1


def byte_values(init):
    """Numbers of the byte-valued parts of an initialiser: the whole list for a byte array, the
    `{0x..U, ...}` sub-lists for a struct."""
    return [int(v, 0) & 0xFF for v in NUM_RE.findall(init)]


def swap_changes(vals, width=4):
    for k in range(0, len(vals) - width + 1, width):
        g = vals[k:k + width]
        if g != g[::-1]:
            return True
    return False


def brace_depths(text):
    """Return a function giving the brace depth at a text offset (comments and strings are not stripped:
    good enough for generated data units and decomp sources)."""
    import bisect
    marks, depth, out = [], 0, []
    for i, c in enumerate(text):
        if c == "{":
            depth += 1
            marks.append(i)
            out.append(depth)
        elif c == "}":
            depth -= 1
            marks.append(i)
            out.append(depth)

    def at(pos):
        k = bisect.bisect_left(marks, pos)
        return out[k - 1] if k else 0
    return at


def visible(obj, path, text):
    """Whether `path` can name the object: its own file, or (for a non-static object) a file that declares it
    extern or names a lbl_ symbol, which is unique in the tree."""
    if path == obj["file"]:
        return True
    if obj["static"]:
        return False
    if obj["name"].startswith("lbl_"):
        return True
    return re.search(r"\bextern\b[^;]*\b" + re.escape(obj["name"]) + r"\b", text) is not None


def collect_objects(files):
    objs = {}
    for path, text in files.items():
        if not path.endswith(".c"):
            continue
        depth_at = brace_depths(text)
        for m in DEF_RE.finditer(text):
            name = m.group(2)
            head = text[m.start():m.end()]
            if "extern" in head or "(" in m.group(1):
                continue
            if depth_at(m.start()) != 0:
                continue  # a local variable, not an object other files can reach
            brace = m.end() - 1
            end = matching_brace(text, brace)
            if end < 0:
                continue
            init = text[brace:end + 1]
            if '"' in init:
                continue
            is_bytes = bool(BYTE_DEF_RE.search(head)) and m.group(3)
            if is_bytes:
                vals = byte_values(init)
                kind = "byte-array"
            else:
                lists = [init[s.start():matching_brace(init, s.start()) + 1] for s in BYTE_LIST_RE.finditer(init)]
                if not lists:
                    continue
                vals = [v for l in lists for v in byte_values(l)]
                kind = "byte-leaves"
            if not vals or not any(vals):
                continue
            line = text.count("\n", 0, m.start()) + 1
            prev = objs.get(name)
            if prev is None or (prev["kind"] != "byte-array" and kind == "byte-array"):
                objs[name] = dict(name=name, kind=kind, file=path, line=line, nonzero=sum(1 for v in vals if v),
                                  static=bool(re.search(r"\bstatic\b", head)),
                                  swap_changes=swap_changes(vals) or swap_changes(vals, 2), vals=vals,
                                  text=bool(re.search(r"\bchar\b", head)))
    return objs


def live_lines(text):
    """Yield (lineno, line) for lines a non-MWCC compiler sees (approximate: tracks __MWERKS__ conditionals)."""
    stack = []  # entries: (kind, active) where kind is 'mw' for a __MWERKS__ conditional
    for no, line in enumerate(text.split("\n"), 1):
        s = line.strip()
        if s.startswith("#"):
            d = re.sub(r"^#\s*", "", s)
            if re.match(r"if(n?def)?\b", d):
                if re.match(r"ifdef\s+__MWERKS__\b", d) or re.match(r"if\s+defined\s*\(?\s*__MWERKS__\s*\)?\s*$", d):
                    stack.append(["mw", False])
                elif re.match(r"ifndef\s+__MWERKS__\b", d) or re.match(r"if\s+!\s*defined\s*\(?\s*__MWERKS__", d):
                    stack.append(["mw", True])
                else:
                    stack.append(["other", True])
                continue
            if re.match(r"elif\b", d):
                if stack and stack[-1][0] == "mw":
                    stack[-1][1] = not stack[-1][1]
                continue
            if re.match(r"else\b", d):
                if stack and stack[-1][0] == "mw":
                    stack[-1][1] = not stack[-1][1]
                continue
            if re.match(r"endif\b", d):
                if stack:
                    stack.pop()
                continue
        if all(active for _, active in stack):
            yield no, line


def enclosing_function(text_lines, no):
    for k in range(no - 1, -1, -1):
        m = re.match(r"^(?:static\s+)?(?:inline\s+)?[A-Za-z_][\w\s\*]*?\b([A-Za-z_]\w*)\s*\([^;]*$", text_lines[k])
        if m and not text_lines[k].startswith((" ", "\t", "#")) and m.group(1) not in ("if", "while", "for", "switch"):
            return m.group(1)
        if text_lines[k].startswith("}"):
            return None
    return None


ANYCAST_RE = re.compile(r"\(\s*(?:const\s+)?(?:volatile\s+)?(?:struct\s+|unsigned\s+|signed\s+)?[A-Za-z_]\w*"
                        r"\s*(?:const\s*)?(?:\*+|\(\s*\*\s*\)\s*\[[^\]]*\])\s*\)")


def governing_cast(prefix):
    """The pointer cast closest to the end of `prefix` whose operand still reaches the end (no comma at the
    cast's level and no parenthesis closing past it in between); None when the object is not under a cast."""
    best = None
    for cm in ANYCAST_RE.finditer(prefix):
        between = prefix[cm.end():]
        depth, ok = 0, True
        for c in between:
            if c == "(":
                depth += 1
            elif c == ")":
                depth -= 1
                if depth < 0:
                    ok = False
                    break
            elif c in ",;?:=" and depth == 0:
                ok = False
                break
        if ok and len(between) < 80:
            best = cm
    return best


def local_uses(lines, no, var):
    """Lines after line `no` (1-based) up to the end of the function that read `var` (not its own updates)."""
    out = []
    use_re = re.compile(r"\b" + re.escape(var) + r"\b")
    upd_re = re.compile(r"^\s*" + re.escape(var) + r"\s*(?:[+\-]?=|\+\+|--)|^\s*(?:\+\+|--)" + re.escape(var))
    for k in range(no, len(lines)):
        s = lines[k]
        if s.startswith("}"):
            break
        if use_re.search(s) and not upd_re.search(s) and not re.search(r"\bfor\s*\(", s):
            out.append(s)
    return out


FLOAT_MIN_GROUPS = 3        # non-zero 4-byte groups a table needs before it is called a float table
FLOAT_RATIO = 0.8           # share of those groups that decode as plausible floats
FLOAT_SAFE_RE = re.compile(SAFE_RE.pattern + r"|TO_HOST|to_host|_BE_|FZGX_F32|BE_F32")


def plausible_be_float(g):
    """The 4 bytes `g` read as a big-endian IEEE single are a value a game table holds (zero, or 1e-5..1e7 in magnitude)."""
    f = struct.unpack(">f", bytes(g))[0]
    return f == 0 or (not math.isinf(f) and f == f and 1e-5 <= abs(f) <= 1e7)


def float_like(vals):
    """(non-zero groups, plausible groups) when `vals` (the bytes of a table) look like a table of big-endian floats, else None."""
    groups = [vals[k:k + 4] for k in range(0, len(vals) - 3, 4) if any(vals[k:k + 4])]
    if len(groups) < FLOAT_MIN_GROUPS:
        return None
    nz = [b for b in vals if b]
    if sum(1 for b in nz if 0x20 <= b < 0x7F) >= 0.85 * len(nz):
        return None      # text (ASCII, or the Shift-JIS lead bytes next to it)
    ok = sum(1 for g in groups if plausible_be_float(g))
    return (len(groups), ok) if ok >= FLOAT_RATIO * len(groups) else None


def float_tables(files, objs, only):
    """W-float rows (see the module docstring): one per float-looking byte table the host compiles, with its references."""
    cands = {}
    live_cache = {}
    for n, o in objs.items():
        if o["kind"] != "byte-array" or o["text"] or (only and only not in n and only not in o["file"]):
            continue      # a `char` array is a string (the SJIS format primers of camera_c.c decode as plausible floats)
        fl = float_like(o["vals"])
        if fl is None:
            continue
        live = live_cache.setdefault(o["file"], {no for no, _ in live_lines(files[o["file"]])})
        if o["line"] not in live:
            continue
        cands[n] = (o, fl)
    if not cands:
        return []
    name_re = re.compile(r"\b(" + "|".join(re.escape(n) for n in sorted(cands, key=len, reverse=True)) + r")\b")
    refs = defaultdict(list)
    for path, text in files.items():
        if not name_re.search(text):
            continue
        for no, line in live_lines(text):
            line = re.sub(r"/\*.*?\*/|//.*$", "", line)      # a comment that names the object is not a reference
            for h in name_re.finditer(line):
                n = h.group(1)
                o = cands[n][0]
                if (path == o["file"] and no == o["line"]) or not visible(o, path, text):
                    continue
                if re.search(re.escape(n) + r"\s*\[[^\]]*\]\s*(?:__attribute__\s*\(\(.*?\)\)\s*)?=\s*\{?", line) and \
                        BYTE_DEF_RE.search(line):
                    continue      # another definition of the same table (a PAL/JP copy)
                if re.search(r"\bextern\b[^;(]*\b" + re.escape(n) + r"\b\s*(\[[^\]]*\])?\s*;", line) or \
                        re.match(r"\s*#\s*(?:define|undef)\b", line):
                    continue      # a declaration (the W-extern check judges a wider one) or a macro that names it
                refs[n].append((path, no, line.strip(), bool(FLOAT_SAFE_RE.search(line))))
    out = []
    for n, (o, (ng, ok)) in sorted(cands.items()):
        rs = refs.get(n, [])
        unsafe = [r for r in rs if not r[3]]
        sev = "med" if unsafe else "low"
        out.append(dict(check="W-float", file=o["file"], line=o["line"], func=None, object=n, defined=f"{o['file']}:{o['line']}",
                        kind=o["kind"], sev=sev, groups=ng, plausible=ok, refs=len(rs),
                        unsafe=[f"{p}:{no}" for p, no, _, _ in unsafe[:6]],
                        text=(unsafe[0][2] if unsafe else (rs[0][2] if rs else "(no reference outside the definition)"))))
    return out


def scan_readers(files, objs, only):
    names = set(objs)
    if only:
        names = {n for n in names if only in n or only in objs[n]["file"]} | \
                {n for n in names if any(only in p for p in files)}
    name_re = re.compile(r"\b(" + "|".join(re.escape(n) for n in sorted(names, key=len, reverse=True)) + r")\b") \
        if names else None
    findings = []
    if not name_re:
        return findings
    for path, text in files.items():
        if only and only not in path and not any(only in n for n in names if n in text):
            continue
        if not name_re.search(text):
            continue
        lines = text.split("\n")
        vis = {n: visible(objs[n], path, text) for n in {m.group(1) for m in name_re.finditer(text)}}
        for no, line in live_lines(text):
            hits = list(name_re.finditer(line))
            if not hits:
                continue
            for h in hits:
                name = h.group(1)
                o = objs[name]
                if not vis.get(name):
                    continue
                if only and only not in name and only not in path and only not in o["file"]:
                    continue
                em = EXTERN_RE.search(line)
                if em and em.group(2) == name:
                    findings.append(dict(check="W-extern", file=path, line=no, func=None, object=name,
                                         defined=f"{o['file']}:{o['line']}", kind=o["kind"],
                                         sev="high" if o["swap_changes"] else "info",
                                         text=line.strip()))
                    continue
                if re.search(r"\bextern\b", line) or (path == o["file"] and no == o["line"]):
                    continue
                prefix = line[:h.start()]
                cast = governing_cast(prefix)
                wide = CAST_RE.match(cast.group(0)) if cast else None
                if not wide:
                    continue
                if SAFE_RE.search(line[:h.start()][-120:] + line[h.end():h.end() + 40]):
                    continue
                via = None
                am = re.match(r"\s*(?:[\w\s\*]+?\s)?\**\s*([A-Za-z_]\w*)\s*=\s*$", line[:cast.start()])
                if am:
                    via = am.group(1)
                    uses = local_uses(lines, no, via)
                    if uses and all(SAFE_RE.search(u) for u in uses):
                        continue  # the pointer is only read through FZGX_BE* (or GCMF_) later
                findings.append(dict(check="W-cast", file=path, line=no, func=enclosing_function(lines, no - 1),
                                     object=name, defined=f"{o['file']}:{o['line']}", kind=o["kind"],
                                     sev="high" if o["swap_changes"] else "info",
                                     cast=wide.group(1), via=via, text=line.strip()))
    findings.sort(key=lambda f: (f["sev"] != "high", f["file"], f["line"]))
    return findings


def main(argv):
    if "-h" in argv or "--help" in argv:
        print(__doc__)
        return 0

    def opt(name):
        return argv[argv.index(name) + 1] if name in argv else None

    only, rev = opt("--only"), opt("--rev")
    files = read_tree(rev, argv[argv.index("--files") + 1:] if "--files" in argv else None)
    objs = collect_objects(files)
    findings = scan_readers(files, objs, only) + float_tables(files, objs, only)
    findings.sort(key=lambda f: (f["sev"] != "high", f["file"], f["line"]))
    shown = [f for f in findings if "--all" in argv or f["sev"] not in ("info", "low")]
    for f in shown:
        where = f"{f['file']}:{f['line']}" + (f" {f['func']}" if f.get("func") else "")
        print(f"[{f['sev'].upper()}] {f['check']} {where}: {f['object']} ({f['kind']}, defined {f['defined']})")
        print(f"    {f['text'][:160]}")
    counts = defaultdict(int)
    for f in findings:
        counts[(f["check"], f["sev"])] += 1
    print(f"{len(objs)} byte-initialised objects, {len(findings)} finding(s): " +
          ", ".join(f"{c} {s} {n}" for (c, s), n in sorted(counts.items())))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(findings, indent=1))
    if opt("--md"):
        md = ["| sev | check | where | object | defined |", "|---|---|---|---|---|"]
        md += [f"| {f['sev']} | {f['check']} | {f['file']}:{f['line']} {f.get('func') or ''} | `{f['object']}` | "
               f"{f['defined']} |" for f in findings]
        Path(opt("--md")).write_text("\n".join(md) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
