#!/usr/bin/env python3
"""usabytes_audit.py: for the data names a USA-only member defines, compare the USA bytes with the PAL bytes (M-164, residue of the PAL link).

  python3 tools/portable/usabytes_audit.py [--module main_rel] [--member SUBSTR] [--out FILE.json] [--rows] [--unread] [--differs] [--pal-build DIR] [--usa-build DIR]
  python3 tools/portable/usabytes_audit.py --selftest

The Switch port links PAL from the PAL fragments plus the USA objects the PAL build does not compile (the "USA fallback" members: the compile files of
the USA manifest that `version_manifest.py --version GFZP01` does not list). A fallback member defines its names with USA bytes. When PAL's
symbols.txt has the same name (PAL reuses the USA names at the PAL addresses) and no PAL source defines it, the PAL link gets the USA bytes
under a PAL name. This tool says, for each such data name, whether that is harmless:

  member      the USA MWCC object (build/GFZE01/src/<file>.o) of every compile file of the USA manifest that PAL does not compile, `--module`
              restricted; its defined global names in data sections (.rodata .data .bss .sdata* .sbss*; not .text, not locals)
  residue     the name is in no unit of docs/pal_fallback_units.json and no PAL compile file defines it on the host: `pal_definer` is true when the name
              has a row in `defs` of docs/pal_ownership_GFZP01.json, or its module `owners` list it and `listed_not_defined` does not (a single owner
              that defines it has no `defs` row: the port's "no definer in defs" count includes those, they are NOT residue). Residue = the USA
              member's bytes are the only host definition (`pal_definer` false). `pal_definer` also counts a definition `T obj __asm__("lbl_x") = ..;` of a file compiled for GFZP01 (class 42: the label is the
              defined name, load.c's `load_run`; `asm_label_definers`; the table `defs` joins by the C name and has no row for it): the row says `pal_definer_by` `asm_label`
              and the files. A preprocessor arm is not evaluated: a definition only in an arm PAL does not compile still counts
  USA / PAL   address and size from the retail split objects (build/GFZE01/<module>/obj, build/GFZP01/<module>/obj: dtk's objects hold the bytes and
              the relocations) and the address from symbols.txt; PAL lines carry no size, the object does
  verdict     no_pal_symbol  the name is not in PAL's symbols.txt (USA-only name)
              no_pal_object  symbols.txt has it but no PAL object defines it with a size
              section_differs  another section (.data / .rodata) in PAL
              size_differs   same name, other size
              bytes_differ   same size; some word differs. Words with a relocation are compared by the relocation's target NAME (+ addend, type),
                             never by the bytes the object stores there; the other bytes are compared raw. `diff` gives the first offset and counts
              equal          same bytes (and .bss: same size)
  readers     `pal_readers`: how many files compiled for GFZP01 name the symbol (a word search over the PAL compile files of docs/pal_ownership_GFZP01.json
              `files` and the manifest's `arm_files`, which the port compiles with PAL's defines: the definers are among them), `pal_reader_files` the first
              few. A residue row with 0 readers is one nobody on the PAL side reads or writes: the USA bytes under that name cannot be seen by PAL code
              (`--unread` prints only those residue rows; the summary counts them). The word search ignores comments and plain `extern T name;`
              declarations (a declaration nobody reads is no reader: spline_e_pal37_regional.c declares five USA strings it never names again); it
              sees a name in code or a macro. A file that reaches the object only through another name (an `__asm__("name")` label is a name; a
              `FZGX_OWNER` alias is not) is missed
  shift       PAL address - USA address (same section). `run` numbers the maximal runs of consecutive names (USA order inside the member) with one
              delta; `agrees` is true when the previous or next name has the same delta, false for a name whose delta stands alone (not shifted
              with its neighbours: PAL may keep another object under that name)

--differs (round 19, M-164): READ-DIFFERS lines for every name the PAL link takes from the USA member (no PAL compile file defines it: `pal_definer` false) whose bytes,
size or section differ from PAL's object and that a PAL-compiled file names (`pal_readers` > 0), the names of the fallback report included. `--rows` lists residue
names only, and a name that sits in a unit of docs/pal_fallback_units.json is not residue: M-164's `lbl_1_data_7C0` (the submode table, 200 entries of 0x2C bytes
in USA against PAL's 201) was in the report as `data/unknown, bytes are not compared` and no listing of this tool showed it. The count on HEAD is printed on the last line;
each row is a USA object under a PAL name that PAL code reads at another size or content. Read rows are recorded in
tools/portable/usabytes_triage.json ({module, name, usa_size, pal_size, verdict `harmless`|`held`, why}; round 900 judged all 60 rows of the 15 modules): `--differs`
prints the unjudged rows and the `held` ones, `--all` the judged harmless ones too, `--no-triage` none as judged. An entry matches only the same two sizes, so a
resized object comes back unjudged; a new PAL-side declaration or access behind an unchanged pair of sizes is NOT seen (re-read the row when a PAL file starts to use
it). An entry of an audited module with no row is printed as stale. The default module is main_rel only: pass every module of build/GFZP01 for the whole list.
`--pal-build` defaults to this tree's build/GFZP01 when it holds <module>/obj, else to the checkout a work copy was made from (its `orig` link points into it; read only).

--out writes {tool_version, summary, members[], names[]} as JSON (every name, with the residue flag); stdout prints the per-member table
(--rows also prints one line per residue name that is not `equal`, with its reader count). The tool writes only --out (the selftest also rewrites its small fixture objects under the ignored
.fzgx/portable/usabytes_selftest/) and exits 0 when it ran (a missing input is an error exit). It reads build/GFZP01/<module>/obj, which a work copy lacks: --pal-build takes the main tree (read-only). `--selftest` runs synthetic
cases for the comparison, the shift runs and the verdict order, and a mutant of the comparison (raw bytes, no relocation targets) that the cases
must catch."""
import collections
import json
import re
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import _elfmini  # noqa: E402
import _usage  # noqa: E402

ROOT = HERE.parents[1]
TOOL_VERSION = 1
LINE = re.compile(r"^(?P<name>\S+)\s*=\s*(?P<sec>\.\w+):0x(?P<addr>[0-9A-Fa-f]+);\s*//(?P<attrs>.*)$")
DATA_SECS = (".rodata", ".data", ".bss", ".sdata", ".sbss", ".sdata2", ".sbss2", ".ctors", ".dtors")
RELOC_WIDTH = {4: 2, 5: 2, 6: 2}   # R_PPC_ADDR16_LO / HI / HA; every other type is a 32-bit word
VERDICT_ORDER = ["equal", "bytes_differ", "size_differs", "section_differs", "no_pal_object", "no_pal_symbol"]


def read_symbols(path):
    """{name: {sec, addr, size|None}} of a dtk symbols.txt (first line of a name wins)"""
    out = collections.OrderedDict()
    for line in Path(path).read_text().splitlines():
        m = LINE.match(line)
        if m and m["name"] not in out:
            s = re.search(r"\bsize:0x([0-9A-Fa-f]+)", m["attrs"])
            out[m["name"]] = {"sec": m["sec"], "addr": int(m["addr"], 16), "size": int(s[1], 16) if s else None}
    return out


UNIT = re.compile(r"^(?P<path>\S+):\s*$")
SECTION = re.compile(r"^\s+(?P<sec>\.\w+)\s+start:0x(?P<lo>[0-9A-Fa-f]+) end:0x(?P<hi>[0-9A-Fa-f]+)")
AUTO = re.compile(r"^auto_\d+_(?P<addr>[0-9A-F]+)_(?P<sec>\w+)\.o$")


def read_splits(path):
    """{unit path: {section: (start, end)}} of a dtk splits.txt"""
    out, cur = {}, None
    for line in Path(path).read_text().splitlines():
        m = UNIT.match(line)
        if m and not line.startswith(("\t", " ")):
            cur = out.setdefault(m["path"], {})
            continue
        m = SECTION.match(line)
        if m and cur is not None:
            cur[m["sec"]] = (int(m["lo"], 16), int(m["hi"], 16))
    return out


class Objects:
    """The defined global data symbols of every dtk split object under `directory`, with their REL address. The object directory also holds objects of
    older splits (dtk never deletes them: `auto_03_000084F0_rodata.o` from a layout that no longer exists, built days before the current
    splits.txt), so a symbol of an object counts only at the address its unit really has: unit start (the `auto_NN_ADDR_<sec>` file name, or the
    section start of the unit in splits.txt) + offset. `get(name, addr)` returns the definition at the address symbols.txt gives, or None."""

    def __init__(self, directory, splits_txt):
        self.index = collections.defaultdict(list)
        self.stale = 0
        self._elfs = collections.OrderedDict()
        units = read_splits(splits_txt)
        explicit = collections.defaultdict(list)
        for ranges in units.values():
            for sec, (lo, hi) in ranges.items():
                explicit[sec].append((lo, hi))
        base = Path(directory)
        for p in sorted(base.rglob("*.o")):
            rel = p.relative_to(base).as_posix()
            m = AUTO.match(rel)
            e = _elfmini.Elf(p)
            if m:
                sec = "." + m["sec"]
                lo = int(m["addr"], 16)
                section = e.find(sec)
                # dtk makes an auto unit only for a gap between explicit units: one that overlaps an explicit unit belongs to an older layout
                if section is None or any(a < lo + section.size and lo < b for a, b in explicit.get(sec, ())):
                    self.stale += 1
                    continue
                starts = {sec: lo}
            else:
                ranges = units.get(rel[:-2] + ".c")
                if ranges is None:
                    self.stale += 1
                    continue
                starts = {sec: lo for sec, (lo, _hi) in ranges.items()}
            for y in e.symbols:
                if (y.bind in (_elfmini.STB_GLOBAL, _elfmini.STB_WEAK) and y.name and 0 < y.shndx < 0xFF00
                        and y.type in (0, _elfmini.STT_OBJECT)):
                    sec = e.sections[y.shndx].name
                    if sec.startswith(DATA_SECS) and sec in starts:
                        self.index[y.name].append((str(p), y.shndx, y.value, y.size, starts[sec] + y.value))

    def elf(self, path):
        if path in self._elfs:
            self._elfs.move_to_end(path)
        else:
            self._elfs[path] = _elfmini.Elf(path)
            if len(self._elfs) > 48:
                self._elfs.popitem(last=False)
        return self._elfs[path]

    def get(self, name, addr):
        """{sec, size, data, relocs[(off, type, target, addend)]} of `name` defined at REL address `addr`, or None"""
        hit = [d for d in self.index.get(name, ()) if d[4] == addr]
        if not hit:
            return None
        path, shndx, off, size, _abs = hit[0]
        e = self.elf(path)
        sec = e.sections[shndx]
        rel = []
        for roff, typ, sidx, add in e.relocs(shndx):
            if off <= roff < off + max(size, 1):
                t = e.symbols[sidx]
                # a local / section symbol has no name that means the same in both builds: keep it visible as "@section"
                tok = t.name if t.name and t.bind != _elfmini.STB_LOCAL and t.type != _elfmini.STT_SECTION else "@" + (
                    e.sections[t.shndx].name if 0 < t.shndx < len(e.sections) else "?")
                rel.append((roff - off, typ, tok, add))
        return {"sec": sec.name, "size": size, "bss": sec.type == _elfmini.SHT_NOBITS,
                "data": b"" if sec.type == _elfmini.SHT_NOBITS else bytes(e.data(sec)[off:off + size]), "relocs": sorted(rel)}


def masked(obj):
    """the data of `obj` with the bytes under its relocations zeroed (the object stores an addend or nothing there)"""
    b = bytearray(obj["data"])
    for off, typ, _t, _a in obj["relocs"]:
        for i in range(off, min(off + RELOC_WIDTH.get(typ, 4), len(b))):
            b[i] = 0
    return bytes(b)


def compare(usa, pal, by_target=True, same_target=None):
    """verdict of one name given the USA and PAL entries (dicts as Objects.get returns, or None for PAL: no object).
    `same_target(usa_token, pal_token)`: True when two relocation targets with different names are the same PAL address (a split object names a
    target by the symbol of its build: the USA name in one place, the PAL generated name in another), False when both resolve to different
    addresses, None when one of the names has no PAL address (then the diff counts as `target_unresolved`: the USA name has no PAL line)."""
    if pal is None:
        return {"verdict": "no_pal_object"}
    if usa["sec"] != pal["sec"]:
        return {"verdict": "section_differs", "usa_sec": usa["sec"], "pal_sec": pal["sec"]}
    if usa["size"] != pal["size"]:
        return {"verdict": "size_differs", "usa_size": usa["size"], "pal_size": pal["size"]}
    if usa["bss"] or pal["bss"]:
        return {"verdict": "equal", "note": "bss: same size, zeros"} if usa["bss"] == pal["bss"] else {"verdict": "section_differs"}
    if by_target:
        ua, pa = masked(usa), masked(pal)
        ur, pr = {r[0]: r for r in usa["relocs"]}, {r[0]: r for r in pal["relocs"]}
    else:
        ua, pa, ur, pr = usa["data"], pal["data"], {}, {}
    diffs = [o for o in range(0, len(ua), 4) if ua[o:o + 4] != pa[o:o + 4]]
    renamed, unresolved = 0, set()
    for o in set(ur) | set(pr):
        a, b = ur.get(o), pr.get(o)
        if a == b:
            continue
        if a and b and same_target and a[1] == b[1] and a[3] == b[3] and a[2] != b[2]:
            verdict = same_target(a[2], b[2])
            if verdict:
                renamed += 1
                continue
            if verdict is None:
                unresolved.add(o - o % 4)
        diffs.append(o - o % 4)
    words = sorted(set(diffs))
    if not words:
        out = {"verdict": "equal", "reloc_words": len(usa["relocs"])}
        if renamed:
            out["renamed_targets"] = renamed
        return out
    kinds = collections.Counter(("target_unresolved" if w in unresolved else "target") if (ur.get(w) or pr.get(w)) else "value" for w in words)
    ex = []
    for w in words[:2]:
        a, b = ur.get(w), pr.get(w)
        ex.append({"off": w, "usa": "%s%+d" % (a[2], a[3]) if a else ua[w:w + 4].hex(), "pal": "%s%+d" % (b[2], b[3]) if b else pa[w:w + 4].hex()})
    return {"verdict": "bytes_differ", "diff": {"first": words[0], "words": len(words), "of": (len(ua) + 3) // 4, "kinds": dict(kinds), "examples": ex}}


def shift_runs(rows):
    """rows = [(usa_addr, delta or None)] sorted by usa_addr -> [{delta, run, run_len, agrees}] in the same order (None rows -> None).
    A run is a maximal sequence of consecutive rows (rows without a PAL address are skipped) with one delta."""
    live = [i for i, (_a, d) in enumerate(rows) if d is not None]
    out = [None] * len(rows)
    run, start = -1, 0
    for k, i in enumerate(live):
        if k == 0 or rows[live[k - 1]][1] != rows[i][1]:
            run += 1
            start = k
        out[i] = {"delta": rows[i][1], "run": run, "run_len": 0, "agrees": False}
    k = 0
    while k < len(live):
        j = k
        while j + 1 < len(live) and rows[live[j + 1]][1] == rows[live[k]][1]:
            j += 1
        for q in range(k, j + 1):
            out[live[q]]["run_len"] = j - k + 1
            out[live[q]]["agrees"] = j > k
        k = j + 1
    return out


AUTO_NAME = re.compile(r"^(?:lbl|fn|jumptable)_(?:\d+_)?(?:(?:rodata|data|bss|sdata2?|sbss2?)_)?([0-9A-F]{1,8})$")


def all_symbols(version):
    """{name: (module, sec, addr)} of every symbols.txt of `version` (first line of a name wins; REL addresses are module relative)"""
    table = {}
    base = ROOT / "config" / version
    for f in sorted(base.glob("*/symbols.txt")) + [base / "symbols.txt"]:
        if f.exists():
            mod = f.parent.name if f.parent != base else "main"
            for n, d in read_symbols(f).items():
                table.setdefault(n, (mod, d["sec"], d["addr"]))
    return table


def shift_table(usa, pal):
    """{(module, sec): ([usa addrs], [deltas])} of the names both builds list in one section: PAL address - USA address, in USA order"""
    rows = collections.defaultdict(list)
    for n, (m, sec, a) in usa.items():
        q = pal.get(n)
        if q and q[0] == m and q[1] == sec:
            rows[(m, sec)].append((a, q[2] - a))
    out = {}
    for k, v in rows.items():
        v.sort()
        out[k] = ([a for a, _ in v], [d for _, d in v])
    return out


def region_delta(table, module, sec, addr):
    """the delta both neighbours (the listed names just below and just above `addr`) agree on, else None"""
    import bisect
    t = table.get((module, sec))
    if not t:
        return None
    addrs, deltas = t
    k = bisect.bisect_right(addrs, addr)
    if k == 0 or k == len(addrs):
        return None
    return deltas[k - 1] if deltas[k - 1] == deltas[k] else None


def pal_resolver():
    """same_target(usa_token, pal_token) for compare(): True / False / None (see compare). The PAL token is a name of PAL's symbols.txt or a generated
    name (its suffix is the PAL address). The USA token is the PAL address of the same name in PAL's symbols.txt; when PAL has no line for it, its USA
    address moved by the shift both neighbours of its section agree on (an object PAL's config does not name, but that the shifted layout keeps)."""
    usa, pal = all_symbols("GFZE01"), all_symbols("GFZP01")
    shifts = shift_table(usa, pal)

    def pal_addr(tok):
        if tok in pal:
            return pal[tok][1:]
        m = AUTO_NAME.match(tok)
        return ("?", int(m[1], 16)) if m else None

    def usa_as_pal(tok):
        if tok in pal:
            return pal[tok][1:]
        if tok in usa:
            m, sec, a = usa[tok]
            d = region_delta(shifts, m, sec, a)
            return (sec, a + d) if d is not None else None
        return None

    def same(a, b):
        x, y = usa_as_pal(a), pal_addr(b)
        if x is None or y is None:
            return None
        # a generated name has no section ("?"): its suffix is the address, which is all it says
        return x[1] == y[1] and (x[0] == y[0] or "?" in (x[0], y[0]))
    return same


def member_files(units, frags, version="GFZP01"):
    """[(module, compile file, [unit sources])] of the USA manifest that `version` does not compile (version_manifest.py's own selection)"""
    import version_manifest as vm
    versions = vm.versions_of_configure()
    per_tu = collections.Counter(u["tu"] for u in units if u.get("tu"))
    chosen = {(u["module"], vm.compile_file(u, collections.Counter({u["tu"]: 1}) if f and u.get("tu") else per_tu)[0])
              for u, f in vm.selected(version, versions, units, frags)}
    rows = collections.OrderedDict()
    for u in units:
        if u.get("status") != "matching":
            continue
        f, kind = vm.compile_file(u, per_tu)
        if kind == "asm" or (u["module"], f) in chosen:
            continue
        rows.setdefault((u["module"], f), []).append(u["source"])
    return [(m, f, s) for (m, f), s in rows.items()]


IDENT = re.compile(r"[A-Za-z_]\w*")
COMMENT = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
EXTERN = re.compile(r"^[ \t]*extern\b[^;{}()]*;[ \t]*$", re.M)   # a plain `extern T name[N];` declaration (no initialiser, no function)


def code_words(text):
    """the identifiers a file USES: its text without comments and without the plain extern declarations (a declaration nobody reads is no reader)"""
    return set(IDENT.findall(EXTERN.sub("", COMMENT.sub(" ", text))))


def pal_reader_index(names, texts, by_substring=False):
    """{name: [file]} for `names`: the files of `texts` ({file: source text}) that contain the name as a whole identifier. `by_substring` is the mutant
    the selftest must catch (`lbl_1_bss_26C6` is a prefix of `lbl_1_bss_26C68`, not a reader of it)."""
    out = {n: [] for n in names}
    for f, text in texts.items():
        if by_substring:
            for n in names:
                if n in text:
                    out[n].append(f)
        else:
            for n in code_words(text) & out.keys():
                out[n].append(f)
    return {n: sorted(v) for n, v in out.items()}


def pal_compile_texts():
    """{file: text} of every source file compiled for GFZP01: `files` of the ownership table (asm units have no C) and the manifest's arm files"""
    import version_manifest as vm
    versions, units, frags = vm.load()
    manifest, _problems = vm.build(versions, units, frags)
    own = json.loads(Path(ROOT / "docs/pal_ownership_GFZP01.json").read_text())
    files = {f["file"] for f in own["files"] if f["kind"] != "asm"} | {f["file"] for f in manifest["versions"]["GFZP01"]["arm_files"]}
    return {f: (ROOT / "src" / f).read_text(errors="replace") for f in sorted(files) if (ROOT / "src" / f).exists()}


ASM_LABEL = re.compile(r'__asm__\s*\(\s*"(?P<label>[A-Za-z_]\w*)"\s*\)')
DECLARED = re.compile(r"([A-Za-z_]\w*)\s*(?:\[[^\[\]]*\]\s*)*\Z")


DECL_BRACKETS = re.compile(r"\[[^\[\]]*\]|__attribute__.*")


def asm_declared(line):
    """[(declared C name, label)] of the `NAME[..] __asm__("label")` declarators of one line (the text before the asm is cut at its last 200 characters: a linear scan)"""
    out = []
    for m in ASM_LABEL.finditer(line):
        d = DECLARED.search(line[max(0, m.start() - 200):m.start()])
        if d:
            out.append((d.group(1), m.group("label")))
    return out


def asm_label_definers(texts):
    """{label: [file]} of the objects a file of `texts` ({file: source}) DEFINES under a retail symbol name: `T obj __asm__("lbl_x") = ..;` (the label is the
    defined name, class 42: load.c's `load_run`) or `extern T alias __asm__("lbl_x"); ... T alias = ..;` (the later definition inherits the label). The ownership
    table has no `defs` row for them (its generator joins by the C name). A declaration with `extern`, a function declaration and a `static` object define no
    global symbol, and a comment is no text. Preprocessor arms are not evaluated: a definition only in an arm another version compiles still counts."""
    out = collections.defaultdict(set)
    for f, text in texts.items():
        if "__asm__" not in text:
            continue
        lines = COMMENT.sub(lambda m: "\n" * m.group(0).count("\n"), text).splitlines()
        alias = {}
        for ln in lines:
            head = ln.lstrip()
            if "__asm__" not in ln or head.startswith("static"):
                continue
            for name, label in asm_declared(ln):
                if head.startswith("extern"):
                    alias[name] = label
                else:
                    out[label].add(f)
        if not alias:
            continue
        for ln in lines:
            # a definition starts in column 0 with a type and names the alias last before `=` / `;` (an indented `alias = 1;` inside a function is a use)
            if not ln[:1].isalpha() and ln[:1] != "_" or ln.startswith(("extern", "static")):
                continue
            head = DECL_BRACKETS.sub("", ln.split("=")[0].split(";")[0]).split()
            if len(head) > 1 and "(" not in head[-1] and head[-1].lstrip("*") in alias:
                out[alias[head[-1].lstrip("*")]].add(f)
    return {k: sorted(v) for k, v in out.items()}


def is_pal_definer(module, name, defs, owners, not_defined, asm_defs):
    """true when a PAL file defines `name`: a `defs` row, an owner that defines it, or a definition under that name as an `__asm__` label"""
    return name in defs or (name in owners and "%s:%s" % (module, name) not in not_defined) or name in asm_defs


def member_names(obj_path):
    """[(name, section)] global data definitions of one MWCC member object"""
    e = _elfmini.Elf(obj_path)
    return [(y.name, e.sections[y.shndx].name) for y in e.symbols
            if y.bind in (_elfmini.STB_GLOBAL, _elfmini.STB_WEAK) and y.name and 0 < y.shndx < 0xFF00 and y.type in (0, _elfmini.STT_OBJECT)
            and e.sections[y.shndx].name.startswith(DATA_SECS)]


def run(modules, usa_build, pal_build, member_filter=None, ownership=None, fallback=None, log=print, texts=None):
    import version_manifest as vm
    versions, units, frags = vm.load()
    own = json.loads(Path(ownership or ROOT / "docs/pal_ownership_GFZP01.json").read_text())
    fb = json.loads(Path(fallback or ROOT / "docs/pal_fallback_units.json").read_text())
    fb_names = {(u["module"], s["name"]) for u in fb["units"] for s in u["symbols"]}
    not_defined = set(own["listed_not_defined"])
    texts = pal_compile_texts() if texts is None else texts
    asm_defs = asm_label_definers(texts)
    members = []
    names = []
    missing = []
    same_target = pal_resolver()
    for module in modules:
        usa_sym = read_symbols(ROOT / "config/GFZE01" / module / "symbols.txt")
        pal_sym = read_symbols(ROOT / "config/GFZP01" / module / "symbols.txt")
        if not (Path(pal_build) / module / "obj").is_dir():
            raise SystemExit("usabytes_audit: %s/%s/obj is missing (a work copy has no PAL build: pass --pal-build <main tree>/build/GFZP01)" % (pal_build, module))
        log("reading the objects of %s ..." % module)
        # the object tree is whatever the last PAL build left: units added to regional_fragments.json since are missing from its splits.txt and
        # the objects around them are of the older layout (sizes and generated names stale, bytes are the retail ones)
        pal_units = read_splits(Path(pal_build) / "splits" / module / "splits.txt")
        for u in frags:
            if u["module"] == module and u.get("pal_split") and "GFZP01" in u.get("matching_for", []) and u["source"] not in pal_units:
                missing.append(u["source"])
        usa_objs = Objects(Path(usa_build) / module / "obj", ROOT / "config/GFZE01" / module / "splits.txt")
        pal_objs = Objects(Path(pal_build) / module / "obj", Path(pal_build) / "splits" / module / "splits.txt")
        owners = own["owners"].get(module, {})
        for m, f, srcs in member_files(units, frags):
            if m != module or (member_filter and member_filter not in f):
                continue
            obj = Path(usa_build) / "src" / (f[:-2] + ".o")
            if not obj.exists():
                members.append({"module": m, "file": f, "object": None, "names": 0})
                continue
            rows = []
            for name, secname in member_names(obj):
                us = usa_sym.get(name)
                u = usa_objs.get(name, us["addr"]) if us else None
                if u is None or us is None:
                    rows.append({"name": name, "member": f, "verdict": "no_usa_object", "sec": secname})
                    continue
                ps = pal_sym.get(name)
                if ps is None:
                    # no symbols.txt line, but a PAL object of that name at the address its suffix says: a generated PAL name that equals the USA
                    # name by coincidence (the low addresses before the first shift); it is the PAL object of that address, compared as one
                    gen = AUTO_NAME.match(name)
                    hit = [d for d in pal_objs.index.get(name, ()) if gen and d[4] == int(gen[1], 16)]
                    if hit:
                        ps = {"sec": us["sec"], "addr": hit[0][4], "size": hit[0][3], "generated": True}
                row = {"name": name, "member": f, "module": m, "sec": u["sec"], "usa_addr": us["addr"], "size": u["size"],
                       "in_fallback_units": (m, name) in fb_names,
                       "pal_definer": is_pal_definer(m, name, own["defs"], owners, not_defined, asm_defs)}
                if name in asm_defs and not (name in own["defs"] or name in owners):
                    row["pal_definer_by"] = "asm_label"
                    row["pal_definer_files"] = asm_defs[name][:3]
                row["residue"] = not (row["in_fallback_units"] or row["pal_definer"])
                # the port's own population: no unit of the fallback report, no row in `defs` (a single owner has none), a PAL symbols.txt line
                row["port_pop"] = not (row["in_fallback_units"] or name in own["defs"]) and name in pal_sym
                if ps is None:
                    row["verdict"] = "no_pal_symbol"
                else:
                    p = pal_objs.get(name, ps["addr"])
                    row.update(compare(u, p, same_target=same_target))
                    row["pal_addr"] = ps["addr"]
                    if ps.get("generated"):
                        row["pal_name_generated"] = True
                    if p is not None:
                        row["pal_size"] = p["size"]
                        row["pal_sec"] = ps["sec"]
                        if ps["sec"] == u["sec"]:
                            row["delta"] = ps["addr"] - us["addr"]
                rows.append(row)
            rows.sort(key=lambda r: (r.get("sec", ""), r.get("usa_addr", 0)))
            for sec in sorted({r.get("sec", "") for r in rows}):
                sub = [r for r in rows if r.get("sec", "") == sec]
                for r, s in zip(sub, shift_runs([(r.get("usa_addr", 0), r.get("delta")) for r in sub])):
                    if s:
                        r["shift"] = {k: s[k] for k in ("run", "run_len", "agrees")}
            names.extend(rows)
            cnt = collections.Counter(r["verdict"] for r in rows)
            rc = collections.Counter(r["verdict"] for r in rows if r.get("residue"))
            deltas = collections.Counter(r["delta"] for r in rows if "delta" in r)
            members.append({"module": m, "file": f, "object": str(obj.relative_to(usa_build)) if usa_build else str(obj), "units": len(srcs), "names": len(rows),
                            "residue": sum(1 for r in rows if r.get("residue")), "verdicts": dict(cnt), "residue_verdicts": dict(rc),
                            "deltas": {("%+d" % d): n for d, n in sorted(deltas.items())}})
    readers = pal_reader_index({r["name"] for r in names}, texts)
    for r in names:
        r["pal_readers"] = len(readers[r["name"]])
        r["pal_reader_files"] = readers[r["name"]][:3]
    pop = [r for r in names if r.get("port_pop")]
    total = collections.Counter(r["verdict"] for r in names)
    res = collections.Counter(r["verdict"] for r in names if r.get("residue"))
    summary = {"pal_tree_missing_fragments": missing, "members": len(members), "names": len(names), "residue": sum(1 for r in names if r.get("residue")), "verdicts": dict(total),
               "port_population": len(pop), "port_population_owner_defined": sum(1 for r in pop if r["pal_definer"]),
               "port_population_verdicts": dict(collections.Counter(r["verdict"] for r in pop)),
               "port_population_owner_defined_verdicts": dict(collections.Counter(r["verdict"] for r in pop if r["pal_definer"])),
               "residue_verdicts": dict(res), "modules": list(modules),
               "residue_unread": sum(1 for r in names if r.get("residue") and not r["pal_readers"]),
               "residue_unread_size_differs": sum(1 for r in names if r.get("residue") and not r["pal_readers"] and r["verdict"] == "size_differs")}
    return {"tool_version": TOOL_VERSION, "summary": summary, "members": members, "names": names}


def find_pal_build(root, modules):
    """build/GFZP01 holding <module>/obj: the tree's own, else the checkout a work copy was made from (its `orig` link points into it; read only), else None"""
    root = Path(root)
    for b in (root / "build/GFZP01", (root / "orig").resolve().parent / "build/GFZP01"):
        if all((b / m / "obj").is_dir() for m in modules):
            return b
    return None


def read_differs(names):
    """the names the PAL link takes from the USA member (no PAL compile file defines them) that differ from PAL's object and that a file compiled for GFZP01 names:
    the in-fallback-unit names too, which `--rows` leaves out (the fallback report says `unknown, bytes are not compared`: M-164's `lbl_1_data_7C0`, 200 USA entries
    of 0x2C bytes against PAL's 201, was one of them and nothing listed it)"""
    return [r for r in names if not r.get("pal_definer") and r["verdict"] in ("size_differs", "bytes_differ", "section_differs", "no_pal_object") and r.get("pal_readers")]


def load_triage(path):
    entries = json.loads(Path(path).read_text()) if Path(path).exists() else []
    for e in entries:
        missing = [k for k in ("module", "name", "usa_size", "pal_size", "verdict", "why") if e.get(k) in (None, "")]
        if missing or e["verdict"] not in ("harmless", "held"):
            raise SystemExit("usabytes_audit: %s: every entry needs module, name, usa_size, pal_size, why and verdict harmless|held: %s" % (path, e))
    return entries


def apply_triage(hits, entries, modules):
    """([(row, entry or None)], stale entries): a row is judged only by an entry of the same module, name and both sizes"""
    by_key = {(e["module"], e["name"], e["usa_size"], e["pal_size"]): e for e in entries}
    out, used = [], set()
    for r in hits:
        key = (r["module"], r["name"], r.get("usa_size", r["size"]), r.get("pal_size", 0))
        out.append((r, by_key.get(key)))
        used.add(key)
    return out, [e for k, e in by_key.items() if k not in used and e["module"] in modules]


def table(rep, rows=False, unread=False, differs=False, triage=(), show_all=False):
    out = []
    s = rep["summary"]
    if s["pal_tree_missing_fragments"]:
        out.append("WARNING: %d pal_split fragment(s) of regional_fragments.json are not in the PAL build tree's splits.txt (a build older than the config): "
                   "sizes / generated names of the objects around them may be stale; rebuild PAL first for exact sizes" % len(s["pal_tree_missing_fragments"]))
    out.append("%d member objects, %d data names, %d residue (no PAL definer, in no fallback unit)" % (s["members"], s["names"], s["residue"]))
    out.append("  port population (PAL symbols.txt line, not in the fallback report, no `defs` row): %d, of which a PAL owner defines it %d, residue %d" % (
        s["port_population"], s["port_population_owner_defined"], s["port_population"] - s["port_population_owner_defined"]))
    out.append("    verdicts of the port population: %s" % ", ".join("%s %d" % kv for kv in sorted(s["port_population_verdicts"].items())))
    out.append("    ... of the owner-defined ones:   %s" % ", ".join("%s %d" % kv for kv in sorted(s["port_population_owner_defined_verdicts"].items())))
    out.append("  verdicts (all names):     %s" % ", ".join("%s %d" % (k, s["verdicts"][k]) for k in VERDICT_ORDER + ["no_usa_object"] if k in s["verdicts"]))
    out.append("  verdicts (residue names): %s" % ", ".join("%s %d" % (k, s["residue_verdicts"][k]) for k in VERDICT_ORDER + ["no_usa_object"] if k in s["residue_verdicts"]))
    out.append("  residue names no file compiled for GFZP01 names (pal_readers 0): %d, of which size_differs %d" % (s["residue_unread"], s["residue_unread_size_differs"]))
    out.append("")
    out.append("%-52s %5s %5s  %s" % ("member (residue verdicts)", "names", "resid", "verdicts / deltas"))
    for m in sorted([m for m in rep["members"] if m.get("names")], key=lambda m: -m["names"])[:60]:
        rv = " ".join("%s=%d" % (k[:6], v) for k, v in sorted(m["residue_verdicts"].items()))
        out.append("%-52s %5d %5d  %s | %s" % (m["file"][-52:], m["names"], m["residue"], rv, " ".join("%s:%d" % kv for kv in list(m["deltas"].items())[:6])))
    if rows or unread:
        out.append("")
        for r in rep["names"]:
            if r.get("residue") and r["verdict"] != "equal" and (not unread or not r["pal_readers"]):
                out.append("%s %-28s %s usa %05X pal %s readers %d %s" % (r["member"].split("/")[-1][:24], r["name"], r["verdict"], r.get("usa_addr", 0),
                           "%05X" % r["pal_addr"] if "pal_addr" in r else "-", r["pal_readers"], json.dumps(r.get("diff", ""), separators=(",", ":"))))
    if differs:
        out.append("")
        hit = read_differs(rep["names"])
        judged, stale = apply_triage(hit, triage, s["modules"])
        for r, e in judged:
            if e and e["verdict"] == "harmless" and not show_all:
                continue
            out.append("READ-DIFFERS %s %-28s %s usa 0x%X pal 0x%X readers %d %s%s" % (r["member"].split("/")[-1][:24], r["name"], r["verdict"], r.get("usa_size", r["size"]),
                       r.get("pal_size", 0), r["pal_readers"], ",".join(r["pal_reader_files"][:2]), "  (in a fallback unit)" if r.get("in_fallback_units") else ""))
            if e:
                out.append("    %s: %s" % (e["verdict"], e["why"]))
        for e in stale:
            out.append("stale triage entry (no row): %s %s" % (e["module"], e["name"]))
        n = collections.Counter(e["verdict"] if e else "unjudged" for _r, e in judged)
        out.append("read-differs: %d name(s) the PAL link takes from the USA member, that differ from PAL's object and that PAL-compiled files name; "
                   "%d judged harmless, %d held, %d unjudged" % (len(hit), n["harmless"], n["held"], n["unjudged"]))
    return "\n".join(out)


# --- selftest -----------------------------------------------------------------------------------------------------------------------

def _obj(data, relocs=(), sec=".rodata", bss=False, size=None):
    return {"sec": sec, "size": len(data) if size is None else size, "bss": bss, "data": bytes(data), "relocs": sorted(relocs)}


def _mini_elf(path, sections, symbols):
    """write a big-endian ELF32 relocatable: sections = {name: bytes}, symbols = [(name, section, value, size)] (all GLOBAL OBJECT)"""
    import struct
    names = list(sections)
    shstr = b"\0" + b"".join(n.encode() + b"\0" for n in names + [".symtab", ".strtab", ".shstrtab"])
    off = {n: shstr.index(b"\0" + n.encode() + b"\0") + 1 for n in names + [".symtab", ".strtab", ".shstrtab"]}
    strtab = b"\0"
    ents = [struct.pack(">IIIBBH", 0, 0, 0, 0, 0, 0)]
    for n, sec, val, size in symbols:
        ents.append(struct.pack(">IIIBBH", len(strtab), val, size, (1 << 4) | 1, 0, 1 + names.index(sec)))
        strtab += n.encode() + b"\0"
    symtab = b"".join(ents)
    body = b"\0" * 52
    blobs = [(sections[n], n) for n in names] + [(symtab, ".symtab"), (strtab, ".strtab"), (shstr, ".shstrtab")]
    hdrs = [struct.pack(">IIIIIIIIII", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)]
    for i, (blob, n) in enumerate(blobs):
        o = len(body)
        body += blob + b"\0" * (-len(blob) % 4)
        typ = 2 if n == ".symtab" else 3 if n in (".strtab", ".shstrtab") else 1
        link = 1 + len(names) + 1 if n == ".symtab" else 0
        hdrs.append(struct.pack(">IIIIIIIIII", off[n], typ, 2, 0, o, len(blob), link, 0, 4, 16 if n == ".symtab" else 0))
    shoff = len(body)
    body += b"".join(hdrs)
    head = b"\x7fELF\x01\x02\x01" + b"\0" * 9 + struct.pack(">HHIIIIIHHHHHH", 1, 20, 1, 0, 0, shoff, 0, 52, 0, 0, 40, len(hdrs), len(hdrs) - 1)
    Path(path).write_bytes(head + body[52:])


def selftest_objects():
    """the stale-object defect: the object tree of a split keeps objects of older layouts (`auto_03_000084F0_rodata.o`, days older than
    splits.txt) that define the same names at other addresses; the first object in path order used to win and gave another object's bytes"""
    d = ROOT / ".fzgx" / "portable" / "usabytes_selftest"
    (d / "obj" / "rel").mkdir(parents=True, exist_ok=True)
    # stale: a layout in which `lbl_x` sat at 0x84F0 + 0x10 with value 0x11111111; current: the unit rel/u.c starts at 0x8EF8, `lbl_x` at +0x0
    _mini_elf(d / "obj" / "auto_03_000084F0_rodata.o", {".rodata": bytes(16) + b"\x11\x11\x11\x11"}, [("lbl_x", ".rodata", 16, 4)])
    _mini_elf(d / "obj" / "rel" / "u.o", {".rodata": b"\x22\x22\x22\x22"}, [("lbl_x", ".rodata", 0, 4)])
    # stale again, this time at an address the current unit also has: an auto object that overlaps an explicit unit cannot be a current one
    _mini_elf(d / "obj" / "auto_03_00008EF0_rodata.o", {".rodata": bytes(8) + b"\x33\x33\x33\x33" + bytes(4)}, [("lbl_y", ".rodata", 8, 4)])
    _mini_elf(d / "obj" / "auto_03_00009000_rodata.o", {".rodata": b"\x44\x44\x44\x44"}, [("lbl_z", ".rodata", 0, 4)])
    (d / "splits.txt").write_text("Sections:\n\t.rodata     type:rodata align:16\n\nrel/u.c:\n\t.rodata     start:0x00008EF8 end:0x00008EFC align:8\n")
    o = Objects(d / "obj", d / "splits.txt")
    fails = []
    got = o.get("lbl_x", 0x8EF8)
    if not got or got["data"] != b"\x22\x22\x22\x22":
        fails.append("objects: lbl_x at 0x8EF8 must be the unit's bytes 22222222, got %s" % (got and got["data"].hex()))
    got = o.get("lbl_x", 0x8500)
    if not got or got["data"] != b"\x11\x11\x11\x11":
        fails.append("objects: the auto object's own address 0x8500 must still be found, got %s" % (got and got["data"].hex()))
    if o.get("lbl_y", 0x8EF8) is not None:
        fails.append("objects: lbl_y only exists in an auto object that overlaps rel/u.c: stale, must give None")
    got = o.get("lbl_z", 0x9000)
    if not got or got["data"] != b"\x44\x44\x44\x44":
        fails.append("objects: lbl_z lies in a real gap: its auto object must be found")
    if o.get("lbl_x", 0x8B68) is not None:
        fails.append("objects: an address no object has must give None")
    # old behaviour (first object in path order wins, no address): auto_03 sorts before rel/ and gives 11111111
    first = sorted(o.index["lbl_x"])[0]
    if first[4] == 0x8EF8:
        fails.append("objects: the fixture no longer puts the stale object first")
    return fails


def selftest():
    z = bytes(8)
    cases = [
        # (label, usa, pal, expected verdict, caught by the raw-bytes mutant?)
        ("equal bytes", _obj(b"\x3f\x80\0\0"), _obj(b"\x3f\x80\0\0"), "equal", False),
        ("one word differs", _obj(b"\x3f\x80\0\0"), _obj(b"\x40\x00\0\0"), "bytes_differ", False),
        ("size differs", _obj(b"\0" * 8), _obj(b"\0" * 12), "size_differs", False),
        ("section differs", _obj(z), _obj(z, sec=".data"), "section_differs", False),
        ("no PAL object", _obj(z), None, "no_pal_object", False),
        # same target name, the object stores a different stand-in word (dtk keeps an addend or 0 there): equal by name
        ("pointer word, stored bytes differ, same target", _obj(b"\xDE\xAD\xBE\xEF" + z, [(0, 1, "fn_1_100", 0)]),
         _obj(b"\0\0\0\0" + z, [(0, 1, "fn_1_100", 0)]), "equal", True),
        # same stored bytes, other target: a USA pointer under a PAL name
        ("pointer word, same bytes, other target", _obj(b"\0" * 4 + z, [(0, 1, "fn_1_100", 0)]),
         _obj(b"\0" * 4 + z, [(0, 1, "fn_1_104", 0)]), "bytes_differ", True),
        ("pointer word, other addend", _obj(b"\0" * 8, [(4, 1, "lbl_1_data_10", 4)]), _obj(b"\0" * 8, [(4, 1, "lbl_1_data_10", 8)]), "bytes_differ", True),
        ("bss same size", _obj(b"", sec=".bss", bss=True, size=16), _obj(b"", sec=".bss", bss=True, size=16), "equal", False),
        ("16-bit relocation masks 2 bytes only", _obj(b"\x12\x34\x56\x78", [(0, 4, "sym", 0)]), _obj(b"\x00\x00\x56\x78", [(0, 4, "sym", 0)]), "equal", True),
        ("16-bit relocation: the next 2 bytes still count", _obj(b"\x12\x34\x56\x78", [(0, 4, "sym", 0)]), _obj(b"\x12\x34\x00\x00", [(0, 4, "sym", 0)]),
         "bytes_differ", False),
    ]
    fails = []
    # targets: the same PAL address under two names is equal, two addresses differ, an unknown name is reported as unresolved
    tu, tp = _obj(b"\0" * 4, [(0, 1, "lbl_1_data_41B90", 0)]), _obj(b"\0" * 4, [(0, 1, "lbl_1_data_4ADBC", 0)])
    for label, ans, want, kinds in (("same address under two names", True, "equal", None), ("two addresses", False, "bytes_differ", {"target": 1}),
                                    ("a name without a PAL address", None, "bytes_differ", {"target_unresolved": 1})):
        got = compare(tu, tp, same_target=lambda a, b, ans=ans: ans)
        if got["verdict"] != want or (kinds and got["diff"]["kinds"] != kinds):
            fails.append("%s: want %s %s, got %s" % (label, want, kinds, got))
        if compare(tu, tp)["verdict"] != "bytes_differ":
            fails.append("%s: without same_target the names differ" % label)
    for label, u, p, want, caught in cases:
        got = compare(u, p)["verdict"]
        if got != want:
            fails.append("%s: want %s, got %s" % (label, want, got))
        mut = compare(u, p, by_target=False)["verdict"]
        if (mut != want) != caught:
            fails.append("%s: the raw-bytes mutant %s (case expects it to be %s)" % (label, "differs" if mut != want else "agrees", "caught" if caught else "silent"))
    # shift runs: 4 names at +0x10, one alone at +0x20, two at +0x10 again, one without PAL address in between (skipped, does not break the run)
    rows = [(0, 16), (4, 16), (8, None), (12, 16), (16, 32), (20, 16), (24, 16)]
    s = shift_runs(rows)
    want = [(0, 3, True), (0, 3, True), None, (0, 3, True), (1, 1, False), (2, 2, True), (2, 2, True)]
    got = [None if x is None else (x["run"], x["run_len"], x["agrees"]) for x in s]
    if got != want:
        fails.append("shift_runs: want %s, got %s" % (want, got))
    fails += selftest_objects()
    sh = shift_table({"a": ("m", ".data", 0x10), "b": ("m", ".data", 0x20), "c": ("m", ".data", 0x30)},
                     {"a": ("m", ".data", 0x20), "b": ("m", ".data", 0x30), "c": ("m", ".data", 0x48)})
    if region_delta(sh, "m", ".data", 0x15) != 0x10 or region_delta(sh, "m", ".data", 0x25) is not None or region_delta(sh, "m", ".data", 0x5) is not None:
        fails.append("region_delta: agreeing neighbours give the delta, disagreeing or edge give None")
    # the verdict of a name whose PAL symbol exists but whose delta stands alone is still decided by the bytes (shift is independent)
    if shift_runs([])  != []:
        fails.append("shift_runs: empty input")
    # readers: a whole identifier counts, a longer name that contains it does not; the substring mutant must be caught; a name nobody mentions has none
    texts = {"a.c": "u16 lbl_1_bss_26C68; void f(void) { lbl_1_bss_26C68 = 0; }", "b.c": "extern u8 lbl_1_bss_26C6; /* lbl_1_bss_26C68_x */\nvoid g(void) { lbl_1_bss_26C6 = 1; }",
             "c.c": "extern char lbl_1_data_3E9C8[7]; /* .data 0x3e9d0 size 0x8 */\n// lbl_1_data_3E9C8\n"}
    want = {"lbl_1_bss_26C68": ["a.c"], "lbl_1_bss_26C6": ["b.c"], "lbl_1_bss_9999": [], "lbl_1_data_3E9C8": []}
    got = pal_reader_index(set(want), texts)
    if got != want:
        fails.append("pal_reader_index: want %s, got %s" % (want, got))
    if pal_reader_index(set(want), texts, by_substring=True) == want:
        fails.append("pal_reader_index: the substring mutant agrees with the word search (the cases cannot tell them apart)")
    # --differs: a name in a fallback unit (not residue) that differs and is read is listed; a PAL-defined one, an equal one and an unread one are not
    rows = [{"name": "a", "pal_definer": False, "in_fallback_units": True, "residue": False, "verdict": "size_differs", "pal_readers": 2},
            {"name": "b", "pal_definer": True, "in_fallback_units": False, "residue": False, "verdict": "size_differs", "pal_readers": 2},
            {"name": "c", "pal_definer": False, "in_fallback_units": False, "residue": True, "verdict": "equal", "pal_readers": 2},
            {"name": "d", "pal_definer": False, "in_fallback_units": False, "residue": True, "verdict": "bytes_differ", "pal_readers": 0},
            {"name": "e", "pal_definer": False, "in_fallback_units": False, "residue": True, "verdict": "bytes_differ", "pal_readers": 1},
            {"name": "f", "pal_definer": False, "in_fallback_units": False, "residue": True, "verdict": "no_pal_symbol", "pal_readers": 3}]
    if [r["name"] for r in read_differs(rows)] != ["a", "e"]:
        fails.append("read_differs: want a (in a fallback unit) and e (residue), got %s" % [r["name"] for r in read_differs(rows)])
    if [r["name"] for r in rows if r.get("residue") and r["verdict"] != "equal" and r["pal_readers"]] == [r["name"] for r in read_differs(rows)]:
        fails.append("read_differs: the residue-only listing (`--rows`) agrees with it, the in-fallback-unit case does not tell them apart")
    # the triage: a row is judged only at the same module, name and both sizes; an entry with no row is stale, one of a module not audited is not
    hit = [{"module": "m", "name": "a", "size": 4, "pal_size": 8}, {"module": "m", "name": "b", "size": 4, "pal_size": 12}, {"module": "n", "name": "a", "size": 4, "pal_size": 8}]
    entry = lambda mod, name, pal: {"module": mod, "name": name, "usa_size": 4, "pal_size": pal, "verdict": "harmless", "why": "x"}
    judged, stale = apply_triage(hit, [entry("m", "a", 8), entry("m", "b", 8), entry("m", "gone", 8), entry("o", "gone", 8)], ["m", "n"])
    if [e is not None for _r, e in judged] != [True, False, False] or sorted(e["name"] for e in stale) != ["b", "gone"]:
        fails.append("apply_triage: want row a of m judged only and b, gone stale; got %s / %s" % ([e is not None for _r, e in judged], [e["name"] for e in stale]))
    # the PAL object tree of a work copy is its origin's (the `orig` link), the tree's own comes first
    with tempfile.TemporaryDirectory() as tmp:
        main_t, copy_t = Path(tmp) / "main", Path(tmp) / "copy"
        (main_t / "build/GFZP01/main_rel/obj").mkdir(parents=True)
        (main_t / "orig").mkdir()
        (copy_t / "build/GFZP01").mkdir(parents=True)
        (copy_t / "orig").symlink_to(main_t / "orig")
        if find_pal_build(copy_t, ["main_rel"]) != main_t / "build/GFZP01":
            fails.append("find_pal_build: a work copy without objects must read its origin's, got %s" % find_pal_build(copy_t, ["main_rel"]))
        (copy_t / "build/GFZP01/main_rel/obj").mkdir(parents=True)
        if find_pal_build(copy_t, ["main_rel"]) != copy_t / "build/GFZP01":
            fails.append("find_pal_build: the tree's own objects come first")
        if find_pal_build(copy_t, ["title"]) is not None:
            fails.append("find_pal_build: a module neither tree has is None")
    # class 42: a PAL object defined as `T name __asm__("lbl_x") = ..;` is defined under the LABEL; the old rule (a `defs` row or an owner of the label) misses it
    texts = {"a.c": 'LoadRun load_run __asm__("lbl_1_bss_384C0");\nextern int ext_only __asm__("lbl_ext");\nstatic int st __asm__("lbl_st");\n'
                    'void fn(void) __asm__("lbl_fn");\n/* int cm __asm__("lbl_cm"); */\nint ok[4] __asm__("lbl_arr") = {0};\n'
                    '__declspec(section ".data") S slots[8] __asm__("lbl_1_bss_6C8EC") __attribute__((aligned(32)));\n'
                    'void h(void) {\n    __asm__("nop");\n    ext_only = 1;\n}\n',
             "b.c": 'extern char alias_a[8] __asm__("lbl_alias");\n__declspec(section ".data") T alias_a[8] __attribute__((aligned(8))) = {0};\n'
                    'extern char use_only __asm__("lbl_use");\nvoid g(void) {\n    use_only = 1;\n}\nextern int via_ptr __asm__("lbl_ptr");\nint *p = &via_ptr;\n'}
    want = {"lbl_1_bss_384C0": ["a.c"], "lbl_arr": ["a.c"], "lbl_1_bss_6C8EC": ["a.c"], "lbl_alias": ["b.c"]}
    got = asm_label_definers(texts)
    if got != want:
        fails.append("asm_label_definers: want %s, got %s" % (want, got))
    own_defs, own_owners = {}, {}
    if is_pal_definer("main_rel", "lbl_1_bss_384C0", own_defs, own_owners, set(), {}):
        fails.append("is_pal_definer: the old rule (no asm table) must say no for a name only an __asm__ label defines (the case cannot tell old from new)")
    if not is_pal_definer("main_rel", "lbl_1_bss_384C0", own_defs, own_owners, set(), got) or is_pal_definer("main_rel", "lbl_ext", own_defs, own_owners, set(), got):
        fails.append("is_pal_definer: a label defined by a PAL file is a definer, an extern-only label is not")
    print("usabytes_audit selftest: %d comparison cases (each also against the raw-bytes mutant), 3 target cases, shift runs, region delta, "
          "stale and overlapping object lookup, PAL readers (word search and its substring mutant), `__asm__` label definers (class 42), the triage keys: %s" % (len(cases), "FAIL" if fails else "PASS"))
    for f in fails:
        print("  FAIL", f)
    return 1 if fails else 0


def main(argv):
    _usage.check_options(argv, __doc__, [__file__])
    if "--selftest" in argv[1:]:
        return selftest()
    import argparse
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--module", action="append", help="REL module (repeatable, default main_rel)")
    ap.add_argument("--member", help="only members whose compile file contains this text")
    ap.add_argument("--out", help="write the JSON report here")
    ap.add_argument("--rows", action="store_true", help="also print one line per residue name that is not equal")
    ap.add_argument("--unread", action="store_true", help="print only the residue rows no file compiled for GFZP01 names")
    ap.add_argument("--differs", action="store_true", help="also list (READ-DIFFERS) the names that differ from PAL's object and that a PAL-compiled file names, in-fallback ones too")
    ap.add_argument("--usa-build", default=str(ROOT / "build/GFZE01"))
    ap.add_argument("--pal-build", help="a build/GFZP01 that holds <module>/obj (default: this tree's, else the checkout a work copy was made from, read only)")
    ap.add_argument("--ownership", help="docs/pal_ownership_GFZP01.json (default)")
    ap.add_argument("--fallback-units", help="docs/pal_fallback_units.json (default)")
    ap.add_argument("--all", action="store_true", help="with --differs: print the rows usabytes_triage.json judges harmless too")
    ap.add_argument("--triage", default=str(HERE / "usabytes_triage.json"), help="judged --differs rows (default tools/portable/usabytes_triage.json)")
    ap.add_argument("--no-triage", action="store_true", help="with --differs: treat every row as unjudged")
    a = ap.parse_args(argv[1:])
    a.pal_build = a.pal_build or str(find_pal_build(ROOT, a.module or ["main_rel"]) or ROOT / "build/GFZP01")
    rep = run(a.module or ["main_rel"], a.usa_build, a.pal_build, a.member, a.ownership, a.fallback_units)
    if a.out:
        Path(a.out).write_text(json.dumps(rep, indent=1, ensure_ascii=False) + "\n")
    print(table(rep, a.rows, a.unread, a.differs, [] if a.no_triage else load_triage(a.triage), a.all))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
