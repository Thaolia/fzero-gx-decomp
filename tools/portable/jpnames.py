#!/usr/bin/env python3
"""Names for the JP (GFZJ01) data symbols of main_rel, taken from the USA ones, each with a proof (JP second pass, lot J2, 2026-12-23; a tool since r900).

  python3 tools/portable/jpnames.py                      propose names, write nothing; prints counts by proof and what is left out
  python3 tools/portable/jpnames.py --report FILE        the same, plus every new name, added size and conflict as JSON
  python3 tools/portable/jpnames.py --out FILE           the same, plus the new text of main_rel's symbols.txt into FILE
  python3 tools/portable/jpnames.py --apply              the same, written into config/GFZJ01/main_rel/symbols.txt (work copy only)
  python3 tools/portable/jpnames.py --check              the proofs against the names already known (exit 1 on a disagreement)
  options: --symbols FILE   read this main_rel symbols.txt instead of config/GFZJ01/main_rel/symbols.txt
           --szprobe DIR    dtk's analysis of JP (the `config/GFZJ01` directory of `version_sweep.py plan`: function boundaries and
                            auto names); without it the tool makes its own under .fzgx/portable/jpnames (build/tools/dtk, 64 MB), again
                            whenever a file of config/GFZJ01 changed

Needs orig/GFZE01 and orig/GFZJ01 (read only). Nothing is guessed: a name is proposed only with one of these proofs, and every
contradiction rejects it.

  reloc    relocations of paired USA / JP instructions (or of already paired data) reach one single JP start for the USA object
           (`reloc-partial`: from the aligned parts of functions that are not identical; `pointer`: from pointers inside paired data)
  interp   the previous and the next proven objects moved by the same amount, and every JP relocation target between them is the
           moved image of a USA one (data: the object's bytes and relocations must also be equal; `interp-edge`: walked in from one
           side of a change of amount)
  content  the object's bytes occur exactly once in the USA section and exactly once in the JP section, between the proven neighbours
  For .bss there are no bytes to compare: the proof is relocations and neighbour deltas only.

The JP names it already has are anchors (they are the USA names). `--check` tests the proofs without them, twice: with every data
name of main_rel's config ignored, and, for seeds 1 to 3, with a random 40 % of the relocation-proven and known names hidden and
rebuilt by interpolation and content. The function names of config/GFZJ01 are still used to pair functions in both.

After --apply the names are a symbols.txt change like any other: link GFZJ01 (`16 files OK`) before delivering it. A size the tool
cannot prove is left off, and a proven name whose bytes differ in JP is written without its size.
"""
import argparse
import bisect
import collections
import difflib
import hashlib
import json
import random
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import version_sweep  # noqa: E402  (probe_sizes: dtk's analysis of a version)

ROOT = Path(__file__).resolve().parents[2]

SECS = [None, ".text", ".ctors", ".dtors", ".rodata", ".data", ".bss"]
DATA = (".rodata", ".data", ".bss")
RELS = ["car_colchg", "customize", "interview", "movie", "movie_module", "option", "pilotpoint",
        "profile", "replay", "sample", "sel", "story", "title", "winning"]
MODS = ["main_rel"] + RELS
US, JP = "GFZE01", "GFZJ01"
TARGET = "main_rel"
LINE = re.compile(r"(\S+) = (\.\w+):0x([0-9A-Fa-f]+);(.*)")


def be32(d, o):
    return struct.unpack_from(">I", d, o)[0]


class Rel:
    def __init__(self, path):
        d = path.read_bytes()
        self.id = be32(d, 0)
        n, tab = be32(d, 0x0C), be32(d, 0x10)
        self.size, self.bytes = {}, {}
        for k in range(1, min(n, len(SECS))):
            off, size = be32(d, tab + k * 8) & ~1, be32(d, tab + k * 8 + 4)
            sec = SECS[k]
            self.size[sec] = size
            self.bytes[sec] = d[off:off + size] if off else bytes(size)
        # sites: {section: {offset: (type, target module id, target section, address)}}
        self.sites = collections.defaultdict(dict)
        imp, isize = be32(d, 0x28), be32(d, 0x2C)
        for i in range(imp, imp + isize, 8):
            mid, pos = be32(d, i), be32(d, i + 4)
            sec, addr = 0, 0
            while True:
                off, typ, s, add = struct.unpack_from(">HBBI", d, pos)
                pos += 8
                if typ == 203:
                    break
                if typ == 202:
                    sec, addr = s, 0
                    continue
                addr += off
                if typ != 201 and sec < len(SECS) and SECS[sec]:
                    tsec = SECS[s] if mid and s < len(SECS) else None
                    self.sites[SECS[sec]][addr] = (typ, mid, tsec, add)


def load_rel(version, module):
    base = ROOT / "orig" / version / "files"
    if module == "main_rel":
        return Rel(base / "enemy_line" / "main.rel")
    return Rel(base / ("%s.%s.rel" % ("fze" if version == US else "fz", module)))


def symbols(path):
    """[(name, section, address, rest of the line)]"""
    out = []
    for line in path.read_text().splitlines():
        m = LINE.match(line)
        if m:
            out.append((m.group(1), m.group(2), int(m.group(3), 16), m.group(4)))
    return out


def size_of(rest):
    m = re.search(r"\bsize:0x([0-9A-Fa-f]+)", rest)
    return int(m.group(1), 16) if m else 0


FIELD = {1: 0xFFFFFFFF, 4: 0xFFFF, 5: 0xFFFF, 6: 0xFFFF, 10: 0x03FFFFFC, 11: 0xFFFC}


def tokens(rel, start, size, loose=False):
    """One hashable token per instruction, relocated and branch fields cleared, and the relocation of each instruction."""
    code, sites = rel.bytes[".text"], rel.sites.get(".text", {})
    toks, relocs = [], []
    for a in range(start, start + size - 3, 4):
        w = be32(code, a)
        site = sites.get(a) or sites.get(a + 2)
        kind = None
        if site:
            w &= ~FIELD.get(site[0], 0xFFFF) & 0xFFFFFFFF
            kind = (site[0], site[1] == 0, site[2])
        op = w >> 26
        if op == 18:
            w &= ~0x03FFFFFC
        elif loose and (op in (14, 15, 24, 25) or 32 <= op <= 55):
            w &= ~0xFFFF
        toks.append((w, kind))
        relocs.append(site)
    return toks, relocs


def functions(syms, rel):
    out = [(a, size_of(r), n) for n, s, a, r in syms if s == ".text" and "type:function" in r and size_of(r)]
    return sorted(x for x in out if x[0] + x[1] <= rel.size[".text"])


def pair_functions(ua, ja, ur, jr, explicit):
    """[(usa function, jp function)] in order: identical token sequences first, then the most similar ones between them,
    then the JP functions that config/GFZJ01 names (those names are the USA ones)."""
    uk = [hash(tuple(tokens(ur, a, s)[0])) for a, s, _ in ua]
    jk = [hash(tuple(tokens(jr, a, s)[0])) for a, s, _ in ja]
    pairs = {}
    sm = difflib.SequenceMatcher(None, uk, jk, autojunk=False)
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            for i, j in zip(range(i1, i2), range(j1, j2)):
                pairs[i] = j
        elif tag == "replace":
            lj = [None] * (j2 - j1)
            nxt = j1
            for i in range(i1, i2):
                a, s, _ = ua[i]
                t = tokens(ur, a, s, True)[0]
                best, br = None, 0.75
                for j in range(nxt, min(j2, nxt + 12)):
                    k = j - j1
                    if lj[k] is None:
                        lj[k] = tokens(jr, ja[j][0], ja[j][1], True)[0]
                    if not 0.6 < len(t) / max(1, len(lj[k])) < 1.6:
                        continue
                    m = difflib.SequenceMatcher(None, t, lj[k], autojunk=False)
                    if m.real_quick_ratio() <= br or m.quick_ratio() <= br:
                        continue
                    r = m.ratio()
                    if r > br:
                        best, br = j, r
                if best is not None:
                    pairs[i] = best
                    nxt = best + 1
    res = {(ua[i][0], ua[i][1]): (ja[j][0], ja[j][1]) for i, j in pairs.items()}
    jat = {a: (a, s) for a, s, _ in ja}
    for a, s, n in ua:
        if n in explicit and explicit[n][0] == ".text" and explicit[n][1] in jat:
            res[(a, s)] = jat[explicit[n][1]]
    return sorted(res.items())


class Namer:
    def __init__(self, szprobe, jp_symbols=None):
        """`szprobe`: the config/GFZJ01 directory of dtk's analysis; `jp_symbols`: main_rel's symbols.txt (default: the config's)"""
        self.szprobe = Path(szprobe)
        self.jp_path = Path(jp_symbols) if jp_symbols else ROOT / "config" / JP / TARGET / "symbols.txt"
        self.holdout = False
        self.ur = {m: load_rel(US, m) for m in MODS}
        self.jr = {m: load_rel(JP, m) for m in MODS}
        self.uid = {r.id: m for m, r in self.ur.items()}
        self.jid = {r.id: m for m, r in self.jr.items()}
        cfg = ROOT / "config"
        us = symbols(cfg / US / TARGET / "symbols.txt")
        self.jp_text = self.jp_path.read_text()
        jp = symbols(self.jp_path)
        self.jp_names = {n: (s, a) for n, s, a, _ in jp}
        self.jp_at = collections.defaultdict(list)
        for n, s, a, _ in jp:
            self.jp_at[(s, a)].append(n)
        self.probe = symbols(self.szprobe / TARGET / "symbols.txt")
        # USA data objects per section, in address order
        self.objs = {sec: sorted((a, size_of(r), n, r) for n, s, a, r in us if s == sec) for sec in DATA}
        self.starts = {sec: [o[0] for o in self.objs[sec]] for sec in DATA}
        for sec in DATA:   # an object without a size ends where the next one starts
            v = self.objs[sec]
            for i, (a, s, n, r) in enumerate(v):
                if not s:
                    v[i] = (a, (v[i + 1][0] if i + 1 < len(v) else self.ur[TARGET].size[sec]) - a, n, r)
        # JP relocation targets into main_rel, per section, from every module
        self.jtargets = {sec: set() for sec in DATA}
        self.utargets = {sec: set() for sec in DATA}
        for rels, out, ids in ((self.jr, self.jtargets, self.jid), (self.ur, self.utargets, self.uid)):
            for r in rels.values():
                for sites in r.sites.values():
                    for typ, mid, tsec, add in sites.values():
                        if ids.get(mid) == TARGET and tsec in out:
                            out[tsec].add(add)
        self.jsorted = {s: sorted(v) for s, v in self.jtargets.items()}
        self.usorted = {s: sorted(v) for s, v in self.utargets.items()}
        # 0: identical functions, 1: aligned parts of other functions, 2: pointers inside paired data
        self.votes = {t: collections.defaultdict(collections.Counter) for t in (0, 1, 2)}
        self.fmap = {}        # module -> {usa function address: jp function address}
        self.conflicts = []
        self.map = {}         # (section, usa start) -> (jp start, evidence)

    def index(self, sec, addr):
        i = bisect.bisect_right(self.starts[sec], addr) - 1
        if i < 0:
            return None
        a, s, _, _ = self.objs[sec][i]
        return i if a <= addr < a + max(s, 1) else None

    def vote(self, tier, usite, jsite):
        ut, um, us, ua = usite
        jt, jm, js, ja = jsite
        if ut != jt or self.uid.get(um) != TARGET or self.jid.get(jm) != TARGET or us != js or us not in DATA:
            return
        i = self.index(us, ua)
        if i is None:
            return
        start = self.objs[us][i][0]
        j = ja - (ua - start)
        if j >= 0:
            self.votes[tier][(us, start)][j] += 1

    def code_votes(self):
        cfg = ROOT / "config"
        for m in MODS:
            ur, jr = self.ur[m], self.jr[m]
            usyms = symbols(cfg / US / m / "symbols.txt")
            explicit = {n: (s, a) for n, s, a, _ in symbols(self.jp_path if m == TARGET else cfg / JP / m / "symbols.txt")}
            probe = symbols(self.szprobe / m / "symbols.txt")
            pairs = pair_functions(functions(usyms, ur), functions(probe, jr), ur, jr, explicit)
            self.fmap[m] = {u[0]: j[0] for u, j in pairs}
            identical = 0
            for (ua, us), (ja, js) in pairs:
                ut, urel = tokens(ur, ua, us)
                jt, jrel = tokens(jr, ja, js)
                if ut == jt:
                    identical += 1
                    for x, y in zip(urel, jrel):
                        if x and y:
                            self.vote(0, x, y)
                    continue
                sm = difflib.SequenceMatcher(None, ut, jt, autojunk=False)
                for i, j, n in sm.get_matching_blocks():
                    if n < 3:
                        continue
                    for k in range(n):
                        if urel[i + k] and jrel[j + k]:
                            self.vote(1, urel[i + k], jrel[j + k])
            print("  %-12s %5d function pairs, %5d identical" % (m, len(pairs), identical))

    def same(self, sec, u, n, j):
        """None when the JP bytes at j are the USA object's at u (relocated fields aside, same relocations on consistent targets),
        else what differs."""
        ur, jr = self.ur[TARGET], self.jr[TARGET]
        if j < 0 or j + n > jr.size[sec]:
            return "out of the section"
        if sec == ".bss":
            return None
        a, b = bytearray(ur.bytes[sec][u:u + n]), bytearray(jr.bytes[sec][j:j + n])
        us, js = ur.sites.get(sec, {}), jr.sites.get(sec, {})
        usite = {o - u: us[o] for o in range(u, u + n) if o in us}
        jsite = {o - j: js[o] for o in range(j, j + n) if o in js}
        if set(usite) != set(jsite):
            return "relocation sites"
        for o, (typ, mid, tsec, add) in usite.items():
            jt, jm, jsec, jadd = jsite[o]
            um_, jm_ = self.uid.get(mid, "main"), self.jid.get(jm, "main")
            if typ != jt or um_ != jm_ or tsec != jsec:
                return "relocation kind"
            if um_ == TARGET and tsec in DATA:
                i = self.index(tsec, add)
                if i is not None:
                    got = self.map.get((tsec, self.objs[tsec][i][0]))
                    if got and got[0] + add - self.objs[tsec][i][0] != jadd:
                        return "relocation target"
            elif um_ != "main" and tsec == ".text":
                got = self.fmap.get(um_, {}).get(add)
                if got is not None and got != jadd:
                    return "relocation target (code)"
            a[o:o + 4] = b[o:o + 4] = bytes(len(a[o:o + 4]))
        return None if a == b else "bytes"

    def targets_agree(self, sec, ulo, uhi, delta):
        """True when the JP relocation targets of [ulo+delta, uhi+delta) are exactly the moved USA ones."""
        u, j = self.usorted[sec], self.jsorted[sec]
        x = {a + delta for a in u[bisect.bisect_left(u, ulo):bisect.bisect_left(u, uhi)]}
        y = set(j[bisect.bisect_left(j, ulo + delta):bisect.bisect_left(j, uhi + delta)])
        return x == y

    def add_reloc(self):
        n = 0
        for key in set(self.votes[0]) | set(self.votes[1]) | set(self.votes[2]):
            if key in self.map:
                continue
            c = self.votes[0].get(key) or self.votes[1].get(key) or self.votes[2].get(key)
            if len(c) != 1:
                self.conflicts.append((key, "votes", {hex(k): v for k, v in c.items()}))
                continue
            self.map[key] = (next(iter(c)), "reloc" if key in self.votes[0] else
                             "reloc-partial" if key in self.votes[1] else "pointer")
            n += 1
        return n

    def data_votes(self):
        """Relocations inside paired data whose bytes agree give more pairs (pointer tables)."""
        for (sec, u), (j, _) in list(self.map.items()):
            if sec == ".bss":
                continue
            i = self.index(sec, u)
            n = self.objs[sec][i][1]
            ur, jr = self.ur[TARGET], self.jr[TARGET]
            us, js = ur.sites.get(sec, {}), jr.sites.get(sec, {})
            usite = {o - u: us[o] for o in range(u, u + n) if o in us}
            jsite = {o - j: js[o] for o in range(j, j + n) if o in js}
            if set(usite) != set(jsite):
                continue
            for o, x in usite.items():
                # a table that lost or gained an entry pairs by offset with the wrong target: the pointed objects must be equal
                if self.same_target(x, jsite[o]):
                    self.vote(2, x, jsite[o])

    def same_target(self, usite, jsite):
        ut, um, sec, ua = usite
        jt, jm, jsec, ja = jsite
        if ut != jt or sec != jsec or sec not in (".rodata", ".data") or self.uid.get(um) != TARGET or self.jid.get(jm) != TARGET:
            return False
        i = self.index(sec, ua)
        if i is None:
            return False
        u, n, _, _ = self.objs[sec][i]
        j = ja - (ua - u)
        sites = any(o in self.ur[TARGET].sites.get(sec, {}) for o in range(u, u + n))
        if not sites and sum(1 for b in self.ur[TARGET].bytes[sec][u:u + n] if b) < 4:
            return False
        return self.same(sec, u, n, j) is None

    def neighbours(self, sec, i):
        v = self.objs[sec]
        lo = next((k for k in range(i - 1, -1, -1) if (sec, v[k][0]) in self.map), None)
        hi = next((k for k in range(i + 1, len(v)) if (sec, v[k][0]) in self.map), None)
        return lo, hi

    def interpolate(self):
        added = 0
        for sec in DATA:
            v = self.objs[sec]
            done = [k for k in range(len(v)) if (sec, v[k][0]) in self.map]
            for lo, hi in zip(done, done[1:]):
                if hi == lo + 1:
                    continue
                ul, uh = v[lo][0], v[hi][0]
                dl, dh = self.map[(sec, ul)][0] - ul, self.map[(sec, uh)][0] - uh
                if dl == dh:
                    if not self.targets_agree(sec, ul, uh, dl):
                        continue
                    for k in range(lo + 1, hi):
                        u, n, _, _ = v[k]
                        if self.same(sec, u, n, u + dl) is None:
                            self.map[(sec, u)] = (u + dl, "interp")
                            added += 1
                elif sec != ".bss":
                    # something changed size between lo and hi: walk in from each side while the bytes agree with one delta only
                    for rng, d, other in ((range(lo + 1, hi), dl, dh), (range(hi - 1, lo, -1), dh, dl)):
                        for k in rng:
                            u, n, _, _ = v[k]
                            key = (sec, u)
                            if key in self.map:
                                continue
                            nonzero = sum(1 for b in self.ur[TARGET].bytes[sec][u:u + n] if b)
                            if (nonzero < 6 or self.same(sec, u, n, u + d) is not None
                                    or self.same(sec, u, n, u + other) is None
                                    or not self.targets_agree(sec, u, u + n, d)):
                                break
                            self.map[key] = (u + d, "interp-edge")
                            added += 1
        return added

    def content(self):
        added = 0
        ur, jr = self.ur[TARGET], self.jr[TARGET]

        def occurrences(data, blob):
            out, i = [], data.find(blob)
            while i >= 0 and len(out) < 2:
                if i % 4 == 0:
                    out.append(i)
                i = data.find(blob, i + 1)
            return out
        for sec in (".rodata", ".data"):
            v = self.objs[sec]
            for i, (u, n, name, _) in enumerate(v):
                if (sec, u) in self.map or n < 8 or any(o in ur.sites.get(sec, {}) for o in range(u, u + n)):
                    continue
                blob = ur.bytes[sec][u:u + n]
                if sum(1 for b in blob if b) < 6:
                    continue
                if len(occurrences(ur.bytes[sec], blob)) != 1:
                    continue
                got = occurrences(jr.bytes[sec], blob)
                if len(got) != 1 or self.same(sec, u, n, got[0]) is not None:
                    continue
                j = got[0]
                lo, hi = self.neighbours(sec, i)
                if lo is not None and self.map[(sec, v[lo][0])][0] + v[lo][1] > j:
                    continue
                if hi is not None and self.map[(sec, v[hi][0])][0] < j + n:
                    continue
                self.map[(sec, u)] = (j, "content")
                added += 1
        return added

    def prune(self):
        """Two USA objects on overlapping JP ranges, or a weak proof out of order: rejected."""
        rank = {"existing": 0, "reloc": 1, "reloc-partial": 2, "pointer": 2, "content": 3, "interp": 4, "interp-edge": 5}
        dropped = 0
        for sec in DATA:
            size = {a: s for a, s, _, _ in self.objs[sec]}
            items = sorted((j, u, ev) for (s, u), (j, ev) in self.map.items() if s == sec)
            bad = set()
            for (j1, u1, e1), (j2, u2, e2) in zip(items, items[1:]):
                if j1 == j2:
                    bad.update({u1, u2})
                elif j1 + size[u1] > j2:
                    worst = u1 if rank[e1] > rank[e2] else u2
                    if rank[e1] >= 3 or rank[e2] >= 3:
                        bad.add(worst)
            for u in bad:
                self.conflicts.append(((sec, u), "overlap", hex(self.map[(sec, u)][0])))
                del self.map[(sec, u)]
                dropped += 1
        return dropped

    def existing(self):
        """The names config/GFZJ01 already places (they are the USA names): anchors, and a check of the evidence."""
        for sec in DATA:
            for u, n, name, _ in self.objs[sec]:
                got = self.jp_names.get(name)
                if got and got[0] == sec:
                    self.map[(sec, u)] = (got[1], "existing")

    def run(self):
        self.code_votes()
        if not self.holdout:
            self.existing()
        for key, (j, ev) in list(self.map.items()):
            c = self.votes[0].get(key) or self.votes[1].get(key)
            if c and j not in c:
                self.conflicts.append((key, "existing name disagrees with relocations",
                                       {"name": self.objs[key[0]][self.index(*key)][2], "existing": hex(j),
                                        "votes": {hex(k): v for k, v in c.items()}}))
        rounds = []
        rejected = set()
        while True:
            self.conflicts = [c for c in self.conflicts if c[1] != "votes"]
            a = self.add_reloc()
            self.data_votes()
            b = self.interpolate()
            c = self.content()
            rounds.append((a, b, c))
            if not a + b + c:
                break
        self.prune()
        print("  rounds (reloc, interp, content):", rounds)


AUTO = re.compile(r"^(?:rgn_)?lbl_(\d+)_(rodata|data|bss)_([0-9A-F]+)$")


def additions(nm):
    """[(name, section, jp address, rest of line, evidence, bytes equal)] and the reasons for what is left out."""
    out, skipped = [], collections.Counter()
    # an rgn_ entry only keeps dtk's auto name of an address from colliding with a USA name: a real name replaces it
    taken = {k for k, names in nm.jp_at.items() if any(not x.startswith("rgn_") for x in names)}
    for sec in DATA:
        v = nm.objs[sec]
        for u, n, name, rest in v:
            got = nm.map.get((sec, u))
            if not got:
                skipped["no proof"] += 1
                continue
            j, ev = got
            if name in nm.jp_names:
                skipped["already named"] += 1
                continue
            if (sec, j) in taken:
                skipped["address already has a name"] += 1
                nm.conflicts.append(((sec, u), "address already named", {"usa": name, "jp": hex(j), "has": nm.jp_at[(sec, j)]}))
                continue
            taken.add((sec, j))
            equal = nm.same(sec, u, n, j) is None and nm.targets_agree(sec, u, u + n, j - u)
            if ev == "content" and not equal:   # equal bytes are the whole proof, and a JP reference contradicts it
                skipped["content contradicted by a reference"] += 1
                continue
            out.append((name, sec, j, rest, ev, equal))
    return out, skipped


def render(nm, adds):
    """the new text of config/GFZJ01/main_rel/symbols.txt"""
    existing = [(a, s, l) for l in nm.jp_text.splitlines() for m in [LINE.match(l)] if m
                for a, s in [(int(m.group(3), 16), m.group(2))]]
    sized = existing_sizes(nm, [(a, s) for a, s, _ in existing] + [(j, sec) for _, sec, j, _, _, _ in adds])
    existing = [(a, s, l + " size:0x%X" % sized[l] if l in sized else l) for a, s, l in existing]
    named = {(sec, j) for _, sec, j, _, _, _ in adds}
    lines = [(s, a, l) for a, s, l in existing if not (l.startswith("rgn_") and (s, a) in named)]
    every = {(sec, j): name for name, sec, j, _, _, _ in adds}
    starts = {sec: sorted([a for a, s, _ in existing if s == sec] + [j for (s2, j) in every if s2 == sec]) for sec in DATA}
    for name, sec, j, rest, ev, equal in adds:
        usa = next(o for o in nm.objs[sec] if o[2] == name)
        k = bisect.bisect_right(starts[sec], j)
        room = (starts[sec][k] if k < len(starts[sec]) else nm.jr[TARGET].size[sec]) - j
        tail = rest
        m = re.search(r"\balign:(\d+)", tail)
        if m and j % int(m.group(1)):
            tail = tail.replace(" " + m.group(0), "")
        if not equal or usa[1] > room:
            tail = re.sub(r" size:0x[0-9A-Fa-f]+| data:\w+", "", tail)
        lines.append((sec, j, "%s = %s:0x%08X;%s" % (name, sec, j, tail)))
    return lines


def existing_sizes(nm, placed):
    """{line: size} for the data names config/GFZJ01 already places without a size, when the USA object is proven there: the bytes and
    relocations are equal, no JP reference falls elsewhere inside it and no other name does. Without it dtk guesses the extent from
    the access width (1 byte for an array read with lbz) and the unit cannot match."""
    starts = {sec: sorted(a for a, s in placed if s == sec) for sec in DATA}
    objs = {(sec, o[2]): o for sec in DATA for o in nm.objs[sec]}
    out = {}
    nm.sized = []
    for line in nm.jp_text.splitlines():
        m = LINE.match(line)
        if not m or m.group(2) not in DATA or size_of(m.group(4)):
            continue
        name, sec, j = m.group(1), m.group(2), int(m.group(3), 16)
        o = objs.get((sec, name))
        if not o:
            continue
        u, n = o[0], o[1]
        k = bisect.bisect_right(starts[sec], j)
        room = (starts[sec][k] if k < len(starts[sec]) else nm.jr[TARGET].size[sec]) - j
        if n <= room and nm.same(sec, u, n, j) is None and nm.targets_agree(sec, u, u + n, j - u):
            out[line] = n
            nm.sized.append((name, "0x%X" % j, "0x%X" % n))
    return out


def rgn_renames(nm, lines):
    """A name added above that is spelt like a dtk auto name of another JP address: give that address an rgn_ name."""
    names = {LINE.match(l).group(1) for _, _, l in lines if LINE.match(l)}
    have = {(s, a) for s, a, _ in lines}
    mid = nm.jr[TARGET].id
    jauto = {(s, a) for n, s, a, _ in nm.probe if s in DATA and AUTO.match(n)}
    out = []
    for name in sorted(names):
        m = AUTO.match(name)
        if not m or name.startswith("rgn_") or int(m.group(1)) != mid:
            continue
        sec, off = "." + m.group(2), int(m.group(3), 16)
        if (sec, off) not in have and ((sec, off) in jauto or off in nm.jtargets[sec]):
            out.append((sec, off, "rgn_%s = %s:0x%08X; // type:object" % (name, sec, off)))
            have.add((sec, off))
    return out


def default_probe():
    """The tool's own analysis of JP, rebuilt when any file of config/GFZJ01 changed: probe_sizes alone looks at the DOL's symbols.txt
    only, so it would keep the old analysis after --apply rewrote main_rel's."""
    out = ROOT / ".fzgx" / "portable" / "jpnames"
    h = hashlib.md5()
    for f in sorted((ROOT / "config" / JP).rglob("*")):
        if f.is_file():
            h.update(str(f.relative_to(ROOT)).encode() + b"\0" + f.read_bytes() + b"\0")
    stamp = out / "config.md5"
    if not stamp.exists() or stamp.read_text() != h.hexdigest():
        (out / "szprobe" / "config" / JP / "symbols.txt").unlink(missing_ok=True)      # what probe_sizes takes for "done"
    cfg = version_sweep.probe_sizes(JP, out)
    stamp.write_text(h.hexdigest())
    return cfg / JP


def check_known(szprobe, jp_symbols):
    """Every data name of main_rel the config holds is ignored, then proven again: the number of disagreements."""
    nm = Namer(szprobe, jp_symbols)
    nm.holdout = True
    nm.run()
    good, bad, none = collections.Counter(), [], 0
    for sec in DATA:
        for u, n, name, _ in nm.objs[sec]:
            known = nm.jp_names.get(name)
            if not known or known[0] != sec:
                continue
            got = nm.map.get((sec, u))
            if not got:
                none += 1
            elif got[0] == known[1]:
                good[got[1]] += 1
            else:
                bad.append((name, sec, "config " + hex(known[1]), "proof " + hex(got[0]), got[1]))
    print("check, known names ignored: agree %d %s, disagree %d, no proof %d" % (sum(good.values()), dict(good), len(bad), none))
    for b in bad:
        print("  ", b)
    return len(bad)


def check_random(szprobe, jp_symbols, share=0.4, seeds=(1, 2, 3)):
    """A random `share` of the relocation-proven and known names is hidden; interpolation and content rebuild them: the number of
    wrong rebuilds over `seeds`."""
    nm = Namer(szprobe, jp_symbols)
    nm.code_votes()
    nm.existing()
    while nm.add_reloc():
        nm.data_votes()
    truth, conflicts = dict(nm.map), list(nm.conflicts)
    wrong = 0
    for seed in seeds:
        rnd = random.Random(seed)
        hidden = {k for k in sorted(truth) if rnd.random() < share}
        nm.map = {k: v for k, v in truth.items() if k not in hidden}
        nm.conflicts = list(conflicts)
        while nm.interpolate() + nm.content():
            pass
        nm.prune()
        good, bad, none = 0, [], 0
        for k in sorted(hidden):
            got = nm.map.get(k)
            if not got:
                none += 1
            elif got[0] == truth[k][0]:
                good += 1
            else:
                bad.append((k[0], hex(k[1]), "known " + hex(truth[k][0]), "rebuilt " + hex(got[0]), got[1], truth[k][1]))
        print("check, seed %d: hidden %d, rebuilt %d, wrong %d, not rebuilt %d" % (seed, len(hidden), good, len(bad), none))
        for b in bad:
            print("  ", b)
        wrong += len(bad)
    return wrong


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--szprobe", help="dtk's analysis of JP (config/GFZJ01 of `version_sweep.py plan`); made when absent")
    ap.add_argument("--symbols", help="main_rel symbols.txt to read (default: config/GFZJ01/main_rel/symbols.txt)")
    ap.add_argument("--report", help="write new names, sizes and conflicts as JSON")
    out = ap.add_mutually_exclusive_group()
    out.add_argument("--out", help="write the new symbols.txt here")
    out.add_argument("--apply", action="store_true", help="write config/GFZJ01/main_rel/symbols.txt (work copy only)")
    out.add_argument("--check", action="store_true", help="test the proofs against the known names; write nothing")
    a = ap.parse_args(argv)
    if a.apply:
        if a.symbols:
            ap.error("--apply rewrites the config's file: use --out with --symbols")
        if not (ROOT / ".fzgx" / "workcopy").exists():
            ap.error("--apply only in a work copy (tools/portable/mkworkcopy.sh); --out FILE writes elsewhere")
    szprobe = a.szprobe or default_probe()
    if a.check:
        bad = check_known(szprobe, a.symbols) + check_random(szprobe, a.symbols)
        print("check: %s" % ("FAIL, %d disagreement(s)" % bad if bad else "PASS"))
        return 1 if bad else 0
    nm = Namer(szprobe, a.symbols)
    nm.run()
    adds, skipped = additions(nm)
    by = collections.Counter((sec, ev, equal) for _, sec, _, _, ev, equal in adds)
    print("  new names: %d" % len(adds))
    for k, n in sorted(by.items()):
        print("    %-8s %-14s bytes equal=%-5s %5d" % (k + (n,)))
    print("  left out:", dict(skipped))
    print("  conflicts:", dict(collections.Counter(c[1] for c in nm.conflicts)))
    lines = render(nm, adds)
    rgn = rgn_renames(nm, lines)
    print("  rgn_ entries: %d" % len(rgn))
    print("  sizes added to existing names: %d" % len(nm.sized))
    if a.report:
        Path(a.report).write_text(json.dumps({
            "sized": nm.sized,
            "added": [(n, s, "0x%X" % j, ev, eq) for n, s, j, _, ev, eq in adds],
            "conflicts": [[[k[0], "0x%X" % k[1]], what, info] for k, what, info in nm.conflicts]}, indent=0) + "\n")
    if a.out or a.apply:
        order = lines + rgn
        order.sort(key=lambda x: x[1])
        Path(a.out or nm.jp_path).write_text("".join(l + "\n" for _, _, l in order))
    return 0


if __name__ == "__main__":
    sys.exit(main())
