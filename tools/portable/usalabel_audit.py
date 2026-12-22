#!/usr/bin/env python3
"""A USA LABEL NAMED IN PAL HOST CODE (round 15; class number proposed: 63; witness font_b_regional.c:1511, round 14).

PAL reuses USA names at PAL addresses (`lbl_1_rodata_2788` is at 0x2A70 in PAL) but only for objects PAL has under that name. The shadow table of
`fn_1_5233C` is `lbl_1_rodata_27B0` in USA and `lbl_1_rodata_2A98` in PAL (the dtk name of its PAL address); PAL has no `lbl_1_rodata_27B0`. A PAL
fragment (or a `VERSION_GFZP01` arm of a shared unit) that still says `27B0` compiles under MWCC (the fragment's `pool` map renames it in the object)
but names, for the host, a symbol that neither the PAL image nor any C file of the PAL compile set provides: the port's link had to patch it with
`--defsym lbl_1_rodata_27B0=lbl_1_rodata_2A98`. No other audit sees it: the name is declared, typed and used consistently.

A ROW is a token of a file's HOST VIEW that
  * is a dtk address name (`lbl_*`, `fn_*`, `jumptable_*`, `gap_*`, `rgn_*`: a named symbol such as `gx` is also a local variable, so not read),
  * is a USA symbol (config/GFZE01/**/symbols.txt, or defined by a split object of build/GFZE01/config.json) and NOT a PAL one (the same sources for
    GFZP01: a name in both sets is never a row, even when PAL's object of that name is another thing: PAL's `lbl_1_rodata_2A98` is the shadow table, USA's an
    unrelated 8-byte object; that decoy class is linkcheck's `L-undef`),
  * and is not defined by any file of the PAL compile set (the manifest of version_manifest.py: files + arm_files): only the files whose text writes
    one of the candidate names are looked at, in their own host view (a host-only definition such as `lbl_1_rodata_26F8` in sprite_pal56w_regional.c
    provides the name; a definition that only a header makes is not seen).
The host view is `gcc -E` with the port's flags (portflags.py), `VERSION_GFZP01` defined and `__MWERKS__` undefined, so an arm the host does not take is
not seen. Tokens after `.` / `->`, the names inside a struct body and the names of a header's own declarations are not references. A row lists the lines
(`decl-only` when only an `extern` names it: harmless until used), the functions that use it, its evidence and a `rank` for auditall: high = a use with a
proved candidate, med = a use without, low = decl-only.

Evidence per row, strongest first:
  twin     the function that uses the name has a PAL twin (paltwin.py's pairing, repaired pairs and orphans included); the mnemonics of the two are
           aligned (difflib) and the PAL row at the same position relocates against the candidate: `fn_1_5233C row 9 lis r5,0 -> PAL row 17: lbl_1_rodata_27B0
           -> lbl_1_rodata_2A98`. The difference of the two addends is printed (`+0x4`: inside the PAL object).
  shift    no twin row names the label (the code addresses it through a base register): the nearest USA symbols of the same module and section, below and above,
           that PAL keeps under the same name and lists in symbols.txt sit at the same distance from their USA addresses; the label is at its USA address plus that
           distance in PAL, and the PAL object that holds that address (sized symbol, else dtk label) is the candidate, with the offset inside it
           (`lbl_1_rodata_2760` -> `lbl_1_rodata_2758+0x8`: PAL merges USA's double and the float after it into one object). Anchors that disagree give none.
  value    (rodata / data only) PAL symbols of the same section and size (>= 8) whose bytes equal the USA object's, relocation words masked; ONE candidate
           only (several are listed as ambiguous); WEAK.
  none     `unresolved`.

  python3 tools/portable/usalabel_audit.py [--root R] [--version GFZP01] [--usa GFZE01] [--all] [--jobs N] [--json OUT] [--no-triage] [FILE.c ...]
  python3 tools/portable/usalabel_audit.py --text FILE --as REL.c [--module M]     scan FILE's text as if it were src/REL.c (a pre-fix text from git)
  python3 tools/portable/usalabel_audit.py --self-test [--root R] [--usa GFZE01]    inline cases; the retail ones need a built --root (exit 1 on a miss)

--root is the checkout that holds build/<version>/ (objects, config.json) and config/; the sources and headers are read from THIS repository (a work
copy has no build/GFZP01 objects: pass the main tree, read-only). Default scan set: the files `version_manifest.py` lists for the version that are
fragments (`*_regional.c`) or carry `VERSION_<version>` text, plus its arm_files (726 files, about 10 min at --jobs 3); --all scans every file of the manifest; FILE.c narrows it. Reading the
twin function costs one objdump pass over a module (about 35 s for main_rel) and happens only for a module that has a row.
Triage (`usalabel_triage.json`, a list of objects with `file`, `name` and `why`): a row cleared there is `info` in auditall. --json OUT holds every row.
Exit status: 0 (the rows are a report), 2 a bad argument or a missing input, --self-test 1 on a failure.
Regression: --self-test runs `git show 03af40b0:src/rel/main_rel/font_b_regional.c` (the 27B0 text, four rows) and the file as it is now (none).
"""
import bisect
import json
import os
import re
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
if __name__ == "__main__":
    import _usage
    _usage.check_options(sys.argv, __doc__, [__file__])

ROOT = HERE.parents[1]
TRIAGE = HERE / "usalabel_triage.json"
GCC = os.path.join(os.environ.get("DEVKITA64", "/opt/devkitpro/devkitA64"), "bin", "aarch64-none-elf-gcc")
TOKEN = re.compile(r"\"(?:\\.|[^\"\\])*\"|'(?:\\.|[^'\\])*'|[A-Za-z_]\w*|0[xX][0-9A-Fa-f]+[uUlL]*|\d[\w.]*|->|\S")
MARKER = re.compile(r'^#\s+(\d+)\s+"((?:\\.|[^"\\])*)"')
GENERATED = re.compile(r"^(?:rgn_)?(?:lbl|fn|jumptable|gap)_\w+$")      # dtk's address names: a named symbol (`gx`, `i`) is also a local variable
SYMBOL_LINE = re.compile(r"^(\S+)\s*=\s*\.\w+:0x[0-9A-Fa-f]+")


# ---------------------------------------------------------------------------------------------------------------- the host view of a file

def host_flags(tree, version):
    """The port's GCC flags (portflags.py) plus the include directories gccone.sh uses; None when the port include directory is missing."""
    import portflags
    inc = tree / ".fzgx" / "portable" / "port_include" / version
    if not inc.is_dir():
        return None
    port = tree / ".fzgx" / "portable" / "port"
    flags = portflags.gcc_flags(arch="aarch64", version=version, port=str(port) if port.is_dir() else None)
    return flags + ["-I", str(tree / "include"), "-I", str(inc)]


def preprocess(tree, version, path=None, text=None, flags=None):
    """`gcc -E` of one file (or of `text`, read as if it lived at `path`) in the host view; the linemarkers are kept, they give file:line."""
    flags = flags if flags is not None else host_flags(tree, version)
    if flags is None:
        raise RuntimeError(f"{tree}/.fzgx/portable/port_include/{version} is missing (run tools/portable/gccone.sh once, or configure.py)")
    where = Path(path)
    cmd = [GCC, *flags, "-E", "-I", str(where.parent)]
    if text is None:
        cmd.append(str(where))
        r = subprocess.run(cmd, capture_output=True, text=True, cwd=tree)
    else:
        cmd += ["-x", "c", "-"]
        r = subprocess.run(cmd, input=text, capture_output=True, text=True, cwd=tree)
    if r.returncode:
        raise RuntimeError(f"{path}: gcc -E failed: " + "\n".join(r.stderr.splitlines()[:5]))
    return r.stdout


# ---------------------------------------------------------------------------------------------------------------- the scan

class Occ:
    __slots__ = ("file", "line", "name", "fn", "kind")

    def __init__(self, file, line, name, fn, kind):
        self.file, self.line, self.name, self.fn, self.kind = file, line, name, fn, kind

    def __repr__(self):
        return f"Occ({self.file}:{self.line} {self.name} fn={self.fn} {self.kind})"


def scan(pre, target, interest):
    """-> (occurrences of the names in `interest`, set of every name `target` defines at file scope).
    `pre` is preprocessed text (linemarkers allowed, none needed), `target` the file name the markers give for the file under audit
    (tokens of other files are headers). Occurrence kinds: `use` (inside a function body, or an initialiser / array size), `decl` (an extern
    declaration or a prototype), `def` (the declarator of a definition). A function body is found by its depth-0 `{` after a `(...)`."""
    occs, defined = [], set()
    cur, line = target, 1
    depth = paren = 0
    fn = None
    in_func = aggr = False
    stmt = []                  # (token, line, file, outer) of the current depth-0 statement
    pending = []               # occurrences of the statement, labelled when it ends
    prev = ""

    def end_statement():
        nonlocal stmt, pending
        toks, attr = [], 0              # attr: 0 outside, -1 after `__attribute__`, n inside its n open outer parens
        for t, _l, _f, outer in stmt:   # `__attribute__((...))` belongs to the declarator: `u8 x __attribute__((aligned(4)));` is a definition, not a prototype
            if not outer:
                continue
            if attr:
                attr = (1 if t == "(" else -1) if attr == -1 else attr + (t == "(") - (t == ")")
                continue
            if t == "__attribute__":
                attr = -1
                continue
            toks.append(t)
        extern = "extern" in toks or "typedef" in toks
        proto = bool(toks) and toks[-1] == ";" and ")" in toks[-2:] and "=" not in toks
        names = set()
        if not extern and not proto:
            for i, t in enumerate(toks):
                if re.match(r"[A-Za-z_]\w*$", t) and i + 1 < len(toks) and toks[i + 1] in ("=", ";", "[", ","):
                    names.add(t)
        if not extern:
            allt = [t for t, _l, _f, _o in stmt]
            for i in range(len(allt) - 3):          # a function-pointer object `T (*name)(...)` / `T (*name[3])(...)` is a definition, whatever follows
                if allt[i] == "(" and allt[i + 1] == "*" and re.match(r"[A-Za-z_]\w*$", allt[i + 2]) and allt[i + 3] in (")", "["):
                    names.add(allt[i + 2])
        defined.update(names)
        for o, outer in pending:
            if not outer:
                o.kind = "use"
            elif extern or proto:
                o.kind = "decl"
            elif o.name in names:
                o.kind = "def"
            else:
                o.kind = "use"
            occs.append(o)
        stmt, pending = [], []

    for raw in pre.splitlines():
        m = MARKER.match(raw)
        if m:
            line, cur = int(m[1]), m[2].replace("\\\\", "\\")
            continue
        for t in TOKEN.findall(raw):
            if t == "{":
                if depth == 0 and not in_func:
                    outer_toks = [x for x, _l, _f, o in stmt if o]
                    if "(" in outer_toks and "=" not in outer_toks and not (outer_toks and outer_toks[0] in ("struct", "union", "enum", "typedef")):
                        j = outer_toks.index("(")
                        fn = outer_toks[j - 1] if j else None
                        in_func = True
                        defined.add(fn)
                        for o, _outer in pending:      # a name in the signature is a declaration-level token
                            o.kind = "decl"
                            occs.append(o)
                        stmt, pending = [], []
                    else:
                        aggr = "=" not in outer_toks         # a struct / union / enum body: its names are members, not references
                depth += 1
                prev = t
                continue
            if t == "}":
                depth -= 1
                if depth == 0 and in_func:
                    in_func, fn = False, None
                    stmt, pending = [], []
                prev = t
                continue
            if in_func:
                if t in interest and prev not in (".", "->"):
                    occs.append(Occ(cur, line, t, fn, "use"))
                prev = t
                continue
            if t == "(":
                outer = depth == 0 and paren == 0
                paren += 1
            else:
                if t == ")":
                    paren -= 1
                outer = depth == 0 and paren == 0
            stmt.append((t, line, cur, outer))
            if t in interest and prev not in (".", "->") and not (aggr and depth > 0):
                pending.append((Occ(cur, line, t, None, "use"), outer))
            if t == ";" and depth == 0 and paren <= 0:
                end_statement()
                paren = 0
            prev = t
        line += 1
    if pending:
        end_statement()
    return occs, defined


# ---------------------------------------------------------------------------------------------------------------- symbol sets

SPLIT_START = re.compile(r"^\s+(\.\w+)\s+start:0x([0-9A-Fa-f]+)")


def split_starts(root, version, module):
    """{unit name: {section: start address}} of build/<V>/splits/[<module>/]splits.txt (the module address of each unit's data)."""
    path = Path(root) / "build" / version / "splits" / (("" if module == "main" else module + "/") + "splits.txt")
    out, cur = {}, None
    if not path.exists():
        return out
    for line in path.read_text(errors="replace").splitlines():
        if line and not line[0].isspace() and line.rstrip().endswith(":"):
            cur = out.setdefault(line.rstrip()[:-1], {})
        elif cur is not None and SPLIT_START.match(line):
            m = SPLIT_START.match(line)
            cur[m[1]] = int(m[2], 16)
    return out


class Names:
    """The symbols of one version: every name of its symbols.txt files and the defined symbols of its split objects. Built once per version (about 5 s).
    `defined[name]` = (module, object path, section index, offset in the object, size); `at[name]` = (module, section, module address, size or None)
    from symbols.txt (the address is PAL's for PAL: the name may be USA's) else from the object (its unit's range start + offset)."""

    def __init__(self, root, version):
        import _elfmini
        self.root, self.version = Path(root), version
        self.listed = set()
        self.defined = {}
        self.at = {}
        cfg = self.root / "config" / version
        for p in sorted(cfg.glob("**/symbols.txt")):
            module = "main" if p.parent == cfg else p.parent.name
            for line in p.read_text(errors="replace").splitlines():
                m = SYMBOL_LINE.match(line)
                if m:
                    self.listed.add(m[1])
                    a = re.match(r"^\S+\s*=\s*(\.\w+):0x([0-9A-Fa-f]+);(.*)$", line)
                    size = re.search(r"size:0x([0-9A-Fa-f]+)", a[3])
                    self.at[m[1]] = (module, a[1], int(a[2], 16), int(size[1], 16) if size else None)
        cj = self.root / "build" / version / "config.json"
        self.objects = 0
        if cj.exists():
            data = json.loads(cj.read_text())
            for mod, units in [("main", data["units"])] + [(m["name"], m["units"]) for m in data["modules"]]:
                starts = split_starts(self.root, version, mod)
                for u in units:
                    p = self.root / u["object"]
                    if not p.exists():
                        continue
                    self.objects += 1
                    e = _elfmini.Elf(p)
                    for s in e.symbols:
                        if s.name and s.shndx and s.shndx < 0xFF00 and s.type != _elfmini.STT_SECTION and not s.name.startswith("."):
                            self.defined.setdefault(s.name, (mod, str(p), s.shndx, s.value, s.size))
                            sec = e.sections[s.shndx].name
                            base = starts.get(u["name"], {}).get(sec)
                            if base is None:
                                am = re.match(r"^auto_\d+_([0-9A-F]{8})_", u["name"])        # dtk's own unit: the address is in its name
                                base = int(am[1], 16) if am else None
                            if s.name not in self.at:
                                if base is not None:
                                    self.at[s.name] = (mod, sec, base + s.value, s.size or None)
                            elif self.at[s.name][3] is None and s.size:
                                self.at[s.name] = self.at[s.name][:3] + (s.size,)        # PAL's symbols.txt lines carry no size: the object has it
        self.all = self.listed | set(self.defined)
        self._sorted = None

    def __contains__(self, name):
        return name in self.all

    def sorted_at(self):
        """{(module, section): [(address, size, name)]} sorted, for the containing-object and neighbour lookups."""
        if self._sorted is None:
            d = defaultdict(list)
            for n, (mod, sec, a, size) in self.at.items():
                d[(mod, sec)].append((a, size or 0, n))
            self._sorted = {k: sorted(v) for k, v in d.items()}
        return self._sorted

    def containing(self, module, section, addr):
        """(name, offset inside it, size or None) of the object of `section` that holds `addr`: a sized symbol that covers it, else the label (no size:
        dtk's own) that starts at or before it with no other symbol between; None when there is none."""
        rows = self.sorted_at().get((module, section), [])
        i = bisect.bisect_right(rows, (addr, 1 << 60, "")) - 1
        first = None
        for k in range(i, max(i - 8, -1), -1):
            a, size, n = rows[k]
            if size and a <= addr < a + size:
                return n, addr - a, size
            if not size and first is None and a <= addr and (k == i or rows[k][0] == rows[i][0]):
                first = (n, addr - a, None)
        return first


def shift_candidate(usa, pal, name):
    """(PAL name, offset, why) for USA's `name` from the shift of its neighbours: the nearest USA symbols of the same module and section, below and
    above it, that PAL keeps under the SAME name sit at the same distance from their USA addresses; `name` is then at its USA address plus that distance
    in PAL, and the PAL object that holds that address is the candidate. ((None, None, why) when the neighbours do not agree.)"""
    if name not in usa.at:
        return None, None, "no address for the USA name"
    mod, sec, a, size = usa.at[name]
    rows = usa.sorted_at()[(mod, sec)]
    i = bisect.bisect_left(rows, (a, -1, ""))
    deltas = []
    for rng in (range(i - 1, -1, -1), range(i + 1, len(rows))):
        for k in rng:
            x = rows[k][2]
            if x != name and x in pal.at and pal.at[x][0] == mod and pal.at[x][1] == sec and (x in pal.listed):
                deltas.append((x, pal.at[x][2] - rows[k][0]))
                break
    if len(deltas) < 2 or deltas[0][1] != deltas[1][1]:
        return None, None, "the nearest anchors disagree or are missing: " + ", ".join(f"{x} {d:+#x}" for x, d in deltas)
    target = a + deltas[0][1]
    got = pal.containing(mod, sec, target)
    if got is None:
        return None, None, f"no PAL object holds {sec}:{target:#x} (anchors {deltas[0][0]}, {deltas[1][0]} {deltas[0][1]:+#x})"
    return got[0], got[1], f"{sec}:{a:#x} {deltas[0][1]:+#x} = {target:#x} (anchors {deltas[0][0]}, {deltas[1][0]})"


def module_of_name(name, modules):
    """The module of a name `lbl_<id>_...` / `fn_<id>_...` (an id of build/<V>/config.json), `main` for a DOL name, else None."""
    m = re.match(r"^(?:lbl|fn|jumptable)_(\d+)_", name)
    if m:
        return modules.get(int(m[1]))
    return "main" if re.match(r"^(?:lbl|fn|jumptable|gap)_8[0-9A-F]{7}$", name) else None


# ---------------------------------------------------------------------------------------------------------------- evidence

class Twin:
    """Evidence from the retail functions of one module (paltwin.py by import: the pairing, the split objects, the relocations)."""

    def __init__(self, root, pal_version, usa_version):
        import paltwin
        self.pt, self.root, self.pv, self.uv = paltwin, Path(root), pal_version, usa_version
        self.mod = {}

    def module(self, module):
        if module not in self.mod:
            pal, usa = self.pt.open_versions(self.root, module, self.pv, self.uv)
            pr = self.pt.pairing_of(self.root, module, self.pv, self.uv)
            pair = {n: n for n in usa.funcs if n in pal.funcs and n not in pal.stale_content and n not in usa.stale_content and n not in pr["dropped"]}
            pair.update({u: p for p, u in pr["orphans"].items()})
            self.mod[module] = (pal, usa, pair)
        return self.mod[module]

    def rows(self, module, fn, name):
        """[(usa row text, pal row text, PAL symbol, PAL addend - USA addend, usa row, pal row)] for the rows of USA function `fn` that relocate
        against `name`, aligned to the PAL twin; ([], why) when there is none."""
        import difflib
        pal, usa, pair = self.module(module)
        if fn not in usa.funcs:
            return [], f"{fn} is not a function of the {self.uv} {module} units"
        pn = pair.get(fn)
        if pn is None:
            return [], f"{fn} has no PAL twin"
        uf, pf = usa.funcs[fn], pal.funcs[pn]
        um, pm = [i.mnem for i in uf.ins], [i.mnem for i in pf.ins]
        link = {}
        for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, um, pm, autojunk=False).get_opcodes():
            if tag == "equal" or (tag == "replace" and i2 - i1 == j2 - j1):
                for k in range(i2 - i1):
                    link[i1 + k] = j1 + k
        out = []
        for i, ins in enumerate(uf.ins):
            if ins.reloc and ins.reloc[1] == name:
                j = link.get(i)
                if j is None:
                    out.append((ins.text, None, None, 0, i, None))
                    continue
                pi = pf.ins[j]
                if pi.reloc:
                    out.append((ins.text, pi.text, pi.reloc[1], pi.reloc[2] - ins.reloc[2], i, j))
                else:
                    out.append((ins.text, pi.text, None, 0, i, j))
        label = f"{fn} <- PAL {pn}" if pn != fn else fn
        return out, (label if out else f"{label}: no row relocates against {name}")


def value_candidates(usa_names, pal_names, name, limit=3):
    """PAL symbols of the same section and size as USA's `name` whose bytes equal it, relocation words masked (the weak evidence)."""
    import _elfmini
    d = usa_names.defined.get(name)
    if d is None:
        return []
    _mod, path, shndx, value, size = d
    e = _elfmini.Elf(path)
    sec = e.sections[shndx]
    if sec.type == _elfmini.SHT_NOBITS or sec.name in (".text", ".init") or size < 8:
        return []

    def blob(el, sh, v, n):
        b = bytearray(el.data(sh)[v:v + n])
        for off, _t, _s, _a in el.relocs(sh):
            if v <= off < v + n:
                b[off - v:off - v + 4] = b"\0\0\0\0"
        return bytes(b)
    want = blob(e, sec.index, value, size)
    if not any(want):
        return []
    out = []
    for n, (mod, p, sh, v, sz) in pal_names.defined.items():
        if sz == size and len(out) <= limit:
            pe = _elfmini.Elf(p)
            if pe.sections[sh].name == sec.name and blob(pe, sh, v, sz) == want:
                out.append(n)
    return out


# ---------------------------------------------------------------------------------------------------------------- rows

def build_rows(occs, usa_only, defined_anywhere, rel, fn_module, twin=None, usa_names=None, pal_names=None, shift=None):
    """One row per (file, name): lines, functions, the occurrence kinds and the evidence. `twin(module, fn, name)` -> (rows, note) as Twin.rows."""
    by = defaultdict(list)
    for o in occs:
        if o.name in usa_only and o.name not in defined_anywhere:
            by[o.name].append(o)
    rows = []
    for name, lst in sorted(by.items()):
        uses = [o for o in lst if o.kind == "use"]
        fns = sorted({o.fn for o in uses if o.fn})
        row = {"file": rel, "name": name, "line": min(o.line for o in (uses or lst)),
               "lines": sorted({o.line for o in lst}), "fns": fns, "kind": "use" if uses else "decl-only",
               "header": sorted({o.file for o in lst if o.file != lst[0].file}) if len({o.file for o in lst}) > 1 else [],
               "candidates": {}, "evidence": []}
        tried = 0
        for fn in fns:
            module = fn_module(fn, name)
            if twin is None or module is None:
                continue
            got, note = twin(module, fn, name)
            if not got:
                row["evidence"].append(note)
                continue
            tried += 1
            for utext, ptext, psym, delta, ui, pj in got:
                if psym is None:
                    row["evidence"].append(f"{fn} row {ui} `{utext}`: no PAL row at that position")
                    continue
                key = (psym, delta)
                row["candidates"][key] = row["candidates"].get(key, 0) + 1
                if len(row["evidence"]) < 6:
                    row["evidence"].append(f"{note} row {ui} `{utext}` -> PAL row {pj} `{ptext}`: {name} -> {psym}" + (f"{delta:+#x}" if delta else ""))
        row["candidates"] = [{"name": k[0], "addend_delta": k[1], "rows": v, "evidence": "twin"} for k, v in sorted(row["candidates"].items(), key=lambda kv: -kv[1])]
        if not row["candidates"] and shift is not None:
            sn, so, why = shift(name)
            if sn:
                row["candidates"].append({"name": sn, "addend_delta": so, "rows": 0, "evidence": "shift (neighbours)"})
            row["evidence"].append(f"shift: {sn + ('+%#x' % so if so else '') + ' = ' if sn else 'no candidate: '}{why}")
        if not row["candidates"] and usa_names is not None and pal_names is not None:
            vc = value_candidates(usa_names, pal_names, name)
            if len(vc) == 1:
                row["candidates"].append({"name": vc[0], "addend_delta": 0, "rows": 0, "evidence": "value (weak)"})
            elif vc:
                row["evidence"].append(f"value: {len(vc)}+ PAL objects of the same size and bytes ({', '.join(vc[:3])}...): ambiguous, no candidate")
        row["verdict"] = next((k for k in ("twin", "shift", "value") if any(c["evidence"].startswith(k) for c in row["candidates"])), "unresolved")
        row["cls"] = "U-label"
        row["rank"] = "low" if row["kind"] == "decl-only" else "high" if row["verdict"] in ("twin", "shift") else "med"
        rows.append(row)
    return rows


def triaged(row, triage):
    # a row's file is relative to src/; an entry may carry the repository path (`src/` + file), which triagecheck.py can resolve
    return any(t.get("file") in (row["file"], "src/" + row["file"]) and t.get("name") == row["name"] for t in triage)


def load_triage(path):
    try:
        return json.loads(Path(path).read_text())
    except (OSError, ValueError):
        return []


# ---------------------------------------------------------------------------------------------------------------- the whole audit

def manifest_files(tree, version):
    """[(file relative to src/, module, manifest row)] of every C file the port compiles for `version` (files + arm_files, asm units left out)."""
    import version_manifest as vm
    versions, units, frags = vm.load()
    man, _problems = vm.build(versions, units, frags)
    v = man["versions"][version]
    return [(r["file"], r["module"], r) for r in list(v["files"]) + list(v["arm_files"]) if r.get("kind") != "asm" and (tree / "src" / r["file"]).exists()]


def pick_targets(tree, version, manifest, files, all_files):
    """The files under audit: the ones named on the command line, else every fragment / `*_regional.c` / file with `VERSION_<version>` text (--all: every file)."""
    pat = re.compile(r"\bVERSION_%s\b" % version)
    out = []
    for f, module, r in manifest:
        p = tree / "src" / f
        if files:
            hit = any(f == x or f.endswith("/" + x) or ("src/" + f) == x or str(p) == x or p.name == x for x in files)
        else:
            hit = all_files or r.get("fragment") or f.endswith("_regional.c") or "arms" in r or bool(pat.search(p.read_text(errors="replace")))
        if hit:
            out.append((f, module))
    return sorted(set(out))


IDENT = re.compile(r"[A-Za-z_]\w*")


def files_naming(tree, manifest, names):
    """The manifest files whose own text holds one of `names` as a token (a file that defines a name must write it, or include a header that does)."""
    out = []
    for f, _m, _r in manifest:
        if names & set(IDENT.findall((tree / "src" / f).read_text(errors="replace"))):
            out.append(f)
    return out


_JOB = {}


def _job_init(tree, version, flags, interest):
    os.nice(15)
    _JOB.update(tree=tree, version=version, flags=flags, interest=interest)


def _scan_job(arg):
    f, interest = arg
    tree = _JOB["tree"]
    try:
        pre = preprocess(tree, _JOB["version"], tree / "src" / f, flags=_JOB["flags"])
    except RuntimeError as e:
        return f, None, str(e)
    return f, scan(pre, str(tree / "src" / f), interest if interest is not None else _JOB["interest"]), None


def audit(root, tree, version, usa_version, files, all_files, jobs, triage_path=None, text=None, text_as=None, text_module=None, log=print):
    from multiprocessing import Pool
    root, tree = Path(root), Path(tree)
    pal_n, usa_n = Names(root, version), Names(root, usa_version)
    log(f"# {version}: {len(pal_n.all)} names ({pal_n.objects} objects); {usa_version}: {len(usa_n.all)} names ({usa_n.objects} objects)")
    usa_only = frozenset(n for n in usa_n.all if GENERATED.match(n) and n not in pal_n.all)
    cj = json.loads((root / "build" / version / "config.json").read_text())
    modules = {m["module_id"]: m["name"] for m in cj["modules"]}
    flags = host_flags(tree, version)
    if flags is None:
        raise RuntimeError("the port include directory is missing: run tools/portable/gccone.sh --version %s once" % version)
    manifest = manifest_files(tree, version)
    results = {}
    with Pool(jobs, initializer=_job_init, initargs=(tree, version, flags, usa_only)) as pool:
        if text is not None:
            pre = preprocess(tree, version, tree / "src" / text_as, text=text, flags=flags)
            results[text_as] = scan(pre, "<stdin>", usa_only)
            log(f"# {text_as}: text scanned as src/{text_as}")
            todo = [(text_as, text_module or "main")]
        else:
            todo = pick_targets(tree, version, manifest, files, all_files)
            if not todo:
                raise RuntimeError("no file selected")
            log(f"# {len(todo)} file(s) scanned in the host view of {version}")
            for f, res, err in pool.imap_unordered(_scan_job, [(f, None) for f, _m in todo]):
                if err:
                    log(f"# SKIP {f}: {err.splitlines()[0]}")
                else:
                    results[f] = res
        # a name a file of the PAL compile set defines is provided to the host link whatever PAL calls the object: look only at the files that write it
        cand = {o.name for occs, _d in results.values() for o in occs}
        for _o, d in results.values():
            cand -= d
        owners = [f for f in files_naming(tree, manifest, cand) if f not in results] if cand else []
        log(f"# {len(cand)} candidate name(s); {len(owners)} more file(s) of the compile set write one of them (looked at for definitions)")
        defined_anywhere = set()
        for _o, d in results.values():
            defined_anywhere |= d
        for f, res, err in pool.imap_unordered(_scan_job, [(f, frozenset(cand)) for f in owners]):
            if err:
                log(f"# SKIP {f}: {err.splitlines()[0]}")
            else:
                defined_anywhere |= res[1]
    twin = Twin(root, version, usa_version)

    def fn_module(fn, name):
        return module_of_name(name, modules) or module_of_name(fn, modules)

    rows = []
    for f in sorted(results):
        occs, _d = results[f]
        mine = [o for o in occs if o.file in (f, str(tree / "src" / f), "<stdin>") or o.kind == "use"]
        rows += build_rows(mine, usa_only, defined_anywhere, f, fn_module, twin=twin.rows, usa_names=usa_n, pal_names=pal_n, shift=lambda n: shift_candidate(usa_n, pal_n, n))
    triage = [] if triage_path == "" else load_triage(triage_path or TRIAGE)
    for r in rows:
        r["triaged"] = triaged(r, triage)
    return rows


def show(rows, out=print):
    for r in rows:
        cands = ", ".join(f"{c['name']}{c['addend_delta']:+#x}" if c["addend_delta"] else c["name"] for c in r["candidates"]) or "none"
        out(f"{'info ' if r['triaged'] else ''}{r['file']}:{r['line']}: {r['name']} [{r['kind']}, {r['verdict']}] -> {cands}"
            + (f"   in {', '.join(r['fns'])}" if r["fns"] else "") + (f"   lines {','.join(map(str, r['lines']))}" if len(r["lines"]) > 1 else ""))
        for e in r["evidence"][:4]:
            out("    " + e)


# ---------------------------------------------------------------------------------------------------------------- self-test

PRE_FIX = """
extern struct ShadowTable lbl_1_rodata_27B0;
void fn_1_5233C(void *a) {
    struct ShadowTable table;
    table = lbl_1_rodata_27B0;
}
"""
FIXED = PRE_FIX.replace("27B0", "2A98")
LOCAL_DEF = """
static const float lbl_12_rodata_27B0[1] = {1000.0f};
float fn_12_1(void) { return lbl_12_rodata_27B0[0]; }
"""
MEMBER = """
struct S { int lbl_1_rodata_27B0; };
int fn_1_2(struct S *s) { return s->lbl_1_rodata_27B0 + s[0].lbl_1_rodata_27B0; }
"""
HEADER_DECL = """
# 1 "x.c"
# 1 "hdr.h" 1
extern int lbl_1_rodata_27B0;
# 2 "x.c" 2
int fn_1_3(void) { return 0; }
"""
ARMS = """
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
extern struct ShadowTable lbl_1_rodata_%s;
#else
extern struct ShadowTable lbl_1_rodata_%s;
#endif
void fn_1_5233C(void *a) { struct ShadowTable t; t = lbl_1_rodata_%s; }
"""


def selftest(root, tree, version, usa_version):
    ok_all, results = True, []

    def case(name, cond, detail=""):
        nonlocal ok_all
        results.append((name, bool(cond), detail))
        ok_all &= bool(cond)

    interest = {"lbl_1_rodata_27B0", "lbl_12_rodata_27B0"}

    def rows_of(text, twin=None, target="x.c", shift=None):
        occs, defined = scan(text, target, interest)
        return build_rows([o for o in occs if o.kind == "use" or o.file == target], interest, defined, "x.c", lambda fn, name: "main_rel", twin=twin, shift=shift)

    fake = lambda module, fn, name: ([("lis r5,0", "lis r5,0", "lbl_1_rodata_2A98", 0, 1, 1)], fn)
    r = rows_of(PRE_FIX, fake)
    case("pre-fix shape: one row, the 27B0 use in fn_1_5233C", len(r) == 1 and r[0]["name"] == "lbl_1_rodata_27B0" and r[0]["fns"] == ["fn_1_5233C"] and r[0]["kind"] == "use", r)
    case("pre-fix shape: the twin gives the PAL name", r and r[0]["candidates"] and r[0]["candidates"][0]["name"] == "lbl_1_rodata_2A98" and r[0]["verdict"] == "twin", r)
    case("pre-fix shape: the extern line and the use are both listed", r and r[0]["lines"] == [2, 5], r and r[0]["lines"])
    case("fixed shape: no row", rows_of(FIXED, fake) == [])
    case("a name the file defines (static table) is no row", rows_of(LOCAL_DEF) == [])
    case("a struct member of that name is no row", rows_of(MEMBER) == [])
    case("a declaration in a header that nothing uses is no row", rows_of(HEADER_DECL) == [])
    attr_def = scan("const float lbl_1_rodata_27B0 __attribute__((aligned(4))) = 1.0f;\nunsigned char lbl_12_rodata_27B0 __attribute__((aligned(4)));\n", "x.c", interest)[1]
    case("definitions that carry __attribute__ ((initialised or not) define the name", {"lbl_1_rodata_27B0", "lbl_12_rodata_27B0"} <= attr_def, attr_def)
    fp_def = scan("void (*lbl_1_rodata_27B0[3])(void) = {a, b, c};\nvoid (*lbl_12_rodata_27B0)(void) __attribute__((aligned(4)));\n", "x.c", interest)[1]
    case("function-pointer objects `T (*name[3])(void)` define the name", {"lbl_1_rodata_27B0", "lbl_12_rodata_27B0"} <= fp_def, fp_def)
    case("a prototype `void lbl_1_rodata_27B0(int);` and an extern pointer define nothing",
         not (scan("void lbl_1_rodata_27B0(int);\nextern void (*lbl_12_rodata_27B0)(void);\n", "x.c", interest)[1] & interest))
    d = rows_of("extern int lbl_1_rodata_27B0;\nint fn_1_4(void) { return 1; }\n")
    case("an extern nobody uses is `decl-only`", len(d) == 1 and d[0]["kind"] == "decl-only", d)
    u = rows_of(PRE_FIX)
    case("no twin evidence: the row stays, unresolved", len(u) == 1 and u[0]["verdict"] == "unresolved", u)

    def fake_names(at, listed):
        n = object.__new__(Names)
        n.at, n.listed, n._sorted = at, set(listed), None
        return n
    usa_n = fake_names({"A": ("m", ".rodata", 0x2750, 4), "B": ("m", ".rodata", 0x2758, 8), "N": ("m", ".rodata", 0x2760, 4), "C": ("m", ".rodata", 0x276C, 4)}, [])
    pal_n = fake_names({"A": ("m", ".rodata", 0x2A38, None), "B": ("m", ".rodata", 0x2A40, 12), "C": ("m", ".rodata", 0x2A54, None)}, ["A", "B", "C"])
    case("shift: the neighbours agree (+0x2E8): USA N is PAL B+8", shift_candidate(usa_n, pal_n, "N")[:2] == ("B", 8), shift_candidate(usa_n, pal_n, "N"))
    pal_n.at["C"] = ("m", ".rodata", 0x2A58, None)
    case("shift: the neighbours disagree: no candidate", shift_candidate(usa_n, pal_n, "N")[0] is None, shift_candidate(usa_n, pal_n, "N"))
    sh = rows_of("extern float lbl_1_rodata_27B0;\nfloat fn_1_5(void) { return lbl_1_rodata_27B0; }\n", shift=lambda n: ("lbl_1_rodata_2758", 8, "synthetic"))
    case("shift evidence becomes the candidate when no twin row names the label", sh and sh[0]["verdict"] == "shift" and sh[0]["candidates"][0]["addend_delta"] == 8, sh)
    if Path(GCC).exists() and host_flags(tree, version) is not None:
        def view(a, b, c):
            pre = preprocess(tree, version, tree / "src" / "rel" / "main_rel" / "x.c", text=ARMS % (a, b, c))
            occs, defined = scan(pre, "<stdin>", interest | {"lbl_1_rodata_2A98"})
            return build_rows(occs, interest, defined, "x.c", lambda fn, name: "main_rel")
        both = view("2A98", "27B0", "2A98")
        case("host view (gcc -E): PAL arm names 2A98, the USA arm 27B0 is not taken: no row", both == [], both)
        bad = view("27B0", "2A98", "27B0")
        case("host view (gcc -E): PAL arm names 27B0: one row", len(bad) == 1 and bad[0]["name"] == "lbl_1_rodata_27B0", bad)
    else:
        results.append(("host view cases skipped (no devkitA64 gcc or no port_include)", True, ""))
    if (root / "build" / version / "config.json").exists() and (root / "build" / usa_version / "config.json").exists():
        try:
            text = subprocess.run(["git", "show", "03af40b0:src/rel/main_rel/font_b_regional.c"], capture_output=True, text=True, cwd=tree, check=True).stdout
        except (subprocess.CalledProcessError, OSError) as e:
            results.append(("retail case skipped: git show 03af40b0 failed (%s)" % e, True, ""))
        else:
            quiet = lambda *_: None
            rows = audit(root, tree, version, usa_version, [], False, 1, triage_path="", text=text, text_as="rel/main_rel/font_b_regional.c", text_module="main_rel", log=quiet)
            by = {r["name"]: r for r in rows}
            hit = by.get("lbl_1_rodata_27B0")
            case("retail: 03af40b0 font_b_regional.c names lbl_1_rodata_27B0 in fn_1_5233C", hit and hit["fns"] == ["fn_1_5233C"], rows)
            case("retail: the PAL twin of fn_1_5233C relocates that row against lbl_1_rodata_2A98",
                 hit and any(c["name"] == "lbl_1_rodata_2A98" and c["evidence"] == "twin" for c in hit["candidates"]), hit)
            want = {"lbl_1_rodata_2760": ("lbl_1_rodata_2758", 8), "lbl_1_rodata_2764": ("lbl_1_rodata_2A4C", 0), "lbl_1_rodata_2768": ("lbl_1_rodata_2A4C", 4)}
            case("retail: 2760 / 2764 / 2768 (fn_1_4E638) are PAL 2758+8 / 2A4C / 2A4C+4 by the shift of their neighbours",
                 all(n in by and by[n]["candidates"] and (by[n]["candidates"][0]["name"], by[n]["candidates"][0]["addend_delta"]) == w for n, w in want.items()),
                 {n: by.get(n) for n in want})
            now = audit(root, tree, version, usa_version, ["font_b_regional.c"], False, 2, triage_path="", log=quiet)
            case("retail: the file as it is now (PAL arms) has none of those four rows", not [r for r in now if r["name"] in set(want) | {"lbl_1_rodata_27B0"}], [r["name"] for r in now])
    else:
        results.append(("retail case skipped: --root has no build/%s and build/%s config.json" % (version, usa_version), True, ""))
    for name, ok, detail in results:
        print(("ok   " if ok else "FAIL ") + name + ("" if ok else f"  ({detail})"))
    print(f"=== {sum(ok for _, ok, _ in results)}/{len(results)} cases pass")
    return ok_all


# ---------------------------------------------------------------------------------------------------------------- main

def opt(args, name, default=None):
    if name in args:
        i = args.index(name)
        v = args[i + 1] if i + 1 < len(args) else None
        del args[i:i + 2]
        return v
    return default


def main(argv):
    args = list(argv)
    root = Path(opt(args, "--root", str(ROOT))).resolve()
    version = opt(args, "--version", "GFZP01")
    usa = opt(args, "--usa", "GFZE01")
    jobs = int(opt(args, "--jobs", "4"))
    out = opt(args, "--json")
    text_file, text_as, text_module = opt(args, "--text"), opt(args, "--as"), opt(args, "--module")
    flag = {f: f in args for f in ("--self-test", "--all", "--no-triage")}
    args = [a for a in args if a not in flag]
    if flag["--self-test"]:
        return 0 if selftest(root, ROOT, version, usa) else 1
    if (root / "build" / version / "config.json").exists() is False:
        print(f"usalabel_audit: {root}/build/{version}/config.json does not exist: give --root of a checkout that has configured it", file=sys.stderr)
        return 2
    text = None
    if text_file:
        if not text_as:
            print("usalabel_audit: --text needs --as REL.c (the path under src/ the text stands for)", file=sys.stderr)
            return 2
        text = Path(text_file).read_text(errors="replace")
    try:
        rows = audit(root, ROOT, version, usa, [a for a in args if not a.startswith("-")], flag["--all"], jobs,
                     triage_path="" if flag["--no-triage"] else None, text=text, text_as=text_as, text_module=text_module)
    except (RuntimeError, OSError) as e:
        print(f"usalabel_audit: {e}", file=sys.stderr)
        return 2
    show(rows)
    open_rows = [r for r in rows if not r["triaged"]]
    print(f"=== {len(rows)} row(s), {len(open_rows)} not triaged: " + ", ".join(f"{k} {sum(1 for r in open_rows if r['verdict'] == k)}" for k in ("twin", "value", "unresolved")))
    if out:
        Path(out).write_text(json.dumps(rows, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
