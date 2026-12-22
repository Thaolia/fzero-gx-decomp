#!/usr/bin/env python3
"""rowindex_audit.py: a PAL data object that only the weak USA member defines, whose PAL retail object is larger than USA's, and that a PAL file indexes (M-175, round 20).

  python3 tools/portable/rowindex_audit.py [--units FILE | --rev REV] [--triage FILE] [--json OUT] [--all]
  python3 tools/portable/rowindex_audit.py --selftest

M-175: PAL's text table `lbl_1_data_414D8` has 21 rows (0x1F8 bytes); the USA member the PAL link took has 20 (0x1E0), and the PAL arm of `fn_1_13ABA8` draws text id 20, so
`fn_1_13F7F8(20, lang)` read the object after the member (the port faulted on the value 0x3f80000000643125). `palextent_audit.py` did not see it: it compares the HOST size with
the retail extent, and the host member is an LP64 table of pointers (0x3C0) that is larger than PAL's 0x1F8 although it has fewer rows; PAL's `symbols.txt` gives no `size:` for the
object, so `pal_differs.py` says "size not given in both". This audit compares retail against retail, which LP64 widening cannot hide: for every data name that the PAL link takes from
a weak USA member (docs/pal_fallback_units.json, host `weak_usa_fallback`), the USA extent (`size:` of GFZE01's symbols.txt, else the distance to the next symbol) against PAL's
(`size:` of GFZP01's, else the distance to the next symbol: a missing symbol makes it too large, never too small), and who reads the name in a PAL file.

Rows (PAL extent larger than USA's), key `<member file>|<name>|retail-larger`:
  high    a PAL file indexes the name: `name[..]`, `name.field[..]`, `(&name.f)[..]`, `((T (*)[N])&name)[..]` or `((T (*)[N])name)[..]` (the shape of the M-175 reader)
  medium  a PAL file names it in another way (a value, an address, a field)
  low     no PAL file names it
PAL files are the files of src/ whose path has `_pal` or `regional`, or whose text names VERSION_GFZP01; the member's own file does not count. A triage entry (file, fn, key,
verdict harmless / fixed / held, why with the arithmetic: what is read, up to which offset, against which size) closes a row. Exit 1 when a high or medium row is open.
--rev REV reads docs/pal_fallback_units.json and the symbols.txt files from git REV (the pre-fix state: `--rev 85cdaeea` lists lbl_1_data_414D8 as a high row); --selftest runs
synthetic cases and that pin when the revision is present."""
import argparse
import collections
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SYM = re.compile(r"(\S+) = \.(\w+):0x([0-9A-Fa-f]+);(.*)")


def git_show(rev, rel):
    r = subprocess.run(["git", "-C", str(ROOT), "show", "%s:%s" % (rev, rel)], capture_output=True, text=True, errors="replace")
    return r.stdout if r.returncode == 0 else None


def read(rel, rev):
    return git_show(rev, rel) if rev else ((ROOT / rel).read_text(errors="replace") if (ROOT / rel).is_file() else None)


def symbols(text):
    """{section: [(addr, name, size or None)]} of a symbols.txt text."""
    secs = collections.defaultdict(list)
    for line in (text or "").splitlines():
        m = SYM.match(line)
        if m:
            sz = re.search(r"size:0x([0-9A-Fa-f]+)", m[4])
            secs[m[2]].append((int(m[3], 16), m[1], int(sz[1], 16) if sz else None))
    for v in secs.values():
        v.sort()
    return secs


def extent(secs, name):
    """(size, basis) of a name: its `size:`, else the distance to the next symbol of the section."""
    for sec, rows in secs.items():
        for i, (a, n, s) in enumerate(rows):
            if n == name:
                if s is not None:
                    return s, "size"
                nxt = next((b - a for b, _, _ in rows[i + 1:] if b > a), None)
                return (nxt, "next") if nxt else (None, None)
    return None, None


def fallback_names(units):
    """[(module, member file, name)] of the data names the PAL link takes from a weak USA member."""
    return [(u["module"], u["file"], s["name"]) for u in units.get("units", []) for s in u.get("symbols", [])
            if s.get("kind") == "data" and s.get("host", {}).get("how") == "weak_usa_fallback"]


def reader_class(text, name):
    """'index' | 'name' | None for the way a PAL file's text uses a name."""
    n = re.escape(name)
    text = re.sub(r"(?m)^\s*extern\b[^\n]*$", "", text)   # a declaration (`extern char x[];`) is no reader
    if re.search(r"\(\*\)\s*\[\w*\]\s*\)\s*&?\s*%s\s*\)\s*\[" % n, text) or re.search(r"\(\s*&\s*%s(\.\w+)*\s*\)\s*\[" % n, text) \
            or re.search(r"\b%s(\.\w+)*\s*\[" % n, text):
        return "index"
    return "name" if re.search(r"\b%s\b" % n, text) else None


def pal_files(texts):
    return {p: t for p, t in texts.items() if "_pal" in p or "regional" in p or "VERSION_GFZP01" in t}


def audit(units, usa_syms, pal_syms, texts):
    """[row] for the names of `units`; texts is {src-relative path: text} of every source."""
    palf = pal_files(texts)
    rows = []
    for mod, member, name in fallback_names(units):
        u, _ = extent(usa_syms.get(mod, {}), name)
        p, basis = extent(pal_syms.get(mod, {}), name)
        if u is None or p is None or p <= u:
            continue
        best, readers = None, []
        for path, t in palf.items():
            if path == "src/" + member:
                continue
            c = reader_class(t, name)
            if c:
                readers.append((path, c))
                best = "index" if c == "index" else (best or "name")
        rank = {"index": "high", "name": "medium", None: "low"}[best]
        rows.append({"file": "src/" + member, "fn": name, "key": "retail-larger", "module": mod, "usa": u, "pal": p, "basis": basis, "rank": rank,
                     "readers": sorted(readers)})
    return rows


def load_state(rev, units_file=None):
    units = json.loads(Path(units_file).read_text()) if units_file else json.loads(read("docs/pal_fallback_units.json", rev))
    mods = {u["module"] for u in units.get("units", [])}
    usa = {m: symbols(read("config/GFZE01/%s/symbols.txt" % m, rev)) for m in mods}
    pal = {m: symbols(read("config/GFZP01/%s/symbols.txt" % m, rev)) for m in mods}
    return units, usa, pal


def load_texts(rev):
    texts = {}
    if rev:
        names = subprocess.run(["git", "-C", str(ROOT), "ls-tree", "-r", "--name-only", rev, "src"], capture_output=True, text=True).stdout.split("\n")
        names = [n for n in names if n.endswith(".c")]
        out = subprocess.run(["git", "-C", str(ROOT), "cat-file", "--batch"], input="".join("%s:%s\n" % (rev, n) for n in names).encode(), capture_output=True).stdout
        pos = 0
        for n in names:   # one `<sha> blob <size>` header line, the bytes, a newline
            eol = out.index(b"\n", pos)
            size = int(out[pos:eol].split()[2])
            texts[n] = out[eol + 1:eol + 1 + size].decode(errors="replace")
            pos = eol + 1 + size + 1
    else:
        for p in (ROOT / "src").rglob("*.c"):
            texts[str(p.relative_to(ROOT))] = p.read_text(errors="replace")
    return texts


def apply_triage(rows, triage):
    t = {(e["file"], e["fn"], e["key"]): e for e in triage}
    for r in rows:
        r["triage"] = t.get((r["file"], r["fn"], r["key"]))
    return rows


def selftest():
    fails = 0

    def case(label, ok, detail=""):
        nonlocal fails
        print("%s %s%s" % ("ok  " if ok else "FAIL", label, "" if ok else "\n       " + detail))
        fails += 0 if ok else 1

    unit = lambda how: {"units": [{"module": "m", "file": "rel/m/data/t.c", "symbols": [{"kind": "data", "name": "tbl", "host": {"how": how}}]}]}
    usa = {"m": symbols("tbl = .data:0x100; // type:object size:0x1E0\nnext = .data:0x2E0; // type:object")}
    pal = {"m": symbols("tbl = .data:0x200; // type:object\nnext = .data:0x3F8; // type:object")}
    reader = "uptr f(s16 a, s16 b) { return ((uptr (*)[6])&tbl)[a][b]; }"
    r = audit(unit("weak_usa_fallback"), usa, pal, {"src/rel/m/x_pal_regional.c": reader})
    case("M-175 shape (USA 0x1E0, PAL next-distance 0x1F8, a PAL reader that indexes the table through a row cast) is one high row",
         len(r) == 1 and r[0]["rank"] == "high" and (r[0]["usa"], r[0]["pal"], r[0]["basis"]) == (0x1E0, 0x1F8, "next"), str(r))
    r = audit(unit("strong:only_definer"), usa, pal, {"src/rel/m/x_pal_regional.c": reader})
    case("the fixed state (a PAL file defines the table: the host is no longer the weak member) has no row", r == [], str(r))
    r = audit(unit("weak_usa_fallback"), usa, {"m": symbols("tbl = .data:0x200; // type:object\nnext = .data:0x2E0; // type:object")}, {"src/rel/m/x_pal_regional.c": reader})
    case("equal extents have no row", r == [], str(r))
    r = audit(unit("weak_usa_fallback"), usa, pal, {"src/rel/m/x_pal_regional.c": "int g(void) { return tbl.f; }"})
    case("a PAL reader that only names the object is a medium row", len(r) == 1 and r[0]["rank"] == "medium", str(r))
    r = audit(unit("weak_usa_fallback"), usa, pal, {"src/rel/m/x.c": "int g(void) { return tbl[3]; }"})
    case("a file that is not a PAL file does not count (low row)", len(r) == 1 and r[0]["rank"] == "low", str(r))
    r = audit(unit("weak_usa_fallback"), usa, pal, {"src/rel/m/data/t.c": "int tbl[1];", "src/rel/m/y.c": "#if defined(VERSION_GFZP01)\nint h(void) { return tbl[20]; }\n#endif"})
    case("a file that names VERSION_GFZP01 is a PAL file", len(r) == 1 and r[0]["rank"] == "high", str(r))
    pin = "85cdaeea"
    if git_show(pin, "docs/pal_fallback_units.json") is None:
        print("skip pin %s: the revision is not in this repository" % pin)
    else:
        units, u, p = load_state(pin)
        rows = [x for x in audit(units, u, p, load_texts(pin)) if x["fn"] == "lbl_1_data_414D8"]
        case("the pre-fix text (%s) lists lbl_1_data_414D8 as a high row" % pin, len(rows) == 1 and rows[0]["rank"] == "high" and rows[0]["usa"] == 0x1E0 and rows[0]["pal"] == 0x1F8, str(rows))
    print("rowindex_audit selftest: %s" % ("FAIL" if fails else "PASS"))
    return 1 if fails else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--units", help="a pal_differs.py --fallback-units file (default docs/pal_fallback_units.json)")
    ap.add_argument("--rev", help="read the units table, the symbols and the sources from this git revision")
    ap.add_argument("--triage", default=str(ROOT / "tools/portable/rowindex_triage.json"))
    ap.add_argument("--json")
    ap.add_argument("--all", action="store_true", help="also list the low rows")
    ap.add_argument("--selftest", action="store_true")
    a = ap.parse_args()
    if a.selftest:
        return selftest()
    units, usa, pal = load_state(a.rev, a.units)
    tp = Path(a.triage)
    triage = json.loads(tp.read_text()) if tp.is_file() else []
    rows = apply_triage(audit(units, usa, pal, load_texts(a.rev)), triage)
    opened = [r for r in rows if r["rank"] in ("high", "medium") and not r["triage"]]
    for r in sorted(rows, key=lambda r: ({"high": 0, "medium": 1, "low": 2}[r["rank"]], r["fn"])):
        if r["rank"] == "low" and not a.all:
            continue
        print("%-4s %-6s %s  USA 0x%X, PAL 0x%X (%s)  readers: %s" % ("OPEN" if r in opened else ("ok" if r["triage"] else ""), r["rank"], r["fn"], r["usa"], r["pal"],
                                                                      r["basis"], ", ".join("%s(%s)" % x for x in r["readers"][:4]) or "-"))
    print("rowindex_audit: %d row(s) (%d high, %d medium, %d low), %d open" % (len(rows), sum(r["rank"] == "high" for r in rows), sum(r["rank"] == "medium" for r in rows),
                                                                            sum(r["rank"] == "low" for r in rows), len(opened)))
    if a.json:
        Path(a.json).write_text(json.dumps(rows, indent=1))
    return 1 if opened else 0


if __name__ == "__main__":
    sys.exit(main())
