#!/usr/bin/env python3
"""A stand-alone definition inside a run of host views of one struct block (the M-159 class, round 10).

M-159 (console, Time Attack ghost): ghost.c keeps the retail `.bss` block of the ghost state as one struct, `GHOST_BSS`
(`GhostBssState`). Outside MWCC every retail name of the block is a macro over a member:

    #ifdef __MWERKS__
    u32 fn_1_ED540__lbl_1_bss_7B188__fzgx_offset_4;
    #else
    #define fn_1_ED540__lbl_1_bss_7B188__fzgx_offset_4 (*(u32 *)&GHOST_BSS.unk_C)
    #endif

The reader block of `fn_1_ED540` named twenty of its members with plain definitions (`s32 ghostActive;`, `s32 ghostCount;`,
`GVec ghostPos[5];` ...) in the middle of that run, without the `#ifdef __MWERKS__` pair. Each name is correct alone and the
MWCC build is right; on the host they were twenty objects of their own, zero forever, while the writers filled the struct. No other
audit sees it: the name is defined once and used consistently inside its own function (`deadcopy`, `scaffold`, `lp64` X-copy
look for per-function copies named `<fn>__<object>`; these were named by what they hold).

What this audit does (a text scan of `src/**/*.c`, a few seconds): it finds the VIEW PAIRS of a file, an `#ifdef __MWERKS__` /
`#else` / `#endif` (or `#ifndef`) whose host arm `#define`s a name over a MEMBER of a block object (`&OWNER.member`), groups
the pairs by OWNER, and reports every plain file-scope definition or `extern` declaration that sits between two pairs of the same
OWNER with nothing but declarations, blank lines and comments between them (a RUN). Names that are retail symbols (`lbl_*`), pads
and pool fillers (`fzgx`, `_gap_`, `_fill_`, `_pad`) are no finding: they are the object itself, not a nickname for a part of
the block.

Ranks:
  high  a nickname (`ghostActive`): a plain object that a run of views surrounds. On the host it is storage of its own.
  low   a `lbl_*` retail symbol in the run (listed with --all; it is the owner of other views by design in most files).
A row of viewrun_triage.json (`file`, `name`, `why`) is `triaged`.

Not seen: a run that has fewer than 3 pairs, a plain object that is separated from its run by code or by another `#if` block, a
name that the host defines in another file, a view written with a function-like macro or through `FZGX_OWNER` (each owner is its
own object there: no run), and the case the other way round (a macro whose member is the wrong one: aliasarm, shadowpad).

  python3 tools/portable/viewrun_audit.py [--json OUT] [--no-triage] [--all] [--root DIR] [FILE.c ...]
  python3 tools/portable/viewrun_audit.py --self-test        (the shape of ghost.c before b34ee693 and the fixed one, inline: exit 1 on a miss)
Witness: viewrun-M159 (`b34ee693~1`: ghost.c and ghost_pal44_regional.c).
Exit status: 0 (the rows are a report).
"""
import glob
import json
import re
import sys
from collections import defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
TRIAGE = HERE / "viewrun_triage.json"
MIN_PAIRS = 3
MAX_GAP = 60            # lines between a pair and the plain object (a run is a block of declarations)
IF_OPEN = re.compile(r"#\s*(?:if|ifdef|ifndef)\b")
MWERKS_IF = re.compile(r"#\s*(ifdef|ifndef)\s+__MWERKS__\s*$")
DEFINE = re.compile(r"#\s*define\s+(\w+)\b(.*)")
OWNER = re.compile(r"&\s*(\w+)\s*\.\s*\w+")
FILLER = re.compile(r"fzgx|_gap_|_fill_|_pad|\bpad_")
STORAGE = re.compile(r"^(?:extern\s+|static\s+|const\s+|volatile\s+)*[A-Za-z_][\w \t\*]*$")


def strip_comments(text):
    """Comments blanked, line structure kept."""
    def blank(m):
        return re.sub(r"[^\n]", " ", m.group(0))
    text = re.sub(r"/\*.*?\*/", blank, text, flags=re.S)
    return re.sub(r"//[^\n]*", lambda m: " " * len(m.group(0)), text)


def declared_name(line):
    """The object a column-0 declaration line defines or declares, else None (a prototype, a typedef, a statement)."""
    s = line.strip()
    if not s.endswith(";") or s.startswith(("typedef", "return", "#", "}", "struct", "union", "enum")) or line[0] in " \t":
        return None
    left = s[:-1].split("=", 1)[0].strip()
    if "(" in left or "{" in left or "}" in left:
        return None
    m = re.match(r"^(.*?)(\w+)\s*(?:\[[^\]]*\]\s*)*$", left)
    if not m or not m.group(1).strip() or not STORAGE.match(m.group(1).strip()):
        return None
    return m.group(2)


def find_arms(lines, i):
    """(else line, endif line) of the conditional opened at lines[i], or None."""
    depth, els = 0, None
    for j in range(i + 1, len(lines)):
        t = lines[j].strip()
        if IF_OPEN.match(t):
            depth += 1
        elif t.startswith("#endif"):
            if depth == 0:
                return els, j
            depth -= 1
        elif t.startswith("#else") and depth == 0 and els is None:
            els = j
    return None


def scan_file(path, rel):
    lines = strip_comments(Path(path).read_text(errors="replace")).split("\n")
    pairs = []          # (start, end, owner, name)
    i = 0
    while i < len(lines):
        m = MWERKS_IF.match(lines[i].strip())
        if not m:
            i += 1
            continue
        arms = find_arms(lines, i)
        if not arms or arms[0] is None:
            i += 1
            continue
        els, end = arms
        host = range(els + 1, end) if m.group(1) == "ifdef" else range(i + 1, els)
        for j in host:
            d = DEFINE.match(lines[j].strip())
            o = OWNER.search(d.group(2)) if d else None
            if o:
                pairs.append((i, end, o.group(1), d.group(1)))
                break
        i = end + 1
    by_owner = defaultdict(list)
    for p in pairs:
        by_owner[p[2]].append(p)
    pair_lines = set()
    for p in pairs:
        pair_lines.update(range(p[0], p[1] + 1))
    rows = []
    for owner, ps in by_owner.items():
        if len(ps) < MIN_PAIRS:
            continue
        ps.sort()
        first, last = ps[0][0], ps[-1][1]
        for ln in range(first, last):
            if ln in pair_lines:
                continue
            name = declared_name(lines[ln])
            if name is None:
                continue
            before = max((p for p in ps if p[1] < ln), key=lambda p: p[1], default=None)
            after = min((p for p in ps if p[0] > ln), key=lambda p: p[0], default=None)
            if not before or not after or ln - before[1] > MAX_GAP or after[0] - ln > MAX_GAP:
                continue
            between = [k for k in range(before[1] + 1, after[0]) if k not in pair_lines and lines[k].strip()
                       and declared_name(lines[k]) is None and not lines[k].lstrip().startswith("#include")]
            if between:
                continue
            if FILLER.search(name):
                continue
            rank = "low" if name.startswith("lbl_") else "high"
            rows.append({"cls": "V-run", "file": rel, "owner": owner, "name": name, "rank": rank, "line": ln + 1,
                         "before": before[3], "after": after[3], "pairs": len(ps),
                         "text": lines[ln].strip()})
    return rows


SELF_PRE = """#ifdef __MWERKS__
u32 a__7B180[2];
#else
#define a__7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#endif
s32 ghostActive;
#ifdef __MWERKS__
u32 a__7B188;
#else
#define a__7B188 (*(u32 *)&GHOST_BSS.unk_C)
#endif
extern f32 * ghostKeyTable[5];
#ifdef __MWERKS__
u32 a__7B190[2];
#else
#define a__7B190 (*(u32 (*)[2])&GHOST_BSS.unk_10)
#endif
"""
SELF_FIXED = SELF_PRE.replace("s32 ghostActive;", """#ifdef __MWERKS__
s32 ghostActive;
#else
#define ghostActive (*(s32 *)&GHOST_BSS.unk_8)
#endif""").replace("extern f32 * ghostKeyTable[5];", """#ifdef __MWERKS__
extern f32 * ghostKeyTable[5];
#else
#define ghostKeyTable (GHOST_BSS.unk_1600)
#endif""")


def self_test():
    import tempfile
    ok = True
    for text, want in ((SELF_PRE, ["ghostActive", "ghostKeyTable"]), (SELF_FIXED, [])):
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / "x.c"
            p.write_text(text)
            got = sorted(r["name"] for r in scan_file(p, "x.c") if r["rank"] == "high")
        print("self-test %-6s %s" % ("pre-fix" if want else "fixed", "ok" if got == sorted(want) else "FAILED: got %s want %s" % (got, sorted(want))))
        ok = ok and got == sorted(want)
    return 0 if ok else 1


def main(argv):
    if "--self-test" in argv:
        return self_test()
    root = Path(argv[argv.index("--root") + 1]).resolve() if "--root" in argv else ROOT
    skip = {"--json", "--root"}
    files, k = [], 0
    while k < len(argv):
        if argv[k] in skip:
            k += 2
            continue
        if argv[k].endswith(".c"):
            files.append(argv[k])
        k += 1
    if not files:
        files = sorted(glob.glob(str(root / "src/**/*.c"), recursive=True))
    rows = []
    for f in files:
        p = Path(f) if Path(f).is_absolute() else root / f
        try:
            rel = str(p.resolve().relative_to(root))
        except ValueError:
            rel = str(p)
        rows += scan_file(p, rel)
    triage = [] if "--no-triage" in argv else (json.loads(TRIAGE.read_text()) if TRIAGE.exists() else [])
    for r in rows:
        t = [e for e in triage if e["file"] == r["file"] and e["name"] == r["name"]]
        r["triaged"] = t[0]["why"] if t else ""
    if "--all" not in argv:
        rows = [r for r in rows if r["rank"] == "high"]
    if "--json" in argv:
        Path(argv[argv.index("--json") + 1]).write_text(json.dumps(rows, indent=1))
    for r in rows:
        print("%s%s %s:%d `%s` is a plain object in a run of %d views of %s (between `%s` and `%s`)" % (
            "[triaged] " if r["triaged"] else "", r["rank"].upper(), r["file"], r["line"], r["name"], r["pairs"], r["owner"],
            r["before"], r["after"]))
    print("viewrun: %d row(s), %d open" % (len(rows), sum(1 for r in rows if not r["triaged"])))
    return 0


if __name__ == "__main__":
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__)
        sys.exit(0)
    sys.exit(main(sys.argv[1:]))
