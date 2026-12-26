#!/usr/bin/env python3
"""Rank the object rows of the port's abi-check report by what they can break on LP64.

The port's `abi_check.py` turns a row into `overflow` only when its own `sizeof` probe can measure it. Everything else stays
in `data` / `unparsed` / `struct_by_value`: a declaration whose line holds a `(` (a comment is enough: it is then judged as a
function), a definition it cannot locate, an incomplete array, and every row whose sizes fit although a pointer sits
elsewhere. This reads those rows and measures both sides with libclang, on AArch64 and on the 32-bit retail layout:

  overflow      the declared object is larger than the defined one on the host only (M-047)
  over-retail   larger on retail too: the declaration spans several retail objects, which the port links apart
  layout        it fits, but a member sits at another host offset or width than in the definition (pointer over bytes, shifted)
  unmeasured    a side was not found or did not parse: NOT checked, read by hand
  pad-only      only a `pad*` member of the declaration sits elsewhere (a view padding over a pointer): no named access moves
  function      the symbol is a function (its prototypes are not compared here)
  incomplete    `extern T x[];` whose elements agree with the definition
  smaller, equal  the declaration fits and its members agree

The `defined` column of the report may be a "previously declared here" note or empty, so the definition is searched in
`src/` (the report's file first). Among several definitions the largest host one is taken, as ld does with common symbols.

Not seen: what a cast or a `uptr` arithmetic reaches through the object, function parameters, and members only the
declaration has (a pad) or only the definition has.

  python3 tools/portable/abirank.py [--report FILE] [--kinds data,unparsed,struct_by_value] [--only SUBSTR] [--all]
      [--json OUT] [--md OUT] [--port DIR] | --selftest

Run from the decomp root. Default report: the port checkout's `docs/reports/abi_<HEAD>.md`, else its newest one (read only).
"""
import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

if __name__ == "__main__" and ("-h" in sys.argv[1:] or "--help" in sys.argv[1:]):
    print(__doc__)
    sys.exit(0)

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from _clang import ARGS, K, ROOT, ci, ppc_args  # noqa: E402
from decl_audit import _flatten, def_name  # noqa: E402

ORDER = ["overflow", "over-retail", "layout", "unmeasured", "function", "pad-only", "incomplete", "smaller", "equal"]
ROW = re.compile(r"^\| `(?P<sym>[^`]+)` \| `(?P<decl>[^`]*)` \| (?:`(?P<def>[^`]*)`|``) \|")


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv[:-1] else default


def report_rows(text, kinds):
    kind, out = None, []
    for line in text.splitlines():
        if line.startswith("## "):
            kind = line[3:].strip()
            continue
        m = ROW.match(line)
        if m and kind in kinds:
            out.append(dict(kind=kind, sym=m["sym"], decl=m["decl"], defined=m["def"] or ""))
    return out


class Tree:
    def __init__(self, root, args):
        self.root, self.args, self.retail = Path(root), args, ppc_args(args)
        self._tu, self._defs = {}, None

    def path(self, name):
        for p in (self.root / "src" / name, self.root / name):
            if p.is_file():
                return p
        return None

    def parse(self, path, retail):
        key = (str(path), retail)
        if key not in self._tu:
            args, unsaved, main = self.retail if retail else self.args, None, str(path)
            if main.endswith(".h"):     # a header is not a translation unit: include it from one
                main = str(self.root / "fzgx_abirank_probe.c")
                unsaved = [(main, '#include "types.h"\n#include "%s"\n' % path)]
            try:
                tu = ci.Index.create().parse(main, args=args, unsaved_files=unsaved)
            except ci.TranslationUnitLoadError:
                tu = None
            found = {}
            if tu is not None:
                for c in tu.cursor.walk_preorder():
                    if c.kind in (K.VAR_DECL, K.FUNCTION_DECL) and c.location.file:
                        found.setdefault(def_name(c) if c.kind == K.VAR_DECL else c.spelling, []).append(c)
            self._tu[key] = (tu, found)
        return self._tu[key][1]

    def definition_files(self, names):
        """name -> files whose text holds a file-scope line that can define it."""
        if self._defs is None:
            self._defs = {n: [] for n in names}
            # `T x[2] __attribute__((..)) = `, `T x;` and `void (*x)(void);`
            tail = re.compile(r"(?:\s*\[[^\]]*\])*(?:\s*__attribute__\s*\(\(.*?\)\))?\s*(?:=|;)|\s*(?:\[[^\]]*\])?\)\s*\(")
            word = re.compile(r"\b[A-Za-z_]\w*\b")
            src = self.root / "src"
            for p in sorted(src.rglob("*.c")):
                for line in p.read_text(errors="replace").splitlines():
                    if not line or not (line[0].isalpha() or line[0] == "_") or line.startswith(("extern", "static", "typedef", "return")):
                        continue
                    for m in word.finditer(line):
                        n = m.group(0)
                        if n in self._defs and tail.match(line, m.end()):
                            f = str(p.relative_to(src))
                            if f not in self._defs[n]:
                                self._defs[n].append(f)
        return self._defs


def measure(cursor):
    """(size, is incomplete array, element type) of a variable cursor."""
    t = cursor.type.get_canonical()
    if t.kind == ci.TypeKind.INCOMPLETEARRAY:
        return -1, True, t.element_type
    return t.get_size(), False, None


def leaves(t):
    out = []
    _flatten(t, 0, "", out)
    seen, keyed = {}, {}
    for path, off, width, n, _ptr in out:
        seen[path] = seen.get(path, 0) + 1
        keyed[(path, seen[path])] = (off, width, n)
    return keyed


def paired(host_t, retail_t):
    """[(retail offset, retail element width, count, host offset, host element width, path)] of a type."""
    h, r = leaves(host_t), leaves(retail_t)
    return [(r[k][0], r[k][1], min(r[k][2], h[k][2]), h[k][0], h[k][1], k[0]) for k in r if k in h]


def is_pad(path):
    return path.rsplit(".", 1)[-1].startswith("pad")


def disagreement(dec, dfn, pads=False):
    """The first member of the declaration that the definition puts elsewhere on the host; None when they agree.
    A `pad*` member of the declaration counts only with `pads`: nothing reads it by name."""
    for roff, rw, n, hoff, hw, path in dec:
        if rw <= 0 or (is_pad(path) and not pads):
            continue
        for i in range(min(n, 64)):
            r, h = roff + i * rw, hoff + i * hw
            for eroff, erw, en, ehoff, ehw, epath in dfn:
                if erw <= 0 or not eroff <= r < eroff + erw * en:
                    continue
                k, rem = divmod(r - eroff, erw)
                widens = rw != hw or erw != ehw
                if widens and not (rem == 0 and hw == ehw and h == ehoff + k * ehw):
                    return "%s at host +%#x width %d, definition %s at +%#x width %d (retail +%#x)" % (
                        path or "(object)", h, hw, epath or "(object)", ehoff + k * ehw, ehw, r)
                if not widens and h != ehoff + k * ehw + rem:
                    return "%s at host +%#x, definition has that retail byte (+%#x) at +%#x" % (
                        path or "(object)", h, r, ehoff + k * ehw + rem)
                break
    return None


def pick(tree, path, sym, line=None, definition=False):
    """(host cursor, retail cursor) of `sym` in `path`; None when either parse lacks it."""
    both = []
    for retail in (False, True):
        cands = tree.parse(path, retail).get(sym, [])
        if any(c.kind == K.FUNCTION_DECL for c in cands):
            return "function"
        if definition:
            cands = [c for c in cands if c.semantic_parent.kind == K.TRANSLATION_UNIT
                     and (c.is_definition() or c.storage_class != ci.StorageClass.EXTERN)
                     and c.storage_class != ci.StorageClass.STATIC]
            cands.sort(key=lambda c: (c.is_definition(), measure(c)[0]))
            cands = cands[-1:]
        else:
            exact = [c for c in cands if c.location.line == line and Path(c.location.file.name).resolve() == path.resolve()]
            cands = exact or cands
        if not cands:
            return None
        both.append(cands[0])
    return tuple(both)


def judge(tree, row, defs):
    name, _, line = row["decl"].rpartition(":")
    path = tree.path(name)
    if path is None:
        return "unmeasured", "declaring file %s not found" % name
    dec = pick(tree, path, row["sym"], int(line) if line.isdigit() else None)
    if dec == "function":
        return "function", ""
    if dec is None:
        return "unmeasured", "no declaration of the symbol parsed in %s" % name
    named = row["defined"].rpartition(":")[0]
    files = ([named] if named.endswith(".c") else []) + [f for f in defs.get(row["sym"], []) if f != named]
    best = None
    for f in files:
        p = tree.path(f)
        got = pick(tree, p, row["sym"], definition=True) if p else None
        if got == "function":
            return "function", ""
        if got is not None:
            key = (got[0].is_definition(), measure(got[0])[0])
            if best is None or key > best[0]:
                best = (key, got, f)
    if best is None:
        return "unmeasured", "no object definition found in src/"
    _, dfn, dfile = best
    (dh, d_inc, d_elem), (dr, _, d_relem) = measure(dec[0]), measure(dec[1])
    (fh, f_inc, _), (fr, _, _) = measure(dfn[0]), measure(dfn[1])
    where = "[%s] " % dfile
    if f_inc or fh < 0:
        return "unmeasured", where + "the definition has no size"
    if d_inc:
        eh, er = d_elem.get_size(), d_relem.get_size()
        if eh <= 0 or er <= 0:
            return "unmeasured", where + "incomplete element type"
        ldec = paired(d_elem, d_relem)
        whole = [(roff + i * er, rw, n, hoff + i * eh, hw, "[%d]%s" % (i, p))
                 for i in range(min(fr // er, 64)) for roff, rw, n, hoff, hw, p in ldec]
        bad = disagreement(whole, paired(dfn[0].type, dfn[1].type))
        if bad is None and (fr // er) * eh > fh:
            bad = "%d elements of %#x bytes over %#x" % (fr // er, eh, fh)
            return "overflow", where + bad
        return ("layout", where + bad) if bad else ("incomplete", where + "element %#x/%#x" % (eh, er))
    if dh < 0:
        return "unmeasured", where + "the declaration has no size"
    sizes = "declared %#x (retail %#x), defined %#x (retail %#x)" % (dh, dr, fh, fr)
    if dr > fr and dh > fh:
        return "over-retail", where + sizes
    if dh > fh:
        return "overflow", where + sizes
    ldec, ldfn = paired(dec[0].type, dec[1].type), paired(dfn[0].type, dfn[1].type)
    bad = disagreement(ldec, ldfn)
    if bad:
        return "layout", where + bad + "; " + sizes
    bad = disagreement(ldec, ldfn, pads=True)
    if bad:
        return "pad-only", where + bad + "; " + sizes
    return ("equal" if dh == fh else "smaller"), where + sizes


def rank(tree, rows):
    defs = tree.definition_files({r["sym"] for r in rows})
    for r in rows:
        r["rank"], r["why"] = judge(tree, r, defs)
    return sorted(rows, key=lambda r: (ORDER.index(r["rank"]), r["sym"], r["decl"]))


def default_report(port):
    reports = port / "docs/reports"
    head = subprocess.run(["git", "-C", str(ROOT), "rev-parse", "--short=9", "HEAD"], capture_output=True, text=True).stdout.strip()
    exact = reports / ("abi_%s.md" % head)
    if exact.is_file():
        return exact
    found = sorted(reports.glob("abi_*.md"), key=lambda p: p.stat().st_mtime)
    return found[-1] if found else None


SELFTEST_SOURCES = {
    "def.c": ("typedef struct { char *p; int n; } Two;\n"
              "int small[2];\n"
              "Two two = { 0, 1 };\n"
              "int same[4];\n"
              "int left[2];\n"
              "int right[2];\n"
              "int hidden[2];\n"
              "unsigned int table[4] = { 0 };\n"
              "char *slots[3];\n"
              "void (*hook)(void);\n"),
    "use.c": ("typedef struct { unsigned int p; int n; int tail; int more; } Flat;\n"
              "typedef struct { char *p; int n; } Ptr;\n"
              "extern Ptr small[1];\n"                        # 0x10 over 8: LP64 only
              "extern Flat two;\n"                            # 0x10 over 0x10, but `n` at +4 against +8
              "extern int same[4]; /* see (def.c) */\n"      # the '(' that sends the port's classifier elsewhere
              "extern int left[4];\n"                         # past left on retail too
              "extern int hidden[1];\n"                       # empty definition column
              "extern int missing[4];\n"
              "extern char *table[];\n"                     # 4 pointers over 4 words
              "typedef struct { char pad_0[4]; char *b; char *c; } Padded;\n"
              "extern Padded slots;\n"                       # a pad over the first of three pointers
              "extern unsigned long hook;\n"),              # the definition is a function pointer
}
SELFTEST_ROWS = [("small", 3, "def.c:2", "overflow"), ("two", 4, "def.c:3", "layout"), ("same", 5, "def.c:4", "equal"),
                 ("left", 6, "def.c:5", "over-retail"), ("hidden", 7, "", "smaller"), ("missing", 8, "", "unmeasured"),
                 ("table", 9, "def.c:8", "layout"), ("slots", 11, "def.c:9", "pad-only"), ("hook", 12, "", "equal")]


def selftest():
    with tempfile.TemporaryDirectory(prefix="abirank_") as d:
        (Path(d) / "src").mkdir()
        for f, text in SELFTEST_SOURCES.items():
            (Path(d) / "src" / f).write_text(text)
        md = "## data\n\n| Symbol | declared | defined |\n|---|---|---|\n" + "".join(
            "| `%s` | `use.c:%d` | `%s` |\n" % (s, n, df) for s, n, df, _ in SELFTEST_ROWS)
        got = {r["sym"]: r for r in rank(Tree(d, ARGS), report_rows(md, {"data"}))}
    fail = 0
    for sym, _, _, want in SELFTEST_ROWS:
        ok = got.get(sym, {}).get("rank") == want
        fail += not ok
        print("%s %-8s %s (%s)" % ("ok  " if ok else "FAIL", sym, want, "as expected" if ok else got.get(sym)))
    print("selftest: %s" % ("FAIL" if fail else "PASS"))
    return 1 if fail else 0


def main():
    if "--selftest" in sys.argv:
        return selftest()
    port = Path(opt("--port") or os.environ.get("FZGX_PORT") or ROOT / ".fzgx/portable/port")
    report = Path(opt("--report")) if opt("--report") else default_report(port)
    if report is None or not report.is_file():
        print("abirank: no abi report (--report FILE, or a port checkout at .fzgx/portable/port)", file=sys.stderr)
        return 2
    rows = report_rows(report.read_text(), set(opt("--kinds", "data,unparsed,struct_by_value").split(",")))
    rows = [r for r in rows if opt("--only", "") in r["sym"] + " " + r["decl"]]
    rows = rank(Tree(ROOT, ARGS), rows)
    counts = {k: sum(r["rank"] == k for r in rows) for k in ORDER}
    print("%s: %d rows: %s" % (report.name, len(rows), ", ".join("%s %d" % (k, n) for k, n in counts.items() if n)))
    shown = rows if "--all" in sys.argv else [r for r in rows if r["rank"] in ORDER[:4]]
    for r in shown:
        print("%-11s %s  %s  %s" % (r["rank"], r["sym"], r["decl"], r["why"]))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(rows, indent=1) + "\n")
    if opt("--md"):
        Path(opt("--md")).write_text("| rank | symbol | declared | why |\n|---|---|---|---|\n" + "".join(
            "| %s | `%s` | `%s` | %s |\n" % (r["rank"], r["sym"], r["decl"], r["why"].replace("|", "/")) for r in rows))
    return 0


if __name__ == "__main__":
    sys.exit(main())
