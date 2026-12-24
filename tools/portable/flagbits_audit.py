#!/usr/bin/env python3
"""A HOST CALLER PASSES THE USA CONSTANT TO A CALLEE WHOSE ARGUMENT THE OTHER REGION NUMBERS DIFFERENTLY (class 75; P5: PAL's
fn_1_13ABA8 drew "Save changes" because ten option / sel / story functions passed USA's flag word 0x28000000 where retail PAL passes
0x24000000).

The USA -> PAL / JP mapping of a flag word is not computable (USA 0x28C00000 is PAL 0x24200000), so the oracle is the region's own retail
caller. Three steps, for each region version (GFZP01, GFZJ01) against GFZE01:

  1. retail call sites. Every function of every module of both versions (the split objects of build/<V>/config.json, read with paltwin.py)
     is run through a constant propagation over its control flow (li / lis / ori / oris / addi / mr / or / rlwinm / rlwimi, stack
     spills, all reaching definitions). Each `bl` gets, per argument register the callee reads, the set of constants that can arrive.
     Twin callers (paltwin.py's pairing, repaired and orphan pairs included) are compared per (callee, argument): U = the USA set,
     R = the region set. A pair with U != R is a CONSTANT DIFFERENCE.
  2. callees. An argument of a callee is a FLAG WORD when (a) the two versions' retail callee tests other bits of it (constant masks:
     rlwinm / andi. / andis. / and with a constant; the bound of a switch on cntlzw of it: PAL fn_1_13ABA8 has 16 cases, USA 15), or
     (b) a constant that differs between twin callers looks like a bit word (0x10000 or more, at most 8 bits set).
  3. host callers. Every C file of the region's host build (version_manifest.py: files + arm_files compiled with VERSION_<V>, the other
     USA sources compiled as USA; `gcc -E` with the port's flags, __MWERKS__ undefined) that names such a callee: the constants that reach
     the flag argument in each function (literals, constant expressions, and the `=` / `|=` of a scalar passed there) against R of the
     retail twin of that function. A function defined by several of those files is judged in the one the port links (the rule of its
     game_archive.py); the others are `low`, "copy not linked".

A ROW is one (version, file, function, callee, argument). rank:
  high  the host passes a constant that the region's retail function never passes and the USA twin does (the USA word);
  med   the host passes a constant neither retail twin passes, or the argument cannot be resolved while retail U != R (read it);
  low   the host passes only region words but misses some, or the function has no retail twin to compare with;
  info  triaged (flagbits_triage.json: {"version", "file", "fn", "callee", "arg", "why"}).
`callee_body` says which body of the callee the region's link runs: "regional" (a *_regional.c copy or a text that differs under
VERSION_<V>: it reads the region's bits), "usa" (the same text as USA: it reads USA bits whatever the caller passes, so the USA word is
what keeps it consistent and the defect, if any, is the missing region body), "none" (no C: the port's own or asm).

  python3 tools/portable/flagbits_audit.py [--version GFZP01] [--version GFZJ01] [--root R] [--root-jp R] [--json OUT] [--jobs N]
                                           [--rev REV] [--retail-only] [--all-args] [--no-triage] [FILE.c ...]
  python3 tools/portable/flagbits_audit.py --self-test [--root R]      inline cases; the retail ones need a built --root (exit 1 on a miss)

--root is the checkout that holds build/GFZE01 and build/<version>/ (config.json, split objects); default: this one, else the checkout the
`orig` link points into. A version with no build/<V>/config.json under its root is NOT audited: it is printed, listed in the JSON under
`skipped` and auditall emits a row for it (`python3 configure.py --version <V> && ninja build/<V>/config.json` splits it; then configure
GFZE01 again).
--root-jp is the same for GFZJ01 alone. --rev REV reads the C sources from that git revision (headers and retail objects stay as they
are): the pre-fix proof. --retail-only stops after step 2 and prints the callee table. --all-args compares every argument whose constants
differ, flag word or not (text ids, positions: a PAL host body that keeps the USA number).
NOT SEEN: a flag word that reaches the callee through memory (a struct member, a table of words in .data) or that is computed; a
renumbering of a global flag variable nobody passes as an argument; a callee whose bits are permuted with the same mask set AND the same
constants at every retail call site; a constant below 0x10000 unless the callee's masks differ (--all-args lists them); sets are compared
per caller function, so the right words in swapped branches pass; twins with the same multiset of constant instructions are not run, so
constants swapped between two calls of one function pass.
Exit status: 0 no open high/med row, 1 an open row, 2 a bad argument or a missing input, 3 a version was skipped and nothing else is open.
"""
import argparse
import difflib
import hashlib
import json
import os
import pickle
import re
import subprocess
import sys
import time
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
if __name__ == "__main__":
    import _usage
    _usage.check_options(sys.argv, __doc__, [__file__])

import paltwin  # noqa: E402
import usalabel_audit  # noqa: E402  (host_flags / preprocess: the host view of one file)
import version_manifest  # noqa: E402

ROOT = HERE.parents[1]
TRIAGE = HERE / "flagbits_triage.json"
USA = "GFZE01"
REGIONS = ("GFZP01", "GFZJ01")
ARGS = tuple(range(3, 11))
CAP = 12                      # more constants than this in one register: a counter, not a word
FULL = 0xFFFFFFFF


# ---------------------------------------------------------------------------------------------------------------- values

class V:
    """What a register or stack slot can hold: `c` the constants (None: too many), `u` also something unknown, `p` the parameters it is a
    copy (or a mask) of, `z` the parameters whose cntlzw it is."""
    __slots__ = ("c", "u", "p", "z")

    def __init__(self, c=frozenset(), u=False, p=frozenset(), z=frozenset()):
        self.c, self.u, self.p, self.z = c, u, p, z

    def __eq__(self, o):
        return self.c == o.c and self.u == o.u and self.p == o.p and self.z == o.z

    def join(self, o):
        if self is o or self == o:
            return self
        c = None if self.c is None or o.c is None else self.c | o.c
        if c is not None and len(c) > CAP:
            c = None
        return V(c, self.u or o.u or c is None, self.p | o.p, self.z | o.z)


UNKNOWN = V(u=True)


def const(x):
    return V(frozenset([x & FULL]))


def apply(fn, *vals):
    """The value of a pure operation on constants; unknown as soon as one side is."""
    if any(v.c is None or not v.c for v in vals):
        return UNKNOWN
    out = {0: ()}
    combos = [()]
    for v in vals:
        combos = [t + (x,) for t in combos for x in v.c]
        if len(combos) > 4 * CAP:
            return UNKNOWN
    out = frozenset(fn(*t) & FULL for t in combos)
    if len(out) > CAP:
        return UNKNOWN
    return V(out, any(v.u for v in vals))


def mb_me(mb, me):
    if mb <= me:
        return (FULL >> mb) & (FULL << (31 - me)) & FULL
    return (FULL >> mb) | ((FULL << (31 - me)) & FULL)


def rotl(x, n):
    n &= 31
    return ((x << n) | (x >> (32 - n))) & FULL if n else x


ROTATE = {"clrlwi": lambda n: (0, FULL >> n), "clrrwi": lambda n: (0, (FULL << n) & FULL), "slwi": lambda n: (n, (FULL << n) & FULL),
          "srwi": lambda n: ((32 - n) & 31, FULL >> n), "rotlwi": lambda n: (n, FULL)}
NOCLOBBER = re.compile(r"^_(?:save|rest)(?:gpr|fpr)_")
_REG = re.compile(r"^r(\d+)$")


class Summary:
    """One function: the calls with the value of r3..r10 at each, the bits it tests of each parameter, the parameters it reads."""

    def __init__(self):
        self.calls = []          # (callee symbol, {reg: V})
        self.masks = defaultdict(set)
        self.bounds = defaultdict(set)
        self.reads = set()


def step(ins, st, slots, out):
    """Transfer function of one instruction. `st` {register number: V} and `slots` {r1 offset: V} are updated in place; `out` collects
    the masks / bounds / reads when it is not None."""
    mn = ins.mnem.rstrip(".")
    ops = [o.strip() for o in ins.ops.split(",")] if ins.ops else []

    def reg(i):
        m = _REG.match(ops[i])
        return int(m[1]) if m else None

    def get(i):
        r = reg(i)
        return st.get(r, UNKNOWN) if r is not None else const(0)

    def num(i):
        return int(ops[i], 0)

    def read(v):
        if out is not None:
            out.reads.update(v.p)

    def mask(v, m):
        if out is not None:
            for k in v.p:
                out.masks[k].add(m)

    if mn in paltwin.CALLS or mn.endswith("lrl") or mn.endswith("ctrl"):
        callee = ins.reloc[1] if ins.reloc else None
        if callee and NOCLOBBER.match(callee):
            return
        if out is not None and callee:
            out.calls.append((callee, {r: st.get(r, UNKNOWN) for r in ARGS}))
        for r in (0, *range(3, 13)):
            st[r] = UNKNOWN
        return
    d = reg(0) if ops else None
    if mn == "li" and d is not None:
        st[d] = UNKNOWN if ins.reloc else const(num(1))
    elif mn == "lis" and d is not None:
        st[d] = UNKNOWN if ins.reloc else const(num(1) << 16)
    elif mn in ("addi", "addis", "addic", "subi", "subis") and d is not None and len(ops) == 3:
        v = get(1)
        read(v)
        k = 0 if ins.reloc else num(2) * (65536 if mn in ("addis", "subis") else 1) * (-1 if mn in ("subi", "subis") else 1)
        st[d] = UNKNOWN if ins.reloc else apply(lambda a: a + k, v)
    elif mn in ("ori", "oris", "xori", "xoris", "andi", "andis") and d is not None:
        v = get(1)
        read(v)
        k = num(2) << (16 if mn.endswith("is") else 0)
        if mn.startswith("and"):
            mask(v, k)
            r = apply(lambda a: a & k, v)
            st[d] = V(r.c, r.u, v.p)
        elif ins.reloc:
            st[d] = UNKNOWN
        else:
            st[d] = apply((lambda a: a | k) if mn.startswith("or") else (lambda a: a ^ k), v)
    elif mn == "mr" and d is not None:
        st[d] = get(1)
    elif mn in ("or", "and", "andc", "xor", "add", "subf") and d is not None and len(ops) == 3:
        a, b = get(1), get(2)
        read(a)
        read(b)
        f = {"or": lambda x, y: x | y, "and": lambda x, y: x & y, "andc": lambda x, y: x & ~y, "xor": lambda x, y: x ^ y,
             "add": lambda x, y: x + y, "subf": lambda x, y: y - x}[mn]
        if mn == "or" and ops[1] == ops[2]:
            st[d] = a
            return
        r = apply(f, a, b)
        if mn in ("and", "andc"):
            for v, other in ((a, b), (b, a)):
                if v.p and other.c and not other.u:
                    for k in other.c:
                        mask(v, (~k & FULL) if mn == "andc" and v is a else k)
            st[d] = V(r.c, r.u, a.p | (b.p if mn == "and" else frozenset()))
        else:
            st[d] = r
    elif (mn in ROTATE or mn == "rlwinm") and d is not None:
        v = get(1)
        read(v)
        sh, m = ROTATE[mn](num(2)) if mn in ROTATE else (num(2), mb_me(num(3), num(4)))
        mask(v, rotl(m, (32 - sh) & 31))
        r = apply(lambda a: rotl(a, sh) & m, v)
        st[d] = V(r.c, r.u, v.p if sh == 0 else frozenset(), v.z if sh == 0 else frozenset())
    elif mn == "rlwimi" and d is not None:
        a, b = get(0), get(1)
        read(b)
        sh, m = num(2), mb_me(num(3), num(4))
        st[d] = apply(lambda x, y: (x & ~m) | (rotl(y, sh) & m), a, b)
    elif mn == "cntlzw" and d is not None:
        v = get(1)
        read(v)
        st[d] = V(u=True, z=v.p)
    elif mn in ("cmplwi", "cmpwi"):
        v = get(len(ops) - 2)
        read(v)
        if mn == "cmplwi" and v.z and out is not None:
            for k in v.z:
                out.bounds[k].add(num(len(ops) - 1))
    elif mn == "stw" and len(ops) == 2 and ops[1].endswith("(r1)"):
        slots[ops[1]] = get(0)
    elif mn == "lwz" and d is not None and len(ops) == 2 and ops[1].endswith("(r1)"):
        st[d] = slots.get(ops[1], UNKNOWN)
    else:
        if out is not None:
            for t in paltwin.REG_TOKEN.findall(ins.ops):
                r = int(t[1:])
                if paltwin.reads_reg(ins, t):
                    out.reads.update(st.get(r, UNKNOWN).p)
        for t in paltwin.writes_of(ins):
            st[int(t[1:])] = UNKNOWN


def summarize(fn):
    """The constant propagation over one function (joined at the block heads only), then one pass that records calls, masks and reads."""
    succ, _ = paltwin.cfg_of(fn)
    n = len(fn.ins)
    s = Summary()
    if not n:
        return s
    preds = [0] * n
    head = [False] * n
    head[0] = True
    for i in range(n):
        for j in succ[i]:
            preds[j] += 1
        if succ[i] != ([i + 1] if i + 1 < n else []):
            for j in succ[i]:
                head[j] = True
            if i + 1 < n:
                head[i + 1] = True
    for i in range(n):
        if preds[i] > 1:
            head[i] = True
    state = {0: ({r: V(u=True, p=frozenset([r])) for r in ARGS}, {})}
    work, queued, budget = [0], {0}, 30 * sum(head) + 300

    def run(i, out):
        st, slots = dict(state[i][0]), dict(state[i][1])
        while True:
            step(fn.ins[i], st, slots, out)
            nxt = succ[i]
            if len(nxt) == 1 and not head[nxt[0]]:
                i = nxt[0]
                continue
            return st, slots, nxt

    def merge(old, new):
        changed = False
        out = dict(old)
        for k, v in new.items():
            o = old.get(k)
            j = v.join(UNKNOWN) if o is None else o.join(v)
            if o is None or j != o:
                out[k] = j
                changed = True
        for k in old.keys() - new.keys():
            j = old[k].join(UNKNOWN)
            if j != old[k]:
                out[k] = j
                changed = True
        return out, changed

    while work and budget:
        budget -= 1
        i = work.pop()
        queued.discard(i)
        st, slots, nxt = run(i, None)
        for j in nxt:
            if j not in state:
                state[j] = (st, slots)
                changed = True
            else:
                regs, c1 = merge(state[j][0], st)
                sl, c2 = merge(state[j][1], slots)
                changed = c1 or c2
                if changed:
                    state[j] = (regs, sl)
            if changed and j not in queued:
                work.append(j)
                queued.add(j)
    for i in sorted(state):
        run(i, s)
    return s


def load_functions(root, version):
    """{module: {name: paltwin.Func}} of the live split objects of build/<version>/config.json. paltwin.Version reads the same objects one
    objdump process each (5,000 processes for one version); here one process reads a few hundred."""
    cfg = json.loads((root / "build" / version / "config.json").read_text())
    objdump = root / "build" / "binutils" / "powerpc-eabi-objdump"
    if not objdump.exists():
        objdump = ROOT / "build" / "binutils" / "powerpc-eabi-objdump"
    out = {}
    for module, units in [("main", cfg["units"])] + [(m["name"], m["units"]) for m in cfg["modules"]]:
        paths = sorted({str(root / u["object"]) for u in units if u["code_size"]})
        missing = [p for p in paths if not Path(p).exists()]
        if missing:
            raise RuntimeError("%s %s: %d split objects of config.json are missing (%s): split the version again" % (version, module, len(missing), missing[0]))
        funcs, cur, path = {}, None, ""
        for k in range(0, len(paths), 200):
            text = subprocess.run([str(objdump), "-dr", "--no-show-raw-insn", "-Mgekko", *paths[k:k + 200]], capture_output=True, text=True, check=True).stdout
            for line in text.splitlines():
                m = re.match(r"^(\S.*):\s+file format ", line)
                if m:
                    path, cur = m[1], None
                    continue
                m = re.match(r"^[0-9a-f]{8} <([^>]+)>:$", line)
                if m:
                    cur = paltwin.Func(m[1], [], path, int(line[:8], 16))
                    funcs.setdefault(m[1], cur)
                    continue
                if cur is None:
                    continue
                m = re.match(r"^\s+([0-9a-f]+):\s+(R_\w+)\s+(\S+)$", line)
                if m:
                    if cur.ins:
                        sym, add = paltwin.parse_reloc(m[3])
                        cur.ins[-1].reloc = (m[2], sym, add)
                    continue
                m = re.match(r"^\s+[0-9a-f]+:\t(.*\S)\s*$", line)
                if m:
                    cur.ins.append(paltwin.Ins(re.sub(r"\s+", " ", m[1])))
        out[module] = funcs
    return out


def twins(region, usa):
    """{region name: USA name} of one module. paltwin.pairing() answers the same question with its own evidence, but compares every orphan
    with every orphan (the DOL: 15 minutes); here: (1) one name in both with an opcode ratio >= 0.8 (PAL reuses USA names at other addresses:
    below that the name is no pair), (2) among the rest, identical opcode sequences, in name order when several are alike, (3) mutual best
    matches of ratio >= 0.9, the length and opcode-count bounds pruning the comparison."""
    um = {n: tuple(i.mnem for i in f.ins) for n, f in usa.items()}
    rm = {n: tuple(i.mnem for i in f.ins) for n, f in region.items()}
    pairs = {}
    for n in um.keys() & rm.keys():
        if um[n] == rm[n] or difflib.SequenceMatcher(None, um[n], rm[n], autojunk=False).ratio() >= 0.8:
            pairs[n] = n
    left_r = sorted(set(rm) - set(pairs))
    left_u = set(um) - set(pairs.values())
    alike = defaultdict(lambda: ([], []))
    for n in sorted(left_u):
        alike[um[n]][0].append(n)
    for n in left_r:
        alike[rm[n]][1].append(n)
    for seq, (us, rs) in alike.items():
        if us and len(us) == len(rs):
            pairs.update(zip(rs, us))
    left_r = [n for n in left_r if n not in pairs and len(rm[n]) >= 8]
    left_u = sorted(n for n in left_u - set(pairs.values()) if len(um[n]) >= 8)
    counts = {("u", n): Counter(um[n]) for n in left_u}
    counts.update({("r", n): Counter(rm[n]) for n in left_r})
    best_r, best_u = {}, {}
    for r in left_r:
        for u in left_u:
            a, b = um[u], rm[r]
            total = len(a) + len(b)
            if 2 * min(len(a), len(b)) < 0.9 * total or 2 * sum((counts["u", u] & counts["r", r]).values()) < 0.9 * total:
                continue
            q = difflib.SequenceMatcher(None, a, b, autojunk=False).ratio()
            if q >= 0.9:
                if q > best_r.get(r, (0, ""))[0]:
                    best_r[r] = (q, u)
                if q > best_u.get(u, (0, ""))[0]:
                    best_u[u] = (q, r)
    pairs.update({r: u for r, (_q, u) in best_r.items() if best_u[u][1] == r})
    return pairs


def bit_word(v):
    return v >= 0x10000 and bin(v).count("1") <= 8 and v != 0x43300000        # the int -> double bias MWCC keeps in a register


def same_code(a, b):
    """True when two twins hold the same instructions (branch targets and the names of the relocated symbols apart): their constants are
    the same, so only the other pairs are analysed."""
    if len(a.ins) != len(b.ins):
        return False
    for x, y in zip(a.ins, b.ins):
        if x.mnem != y.mnem or (x.reloc is None) != (y.reloc is None) or (x.reloc and x.reloc[0] != y.reloc[0]):
            return False
        if x.ops != y.ops and not paltwin.BRANCH.match(x.mnem) and x.mnem not in paltwin.CALLS:
            return False
    return True


ARG_BITS = sum(1 << r for r in ARGS)
CONSTANT_OPS = ("li", "lis", "addi", "addis", "subi", "subis", "ori", "oris", "xori", "xoris", "rlwimi")
TEST_OPS = ("rlwinm", "clrlwi", "clrrwi", "slwi", "srwi", "rotlwi", "andi", "andis", "cmplwi", "cntlzw")


def operands(fn, mnems):
    """The multiset of (mnemonic, literal operands) of some instructions of a function, registers and relocated instructions apart: two
    twins with equal multisets make the same constants (CONSTANT_OPS) or test the same bits (TEST_OPS), so the dataflow is not run."""
    return Counter((i.mnem.rstrip("."), tuple(o for o in i.ops.split(",") if o[:1] != "r" and not o.startswith("cr")))
                   for i in fn.ins if i.reloc is None and i.mnem.rstrip(".") in mnems)


class Retail:
    """The two versions of every function, the twin map, and on demand the constants at the calls. Reading the split objects (one objdump
    pass per version) and pairing them takes minutes: the result is kept in .fzgx/portable/flagbits_cache/ until a config.json, a
    symbols.txt, paltwin.py or the reading code here changes."""

    FIELDS = ("funcs_u", "funcs_r", "twin")

    def __init__(self, root, version, usa=USA, cache=True):
        self.root, self.version = Path(root).resolve(), version
        path = ROOT / ".fzgx" / "portable" / "flagbits_cache" / ("%s-%s.pickle" % (version, self._stamp(usa)))
        if cache and path.exists():
            self.__dict__.update(pickle.loads(path.read_bytes()))
        else:
            self._read(usa)
            if cache:
                path.parent.mkdir(parents=True, exist_ok=True)
                tmp = path.with_suffix(".%d" % os.getpid())
                tmp.write_bytes(pickle.dumps({k: getattr(self, k) for k in self.FIELDS}, protocol=4))
                tmp.replace(path)
        # one name in both, too unlike for twins() (a function the other version rewrote: JP's fn_4_467C) and claimed by no other pair:
        # twins when they call mostly the same functions
        for n in sorted(self.funcs_u.keys() & self.funcs_r.keys()):
            if n not in self.twin and n not in set(self.twin.values()):
                a, b = ({i.reloc[1] for i in f.ins if i.mnem == "bl" and i.reloc} for f in (self.funcs_u[n], self.funcs_r[n]))
                b = {self.twin.get(x, x) for x in b}
                if len(a) >= 3 and 5 * len(a & b) >= 3 * len(a | b):
                    self.twin[n] = n
        self.inverse = {u: r for r, u in self.twin.items()}
        self.changed = {r: u for r, u in self.twin.items() if not same_code(self.funcs_u[u], self.funcs_r[r])}
        self._sum, self._used = {}, {}

    def _stamp(self, usa):
        h = hashlib.sha1(str(self.root).encode())
        for v in (usa, self.version):
            for p in [self.root / "build" / v / "config.json", *sorted((self.root / "config" / v).rglob("symbols.txt"))]:
                h.update(("%s %d %d;" % (p, p.stat().st_mtime_ns, p.stat().st_size)).encode())
        h.update(Path(paltwin.__file__).read_bytes())
        src = Path(__file__).read_text()
        h.update(src[src.index("def load_functions("):src.index("def bit_word(")].encode())
        return h.hexdigest()[:16]

    def _read(self, usa):
        version = self.version
        t0 = time.time()
        region, base = load_functions(self.root, version), load_functions(self.root, usa)
        print("flagbits_audit: %s: split objects read, %.0f s" % (version, time.time() - t0), file=sys.stderr, flush=True)
        self.twin, self.funcs_u, self.funcs_r = {}, {}, {}       # region name -> USA name; name -> Func
        for m in base:
            for n, f in base[m].items():
                self.funcs_u.setdefault(n, f)
        for m in region:
            for n, f in region[m].items():
                self.funcs_r.setdefault(n, f)
        for m in base:
            if m not in region:
                continue
            t0 = time.time()
            for r, u in twins(region[m], base[m]).items():
                if self.funcs_r.get(r) is region[m][r] and self.funcs_u.get(u) is base[m][u]:
                    self.twin.setdefault(r, u)
            print("flagbits_audit: %s %s: paired, %.0f s" % (version, m, time.time() - t0), file=sys.stderr, flush=True)

    def summary(self, side, name):
        key = (side, name)
        if key not in self._sum:
            self._sum[key] = summarize((self.funcs_u if side == "u" else self.funcs_r)[name])
        return self._sum[key]

    def used(self, name):
        """The parameter registers the USA function reads before it writes them (passthroughs to a callee that reads them included):
        liveness at the entry, a bit per register."""
        if name in self._used:
            return self._used[name]
        fn = self.funcs_u.get(name)
        if fn is None:
            return None
        self._used[name] = frozenset()          # a recursive call adds nothing
        succ, _ = paltwin.cfg_of(fn)
        n = len(fn.ins)
        use, kill = [0] * n, [0] * n
        for i, ins in enumerate(fn.ins):
            callee = ins.reloc[1] if ins.reloc else None
            if ins.mnem in paltwin.CALLS or ins.mnem.endswith("lrl") or ins.mnem.endswith("ctrl"):
                if callee and NOCLOBBER.match(callee):
                    continue
                for r in (self.used(callee) or ()) if callee else ():
                    use[i] |= 1 << r
                kill[i] = sum(1 << r for r in range(3, 13))
                continue
            for t in paltwin.REG_TOKEN.findall(ins.ops):
                if paltwin.reads_reg(ins, t):
                    use[i] |= 1 << int(t[1:])
            for t in paltwin.writes_of(ins):
                kill[i] |= 1 << int(t[1:])
        live = [0] * n
        changed = True
        while changed:
            changed = False
            for i in range(n - 1, -1, -1):
                out = 0
                for j in succ[i]:
                    out |= live[j]
                new = use[i] | (out & ~kill[i])
                if new != live[i]:
                    live[i] = new
                    changed = True
        entry = live[0] & ARG_BITS if n else 0
        self._used[name] = frozenset(r for r in ARGS if entry >> r & 1)
        return self._used[name]

    def usa_name(self, region_name):
        return self.twin.get(region_name, region_name)

    def constants(self, side, fn, only=None):
        """{(USA callee, reg): (set of constants, any unknown)} of the calls of one function, for every argument register; `only` a set
        of USA callees."""
        out = {}
        for callee, regs in self.summary(side, fn).calls:
            name = self.usa_name(callee) if side == "r" else callee
            if only is not None and name not in only:
                continue
            for r, v in regs.items():
                c, u = out.get((name, r), (frozenset(), False))
                out[(name, r)] = (c | (v.c or frozenset()), u or v.u)
        return out

    def differences(self):
        """{(USA callee, reg): [(USA caller, region caller, U, R)]} for the twin callers whose constant sets differ."""
        out = defaultdict(list)
        for r, u in sorted(self.changed.items()):
            if operands(self.funcs_u[u], CONSTANT_OPS) == operands(self.funcs_r[r], CONSTANT_OPS):
                continue
            a = self.constants("u", u)
            b = self.constants("r", r)
            for key in sorted(set(a) & set(b)):
                if a[key][0] != b[key][0] and key[1] in (self.used(key[0]) or ()):
                    out[key].append((u, r, a[key][0], b[key][0]))
        return out

    def interface(self, callee, reg):
        """(USA (masks, bounds), region (masks, bounds)) of one parameter; None when there is no twin."""
        r = self.inverse.get(callee)
        if r is None:
            return None
        return tuple((sorted(s.masks.get(reg, ())), sorted(s.bounds.get(reg, ()))) for s in (self.summary("u", callee), self.summary("r", r)))

    def flag_arguments(self, all_args=False):
        """{(callee, reg): {"why": [...], "differs": [...]}}: the arguments whose host callers are checked."""
        diffs = self.differences()
        out = {}
        for r, u in sorted(self.changed.items()):
            if self.inverse.get(u) != r or operands(self.funcs_u[u], TEST_OPS) == operands(self.funcs_r[r], TEST_OPS):
                continue
            for reg in ARGS:
                if reg not in self.used(u):
                    continue          # not a parameter the function reads: a register the flow approximation left tagged
                (mu, bu), (mr, br) = self.interface(u, reg)
                why = []
                if bu != br:
                    why.append("switch on cntlzw: bound %s -> %s" % (bu, br))
                elif mu != mr and (set(mu) ^ set(mr)) - {0xFF, 0xFFFF, 0x80000000, 0x7FFFFFFF}:
                    why.append("masks %s -> %s" % (["0x%X" % x for x in mu], ["0x%X" % x for x in mr]))
                if why:
                    out[(u, reg)] = {"why": why, "differs": diffs.get((u, reg), [])}
        for key, rows in diffs.items():
            words = sorted({x for _u, _r, a, b in rows for x in a ^ b if bit_word(x)})
            if words or all_args:
                e = out.setdefault(key, {"why": [], "differs": rows})
                e["why"].append("twin callers pass other %s: %s" % ("words" if words else "constants", ", ".join("0x%X" % x for x in words[:8])))
        return out


# ---------------------------------------------------------------------------------------------------------------- the host side

TOKEN = usalabel_audit.TOKEN
MARKER = usalabel_audit.MARKER


def functions_of(pre):
    """[(file, name, [(token, line)])] of the function bodies of a preprocessed text."""
    out, stmt, body = [], [], None
    depth, cur, line = 0, "", 1
    name = None
    for raw in pre.splitlines():
        m = MARKER.match(raw)
        if m:
            line, cur = int(m[1]), m[2]
            continue
        for t in TOKEN.findall(raw):
            if body is None:
                if t == "{":
                    if depth == 0:
                        toks = [x for x in stmt]
                        if "(" in toks and "=" not in toks and toks[0] not in ("struct", "union", "enum", "typedef"):
                            # the declarator's name: the token before the first `(` that is not `__attribute__`'s or `__declspec`'s
                            name = None
                            for i, x in enumerate(toks):
                                if x == "(" and i and re.match(r"[A-Za-z_]\w*$", toks[i - 1]) and toks[i - 1] not in ("__attribute__", "__declspec", "__aligned__"):
                                    name = toks[i - 1]
                                    break
                            if name:
                                body = []
                                out.append((cur, name, body))
                                stmt = []
                                depth = 1
                                continue
                    depth += 1
                elif t == "}":
                    depth -= 1
                    if depth == 0:
                        stmt = []
                        continue
                if depth == 0:
                    if t == ";":
                        stmt = []
                    else:
                        stmt.append(t)
            else:
                if t == "{":
                    depth += 1
                elif t == "}":
                    depth -= 1
                    if depth == 0:
                        body = None
                        continue
                body.append((t, line))
        line += 1
    return out


def split_args(toks, i):
    """toks[i] is the `(` of a call: -> ([argument token lists], index after `)`)."""
    args, cur, depth, j = [], [], 0, i
    while j < len(toks):
        t = toks[j][0]
        if t in ("(", "[", "{"):
            depth += 1
            if depth == 1:
                j += 1
                continue
        elif t in (")", "]", "}"):
            depth -= 1
            if depth == 0:
                args.append(cur)
                return args, j + 1
        if t == "," and depth == 1:
            args.append(cur)
            cur = []
        else:
            cur.append(t)
        j += 1
    return args, j


_NUM = re.compile(r"^(0[xX][0-9A-Fa-f]+|\d+)[uUlL]*$")
_TYPE_WORDS = {"unsigned", "signed", "int", "long", "short", "char", "u8", "u16", "u32", "u64", "s8", "s16", "s32", "s64", "BOOL", "size_t",
               "uint32_t", "int32_t", "uint16_t", "uint8_t", "const", "volatile"}
_BIN = {"|": (1, lambda a, b: a | b), "^": (2, lambda a, b: a ^ b), "&": (3, lambda a, b: a & b), "<<": (4, lambda a, b: a << (b & 63)),
        ">>": (4, lambda a, b: a >> (b & 63)), "+": (5, lambda a, b: a + b), "-": (5, lambda a, b: a - b), "*": (6, lambda a, b: a * b)}


def join_shifts(toks):
    out = []
    for t in toks:
        if out and t in ("<", ">") and out[-1] == t:
            out[-1] = t + t
        else:
            out.append(t)
    return out


def strip_casts(toks):
    out, i = [], 0
    while i < len(toks):
        if toks[i] == "(":
            j = i + 1
            while j < len(toks) and toks[j] in _TYPE_WORDS:
                j += 1
            if j > i + 1 and j < len(toks) and toks[j] == ")":
                i = j + 1
                continue
        out.append(toks[i])
        i += 1
    return out


class Unresolved(Exception):
    pass


def evaluate(toks, names):
    """The set of values of an expression: literals, parentheses, casts, unary - and ~, binary arithmetic, `?:`, and identifiers through
    `names(ident) -> set`. Raises Unresolved for anything else (a call, a member, an index)."""
    toks = strip_casts(join_shifts(toks))
    pos = 0

    def peek():
        return toks[pos] if pos < len(toks) else None

    def take():
        nonlocal pos
        pos += 1
        return toks[pos - 1]

    def primary():
        t = take() if peek() is not None else None
        if t is None:
            raise Unresolved
        m = _NUM.match(t)
        if m:
            s = m[1]
            return {int(s, 16) if s[:2] in ("0x", "0X") else int(s, 8) if s.startswith("0") and len(s) > 1 else int(s)}
        if t == "(":
            v = ternary()
            if peek() != ")":
                raise Unresolved
            take()
            return v
        if t == "-":
            return {(-x) & FULL for x in primary()}
        if t == "~":
            return {(~x) & FULL for x in primary()}
        if re.match(r"[A-Za-z_]\w*$", t) and peek() not in ("(", "[", ".", "->"):
            return names(t)
        raise Unresolved

    def binary(level):
        v = primary()
        while peek() in _BIN and _BIN[peek()][0] >= level:
            prec, f = _BIN[take()]
            w = binary(prec + 1)
            v = {f(a, b) & FULL for a in v for b in w}
            if len(v) > CAP:
                raise Unresolved
        return v

    def ternary():
        nonlocal pos
        start = pos
        depth = 0
        while pos < len(toks):             # is there a `?` at this depth?
            t = toks[pos]
            if t == "(":
                depth += 1
            elif t == ")":
                if depth == 0:
                    break
                depth -= 1
            elif t == "?" and depth == 0:
                pos += 1
                a = ternary()
                if peek() != ":":
                    raise Unresolved
                take()
                return a | ternary()
            elif t == ":" and depth == 0:
                break
            pos += 1
        pos = start
        return binary(1)

    v = ternary()
    if pos != len(toks):
        raise Unresolved
    return v


def block_paths(toks):
    """For each token, the tuple of the `{` positions that enclose it."""
    path, out = (), []
    for i, t in enumerate(toks):
        if t == "}" and path:
            path = path[:-1]
        out.append(path)
        if t == "{":
            path = path + (i,)
    return out


def dominating(toks, paths, i, at):
    """True when the plain assignment to the name at token i runs on every path to token `at`: it starts a statement (no `if (..)`, `else`
    or `case:` before it) of a block that also holds `at`."""
    if i >= at or paths[at][:len(paths[i])] != paths[i]:
        return False
    prev = toks[i - 1] if i else ";"
    return prev in (";", "{", "}", "*") or (re.match(r"[A-Za-z_]\w*$", prev) is not None and prev not in ("else", "do", "return"))


def variable_values(body, name, seen, at=None):
    """(set of values, unknown) a scalar `name` can hold at token `at` of a function body (None: anywhere): the `name = e` (and
    initialiser) from the last one that dominates `at` (all of them when none does), with every later `name |= e` OR'd on or not
    (otherwise path-insensitive: a superset)."""
    toks = [t for t, _l in body]
    bases, ors, unknown = set(), [], False
    seen = seen | {name}
    first = 0
    if at is not None:
        paths = block_paths(toks)
        for i in range(at - 1, -1, -1):
            if toks[i] == name and i + 2 < len(toks) and toks[i + 1] == "=" and toks[i + 2] != "=" and dominating(toks, paths, i, at):
                first = i
                break

    def names(other):
        if other in seen:
            return set()
        vals, unk = variable_values(body, other, seen, at)
        if unk or not vals:
            raise Unresolved
        return vals

    for i in range(first, len(toks) if at is None or not first else at):
        t = toks[i]
        if t != name or i + 1 >= len(toks) or (i and toks[i - 1] in (".", "->")):
            continue
        a, b = toks[i + 1], toks[i + 2] if i + 2 < len(toks) else None
        if a == "=" and b != "=":
            op, k = "=", i + 2
        elif a in ("|", "&", "^", "+", "-") and b == "=":
            op, k = a, i + 3
        elif (a in ("+", "-") and b == a) or (i and toks[i - 1] == "&" and i > 1 and toks[i - 2] in ("(", ",", "=")):
            unknown = True
            continue
        else:
            continue
        rhs, depth = [], 0
        while k < len(toks):
            x = toks[k]
            if x in ("(", "["):
                depth += 1
            elif x in (")", "]"):
                if depth == 0:
                    break
                depth -= 1
            elif x in (";", ",") and depth == 0:
                break
            rhs.append(x)
            k += 1
        try:
            vals = evaluate(rhs, names)
        except Unresolved:
            unknown = True
            continue
        if op == "=":
            bases |= vals
        elif op == "|":
            ors.append(vals)
        else:
            unknown = True
    if not bases:
        return set(), True              # a parameter or a member: nothing assigned here
    words = set(bases)
    for vals in ors:
        words |= {w | v for w in words for v in vals}
        if len(words) > CAP:
            return set(), True
    return words, unknown


def host_calls(body, targets):
    """{(callee, reg): (values, unresolved, line, [argument texts])} for the calls of `targets` ({callee: {reg}}) in one function body."""
    out = {}
    for i, (t, line) in enumerate(body):
        if t not in targets or i + 1 >= len(body) or body[i + 1][0] != "(" or (i and body[i - 1][0] in (".", "->")):
            continue
        args, _ = split_args(body, i + 1)
        for reg in targets[t]:
            k = reg - 3                # every argument of the callees this audit meets is an integer word: register = position
            if k >= len(args):
                continue

            def names(ident):
                vals, unk = variable_values(body, ident, frozenset(), i)
                if unk or not vals:
                    raise Unresolved
                return vals

            vals, unresolved = set(), False
            try:
                vals = evaluate(args[k], names)
            except Unresolved:
                unresolved = True
                ident = strip_casts(args[k])
                if len(ident) == 1 and re.match(r"[A-Za-z_]", ident[0]):
                    vals, _u = variable_values(body, ident[0], frozenset(), i)
            old = out.get((t, reg), (set(), False, line, []))
            out[(t, reg)] = (old[0] | vals, old[1] or unresolved, old[2], old[3] + [" ".join(args[k])])
    return out


def judge(host, unresolved, usa, region, paired):
    """(rank, text) of one host (function, callee, argument) against the constants of the retail twins; None when nothing is wrong."""
    def hx(s):
        return "{%s}" % ", ".join("0x%X" % x for x in sorted(s))

    if not paired:
        return "low", "no retail region twin of this function calls the callee: host passes %s, not compared" % (hx(host) if host else "an unresolved value")
    if usa == region:
        return None
    foreign = host - region
    if foreign & (usa - region):
        return "high", "host passes %s: USA's word %s; retail region passes %s (USA %s)%s" % (
            hx(host), hx(foreign & (usa - region)), hx(region), hx(usa), ", and a value that is not resolved" if unresolved else "")
    if foreign:
        return "med", "host passes %s: %s is in neither retail twin's set; retail region passes %s, USA %s" % (hx(host), hx(foreign), hx(region), hx(usa))
    if unresolved:
        return "med", "argument not resolved while retail differs (USA %s, region %s); resolved part %s" % (hx(usa), hx(region), hx(host))
    missing = region - host
    if missing & (region - usa):
        return "low", "host passes %s, never the region word %s (region %s, USA %s)" % (hx(host), hx(missing), hx(region), hx(usa))
    return None


def compile_set(version):
    """(files, owners, fragments) of the region's build as the port links it. `files` {path: "region" (version_manifest's files and
    arm_files: compiled with the version's defines) or "usa" (the other USA sources: compiled with USA's, linked as weak members)};
    `owners` {symbol: files of the units that list it for the version}; `fragments` the regional copies among them."""
    versions, units, frags = version_manifest.load()
    manifest, _problems = version_manifest.build(versions, units, frags)
    entry = manifest["versions"][version]
    files = {"src/" + f["file"]: "region" for f in entry["files"] + entry["arm_files"] if f["file"].endswith(".c")}
    per_tu = Counter(u["tu"] for u in units if u.get("tu"))
    owners, fragments = defaultdict(set), set()
    for u, fragment in version_manifest.selected(version, versions, units, frags):
        f = "src/" + version_manifest.compile_file(u, Counter({u["tu"]: 1}) if fragment and u.get("tu") else per_tu)[0]
        if fragment:
            fragments.add(f)
        for symbol in u.get("symbols", []):
            owners[symbol].add(f)
    arms = {"src/" + f["file"] for f in entry["arm_files"]}
    for u in units:
        if not u.get("asm"):
            f = "src/" + (u.get("tu") or u["source"])
            if f.endswith(".c"):
                files.setdefault(f, "usa")
    return files, owners, fragments, arms


def read_source(tree, rel, rev):
    if rev is None:
        p = tree / rel
        return p.read_text(errors="replace") if p.exists() else None
    r = subprocess.run(["git", "-C", str(tree), "show", "%s:%s" % (rev, rel)], capture_output=True, text=True, errors="replace")
    return r.stdout if r.returncode == 0 else None


def flags_tree(version):
    """The tree whose .fzgx/portable/port_include/<version> the host flags take."""
    for t in (ROOT, (ROOT / "orig").resolve().parent):
        if (t / ".fzgx" / "portable" / "port_include" / version).is_dir():
            return t
    return ROOT


class Host:
    """The host view of the region's build: which file the link takes each function from (the port's game_archive.py rule: among the
    version's own objects the unit that lists the symbol, else a regional fragment, else any file but an arm file; a USA member only when
    no file of the version defines it) and the preprocessed bodies."""

    def __init__(self, version, rev=None, jobs=2):
        self.version, self.rev, self.jobs = version, rev, jobs
        self.files, self.owners, self.fragments, self.arms = compile_set(version)
        tree = flags_tree(version)
        flags = usalabel_audit.host_flags(tree, version)
        if flags is None:
            raise RuntimeError("no port_include for %s (run tools/portable/gccone.sh once)" % version)
        # the flags of usalabel name the tree they come from; the sources and headers are this tree's
        self.flags = [f.replace(str(tree / "include"), str(ROOT / "include")) for f in flags]
        self.usa_flags = [f.replace("VERSION_" + version, "VERSION_" + USA).replace("BUILD_VERSION=%d" % version_manifest.versions_of_configure().index(version),
                                                                                    "BUILD_VERSION=0") for f in self.flags]
        self.cache, self.texts, self.macros = {}, {}, None

    def text(self, rel):
        if rel not in self.texts:
            self.texts[rel] = read_source(ROOT, rel, self.rev)
        return self.texts[rel]

    def functions(self, rel, kind=None):
        """[(name, body)] of the function bodies `rel` itself holds, compiled as the region's build compiles it (`kind` "usa": USA)."""
        kind = kind or self.files[rel]
        if (rel, kind) not in self.cache:
            text = self.text(rel)
            if text is None:
                self.cache[rel, kind] = []
            else:
                pre = usalabel_audit.preprocess(ROOT, self.version if kind == "region" else USA, path=ROOT / rel,
                                                text=None if self.rev is None else text, flags=self.flags if kind == "region" else self.usa_flags)
                main = str(ROOT / rel) if self.rev is None else "<stdin>"
                self.cache[rel, kind] = [(n, b) for f, n, b in functions_of(pre) if f == main]
        return self.cache[rel, kind]

    def naming(self, names):
        """The sources whose text (or an included project header's macro) names one of `names`."""
        rx = re.compile(r"\b(?:%s)\b" % "|".join(sorted(map(re.escape, names))))
        if self.macros is None:
            self.macros = {p.name: "\n".join(ln for ln in p.read_text(errors="replace").splitlines() if ln.lstrip().startswith("#") or ln.rstrip().endswith("\\"))
                           for p in (ROOT / "include").rglob("*.h")}
        macro_headers = {name for name, lines in self.macros.items() if rx.search(lines)}
        return [rel for rel in sorted(self.files) if (t := self.text(rel)) is not None and (rx.search(t) or any(h in t for h in macro_headers))]

    def parse(self, rels):
        with ThreadPoolExecutor(self.jobs) as pool:
            list(pool.map(self.functions, rels))

    def linked(self, name):
        """The file the region's link takes `name` from, or None."""
        definition = re.compile(r"\b%s\s*\([^;{}()]*(?:\([^()]*\)[^;{}()]*)*\)\s*\{" % re.escape(name))     # the text of a definition
        found = [rel for rel in sorted(self.files) if (t := self.text(rel)) is not None and name in t and definition.search(t)
                 and any(n == name for n, _b in self.functions(rel))]
        ours = [r for r in found if self.files[r] == "region"]
        keep = ([r for r in ours if r in self.owners.get(name, ())] or [r for r in ours if r in self.fragments]
                or [r for r in ours if r not in self.arms] or ours or found)
        return min(keep, key=lambda r: r.replace("/", "__")) if keep else None


def callee_body(host, callee):
    """Which body of `callee` the region's link runs: "regional" (compiled for the region, another text than USA's), "usa", "none"."""
    rel = host.linked(callee)
    if rel is None:
        return "none"
    if host.files[rel] == "usa":
        return "usa"
    if rel in host.fragments:
        return "regional"
    ours = next(b for n, b in host.functions(rel) if n == callee)
    usa = next((b for n, b in host.functions(rel, "usa") if n == callee), None)
    return "usa" if usa is not None and [t for t, _l in usa] == [t for t, _l in ours] else "regional"


def audit_version(version, root, rev=None, jobs=2, all_args=False, only=None, retail=None):
    """(rows, callees) of one region version."""
    retail = retail or Retail(root, version)
    flagged = retail.flag_arguments(all_args)
    targets = defaultdict(set)
    for callee, reg in flagged:
        if flagged[(callee, reg)]["differs"]:
            targets[callee].add(reg)       # other bits tested but every twin caller passes the same words: nothing to compare
    host = Host(version, rev, jobs)
    files = host.naming(set(targets)) if targets else []
    host.parse(files)
    rows, linked = [], {}
    for rel in files:
        if only and rel not in only:
            continue
        for fn, body in host.functions(rel):
            for (callee, reg), (vals, unresolved, line, texts) in sorted(host_calls(body, targets).items()):
                rn = retail.inverse.get(fn) if fn in retail.funcs_u else fn if fn in retail.funcs_r else None
                by_name = rn is None and fn in retail.funcs_r and fn not in retail.twin      # the region's function of that name is paired with nothing
                if by_name:
                    rn = fn
                a = retail.constants("u", fn, {callee}).get((callee, reg)) if fn in retail.funcs_u else None
                b = retail.constants("r", rn, {callee}).get((callee, reg)) if rn in retail.funcs_r else None
                if a is None and b is None and rn in retail.funcs_r:
                    continue              # neither retail twin passes anything here
                verdict = judge(vals, unresolved, a[0] if a else frozenset(), b[0] if b else frozenset(), b is not None)
                if verdict is None and ((a and a[1]) or (b and b[1])):
                    verdict = ("med", "retail argument not resolved at some call (USA %s, region %s): read the asm" % (
                        "unresolved" if a and a[1] else "resolved", "unresolved" if b and b[1] else "resolved"))
                if verdict is None:
                    continue
                if fn not in linked:
                    linked[fn] = host.linked(fn)
                rank, why = verdict
                if by_name:
                    rank, why = ("med" if rank == "high" else rank), "twin by name only (the two functions are too unlike to pair): " + why
                if linked[fn] != rel:
                    # not the copy the link runs (weak member or another file owns the symbol): the text is stale, the game is not affected
                    rank, why = "low", "copy not linked (%s is): %s" % (linked[fn], why)
                rows.append({"version": version, "file": rel, "line": line, "fn": fn, "region_fn": rn or "", "callee": callee, "arg": reg - 3,
                             "rank": rank, "why": why, "args": texts, "host": sorted(vals), "usa": sorted(a[0]) if a else [],
                             "region": sorted(b[0]) if b else [], "linked": linked[fn]})
    bodies = {c: callee_body(host, c) for c in {r["callee"] for r in rows}}
    for r in rows:
        r["callee_body"] = bodies[r["callee"]]
    callees = [{"version": version, "callee": c, "arg": reg - 3, "region_name": retail.inverse.get(c, ""), "why": e["why"],
                "callers_differ": [{"usa": u, "region": r, "usa_const": sorted(a), "region_const": sorted(b)} for u, r, a, b in e["differs"]]}
               for (c, reg), e in sorted(flagged.items())]
    return rows, callees


def load_triage():
    if not TRIAGE.exists():
        return []
    return json.loads(TRIAGE.read_text())


def apply_triage(rows, triage):
    for r in rows:
        for t in triage:
            if all(t.get(k) == r[k] for k in ("version", "file", "fn", "callee", "arg")) and t.get("rank", r["rank"]) == r["rank"]:
                r["triaged"] = t["why"]


def default_root(version):
    for r in (ROOT, (ROOT / "orig").resolve().parent):
        if (r / "build" / version / "config.json").exists() and (r / "build" / USA / "config.json").exists():
            return r
    return None


def self_test(root):
    failures = []

    def check(name, got, want):
        if got != want:
            failures.append("%s: got %r, want %r" % (name, got, want))

    def func(lines):
        ins = []
        for ln in lines:
            text, _, sym = ln.partition(" ; ")
            i = paltwin.Ins(text)
            if sym:
                i.reloc = ("R_PPC_REL24", sym, 0)
            ins.append(i)
        return paltwin.Func("f", ins, "x.o", 0)

    s = summarize(func(["mr r31,r3", "lis r3,9216", "bl 0 ; g", "lis r3,9248", "bl 0 ; g", "clrlwi. r0,r31,31",
                        "lis r30,10240", "oris r30,r30,8", "mr r3,r30", "bl 0 ; g", "cntlzw r4,r31", "clrlwi r0,r4,24", "cmplwi r0,15", "blr"]))
    check("constants at the calls", [sorted(regs[3].c) for _c, regs in s.calls], [[0x24000000], [0x24200000], [0x28080000]])
    check("mask of the parameter", sorted(s.masks[3]), [1])
    check("switch bound", sorted(s.bounds[3]), [15])
    body = [b for _f, n, b in functions_of("void k(int a) { u32 v; v = 0x28000000; if (a) v |= 0x80000; g(v); g(a ? 0x1U : (u32)2 << 4); }")][0]
    calls = host_calls(body, {"g": {3}})
    check("host composed word", calls[("g", 3)][:2], ({0x28000000, 0x28080000, 1, 32}, False))
    body = [b for _f, n, b in functions_of("void k(int a) { u32 v; v = a != 0; h(v); v = 8; if (a) v |= 2; g(v); }")][0]
    check("earlier values of a reused variable", host_calls(body, {"g": {3}})[("g", 3)][:2], ({8, 10}, False))
    body = [b for _f, n, b in functions_of("void k(u32 mode) { if (mode == 5) f(); g(mode); }")][0]
    check("a parameter passed through is unresolved, not 0", host_calls(body, {"g": {3}})[("g", 3)][:2], (set(), True))
    check("usa word is high", judge({0x28000000}, False, {0x28000000}, {0x24000000}, True)[0], "high")
    check("region word is clean", judge({0x24000000}, False, {0x28000000}, {0x24000000}, True), None)
    check("equal twins are clean", judge({1}, False, {2}, {2}, True), None)
    if root is None:
        failures.append("retail cases not run: no build/GFZP01 with build/GFZE01 (give --root)")
    else:
        retail = Retail(root, "GFZP01")
        flagged = retail.flag_arguments()
        check("fn_1_13ABA8 is a flag callee", ("fn_1_13ABA8", 3) in flagged, True)
        check("its switch bound", retail.interface("fn_1_13ABA8", 3)[0][1] != retail.interface("fn_1_13ABA8", 3)[1][1], True)
        rows, _ = audit_version("GFZP01", root, rev="42d454bf~1", retail=retail)
        got = sorted({r["fn"] for r in rows if r["rank"] == "high" and r["callee"] == "fn_1_13ABA8"})
        want = sorted("fn_7_2538 fn_4_467C fn_4_63D4 fn_4_7938 fn_4_7DEC fn_4_82A0 fn_10_E45C fn_10_F57C fn_10_10168 fn_10_24BD0".split())
        check("the ten callers of the pre-fix text", got, want)
    for f in failures:
        print("FAIL", f)
    print("flagbits_audit self-test: %s" % ("%d failure(s)" % len(failures) if failures else "ok"))
    return 1 if failures else 0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("files", nargs="*")
    ap.add_argument("--version", action="append", choices=REGIONS)
    ap.add_argument("--root")
    ap.add_argument("--root-jp")
    ap.add_argument("--json")
    ap.add_argument("--jobs", type=int, default=2)
    ap.add_argument("--rev")
    ap.add_argument("--retail-only", action="store_true")
    ap.add_argument("--all-args", action="store_true")
    ap.add_argument("--no-triage", action="store_true")
    ap.add_argument("--self-test", action="store_true")
    a = ap.parse_args()
    if a.self_test:
        sys.exit(self_test(Path(a.root) if a.root else default_root("GFZP01")))
    only = {str(Path(f)) for f in a.files} or None
    rows, callees, skipped = [], [], []
    for version in a.version or REGIONS:
        given = a.root_jp if version == "GFZJ01" and a.root_jp else a.root
        root = Path(given) if given else default_root(version)
        if root is None or not (root / "build" / version / "config.json").exists():
            skipped.append(version)
            print("%s: NOT AUDITED, no build/%s/config.json (configure.py --version %s && ninja build/%s/config.json)" % (version, version, version, version))
            continue
        if a.retail_only:
            retail = Retail(root, version)
            for (c, reg), e in sorted(retail.flag_arguments(a.all_args).items()):
                print(version, c, "arg", reg - 3, "; ".join(e["why"]), "| %d twin caller(s) differ" % len(e["differs"]))
            continue
        r, c = audit_version(version, root, a.rev, a.jobs, a.all_args, only)
        rows += r
        callees += c
    if not a.no_triage:
        apply_triage(rows, load_triage())
    order = {"high": 0, "med": 1, "low": 2}
    rows.sort(key=lambda r: (r["version"], order[r["rank"]], r["file"], r["line"]))
    if a.json:
        Path(a.json).write_text(json.dumps({"rows": rows, "callees": callees, "skipped": skipped}, indent=1))
    open_rows = [r for r in rows if r["rank"] in ("high", "med") and not r.get("triaged")]
    for r in rows:
        print("%s %-4s %s:%d %s -> %s arg%d [callee body %s]%s: %s" % (
            r["version"], r["rank"], r["file"], r["line"], r["fn"], r["callee"], r["arg"], r["callee_body"],
            " (triaged)" if r.get("triaged") else "", r["why"]))
    print("flagbits_audit: %d row(s), %d open high/med, %d flag argument(s)%s" % (
        len(rows), len(open_rows), len(callees), ", NOT AUDITED: %s" % ", ".join(skipped) if skipped else ""))
    sys.exit(1 if open_rows else 3 if skipped else 0)


if __name__ == "__main__":
    main()
