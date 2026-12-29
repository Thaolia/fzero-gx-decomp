#!/usr/bin/env python3
"""What the USA fallback may hide: the PAL functions that have no C of their own, and what the decomp can prove about each (M-160 request 4).

For the symbols a version does not build from C, the port calls the USA code (a weak fallback member, or a USA block that a PAL-compiled
file carries). This tool lists every USA symbol that the selected PAL units and fragments do not list, plus the PAL-only symbols and PAL
functions of the retail asm that no C covers, with one class each and the evidence for it:

  identical   the retail code is instruction-exact (same mnemonics, registers, immediates, displacements; symbol operands and branch
              targets paired 1:1; nothing masked but the symbol names). "code only": the callees and the tables a function reads can
              still differ, and a pairing of names is not a proof that the two callees are twins.
  differs     something proves a difference: symbols.txt sizes (both versions give one) that differ; retail code that is not exact
              (`rows` of it); the host build of the file that carries the symbol compiled with -DVERSION_GFZE01 and with
              -DVERSION_GFZP01 giving different code (a PAL arm exists in the C: `host.version_arm`); or a statement of
              docs/NRO_REGIONS.md (`evidence` cites it).
  equivalent  the retail code differs (it was `differs`), but paltwin.py proves that every differing row is a reference that reads the
              same bytes in the two retail files: a load or an address of an object in .rodata / .sdata2 (the game never writes them)
              with equal bytes (a whole object of known size for an address), a call or reference to the paired twin of the other
              side's symbol, alignment nops, and a literal pool or table base (`pool-shift`: a `lis`/`addi` pair that names another object in
              each file while every use of the register it makes, on every path, is a plain load that reads equal bytes: paltwin.py
              `pool_base_proved`). No PAL arm is needed for those rows. Never given to a row that symbols.txt sizes, a
              docs statement or an existing host `version_arm` made `differs`; a mutable section (`-mut`), a 16-byte prefix (`-16B`), a
              register or schedule change, an assert line number (`line`) or a struct-field / immediate difference keeps `differs`
              (the verdict is in `twin`: `kinds`, and the first real findings).
  equivalent_initial  the same, but some of the shifted references are to objects of .data / .sdata (kinds `...-mut`): the INITIAL bytes
              are equal in the two retail files, and the function behaves alike only while both versions evolve those objects alike
              (every other function that writes them has its own row). A weaker claim than `equivalent`: read the function first.
  reviewed    a person read the two retail functions and recorded that the PAL difference needs no arm: an entry of
              tools/portable/pal_differs_triage.json (verdict `no_arm_needed`, with its reason, evidence and the round) turned a `differs` row
              into this class. Only a `differs` row can become `reviewed`, and the entry is checked every run (see below): it names the
              module, the PAL name and the USA name of the row and carries a digest of the two retail functions' text. The other verdicts
              leave the class: `held` (the difference is real and the arm needs something that does not exist yet; the row keeps `differs`
              and carries the reason as `triage`), `arm_written` (a PAL arm exists in the C: the host build must show it). A `reviewed`
              row is not counted in `summary.differs_without_arm`; a `held` one is counted as held, the rest as untriaged.
  pal_only    no USA symbol of that name and the retail function has no unique masked twin in USA (region_config.py's step 2), or the
              symbol is in a `pal_split` fragment (retail bytes that exist only in PAL: configure.py gives them no USA interval).
  unknown     everything else. In particular: a symbol whose PAL twin cannot be located, data of equal size (bytes are not compared),
              a symbol that a fragment lists (C exists; no PAL retail asm is left to compare).

The class never comes from a name alone, and `sweep.json` (version_sweep.py's local output) is not in the tree: its reasons are not
reconstructed here. `host` says what the port gets today for the USA symbol: `weak_usa_fallback` (no PAL-compiled file defines it),
or a strong definition `usa_block` / `copy` / `foreign_version` found in a PAL-compiled file (docs/PAL_OWNERSHIP.md), with `version_arm`
true when the same file compiled for GFZE01 gives another code section (the PAL arm is host-only C read against the asm, not MWCC-built).
`version_arm` is also true (`host.arm_by` says which) when the symbol's own code is equal but it reads, through a relocation, a data object
the file itself defines whose bytes differ between the two builds (`data read: <objects>`: a PAL text table, a string literal, a static
helper), and when a row's PAL twin has another name (`pal` differs from `usa`: fn_8_1394 / fn_8_1400) and the file defines that twin for the
version only and refers to it (`twin <name>`: the scene table slot). An extent the object file does not give (an anonymous `.rodata`
section) is not read, so these checks can miss an arm but never invent one. TRIAGE: tools/portable/pal_differs_triage.json, checked by
triagecheck.py; a stale entry (no such row, another asm digest, a verdict the host build contradicts) fails the run, `--check` included.
An entry may carry `depends_on` ([{symbol, version, address, size, value}]: a value of orig/<version>/sys/main.dol the verdict rests on, e.g. a
read-only mask that makes a PAL branch dead; the run is stale when the bytes or the symbol's address change) and `"pair": true` (the `pal` name
is the PAL twin of a USA row the tool could not locate: the row is judged against it). RENAMED FUNCTIONS: a USA function that no PAL symbol
names alike is paired with the PAL function that is its mutual best opcode-ratio match (>= 0.9) among the functions neither version names
alike (`paltwin.orphan_pairs`; `--no-orphan-twins` gives the table of tool version 2 without them). A caller that only differs by calling the
renamed twin of a callee (`twin.callees_renamed`) is not cleared while that callee's own row is `differs` without a PAL arm
(`twin.open_callees`; an `equivalent*` row goes back to `differs`; a `no_arm_needed` entry on it is stale: hold it naming the callees).

PAIRING HONESTY (tool version 4, round 12). A pair made by NAME is checked (`paltwin.pairing`): a same-name pair of opcode ratio < 0.8 is a
SUSPECT. When a mutual best orphan of ratio >= 0.9 exists on the other side, no function ties with it and the call graph agrees (callees of
both equal and shared; with no calls, at least 16 instructions), the name pair is DROPPED: the USA row pairs with that twin (`pair_suspect`:
verdict `repaired`, the ratios, sizes, callees and `better`), and the PAL function that only shares the name becomes a `pal_retail_only` row with
the same `pair_suspect`. A suspect whose better partner lacks one of those proofs keeps its pair and says why in `pair_suspect` (verdict
`candidate`, `better.why_not_repaired`); a suspect that is one function cut in two by the other symbols.txt (`lbl_8006E1F0`: USA 4 + 20 insns = PAL 24)
is verdict `split`. Every suspect is in `name_pair_audit` (also those with no better partner: verdict `kept`). `pair_candidates` lists the mutual best
pairs of ratio >= 0.8 that no row uses (`used_by_a_row` true when a row already pairs them, e.g. by a triage `pair` hint), and, between 0.6 and 0.8,
only the pairs a call graph proves (`callgraph`: >= 2 callees all shared, the referrers the same). A candidate is information: no row, class or
count depends on it. `--no-orphan-twins` turns all of this off.

TWIN_UNLISTED (tool version 6, round 14). The rows above judge the symbols the table lists. A function that a unit or fragment of the version
lists (so it has no row) can still have a PAL retail twin whose code or constants differ: customize `fn_3_12D4` reads 500 / 300 in USA and
600 / 350 in PAL, its unit is listed for PAL, the C says 500.0f, and nothing judged it. The section `twin_unlisted` lists every pair that paltwin.py
(`judge_pairs`, the pairing of the rows: same name unless `paltwin.pairing` dropped it, plus the orphan twins; PAL functions of at least 8
instructions) calls REAL, a `pool-value` finding included, and that no row covers (no row names the PAL name or the USA name). An entry has
`module`, `usa`, `pal`, `paired_by`, `twin` (the paltwin verdict, kinds, first findings), `class` (`differs`, `reviewed` once a triage entry says
so) and `host`, which says what the port compiles for the USA symbol: `strong:<basis>` (the ownership table picked a definition: file, role),
`listed_by_unit` (the file of a unit selected for the version: the USA text under -DVERSION_GFZP01), `listed_by_fragment` (a regional file of
the version: PAL text of its own, which a compile compare against the USA build cannot judge), `weak_usa_fallback` (a unit lists the USA symbol for
another version only) or `no_unit` (no unit lists the name); `listed_by` names the listing file; `version_arm` is the same compile compare as a
row's. The host decides what is owed: an entry on `weak_usa_fallback` or `listed_by_unit` with no arm runs USA text on PAL while the retail
twin differs, and needs a triage verdict exactly like a row (same file, same keys, same digest, same `held` / `arm_written` / `no_arm_needed`
rules); it is counted in `summary.differs_without_arm` (`by_set` says which set). `strong:*` and `listed_by_fragment` entries are PAL text of
their own and are only counted in `summary.twin_unlisted` and `host_of_twin_unlisted` (that text is not compared with the retail constants here).
The digest of an entry is made from paltwin's disassembly of the two retail split objects (the retail asm of a function that C builds is not in
build/<V>/asm), branch targets as `<name+off>`. A module paltwin cannot open is named in `twin_unlisted_modules` and gives no entry.
`callee_caveat` and the `"pair": true` hint do not look at the entries (an entry is `differs` already, and its twin comes from paltwin).

USA_BLOCK (tool version 7, round 15). `summary.differs_without_arm` counted only rows whose host is the weak USA fallback. A `usa_unlisted` row
whose host is `strong:*` with role `usa_block` (USA code that a PAL-compiled file carries: customize `fn_3_15A0` reads 500 / 350 under both
defines and PAL retail reads 600 / 350, host `usa_block`, no arm) runs USA text on PAL as well, and the table called nothing missing. Such a row
that differs and has no PAL arm is now counted and needs a triage verdict like the others; `by_set` has the new key `usa_unlisted_usa_block`
(`usa_unlisted` is still the weak-fallback rows only, `total` is the sum). Role `copy` (scaffold, out-of-run copy) and `foreign_version` are not
counted. That does NOT mean a `copy` never runs: a block of a regional fragment file that no unit lists is a `copy`, and the port's link keeps
it (movie `fn_5_4C8`, winning `fn_15_5460`: both lacked PAL code). `summary.differs_on_copy` counts those rows; they are read by hand.

ARM_FILE (tool version 8). The arm files of the manifest are compile files of the port and the ownership table did not see them, so a name only
they define read `weak_usa_fallback` (`fn_1_4B1D4`, font.c) while the link takes the arm file. Such a row is `strong:arm_file` with role `arm`
(`host_of`); with no arm for the function it still runs USA text and is counted as before (`by_set.usa_unlisted`).

TU_WHOLE_LISTED (tool version 7). A function that a `tu_whole` regional fragment lists (PAL text of its own, the whole translation unit) had no
row unless paltwin called its pair REAL (`twin_unlisted`): 933 of 980 were invisible. The set `tu_whole_listed` has one row per such code function:
`class` is paltwin's verdict for the pair of retail objects (`identical`, `equivalent`, `equivalent_initial`, `differs` with `twin_unlisted: true`
and the class and triage of that entry, `unknown` with the reason the pair was not compared: fewer than 8 instructions, no PAL or USA function
of that name, an object that disagrees with symbols.txt, a module paltwin cannot open), `fragment` is the unit source, `host` is
`listed_by_fragment` with the fragment file. These rows are not counted in `differs_without_arm` (PAL text of its own, as the `twin_unlisted`
entries on a fragment). `summary.listed_without_row` counts the code functions the PAL manifest still lists with no row of any set, by
`<file kind>/<fragment|unit>`: the fragments of the other kinds (collapsed, tu_split, unit) are not given rows by this version.

FALLBACK_UNITS (tool version 7, the port's request 4 of M-160). `--fallback-units OUT` writes, besides the table, one report per unit: every
source file of the manifest (USA compile file) that has a symbol PAL builds from no PAL C (the `usa_unlisted` rows), with its symbols, the class
of each in the vocabulary of the port (`identical`, `equivalent`, `equivalent_initial`, `reviewed`, `differs_with_arm`, `differs_without_arm`,
`held`, `unknown`; `table_class` keeps the table's own), the reason, the host (`weak_usa_fallback`, or the strong definition inside a PAL-compiled
file with its role) and the names the file defines only for the host (`host_only`: top-level functions in `__MWERKS__`-excluded text that
no manifest symbol names, e.g. the 13 `title_data_*` / `title_step_*` accessors of title/data/lbl_8_data_8420.c). The schema is `fallback.schema`
of the file. `--check-fallback-units FILE` checks a written report against the list the port named (OSInitAlarm, fn_8008C124, the main_rel
units camera_c, face, print, rep_memcard, rob, screen_effect_b, spline_e, sprite and the 13 title accessors): each must be present with a class.

    python3 tools/portable/pal_differs.py --version GFZP01 --out docs/pal_differs.json [--ownership docs/pal_ownership_GFZP01.json]
    python3 tools/portable/pal_differs.py --fallback-units docs/pal_fallback_units.json     (builds the table; --out may be given too)
    python3 tools/portable/pal_differs.py --check-fallback-units docs/pal_fallback_units.json   the named units / functions are there, each with a class
    python3 tools/portable/pal_differs.py --check docs/pal_differs.json     exit 1 if the file is stale (a file of another tool version too)
    python3 tools/portable/pal_differs.py --fill-digests OUT [--triage FILE]   write the triage file with the `asm` digest of every entry that has
                                                                              none (missing, "" or "0"); nothing else of the file changes; each
                                                                              entry filled is printed; OUT is never written silently
    python3 tools/portable/pal_differs.py --selftest [gap A|gap B]            the synthetic regression cases (no tree needed), exit 1 on a failure

Needs build/GFZE01 and build/GFZP01 (their `asm` directories: the retail asm dtk wrote; PAL asm exists only for the ranges that were not C
when the build last ran, so `build.asm_age` says how old it is: a symbol that became C since is listed by a unit and leaves the list on
the next run). The version-arm compare needs the port checkout and devkitA64 (as pal_ownership.py --defs); without them `version_arm`
is null. Run from the decomp root.
"""
import argparse
import collections
import hashlib
import json
import os
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import pal_ownership as po  # noqa: E402
import version_manifest as vm  # noqa: E402

ROOT = vm.ROOT
TOOL_VERSION = 8      # 8: host strong:arm_file (role arm), summary.differs_on_copy
                      # 7: by_set.usa_unlisted_usa_block, set tu_whole_listed, summary.listed_without_row, --fallback-units
                      # 6: section twin_unlisted, summary.differs_without_arm.by_set, summary.twin_unlisted, --fill-digests
# What paltwin.py may count as "the two retail files hold the same values". Never: `-16B` (only a 16-byte prefix compared), regalloc and
# sched (not proved), line (an assert's line number), same-address (a name at the same offset, no bytes compared).
EQUIVALENT_KINDS = ("rodata-shift", "data-shift", "pool-shift", "twin-renamed", "nop")                  # constants (.rodata, .sdata2) and twins
INITIAL_KINDS = EQUIVALENT_KINDS + ("rodata-shift-mut", "data-shift-mut", "pool-shift-mut")                  # the same, with objects of .data / .sdata
ORPHAN_TWINS = True      # --no-orphan-twins turns the pairing of renamed functions (paltwin.orphan_pairs) off
TRIAGE = HERE / "pal_differs_triage.json"
VERDICTS = ("no_arm_needed", "arm_written", "held")
LABEL_ANY = re.compile(r"\.L_([0-9A-Fa-f]+)")
FN_START = re.compile(r"^\.fn\s+(\S+?),")
FN_END = re.compile(r"^\.endfn\b")
INSN = re.compile(r"^/\*\s*([0-9A-Fa-f]+)\s+[0-9A-Fa-f]+\s+(?:[0-9A-Fa-f]{2}\s?){4}\*/\s*(.*)$")
SYMLINE = re.compile(r"^(\S+) = (\.\w+):0x([0-9A-Fa-f]+);(.*)$")
REG = re.compile(r"^(?:r\d+|f\d+|cr\d|lt|gt|eq|so|un|[0-7]|sp|toc|ctr|lr|xer|cr)$")
NUM = re.compile(r"^-?(?:0x[0-9A-Fa-f]+|\d+)$")
SYMTOK = re.compile(r"^(?P<name>[A-Za-z_.$][\w.$]*)(?P<off>[+-]0x[0-9A-Fa-f]+)?(?P<suf>@\w+)?$")
LABEL = re.compile(r"^\.L_([0-9A-Fa-f]+)$")

# What docs/NRO_REGIONS.md states about the title (paragraphs "PAL title screen" and "Rest of the PAL title in C", M-160): USA name -> PAL twin.
DOC_TITLE = "docs/NRO_REGIONS.md: 'PAL title screen' / 'Rest of the PAL title in C' (M-160)"
DOC_TWINS = {
    ("title", "fn_8_2660"): "fn_8_2A1C",    # 99.8 % of the USA mnemonics; window size 600x350, state 4 clears a field, name copy lead byte
    ("title", "fn_8_1394"): "fn_8_1400",    # the intro logo fade: timeline through the 50 Hz scaler fn_80008E30
    ("title", "fn_8_EC4"): "fn_8_ED8",      # stores 0xA5 or 0x99 by the TV format flag
    ("title", "fn_8_1C18"): "fn_8_1F44",    # step / 600 through the scaler
    ("title", "fn_8_EFA4"): "fn_8_F3BC",    # name prompt per language
    ("title", "fn_8_D630"): "fn_8_DA40",    # sets fn_1_495B0(0x80000000) before the name text
    ("title", "fn_8_F9E4"): "fn_8_FE24",    # option / code tables by language
    ("title", "fn_8_5840"): "fn_8_5C14",    # tables by language
}
DOC_DIFFERS_SAME_NAME = {("title", "fn_8_4D8"): DOC_TITLE + ": passes a step / 600 through fn_80008E30"}


# --- symbol tables (config) ----------------------------------------------------------------------------------------------

def load_symbols(version):
    """{module: {name: dict(sec, addr, size, kind)}} from config/<version>/symbols.txt and config/<version>/<module>/symbols.txt."""
    out = {}
    base = ROOT / "config" / version
    paths = [("main", base / "symbols.txt")] + [(p.parent.name, p) for p in sorted(base.glob("*/symbols.txt"))]
    for mod, p in paths:
        d = out.setdefault(mod, {})
        for line in p.read_text(errors="replace").splitlines():
            m = SYMLINE.match(line)
            if not m:
                continue
            attrs = m.group(4)
            size = re.search(r"\bsize:0x([0-9A-Fa-f]+)", attrs)
            kind = re.search(r"\btype:(\w+)", attrs)
            d[m.group(1)] = dict(sec=m.group(2), addr=int(m.group(3), 16), size=int(size.group(1), 16) if size else None,
                                 kind=kind.group(1) if kind else None)
    return out


# --- retail asm ----------------------------------------------------------------------------------------------------------

class Func:
    __slots__ = ("name", "addr", "insns", "end")

    def __init__(self, name, addr, insns):
        self.name, self.addr, self.insns = name, addr, insns   # insns: [(address, "mnemonic operands")]


BUILD_ROOT = ROOT / "build"      # --build-root: a work copy has no build/GFZP01/**/asm, the checkout it was made from does


def asm_dirs(version):
    b = BUILD_ROOT / version
    yield "main", b / "asm"
    for p in sorted(b.glob("*/asm")):
        yield p.parent.name, p


def load_asm(version):
    """{module: {function address: Func}} of every `.fn` in build/<version>/**/asm (what dtk wrote the last time that version was built)."""
    out = {}
    for mod, d in asm_dirs(version):
        funcs = out.setdefault(mod, {})
        for path in sorted(d.rglob("*.s")):
            cur = None
            for raw in path.read_text(errors="replace").splitlines():
                if raw.startswith(".fn "):
                    m = FN_START.match(raw)
                    cur = [m.group(1), None, []] if m else None
                elif cur is not None:
                    if raw.startswith("/*"):
                        m = INSN.match(raw)
                        if m:
                            a = int(m.group(1), 16)
                            if cur[1] is None:
                                cur[1] = a
                            cur[2].append((a, m.group(2).strip()))
                    elif raw.startswith(".endfn"):
                        if cur[1] is not None and cur[2]:
                            funcs[cur[1]] = Func(cur[0], cur[1], cur[2])
                        cur = None
    return out


def operand_tokens(ops):
    return [t for t in re.split(r"[,()\s]+", ops) if t]


def shape(f):
    """The masked key of a function: mnemonic and register operands only, numbers and symbols reduced to a class letter
    (region_config.py step 2: immediates and branch targets masked)."""
    out = []
    for _a, text in f.insns:
        mn, _, ops = text.partition(" ")
        toks = []
        for t in operand_tokens(ops):
            toks.append(t if REG.match(t) else "N" if NUM.match(t) else "L" if LABEL.match(t) else "S")
        out.append(mn + " " + ",".join(toks))
    return hashlib.sha1("\n".join(out).encode()).hexdigest()


SIM_THRESHOLD = 0.60     # below this the best mnemonic-sequence similarity says "no twin": a convention, the number is in the row


def mnemonics(f):
    return [t.partition(" ")[0] for _a, t in f.insns]


class Similar:
    """Best mnemonic-sequence match of a function among the functions of one module of the other version (a hypothesis about a twin
    that differs a little, which the exact masked search cannot find). Prefilter: multiset overlap of the mnemonics."""

    def __init__(self, asm):
        self.asm, self.cnt, self.seq = asm, {}, {}

    def best(self, m, f):
        import difflib
        mine = mnemonics(f)
        cm = collections.Counter(mine)
        scored = []
        for a, g in self.asm.get(m, {}).items():
            n = len(g.insns)
            if n < len(mine) * 0.5 or n > len(mine) * 2:
                continue
            c = self.cnt.get((m, a))
            if c is None:
                self.seq[(m, a)] = mnemonics(g)
                c = self.cnt[(m, a)] = collections.Counter(self.seq[(m, a)])
            scored.append((sum((cm & c).values()) / max(len(mine), n), a))
        scored.sort(reverse=True)
        best = (0.0, None)
        for _q, a in scored[:4]:
            r = difflib.SequenceMatcher(None, mine, self.seq[(m, a)], autojunk=False).ratio()
            if r > best[0]:
                best = (r, a)
        return best


def compare(usa, pal):
    """(True, None) when the two functions are instruction-exact, else (False, detail). Symbol names are paired 1:1 in order of
    appearance (a name used with two partners, or two names with one partner, is a difference); `.L_<address>` labels are compared by
    their offset from the function start; every number and register is compared as it is. A mismatching row is a *value* row (a
    mnemonic, register, number or branch target differs) or a *symbol* row (only a name pairing, a `+offset` or a `@suffix` of a
    symbol operand differs: PAL's dtk names and splits objects otherwise, the `reloc-name` class of docs/NRO_REGIONS.md, which is
    not a proof of a code difference)."""
    if len(usa.insns) != len(pal.insns):
        return False, {"rows": abs(len(usa.insns) - len(pal.insns)), "val_rows": abs(len(usa.insns) - len(pal.insns)),
                       "usa_insns": len(usa.insns), "pal_insns": len(pal.insns), "same_mnemonics": False}
    fwd, rev, bad, valbad, first, same_mn = {}, {}, 0, 0, None, True
    for (ua, ut), (pa, pt) in zip(usa.insns, pal.insns):
        umn, _, uops = ut.partition(" ")
        pmn, _, pops = pt.partition(" ")
        val = sym = False
        if umn.startswith(".") and ut == pt:
            continue        # a raw data directive (`.4byte 0x... /* illegal: lmw ... */`): the comment is not an operand to tokenize
        if umn != pmn:
            val, same_mn = True, False
        else:
            ut_, pt_ = operand_tokens(uops), operand_tokens(pops)
            if len(ut_) != len(pt_):
                val = True
            for x, y in (zip(ut_, pt_) if not val else ()):
                if x == y and (REG.match(x) or NUM.match(x)):
                    continue
                lx, ly = LABEL.match(x), LABEL.match(y)
                if lx or ly:
                    if not (lx and ly and int(lx.group(1), 16) - usa.addr == int(ly.group(1), 16) - pal.addr):
                        val = True
                    continue
                sx, sy = SYMTOK.match(x), SYMTOK.match(y)
                if not (sx and sy) or REG.match(x) or REG.match(y) or NUM.match(x) or NUM.match(y):
                    val = True
                    continue
                if sx.group("off") != sy.group("off") or sx.group("suf") != sy.group("suf"):
                    sym = True
                    continue
                if fwd.setdefault(sx.group("name"), sy.group("name")) != sy.group("name") or \
                        rev.setdefault(sy.group("name"), sx.group("name")) != sx.group("name"):
                    sym = True
        if val or sym:
            bad += 1
            valbad += val
            if first is None or (val and not first.get("val")):
                first = {"offset": ua - usa.addr, "usa": ut, "pal": pt, "val": val}
    if first:
        first.pop("val", None)
    return (not bad), (None if not bad else {"rows": bad, "val_rows": valbad, "usa_insns": len(usa.insns), "pal_insns": len(pal.insns),
                                              "same_mnemonics": same_mn, "first": first})


# --- the host side: does the file that carries the symbol compile to another code under the PAL define? ----------------------

DEEP_DEPTH = 6


def reached_data(elf, name):
    """{label: digest} of what the code of global symbol `name` reads through its relocations and that the file itself defines: the
    bytes (and, recursively, the relocations) of every local or file-defined data object it names, the C string or the 4/8/16-byte
    literal a relocation against an anonymous section picks, and what a static helper reads (not the helper's own code bytes: a
    `__LINE__` immediate differs between the builds whenever a PAL block sits above it). A relocation to an undefined symbol or to
    another global function is only a name (symbol_sig has it). po.symbol_sig compares the symbol's own bytes and the NAMES it
    relocates against, so a PAL table the function reads through a file-local object (`static const char *tab[]`, a string literal)
    changes nothing there: this reaches those objects. An extent that cannot be told (a relocation against an anonymous `.rodata`
    section without a size) is left out, which can only miss an arm, never invent one."""
    out = {}

    def content(shndx, lo, hi, depth, seen):
        sec = elf["secs"][shndx]
        # the code of a static helper is not hashed (a `__LINE__` immediate moves with every PAL block above it): only what it reads
        data = "" if sec["type"] == 8 or sec["name"].startswith(".text") else bytes(elf["b"][sec["off"] + lo:sec["off"] + hi]).hex()
        rel = []
        for roff, rinfo, addend in sorted(elf["relas"].get(shndx, ())):
            if lo <= roff < hi:
                rel.append((roff - lo, rinfo & 0xFFFFFFFF, target(rinfo >> 32, addend, depth + 1, seen), addend if elf["syms"][rinfo >> 32]["name"] else 0))
        return hashlib.sha1(repr((data, rel)).encode()).hexdigest()[:16]

    def target(si, addend, depth, seen):
        t = elf["syms"][si]
        tsec = elf["secs"][t["shndx"]] if 0 < t["shndx"] < 0xFF00 else None
        if tsec is None:
            return t["name"]                       # undefined: its name
        tname = tsec["name"]
        if tname.startswith(".text"):
            if t["bind"] != 0 and t["name"]:
                return t["name"]                   # another function of the file: its own row
            a, z = (t["val"], t["val"] + t["size"]) if t["type"] == 2 else (0, tsec["size"])
            lab = "<localfn %s>" % (t["name"] or hex(a))
            if lab not in seen and depth <= DEEP_DEPTH:
                seen.add(lab)
                out.setdefault(lab, content(t["shndx"], a, z, depth, seen))
            return lab
        if t["type"] == 3 or not t["name"]:        # an anonymous section: a literal at `addend`
            at = addend
            if tname.startswith(".rodata.str"):
                raw = bytes(elf["b"][tsec["off"] + at:tsec["off"] + tsec["size"]]).split(b"\0")[0]
                lab = "<str %s>" % raw.hex()
                out[lab] = hashlib.sha1(raw).hexdigest()[:16]
                return lab
            m = re.match(r"^\.rodata\.cst(\d+)", tname)
            if m:
                raw = bytes(elf["b"][tsec["off"] + at:tsec["off"] + at + int(m.group(1))])
                lab = "<lit %s>" % raw.hex()
                out[lab] = hashlib.sha1(raw).hexdigest()[:16]
                return lab
            cover = [x for x in elf["syms"] if x["shndx"] == t["shndx"] and x["name"] and x["type"] == 1 and x["val"] <= at < x["val"] + x["size"]]
            if len(cover) != 1:
                return "<local>"
            t = cover[0]                           # the object that holds the address (a table behind a section symbol)
        if t["size"] == 0 or tname.startswith(".bss"):
            return t["name"] if t["bind"] != 0 else "<local>"
        lab = t["name"]
        if lab in seen or depth > DEEP_DEPTH:
            return lab
        seen.add(lab)
        out.setdefault(lab, content(t["shndx"], t["val"], t["val"] + t["size"], depth, seen))
        return lab

    sym = elf["by_name"].get(name)
    if sym is not None:
        content(sym["shndx"], sym["val"], sym["val"] + sym["size"], 0, {name})
    return out


def arm_difference(ea, eb, name):
    """None when `name` is the same in the two objects, else why: its own signature (code, relocated names) or what it reads that the
    file defines (reached_data)."""
    sa, sb = po.symbol_sig(ea, name), po.symbol_sig(eb, name)
    if sa is None or sb is None:
        return None if sa == sb else "defined for one version only"
    if sa != sb:
        return "code"
    ra, rb = reached_data(ea, name), reached_data(eb, name)
    if ra == rb:
        return None
    diff = sorted(k for k in set(ra) | set(rb) if ra.get(k) != rb.get(k))
    diff = [d for d in diff if not d.startswith("<")] or diff
    return "data read: " + ", ".join(d if len(d) < 40 else d[:37] + "..." for d in diff[:3]) + (" ..." if len(diff) > 3 else "")


def version_arms(files_symbols, version, twins=None):
    """{(file, symbol): (True|False|None, how)}: the symbol in the PAL object of `file` against the GFZE01 object of the same file
    (None: the file does not compile for one of them). `how` says what differs: its own code, a data object it reads that the file
    defines (a PAL table), or `twin`: the symbol has a PAL twin under another name (`twins[(file, symbol)]`), the file defines that
    twin for the version only and something in the file refers to it (a host-only twin in the scene table). `files_symbols`:
    {file: [symbols]}."""
    twins = twins or {}
    try:
        import linkcheck as lc
        port = lc.port_dir(None)
        if port is None or not Path(lc.GCC).exists():
            return {}
    except SystemExit:
        return {}
    gcc_id = lc.gcc_identity()
    jobs = []
    for tag in (version, "GFZE01"):
        flags = lc.compare_flags(port, tag, lc.ROOT)     # no identical code folding: it hid the arm of sound.c fn_1_A1364
        jobs += [dict(cwd=str(lc.ROOT), src="src/" + f, flags=flags, key_path=f, tag=tag, gcc_id=gcc_id) for f in files_symbols]
    res, _ = lc.run_jobs(jobs, max(2, (os.cpu_count() or 4) // 2), "version-arm files")
    objs = {}
    for j in jobs:
        if res[j["key_path"]]["ok"]:
            objs[(j["tag"], j["key_path"])] = po.read_elf(lc.cache_obj(lc.job_key(j)))
    out = {}
    for f, syms in files_symbols.items():
        a, b = objs.get((version, f)), objs.get(("GFZE01", f))
        for s in syms:
            if a is None or b is None:
                out[(f, s)] = (None, None)
                continue
            why = arm_difference(a, b, s)
            tw = twins.get((f, s))
            if why is None and tw and po.symbol_sig(a, tw) is not None and po.symbol_sig(b, tw) is None \
                    and po.inside_uses(a, tw) > 0 and po.inside_uses(b, tw) == 0:
                why = "twin %s" % tw
            out[(f, s)] = (why is not None, why)
    return out


# --- the value proof: paltwin.py -----------------------------------------------------------------------------------------

SAME_CALLEES = {}        # id(row) -> callees both versions name alike (for the report, not serialized)
DATA_FINDINGS = ("data reference differs", "address of other data", "rodata/data value differs", "pool-value")


def revoke_data_arm(row, why):
    """A host build that only differs in DATA the function reads is a PAL arm when the retail difference is that data too (the table
    the PAL function reads is another table). When the retail code differs in anything else, or there is no retail twin to say, the
    data difference is a fact about the host build and not an arm for this function: version_arm goes back to false, the names stay
    in `host.data_differs`."""
    h = row["host"]
    h["data_differs"], h["version_arm"], h["arm_by"] = h["arm_by"], False, None
    row["evidence"] = [e for e in row["evidence"] if not e.startswith("host build:")]
    if row["class"] == "differs" and not row.get("asm_diff") and not any(
            e.startswith(("symbols.txt size", "retail asm differs")) or "(a statement" in e for e in row["evidence"]):
        row["class"] = "unknown"                # the arm was the only reason it said `differs`
    row["evidence"].append("host build: the file compiled for the version also differs in data the function reads (%s), not counted as an arm: %s" % (
        h["data_differs"], why))


def refine_with_paltwin(rows, version):
    """Give every `differs` row that has both retail functions a paltwin verdict (`twin`), and class `equivalent` (or `equivalent_initial`)
    to those whose differing rows are all of EQUIVALENT_KINDS (or INITIAL_KINDS). -> {module: "judged" | reason it was not}."""
    import paltwin as pt
    root = BUILD_ROOT.resolve().parent
    by_mod = collections.defaultdict(list)
    for r in rows:
        # an `identical` row has the same instruction TEXT, which says nothing about the constants behind a pool base register: it is judged too,
        # and only a `pool-value` finding (another constant read at the same displacement) takes it back to `differs`
        if r["kind"] == "code" and r["usa"] and r["pal"] and (r["class"] == "differs" and r.get("asm_diff") or r["class"] == "identical"):
            by_mod[r["module"]].append(r)
    status = {}
    for m, rs in sorted(by_mod.items()):
        try:
            res = pt.judge_pairs(root, m, [(r["pal"], r["usa"]) for r in rs], version, vm.CANONICAL)
        except SystemExit:
            status[m] = "paltwin cannot open the module (config.json, objects or objdump missing)"
            continue
        status[m] = "judged"
        for r in rs:
            hit = res.get(r["pal"])
            if hit is None:
                continue
            verdict, cos, real, renamed, same = hit
            if r["class"] == "identical":
                values = [x for x in real if x.startswith("pool-value")]
                if values:
                    r["class"] = "differs"
                    r["twin"] = {"verdict": verdict, "kinds": dict(sorted(cos.items())), "real": len(real), "first_real": [x[:240] for x in values[:2]]}
                    r["evidence"].append("paltwin: the retail instruction text is equal but %d load(s) read another value (first: %s)" % (len(values), values[0][:200]))
                continue
            r["twin"] = {"verdict": verdict, "kinds": dict(sorted(cos.items())), "real": len(real)}
            if renamed:
                r["twin"]["callees_renamed"] = [list(x) for x in renamed]
            SAME_CALLEES[id(r)] = same
            if real:
                r["twin"]["first_real"] = [x[:240] for x in real[:2]]
            if str((r.get("host") or {}).get("arm_by")).startswith("data read") and not all(x.startswith(DATA_FINDINGS) for x in real):
                revoke_data_arm(r, "the retail code also differs in more than data references (first: %s)" % (real[0][:80],))
            forced = bool((r.get("host") or {}).get("version_arm")) or any(
                e.startswith("symbols.txt size") or "(a statement" in e for e in r["evidence"])
            if forced or verdict == "REAL" or not all(k in INITIAL_KINDS for k in cos):
                continue
            r["class"] = "equivalent" if all(k in EQUIVALENT_KINDS for k in cos) else "equivalent_initial"
            r["evidence"].append("paltwin: %s; every differing row reads equal retail bytes or pairs a twin" % (
                ", ".join("%s %d" % kv for kv in sorted(cos.items())) or "no difference by its alignment"))
    for r in rows:
        if str((r.get("host") or {}).get("arm_by")).startswith("data read") and "twin" not in r:
            revoke_data_arm(r, "no retail twin was compared (verdict missing)")
    return status


# --- the reviewed verdicts: tools/portable/pal_differs_triage.json -----------------------------------------------------------

BRANCH_ADDR = re.compile(r"\b[0-9a-f]+ (<[^>]*>)")


def asm_digest(uf, pf):
    """A fingerprint of the two retail functions of a row (instruction text, branch labels as offsets from the function start): an
    entry of the triage file is a statement about THIS code and goes stale when either function changes. A `twin_unlisted` entry has no
    dtk asm (C builds the function): its two functions are paltwin's (`.ins`: text and relocation), branch targets as `<name+off>`."""
    def norm(f):
        if hasattr(f, "ins"):
            return [BRANCH_ADDR.sub(r"\1", i.text) + (" @%s %s%+d" % i.reloc if i.reloc else "") for i in f.ins]
        return [LABEL_ANY.sub(lambda m, f=f: ".L+%x" % (int(m.group(1), 16) - f.addr), t) for _a, t in f.insns]
    return hashlib.sha1(("\n".join(norm(uf)) + "\n--\n" + "\n".join(norm(pf))).encode()).hexdigest()[:16]


def entry_dep(e):
    return depends_on_stale(e) if e.get("depends_on") else []


FILL_DIGESTS = False     # --fill-digests: an entry with no digest takes the one the run computes (and is judged with it)
DIGESTS = {}             # (module, PAL name, USA name) -> digest of the row's two retail functions, filled by apply_triage
BLANK_DIGESTS = (None, "", "0", 0)
TRIAGE_SETS = ("usa_unlisted", "twin_unlisted")


def apply_triage(rows, asm_of):
    """Apply the reviewed verdicts to the rows. -> {"file", "entries", "applied": {verdict: n}, "stale": [message]}. Entries are keyed by
    (module, PAL name, USA name) and carry `asm_digest`'s value. `no_arm_needed` turns a `differs` row into class `reviewed`; `held`
    and `arm_written` leave the class and attach the entry as `triage`. An entry is STALE (the run fails) when it names no row, its
    asm digest is not the row's, its verdict contradicts the host (`arm_written` without a detected arm; `held` or `no_arm_needed`
    with one), or `no_arm_needed` names a row the tool now classes as something other than `differs` (the entry is redundant).
    The rows are those of `usa_unlisted` and the entries of `twin_unlisted` (round 14). With FILL_DIGESTS an entry whose digest is blank is
    judged with the digest computed here (DIGESTS holds it for the caller that writes the file)."""
    out = {"file": os.path.relpath(TRIAGE, ROOT), "entries": 0, "applied": {}, "stale": []}
    DIGESTS.clear()
    if not TRIAGE.exists():
        return out
    entries = json.loads(TRIAGE.read_text())
    out["entries"] = len(entries)
    byrow = {(r["module"], r["pal"], r["usa"]): r for r in rows if r["set"] in TRIAGE_SETS and r["kind"] == "code"}
    seen, applied = set(), collections.Counter()
    for e in entries:
        key = (e.get("module"), e.get("pal"), e.get("usa"))
        label = "%s %s/%s" % key
        if e.get("verdict") not in VERDICTS or not all(e.get(k) for k in ("why", "evidence", "round")):
            out["stale"].append("%s: verdict must be one of %s and `why`, `evidence`, `round` must be given" % (label, "/".join(VERDICTS)))
            continue
        if key in seen:
            out["stale"].append("%s: listed twice" % label)
            continue
        seen.add(key)
        r = byrow.get(key)
        if r is None:
            out["stale"].append("%s: no row of that name pair (the function was renamed, listed by a unit, or no longer differs by name)" % label)
            continue
        pair = asm_of.get(id(r))
        digest = asm_digest(*pair) if pair else None
        if digest:
            DIGESTS[key] = digest
        arm = bool((r.get("host") or {}).get("version_arm"))
        v = e["verdict"]
        blank = e.get("asm") in BLANK_DIGESTS
        if e.get("asm") != digest and not (FILL_DIGESTS and blank and digest):
            out["stale"].append("%s: the retail asm changed (entry %s, now %s): read the function again%s" % (
                label, e.get("asm"), digest, " (or, for an entry with no digest yet, run --fill-digests OUT)" if blank and digest else ""))
        elif v == "arm_written" and not arm:
            out["stale"].append("%s: verdict arm_written, but the host build shows no PAL arm for it" % label)
        elif v != "arm_written" and arm:
            out["stale"].append("%s: verdict %s, but the host build now has a PAL arm (%s): make it arm_written or delete the entry" % (
                label, v, (r["host"] or {}).get("arm_by")))
        elif entry_dep(e):
            out["stale"].extend("%s: %s" % (label, m) for m in entry_dep(e))
        elif v == "no_arm_needed" and r["class"] != "differs":
            out["stale"].append("%s: no_arm_needed, but the tool now classes the row as %s: the entry is redundant, delete it" % (label, r["class"]))
        else:
            r["triage"] = {k: e[k] for k in ("verdict", "why", "evidence", "round") if k in e}
            if v == "no_arm_needed":
                r["class"] = "reviewed"
            applied[v] += 1
    out["applied"] = dict(sorted(applied.items()))
    return out


def fill_digests(text, digests):
    """The triage file `text` with the `asm` field of every entry whose digest is blank set to digests[(module, PAL name, USA name)], and
    nothing else changed. -> (new text, [(key, digest)] filled, [key] with no digest to give). The file must be in the form this tool
    writes (json, indent 1, one entry per object): a file that json would lay out another way is refused (ValueError) rather than
    rewritten with other differences. A missing `asm` is added after `round`."""
    entries = json.loads(text)
    form = next((a for a in (False, True) if json.dumps(entries, indent=1, ensure_ascii=a) + "\n" == text), None)
    if form is None:
        raise ValueError("the triage file is not in the layout json.dumps(indent=1) writes: filling it would change more than `asm`")
    filled, missing = [], []
    for i, e in enumerate(entries):
        if e.get("asm") not in BLANK_DIGESTS:
            continue
        key = (e.get("module"), e.get("pal"), e.get("usa"))
        d = digests.get(key)
        if d is None:
            missing.append(key)
            continue
        new = {}
        for k, v in e.items():
            new[k] = d if k == "asm" else v
            if k == "round" and "asm" not in e:
                new["asm"] = d
        new.setdefault("asm", d)
        entries[i] = new
        filled.append((key, d))
    return json.dumps(entries, indent=1, ensure_ascii=form) + "\n", filled, missing


def callee_caveat(rows):
    """A caller whose retail code only differs by calling the renamed twin of its USA callee (`twin-renamed`) says nothing about that
    callee. When the callee's own row (USA name) is `differs` and the host has no PAL arm for it, the caller keeps `differs` (an
    `equivalent*` row goes back to it) and `twin.open_callees` names the callees. -> the rows that were moved back."""
    by_usa = {(r["module"], r["usa"]): r for r in rows if r["set"] == "usa_unlisted" and r["kind"] == "code"}
    moved = []
    for r in rows:
        pairs = (r.get("twin") or {}).get("callees_renamed")
        if not pairs:
            continue
        opened = []
        for u, p in pairs:
            c = by_usa.get((r["module"], u))
            if c is not None and c is not r and c["class"] == "differs" and not (c.get("host") or {}).get("version_arm"):
                opened.append(u)
        if opened:
            r["twin"]["open_callees"] = opened
            if r["class"] in ("equivalent", "equivalent_initial"):
                r["class"] = "differs"
                r["evidence"].append("its renamed callee(s) %s differ in the retail code and have no PAL arm: this row is not cleared" % ", ".join(opened))
                moved.append((r["module"], r["usa"]))
    return moved


def depends_on_stale(entry):
    """The messages for a `depends_on` list (symbol, version, address, size, value): each names a read of orig/<version>/sys/main.dol that a
    reviewed verdict rests on (a value no code writes); the entry is stale when the bytes or the symbol's address changed."""
    import paltwin as pt
    out, dols = [], {}
    for d in entry.get("depends_on") or ():
        v = d.get("version", "GFZP01")
        path = ROOT / "orig" / v / "sys" / "main.dol"
        if not path.exists():
            out.append("depends_on %s: %s is missing" % (d.get("symbol"), os.path.relpath(path, ROOT)))
            continue
        dol = dols.setdefault(v, pt.Dol(path))
        sym = load_symbols(v).get("main", {}).get(d["symbol"])
        addr = int(d["address"], 16)
        if sym is not None and sym["addr"] != addr:          # a label that symbols.txt does not list (a regional data file defines it) is only the entry's word
            out.append("depends_on %s: symbols.txt of %s puts it at 0x%X, the entry says 0x%X" % (d["symbol"], v, sym["addr"], addr))
            continue
        raw = dol.read(None, addr, int(d["size"]))
        got = None if raw is None else "0x%X" % int.from_bytes(raw, "big")
        if got is None or int(got, 16) != int(d["value"], 16):
            out.append("depends_on %s: main.dol of %s holds %s at 0x%X, the verdict needs %s" % (d["symbol"], v, got, addr, d["value"]))
    return out


# --- twin_unlisted: REAL twin pairs that no row covers (round 14) ------------------------------------------------------------

TWIN_MIN_SIZE = 8        # paltwin.py's own --min-size: a PAL function of fewer instructions is not compared
TWIN_MODULES = None      # a list restricts the section to these modules (a scratch driver; a table written with it is not the table)


def twin_module_names(version):
    """The modules paltwin can compare: the DOL and the modules of build/<version>/config.json."""
    cfg = BUILD_ROOT / version / "config.json"
    return ["main"] + [m["name"] for m in json.loads(cfg.read_text())["modules"]] if cfg.exists() else []


def twin_candidates(pal_n, usa_n, pal_bad, usa_bad, dropped, orphans, covered, min_size=TWIN_MIN_SIZE):
    """[(PAL name, USA name, how)] of the twin pairs of one module that paltwin would judge and that no row covers. `pal_n` / `usa_n`:
    {name: instruction count}; `*_bad`: names whose object disagrees with symbols.txt (left out); `dropped`: same-name pairs `paltwin.pairing`
    gave up; `orphans`: {PAL name: USA name} (the repaired pairs included); `covered`: the names (either version) that a row of the table names.
    A pair is covered when the row names its PAL name or its USA name."""
    out = []
    for pn, n in sorted(pal_n.items()):
        if n < min_size or pn in pal_bad:
            continue
        if pn in usa_n and pn not in usa_bad and pn not in dropped:
            un, how = pn, "name"
        elif orphans.get(pn) in usa_n and usa_n[orphans[pn]] >= min_size:
            un, how = orphans[pn], "orphan twin"
        else:
            continue
        if pn not in covered and un not in covered:
            out.append((pn, un, how))
    return out


def twin_entry(m, pn, un, how, hit):
    """The `twin_unlisted` entry of one pair paltwin judged REAL (`hit` is judge_pairs's tuple for it)."""
    verdict, cos, real, renamed, _same = hit
    twin = {"verdict": verdict, "kinds": dict(sorted(cos.items())), "real": len(real), "first_real": [x[:240] for x in real[:2]]}
    if renamed:
        twin["callees_renamed"] = [list(x) for x in renamed]
    return {"module": m, "usa": un, "pal": pn, "kind": "code", "class": "differs", "set": "twin_unlisted", "paired_by": how,
            "evidence": ["paltwin: %s (twin by %s), %d finding(s), first: %s; no row of this table covers the pair" % (verdict, how, len(real), real[0][:200])],
            "twin": twin}


USA_TEXT_HOSTS = {"usa_unlisted": ("weak_usa_fallback",), "twin_unlisted": ("weak_usa_fallback", "listed_by_unit")}
USA_BLOCK = "usa_unlisted_usa_block"      # by_set key of the rows whose USA text sits in a PAL-compiled file (host role `usa_block`)


def host_of(own, n):
    """What the port compiles for USA symbol `n` according to the ownership table `own`: the definition the table picks among the
    compile files (file, role), else the arm file whose definition the port's link keeps (`arm_defs`; role `arm`: the USA unit compiled with
    the version's defines, PAL text only where it has an arm), else the weak USA fallback."""
    host = {"how": "weak_usa_fallback", "file": None, "role": None, "version_arm": None}
    d = own["defs"].get(n)
    arm = own.get("arm_defs", {}).get(n)
    if d:
        pick = d["pick"]
        roles = dict(x.split(":") for x in d["definers"])
        host.update(how="strong:" + d["basis"], file=own["files"][pick]["file"] if pick is not None else None,
                    role=po.ROLE_NAMES[roles.get(str(pick), "c")] if pick is not None else None)
    if arm and arm[1] is not None:
        host.update(how="strong:arm_file", file=own["arm_files"][arm[1]]["file"], role="arm")
    return host


def runs_usa_text(r):
    """Which kind of USA text the port runs for the row or entry on PAL: `usa_unlisted` (the weak fallback, or for a twin_unlisted entry also the
    file of a unit that lists the symbol), `usa_unlisted_usa_block` (a `usa_unlisted` row whose strong definition is USA code kept inside a
    PAL-compiled file: ownership role `usa_block`), or None (PAL text of its own, a `copy`, a foreign-version definition). An arm file
    (role `arm`) is the USA text too, except for the functions it has an arm for, and counts in the row's own set."""
    h = r.get("host") or {}
    if h.get("how") in USA_TEXT_HOSTS.get(r["set"], ()) or (h.get("role") == "arm" and r["set"] in USA_TEXT_HOSTS):
        return r["set"]
    if r["set"] == "usa_unlisted" and h.get("role") == "usa_block":
        return USA_BLOCK
    return None


def needs_verdict(r):
    """A row or entry that differs, runs USA text on the PAL host and has no PAL arm: it must carry a triage verdict (held, or the arm). For a
    row that is the weak USA fallback (no PAL-compiled definition) or, since tool version 7, USA code inside a PAL-compiled file (role
    `usa_block`: customize `fn_3_15A0`). For a `twin_unlisted` entry it is also the file of a unit that lists the
    symbol for the version (`listed_by_unit`): the port compiles the USA text of that file under -DVERSION_GFZP01, and `version_arm` says
    whether the file carries a PAL arm for this symbol. A fragment (`listed_by_fragment`) or a definition the ownership table picked
    (`strong:*`, any other role) is PAL text of its own and is not counted here, as for the rows."""
    return r["set"] in TRIAGE_SETS and r["kind"] == "code" and r["class"] == "differs" and \
        runs_usa_text(r) is not None and not (r.get("host") or {}).get("version_arm")


def without_arm(rows):
    """summary.differs_without_arm of the rows and entries (both sets); `by_set` splits the weak-fallback rows from the `usa_block` ones."""
    no_arm = [r for r in rows if needs_verdict(r)]
    return {"total": len(no_arm), "held": sum(1 for r in no_arm if (r.get("triage") or {}).get("verdict") == "held"),
            "untriaged": sum(1 for r in no_arm if "triage" not in r),
            "by_set": {s: sum(1 for r in no_arm if runs_usa_text(r) == s) for s in TRIAGE_SETS + (USA_BLOCK,)}}


def format_problem(old, path):
    """None when the table `old` was written by this tool version, else the message of the stale check (a file of another version has
    other keys and another meaning: it is stale before any compare)."""
    v = old.get("tool_version") if isinstance(old, dict) else None
    if v == TOOL_VERSION:
        return None
    return "pal_differs: %s is from tool version %s, this tool writes version %d: stale (regenerate it)" % (path, v, TOOL_VERSION)


# --- tu_whole_listed: the functions of the regional translation units (round 15) -------------------------------------------

LISTED_ROW_KINDS = ("tu_whole",)     # the file kinds of the regional fragments whose functions get a `tu_whole_listed` row


def verdict_class(verdict, cos):
    """The class of a paltwin verdict (judge_pairs): IDENTICAL, or COSMETIC with all kinds equivalent / initial-equal, else `unknown` (cosmetic kinds
    that are not proofs: -16B, regalloc, line ...); REAL is `differs`."""
    if verdict == "REAL":
        return "differs"
    if verdict == "IDENTICAL":
        return "identical"
    if all(k in EQUIVALENT_KINDS for k in cos):
        return "equivalent"
    return "equivalent_initial" if all(k in INITIAL_KINDS for k in cos) else "unknown"


def twin_gap_reason(name, info, min_size=TWIN_MIN_SIZE):
    """Why paltwin gave no verdict for the function `name` of one module. `info`: (PAL {name: insns}, USA {name: insns}, PAL stale names, USA stale
    names, dropped same-name pairs) as unlisted_twins keeps them, or the string status of a module paltwin could not open."""
    if isinstance(info, str):
        return info
    if info is None:
        return "paltwin did not run on the module: not compared"
    pal_n, usa_n, pal_bad, usa_bad, dropped = info
    if name in pal_bad or name in usa_bad:
        return "the retail object of that name disagrees with symbols.txt (stale content): not compared"
    if name not in pal_n:
        return "no PAL function of that name in the retail objects: nothing to compare"
    if pal_n[name] < min_size:
        return "fewer than %d instructions in PAL (%d): paltwin does not compare it" % (min_size, pal_n[name])
    if name not in usa_n:
        return "no USA function of that name: a twin under another name is not paired"
    if name in dropped:
        return "the same-name pair was given up (paltwin.pairing) and no orphan twin pairs it"
    return "paltwin gave no verdict for the pair"


def tu_whole_row(module, name, frag_file, unit, judged, entry, info, covered_by):
    """The `tu_whole_listed` row of code function `name`, which a tu_whole fragment lists. `judged`: (PAL name, USA name, how, hit) of the pair
    paltwin judged (hit: judge_pairs's tuple) or None; `entry`: the twin_unlisted entry of the pair (a REAL one) or None; `covered_by`: another
    row of the table that names the function, or None."""
    row = {"module": module, "usa": name, "pal": name, "kind": "code", "class": "unknown", "evidence": [], "fragment": unit,
           "set": "tu_whole_listed", "host": {"how": "listed_by_fragment", "file": frag_file, "role": None, "version_arm": None},
           "tu_whole": {"fragment_file": frag_file}}
    if entry is not None:
        row.update(usa=entry["usa"], pal=entry["pal"], twin=entry["twin"], **{"class": entry["class"]})
        row["twin_unlisted"] = True
        if "triage" in entry:
            row["triage"] = entry["triage"]
        row["evidence"].append("paltwin: REAL (%s), %d finding(s): the pair is an entry of twin_unlisted, which carries the triage" % (
            entry["paired_by"], entry["twin"]["real"]))
    elif judged is not None and judged[3] is not None:
        pn, un, how, (verdict, cos, real, renamed, _same) = judged
        row.update(usa=un, pal=pn, **{"class": verdict_class(verdict, cos)})
        row["twin"] = {"verdict": verdict, "kinds": dict(sorted(cos.items())), "real": len(real)}
        if renamed:
            row["twin"]["callees_renamed"] = [list(x) for x in renamed]
        row["evidence"].append("paltwin: %s (twin by %s), %s" % (
            verdict, how, ", ".join("%s %d" % kv for kv in sorted(cos.items())) or "no difference"))
    elif covered_by is not None:
        row["class"] = covered_by["class"]
        row["evidence"].append("another row of the table judges this function: set %s, %s / %s" % (covered_by["set"], covered_by["usa"], covered_by["pal"]))
    else:
        row["evidence"].append(twin_gap_reason(name, info))
    return row


# --- the USA fallback, per unit (round 15, the port's M-160 request 4) -----------------------------------------------------------

FALLBACK_SCHEMA = {
    "tool_version": "this tool's TOOL_VERSION; a report of another version is stale",
    "version": "the PAL version the fallback is for", "table": "the pal_differs.json this report was made with (same run)",
    "summary": "units, symbols (code / data), host_only names, and the counts by class and by host",
    "units[]": "one per USA source file (module + file, the compile file of the manifest) with a symbol that no PAL unit or fragment lists",
    "units[].kind": "manifest kind of the file: data / unit / collapsed / tu_whole / tu_split / asm",
    "units[].usa_symbols / pal_listed": "symbols of the file in units.json / those among them that PAL lists (the rest is `symbols`)",
    "units[].hosts": "{host.how|role: count}: weak_usa_fallback = the USA object's member; strong:* = a definition inside a PAL-compiled file (strong:arm_file|arm = a USA unit with PAL arms that the port compiles with PAL's defines)",
    "units[].symbols[]": "name, pal (the twin's name when it differs), kind (code|data), class, table_class, reason, host, triage (verdict or null)",
    "class": "identical | equivalent | equivalent_initial | reviewed | differs_with_arm | differs_without_arm | held | unknown (data: unknown unless sizes differ)",
    "units[].host_only[]": "{name, line, static}: top-level functions defined only in text MWCC does not see (`__MWERKS__` excluded) that no manifest symbol names",
}
CLASS_OF = {"identical": "identical", "equivalent": "equivalent", "equivalent_initial": "equivalent_initial", "reviewed": "reviewed",
            "unknown": "unknown", "pal_only": "unknown"}
# What the port named in M-160 request 4 (2026-12-21): functions and units that must be in the report, each with a class.
PORT_NAMED_FUNCTIONS = (("main", "OSInitAlarm"), ("main", "fn_8008C124"))
PORT_NAMED_UNITS = tuple("rel/main_rel/%s.c" % n for n in ("camera_c", "face", "print", "rep_memcard", "rob", "screen_effect_b", "spline_e", "sprite"))
PORT_NAMED_HOST_ONLY = ("rel/title/data/lbl_8_data_8420.c", 13, "title_data_")


def fallback_class(r):
    """The class of a `usa_unlisted` row in the port's vocabulary: the table's own for identical / equivalent* / reviewed / unknown, and for a
    `differs` row `differs_with_arm` (a PAL arm in the host C), `held` (a triage verdict says the arm is missing and why) or `differs_without_arm`."""
    c = r["class"]
    if c != "differs":
        return CLASS_OF.get(c, "unknown")
    h = r.get("host") or {}
    if h.get("version_arm") or (r.get("triage") or {}).get("verdict") == "arm_written":
        return "differs_with_arm"
    return "held" if (r.get("triage") or {}).get("verdict") == "held" else "differs_without_arm"


def fallback_reason(r, limit=300):
    """One line for the class of a row: the triage's own reason, else the first proof of the difference, else the first evidence line."""
    t = r.get("triage")
    if t:
        text = "%s (%s): %s" % (t["verdict"], t.get("round", "?"), t["why"])
    elif r["class"] == "differs" and (r.get("host") or {}).get("version_arm"):
        text = "PAL arm in the host C (%s)" % (r["host"].get("arm_by") or "code")
    elif r["class"] == "differs" and (r.get("twin") or {}).get("first_real"):
        text = "retail: " + r["twin"]["first_real"][0]
    elif r["class"] == "differs" and r.get("asm_diff") and (r["asm_diff"].get("first") or {}).get("usa"):
        f = r["asm_diff"]["first"]
        text = "retail asm differs, first at +0x%X: %s => %s" % (f["offset"], f["usa"], f["pal"])
    else:
        text = r["evidence"][0] if r["evidence"] else r["class"]
    return text if len(text) <= limit else text[:limit - 3] + "..."


HOST_COND = re.compile(r"^\s*#\s*(if|ifdef|ifndef|elif|else|endif)\b(.*)$")
C_KEYWORDS = {"if", "while", "for", "switch", "return", "sizeof", "else", "do", "case", "defined", "__attribute__", "__declspec", "aligned", "section"}


def arm_of(directive, cond):
    """Which arm of an `#if` chain only the host compiles: "first" (`#ifndef __MWERKS__`, `#if ... && !defined(__MWERKS__)`), "else" (`#ifdef __MWERKS__`,
    `#if defined(__MWERKS__)` alone) or None (a condition that is not about __MWERKS__, or one this reading does not trust: `||`)."""
    if "__MWERKS__" not in cond or "||" in cond:
        return None
    if directive == "ifndef":
        return "first"
    if directive == "ifdef":
        return "else"
    return "first" if re.search(r"!\s*defined\s*\(?\s*__MWERKS__", cond) else "else"


def host_only_definitions(text):
    """[(name, line, is_static)] of the top-level function definitions of C `text` that exist only where MWCC does not compile: the host arm of an
    `#if` chain on __MWERKS__ (`arm_of`). A tracker of the preprocessor arms and of the brace depth with the comments, strings and character literals
    taken out, not a parser: the text before a `{` that opens at depth 0 is a header; it is a function when it ends with `)` (attributes aside),
    has no `=`, does not start with typedef / struct / enum / union, and `name` is the first identifier followed by `(` that is not a `(*` declarator."""
    stack, out, depth, buf, in_comment = [], [], 0, [], False
    for no, raw in enumerate(text.splitlines(), 1):
        m = None if in_comment else HOST_COND.match(raw)
        if m:
            d, cond = m.groups()
            if d in ("if", "ifdef", "ifndef"):
                stack.append([arm_of(d, cond.strip()), False])
            elif d in ("else", "elif") and stack:
                stack[-1][1] = True
            elif d == "endif" and stack:
                stack.pop()
            continue
        host = any(k is not None and (k == "first") != flipped for k, flipped in stack)
        i, n = 0, len(raw)
        while i < n:
            c = raw[i]
            if in_comment:
                j = raw.find("*/", i)
                in_comment, i = (False, j + 2) if j >= 0 else (True, n)
            elif raw.startswith("/*", i):
                in_comment, i = True, i + 2
            elif raw.startswith("//", i):
                break
            elif c in "\"'":
                j = i + 1
                while j < n and raw[j] != c:
                    j += 2 if raw[j] == "\\" else 1
                buf.append(c * 2) if depth == 0 else None
                i = j + 1
            else:
                if c == "{":
                    if depth == 0 and host:
                        head = "".join(buf).strip()
                        head = re.sub(r"__attribute__\s*\(\(.*?\)\)\s*$", "", head).strip()
                        name = next((mm.group(1) for mm in re.finditer(r"\b([A-Za-z_]\w*)\s*\((?!\s*\*)", head) if mm.group(1) not in C_KEYWORDS), None)
                        if name and head.endswith(")") and "=" not in head and not re.match(r"^(typedef|struct|enum|union)\b", head):
                            out.append((name, no, bool(re.match(r"^(?:\w+\s+)*static\b", head))))
                    depth += 1
                    buf = []
                elif c == "}":
                    depth = max(depth - 1, 0)
                    buf = []
                elif c == ";" and depth == 0:
                    buf = []
                elif depth == 0:
                    buf.append(c)
                i += 1
        if depth == 0:
            buf.append(" ")
    return out


def host_only_names(text, symbols):
    """host_only_definitions of `text` without the names a manifest symbol of the unit already has (those are PAL arms of USA functions)."""
    seen, out = set(symbols), []
    for name, line, static in host_only_definitions(text):
        if name not in seen:
            seen.add(name)
            out.append({"name": name, "line": line, "static": static})
    return out


def fallback_units(rows, version, file_of, kind_of_file, usa_count, listed_count, read_source):
    """The per-unit report of the USA fallback from the `usa_unlisted` rows of the table. `file_of` {(module, symbol): USA compile file}, `kind_of_file`
    {file: manifest kind}, `usa_count` / `listed_count` {file: symbols the unit lists / PAL lists}, `read_source(file)` -> C text or None.
    Every `usa_unlisted` row is in exactly one unit; the units are sorted by (module, file)."""
    units = collections.OrderedDict()
    for r in rows:
        if r["set"] != "usa_unlisted":
            continue
        f = file_of.get((r["module"], r["usa"])) or "?"
        u = units.setdefault((r["module"], f), {"module": r["module"], "file": f, "kind": kind_of_file.get(f), "usa_symbols": usa_count.get(f, 0),
                                                "pal_listed": listed_count.get(f, 0), "hosts": collections.Counter(), "symbols": []})
        h = r.get("host") or {}
        how = h.get("how") or "-"
        u["hosts"][how + ("|" + h["role"] if h.get("role") else "")] += 1
        sym = {"name": r["usa"], "kind": r["kind"], "class": fallback_class(r), "table_class": r["class"], "reason": fallback_reason(r),
               "host": {k: h.get(k) for k in ("how", "role", "file", "arm_file", "version_arm", "arm_by") if h.get(k) is not None},
               "triage": (r.get("triage") or {}).get("verdict")}
        if r["pal"] and r["pal"] != r["usa"]:
            sym["pal"] = r["pal"]
        u["symbols"].append(sym)
    out, by_class, by_host, n_code, n_data, n_host = [], collections.Counter(), collections.Counter(), 0, 0, 0
    for key in sorted(units):
        u = units[key]
        u["symbols"].sort(key=lambda x: (x["kind"], x["name"]))
        text = read_source(u["file"]) if u["file"] != "?" else None
        u["host_only"] = host_only_names(text, {x["name"] for x in u["symbols"]} | set()) if text else []
        u["hosts"] = dict(sorted(u["hosts"].items()))
        u["counts"] = dict(sorted(collections.Counter("%s/%s" % (x["kind"], x["class"]) for x in u["symbols"]).items()))
        for x in u["symbols"]:
            by_class[x["kind"] + "/" + x["class"]] += 1
            n_code += x["kind"] == "code"
            n_data += x["kind"] == "data"
        for k, v in u["hosts"].items():
            by_host[k] += v
        n_host += len(u["host_only"])
        out.append(u)
    return {"summary": {"units": len(out), "symbols": n_code + n_data, "code": n_code, "data": n_data, "host_only": n_host,
                        "by_class": dict(sorted(by_class.items())), "by_host": dict(sorted(by_host.items()))},
            "units": out}


def check_fallback_units(doc):
    """[problem] of a written report against what the port named (PORT_NAMED_*): every named function must be in some unit with a class, every named
    unit must be there with each symbol classed, the title data file must name its 13 `title_data_*` / `title_step_*` accessors, and every symbol of every unit
    must have a class of the vocabulary."""
    bad, units = [], doc.get("units", [])
    classes = {"identical", "equivalent", "equivalent_initial", "reviewed", "differs_with_arm", "differs_without_arm", "held", "unknown"}
    syms = {(u["module"], x["name"]): x for u in units for x in u["symbols"]}
    for m, n in PORT_NAMED_FUNCTIONS:
        x = syms.get((m, n))
        if x is None:
            bad.append("named function %s/%s is in no unit of the report" % (m, n))
        elif x.get("class") not in classes:
            bad.append("%s/%s has no class (%r)" % (m, n, x.get("class")))
    by_file = {u["file"]: u for u in units}
    for f in PORT_NAMED_UNITS:
        u = by_file.get(f)
        if u is None:
            bad.append("named unit %s is not in the report" % f)
        elif not u["symbols"]:
            bad.append("named unit %s lists no symbol" % f)
    f, count, prefix = PORT_NAMED_HOST_ONLY
    u = by_file.get(f)
    got = [x["name"] for x in (u or {}).get("host_only", ())]
    if u is None:
        bad.append("named unit %s is not in the report" % f)
    elif len(got) != count or not any(g.startswith(prefix) for g in got):
        bad.append("%s names %d host-only definitions (%s), the port counts %d" % (f, len(got), ", ".join(got[:4]), count))
    for u in units:
        for x in u["symbols"]:
            if x.get("class") not in classes:
                bad.append("%s/%s of %s has no class (%r)" % (u["module"], x.get("name"), u["file"], x.get("class")))
    return bad


def fallback_report(table, version):
    """The `--fallback-units` document for a built table: fallback_units() with the manifest's file of every symbol, the kind of each file and the
    symbols each file lists for the version (the manifest read through version_manifest / pal_ownership, read-only)."""
    versions, units, frags = vm.load()
    _files, _usrc, owners, _others, usa, _twice = po.listed_tables(version, versions, units, frags)
    per_tu = collections.Counter(u["tu"] for u in units if u.get("tu"))
    kind_of_file, usa_count, listed_count = {}, collections.Counter(), collections.Counter()
    for u in units:
        f, k = vm.compile_file(u, per_tu)
        kind_of_file.setdefault(f, k)
        for sym in u["symbols"]:
            usa_count[f] += 1
            listed_count[f] += (u["module"], sym) in owners
    file_of = {k: sorted(v)[0] for k, v in usa.items()}

    def read_source(f):
        path = ROOT / "src" / f
        return path.read_text(errors="replace") if path.exists() else None

    rep = fallback_units(table["rows"], version, file_of, kind_of_file, usa_count, listed_count, read_source)
    return collections.OrderedDict(
        [("tool", "tools/portable/pal_differs.py"), ("tool_version", TOOL_VERSION), ("version", version), ("canonical", vm.CANONICAL),
         ("table", "docs/pal_differs.json"), ("schema", FALLBACK_SCHEMA)] + list(rep.items()))


# --- the table -----------------------------------------------------------------------------------------------------------

def unlisted_twins(rows, twin_host, arm_pass, asm_of, version):
    """Step 5 of build(): the `twin_unlisted` entries and the per-module status. Judges, with paltwin.judge_pairs, the pairs no row covers
    (`twin_candidates`); an entry per REAL pair gets its host (`twin_host`, the arm compare through `arm_pass`) and the asm pair its digest is
    made of (`asm_of`, paltwin's two functions). -> (entries, status, judged {(module, PAL name): (PAL name, USA name, how, hit)} of EVERY
    pair judged, REAL or not, info {module: the sizes and stale names twin_gap_reason reads})."""
    import paltwin as pt
    root = BUILD_ROOT.resolve().parent
    covered = collections.defaultdict(set)
    for r in rows:
        if r["kind"] == "code":
            for k in ("usa", "pal"):
                if r[k]:
                    covered[r["module"]].add(r[k])
    entries, status, todo, real_of, judged, info = [], {}, collections.defaultdict(list), {}, {}, {}
    for m in (TWIN_MODULES if TWIN_MODULES is not None else twin_module_names(version)):
        try:
            pal, usa_v = pt.open_versions(root, m, version, vm.CANONICAL)
            pr = pt.pairing_of(root, m, version, vm.CANONICAL)
        except SystemExit:
            status[m] = info[m] = "paltwin cannot open the module (config.json, objects or objdump missing)"
            continue
        pal_n, usa_n = {n: len(f.ins) for n, f in pal.funcs.items()}, {n: len(f.ins) for n, f in usa_v.funcs.items()}
        dropped = set(pr["dropped"]) if ORPHAN_TWINS else set()
        info[m] = (pal_n, usa_n, set(pal.stale_content), set(usa_v.stale_content), dropped)
        cands = twin_candidates(pal_n, usa_n, set(pal.stale_content), set(usa_v.stale_content), dropped,
                                pr["orphans"] if ORPHAN_TWINS else {}, covered[m])
        res = pt.judge_pairs(root, m, [(p, u) for p, u, _how in cands], version, vm.CANONICAL) if cands else {}
        n_real = 0
        for p, u, how in cands:
            hit = res.get(p)
            if hit is not None:
                judged[(m, p)] = (p, u, how, hit)
            if hit is None or hit[0] != "REAL":
                continue
            n_real += 1
            e = twin_entry(m, p, u, how, hit)
            real_of[id(e)] = hit[2]
            asm_of[id(e)] = (usa_v.funcs[u], pal.funcs[p])
            h = twin_host(m, u, p, todo)
            if h is not None:
                e["host"] = h
            entries.append(e)
        status[m] = {"pairs_judged": len(cands), "real": n_real}
    arm_pass(entries, todo)
    for e in entries:
        if str((e.get("host") or {}).get("arm_by")).startswith("data read") and not all(x.startswith(DATA_FINDINGS) for x in real_of[id(e)]):
            cls = e["class"]
            revoke_data_arm(e, "the retail code also differs in more than data references (first: %s)" % (real_of[id(e)][0][:80],))
            e["class"] = cls         # an entry is `differs` by paltwin's verdict, not by the arm
    entries.sort(key=lambda e: (e["module"], e["usa"], e["pal"]))
    return entries, status, judged, info


def build(version, ownership_path):
    versions, units, frags = vm.load()
    files, usrc, owners, others, usa, twice = po.listed_tables(version, versions, units, frags)
    kind_of = {(u["module"], s): ("data" if u.get("data") else "code") for u in units for s in u["symbols"]}
    pal_split, frag_of = set(), {}
    for u in frags:
        if version in u.get("matching_for", []):
            for s in u["symbols"]:
                frag_of.setdefault((u["module"], s), u)
                if u.get("pal_split"):
                    pal_split.add((u["module"], s))
    own = json.loads(Path(ownership_path).read_text()) if ownership_path and Path(ownership_path).exists() else None
    usym, psym = load_symbols(vm.CANONICAL), load_symbols(version)
    uasm, pasm = load_asm(vm.CANONICAL), load_asm(version)
    pname_at = {m: {s["addr"]: n for n, s in d.items() if s["kind"] == "function"} for m, d in psym.items()}
    pal_by_asm_name = {m: {f.name: f for f in fs.values()} for m, fs in pasm.items()}
    uname_at = {m: {s["addr"]: n for n, s in d.items() if s["kind"] == "function"} for m, d in usym.items()}
    shapes = {}
    for tag, asm in (("usa", uasm), ("pal", pasm)):
        for m, fs in asm.items():
            c = collections.defaultdict(list)
            for a, f in fs.items():
                if len(f.insns) >= 4:
                    c[shape(f)].append(a)
            shapes[(tag, m)] = c
    shapes = collections.defaultdict(lambda: collections.defaultdict(list), shapes)
    sim_pal, sim_usa = Similar(pasm), Similar(uasm)
    doc_pal = {k: v for k, v in DOC_TWINS.items()}
    doc_usa = {(m, v): n for (m, n), v in DOC_TWINS.items()}

    pairs_of = {}

    def pairing(m):
        """paltwin.pairing_of for module m (computed once; an empty pairing when paltwin cannot open the module)."""
        if m not in pairs_of:
            import paltwin as pt
            try:
                pairs_of[m] = pt.pairing_of(BUILD_ROOT.resolve().parent, m, version, vm.CANONICAL)
            except SystemExit:
                pairs_of[m] = {"orphans": {}, "repaired": {}, "dropped": [], "suspects": [], "candidates": []}
        return pairs_of[m]

    def orphan_inv(m):
        """{USA name: PAL name} of the orphan twins of module m, the repaired name pairs included."""
        return {u: p for p, u in pairing(m)["orphans"].items()}

    def suspect_of(m, name):
        return next((x for x in pairing(m)["suspects"] if x["name"] == name), None)

    def pair_suspect(m, name, note=None):
        """The `pair_suspect` field of a row: the same-name pair (USA `name` with PAL `name`) is below opcode ratio 0.8 and paltwin.pairing
        found a better partner (repaired: the row now pairs it; candidate / split: the pair was kept, the field says why). None when no
        better partner exists (the low ratio alone is in `name_pair_audit`)."""
        x = suspect_of(m, name)
        if x is None or x["verdict"] == "kept":
            return None
        d = {"verdict": x["verdict"], "name_ratio": x["ratio"], "usa_insns": x["usa_insns"], "pal_insns": x["pal_insns"],
             "size_ratio": x["size_ratio"], "callees": x["callees"], "better": x["twin"]}
        if note:
            d["note"] = note
        return d

    def judge(row, uf, pf, how):
        """Fill class/evidence from the retail asm of the two functions."""
        asm_of[id(row)] = (uf, pf)
        ok, detail = compare(uf, pf)
        if ok:
            row["class"] = "identical"
            row["evidence"].append("retail asm exact (twin by %s; code only: symbol operands paired 1:1, callees and tables not compared)" % how)
        elif detail["val_rows"] == 0:
            row["evidence"].append("retail asm differs only in symbol operands (names, +offsets, @suffixes) on %d of %d rows (twin by %s): "
                                   "not a proof of a code difference" % (detail["rows"], len(uf.insns), how))
            row["asm_diff"] = detail
        else:
            row["class"] = "differs"
            row["evidence"].append("retail asm differs (twin by %s): %d of %d rows (%d in a mnemonic, register or number)%s" % (
                how, detail["rows"], max(detail["usa_insns"], detail["pal_insns"]), detail["val_rows"],
                "" if detail["same_mnemonics"] else ", mnemonics differ"))
            row["asm_diff"] = detail

    def host_for(m, n, kind, todo):
        """What the port compiles for USA symbol n: the weak USA fallback, or the strong definition the ownership table picks (file, role); the
        file to compile twice (version and GFZE01) for the arm compare goes into `todo` {file: [symbols]}."""
        if own is None:
            return None
        host = host_of(own, n)
        if host["file"] and kind == "code":
            todo[host["file"]].append(n)
        if kind == "code" and not host.get("file"):
            cand = sorted(f for f in usa.get((m, n), ()) if (ROOT / "src" / f).exists() and f.endswith(".c"))
            if cand:
                host["arm_file"] = cand[0]
                todo[cand[0]].append(n)
        return host

    def twin_host(m, un, pn, todo):
        """The host state of a `twin_unlisted` entry. host_for's weak fallback means "nothing the port compiles defines the symbol", which is
        not what these functions are: the USA symbol is almost always LISTED for the version (a unit of units.json selected for it, or a regional
        fragment), so the port compiles the file that lists it. `how`: `strong:<basis>` (the ownership table picked a definition: file, role),
        `listed_by_unit` (the unit's file as the PAL manifest compiles it: the USA text under -DVERSION_GFZP01), `listed_by_fragment` (a regional
        file of the version: PAL text of its own, which an arm compare against the USA build cannot judge), `weak_usa_fallback` (a unit lists
        the USA symbol for another version only), `no_unit` (no unit of any version lists the name: no C in either build). `listed_by` names the
        listing file. The file to compile twice for the arm compare goes into `todo`."""
        if own is None:
            return None
        lb = owners.get((m, un)) or owners.get((m, pn))
        mine = collections.defaultdict(list)
        h = host_for(m, un, "code", mine)
        h["listed_by"] = {"file": files[lb[0]]["file"], "fragment": lb[1] == "f"} if lb else None
        if h["how"] == "weak_usa_fallback":
            if lb:
                h.update(how="listed_by_fragment" if lb[1] == "f" else "listed_by_unit", file=files[lb[0]]["file"])
                h.pop("arm_file", None)
                mine = {h["file"]: [un]}
            elif not h.get("arm_file"):
                h["how"] = "no_unit"
        for f, names in mine.items():
            todo[f].extend(names)
        return h

    rows, used_pal, arm_todo, asm_of = [], set(), collections.defaultdict(list), {}
    covered_names = set(owners)
    # 1. every USA symbol that no PAL unit or fragment lists
    for (m, n) in sorted(k for k in usa if k not in owners):
        kind = kind_of.get((m, n), "code")
        row = {"module": m, "usa": n, "pal": None, "kind": kind, "class": "unknown", "evidence": [], "fragment": None, "set": "usa_unlisted"}
        us, ps = usym.get(m, {}).get(n), psym.get(m, {}).get(n)
        name_dropped = ORPHAN_TWINS and kind == "code" and n in pairing(m)["dropped"]      # the same-name pair is not a twin pair: paltwin.pairing found the real twin
        if name_dropped:
            ps = None
        if own is not None:
            row["host"] = host_for(m, n, kind, arm_todo)
        pf, how = None, None
        if kind == "code" and us is not None and us["kind"] in ("function", None):
            uf = uasm.get(m, {}).get(us["addr"])
            if ps is not None and ps["kind"] in ("function", None):
                pf, how = pasm.get(m, {}).get(ps["addr"]), "name"
            if pf is None and n in pal_by_asm_name.get(m, {}) and not name_dropped:
                pf, how = pal_by_asm_name[m][n], "name (asm)"
            if pf is None and uf is not None and ORPHAN_TWINS and n in orphan_inv(m):
                pf = pal_by_asm_name.get(m, {}).get(orphan_inv(m)[n])
                how = ("repaired name pair (the PAL function of the same name is not alike; mutual best opcode ratio >= 0.9 with an orphan, call graph agrees: paltwin.pairing)"
                       if name_dropped else
                       "orphan twin (mutual best opcode ratio >= 0.9 among the functions neither version names alike: paltwin.orphan_pairs)")
            if pf is None and uf is not None:
                k = shape(uf)
                ua, pa = shapes[("usa", m)].get(k, []), shapes[("pal", m)].get(k, [])
                if len(ua) == 1 and len(pa) == 1 and len(uf.insns) >= 4:
                    pf, how = pasm[m][pa[0]], "content (unique masked match)"
            if pf is not None:
                used_pal.add((m, pf.addr))
                row["pal"] = pname_at.get(m, {}).get(pf.addr) or pf.name
                ps_ = pair_suspect(m, n)
                if ps_:
                    row["pair_suspect"] = ps_
                if uf is None:
                    row["evidence"].append("no USA retail asm at 0x%X" % us["addr"])
                elif ps and ps["size"] and us["size"] and ps["size"] != us["size"]:
                    judge(row, uf, pf, how)
                    row["class"] = "differs"
                    row["evidence"].insert(0, "symbols.txt size usa 0x%X, pal 0x%X" % (us["size"], ps["size"]))
                else:
                    judge(row, uf, pf, how)
            else:
                row["evidence"].append("PAL twin not located (no PAL symbol of that name with asm, no unique masked match)")
                if uf is not None and len(uf.insns) >= 4:
                    r, a = sim_pal.best(m, uf)
                    if a is not None and r >= SIM_THRESHOLD:
                        g = pasm[m][a]
                        row["similar"] = {"pal": pname_at.get(m, {}).get(a) or g.name, "mnemonic_ratio": round(r, 3)}
        elif kind == "data" and us is not None:
            if ps is None:
                row["evidence"].append("PAL symbols.txt has no symbol of this name")
            elif ps["size"] and us["size"] and ps["size"] != us["size"]:
                row["pal"] = n
                row["class"] = "differs"
                row["evidence"].append("symbols.txt size usa 0x%X, pal 0x%X" % (us["size"], ps["size"]))
            else:
                row["pal"] = n
                row["evidence"].append("PAL symbol present%s; bytes are not compared" % (
                    ", same size 0x%X" % us["size"] if ps["size"] and us["size"] else ", size not given in both"))
        if (m, n) in DOC_DIFFERS_SAME_NAME:
            row["evidence"].append(DOC_DIFFERS_SAME_NAME[(m, n)] + " (a statement)")
            if row["class"] == "unknown":
                row["class"] = "differs"
        if (m, n) in doc_pal:
            paln = doc_pal[(m, n)]
            dpf = pal_by_asm_name.get(m, {}).get(paln)
            uf = uasm.get(m, {}).get(us["addr"]) if us else None
            if dpf is not None and uf is not None and pf is None:
                used_pal.add((m, dpf.addr))
                row["pal"] = paln
                judge(row, uf, dpf, "docs twin")
            else:
                row["pal"] = row["pal"] or paln
            row["evidence"].append(DOC_TITLE + ": PAL twin %s (a statement, not compared here unless the line above says so)" % paln)
            if row["class"] == "unknown" and dpf is None:
                row["class"] = "differs"
        rows.append(row)
    if TRIAGE.exists():
        # an entry with `"pair": true` names the PAL twin of a USA row the tool could not locate (a person read both functions): the row is judged against it
        for e in json.loads(TRIAGE.read_text()):
            if not e.get("pair"):
                continue
            row = next((r for r in rows if r["set"] == "usa_unlisted" and r["module"] == e["module"] and r["usa"] == e["usa"] and r["kind"] == "code"), None)
            us = usym.get(e["module"], {}).get(e["usa"])
            pf = pal_by_asm_name.get(e["module"], {}).get(e["pal"])
            uf = uasm.get(e["module"], {}).get(us["addr"]) if us else None
            if row is not None and row["pal"] is None and pf is not None and uf is not None:
                used_pal.add((e["module"], pf.addr))
                row["pal"] = e["pal"]
                judge(row, uf, pf, "a triage pair hint")
                row["evidence"] = [x for x in row["evidence"] if not x.startswith("PAL twin not located")]
    # 2. the host side: the same file compiled for GFZE01 and for the version
    def arm_pass(items, todo):
        """Set host.version_arm / arm_by of the rows (or entries) `items` from the compile compare of the files in `todo`."""
        if not (todo and own is not None):
            return
        twins = {}
        for r in items:
            h = r.get("host")
            f = h and (h.get("file") or h.get("arm_file"))
            if f and r["kind"] == "code" and r["usa"] and r["pal"] and r["pal"] != r["usa"]:
                twins[(f, r["usa"])] = r["pal"]
        arms = version_arms(todo, version, twins)
        for r in items:
            h = r.get("host")
            f = h and (h.get("file") or h.get("arm_file"))
            if f and r["kind"] == "code":
                h["version_arm"], why = arms.get((f, r["usa"]), (None, None))
                if h["version_arm"]:
                    h["arm_by"] = why
                    r["evidence"].append("host build: %s compiled with -DVERSION_%s differs from -DVERSION_GFZE01 (%sa PAL arm or layout "
                                         "exists in the C or its headers)%s" % (f, version, "" if why == "code" else why + ": ", "" if h.get("file") else
                                                                                "; the file is not in the PAL manifest, it is only the USA fallback"))
                    if r["class"] in ("unknown",):
                        r["class"] = "differs"

    arm_pass(rows, arm_todo)
    def pal_host(name):
        if own is None:
            return None
        h = host_of(own, name)
        if h["how"] == "weak_usa_fallback":      # a PAL-only name: there is no USA object behind it
            return {"how": "none", "file": None}
        return {k: h[k] for k in ("how", "file", "role")}

    # 3. PAL-only symbols that a unit or fragment of the version lists
    usa_names = set(usa)
    for (m, n), (fi, why, ui) in sorted(owners.items()):
        if (m, n) in usa_names:
            continue
        u = frag_of.get((m, n))
        row = {"module": m, "usa": doc_usa.get((m, n)), "pal": n, "kind": kind_of.get((m, n)) or ("code" if psym.get(m, {}).get(n, {}).get("kind") == "function" else "data"),
               "class": "unknown", "evidence": [], "fragment": usrc[ui] if why == "f" else None, "set": "pal_listed_only"}
        if (m, n) in pal_split:
            row["class"] = "pal_only"
            row["evidence"].append("listed by a pal_split fragment: retail bytes that exist only in this version (no USA interval)")
        elif row["usa"]:
            row["class"] = "differs"
            row["evidence"].append(DOC_TITLE + ": USA twin %s" % row["usa"])
        else:
            row["evidence"].append("no USA symbol of this name; a twin under another name is not excluded (C exists, no PAL asm left to search)")
        rows.append(row)
    # 4. PAL retail functions that no unit lists, no USA name pairs with and no USA fallback covers
    for m, fs in sorted(pasm.items()):
        for addr, f in sorted(fs.items()):
            cur = pname_at.get(m, {}).get(addr) or f.name
            if (m, addr) in used_pal or (m, cur) in covered_names or (m, f.name) in covered_names:
                continue
            row = {"module": m, "usa": None, "pal": cur, "kind": "code", "class": "unknown", "evidence": [], "fragment": None, "set": "pal_retail_only"}
            k = shape(f)
            ua, pa = shapes[("usa", m)].get(k, []), shapes[("pal", m)].get(k, [])
            gave_up = ORPHAN_TWINS and (cur in pairing(m)["dropped"] or f.name in pairing(m)["dropped"])
            if ((m, cur) in usa_names or (m, f.name) in usa_names) and not gave_up:
                continue     # a USA symbol: its row is in usa_unlisted
            if gave_up:
                ps_ = pair_suspect(m, cur if cur in pairing(m)["dropped"] else f.name,
                                   "this PAL function only shares its NAME with the USA function: that function is paired with its better twin (see `better`)")
                if ps_:
                    row["pair_suspect"] = ps_
            if len(f.insns) >= 4 and len(ua) == 1 and len(pa) == 1:
                uf = uasm[m][ua[0]]
                row["usa"] = uname_at.get(m, {}).get(uf.addr) or uf.name
                judge(row, uf, f, "content (unique masked match)")
            elif len(f.insns) >= 4 and not ua:
                r, a = sim_usa.best(m, f)
                if r < SIM_THRESHOLD:
                    row["class"] = "pal_only"
                    row["evidence"].append("no USA symbol of this name, no USA function with its masked shape, best mnemonic similarity %.2f "
                                           "(threshold %.2f; %d insns)" % (r, SIM_THRESHOLD, len(f.insns)))
                else:
                    row["evidence"].append("no exact masked twin; a USA function is %.2f similar (not claimed as a twin)" % r)
                    row["similar"] = {"usa": uname_at.get(m, {}).get(a) or uasm[m][a].name, "mnemonic_ratio": round(r, 3)}
            else:
                row["evidence"].append("%s" % ("fewer than 4 instructions: no masked search" if len(f.insns) < 4 else
                                               "masked shape not unique (USA %d, PAL %d): twin not decided" % (len(ua), len(pa))))
            h = pal_host(cur)
            if h is not None:
                row["host"] = h
                if h["file"]:
                    row["evidence"].append("host: defined in %s (%s; host-only C, not built by MWCC for the version)" % (h["file"], h["role"]))
            rows.append(row)
    twin_modules = refine_with_paltwin(rows, version)
    # 5. REAL twin pairs that no row covers (a function a unit or fragment lists for the version, or a PAL name no row has)
    twin_rows, twin_status, twin_judged, twin_info = unlisted_twins(rows, twin_host, arm_pass, asm_of, version)
    triage = apply_triage(rows + twin_rows, asm_of)
    moved_back = callee_caveat(rows)
    for r in rows:
        oc = (r.get("twin") or {}).get("open_callees")
        if oc and r.get("triage", {}).get("verdict") == "no_arm_needed":
            triage["stale"].append("%s %s/%s: no_arm_needed, but its renamed callee(s) %s differ without a PAL arm (hold the row naming them)" % (
                r["module"], r["pal"], r["usa"], ", ".join(oc)))
    rows.sort(key=lambda r: (r["set"], r["module"], r["usa"] or "", r["pal"] or ""))
    # the honesty of the pairing: every same-name pair below opcode ratio 0.8 and every mutual best pair of ratio >= 0.8 that no row uses
    by_usa = {(r["module"], r["usa"]): r for r in rows if r["set"] == "usa_unlisted" and r["kind"] == "code"}
    by_pal = {(r["module"], r["pal"]): r for r in rows if r["pal"] and r["kind"] == "code"}
    name_pair_audit, pair_candidates = [], []
    if ORPHAN_TWINS:
        for m in sorted({r["module"] for r in rows if r["kind"] == "code"}):
            pr = pairing(m)
            for x in pr["suspects"]:
                u = by_usa.get((m, x["name"]))
                name_pair_audit.append(dict(module=m, **x, row_pal=(u or {}).get("pal"), row_class=(u or {}).get("class")))
            for c in pr["candidates"]:
                u, q = by_usa.get((m, c["usa"])), by_pal.get((m, c["pal"]))
                pair_candidates.append(dict(module=m, **c, usa_row=(u and {"pal": u["pal"], "class": u["class"]}),
                                            pal_row=(q and {"usa": q["usa"], "class": q["class"], "set": q["set"]}),
                                            used_by_a_row=bool(u and u["pal"] == c["pal"])))
    pair_summary = collections.OrderedDict(
        suspect_name_pairs=len(name_pair_audit),
        by_verdict=dict(sorted(collections.Counter(x["verdict"] for x in name_pair_audit).items())),
        pair_candidates=len(pair_candidates),
        pair_candidates_used_by_a_row=sum(1 for c in pair_candidates if c["used_by_a_row"]))
    # 6. the code functions a tu_whole regional fragment lists: PAL text of its own, judged against the USA retail object by paltwin when it can
    by_name = {}
    for (m, p), j in twin_judged.items():
        by_name[(m, p)] = by_name[(m, j[1])] = j
    entry_of = {}
    for e in twin_rows:
        entry_of[(e["module"], e["pal"])] = entry_of[(e["module"], e["usa"])] = e
    named_by = collections.defaultdict(list)
    for r in rows:
        for k in ("usa", "pal"):
            if r["kind"] == "code" and r[k]:
                named_by[(r["module"], r[k])].append(r)
    listed_rows = []
    for (m, n), (fi, why, ui) in sorted(owners.items()):
        if why == "f" and files[fi]["kind"] in LISTED_ROW_KINDS and kind_of.get((m, n)) == "code":
            listed_rows.append(tu_whole_row(m, n, files[fi]["file"], usrc[ui], by_name.get((m, n)), entry_of.get((m, n)),
                                            twin_info.get(m), (named_by.get((m, n)) or [None])[0]))
    rows += listed_rows
    rows.sort(key=lambda r: (r["set"], r["module"], r["usa"] or "", r["pal"] or ""))
    seen_names = {(r["module"], r[k]) for r in rows + twin_rows if r["kind"] == "code" for k in ("usa", "pal") if r[k]}
    no_row = collections.Counter("%s/%s" % (files[fi]["kind"], "fragment" if why == "f" else "unit") for (m, n), (fi, why, ui) in owners.items()
                                 if kind_of.get((m, n)) == "code" and (m, n) not in seen_names)
    newest = max((p.stat().st_mtime for _m, d in asm_dirs(version) for p in d.rglob("*.s")), default=0)
    import datetime
    summary = collections.OrderedDict()
    for st in ("usa_unlisted", "pal_listed_only", "pal_retail_only", "tu_whole_listed"):
        c = collections.Counter((r["kind"], r["class"]) for r in rows if r["set"] == st)
        summary[st] = {"%s/%s" % k: v for k, v in sorted(c.items())}
        summary[st]["total"] = sum(c.values())
    c = collections.Counter((r["kind"], r["class"]) for r in twin_rows)
    summary["twin_unlisted"] = {"%s/%s" % k: v for k, v in sorted(c.items())}
    summary["twin_unlisted"]["total"] = len(twin_rows)
    summary["pairing"] = pair_summary
    summary["differs_without_arm"] = without_arm(rows + twin_rows)
    on_copy = [r for r in rows if r["set"] == "usa_unlisted" and r["kind"] == "code" and r["class"] == "differs" and (r.get("host") or {}).get("role") == "copy"]
    summary["differs_on_copy"] = {"total": len(on_copy), "untriaged": sum(1 for r in on_copy if "triage" not in r)}
    summary["listed_without_row"] = dict(sorted(no_row.items()))
    arm_files = collections.defaultdict(list)
    for r in rows:
        h = r.get("host") or {}
        if r["set"] == "usa_unlisted" and h.get("version_arm") and (h.get("role") == "arm" or not h.get("file")):
            arm_files[h["file"] if h.get("role") == "arm" else h["arm_file"]].append(r["usa"])
    manifest_files = {f["file"] for f in files}
    hosts = collections.Counter(((r.get("host") or {}).get("how"), (r.get("host") or {}).get("role"), r["kind"]) for r in rows if r["set"] == "usa_unlisted")
    def twin_host_key(e):
        h = e.get("host") or {}
        lb = h.get("listed_by")
        return (e["module"], h.get("how"), ("fragment" if lb["fragment"] else "unit") if lb else "unlisted", "arm" if h.get("version_arm") else "no-arm")
    twin_hosts = collections.Counter(twin_host_key(e) for e in twin_rows)
    return {"tool": "tools/portable/pal_differs.py", "tool_version": TOOL_VERSION, "version": version, "canonical": vm.CANONICAL,
            "ownership_table": (os.path.relpath(ownership_path, ROOT) if own is not None else None),
            "sets": {"usa_unlisted": "USA symbols that no unit or fragment selected for the version lists (the port's USA fallback)",
                     "pal_listed_only": "symbols a selected unit or fragment lists that have no USA symbol of that name (C exists)",
                     "pal_retail_only": "PAL retail functions (asm) that no unit lists and no USA name pairs with (no C, no fallback)",
                     "tu_whole_listed": "code functions a tu_whole regional fragment lists (PAL C of its own): class from paltwin's verdict of the pair, or why none",
                     "twin_unlisted": "twin pairs paltwin.py judges REAL that no row names (section twin_unlisted, not part of `rows`)"},
            "totals": {"usa_symbols": len(usa), "usa_listed_for_version": sum(1 for k in usa if k in owners),
                       "usa_unlisted": sum(1 for k in usa if k not in owners), "version_symbols": len(owners)},
            "summary": summary,
            "twin_modules": twin_modules,
            "twin_unlisted_modules": twin_status,
            "triage": triage,
            "name_pair_audit": name_pair_audit,
            "pair_candidates": pair_candidates,
            "arm_files_outside_manifest": {f: sorted(v) for f, v in sorted(arm_files.items()) if f not in manifest_files},
            "host_of_usa_unlisted": {"%s|%s|%s" % (a or "-", b or "-", c): v for (a, b, c), v in sorted(hosts.items(), key=str)},
            "host_of_twin_unlisted": {"%s|%s|%s|%s" % (m, a or "-", b, c): v for (m, a, b, c), v in sorted(twin_hosts.items(), key=str)},
            "build": {"asm_newest": datetime.datetime.fromtimestamp(newest, datetime.timezone.utc).strftime("%Y-%m-%d"),
                      "note": "PAL asm exists only for the ranges that were not C when build/%s last ran" % version},
            "rows": rows,
            "twin_unlisted": twin_rows}


def dump(obj):
    return po.dump_lines(obj, 2) + "\n"


def selftest(only=None):
    """The synthetic regression cases of round 14 (no tree, a few seconds). Each one fails on the tool of round 13 (tool version 5): the
    cases of the triage look the entries of the new set up and fill a blank digest, `twin_candidates` / `format_problem` / `fill_digests` did
    not exist. -> True when all pass."""
    import tempfile
    results = []

    def case(name, fn):
        try:
            fn()
            results.append((name, True, ""))
        except Exception as ex:                                    # a missing function of the old tool is a failure too
            results.append((name, False, "%s: %s" % (type(ex).__name__, ex)))

    def func(name, addr, n):
        return Func(name, addr, [(addr + 4 * i, "addi r3, r3, %d" % i) for i in range(n)])

    def check(cond, msg):
        if not cond:
            raise AssertionError(msg)

    def pair_cands():
        pal_n = {"a": 10, "b": 10, "c": 10, "d": 4, "e": 10, "f": 10, "p_orph": 12, "p_low": 12, "u_only_name": 9}
        usa_n = {"a": 10, "b": 10, "c": 10, "d": 4, "e": 10, "f": 10, "u_orph": 12, "u_low": 3, "u_cov": 10}
        got = twin_candidates(pal_n, usa_n, set(), set(), {"e"}, {"p_orph": "u_orph", "e": "u_cov", "p_low": "u_low"}, {"b", "f"})
        # a: same name, no row. b: a row names it. c: no row. d: below 8 instructions. e: the name pair was dropped, its orphan twin u_cov
        # has 10 instructions and is not named by a row (so it pairs with `e`). f: a row names the PAL side only. p_low: the USA twin is too small.
        check(got == [("a", "a", "name"), ("c", "c", "name"), ("e", "u_cov", "orphan twin"), ("p_orph", "u_orph", "orphan twin")], repr(got))

    def gap_without_info():
        check(twin_gap_reason("fn_x", None) == "paltwin did not run on the module: not compared", repr(twin_gap_reason("fn_x", None)))

    def pair_cands_bad():
        got = twin_candidates({"a": 10, "g": 10}, {"a": 10, "g": 10}, {"a"}, {"g"}, set(), {}, set())
        check(got == [], "a name whose object disagrees with symbols.txt must be left out: %r" % (got,))

    def entry_shape():
        hit = ("REAL", {}, ["pool-value: lfs f3,76(r4) reads 43fa0000 (500) => reads 44160000 (600)"], [], [])
        e = twin_entry("customize", "fn_3_12D4", "fn_3_12D4", "name", hit)
        check(e["set"] == "twin_unlisted" and e["class"] == "differs" and e["twin"]["verdict"] == "REAL" and "pool-value" in e["twin"]["first_real"][0], repr(e))

    def triage_of(entries_text):
        d = tempfile.mkdtemp(prefix="pal_differs_selftest_")
        path = Path(d) / "triage.json"
        path.write_text(entries_text)
        return path

    uf, pf = func("fn_x", 0x100, 6), func("fn_x", 0x120, 7)
    digest = asm_digest(uf, pf)
    base_entry = {"module": "m", "pal": "fn_x", "usa": "fn_x", "verdict": "held", "why": "w", "evidence": "e", "round": "r"}

    def run_triage(rows, text, fill=False):
        global TRIAGE, FILL_DIGESTS
        keep = (TRIAGE, FILL_DIGESTS)
        try:
            TRIAGE, FILL_DIGESTS = triage_of(text), fill
            asm_of = {id(r): (uf, pf) for r in rows}
            return apply_triage(rows, asm_of)
        finally:
            TRIAGE, FILL_DIGESTS = keep

    def entry_row(**kw):
        r = {"module": "m", "usa": "fn_x", "pal": "fn_x", "kind": "code", "class": "differs", "set": "twin_unlisted", "evidence": [],
             "host": {"how": "weak_usa_fallback", "version_arm": False}}
        r.update(kw)
        return r

    def triage_twin_entry():
        r = entry_row()
        out = run_triage([r], json.dumps([dict(base_entry, asm=digest)], indent=1) + "\n")
        check(not out["stale"] and r.get("triage", {}).get("verdict") == "held", "a twin_unlisted entry must be found by its triage entry: %r" % (out["stale"],))
        r2 = entry_row()
        out = run_triage([r2], json.dumps([dict(base_entry, verdict="no_arm_needed", asm=digest)], indent=1) + "\n")
        check(not out["stale"] and r2["class"] == "reviewed", "no_arm_needed must turn the entry into `reviewed`: %r" % (out["stale"],))

    def triage_twin_stale():
        r = entry_row()
        out = run_triage([r], json.dumps([dict(base_entry, asm="0123456789abcdef")], indent=1) + "\n")
        check(len(out["stale"]) == 1 and "retail asm changed" in out["stale"][0], "a wrong digest on an entry is stale: %r" % (out["stale"],))
        out = run_triage([entry_row(host={"how": "weak_usa_fallback", "version_arm": True, "arm_by": "code"})], json.dumps([dict(base_entry, asm=digest)], indent=1) + "\n")
        check(len(out["stale"]) == 1 and "PAL arm" in out["stale"][0], "`held` on an entry with an arm is stale: %r" % (out["stale"],))

    def no_arm_counts():
        weak = entry_row(triage={"verdict": "held"})
        weak2 = entry_row(usa="fn_y", pal="fn_y")
        arm = entry_row(usa="fn_z", pal="fn_z", host={"how": "weak_usa_fallback", "version_arm": True})
        strong = entry_row(usa="fn_w", pal="fn_w", host={"how": "strong:listed", "version_arm": False})
        row = entry_row(set="usa_unlisted", usa="fn_v", pal="fn_v")
        same = entry_row(usa="fn_u", pal="fn_u", **{"class": "reviewed"})
        unit = entry_row(usa="fn_t", pal="fn_t", host={"how": "listed_by_unit", "version_arm": False})      # USA text of a listed unit, no arm: counted
        unit_arm = entry_row(usa="fn_s", pal="fn_s", host={"how": "listed_by_unit", "version_arm": True})
        frag = entry_row(usa="fn_r", pal="fn_r", host={"how": "listed_by_fragment", "version_arm": False})   # PAL text of its own: not counted
        row_unit = entry_row(set="usa_unlisted", usa="fn_q", pal="fn_q", host={"how": "listed_by_unit", "version_arm": False})   # a row's host is never that
        got = without_arm([weak, weak2, arm, strong, row, same, unit, unit_arm, frag, row_unit])
        check(got == {"total": 4, "held": 1, "untriaged": 3, "by_set": {"usa_unlisted": 1, "twin_unlisted": 3, USA_BLOCK: 0}}, repr(got))

    def usa_block_counts():
        # customize fn_3_15A0: differs, host usa_block (USA code in a PAL-compiled file), no arm. The v6 tool counted weak_usa_fallback rows only.
        def blk(name, **kw):
            host = dict({"how": "strong:only_definer", "role": "usa_block", "file": "rel/customize/_prolog.c", "version_arm": False}, **kw.pop("host", {}))
            return entry_row(set="usa_unlisted", usa=name, pal=name, host=host, **kw)
        bare = blk("fn_3_15A0")
        held = blk("fn_3_1", triage={"verdict": "held"})
        arm = blk("fn_3_2", host={"version_arm": True})
        eq = blk("fn_3_3", **{"class": "equivalent"})
        copy = blk("fn_3_4", host={"role": "copy"})
        weak = entry_row(set="usa_unlisted", usa="fn_3_5", pal="fn_3_5")
        got = without_arm([bare, held, arm, eq, copy, weak])
        check(got == {"total": 3, "held": 1, "untriaged": 2, "by_set": {"usa_unlisted": 1, "twin_unlisted": 0, USA_BLOCK: 2}}, repr(got))
        check(needs_verdict(bare) and not needs_verdict(arm) and not needs_verdict(eq) and not needs_verdict(copy), "usa_block rows: only a differing one with no arm needs a verdict")

    def arm_file_host():
        # fn_1_4B1D4 (font.c): no compile file of the manifest defines it, an arm file does, and the port's link takes that definition
        own = {"files": [], "defs": {}, "arm_files": [{"file": "rel/main_rel/font.c"}], "arm_defs": {"fn_1_4B1D4": [[0], 0], "shadowed": [[0], None]}}
        h = host_of(own, "fn_1_4B1D4")
        check(h["how"] == "strong:arm_file" and h["role"] == "arm" and h["file"] == "rel/main_rel/font.c", repr(h))
        check(host_of(own, "shadowed")["how"] == "weak_usa_fallback", "an arm definition a manifest file beats is not the link's")

    def arm_file_rows():
        arm = {"how": "strong:arm_file", "role": "arm", "file": "rel/m/a.c", "version_arm": False}
        bare = entry_row(set="usa_unlisted", usa="fn_1", pal="fn_1", host=dict(arm))        # memcard.c fn_1_BA144: USA text in an arm file
        armed = entry_row(set="usa_unlisted", usa="fn_2", pal="fn_2", host=dict(arm, version_arm=True))
        entry = entry_row(usa="fn_3", pal="fn_3", host=dict(arm))
        got = without_arm([bare, armed, entry])
        check(got == {"total": 2, "held": 0, "untriaged": 2, "by_set": {"usa_unlisted": 1, "twin_unlisted": 1, USA_BLOCK: 0}}, repr(got))

    def verdict_classes():
        check(verdict_class("IDENTICAL", {}) == "identical", "IDENTICAL")
        check(verdict_class("REAL", {"nop": 1}) == "differs", "REAL")
        check(verdict_class("COSMETIC", {"rodata-shift": 2, "nop": 1}) == "equivalent", "equivalent kinds")
        check(verdict_class("COSMETIC", {"rodata-shift": 1, "data-shift-mut": 1}) == "equivalent_initial", "initial kinds")
        check(verdict_class("COSMETIC", {"rodata-shift": 1, "regalloc": 1}) == "unknown", "a register change is not a proof")

    def tu_whole_rows_cases():
        info = ({"a": 12, "tiny": 3, "nousa": 20}, {"a": 12, "tiny": 3}, set(), set(), set())
        entry = {"module": "m", "usa": "fn_x", "pal": "fn_x", "paired_by": "name", "class": "reviewed", "triage": {"verdict": "no_arm_needed"},
                 "twin": {"verdict": "REAL", "kinds": {}, "real": 3, "first_real": ["pool-value"]}}
        r = tu_whole_row("m", "fn_x", "rel/m/x_pal_regional.c", "rel/m/x/fn_x.c", None, entry, info, None)
        check(r["set"] == "tu_whole_listed" and r["class"] == "reviewed" and r["twin_unlisted"] and r["triage"]["verdict"] == "no_arm_needed", repr(r))
        j = ("a", "a", "name", ("COSMETIC", {"rodata-shift": 2}, [], [], []))
        r = tu_whole_row("m", "a", "f.c", "u.c", j, None, info, None)
        check(r["class"] == "equivalent" and r["host"]["how"] == "listed_by_fragment" and r["host"]["file"] == "f.c", repr(r))
        j = ("a", "a", "name", ("IDENTICAL", {}, [], [], []))
        check(tu_whole_row("m", "a", "f.c", "u.c", j, None, info, None)["class"] == "identical", "identical")
        for name, why in (("tiny", "fewer than 8 instructions"), ("nousa", "no USA function"), ("zzz", "no PAL function")):
            r = tu_whole_row("m", name, "f.c", "u.c", None, None, info, None)
            check(r["class"] == "unknown" and why in r["evidence"][0], "%s: %r" % (name, r["evidence"]))
        r = tu_whole_row("m", "a", "f.c", "u.c", None, None, "paltwin cannot open the module", None)
        check(r["class"] == "unknown" and "cannot open" in r["evidence"][0], repr(r))
        other = {"set": "usa_unlisted", "usa": "a", "pal": "b", "class": "identical"}
        check(tu_whole_row("m", "a", "f.c", "u.c", None, None, info, other)["class"] == "identical", "a row that names the function judges it")

    host_text = """
#include "x.h"
int shared(void) { return 1; }
#ifndef __MWERKS__
/* comment with { brace */
const char *title_data_text(u32 offset) {
    switch (offset) { case 0: return "{"; }
    return 0;
}
void (**title_data_callbacks(void))(void) {
    return 0;
}
static int helper(int a,
                  int b)
{
    return a + b;
}
u8 table[2] = { 1, 2 };
typedef struct { int a; } S;
#endif
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
void pal_arm(void) { }
#else
void usa_arm(void) { }
#endif
#ifdef __MWERKS__
void mwcc_only(void) { }
#else
void host_else(void) { }
#endif
#if defined(__MWERKS__) || defined(X)
void mixed(void) { }
#endif
"""

    def host_only_scan():
        got = host_only_definitions(host_text)
        names = [g[0] for g in got]
        check(names == ["title_data_text", "title_data_callbacks", "helper", "pal_arm", "host_else"], repr(names))
        check([g[2] for g in got] == [False, False, True, False, False], "static flag: %r" % (got,))
        check([g["name"] for g in host_only_names(host_text, {"pal_arm", "helper"})] == ["title_data_text", "title_data_callbacks", "host_else"],
              "a name the manifest lists is a PAL arm, not a host-only definition")

    def fb_row(name, cls, module="m", host=None, **kw):
        r = {"module": module, "usa": name, "pal": kw.pop("pal", name), "kind": kw.pop("kind", "code"), "class": cls, "evidence": ["ev " + name],
             "fragment": None, "set": "usa_unlisted", "host": host or {"how": "weak_usa_fallback", "file": None, "role": None, "version_arm": False}}
        r.update(kw)
        return r

    def fallback_cases():
        arm = {"how": "weak_usa_fallback", "version_arm": True, "arm_by": "code"}
        rows = [fb_row("OSInitAlarm", "differs", module="main", triage={"verdict": "held", "why": "owner decision", "round": "r1"}),
                fb_row("fn_8008C124", "differs", module="main", twin={"first_real": ["data reference differs: a"]}),
                fb_row("fn_arm", "differs", host=arm),
                fb_row("fn_id", "identical"), fb_row("fn_rev", "reviewed", triage={"verdict": "no_arm_needed", "why": "w", "round": "r"}),
                fb_row("fn_eq", "equivalent_initial"), fb_row("fn_pal", "differs", pal="fn_other"),
                fb_row("dat", "unknown", kind="data", host={"how": "strong:only_definer", "role": "usa_block"}),
                {"set": "pal_retail_only", "module": "m", "usa": None, "pal": "p", "kind": "code", "class": "unknown", "evidence": []}]
        file_of = {("main", "OSInitAlarm"): "dol/os/OSAlarm.c", ("main", "fn_8008C124"): "dol/trk/targimpl.c"}
        file_of.update({("m", n): "rel/m/a.c" for n in ("fn_arm", "fn_id", "fn_rev", "fn_eq", "fn_pal", "dat")})
        srcs = {"rel/m/a.c": "#ifndef __MWERKS__\nint host_fn(void) { return 0; }\nint fn_id(void) { return 1; }\n#endif\n"}
        rep = fallback_units(rows, "GFZP01", file_of, {"rel/m/a.c": "unit"}, {"rel/m/a.c": 9}, {"rel/m/a.c": 3}, srcs.get)
        by = {x["name"]: x["class"] for u in rep["units"] for x in u["symbols"]}
        check(by == {"OSInitAlarm": "held", "fn_8008C124": "differs_without_arm", "fn_arm": "differs_with_arm", "fn_id": "identical", "fn_rev": "reviewed",
                     "fn_eq": "equivalent_initial", "fn_pal": "differs_without_arm", "dat": "unknown"}, repr(by))
        check(rep["summary"]["units"] == 3 and rep["summary"]["symbols"] == 8 and rep["summary"]["host_only"] == 1, repr(rep["summary"]))
        u = next(x for x in rep["units"] if x["file"] == "rel/m/a.c")
        check(u["usa_symbols"] == 9 and u["pal_listed"] == 3 and [h["name"] for h in u["host_only"]] == ["host_fn"], repr(u["host_only"]))
        check(next(x for x in u["symbols"] if x["name"] == "fn_pal")["pal"] == "fn_other", "a renamed twin keeps its PAL name")
        check("owner decision" in next(x for u2 in rep["units"] for x in u2["symbols"] if x["name"] == "OSInitAlarm")["reason"], "the triage reason")

    def fallback_named():
        sym = lambda n, c="identical": {"name": n, "class": c}
        names = ["title_data_%d" % i for i in range(11)] + ["title_step_name", "title_step_key"]
        doc = {"units": [{"module": "main", "file": "dol/os/OSAlarm.c", "symbols": [sym("OSInitAlarm")], "host_only": []},
                         {"module": "main", "file": "dol/trk/targimpl.c", "symbols": [sym("fn_8008C124")], "host_only": []},
                         {"module": "title", "file": PORT_NAMED_HOST_ONLY[0], "symbols": [sym("d")], "host_only": [{"name": n} for n in names]}] +
                        [{"module": "main_rel", "file": f, "symbols": [sym("x")], "host_only": []} for f in PORT_NAMED_UNITS]}
        check(check_fallback_units(doc) == [], repr(check_fallback_units(doc)))
        doc["units"][0]["symbols"] = []
        doc["units"][2]["host_only"].pop()
        doc["units"][3]["symbols"][0]["class"] = None
        bad = check_fallback_units(doc)
        check(len(bad) == 3 and any("OSInitAlarm" in b for b in bad) and any("13" in b for b in bad) and any("no class" in b for b in bad), "three problems: %r" % (bad,))

    def title_unit_real():
        path = ROOT / "src" / PORT_NAMED_HOST_ONLY[0]
        if not path.exists():
            raise AssertionError("%s is not in the tree: this case needs the checkout" % path)
        got = [d["name"] for d in host_only_names(path.read_text(errors="replace"), ())]
        check(len(got) == PORT_NAMED_HOST_ONLY[1], "the port counts 13 host-only names of the title data unit: %r" % (got,))

    blank = [dict(base_entry, asm="0"), dict(base_entry, pal="fn_n", usa="fn_n", asm=""), {k: v for k, v in dict(base_entry, pal="fn_q", usa="fn_q").items()},
             dict(base_entry, pal="fn_k", usa="fn_k", asm="aaaaaaaaaaaaaaaa")]
    blank_text = json.dumps(blank, indent=1) + "\n"

    def fill_mode():
        rows = [entry_row(set="usa_unlisted", pal=p, usa=p) for p in ("fn_x", "fn_n", "fn_q")]
        out = run_triage(rows, blank_text)
        check(any("entry 0, now %s" % digest in m for m in out["stale"]), "without --fill-digests a blank digest is stale and names the digest: %r" % (out["stale"],))
        check(any("--fill-digests" in m for m in out["stale"]), "the stale message must name the option: %r" % (out["stale"],))
        rows = [entry_row(set="usa_unlisted", pal=p, usa=p) for p in ("fn_x", "fn_n", "fn_q")]
        out = run_triage(rows, blank_text, fill=True)
        check(out["stale"] == ["m fn_k/fn_k: no row of that name pair (the function was renamed, listed by a unit, or no longer differs by name)"],
              "with FILL_DIGESTS the three blank entries are judged with the computed digest (the unknown fourth is the only problem): %r" % (out["stale"],))
        check(len(DIGESTS) == 3, "DIGESTS must hold the three digests: %r" % (DIGESTS,))

    def fill_text():
        digs = {("m", "fn_x", "fn_x"): digest, ("m", "fn_n", "fn_n"): "1" * 16, ("m", "fn_q", "fn_q"): "2" * 16}
        new, filled, missing = fill_digests(blank_text, digs)
        old_e, new_e = json.loads(blank_text), json.loads(new)
        check(len(filled) == 3 and missing == [], "3 entries to fill: %r %r" % (filled, missing))
        check([e["asm"] for e in new_e] == [digest, "1" * 16, "2" * 16, "aaaaaaaaaaaaaaaa"], "digests: %r" % ([e.get("asm") for e in new_e],))
        for o, n in zip(old_e, new_e):
            check({k: v for k, v in o.items() if k != "asm"} == {k: v for k, v in n.items() if k != "asm"}, "only `asm` may change: %r -> %r" % (o, n))
        check(list(new_e[2]) == ["module", "pal", "usa", "verdict", "why", "evidence", "round", "asm"], "a missing asm is added at the end of the entry")
        again, filled2, _m = fill_digests(new, digs)
        check(again == new and filled2 == [], "a filled file is a fixed point")
        _t, _f, miss = fill_digests(blank_text, {("m", "fn_x", "fn_x"): digest})
        check(miss == [("m", "fn_n", "fn_n"), ("m", "fn_q", "fn_q")], "entries with no row are reported, not invented: %r" % (miss,))

    def fill_refuses_layout():
        try:
            fill_digests(json.dumps(blank, indent=4) + "\n", {})
        except ValueError:
            return
        raise AssertionError("a triage file in another layout must be refused")

    def old_format():
        check(format_problem({"tool_version": TOOL_VERSION - 1, "rows": []}, "t.json") is not None, "an older table is stale")
        check("stale" in format_problem({"tool_version": TOOL_VERSION - 1}, "t.json"), "the message says stale")
        check(format_problem({"rows": []}, "t.json") is not None, "a table without a version is stale")
        check(format_problem({"tool_version": TOOL_VERSION}, "t.json") is None, "a current table is not")

    def digest_of_paltwin():
        class I:
            def __init__(self, text, reloc=None):
                self.text, self.reloc = text, reloc

        class F:
            def __init__(self, ins):
                self.ins = ins
        a = F([I("lfs f3,76(r4)", ("R_PPC_EMB_SDA21", "lbl", 0)), I("bne 1c <fn_x+0x1c>"), I("blr")])
        b = F([I("lfs f3,76(r4)", ("R_PPC_EMB_SDA21", "lbl", 0)), I("bne 2c <fn_x+0x1c>"), I("blr")])
        c = F([I("lfs f3,76(r4)", ("R_PPC_EMB_SDA21", "other", 0)), I("bne 1c <fn_x+0x1c>"), I("blr")])
        check(asm_digest(a, a) == asm_digest(b, b), "the absolute address of a branch target is not part of the digest")
        check(asm_digest(a, a) != asm_digest(c, c), "the relocation symbol is")

    for name, fn in (("[gap A] twin_candidates: uncovered REAL pairs", pair_cands),
                     ("[gap A] twin_candidates: stale names", pair_cands_bad),
                     ("[gap A] twin_entry", entry_shape),
                     ("[gap A] apply_triage: twin_unlisted entry found", triage_twin_entry),
                     ("[gap A] apply_triage: twin_unlisted entry stale", triage_twin_stale),
                     ("[gap A] summary: differs_without_arm counts both sets", no_arm_counts),
                     ("[gap A] asm_digest of paltwin functions", digest_of_paltwin),
                     ("[gap A] --check: a table of another tool version is stale", old_format),
                     ("[round 15] differs_without_arm counts usa_block rows", usa_block_counts),
                     ("[r930] host_of: a name only an arm file defines", arm_file_host),
                     ("[r930] differs_without_arm counts arm-file rows with no arm", arm_file_rows),
                     ("[round 15] verdict_class", verdict_classes),
                     ("[round 15] tu_whole_listed rows", tu_whole_rows_cases),
                     ("[round 15] host_only_definitions", host_only_scan),
                     ("[round 15] fallback_units per unit", fallback_cases),
                     ("[round 15] check_fallback_units names", fallback_named),
                     ("[round 15] the title data unit has 13 host-only names", title_unit_real),
                     ("[r940] twin_gap_reason: a module paltwin did not run on", gap_without_info),
                     ("[gap B] apply_triage: blank digest, with and without --fill-digests", fill_mode),
                     ("[gap B] fill_digests: only `asm` changes", fill_text),
                     ("[gap B] fill_digests: refuses another layout", fill_refuses_layout)):
        if only is None or only in name:
            case(name, fn)
    if not results:
        print("pal_differs selftest: no case matches %r (gap A, gap B, round 15)" % only)
        return False
    ok = True
    for name, good, why in results:
        print("%s  %s%s" % ("PASS" if good else "FAIL", name, "" if good else "  <- " + why))
        ok &= good
    print("pal_differs selftest: %s (%d cases)" % ("OK" if ok else "FAILED", len(results)))
    return ok


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--version", default="GFZP01")
    ap.add_argument("--ownership", default=None, help="pal_ownership.py --defs table (default docs/pal_ownership_<version>.json)")
    ap.add_argument("--out")
    ap.add_argument("--check", metavar="FILE")
    ap.add_argument("--no-orphan-twins", action="store_true", help="do not pair USA functions with renamed PAL functions (paltwin.orphan_pairs): the table of tool version 2")
    ap.add_argument("--build-root", help="the build directory holding GFZE01/ and <version>/ with their asm (default: ./build)")
    ap.add_argument("--triage", metavar="FILE", help="read this triage file instead of tools/portable/pal_differs_triage.json")
    ap.add_argument("--fill-digests", metavar="OUT", help="write the triage file to OUT with the `asm` digest of every entry that has none (missing, empty or \"0\"); "
                    "no other byte changes; every entry filled is printed; OUT may be the triage file itself")
    ap.add_argument("--fallback-units", metavar="OUT", help="also write the per-unit report of the USA fallback (the port's M-160 request 4) to OUT; "
                    "it is made from the table of this run")
    ap.add_argument("--check-fallback-units", metavar="FILE", help="check a written fallback report against the functions and units the port named "
                    "(no build needed); exit 1 on a problem")
    ap.add_argument("--selftest", nargs="?", const="", metavar="GAP", help="the synthetic regression cases (no tree needed); exit 1 on a failure; "
                    "GAP (`gap A`: twin_unlisted, `gap B`: --fill-digests, `round 15`: usa_block, tu_whole_listed, --fallback-units) runs the cases whose name contains it")
    a = ap.parse_args()
    if a.selftest is not None:
        return 0 if selftest(a.selftest or None) else 1
    if a.check_fallback_units:
        bad = check_fallback_units(json.loads(Path(a.check_fallback_units).read_text()))
        for m in bad:
            print("pal_differs: fallback report: " + m)
        print("pal_differs: %s: %s" % (a.check_fallback_units, "%d problem(s)" % len(bad) if bad else "every named unit and function is there with a class"))
        return 1 if bad else 0
    if a.fill_digests and a.check:
        ap.error("--fill-digests runs the whole table and cannot be combined with --check")
    global BUILD_ROOT, ORPHAN_TWINS, TRIAGE, FILL_DIGESTS
    ORPHAN_TWINS = not a.no_orphan_twins
    if a.build_root:
        BUILD_ROOT = Path(a.build_root)
    if a.triage:
        TRIAGE = Path(a.triage).resolve()
    if a.check:
        old = json.loads(Path(a.check).read_text())
        bad_format = format_problem(old, a.check)
        if bad_format:
            print(bad_format)
            return 1
    own = a.ownership or str(ROOT / "docs" / ("pal_ownership_%s.json" % a.version))
    FILL_DIGESTS = bool(a.fill_digests)
    table = build(a.version, own)
    text = dump(table)
    if a.check:
        new = json.loads(text)
        old.pop("build", None)
        new.pop("build", None)
        bad = table["triage"]["stale"]
        for m in bad:
            print("pal_differs: STALE triage entry: " + m)
        if old != new:
            print("pal_differs: %s is stale (regenerate it)" % a.check)
            return 1
        if bad:
            return 1
        print("pal_differs: %s is current" % a.check)
        return 0
    if a.out:
        Path(a.out).write_text(text)
    if a.fallback_units:
        report = fallback_report(table, a.version)
        Path(a.fallback_units).write_text(po.dump(report))
        print("pal_differs: wrote %s (%d units, %d symbols, %d host-only names)" % (
            a.fallback_units, report["summary"]["units"], report["summary"]["symbols"], report["summary"]["host_only"]))
        for m in check_fallback_units(report):
            print("pal_differs: fallback report: " + m)
    print(json.dumps(table["summary"], indent=1))
    print(json.dumps(table["host_of_usa_unlisted"], indent=1))
    if a.fill_digests:
        try:
            new_text, filled, missing = fill_digests(TRIAGE.read_text(), DIGESTS)
        except ValueError as ex:
            print("pal_differs: --fill-digests: %s" % ex)
            return 2
        for (m, p, u), d in filled:
            print("pal_differs: filled %s %s/%s: asm %s" % (m, p, u, d))
        for m, p, u in missing:
            print("pal_differs: no digest for %s %s/%s (no row of that name pair): left as it is" % (m, p, u))
        if filled:
            Path(a.fill_digests).write_text(new_text)
            print("pal_differs: wrote %s (%d digest(s) filled)" % (a.fill_digests, len(filled)))
        else:
            print("pal_differs: nothing to fill; %s not written" % a.fill_digests)
    for m in table["triage"]["stale"]:
        print("pal_differs: STALE triage entry: " + m)
    return 1 if table["triage"]["stale"] else 0


if __name__ == "__main__":
    sys.exit(main())
