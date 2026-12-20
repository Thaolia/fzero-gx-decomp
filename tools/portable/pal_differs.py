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
              side's symbol, alignment nops. No PAL arm is needed for those rows. Never given to a row that symbols.txt sizes, a
              docs statement or an existing host `version_arm` made `differs`; a mutable section (`-mut`), a 16-byte prefix (`-16B`), a
              register or schedule change, an assert line number (`line`) or a struct-field / immediate difference keeps `differs`
              (the verdict is in `twin`: `kinds`, and the first real findings).
  equivalent_initial  the same, but some of the shifted references are to objects of .data / .sdata (kinds `...-mut`): the INITIAL bytes
              are equal in the two retail files, and the function behaves alike only while both versions evolve those objects alike
              (every other function that writes them has its own row). A weaker claim than `equivalent`: read the function first.
  pal_only    no USA symbol of that name and the retail function has no unique masked twin in USA (region_config.py's step 2), or the
              symbol is in a `pal_split` fragment (retail bytes that exist only in PAL: configure.py gives them no USA interval).
  unknown     everything else. In particular: a symbol whose PAL twin cannot be located, data of equal size (bytes are not compared),
              a symbol that a fragment lists (C exists; no PAL retail asm is left to compare).

The class never comes from a name alone, and `sweep.json` (version_sweep.py's local output) is not in the tree: its reasons are not
reconstructed here. `host` says what the port gets today for the USA symbol: `weak_usa_fallback` (no PAL-compiled file defines it),
or a strong definition `usa_block` / `copy` / `foreign_version` found in a PAL-compiled file (docs/PAL_OWNERSHIP.md), with `version_arm`
true when the same file compiled for GFZE01 gives another code section (the PAL arm is host-only C read against the asm, not MWCC-built).

    python3 tools/portable/pal_differs.py --version GFZP01 --out docs/pal_differs.json [--ownership docs/pal_ownership_GFZP01.json]
    python3 tools/portable/pal_differs.py --check docs/pal_differs.json     exit 1 if the file is stale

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
TOOL_VERSION = 2
# What paltwin.py may count as "the two retail files hold the same values". Never: `-16B` (only a 16-byte prefix compared), regalloc and
# sched (not proved), line (an assert's line number), same-address (a name at the same offset, no bytes compared).
EQUIVALENT_KINDS = ("rodata-shift", "data-shift", "twin-renamed", "nop")                  # constants (.rodata, .sdata2) and twins
INITIAL_KINDS = EQUIVALENT_KINDS + ("rodata-shift-mut", "data-shift-mut")                  # the same, with objects of .data / .sdata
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

def version_arms(files_symbols, version):
    """{(file, symbol): True|False|None}: the section of `symbol` in the PAL object of `file` against the GFZE01 object of the same file
    (None: the file does not compile for one of them). `files_symbols`: {file: [symbols]}."""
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
        flags = lc.game_flags(port, tag, lc.ROOT)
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
            out[(f, s)] = None if a is None or b is None else (po.symbol_sig(a, s) != po.symbol_sig(b, s))
    return out


# --- the value proof: paltwin.py -----------------------------------------------------------------------------------------

def refine_with_paltwin(rows, version):
    """Give every `differs` row that has both retail functions a paltwin verdict (`twin`), and class `equivalent` (or `equivalent_initial`)
    to those whose differing rows are all of EQUIVALENT_KINDS (or INITIAL_KINDS). -> {module: "judged" | reason it was not}."""
    import paltwin as pt
    root = BUILD_ROOT.resolve().parent
    by_mod = collections.defaultdict(list)
    for r in rows:
        if r["kind"] == "code" and r["class"] == "differs" and r.get("asm_diff") and r["usa"] and r["pal"]:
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
            verdict, cos, real = hit
            r["twin"] = {"verdict": verdict, "kinds": dict(sorted(cos.items())), "real": len(real)}
            if real:
                r["twin"]["first_real"] = [x[:240] for x in real[:2]]
            forced = bool((r.get("host") or {}).get("version_arm")) or any(
                e.startswith("symbols.txt size") or "(a statement" in e for e in r["evidence"])
            if forced or verdict == "REAL" or not all(k in INITIAL_KINDS for k in cos):
                continue
            r["class"] = "equivalent" if all(k in EQUIVALENT_KINDS for k in cos) else "equivalent_initial"
            r["evidence"].append("paltwin: %s; every differing row reads equal retail bytes or pairs a twin" % (
                ", ".join("%s %d" % kv for kv in sorted(cos.items())) or "no difference by its alignment"))
    return status


# --- the table -----------------------------------------------------------------------------------------------------------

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

    def judge(row, uf, pf, how):
        """Fill class/evidence from the retail asm of the two functions."""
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

    rows, used_pal, arm_todo = [], set(), collections.defaultdict(list)
    covered_names = set(owners)
    # 1. every USA symbol that no PAL unit or fragment lists
    for (m, n) in sorted(k for k in usa if k not in owners):
        kind = kind_of.get((m, n), "code")
        row = {"module": m, "usa": n, "pal": None, "kind": kind, "class": "unknown", "evidence": [], "fragment": None, "set": "usa_unlisted"}
        us, ps = usym.get(m, {}).get(n), psym.get(m, {}).get(n)
        if own is not None:
            d = own["defs"].get(n)
            host = {"how": "weak_usa_fallback", "file": None, "role": None, "version_arm": None}
            if d:
                pick = d["pick"]
                roles = dict(x.split(":") for x in d["definers"])
                host.update(how="strong:" + d["basis"], file=own["files"][pick]["file"] if pick is not None else None,
                            role=po.ROLE_NAMES[roles.get(str(pick), "c")] if pick is not None else None)
                if pick is not None and kind == "code":
                    arm_todo[own["files"][pick]["file"]].append(n)
            row["host"] = host
        if kind == "code" and own is not None and not (row.get("host") or {}).get("file"):
            cand = sorted(f for f in usa.get((m, n), ()) if (ROOT / "src" / f).exists() and f.endswith(".c"))
            if cand:
                row["host"]["arm_file"] = cand[0]
                arm_todo[cand[0]].append(n)
        pf, how = None, None
        if kind == "code" and us is not None and us["kind"] in ("function", None):
            uf = uasm.get(m, {}).get(us["addr"])
            if ps is not None and ps["kind"] in ("function", None):
                pf, how = pasm.get(m, {}).get(ps["addr"]), "name"
            if pf is None and n in pal_by_asm_name.get(m, {}):
                pf, how = pal_by_asm_name[m][n], "name (asm)"
            if pf is None and uf is not None:
                k = shape(uf)
                ua, pa = shapes[("usa", m)].get(k, []), shapes[("pal", m)].get(k, [])
                if len(ua) == 1 and len(pa) == 1 and len(uf.insns) >= 4:
                    pf, how = pasm[m][pa[0]], "content (unique masked match)"
            if pf is not None:
                used_pal.add((m, pf.addr))
                row["pal"] = pname_at.get(m, {}).get(pf.addr) or pf.name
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
    # 2. the host side: the same file compiled for GFZE01 and for the version
    if arm_todo and own is not None:
        arms = version_arms(arm_todo, version)
        for r in rows:
            h = r.get("host")
            f = h and (h.get("file") or h.get("arm_file"))
            if f and r["kind"] == "code":
                h["version_arm"] = arms.get((f, r["usa"]))
                if h["version_arm"]:
                    r["evidence"].append("host build: %s compiled with -DVERSION_%s differs from -DVERSION_GFZE01 (a PAL arm or layout "
                                         "exists in the C or its headers)%s" % (f, version, "" if h.get("file") else
                                                                                 "; the file is not in the PAL manifest, it is only the USA fallback"))
                    if r["class"] in ("unknown",):
                        r["class"] = "differs"
    def pal_host(name):
        if own is None:
            return None
        d = own["defs"].get(name)
        if not d:
            return {"how": "none", "file": None}
        pick = d["pick"]
        roles = dict(x.split(":") for x in d["definers"])
        return {"how": "strong:" + d["basis"], "file": own["files"][pick]["file"] if pick is not None else None,
                "role": po.ROLE_NAMES[roles.get(str(pick), "c")] if pick is not None else None}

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
            if (m, cur) in usa_names or (m, f.name) in usa_names:
                continue     # a USA symbol: its row is in usa_unlisted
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
    rows.sort(key=lambda r: (r["set"], r["module"], r["usa"] or "", r["pal"] or ""))
    newest = max((p.stat().st_mtime for _m, d in asm_dirs(version) for p in d.rglob("*.s")), default=0)
    import datetime
    summary = collections.OrderedDict()
    for st in ("usa_unlisted", "pal_listed_only", "pal_retail_only"):
        c = collections.Counter((r["kind"], r["class"]) for r in rows if r["set"] == st)
        summary[st] = {"%s/%s" % k: v for k, v in sorted(c.items())}
        summary[st]["total"] = sum(c.values())
    arm_files = collections.defaultdict(list)
    for r in rows:
        h = r.get("host") or {}
        if r["set"] == "usa_unlisted" and h.get("version_arm") and not h.get("file"):
            arm_files[h["arm_file"]].append(r["usa"])
    manifest_files = {f["file"] for f in files}
    hosts = collections.Counter(((r.get("host") or {}).get("how"), (r.get("host") or {}).get("role"), r["kind"]) for r in rows if r["set"] == "usa_unlisted")
    return {"tool": "tools/portable/pal_differs.py", "tool_version": TOOL_VERSION, "version": version, "canonical": vm.CANONICAL,
            "ownership_table": (os.path.relpath(ownership_path, ROOT) if own is not None else None),
            "sets": {"usa_unlisted": "USA symbols that no unit or fragment selected for the version lists (the port's USA fallback)",
                     "pal_listed_only": "symbols a selected unit or fragment lists that have no USA symbol of that name (C exists)",
                     "pal_retail_only": "PAL retail functions (asm) that no unit lists and no USA name pairs with (no C, no fallback)"},
            "totals": {"usa_symbols": len(usa), "usa_listed_for_version": sum(1 for k in usa if k in owners),
                       "usa_unlisted": sum(1 for k in usa if k not in owners), "version_symbols": len(owners)},
            "summary": summary,
            "twin_modules": twin_modules,
            "arm_files_outside_manifest": {f: sorted(v) for f, v in sorted(arm_files.items()) if f not in manifest_files},
            "host_of_usa_unlisted": {"%s|%s|%s" % (a or "-", b or "-", c): v for (a, b, c), v in sorted(hosts.items(), key=str)},
            "build": {"asm_newest": datetime.datetime.fromtimestamp(newest, datetime.timezone.utc).strftime("%Y-%m-%d"),
                      "note": "PAL asm exists only for the ranges that were not C when build/%s last ran" % version},
            "rows": rows}


def dump(obj):
    return po.dump_lines(obj, 2) + "\n"


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--version", default="GFZP01")
    ap.add_argument("--ownership", default=None, help="pal_ownership.py --defs table (default docs/pal_ownership_<version>.json)")
    ap.add_argument("--out")
    ap.add_argument("--check", metavar="FILE")
    ap.add_argument("--build-root", help="the build directory holding GFZE01/ and <version>/ with their asm (default: ./build)")
    a = ap.parse_args()
    global BUILD_ROOT
    if a.build_root:
        BUILD_ROOT = Path(a.build_root)
    own = a.ownership or str(ROOT / "docs" / ("pal_ownership_%s.json" % a.version))
    table = build(a.version, own)
    text = dump(table)
    if a.check:
        old = json.loads(Path(a.check).read_text())
        old.pop("build", None)
        new = json.loads(text)
        new.pop("build", None)
        if old != new:
            print("pal_differs: %s is stale (regenerate it)" % a.check)
            return 1
        print("pal_differs: %s is current" % a.check)
        return 0
    if a.out:
        Path(a.out).write_text(text)
    print(json.dumps(table["summary"], indent=1))
    print(json.dumps(table["host_of_usa_unlisted"], indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
