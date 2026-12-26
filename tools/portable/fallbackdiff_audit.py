#!/usr/bin/env python3
"""fallbackdiff_audit.py: USA fallback members whose code or data differ between the USA and the PAL host build (round 17, L3; classes M-168, M-171).

  python3 tools/portable/fallbackdiff_audit.py [--jobs N] [--json OUT] [--unit SUBSTR] [--all-units] [--root R] [--known FILE] [--quiet]
  python3 tools/portable/fallbackdiff_audit.py --list-members       the files this tool takes for USA members / for built-for-PAL (compare with the port's own list)
  python3 tools/portable/fallbackdiff_audit.py --text FILE --as REL.c [--unit SUBSTR]    a pre-fix text of src/REL.c (git show REV:src/REL.c) replaces the file everywhere
  python3 tools/portable/fallbackdiff_audit.py --selftest [--root R]

The Switch port links PAL from the PAL compile set plus the objects of the USA build that PAL does not compile (the "USA fallback" members) and builds
those members with the USA defines. A member whose text depends on the version (a header with a VERSION_GFZP01 arm: GXPriv.h, ax.h, sasnd.h, version.h...) is
then the USA flavour of a file whose PAL flavour is another size, layout or code, and PAL code that uses its objects (or calls its functions) assumes the PAL
one. M-168: `dol/data/gxData.c` is 0x500 bytes for USA and 0x5B8 for PAL; PAL GX stores ran over `lbl_801A66CC`. versionsize_audit.py compares the SIZES of the
dol/data objects only; this tool compares every symbol of every source file behind a fallback unit, code included.

Files: those of `docs/pal_fallback_units.json` (pal_differs.py --fallback-units) with a `weak_usa_fallback` symbol (or one only an arm file of another
path defines) (188 of 223 units; --all-units: every unit), plain
`src/**.c` only (a *_regional.c file is PAL/JP only and has no USA member; an `asm` unit has no C file). Each is compiled for GFZE01 and for GFZP01 with the port's flags (portflags.py,
devkitA64 gcc, `-I include -I src -I build/V/include`) and the two ELF objects are compared symbol by symbol (_elfmini.py): section kind, size, the bytes with the
relocations resolved to their target NAMES (a string literal or merged constant by its content, so a shifted pool is not a difference) and the local statics (a
`.NNNN` suffix of GCC is dropped). The row of a differing symbol gives the first difference in one line (`size 0x500 vs 0x5b8`, `byte +0x14 0x00 vs 0x3f`,
`text word +0x20: .. vs ..`, `only in PAL`) and the first preprocessed line that differs (`pp: -...`, the header arm taken). An identical pair is `same` (info);
a file that does not compile for a version is `nocompile` (open: the port could not build it either).

Scope of a row (what runs against the USA-built object):
  built-for-PAL  the file is compiled by the PAL build or by the port with the PAL defines: a manifest file, an `arm_files` entry of version_manifest.py
                 (the file's own text names VERSION_GFZP01) or a file of `arm_files_outside_manifest` of docs/pal_differs.json (a header arm; the decomp compared
                 the host builds). PAL code gets the PAL flavour. Info. (The port's own list of members decides: a file named here that it links as a USA
                 member is a row to report.)
  weak           the file is a member (none of the above) and the symbol is a `weak_usa_fallback` symbol of its unit, or a global of the object that no PAL unit
                 lists: PAL code links the USA-built object. COUNTS.
  pal-listed     a member's symbol that a PAL-compiled file defines (a `strong:*` symbol of its unit, or a name of docs/pal_ownership_GFZP01.json `owners`): the PAL
                 definition wins at the link. Info.
  private        a local (static) symbol of a member: only the member's own functions see it; a weak function that uses it shows its own row. Info.
A `weak` row is COVERED when `fallbackdiff_known.json` ({symbol: definer-file}) names a PAL-compiled file that defines it for PAL (host only,
`#if defined(VERSION_GFZP01) && !defined(__MWERKS__)`): the definer is compiled for PAL and must define the symbol, with the PAL size for data (the way
versionsize_known.json is checked). Any other `weak` row is OPEN, with the files of src/ and include/ that name the symbol (`uses`: the PAL functions that run
against the USA object; read them in docs/pal_ownership_GFZP01.json). Exit 1 when a row is open, 0 otherwise. --known FILE reads another known list.

--selftest: inline cases (no version arm -> same; a BUILD_VERSION / VERSION_GFZP01 arm -> differs; the retail witness src/dol/data/gxData.c, 0x500 against 0x5B8;
the scope classes; and the M-168 regression: the gxData unit with the text of GXInit.c from before 2a82aac1 (no PAL definition) is OPEN, exit 1, with the tree's
GXInit.c it is covered, exit 0). Time: 188 files, 8 jobs, ~40 s warm (4 min with a cold file cache), --all-units ~2 min, --selftest ~10 s. Scratch files go under $TMPDIR; nothing in the tree is written.
"""
import argparse
import concurrent.futures
import difflib
import json
import os
import subprocess
import sys
import tempfile
import re

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import _usage  # noqa: E402
import _elfmini  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(HERE))
KNOWN = os.path.join(HERE, "fallbackdiff_known.json")
DEVKIT = os.environ.get("DEVKITA64", "/opt/devkitpro/devkitA64") + "/bin/aarch64-none-elf-"
SHF_MERGE, SHF_STRINGS, SHF_EXECINSTR = 0x10, 0x20, 0x4
STT_FILE, STT_SECTION = 4, 3
SHN_ABS, SHN_COMMON = 0xFFF1, 0xFFF2
SUFFIX = re.compile(r"\.\d+$")
PRIVATE_SECTION = (".rodata.", ".data.", ".bss.", ".text.")
FIX_REV = "2a82aac1"            # M-168: GXInit.c defines gxData for PAL
_FLAGS = {}
OVERRIDE = {}                   # {"src/REL.c": text}: a pre-fix text standing for a file in every compile (--text, the selftest)


def flags(version):
    if version not in _FLAGS:
        r = subprocess.run([sys.executable, os.path.join(HERE, "portflags.py"), "--shell", "--version", version], capture_output=True, text=True, check=True)
        _FLAGS[version] = r.stdout.strip()
    return _FLAGS[version]


def gcc(root, version, rel, out, mode, tmp):
    """The port's gcc on src-relative `rel` (-c to an object, -E -P to a text), a text of OVERRIDE taking the file's place. -> (returncode, last stderr line)."""
    path = os.path.join(root, rel)
    home = os.path.dirname(path)
    if rel in OVERRIDE:
        path = os.path.join(tmp, "override_" + os.path.basename(rel))
        open(path, "w").write(OVERRIDE[rel])
    opt = "-c -o" if mode == "c" else "-E -P -o"
    cmd = "%sgcc %s -I include -I src -I build/%s/include -I %s %s %s %s" % (DEVKIT, flags(version), version, home, opt, out, path)
    r = subprocess.run(cmd, shell=True, cwd=root, capture_output=True, text=True)
    return r.returncode, (r.stderr.strip().split("\n") or [""])[-1][:120]


def content(elf, sec, off, size):
    """Bytes of a section range and its relocations, targets resolved to names (merged strings / constants by content)."""
    data = elf.data(elf.sections[sec])[off:off + size]
    rel = []
    for (o, ty, si, add) in elf.relocs(sec):
        if not off <= o < off + size:
            continue
        sym = elf.symbols[si]
        if sym.type == STT_SECTION:
            t = elf.sections[sym.shndx]
            if t.flags & SHF_MERGE:
                d = elf.data(t)
                if t.flags & SHF_STRINGS:
                    end = d.find(b"\0", add)
                    name = "str:" + d[add:end if end >= 0 else len(d)].decode("latin-1")
                else:
                    name = "const:" + d[add:add + (t.entsize or 4)].hex()
                rel.append((o - off, ty, name, 0))
            else:      # a private section of GCC (.data.x): the object it holds, the way a named reference would be
                rel.append((o - off, ty, SUFFIX.sub("", t.name) if t.name.startswith(PRIVATE_SECTION) else t.name, add))
        else:
            rel.append((o - off, ty, SUFFIX.sub("", sym.name), add))
    return data, sorted(rel)


def read_symbols(path):
    """{name: {kind, size, bytes, rel, bind}} of the defined function / object symbols of an object file."""
    elf = _elfmini.Elf(path)
    out = {}
    for y in elf.symbols:
        if y.type in (STT_FILE, STT_SECTION) or not y.name or y.shndx == 0 or y.shndx == SHN_ABS or (y.shndx > 0xFF00 and y.shndx != SHN_COMMON):
            continue
        if y.name.startswith((".L", "$")):
            continue
        local = y.bind == _elfmini.STB_LOCAL
        name = SUFFIX.sub("", y.name) if local else y.name
        if y.shndx == SHN_COMMON:
            out[name] = {"kind": "common", "size": y.size, "bytes": None, "rel": [], "bind": "global"}
            continue
        sec = elf.sections[y.shndx]
        kind = "text" if sec.flags & SHF_EXECINSTR else ("bss" if sec.type == _elfmini.SHT_NOBITS else "data")
        data, rel = content(elf, y.shndx, y.value, y.size) if kind != "bss" else (None, [])
        out[name] = {"kind": kind, "size": y.size, "bytes": data, "rel": rel, "bind": "local" if local else "global"}
    return out


def short(name):
    """A relocation target for one line: a string literal is cut and its newlines are written out."""
    return name.replace("\n", "\\n")[:40]


def first_diff(a, b):
    """One-line cause of the first difference of two symbol records, None when equal."""
    if a["kind"] != b["kind"]:
        return "section kind %s vs %s" % (a["kind"], b["kind"])
    if a["size"] != b["size"]:
        return "size 0x%x vs 0x%x" % (a["size"], b["size"])
    if a["bytes"] != b["bytes"]:
        i = next(i for i, (x, y) in enumerate(zip(a["bytes"], b["bytes"])) if x != y)
        if a["kind"] == "text":
            i &= ~3
            return "text word +0x%x: %s vs %s" % (i, a["bytes"][i:i + 4].hex(), b["bytes"][i:i + 4].hex())
        return "byte +0x%x 0x%02x vs 0x%02x" % (i, a["bytes"][i], b["bytes"][i])
    if a["rel"] != b["rel"]:
        for x, y in zip(a["rel"], b["rel"]):
            if x != y:
                return "relocation +0x%x %s%+d vs %s%+d" % (x[0], short(x[2]), x[3], short(y[2]), y[3])
        return "relocation count %d vs %d" % (len(a["rel"]), len(b["rel"]))
    if a["bind"] != b["bind"]:
        return "binding %s vs %s" % (a["bind"], b["bind"])
    return None


def pp_cause(root, rel, tmp):
    """First line of the preprocessed text that differs between the versions: which header arm is taken (a hint, not a proof)."""
    texts = []
    for v in ("GFZE01", "GFZP01"):
        o = os.path.join(tmp, v + ".i")
        if gcc(root, v, rel, o, "E", tmp)[0] != 0:
            return None
        texts.append([ln.rstrip() for ln in open(o, errors="replace") if ln.strip()])
    for ln in difflib.unified_diff(texts[0], texts[1], lineterm="", n=0):
        if ln[:1] in "-+" and ln[:3] not in ("---", "+++"):
            return "pp: " + ln[:90]
    return "pp: identical"


def compare_file(args):
    """Compile src-relative `rel` for both versions and compare. -> {file, status same|differs|nocompile, rows}."""
    root, rel = args
    with tempfile.TemporaryDirectory() as tmp:
        objs, bad = {}, []
        for v in ("GFZE01", "GFZP01"):
            o = os.path.join(tmp, v + ".o")
            rc, err = gcc(root, v, rel, o, "c", tmp)
            if rc != 0:
                bad.append("%s: %s" % (v, err))
            else:
                objs[v] = read_symbols(o)
        if bad:
            return {"file": rel, "status": "nocompile", "rows": [{"symbol": "*", "kind": "-", "bind": "global", "cause": "does not compile: " + "; ".join(bad)}]}
        e, p = objs["GFZE01"], objs["GFZP01"]
        rows = []
        for sym in sorted(set(e) | set(p)):
            one = e.get(sym) or p.get(sym)
            if sym not in e or sym not in p:
                rows.append({"symbol": sym, "kind": one["kind"], "bind": one["bind"], "usa": e[sym]["size"] if sym in e else None,
                             "pal": p[sym]["size"] if sym in p else None, "cause": "only in " + ("USA" if sym in e else "PAL")})
                continue
            c = first_diff(e[sym], p[sym])
            if c:
                rows.append({"symbol": sym, "kind": e[sym]["kind"], "bind": e[sym]["bind"], "usa": e[sym]["size"], "pal": p[sym]["size"], "cause": c})
        if rows:
            hint = pp_cause(root, rel, tmp)
            for r in rows:
                if hint:
                    r["cause"] += "  (%s)" % hint
        return {"file": rel, "status": "differs" if rows else "same", "rows": rows}


def read_json(path):
    return json.load(open(path)) if os.path.exists(path) else {}


def context(root):
    """What the classification needs: {units: {file: {module, weak}}, built: {file: why}, owners: {module: {symbol}}}."""
    rep = read_json(os.path.join(root, "docs", "pal_fallback_units.json"))
    units = {}
    for u in rep.get("units", []):
        # an arm file that defines a member's symbol stands in for it only as long as it does: the member is still scanned (gxData, GXInit.c)
        weak = {s["name"] for s in u["symbols"] if s["host"].get("how") == "weak_usa_fallback" or (s["host"].get("role") == "arm" and s["host"].get("file") != u["file"])}
        units["src/" + u["file"]] = {"module": u["module"], "kind": u["kind"], "weak": weak,
                                     "strong": {s["name"] for s in u["symbols"] if str(s["host"].get("how")).startswith("strong")} - weak, "hosts": u["hosts"]}
    built = {}
    with tempfile.TemporaryDirectory() as tmp:
        out = os.path.join(tmp, "m.json")
        r = subprocess.run([sys.executable, os.path.join(root, "tools", "portable", "version_manifest.py"), "--version", "GFZP01", "--out", out], capture_output=True, text=True, cwd=root)
        man = read_json(out).get("versions", {}).get("GFZP01") if r.returncode == 0 else None
    if man is None:
        sys.exit("fallbackdiff_audit: version_manifest.py failed in %s" % root)
    for f in man["files"]:
        built["src/" + f["file"]] = "PAL manifest file"
    for f in man["arm_files"]:
        built["src/" + f["file"]] = "arm_files (names VERSION_GFZP01)"
    for f in read_json(os.path.join(root, "docs", "pal_differs.json")).get("arm_files_outside_manifest", {}):
        built.setdefault("src/" + f, "pal_differs arm_files_outside_manifest (header arm)")
    owners = {m: set(v) for m, v in read_json(os.path.join(root, "docs", "pal_ownership_GFZP01.json")).get("owners", {}).items()}
    return {"units": units, "built": built, "owners": owners}


def scope_of(ctx, file, row):
    """(scope, why) of a differing symbol of `file`: built-for-PAL / weak / pal-listed / private (see the module docstring)."""
    if row["symbol"] == "*":
        return "weak", "no object"
    if file in ctx["built"]:
        return "built-for-PAL", ctx["built"][file]
    u = ctx["units"].get(file)
    if u and row["symbol"] in u["weak"]:
        return "weak", "weak_usa_fallback symbol of the unit"
    if u and row["symbol"] in u.get("strong", ()):
        return "pal-listed", "a PAL-compiled file defines the name"
    if row["bind"] == "local":
        return "private", "static of the member"
    if u and row["symbol"] in ctx["owners"].get(u["module"], ()):
        return "pal-listed", "a PAL unit lists the name"
    return "weak", "global of the member that no PAL unit lists"


def covered_by(root, definer, symbol, pal_size, kind):
    """The definer file compiled for PAL defines the symbol (data: at the PAL size)."""
    if not definer or not os.path.exists(os.path.join(root, definer)):
        return False
    with tempfile.TemporaryDirectory() as tmp:
        o = os.path.join(tmp, "d.o")
        if gcc(root, "GFZP01", definer, o, "c", tmp)[0] != 0:
            return False
        got = read_symbols(o).get(symbol)
    return bool(got) and (kind == "text" or got["size"] == pal_size)


def uses_of(root, symbol, own):
    """Files of src/ and include/ (other than the unit itself) that name the symbol."""
    r = subprocess.run(["grep", "-rlw", "--include=*.c", "--include=*.h", "--", symbol, os.path.join(root, "src"), os.path.join(root, "include")], capture_output=True, text=True)
    return sorted(f for f in (os.path.relpath(x, root) for x in r.stdout.split()) if f != own)


def classify(root, ctx, results, known):
    """Set scope / open / covered_by (and `uses` of an open row) on every row; -> number of open rows."""
    n = 0
    for res in results:
        for r in res["rows"]:
            r["scope"], r["why"] = scope_of(ctx, res["file"], r)
            r["covered_by"] = None
            if r["scope"] == "weak":
                d = known.get(r["symbol"])
                r["covered_by"] = d if d and covered_by(root, d, r["symbol"], r.get("pal"), r.get("kind")) else None
            r["open"] = r["scope"] == "weak" and not r["covered_by"]
            if r["open"]:
                r["uses"] = uses_of(root, r["symbol"], res["file"]) if r["symbol"] != "*" else []
                n += 1
    return n


def run(root, files, jobs, ctx, known):
    with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
        results = list(ex.map(compare_file, [(root, f) for f in files]))
    return results, classify(root, ctx, results, known)


def report(results, quiet):
    for res in results:
        for r in res["rows"]:
            tag = "OPEN" if r["open"] else ("ok  " if r["scope"] == "weak" else "info")
            if quiet and tag == "info":
                continue
            print("%s  %-30s %-6s %-13s %s" % (tag, r["symbol"], r["kind"], r["scope"], r["cause"]))
            print("      %s%s" % (res["file"], ("  defined for PAL in " + r["covered_by"]) if r["covered_by"] else ""))
            if r["open"] and r.get("uses"):
                print("      uses: " + ", ".join(r["uses"][:6]) + (" ..." if len(r["uses"]) > 6 else ""))


def summary(root, ctx, results, open_rows):
    c = {}
    for res in results:
        c[res["status"]] = c.get(res["status"], 0) + 1
    rows = [r for res in results for r in res["rows"]]
    by = {}
    for r in rows:
        by[r["scope"]] = by.get(r["scope"], 0) + 1
    members = sum(1 for res in results if res["file"] not in ctx["built"])
    return ("fallbackdiff_audit: %d file(s) (%d members, %d built for PAL), %d same, %d differ, %d do not compile; %d row(s): %s; %d weak row(s) open" %
            (len(results), members, len(results) - members, c.get("same", 0), c.get("differs", 0), c.get("nocompile", 0), len(rows),
             ", ".join("%s %d" % kv for kv in sorted(by.items())) or "none", open_rows))


SELF_CASES = [
    # (name, source text, must differ)
    ("no version arm -> same", "typedef unsigned int u32;\nu32 fzgx_selftest_obj[4];\nu32 fzgx_selftest_fn(u32 a) { return a * 3 + 1; }\n", False),
    ("BUILD_VERSION arm in a data size", "typedef unsigned int u32;\n#if BUILD_VERSION == 1\nu32 fzgx_selftest_obj[8];\n#else\nu32 fzgx_selftest_obj[4];\n#endif\n", True),
    ("VERSION_GFZP01 arm in a function", "int fzgx_selftest_fn(int a)\n{\n#ifdef VERSION_GFZP01\n    return a + 7;\n#else\n    return a + 3;\n#endif\n}\n", True),
    ("a version-only string literal",
     "const char *fzgx_selftest_s(void)\n{\n#if BUILD_VERSION == 1\n    return \"pal\";\n#else\n    return \"usa\";\n#endif\n}\n", True),
]


def selftest(root, jobs):
    bad = 0

    def check(ok, text):
        nonlocal bad
        print("%s  %s" % ("ok  " if ok else "FAIL", text))
        bad += not ok

    rel = "src/dol/data/fzgx_selftest.c"
    for name, text, must in SELF_CASES:
        OVERRIDE[rel] = text
        res = compare_file((root, rel))
        check((res["status"] == "differs") == must, "selftest %s: %s%s" % (name, res["status"], (" (" + res["rows"][0]["cause"][:60] + ")") if res["rows"] else ""))
    del OVERRIDE[rel]
    res = compare_file((root, "src/dol/data/gxData.c"))
    hit = [r for r in res["rows"] if r["symbol"] == "gxData" and r["cause"].startswith("size 0x500 vs 0x5b8")]
    check(bool(hit), "selftest witness src/dol/data/gxData.c: " + (hit[0]["cause"][:40] if hit else res["status"]))
    # scope classes on a synthetic context
    ctx = {"units": {"src/m/a.c": {"module": "main", "weak": {"w"}, "strong": {"st"}}}, "built": {"src/m/b.c": "arm_files"}, "owners": {"main": {"listed"}}}
    for f, sym, bind, want in (("src/m/a.c", "w", "global", "weak"), ("src/m/a.c", "listed", "global", "pal-listed"), ("src/m/a.c", "s", "local", "private"), ("src/m/a.c", "st", "global", "pal-listed"),
                               ("src/m/a.c", "other", "global", "weak"), ("src/m/b.c", "w", "global", "built-for-PAL")):
        got = scope_of(ctx, f, {"symbol": sym, "bind": bind})[0]
        check(got == want, "selftest scope %s %s %s -> %s" % (f, sym, bind, got))
    # M-168 regression: the file the fix lives in, before and after
    git = subprocess.run(["git", "-C", root, "show", "%s^:src/dol/gx/GXInit.c" % FIX_REV], capture_output=True, text=True, errors="replace")
    if git.returncode != 0:
        check(False, "selftest M-168: git show %s^:src/dol/gx/GXInit.c failed: %s" % (FIX_REV, git.stderr.strip()[:80]))
    else:
        fctx = context(root)
        known = read_json(KNOWN)
        for label, text, want_open in (("GXInit.c before %s" % FIX_REV, git.stdout, 1), ("GXInit.c of the tree", None, 0)):
            if text is not None:
                OVERRIDE["src/dol/gx/GXInit.c"] = text
            results, n = run(root, ["src/dol/data/gxData.c"], jobs, fctx, known)
            OVERRIDE.pop("src/dol/gx/GXInit.c", None)
            check(n == want_open, "selftest M-168 gxData with %s: %d open row(s), expected %d (%s)" % (label, n, want_open, "OPEN, exit 1" if want_open else "covered, exit 0"))
    print("fallbackdiff_audit selftest: %s" % ("FAIL, %d case(s)" % bad if bad else "pass"))
    return 1 if bad else 0


def main():
    _usage.check_options(sys.argv, __doc__, [__file__])
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0], formatter_class=argparse.RawDescriptionHelpFormatter, epilog=__doc__)
    ap.add_argument("--jobs", type=int, default=min(8, os.cpu_count() or 4))
    ap.add_argument("--json", help="write every row to this file")
    ap.add_argument("--unit", help="only the files whose path contains this text")
    ap.add_argument("--all-units", action="store_true", help="every unit of the report, not only those with a weak USA fallback symbol")
    ap.add_argument("--root", default=ROOT, help="the tree to compile in (default: this one)")
    ap.add_argument("--known", default=KNOWN, help="the covered list ({symbol: definer-file})")
    ap.add_argument("--quiet", action="store_true", help="print only the rows that count (weak)")
    ap.add_argument("--text", help="a file whose text replaces src/<--as> in every compile (a pre-fix text from git)")
    ap.add_argument("--as", dest="as_", help="the src-relative path (REL.c) of --text")
    ap.add_argument("--list-members", action="store_true", help="print the member files and the built-for-PAL ones (no compile)")
    ap.add_argument("--selftest", action="store_true")
    a = ap.parse_args()
    root = os.path.abspath(a.root)
    if a.selftest:
        return selftest(root, a.jobs)
    if a.text:
        if not a.as_:
            ap.error("--text needs --as REL.c")
        OVERRIDE["src/" + a.as_] = open(a.text, errors="replace").read()
    ctx = context(root)
    if a.list_members:
        for f, u in sorted(ctx["units"].items()):
            if u["weak"] and not f.endswith("_regional.c"):
                print("%-13s %s%s" % ("built-for-PAL" if f in ctx["built"] else "member", f, "  (%s)" % ctx["built"][f] if f in ctx["built"] else ""))
        return 0
    # an `asm` unit has no C file (its .s is built by GNU as for every version): nothing to compile
    files = sorted(f for f, u in ctx["units"].items() if not f.endswith("_regional.c") and (a.all_units or u["weak"]) and os.path.exists(os.path.join(root, f)))
    if a.unit:
        files = [f for f in files if a.unit in f]
    results, open_rows = run(root, files, a.jobs, ctx, read_json(a.known))
    report(results, a.quiet)
    print(summary(root, ctx, results, open_rows))
    if a.json:
        json.dump({"results": results, "open": open_rows}, open(a.json, "w"), indent=1, default=str)
    return 1 if open_rows else 0


if __name__ == "__main__":
    sys.exit(main())
