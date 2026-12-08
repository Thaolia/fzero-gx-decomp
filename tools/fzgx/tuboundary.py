"""Where does a TU's data range really end? Diagnostics for hoist/collapse refusals, measured on retail and on the whole-TU object.

A TU is hoisted or collapsed as one compile unit that owns a retail range of `.rodata/.data/.bss`. It fails for a few recurring
reasons that the byte comparison alone reports as "object differs from retail at 0x...":

  * the literal pool RESTARTS: retail built two TUs where the map says one, so a constant (20.0f, 0.5f) that the second one
    pools again is deduplicated by the whole-TU compile (`rodata_restart`: first differing word, the earlier copy it repeats,
    the function that begins the second pool);
  * a neighbour's function reads a symbol inside the range (`foreign_users`: the TU map puts the boundary too early or late);
  * a data-import unit straddles the range (`split_hint`: the exact rel_data_split.py command, or why none exists);
  * the TU's last (first) functions use a `.bss`/`.data` cluster that only the NEXT (previous) TU's functions use otherwise
    (`neighbour_sharing`): the map puts the boundary too far on, even when the TU owns no range of that section at all
    (main_rel motasglist_b | load, r660: `fn_1_4502C`/`fn_1_451D4` initialise load.c's state, so the cut belongs before `fn_1_4502C`).
    The same holds for `.rodata` (r710): every TU pools its own literals, so a literal that exactly two adjacent TUs read means the
    cut is wrong (cloth | bg_common, r700: `fn_1_1030D4` reads the first three literals of bg_common's pool, 78D0..78D8).

Every function returns plain text lines (empty = nothing to report); nothing here writes a file.

  python3 tools/fzgx/tuboundary.py --module main_rel [--tus-json FILE] [--tu NAME.c] [--section .bss,.data,.rodata]

lists the `neighbour_sharing` hits of a whole module (read-only; `--tus-json` takes another TU map, e.g. `git show REV:config/GFZE01/<module>/tus.json`).
"""
from __future__ import annotations

import json
import struct
from collections import defaultdict
from typing import Dict, List, Sequence, Tuple

R_ADDR = {1, 4, 5, 6, 109}  # PPC relocations that put a symbol address in a word or halfword (ADDR32, ADDR16_LO/HI/HA, EMB_SDA21)


def tu_of_function(p, module: str) -> Dict[str, str]:
    """function -> tus.json file name of the module."""
    out: Dict[str, str] = {}
    path = p.module_config_dir(module) / "tus.json"
    if path.exists():
        for t in json.loads(path.read_text())["tus"]:
            for f in t["functions"]:
                out[f] = t["file"]
    return out


def foreign_users(p, module: str, funcs: Sequence[str], section: str, lo: int, hi: int, limit: int = 6) -> List[str]:
    """Retail symbols of `section` inside [lo, hi) that functions OUTSIDE the TU read: those objects belong to a neighbour, so the
    range (or the TU map) is wrong at that end."""
    inside = set(funcs)
    syms = p.symbols(module)
    where = tu_of_function(p, module)
    users: Dict[str, set] = defaultdict(set)
    for fn in p.function_asm(module).values():
        for r in fn.refs:
            s = syms.get(r)
            if s is not None and s.kind == "object" and s.section == section and lo <= s.addr < hi:
                users[r].add(fn.symbol.name)
    out = []
    for name in sorted(users, key=lambda n: syms[n].addr):
        outside = sorted(users[name] - inside, key=lambda f: p.symbols(module)[f].addr if f in syms else 0)
        if outside:
            tus = sorted({where.get(f, "?") for f in outside})
            out.append(f"{section} {name} ({syms[name].addr:#x}) is read by {', '.join(outside[:3])}{'...' if len(outside) > 3 else ''} "
                       f"of {', '.join(tus)}, outside this TU: the TU map and the range disagree about who owns it")
    return out[:limit]


def _reads(elf, section: str) -> List[Tuple[int, int, str]]:
    """[(text offset, offset into `section`, function name)] of the relocations of `.text` that point into `section`."""
    text, sec = elf.section(".text"), elf.section(section)
    rela = elf.section(".rela.text")
    if not text or not sec or not rela:
        return []
    syms = elf.symbols()
    funcs = sorted((s["value"], s["size"], s["name"]) for s in syms if s["shndx"] == text["index"] and s["info"] & 15 == 2)
    out = []
    for i in range(rela["size"] // 12):
        off, info, add = struct.unpack_from(">IIi", elf.data, rela["offset"] + 12 * i)
        if (info & 0xFF) not in R_ADDR:
            continue
        s = syms[info >> 8]
        if s["shndx"] != sec["index"]:
            continue
        fn = next((n for a, z, n in funcs if a <= off < a + z), None)
        if fn:
            out.append((off, s["value"] + add, fn))
    return sorted(out)


def rodata_restart(p, module: str, elf, funcs: Sequence[str], section: str, start: int, symbols=None) -> List[str]:
    """Compare the object's `section` with retail from `start` and explain the first differing word: which retail object it is, the
    earlier copy it repeats (a restarted literal pool), the function that begins the second pool. [] when the bytes agree."""
    sec = elf.section(section)
    raw = p._raw_section(module, section)
    if not sec or raw is None or not sec["size"]:
        return []
    base = p._section_base(module, section)
    have = bytes(elf.data[sec["offset"]:sec["offset"] + sec["size"]])
    reloc = set()  # words of the section that a relocation fills in: not compared
    rela = elf.section(".rela" + section)
    if rela:
        for i in range(rela["size"] // 12):
            reloc.add(struct.unpack_from(">I", elf.data, rela["offset"] + 12 * i)[0] & ~3)
    want = raw[start - base:start - base + len(have)]
    if len(want) < len(have):
        return [f"{section}: the object is {len(have):#x} B, retail has only {len(want):#x} B after {start:#x}"]
    first = next((i for i in range(0, len(have) - len(have) % 4, 4) if i not in reloc and have[i:i + 4] != want[i:i + 4]), None)
    if first is None:
        return []
    syms = symbols or p.symbols(module)
    addr = start + first
    here = next((s for s in syms.values() if s.section == section and s.addr <= addr < s.addr + max(s.size, 1)), None)
    out = [f"{section} +{first:#x} ({addr:#x}{', inside ' + here.name + '+' + hex(addr - here.addr) if here else ''}): retail {want[first:first + 4].hex()}, "
           f"object {have[first:first + 4].hex()}"]
    word = want[first:first + 4]
    earlier = [i for i in range(0, first, 4) if want[i:i + 4] == word and have[i:i + 4] == word and i not in reloc]
    if not earlier:
        return out + ["the retail word is not a repeat of an earlier literal: the objects differ here (type/size of an object, a string, "
                      "a table the source defines differently), not a pool restart"]
    o1 = earlier[-1]
    reads = [(off, o, fn) for off, o, fn in _reads(elf, section) if fn in set(funcs)]
    out.append(f"retail repeats the word {word.hex()} first seen at +{o1:#x}: a literal that a second pool of retail pools again")
    if here is not None:
        # who reads the retail object this word falls in (function order): the second pool belongs to the first of them after the first copy's readers
        mine = sorted((fn.symbol.addr, fn.symbol.name) for fn in p.function_asm(module).values() if fn.symbol.name in set(funcs) and here.name in fn.refs)
        if mine:
            out.append(f"{here.name} is read by {', '.join(n for _, n in mine[:6])}{'...' if len(mine) > 6 else ''} of this TU: the second pool starts at or "
                       f"before {mine[0][1]} (the first of them in address order); cut the TU there in {module}/tus.json if retail built two TUs")
    if not reads:
        return out
    order = []
    for off, o, fn in reads:
        if fn not in order:
            order.append(fn)
    by_fn: Dict[str, List[int]] = defaultdict(list)
    for _, o, fn in reads:
        by_fn[fn].append(o)
    after = next((fn for fn in order if any(o >= first for o in by_fn[fn])), None)
    rereads = [fn for fn in order if o1 in by_fn[fn]]
    if rereads:
        out.append(f"the whole-TU compile pools {word.hex()} once (read at +{o1:#x} by {', '.join(rereads[:4])}); retail built a second pool here")
    if after:
        out.append(f"the second pool starts at {after} (the first function that reads at or past +{first:#x}; an earlier function that reads only "
                   f"repeated literals could begin it): cut the TU there in {module}/tus.json (retail is two TUs), then collapse/hoist both halves")
    return out


def split_hint(p, module: str, unit: str, section: str, lo: int, hi: int) -> str:
    """How to cut data-import unit `unit` so that [lo, hi) of `section` is its own unit, as a command (or the reason none exists)."""
    syms = p.symbols(module)
    ends = {n: s for n, s in syms.items() if s.section == section}
    cuts, why = [], []
    for addr in (lo, hi):
        hit = next((n for n, s in ends.items() if s.addr == addr), None)
        if hit:
            cuts.append(hit)
            continue
        wrap = next((s for s in ends.values() if s.addr < addr < s.end), None)
        why.append(f"no symbol starts at {addr:#x}" + (f" ({wrap.name} {wrap.addr:#x}..{wrap.end:#x} spans it: add the missing symbol lines "
                                                       f"to {module}/symbols.txt first, or the range does not end on an object)" if wrap else ""))
    if why:
        return "; ".join(why)
    return f"python3 tools/consolidate/rel_data_split.py {unit} {' '.join(cuts)} --apply   (then re-run: the middle unit is dropped)"


def explain_range_failure(p, module: str, funcs: Sequence[str], section: str, lo: int, hi: int) -> List[str]:
    """What is wrong with the range [lo, hi) of `section` as the TU's own, from retail alone (users outside the TU)."""
    return foreign_users(p, module, funcs, section, lo, hi)


def private_data(p, module: str, elf, funcs: Sequence[str], limit: int = 6) -> List[str]:
    """What the object still holds in private data after the pool retarget, with its readers and the retail symbols that hold the
    same bytes: a literal that retail pools elsewhere has a retail twin (bind it), one with none is a literal the retail TU
    pooled under a symbol other TUs own, or a string the retail TU does not have (a typo in the source)."""
    out = []
    names = set(funcs)
    for secname in (".rodata", ".data"):
        sec = elf.section(secname)
        if not sec or not sec["size"]:
            continue
        reads = [r for r in _reads(elf, secname) if r[2] in names]
        raw = p._raw_section(module, secname)
        base = p._section_base(module, secname) if raw is not None else 0
        retail = [s for s in p.symbols(module).values() if s.section == secname and s.size] if raw is not None else []
        for s in sorted((s for s in elf.symbols() if s["shndx"] == sec["index"] and s["name"] and s["size"]), key=lambda s: s["value"])[:limit]:
            data = bytes(elf.data[sec["offset"] + s["value"]:sec["offset"] + s["value"] + s["size"]])
            who = sorted({fn for _, o, fn in reads if s["value"] <= o < s["value"] + s["size"]})
            twins = [x.name for x in retail if x.size == len(data) and raw[x.addr - base:x.addr - base + x.size] == data][:3] if raw is not None else []
            out.append(f"{secname} {s['name']} ({len(data):#x} B {data[:8].hex()}) read by {', '.join(who[:3]) or '?'}; retail symbols with the same bytes: "
                       f"{', '.join(twins) or 'none'}")
    return out


def leading_foreign(p, module: str, funcs: Sequence[str], ranges: Sequence[Tuple[str, int, int]]) -> List[str]:
    """The TU's functions, in address order, that read a data symbol OUTSIDE the ranges the TU owns and that another TU reads too: when they
    lead (or trail) the TU, the retail boundary is probably after (before) them, so the TU map starts (ends) too early (late)."""
    syms = p.symbols(module)
    idx = p.function_asm(module)
    inside = set(funcs)
    where = tu_of_function(p, module)
    readers: Dict[str, set] = defaultdict(set)
    for fn in idx.values():
        for r in fn.refs:
            if r in syms and syms[r].kind == "object":
                readers[r].add(fn.symbol.name)

    def owned(s) -> bool:
        """In a range of the TU, or far from every range edge / read by many TUs (a global, not a boundary neighbour)."""
        if any(sec == s.section and lo <= s.addr < hi for sec, lo, hi in ranges):
            return True
        near = any(sec == s.section and (lo - 0x800 <= s.addr < lo or hi <= s.addr < hi + 0x800) for sec, lo, hi in ranges)
        return not near or len({where.get(g, "?") for g in readers[s.name] - inside}) > 2
    order = sorted((f for f in funcs if f in idx), key=lambda f: idx[f].symbol.addr)
    flag = {}
    for f in order:
        for r in idx[f].refs:
            s = syms.get(r)
            if s is not None and s.kind == "object" and s.section in (".rodata", ".data", ".bss") and not owned(s) and readers[r] - inside:
                flag[f] = (r, sorted(readers[r] - inside, key=lambda g: idx[g].symbol.addr if g in idx else 0))
                break
    out = []
    for name, seq in (("first", order), ("last", order[::-1])):
        run = []
        for f in seq:
            if f not in flag:
                break
            run.append(f)
        if run:
            sym, others = flag[run[-1]]
            tus = sorted({where.get(g, "?") for g in others})
            edge = seq[len(run)] if len(run) < len(seq) else None
            out.append(f"the {name} {len(run)} function(s) of the TU ({run[0]}..{run[-1]}) read {sym}, outside the TU's ranges, which {', '.join(others[:3])} of "
                       f"{', '.join(tus)} read too: the retail boundary is probably {'after' if name == 'first' else 'before'} them"
                       + (f", the TU would {'start' if name == 'first' else 'end'} at or after {edge}" if edge else "") + " (tus.json)")
    return out


def neighbour_sharing(p, module: str, only: str | None = None, tus: Sequence[dict] | None = None, sections: Sequence[str] = (".bss", ".data", ".rodata"),
                      min_private: int = 1) -> List[str]:
    """Adjacent TUs A (earlier) and B whose data objects are shared by A's trailing (or B's leading) functions: the TU map cut is wrong.

    Retail lays out every TU's `.bss`/`.data` as one contiguous run, so an object that exactly two TUs read, and that those two TUs are
    adjacent in the map, belongs to the TU that really uses it (the other side is a function that moved with it). For each adjacent
    pair (A, B), take the objects read by functions of A and B only (nobody else) and look at WHO reads them:

      * A's readers are a tail of A (every function from the first reader to the end of A reads one, at most one in four does not) and B's
        readers are not only a head of B: A's tail belongs to B, cut tus.json before the first of them (`B` starts there);
      * B's readers are a head of B and A's are not only a tail of A: B's head belongs to A, cut after the last of them;
      * both are (tail and head): the cluster is shared at the boundary, reported as ambiguous with both candidate cuts.

    Objects of a TU range that tus.json gives to a TU (`.data`) are not counted for the other TU's side. `only` limits the report to pairs
    that involve that file (`load.c`); `tus` replaces the map (a list of tus.json records). Heuristic: a global both neighbours legitimately
    share has the same signature, so the line says what was seen, and a run of one function is reported as such."""
    if tus is None:
        path = p.module_config_dir(module) / "tus.json"
        if not path.exists():
            return []
        tus = json.loads(path.read_text())["tus"]
    # `.rodata` is judged on its own (r710): the literals of a pool are read by the functions of their TU only, and mixing them into the
    # `.bss`/`.data` cluster changes the readers' runs (alloc_b | camera was lost when the three sections were pooled)
    if ".rodata" in sections and len(sections) > 1:
        rest = tuple(s for s in sections if s != ".rodata")
        return (neighbour_sharing(p, module, only, tus, rest, min_private)
                + neighbour_sharing(p, module, only, tus, (".rodata",), min_private))
    syms = p.symbols(module)
    idx = p.function_asm(module)
    where = {f: t["file"] for t in tus for f in t["functions"]}
    users: Dict[str, set] = defaultdict(set)
    for name, fn in idx.items():
        for r in fn.refs:
            s = syms.get(r)
            if s is not None and s.kind == "object" and s.section in sections and name in where:
                users[r].add(name)
    out: List[str] = []
    for a, b in zip(tus, tus[1:]):
        if only and only not in (a["file"], b["file"]):
            continue
        fa = sorted((f for f in a["functions"] if f in idx), key=lambda f: idx[f].symbol.addr)
        fb = sorted((f for f in b["functions"] if f in idx), key=lambda f: idx[f].symbol.addr)
        if not fa or not fb:
            continue
        sa, sb = set(fa), set(fb)
        private = [r for r, u in users.items() if u and {where[f] for f in u} == {a["file"], b["file"]}]
        # an object whose address lies in a data range tus.json gives to one TU is that TU's (the other side's reader strayed)
        private = [r for r in private if len(users[r] & sa) and len(users[r] & sb)]
        if len(private) < min_private:
            continue
        # retail addresses the members of a cluster off one base (`lbl_1_bss_384C0`+offset), so a neighbour of a shared object that only one
        # of the two TUs names is read by the other through the base: it joins the cluster when it lies within 0x20 B of a member
        # and nobody but A and B reads it
        pair = {a["file"], b["file"]}
        cluster = set(private)
        grow = True
        while grow:
            grow = False
            for r, u in users.items():
                if r in cluster or not u or {where[f] for f in u} - pair or syms[r].section not in {syms[c].section for c in cluster}:
                    continue
                if any(syms[r].section == syms[c].section and syms[c].addr - 0x20 <= syms[r].addr <= syms[c].addr + max(syms[c].size, 4) + 0x20 for c in cluster):
                    cluster.add(r)
                    grow = True
        private = list(cluster)
        ua = {f for r in private for f in users[r] & sa}
        ub = {f for r in private for f in users[r] & sb}

        def run(seq, readers, tail):
            """The readers' run at the end (tail) or the start of `seq`: (functions from the first reader to the end, share that read)."""
            idxs = [i for i, f in enumerate(seq) if f in readers]
            span = seq[idxs[0]:] if tail else seq[:idxs[-1] + 1]
            hit = sum(1 for f in span if f in readers)
            return span, hit
        spa, hita = run(fa, ua, True)
        spb, hitb = run(fb, ub, False)
        a_tail = hita * 4 >= len(spa) * 3 and len(spa) < len(fa)
        b_head = hitb * 4 >= len(spb) * 3 and len(spb) < len(fb)
        objs = sorted(private, key=lambda r: syms[r].addr)
        names = ", ".join(f"{r} ({syms[r].section} {syms[r].addr:#x})" for r in objs[:4]) + ("..." if len(objs) > 4 else "")
        if a_tail and not b_head:
            out.append(f"{a['file']} | {b['file']}: the last {len(spa)} function(s) of {a['file']} ({spa[0]}..{spa[-1]}) read {len(objs)} object(s) that only "
                       f"{b['file']} reads otherwise ({names}), and {len(ub)} function(s) of {b['file']} read them: the cut belongs before {spa[0]} "
                       f"(tus.json: move {spa[0]}..{spa[-1]} to the front of {b['file']}; tu_split_file.py rel/{module}/{a['file']} {spa[0]} --prepend-to {b['file']}; "
                       f"a unit that holds functions on both sides of the cut and binds `...bss.0`/`...data.0` must be split first)")
        elif b_head and not a_tail:
            out.append(f"{a['file']} | {b['file']}: the first {len(spb)} function(s) of {b['file']} ({spb[0]}..{spb[-1]}) read {len(objs)} object(s) that only "
                       f"{a['file']} reads otherwise ({names}), and {len(ua)} function(s) of {a['file']} read them: the cut belongs after {spb[-1]} "
                       f"(tu_split_file.py rel/{module}/{b['file']} {spb[0]} --last {spb[-1]} --append-to {a['file']})")
        elif a_tail and b_head:
            out.append(f"{a['file']} | {b['file']}: AMBIGUOUS: the last {len(spa)} function(s) of {a['file']} ({spa[0]}..) and the first {len(spb)} of "
                       f"{b['file']} (..{spb[-1]}) read the same {len(objs)} object(s) ({names}) and nobody else does: the cluster straddles the cut, "
                       f"either {spa[0]}.. moves to {b['file']} or ..{spb[-1]} moves to {a['file']}")
    return out


class Ownership:
    """Who owns a retail `.rodata/.data/.bss` address, read from the configuration first and from the references second (r670;
    `rel_hoist_src.py --extern` and `rel_diag.py` share it, so a hoist and its diagnosis cannot disagree).

    `classify(section, addr)` returns `(verdict, reason)`:

      * `foreign`  : the CONFIGURATION gives it to another TU: the splits give the address to a unit that is not a data import and belongs to
        another TU (a hoisted TU), or, for `.data`, it lies in another TU's tus.json window and not in this TU's.
      * `foreign?` : the REFERENCES say so: every function that reads the symbol holding it belongs to other TUs, or this TU and others read
        it and it lies outside the span of the objects only this TU reads. Retail addresses the members of a cluster off ONE base symbol, so a
        function can reach an object without naming it: callers that know the TU's code touches the object (an alias used outside the primers)
        keep it (`rel_hoist_src.py --extern` does).
      * `own`      : this TU owns it. A hoisted split of this TU, this TU's tus.json window, only this TU reads the symbol, or it is shared but
        lies inside the span of this TU's exclusive objects (a head/tail object a neighbour reads too is inside the TU's range).
      * `unknown`  : nobody reads the symbol that holds it (a gap object): the caller decides (the hoist defines it).

    A data-import unit never decides: `rel_hoist.py` trims or deletes it. The tus.json window exists for `.data` only, so `.bss` and
    `.rodata` objects are decided by the references."""

    def __init__(self, p, module: str, tu: str):
        self.p, self.module = p, module
        self.file = tu.rsplit("/", 1)[-1]
        path = p.module_config_dir(module) / "tus.json"
        self.tus = json.loads(path.read_text())["tus"] if path.exists() else []
        mine = next((t for t in self.tus if t["file"] == self.file), None)
        units = {u["source"]: u for u in p.load_units()}
        # the functions the TU FILE compiles (units.json `tu`), not tus.json's list: a TU whose map and file disagree is the very case to report
        built = {s for u in units.values() if u.get("tu") == tu for s in u.get("symbols", [])}
        self.funcs = built or (set(mine["functions"]) if mine else set())
        self.window = tuple(mine["data"]) if mine and mine.get("data") and mine["data"][1] > mine["data"][0] else None
        self.where = {f: t["file"] for t in self.tus for f in t["functions"]}
        self.hard: Dict[str, List[Tuple[int, int, str]]] = defaultdict(list)  # section -> [(start, end, "own"|<other TU>)]
        for s in p.splits(module):
            u = units.get(s.unit)
            if u is None or u.get("data") or s.section == ".text":
                continue
            self.hard[s.section].append((s.start, s.end, "own" if u.get("tu") == tu else (u.get("tu") or s.unit)))
        syms = p.symbols(module)
        self.syms = syms
        self.by_sec: Dict[str, List] = defaultdict(list)
        for s in syms.values():
            if s.kind == "object" and s.section in (".rodata", ".data", ".bss"):
                self.by_sec[s.section].append(s)
        for v in self.by_sec.values():
            v.sort(key=lambda s: s.addr)
        users: Dict[str, set] = defaultdict(set)
        for name, fn in p.function_asm(module).items():
            for r in fn.refs:
                if r in syms and syms[r].kind == "object":
                    users[r].add(name)
        self.users = users
        self.span: Dict[str, Tuple[int, int]] = {}
        for sec, lst in self.by_sec.items():
            ex = [s for s in lst if users.get(s.name) and users[s.name] <= self.funcs]
            if sec == ".data" and self.window:
                inside = [s for s in ex if self.window[0] <= s.addr < self.window[1]]
                ex = inside or ex
            if ex:
                self.span[sec] = (min(s.addr for s in ex), max(s.end for s in ex))

    def holder(self, section: str, addr: int):
        import bisect
        lst = self.by_sec.get(section, [])
        i = bisect.bisect_right([s.addr for s in lst], addr) - 1
        for j in range(i, max(i - 8, -1), -1):
            if lst[j].addr <= addr < lst[j].addr + max(lst[j].size, 1):
                return lst[j]
        return None

    def classify(self, section: str, addr: int) -> Tuple[str, str]:
        for lo, hi, who in self.hard.get(section, []):
            if lo <= addr < hi:
                return ("own", "a split of this TU") if who == "own" else ("foreign", f"a split of {who}")
        if section == ".data":
            for t in self.tus:
                if t["file"] != self.file and t.get("data") and t["data"][0] <= addr < t["data"][1]:
                    mine = self.window and self.window[0] <= addr < self.window[1]
                    return ("own", "tus.json window of this TU") if mine else ("foreign", f"tus.json data window of {t['file']}")
        h = self.holder(section, addr)
        if h is None or not self.users.get(h.name):
            return "unknown", "no function reads the symbol that holds it"
        u = self.users[h.name]
        if u <= self.funcs:
            return "own", "only this TU reads it"
        if not (u & self.funcs):
            others = sorted({self.where.get(f, "?") for f in u})
            return "foreign?", f"only {', '.join(others[:3])} read(s) it"
        lo, hi = self.span.get(section, (0, 0))
        others = sorted({self.where.get(f, "?") for f in u - self.funcs})
        if lo <= addr < hi:
            return "own", f"shared with {', '.join(others[:3])} but inside this TU's span {lo:#x}..{hi:#x}"
        return "foreign?", f"shared with {', '.join(others[:3])} and outside this TU's span {lo:#x}..{hi:#x}"


def main(argv=None) -> int:
    import argparse
    import sys
    from pathlib import Path
    sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
    from fzgx.project import Project
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--module", required=True)
    ap.add_argument("--tus-json", help="another TU map (default: config/GFZE01/<module>/tus.json)")
    ap.add_argument("--tu", help="only the pairs that involve this file (load.c)")
    ap.add_argument("--section", default=".bss,.data,.rodata")
    a = ap.parse_args(argv)
    p = Project()
    tus = json.loads(Path(a.tus_json).read_text())["tus"] if a.tus_json else None
    hits = neighbour_sharing(p, a.module, only=a.tu, tus=tus, sections=tuple(a.section.split(",")))
    for h in hits:
        print(h)
    print(f"{len(hits)} boundary hit(s) in {a.module}")
    return 1 if hits else 0


if __name__ == "__main__":
    raise SystemExit(main())
