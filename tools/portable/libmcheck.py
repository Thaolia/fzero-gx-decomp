#!/usr/bin/env python3
"""libm exactness bench: the game's libm (MSL, double precision) against retail, bit by bit (r560).

The owner's decision (2026-12-05): the port must be exact in floating point. The port links the decomp's libm TUs, except the ones
newlib also defines (linkcheck L-dropped: `floor`, `frexp`, `ldexp`, `modf`, `__ieee754_log10`, `__ieee754_rem_pio2`,
`__kernel_cos`, `__kernel_rem_pio2`; game_archive.py leaves those out and the game's calls bind to newlib's variants), and its own
code calls newlib (platform/mtx: tanf). newlib's libm is not bit-identical to MSL's. This tool measures it: for every libm entry
the retail DOL has (sin cos tan acos log log10 pow, the four f32 wrappers, floor frexp ldexp modf copysign, and the fdlibm kernels
they call) it runs the same inputs through

  retail   (a) the retail PowerPC code, emulated instruction by instruction (a bit-exact Gekko emulator in this file: exact
               rational arithmetic for the single-precision operations, the fused double ones through math.fma (Python 3.13+, the
               rational path otherwise), the 5-bit frsqrte table, the 25-bit multiplier operand of the single-precision multiplies,
               fctiwz, psq saves ...), from the retail asm of build/GFZE01/asm/dol and the data of build/GFZE01/main.dol at the
               real addresses;
  x86      (b) the decomp C (the game's own sources, src/dol/...) compiled for the host with the exact macros
               (include/fzgx_ppcfp*.h) and `-ffp-contract=off`: the macros alone must give retail's bits;
  x86f     the same with `-mfma -ffp-contract=fast`: what a host with fused multiply-add does to code that is not pinned;
  a64      (b') the same C compiled with the port's own toolchain and flags (devkitA64 GCC, portflags.json: -O2, GCC's default
               fp-contract) and linked statically with newlib's pic multilib (the port's -fPIE selects it), run under
               qemu-aarch64-static: what the port runs if it links the decomp's libm in full (renaming the clashing symbols);
  port     the link of the port as game_archive.py makes it: the decomp TUs it keeps, the dropped ones replaced by newlib's
               symbols (same clash rule): what the port runs today for the game's own callers;
  newlib   (c') the C library of the port's toolchain called by its public names (sin, pow, sinf, tanf ...): what the port's own
               code gets when it calls libm directly (the f32 wrappers of the game are `(f32)` of the double functions);
  glibc    (c) the host's libm (the machine's math.h).

and reports, per function and per column, the percentage of bit-identical outputs against `retail` (NaN against NaN counts as
equal, payloads are not compared; zero signs, infinities and every other bit count). The verdict per function:

  exact                   the decomp C is 100 % in every decomp column and the port's link is
  LINK THE DECOMP C       the decomp C is exact, the port's link is not (it binds newlib's variant)
  FIX THE DECOMP C        a decomp column is below 100 % (the C is plain where retail fuses, or a wrong literal ...): fix first
Zero mismatches in N samples bound the true rate below 3/N (95 %); the percentages are lower bounds on exactness, not proofs.

  python3 tools/portable/libmcheck.py [--only SUBSTR] [--count N] [--seed S] [--json OUT] [--md OUT] [--jobs N]
        [--columns x86,x86f,a64,port,newlib,glibc] [--no-cache] [--show-mismatches K] [--list] [--selftest]
        [--rev REV | --overlay DIR] [--x86-flags 'FLAGS'] [--port DIR] [--version GFZE01]

  --only      functions whose name contains SUBSTR (names: --list)
  --count     random inputs per function besides the deterministic special values (default 1500)
  --rev       measure the sources of src/dol at a git revision (exported from git into the cache, the headers stay the working
              tree's): `--rev HEAD` is the committed state. Without --rev the working tree is measured and the report lists the
              files `git status` shows modified
  --overlay   a directory with replacement sources under the same relative paths (DIR/dol/__ieee754_log.c): they are compiled
              instead of the tree's, to measure a candidate fix before editing src/
  --selftest  check the emulator's fused multiply-add against the rational one, and the retail asm of copysign, floor and frexp
              against the closed forms, before the bench
Retail results are cached (.fzgx/portable/libmcheck_cache/, keyed by the retail asm, the DOL and the emulator version);
objects and executables under .fzgx/portable/libmcheck_build/ (keyed by the sources' bytes and the flags).
Triage: tools/portable/libmcheck_triage.json, [{fn, col?, why}]: a function (or "*") whose inexactness is known and explained;
a triaged row stays in the report (rank `triaged`) and does not make the exit status 1; a row for a function that is exact now is
reported as stale on stderr.
Exit status: 1 when a decomp column (x86, x86f, a64) or the port column of an untriaged function is below 100 %; 0 otherwise.
Needs: build/GFZE01 (asm, main.dol, include/sdk_addresses.h), gcc, devkitA64 and qemu-aarch64-static for the a64/port/newlib columns.

Limits.
 - The emulator covers the instruction subset the libm cluster uses (an unsupported instruction fails the input, counted in
   `emu_fail`); __kernel_rem_pio2 is only reached through rem_pio2's and sin/cos/tan's huge-argument inputs.
 - Inputs are sampled (special values, then random categories), not exhaustive.
 - The frsqrte model is the table of Dolphin, which include/fzgx_ppcfp.h (fzgx_frsqrte) also carries: the agreement of acos and pow
   (which take a square root) does not validate the estimate independently.
 - qemu-user runs the aarch64 floating point with the default FPCR (round to nearest, denormals kept, default NaN off); libnx does
   not set FPCR bits, Horizon's value for a thread is assumed to be that default (not verified on a console).
 - Not covered here: sqrtf, atan2f, atanf and acos of the fixed-point kind in av/mathutil.c (checked bit by bit in r460/r520), the
   inline sqrt of the sasnd/adx sources, strtod/printf (port's own runtime), clang (`-ffp-contract=on`).
"""
import argparse
import concurrent.futures
import glob
import hashlib
import json
import math
import os
import random
import re
import shlex
import struct
import subprocess
import sys
import time
from fractions import Fraction
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parent.parent
sys.path.insert(0, str(HERE))
VERSION = 5  # bump when the emulator, the bench or the harness changes (invalidates the retail cache)

# ================================================================================================================ emulator
M32 = 0xFFFFFFFF
M64 = 0xFFFFFFFFFFFFFFFF
INF = float("inf")
END = 0xDEAD0000


def f2b(x):
    return struct.unpack(">Q", struct.pack(">d", x))[0]


def b2f(b):
    return struct.unpack(">d", struct.pack(">Q", b & M64))[0]


def s2b(x):
    return struct.unpack(">I", struct.pack(">f", x))[0]


def b2s(b):
    return struct.unpack(">f", struct.pack(">I", b & M32))[0]


def isnan(x):
    return x != x


def isinf(x):
    return x == INF or x == -INF


def sgn(x):
    return (f2b(x) >> 63) & 1


def rnd(fr, mant, emin, emax):
    """Round a Fraction to a binary float of `mant` significant bits (nearest even, subnormals below 2^emin, overflow to inf)."""
    if fr == 0:
        return 0.0
    neg = fr < 0
    a = -fr if neg else fr
    n, d = a.numerator, a.denominator
    e = n.bit_length() - d.bit_length()
    if Fraction(2) ** e > a:
        e -= 1
    elif Fraction(2) ** (e + 1) <= a:
        e += 1
    if e < emin:
        e = emin
    q = Fraction(2) ** (e - (mant - 1))
    m = a / q
    fl = m.numerator // m.denominator
    rem = m - fl
    if rem > Fraction(1, 2) or (rem == Fraction(1, 2) and (fl & 1)):
        fl += 1
    v = Fraction(fl) * q
    r = INF if v >= Fraction(2) ** (emax + 1) else float(v)
    return -r if neg else r


def rnd32(fr):
    return rnd(fr, 24, -126, 127)


def rnd64(fr):
    return rnd(fr, 53, -1022, 1023)


def rnd32s(x):
    """frsp / single store of an arbitrary double (nearest even)."""
    if isnan(x) or isinf(x) or x == 0:
        return b2s(struct.unpack(">I", struct.pack(">f", x))[0])
    return rnd32(Fraction(x))


def force25(d):
    """Gekko's multiplier takes 25 bits of the C operand of a single-precision multiply (Dolphin: Force25Bit)."""
    b = f2b(d)
    exp = (b >> 52) & 0x7FF
    if exp == 0x7FF:
        return d
    if exp == 0 and (b & ((1 << 52) - 1)):
        frac = b & ((1 << 52) - 1)
        shift = 64 - frac.bit_length() - 11
        keep = (0xFFFFFFFFF8000000 >> shift) & M64
        rb = 0x8000000 >> shift
        b = ((b & keep) + (b & rb)) & M64
    else:
        b = ((b & 0xFFFFFFFFF8000000) + (b & 0x8000000)) & M64
    return b2f(b)


# 32 (base, decrement) pairs of the hardware's frsqrte (measured on hardware, as published by Dolphin: GPL-2.0-or-later data,
# the same table include/fzgx_ppcfp.h carries)
FRSQRTE = [
    (0x1a7e800, -0x568), (0x17cb800, -0x4f3), (0x1552800, -0x48d), (0x130c000, -0x435),
    (0x10f2000, -0x3e7), (0x0eff000, -0x3a2), (0x0d2e000, -0x365), (0x0b7c000, -0x32e),
    (0x09e5000, -0x2fc), (0x0867000, -0x2d0), (0x06ff000, -0x2a8), (0x05ab800, -0x283),
    (0x046a000, -0x261), (0x0339800, -0x243), (0x0218800, -0x226), (0x0105800, -0x20b),
    (0x3ffa000, -0x7a4), (0x3c29000, -0x700), (0x38aa000, -0x670), (0x3572000, -0x5f2),
    (0x3279000, -0x584), (0x2fb7000, -0x524), (0x2d26000, -0x4cc), (0x2ac0000, -0x47e),
    (0x2881000, -0x43a), (0x2665000, -0x3fa), (0x2468000, -0x3c2), (0x2287000, -0x38e),
    (0x20c1000, -0x35e), (0x1f12000, -0x332), (0x1d79000, -0x30a), (0x1bf4000, -0x2e6),
]
QNAN = b2f(0x7FF8000000000000)


def frsqrte(val):
    b = f2b(val)
    mant = b & ((1 << 52) - 1)
    sign = b & (1 << 63)
    exp = b & (0x7FF << 52)
    if mant == 0 and exp == 0:
        return -INF if sign else INF
    if exp == 0x7FF << 52:
        if mant == 0:
            return QNAN if sign else 0.0
        return val
    if sign:
        return QNAN
    if not exp:
        while True:
            exp -= 1 << 52
            mant <<= 1
            if mant & (1 << 52):
                break
        mant &= (1 << 52) - 1
        exp += 1 << 52
    exp_lsb = exp & (1 << 52)
    t = exp - (0x3FE << 52)
    t = -((-t) // 2) if t < 0 else t // 2
    exp = ((0x3FF << 52) - t) & (0x7FF << 52)
    i = (exp_lsb | mant) >> 37
    base, dec = FRSQRTE[i // 2048]
    out = sign | exp | (((base + dec * (i % 2048)) & M64) << 26)
    return b2f(out & M64)


def fprf(x, single):
    if isnan(x):
        return 0b10001
    neg = sgn(x)
    if isinf(x):
        return 0b01001 if neg else 0b00101
    if x == 0:
        return 0b10010 if neg else 0b00010
    lim = 2.0 ** -126 if single else 2.0 ** -1022
    if abs(x) < lim:
        return 0b11000 if neg else 0b10100
    return 0b01000 if neg else 0b00100


def _special(op, a, c=None, b=None):
    """Result for non-finite operands (host float semantics; a NaN's payload is not modelled)."""
    try:
        if op == "mul":
            return a * c
        if op == "add":
            return a + b
        if op == "sub":
            return a - b
        if op == "madd":
            return a * c + b
        if op == "msub":
            return a * c - b
        if op == "div":
            return a / b
    except ZeroDivisionError:
        return QNAN if (a == 0 or isnan(a)) else (INF if sgn(a) == sgn(b) else -INF)
    except OverflowError:
        return INF


def mul_single(a, c):
    c = force25(c)
    if isnan(a) or isnan(c) or isinf(a) or isinf(c):
        return _special("mul", a, c)
    r = Fraction(a) * Fraction(c)
    if r == 0:
        return -0.0 if (sgn(a) ^ sgn(c)) else 0.0
    return rnd32(r)


def fma_exact(a, c, b, sub, rn, f25):
    """rn(a*c +- b) with one rounding (Fractions)."""
    if f25:
        c = force25(c)
    if isnan(a) or isnan(c) or isnan(b) or isinf(a) or isinf(c) or isinf(b):
        return _special("msub" if sub else "madd", a, c, b)
    p = Fraction(a) * Fraction(c)
    bb = Fraction(b)
    exact = p - bb if sub else p + bb
    if exact == 0:
        ps = sgn(a) ^ sgn(c)
        bs = sgn(b) ^ (1 if sub else 0)
        if p == 0 and bb == 0 and ps == bs:
            return -0.0 if ps else 0.0
        return 0.0
    return rn(exact)


HAVE_FMA = hasattr(math, "fma")  # Python 3.13+; the rational path gives the same bits, slower


def fma_double(a, c, b, sub):
    """Double-precision fused multiply-add: math.fma when it applies, the rational path for the rest."""
    bb = -b if sub else b
    if HAVE_FMA and not (isnan(a) or isnan(c) or isnan(b) or isinf(a) or isinf(c) or isinf(b)):
        try:
            return math.fma(a, c, bb)
        except OverflowError:
            return fma_exact(a, c, b, sub, rnd64, False)
    return fma_exact(a, c, b, sub, rnd64, False)


def add_single(a, b, sub):
    if isnan(a) or isnan(b) or isinf(a) or isinf(b):
        return _special("sub" if sub else "add", a, None, b)
    exact = Fraction(a) - Fraction(b) if sub else Fraction(a) + Fraction(b)
    if exact == 0:
        sa, sb = sgn(a), sgn(b) ^ (1 if sub else 0)
        if a == 0 and b == 0 and sa == sb:
            return -0.0 if sa else 0.0
        return 0.0
    return rnd32(exact)


def div_single(a, b):
    if isnan(a) or isnan(b) or isinf(a) or isinf(b) or b == 0:
        return _special("div", a, None, b)
    if a == 0:
        return -0.0 if (sgn(a) ^ sgn(b)) else 0.0
    return rnd32(Fraction(a) / Fraction(b))


def ddiv(a, b):
    try:
        return a / b
    except ZeroDivisionError:
        return QNAN if (a == 0 or isnan(a)) else (INF if sgn(a) == sgn(b) else -INF)


class Fail(Exception):
    pass


def load_asm(paths):
    """Instructions (addr, mnemonic, operands) and labels (name -> index) of several split asm files, in one program."""
    insns, labels = [], {}
    insn_re = re.compile(r"^/\* ([0-9A-F]{8}) [0-9A-F]{8}  (?:[0-9A-F]{2} ){4}\*/\t(\S+)\s*(.*)$")
    for path in paths:
        pending = []
        for ln in Path(path).read_text().split("\n"):
            m = insn_re.match(ln)
            if m:
                ops = m.group(3).strip()
                ops = [o.strip() for o in re.split(r",(?![^()]*\))", ops)] if ops else []
                for p in pending:
                    labels[p] = len(insns)
                pending = []
                insns.append((int(m.group(1), 16), m.group(2), ops))
                continue
            m = re.match(r"^\.(?:fn|sym) (\w+),", ln)
            if m:
                pending.append(m.group(1))
                continue
            m = re.match(r"^\.(L_\w+):", ln)
            if m:
                pending.append(m.group(1))
    return insns, labels


def read_symbols(path):
    out = {}
    for ln in Path(path).read_text().split("\n"):
        m = re.match(r"^(\S+) = \.\w+:0x([0-9A-Fa-f]+);", ln)
        if m:
            out.setdefault(m.group(1), int(m.group(2), 16))
    return out


def load_dol(path):
    """[(base, end, bytearray)] of the DOL image (text, data and bss sections) at their real addresses."""
    d = Path(path).read_bytes()
    off = [struct.unpack(">I", d[i * 4:i * 4 + 4])[0] for i in range(18)]
    adr = [struct.unpack(">I", d[0x48 + i * 4:0x48 + i * 4 + 4])[0] for i in range(18)]
    siz = [struct.unpack(">I", d[0x90 + i * 4:0x90 + i * 4 + 4])[0] for i in range(18)]
    regions = []
    for o, a, s in zip(off, adr, siz):
        if s:
            regions.append((a, a + s, bytearray(d[o:o + s])))
    bss_a, bss_s = struct.unpack(">II", d[0xD8:0xE0])
    if bss_s:
        # the header's bss range overlaps initialised sections (.sbss next to .sdata2): zero only the uncovered gaps
        gaps = [(bss_a, bss_a + bss_s)]
        for lo, hi, _buf in list(regions):
            nxt = []
            for g0, g1 in gaps:
                if hi <= g0 or lo >= g1:
                    nxt.append((g0, g1))
                    continue
                if g0 < lo:
                    nxt.append((g0, lo))
                if hi < g1:
                    nxt.append((hi, g1))
            gaps = nxt
        regions += [(g0, g1, bytearray(g1 - g0)) for g0, g1 in gaps]
    return regions


class Machine:
    """One run of a program: registers, memory (the shared read-only DOL image and a private scratch region)."""

    def __init__(self, prog, regions, scratch_base=0x20000000, scratch_size=0x4000):
        self.prog = prog
        self.r = [0] * 32
        self.f = [[0.0, 0.0] for _ in range(32)]
        self.cr = 0
        self.fpscr = 0
        self.lr = END
        self.ctr = 0
        self.steps = 0
        self.scratch = (scratch_base, scratch_base + scratch_size, bytearray(scratch_size))
        self.regions = [self.scratch] + regions
        self.last = self.scratch
        self.private = {id(self.scratch[2])}
        self.r[1] = scratch_base + scratch_size - 0x100

    def mem(self, a, n, write=False):
        r = self.last
        if not (r[0] <= a and a + n <= r[1]):
            for r in self.regions:
                if r[0] <= a and a + n <= r[1]:
                    break
            else:
                raise Fail("bad address %08x" % a)
            self.last = r
        if write and r is not self.scratch and r[2] is not None and id(r[2]) not in self.private:
            # first store into a region of the shared image (errno, ...): this run gets its own copy
            copy = (r[0], r[1], bytearray(r[2]))
            self.regions[self.regions.index(r)] = copy
            self.private.add(id(copy[2]))
            self.last = r = copy
        return r[2], a - r[0]

    def rd(self, a, n):
        buf, o = self.mem(a, n)
        return bytes(buf[o:o + n])

    def wr(self, a, data):
        buf, o = self.mem(a, len(data), True)
        buf[o:o + len(data)] = data

    def run(self, label, maxsteps=400000):
        prog = self.prog
        pc = prog.labels[label]
        code = prog.code
        self.lr = END
        steps = 0
        while True:
            h = code[pc]
            if h is None:
                h = code[pc] = prog.build(pc)
            t = h(self)
            steps += 1
            if t is None:
                pc += 1
            elif t == -1:
                self.steps = steps
                return
            else:
                pc = t
            if steps > maxsteps:
                raise Fail("step limit")


def _sx16(v):
    v &= 0xFFFF
    return v - 0x10000 if v & 0x8000 else v


def _s32(v):
    return v - (1 << 32) if v & 0x80000000 else v


def _rotl(v, n):
    n &= 31
    return ((v << n) | (v >> (32 - n))) & M32 if n else v


def _mask(mb, me):
    fr = M32 >> mb
    to = (M32 << (31 - me)) & M32
    return (fr & to) if mb <= me else (fr | to)


COND = {"lt": (0, 1), "gt": (1, 1), "eq": (2, 1), "so": (3, 1), "un": (3, 1),
        "ge": (0, 0), "le": (1, 0), "ne": (2, 0), "ns": (3, 0), "nu": (3, 0)}


class Prog:
    """Pre-decoded program: each instruction is compiled once into a closure h(machine) -> None | next index | -1 (return)."""

    def __init__(self, insns, labels, symbols):
        self.insns, self.labels, self.sym = insns, labels, symbols
        self.code = [None] * len(insns)

    # operands
    def symaddr(self, name):
        add = 0
        m = re.match(r"^(.+?)\+(0x[0-9a-fA-F]+|\d+)$", name)
        if m:
            name, add = m.group(1), int(m.group(2), 0)
        if name not in self.sym:
            raise Fail("unknown symbol " + name)
        return self.sym[name] + add

    def imm(self, tok):
        m = re.match(r"^(.+?)@(ha|h|l|sda21)$", tok)
        if m:
            a = self.symaddr(m.group(1))
            return {"ha": ((a + 0x8000) >> 16) & 0xFFFF, "h": (a >> 16) & 0xFFFF, "l": a & 0xFFFF, "sda21": a}[m.group(2)]
        return int(tok, 0)

    def ea(self, op):
        m = re.match(r"^(.*)\((r\d+)\)$", op)
        d, r = m.groups()
        reg = int(r[1:])
        if d.endswith("@sda21"):
            return self.symaddr(d[:-6]) & M32, 0
        disp = self.imm(d)
        if "@l" in d:
            disp = _sx16(disp)
        return disp, reg

    def target(self, name):
        name = name.lstrip(".")
        if name not in self.labels:
            raise Fail("unknown label " + name)
        return self.labels[name]

    def build(self, pc):
        addr, mn, ops = self.insns[pc]
        if mn[-1] in "+-" and mn not in ("b",):
            mn = mn[:-1]
        return self._compile(pc, mn, ops)

    def _compile(self, pc, mn, ops):
        R = lambda i: int(ops[i][1:])  # register number of operand i
        imm = self.imm

        def rec(set_reg):
            """handler wrapper: record form updates cr0 from the result"""
            def h(m):
                set_reg(m)
                v = _s32(m.r[R(0)])
                m.cr = (m.cr & 0x0FFFFFFF) | (((8 if v < 0 else 0) | (4 if v > 0 else 0) | (2 if v == 0 else 0)) << 28)
            return h

        dot = mn.endswith(".")
        base = mn[:-1] if dot else mn

        def ret(fn):
            return rec(fn) if dot else fn

        # ---- integer arithmetic and logic
        if base == "li":
            d, v = R(0), imm(ops[1]) & M32

            def h(m):
                m.r[d] = v
            return h
        if base == "lis":
            d, v = R(0), (imm(ops[1]) << 16) & M32

            def h(m):
                m.r[d] = v
            return h
        if base == "mr":
            d, a = R(0), R(1)

            def h(m):
                m.r[d] = m.r[a]
            return h
        if base in ("addi", "subi", "addis", "subis"):
            d, a = R(0), R(1)
            v = imm(ops[2])
            if "@l" in ops[2]:
                v = _sx16(v)
            if base in ("subi", "subis"):
                v = -v
            if base in ("addis", "subis"):
                v = v << 16

            def h(m):
                m.r[d] = ((m.r[a] if a else 0) + v) & M32
            return h
        if base in ("add", "subf", "or", "and", "andc", "xor", "slw", "srw", "sraw", "mullw", "mulhw", "nor"):
            d, a, b = R(0), R(1), R(2)
            op = {"add": lambda x, y: (x + y) & M32, "subf": lambda x, y: (y - x) & M32, "or": lambda x, y: x | y,
                  "and": lambda x, y: x & y, "andc": lambda x, y: x & ~y & M32, "xor": lambda x, y: x ^ y,
                  "nor": lambda x, y: ~(x | y) & M32,
                  "slw": lambda x, y: (x << (y & 0x3F)) & M32 if (y & 0x3F) < 32 else 0,
                  "srw": lambda x, y: (x >> (y & 0x3F)) if (y & 0x3F) < 32 else 0,
                  "sraw": lambda x, y: (_s32(x) >> min(y & 0x3F, 31)) & M32,
                  "mullw": lambda x, y: (_s32(x) * _s32(y)) & M32,
                  "mulhw": lambda x, y: ((_s32(x) * _s32(y)) >> 32) & M32}[base]
            # subf: rD = rB - rA; operands are (rD, rA, rB)

            def h(m):
                m.r[d] = op(m.r[a], m.r[b])
            return ret(h)
        if base == "neg":
            d, a = R(0), R(1)

            def h(m):
                m.r[d] = (-m.r[a]) & M32
            return ret(h)
        if base == "subfic":
            d, a, v = R(0), R(1), imm(ops[2])

            def h(m):
                m.r[d] = (v - m.r[a]) & M32
            return h
        if base == "mulli":
            d, a, v = R(0), R(1), imm(ops[2])

            def h(m):
                m.r[d] = (_s32(m.r[a]) * v) & M32
            return h
        if base in ("ori", "oris", "xoris", "xori"):
            d, a, v = R(0), R(1), imm(ops[2]) & 0xFFFF
            if base.endswith("is"):
                v <<= 16
            if base.startswith("or"):
                def h(m):
                    m.r[d] = m.r[a] | v
            else:
                def h(m):
                    m.r[d] = m.r[a] ^ v
            return h
        if base in ("andi", "andis"):
            d, a, v = R(0), R(1), imm(ops[2]) & 0xFFFF
            if base == "andis":
                v <<= 16
            dot = True

            def h(m):
                m.r[d] = m.r[a] & v
            return rec(h)
        if base in ("slwi", "srwi", "clrlwi", "clrrwi", "extsh", "extsb", "rlwinm", "extrwi", "extlwi", "clrlslwi", "rlwimi",
                    "srawi", "rotlwi", "cntlzw"):
            d, a = R(0), R(1)
            if base == "slwi":
                n = imm(ops[2])
                f = lambda x: (x << n) & M32
            elif base == "srwi":
                n = imm(ops[2])
                f = lambda x: x >> n
            elif base == "clrlwi":
                n = imm(ops[2])
                f = lambda x: x & (M32 >> n)
            elif base == "clrrwi":
                n = imm(ops[2])
                f = lambda x: x & (M32 << n) & M32
            elif base == "extsh":
                f = lambda x: _sx16(x) & M32
            elif base == "extsb":
                f = lambda x: ((x & 0xFF) - 0x100 if x & 0x80 else x & 0xFF) & M32
            elif base == "rlwinm":
                sh, mb, me = imm(ops[2]), imm(ops[3]), imm(ops[4])
                mk = _mask(mb, me)
                f = lambda x: _rotl(x, sh) & mk
            elif base == "extrwi":
                n, b0 = imm(ops[2]), imm(ops[3])
                mk = _mask(32 - n, 31)
                f = lambda x: _rotl(x, n + b0) & mk
            elif base == "extlwi":
                n, b0 = imm(ops[2]), imm(ops[3])
                mk = _mask(0, n - 1)
                f = lambda x: _rotl(x, b0) & mk
            elif base == "clrlslwi":
                b0, n = imm(ops[2]), imm(ops[3])
                f = lambda x: ((x & (M32 >> b0)) << n) & M32
            elif base == "rotlwi":
                n = imm(ops[2])
                f = lambda x: _rotl(x, n)
            elif base == "srawi":
                n = imm(ops[2])
                f = lambda x: (_s32(x) >> n) & M32
            elif base == "cntlzw":
                f = lambda x: 32 - x.bit_length()
            else:  # rlwimi rA, rS, SH, MB, ME: insert
                sh, mb, me = imm(ops[2]), imm(ops[3]), imm(ops[4])
                mk = _mask(mb, me)

                def h(m):
                    m.r[d] = (_rotl(m.r[a], sh) & mk) | (m.r[d] & ~mk & M32)
                return ret(h)

            def h(m):
                m.r[d] = f(m.r[a])
            return ret(h)
        # ---- compares
        if base in ("cmpwi", "cmpw", "cmplwi", "cmplw"):
            if len(ops) == 3:
                crn, ra, rb = int(ops[0][2:]), ops[1], ops[2]
            else:
                crn, ra, rb = 0, ops[0], ops[1]
            ai = int(ra[1:])
            signed = base in ("cmpwi", "cmpw")
            sh = 28 - 4 * crn
            if base in ("cmpwi", "cmplwi"):
                bv = imm(rb) if signed else imm(rb) & 0xFFFF
                bi = None
            else:
                bv, bi = 0, int(rb[1:])

            def h(m):
                a = m.r[ai]
                b = m.r[bi] if bi is not None else bv
                if signed:
                    a = _s32(a)
                    if bi is not None:
                        b = _s32(b)
                v = (8 if a < b else 0) | (4 if a > b else 0) | (2 if a == b else 0)
                m.cr = (m.cr & ~(0xF << sh) & M32) | (v << sh)
            return h
        # ---- special registers
        if base == "mflr":
            d = R(0)

            def h(m):
                m.r[d] = m.lr
            return h
        if base == "mtlr":
            a = R(0)

            def h(m):
                m.lr = m.r[a]
            return h
        if base == "mtctr":
            a = R(0)

            def h(m):
                m.ctr = m.r[a]
            return h
        if base == "mfcr":
            d = R(0)

            def h(m):
                m.r[d] = m.cr
            return h
        if base == "mtcrf":
            msk, a = imm(ops[0]), R(1)

            def h(m):
                v = m.r[a]
                for k in range(8):
                    if msk & (0x80 >> k):
                        sh = 28 - 4 * k
                        m.cr = (m.cr & ~(0xF << sh) & M32) | (((v >> sh) & 0xF) << sh)
            return h
        if base == "mtspr" or base == "nop":
            return lambda m: None
        if base in ("crxor", "crand", "cror", "crnor", "crmove", "crset", "crclr"):
            def bit(tok):
                mm = re.match(r"^(?:4\*cr(\d)\+|cr(\d))?(lt|gt|eq|so|un)$", tok)
                if mm:
                    return 4 * int(mm.group(1) or mm.group(2) or 0) + ["lt", "gt", "eq", "so"].index(mm.group(3).replace("un", "so"))
                return int(tok, 0)

            def getb(m, n):
                return (m.cr >> (31 - n)) & 1

            def setb(m, n, v):
                m.cr = (m.cr & ~(1 << (31 - n)) & M32) | ((v & 1) << (31 - n))
            if base == "crset":
                bd = bit(ops[0])
                return lambda m: setb(m, bd, 1)
            if base == "crclr":
                bd = bit(ops[0])
                return lambda m: setb(m, bd, 0)
            if base == "crmove":
                bd, ba = bit(ops[0]), bit(ops[1])
                return lambda m: setb(m, bd, getb(m, ba))
            bd, ba, bb = bit(ops[0]), bit(ops[1]), bit(ops[2])
            fn = {"crxor": lambda x, y: x ^ y, "crand": lambda x, y: x & y, "cror": lambda x, y: x | y,
                  "crnor": lambda x, y: 1 - (x | y)}[base]
            return lambda m: setb(m, bd, fn(getb(m, ba), getb(m, bb)))
        # ---- loads and stores
        if base in ("lwz", "lhz", "lha", "lbz", "lwzu", "lhzu", "lbzu"):
            d = R(0)
            disp, ra = self.ea(ops[1])
            n = {"w": 4, "h": 2, "b": 1}[base[1]]
            algebraic = base == "lha"
            upd = base.endswith("u")

            def h(m):
                a = ((m.r[ra] if ra else 0) + disp) & M32
                v = int.from_bytes(m.rd(a, n), "big")
                if algebraic:
                    v = _sx16(v) & M32
                m.r[d] = v
                if upd:
                    m.r[ra] = a
            return h
        if base in ("lwzx", "lhzx", "lbzx", "lhax"):
            d, a, b = R(0), R(1), R(2)
            n = {"w": 4, "h": 2, "b": 1}[base[1]]

            def h(m):
                ea = ((m.r[a] if a else 0) + m.r[b]) & M32
                v = int.from_bytes(m.rd(ea, n), "big")
                if base == "lhax":
                    v = _sx16(v) & M32
                m.r[d] = v
            return h
        if base in ("stw", "sth", "stb", "stwu", "sthu", "stbu"):
            s = R(0)
            disp, ra = self.ea(ops[1])
            n = {"w": 4, "h": 2, "b": 1}[base[2]]
            upd = base.endswith("u")

            def h(m):
                a = ((m.r[ra] if ra else 0) + disp) & M32
                m.wr(a, (m.r[s] & ((1 << (8 * n)) - 1)).to_bytes(n, "big"))
                if upd:
                    m.r[ra] = a
            return h
        if base in ("stwx", "sthx", "stbx"):
            s, a, b = R(0), R(1), R(2)
            n = {"w": 4, "h": 2, "b": 1}[base[2]]

            def h(m):
                ea = ((m.r[a] if a else 0) + m.r[b]) & M32
                m.wr(ea, (m.r[s] & ((1 << (8 * n)) - 1)).to_bytes(n, "big"))
            return h
        if base in ("lmw", "stmw"):
            d = R(0)
            disp, ra = self.ea(ops[1])

            def h(m):
                a = ((m.r[ra] if ra else 0) + disp) & M32
                for i in range(d, 32):
                    if base == "lmw":
                        m.r[i] = int.from_bytes(m.rd(a, 4), "big")
                    else:
                        m.wr(a, m.r[i].to_bytes(4, "big"))
                    a += 4
            return h
        # ---- floating-point loads and stores
        if base in ("lfd", "lfdu", "lfs", "lfsu"):
            d = R(0)
            disp, ra = self.ea(ops[1])
            dbl = base.startswith("lfd")
            upd = base.endswith("u")

            def h(m):
                a = ((m.r[ra] if ra else 0) + disp) & M32
                if dbl:
                    m.f[d][0] = b2f(int.from_bytes(m.rd(a, 8), "big"))
                else:
                    v = b2s(int.from_bytes(m.rd(a, 4), "big"))
                    m.f[d] = [v, v]
                if upd:
                    m.r[ra] = a
            return h
        if base in ("lfdx", "lfsx"):
            d, a, b = R(0), R(1), R(2)
            dbl = base == "lfdx"

            def h(m):
                ea = ((m.r[a] if a else 0) + m.r[b]) & M32
                if dbl:
                    m.f[d][0] = b2f(int.from_bytes(m.rd(ea, 8), "big"))
                else:
                    v = b2s(int.from_bytes(m.rd(ea, 4), "big"))
                    m.f[d] = [v, v]
            return h
        if base in ("stfd", "stfdu", "stfs", "stfsu"):
            s = R(0)
            disp, ra = self.ea(ops[1])
            dbl = base.startswith("stfd")
            upd = base.endswith("u")

            def h(m):
                a = ((m.r[ra] if ra else 0) + disp) & M32
                x = m.f[s][0]
                if dbl:
                    m.wr(a, struct.pack(">Q", f2b(x)))
                else:
                    m.wr(a, struct.pack(">I", s2b(rnd32s(x))))
                if upd:
                    m.r[ra] = a
            return h
        if base in ("stfdx", "stfsx"):
            s, a, b = R(0), R(1), R(2)
            dbl = base == "stfdx"

            def h(m):
                ea = ((m.r[a] if a else 0) + m.r[b]) & M32
                x = m.f[s][0]
                m.wr(ea, struct.pack(">Q", f2b(x)) if dbl else struct.pack(">I", s2b(rnd32s(x))))
            return h
        if base in ("psq_l", "psq_st"):
            reg = R(0)
            disp, ra = self.ea(ops[1])
            w, qr = int(ops[2], 0), int(ops[3][2:])
            if qr != 0:
                raise Fail("quantised psq")

            def h(m):
                a = ((m.r[ra] if ra else 0) + disp) & M32
                if base == "psq_l":
                    v0 = b2s(int.from_bytes(m.rd(a, 4), "big"))
                    v1 = 1.0 if w else b2s(int.from_bytes(m.rd(a + 4, 4), "big"))
                    m.f[reg] = [v0, v1]
                else:
                    m.wr(a, struct.pack(">I", s2b(rnd32s(m.f[reg][0]))))
                    if not w:
                        m.wr(a + 4, struct.pack(">I", s2b(rnd32s(m.f[reg][1]))))
            return h
        # ---- floating-point arithmetic
        if base in ("fmr", "fneg", "fabs", "fnabs"):
            d, a = R(0), R(1)
            fn = {"fmr": lambda x: x, "fneg": lambda x: -x, "fabs": abs, "fnabs": lambda x: -abs(x)}[base]

            def h(m):
                m.f[d][0] = fn(m.f[a][0])
            return h
        if base in ("fadd", "fsub", "fmul", "fdiv"):
            d, a, b = R(0), R(1), R(2)
            fn = {"fadd": lambda x, y: x + y, "fsub": lambda x, y: x - y, "fmul": lambda x, y: x * y, "fdiv": ddiv}[base]

            def h(m):
                m.f[d][0] = fn(m.f[a][0], m.f[b][0])
            return h
        if base in ("fmadd", "fmsub", "fnmadd", "fnmsub"):
            d, a, c, b = R(0), R(1), R(2), R(3)
            sub = base in ("fmsub", "fnmsub")
            neg = base.startswith("fnm")

            def h(m):
                x = fma_double(m.f[a][0], m.f[c][0], m.f[b][0], sub)
                m.f[d][0] = -x if neg else x
            return h
        if base in ("fadds", "fsubs", "fmuls", "fdivs"):
            d, a, b = R(0), R(1), R(2)

            def h(m):
                x, y = m.f[a][0], m.f[b][0]
                if base == "fadds":
                    res = add_single(x, y, False)
                elif base == "fsubs":
                    res = add_single(x, y, True)
                elif base == "fmuls":
                    res = mul_single(x, y)
                else:
                    res = div_single(x, y)
                m.f[d] = [res, res]
            return h
        if base in ("fmadds", "fmsubs", "fnmadds", "fnmsubs"):
            d, a, c, b = R(0), R(1), R(2), R(3)
            sub = base in ("fmsubs", "fnmsubs")
            neg = base.startswith("fnm")

            def h(m):
                x = fma_exact(m.f[a][0], m.f[c][0], m.f[b][0], sub, rnd32, True)
                x = -x if neg else x
                m.f[d] = [x, x]
            return h
        if base == "frsp":
            d, a = R(0), R(1)

            def h(m):
                x = rnd32s(m.f[a][0])
                m.f[d] = [x, x]
            return h
        if base == "frsqrte":
            d, a = R(0), R(1)

            def h(m):
                m.f[d][0] = frsqrte(m.f[a][0])
            return h
        if base in ("fctiwz", "fctiw"):
            d, a = R(0), R(1)
            trunc = base == "fctiwz"

            def h(m):
                x = m.f[a][0]
                if isnan(x) or isinf(x):
                    v = 0x80000000
                else:
                    fr = Fraction(x)
                    fl = fr.numerator // fr.denominator
                    if trunc:
                        fl = fl + 1 if (fr < 0 and fl != fr) else fl
                    else:
                        rem = fr - fl
                        if rem > Fraction(1, 2) or (rem == Fraction(1, 2) and (fl & 1)):
                            fl += 1
                    v = max(-2 ** 31, min(2 ** 31 - 1, fl)) & M32
                m.f[d][0] = b2f(0xFFF8000000000000 | v)
            return h
        if base in ("fcmpu", "fcmpo"):
            crn = int(ops[0][2:])
            a, b = R(1), R(2)
            sh = 28 - 4 * crn

            def h(m):
                x, y = m.f[a][0], m.f[b][0]
                v = 1 if (isnan(x) or isnan(y)) else 8 if x < y else 4 if x > y else 2
                m.cr = (m.cr & ~(0xF << sh) & M32) | (v << sh)
                m.fpscr = (m.fpscr & ~(0xF << 12)) | (v << 12)
            return h
        # ---- branches
        if base == "blr":
            def h(m):
                if m.lr == END:
                    return -1
                if (m.lr & 0xF0000000) != 0xC0000000:
                    raise Fail("bad lr %x" % m.lr)
                return m.lr - 0xC0000000
            return h
        if base == "b":
            if re.match(r"^_(save|rest)(gpr|fpr)_\d+$", ops[0]):
                raise Fail("tail call of a register save helper")
            t = self.target(ops[0])
            return lambda m: t
        if base == "bl":
            m2 = re.match(r"^_(save|rest)(gpr|fpr)_(\d+)$", ops[0])
            if m2:
                op, kind, n = m2.group(1), m2.group(2), int(m2.group(3))

                def h(m):
                    for i in range(n, 32):
                        if kind == "gpr":
                            a = (m.r[11] + (i - 32) * 4) & M32
                            if op == "save":
                                m.wr(a, m.r[i].to_bytes(4, "big"))
                            else:
                                m.r[i] = int.from_bytes(m.rd(a, 4), "big")
                        else:
                            a = (m.r[11] + (i - 32) * 8) & M32
                            if op == "save":
                                m.wr(a, struct.pack(">Q", f2b(m.f[i][0])))
                            else:
                                m.f[i][0] = b2f(int.from_bytes(m.rd(a, 8), "big"))
                return h
            t = self.target(ops[0])

            def h(m):
                m.lr = 0xC0000000 + pc + 1
                return t
            return h
        if base == "bdnz":
            t = self.target(ops[0])

            def h(m):
                m.ctr = (m.ctr - 1) & M32
                return t if m.ctr != 0 else None
            return h
        mm = re.match(r"^b(lt|gt|eq|so|un|ge|le|ne|ns|nu)(lr)?$", mn)
        if mm:
            c, islr = mm.groups()
            if ops and ops[0].startswith("cr"):
                crn, tgt = int(ops[0][2:]), (ops[1] if len(ops) > 1 else None)
            else:
                crn, tgt = 0, (ops[0] if ops else None)
            bitn, want = COND[c]
            n = 4 * crn + bitn
            if islr:
                def h(m):
                    if ((m.cr >> (31 - n)) & 1) == want:
                        if m.lr == END:
                            return -1
                        return m.lr - 0xC0000000
                return h
            t = self.target(tgt)

            def h(m):
                if ((m.cr >> (31 - n)) & 1) == want:
                    return t
            return h
        raise Fail("unsupported " + mn)


# ============================================================================================================== bench table
# kind: how the call is made in C and in the emulator, and the type of each output word
#   d_d    double f(double)             d_dd   double f(double, double)       d_di   double f(double, int)
#   f_f    float f(float)               f_ff   float f(float, float)
#   frexp  double f(double, int*)       modf   double f(double, double*)      d_ddi  double f(double, double, int)
#   rem    int f(double, double[2])
KINDS = {
    "d_d": "d", "d_dd": "d", "d_di": "d", "f_f": "f", "f_ff": "f", "d_ddi": "d",
    "frexp": "di", "modf": "dd", "rem": "idd",
}


def F(name, kind, retail, dec, nl):
    return dict(name=name, kind=kind, retail=retail, dec=dec, nl=nl)


# $A $B: the double operands, $F $G: the float operands, $N: the int operand
FUNCS = [
    F("sin", "d_d", "fn_800883E8", "fn_800883E8($A)", "sin($A)"),
    F("cos", "d_d", "fn_80087E80", "fn_80087E80($A)", "cos($A)"),
    F("tan", "d_d", "fn_800884C0", "fn_800884C0($A)", "tan($A)"),
    F("acos", "d_d", "fn_80088538", "fn_80088538($A)", "acos($A)"),
    F("log", "d_d", "fn_80088558", "fn_80088558($A)", "log($A)"),
    F("log10", "d_d", "fn_80088578", "fn_80088578($A)", "log10($A)"),
    F("pow", "d_dd", "fn_80088598", "fn_80088598($A,$B)", "pow($A,$B)"),
    F("sinf", "f_f", "fn_80088600", "fn_80088600($F)", "sinf($F)"),
    F("cosf", "f_f", "fn_80088624", "fn_80088624($F)", "cosf($F)"),
    F("tanf", "f_f", "fn_800885DC", "fn_800885DC($F)", "tanf($F)"),
    F("powf", "f_ff", "fn_800885B8", "fn_800885B8($F,$G)", "powf($F,$G)"),
    F("floor", "d_d", "floor", "floor($A)", "floor($A)"),
    F("frexp", "frexp", "frexp", "frexp($A,&e)", "frexp($A,&e)"),
    F("ldexp", "d_di", "ldexp", "ldexp($A,$N)", "ldexp($A,$N)"),
    F("modf", "modf", "modf", "modf($A,&ip)", "modf($A,&ip)"),
    F("copysign", "d_dd", "fn_80087E58", "fn_80087E58($A,$B)", "copysign($A,$B)"),
    F("kernel_cos", "d_dd", "__kernel_cos", "__kernel_cos($A,$B)", "__kernel_cos($A,$B)"),
    F("kernel_sin", "d_ddi", "fn_80087BA4", "fn_80087BA4($A,$B,$N)", "__kernel_sin($A,$B,$N)"),
    F("kernel_tan", "d_ddi", "fn_80087C44", "fn_80087C44($A,$B,$N)", "__kernel_tan($A,$B,$N)"),
    F("rem_pio2", "rem", "__ieee754_rem_pio2", "__ieee754_rem_pio2($A,y)", "__ieee754_rem_pio2($A,y)"),
]
BY_NAME = {f["name"]: f for f in FUNCS}
INTERNAL = {"kernel_cos", "kernel_sin", "kernel_tan", "rem_pio2"}  # fdlibm internals: newlib exports them, glibc does not
ROOT_SYMBOLS = sorted({f["retail"] for f in FUNCS} | {"__ieee754_log", "__ieee754_log10", "__kernel_rem_pio2"})
HARNESS_DECL = """
extern double fn_800883E8(double), fn_80087E80(double), fn_800884C0(double), fn_80088538(double), fn_80088558(double),
    fn_80088578(double), fn_80088598(double, double), fn_80087E58(double, double), __kernel_cos(double, double),
    fn_80087BA4(double, double, int), fn_80087C44(double, double, int);
extern float fn_80088600(float), fn_80088624(float), fn_800885DC(float), fn_800885B8(float, float);
extern double floor(double), ldexp(double, int), frexp(double, int *), modf(double, double *), copysign(double, double);
extern double sin(double), cos(double), tan(double), acos(double), log(double), log10(double), pow(double, double);
extern float sinf(float), cosf(float), tanf(float), powf(float, float);
extern double __kernel_sin(double, double, int), __kernel_tan(double, double, int);
extern int __ieee754_rem_pio2(double, double *);
"""


def harness_source(flavor):
    """C source of the harness: reads records (fn, n, a, b) from stdin, writes the outputs (4 words each) to stdout."""
    key = "dec" if flavor == "dec" else "nl"
    cases = []
    for i, f in enumerate(FUNCS):
        call = f[key]
        for tok, rep in (("$A", "D(in.a)"), ("$B", "D(in.b)"), ("$F", "F(in.a)"), ("$G", "F(in.b)"), ("$N", "in.n")):
            call = call.replace(tok, rep)
        k = f["kind"]
        if k in ("d_d", "d_dd", "d_di", "d_ddi"):
            body = "o.r[0] = U(%s);" % call
        elif k in ("f_f", "f_ff"):
            body = "o.r[0] = UF(%s);" % call
        elif k == "frexp":
            body = "{ int e = 0; double r = %s; o.r[0] = U(r); o.r[1] = (u32)e; }" % call
        elif k == "modf":
            body = "{ double ip = 0; double r = %s; o.r[0] = U(r); o.r[1] = U(ip); }" % call
        else:  # rem
            body = "{ double y[2] = {0, 0}; int n = %s; o.r[0] = (u32)n; o.r[1] = U(y[0]); o.r[2] = U(y[1]); }" % call
        if f["name"] in INTERNAL and flavor == "nl":
            cases.append("#ifndef NO_INTERNAL\n    case %d: %s break;\n#endif" % (i, body))
        else:
            cases.append("    case %d: %s break;" % (i, body))
    return """/* generated by tools/portable/libmcheck.py: libm bench harness (%s) */
typedef unsigned int u32; typedef unsigned long long u64;
%s
typedef struct { u32 fn; int n; u64 a, b; } In;
typedef struct { u64 r[4]; } Out;
static double D(u64 x) { double d; __builtin_memcpy(&d, &x, 8); return d; }
static u64 U(double d) { u64 x; __builtin_memcpy(&x, &d, 8); return x; }
static float F(u64 x) { u32 w = (u32)x; float f; __builtin_memcpy(&f, &w, 4); return f; }
static u64 UF(float f) { u32 w; __builtin_memcpy(&w, &f, 4); return w; }
#if defined(__aarch64__) && defined(BARE)
static long sys3(long n, long a, long b, long c) {
    register long x8 __asm__("x8") = n; register long x0 __asm__("x0") = a;
    register long x1 __asm__("x1") = b; register long x2 __asm__("x2") = c;
    __asm__ volatile("svc 0" : "+r"(x0) : "r"(x8), "r"(x1), "r"(x2) : "memory");
    return x0;
}
static long rd(char *p, long n) { return sys3(63, 0, (long)p, n); }
static long wr(char *p, long n) { return sys3(64, 1, (long)p, n); }
__asm__(".global _start\\n_start:\\n mov x29, #0\\n bl main\\n mov x8, #93\\n svc 0\\n");
#else
extern long read(int, void *, unsigned long); extern long write(int, const void *, unsigned long);
static long rd(char *p, long n) { return read(0, p, n); }
static long wr(char *p, long n) { return write(1, p, n); }
#endif
#define CHUNK 2048
static In in_buf[CHUNK]; static Out out_buf[CHUNK];
static void one(const In in, Out *po) {
    Out o = {{0, 0, 0, 0}};
    switch (in.fn) {
%s
    default: break;
    }
    *po = o;
}
int main(void) {
    for (;;) {
        long want = sizeof(In) * CHUNK, got = 0;
        char *p = (char *)in_buf;
        while (got < want) { long k = rd(p + got, want - got); if (k <= 0) break; got += k; }
        long cnt = got / (long)sizeof(In);
        if (cnt == 0) break;
        for (long i = 0; i < cnt; i++) one(in_buf[i], &out_buf[i]);
        long left = cnt * (long)sizeof(Out); char *q = (char *)out_buf;
        while (left > 0) { long k = wr(q, left); if (k <= 0) return 1; q += k; left -= k; }
        if (got < want) break;
    }
    return 0;
}
""" % (flavor, HARNESS_DECL, "\n".join(cases))


# ============================================================================================================== inputs
def bits(x):
    return struct.unpack("<Q", struct.pack("<d", x))[0]


def fbits(x):
    return struct.unpack("<I", struct.pack("<f", x))[0]


def dbl(b):
    return struct.unpack("<d", struct.pack("<Q", b & M64))[0]


def flt(b):
    return struct.unpack("<f", struct.pack("<I", b & M32))[0]


def f32r(x):
    """x rounded to single (as a Python float)."""
    try:
        return struct.unpack("<f", struct.pack("<f", x))[0]
    except OverflowError:
        return math.copysign(INF, x)


PI = math.pi
SPECIAL_D = [0.0, -0.0, 5e-324, -5e-324, 2.2250738585072014e-308, -2.2250738585072014e-308, 1e-300, 2.0 ** -27, 2.0 ** -28,
             2.0 ** -26, 1.0, -1.0, 0.5, -0.5, 2.0, 3.0, 10.0, 100.0, 1e5, 1e9, 1e22, 1e300, 1.7976931348623157e308, INF, -INF,
             float("nan"), dbl(0x7FF0000000000001), dbl(0xFFF8000000000000), PI / 4, -PI / 4, math.nextafter(PI / 4, 1),
             math.nextafter(PI / 4, 0), PI / 2, -PI / 2, PI, -PI, 3 * PI / 2, 2 * PI, 4 * PI, 0.6744, 0.67434, 0.7, 0.8, 5.0]


def rand_mant_exp(rng, elo, ehi, sign=True):
    """A double with a random mantissa and a binary exponent uniform in [elo, ehi]."""
    e = rng.randint(elo, ehi)
    x = math.ldexp(1.0 + rng.random(), e)
    return -x if (sign and rng.random() < 0.5) else x


def gen_inputs(f, count, seed):
    """[(category, n, a_bits, b_bits)]: the deterministic special values first, then `count` random inputs by category."""
    rng = random.Random("%s/%d" % (f["name"], seed))
    name, kind = f["name"], f["kind"]
    out = []

    def add(cat, a=0.0, b=0.0, n=0, raw=False):
        if kind in ("f_f", "f_ff"):
            out.append((cat, n, fbits(f32r(a)), fbits(f32r(b))))
        elif raw:
            out.append((cat, n, a, b))
        else:
            out.append((cat, n, bits(a), bits(b)))

    def mix(spec):
        """spec: [(weight, category, generator)] -> `count` inputs"""
        tot = sum(w for w, _c, _g in spec)
        for w, cat, g in spec:
            for _ in range(max(1, int(count * w / tot))):
                g(cat)

    U = rng.uniform
    if name in ("sin", "cos", "tan", "sinf", "cosf", "tanf"):
        fl = name.endswith("f")
        if name == "tanf":
            # the port's C_MTXLightPerspective: tanf(fov_y * 0.5f * (float)(M_PI / 180.0)), fov_y in degrees
            for _ in range(max(1, count // 10)):
                add("fov", f32r(f32r(f32r(U(10, 150)) * 0.5) * f32r(PI / 180.0)))
        for x in SPECIAL_D:
            add("special", x)
        for k in range(-60, 61):
            add("special", k * PI / 2)
            add("special", math.nextafter(k * PI / 2, 1e9))
        if fl:
            for x in (3.4028234663852886e38, 1e30, 65536.0, 1e10, 8388608.0, 1.17549435e-38, 1e-45, 6.28318530718):
                add("special", x)
        mix([(5, "tiny", lambda c: add(c, rand_mant_exp(rng, -1074 if not fl else -149, -27))),
             (25, "small", lambda c: add(c, U(-PI / 4, PI / 4))),
             (25, "angle", lambda c: add(c, U(-4 * PI, 4 * PI))),
             (15, "wide", lambda c: add(c, U(-1e4, 1e4))),
             (15, "medium", lambda c: add(c, rand_mant_exp(rng, 0, 20 if not fl else 20))),
             (0 if fl else 10, "huge", lambda c: add(c, rand_mant_exp(rng, 21, 1023))),
             (5 if fl else 0, "huge", lambda c: add(c, rand_mant_exp(rng, 21, 127)))])
    elif name == "acos":
        for x in (0.0, -0.0, 1.0, -1.0, 0.5, -0.5, math.nextafter(1.0, 0), math.nextafter(-1.0, 0), math.nextafter(1.0, 2),
                  1.0000000001, 2.0, -2.0, INF, -INF, float("nan"), 1e-300, 2.0 ** -57, 2.0 ** -58, -2.0 ** -57, 2.0 ** -56,
                  math.nextafter(0.5, 0), math.nextafter(0.5, 1), math.nextafter(-0.5, 0), math.nextafter(-0.5, -1),
                  0.9999999999, -0.9999999999, 5e-324, 0.75, -0.75, 0.25):
            add("special", x)
        mix([(45, "all", lambda c: add(c, U(-1, 1))),
             (10, "pos", lambda c: add(c, U(0.5, 1))),
             (10, "neg", lambda c: add(c, U(-1, -0.5))),
             (15, "near1", lambda c: add(c, (1 if rng.random() < .5 else -1) * (1 - math.ldexp(rng.random(), -rng.randint(1, 52))))),
             (10, "tiny", lambda c: add(c, rand_mant_exp(rng, -1074, -30))),
             (5, "out", lambda c: add(c, (1 if rng.random() < .5 else -1) * U(1, 3))),
             (5, "game", lambda c: add(c, f32r(U(-1, 1))))])
    elif name in ("log", "log10"):
        for x in (0.0, -0.0, 1.0, 2.0, 0.5, math.e, 10.0, 100.0, 1000.0, 1e-300, 5e-324, 2.2250738585072014e-308,
                  1.7976931348623157e308, INF, -INF, -1.0, float("nan"), 0.99999, 1.00001, math.nextafter(1.0, 2),
                  math.nextafter(1.0, 0), 1e-10, 1e10, 3.0, 7.0, 0.1, 0.3, 4294967296.0):
            add("special", x)
        for k in range(-307, 309):
            add("pow10", float("1e%d" % k))
        for k in range(-1074, 1024, 7):
            add("pow2", math.ldexp(1.0, k))
        for k in range(0, 256):
            add("game", f32r(k / 255.0))
            add("game", f32r(k / 127.0))
        mix([(30, "logu", lambda c: add(c, rand_mant_exp(rng, -1022, 1023, False))),
             (25, "near1", lambda c: add(c, 1 + (1 if rng.random() < .5 else -1) * math.ldexp(rng.random(), -rng.randint(1, 50)))),
             (20, "unit", lambda c: add(c, U(0, 1))),
             (15, "mid", lambda c: add(c, U(1, 1000))),
             (5, "subnormal", lambda c: add(c, math.ldexp(rng.random(), -1022))),
             (5, "neg", lambda c: add(c, -U(0, 100)))])
    elif name == "pow":
        xs = [0.0, -0.0, 1.0, -1.0, 2.0, 0.5, 10.0, INF, -INF, float("nan"), 1e-300, 5e-324, 1e300, -2.0, 3.5, 5.0, 0.25, 1.5, 4.0]
        ys = [0.0, -0.0, 1.0, -1.0, 0.5, -0.5, 2.0, 3.0, -3.0, 1e10, 1e300, INF, -INF, float("nan"), 100.0, -100.0, 1075.0,
              -1075.0, 2.0 ** 31, 2.0 ** 53, 1.5, 0.333, 10.0, -2.0]
        for x in xs:
            for y in ys:
                add("special", x, y)
        for k in range(-330, 331):
            add("pow5", 5.0, float(k))
        mix([(20, "unit", lambda c: add(c, U(0, 1), U(-4, 4))),
             (20, "mid", lambda c: add(c, U(0, 100), U(-8, 8))),
             (15, "wide", lambda c: add(c, rand_mant_exp(rng, -996, 996, False), U(-3, 3))),
             (10, "int", lambda c: add(c, U(-10, 10), float(rng.randint(-10, 10)))),
             (10, "half", lambda c: add(c, rand_mant_exp(rng, -60, 60, False), 0.5)),
             (5, "square", lambda c: add(c, U(0, 1e3), 2.0)),
             (10, "overflow", lambda c: add(c, U(1, 1e3), U(100, 1100) * (1 if rng.random() < .5 else -1))),
             (10, "game", lambda c: add(c, f32r(U(0, 4)), f32r(U(0, 4))))])
    elif name == "powf":
        for x in (0.0, 1.0, 2.0, 0.5, 10.0, INF, float("nan"), 3.0):
            for y in (0.0, 1.0, -1.0, 0.5, 2.0, 3.5, INF, float("nan")):
                add("special", x, y)
        mix([(40, "unit", lambda c: add(c, U(0, 1), U(-4, 4))),
             (40, "mid", lambda c: add(c, U(0, 100), U(-8, 8))),
             (20, "wide", lambda c: add(c, rand_mant_exp(rng, -100, 100, False), U(-3, 3)))])
    elif name == "floor":
        for x in SPECIAL_D + [1.5, -1.5, 2.5, -2.5, 0.9999999999999999, -0.9999999999999999, 4503599627370496.0, 4503599627370495.5,
                              -4503599627370495.5, 9007199254740992.0, 2147483648.0, -2147483649.5, 1e15 + 0.5]:
            add("special", x)
        mix([(30, "small", lambda c: add(c, U(-100, 100))),
             (20, "int", lambda c: add(c, float(rng.randint(-10 ** 6, 10 ** 6)))),
             (15, "half", lambda c: add(c, rng.randint(-1000, 1000) + 0.5)),
             (25, "wide", lambda c: add(c, rand_mant_exp(rng, -60, 1023))),
             (10, "subnormal", lambda c: add(c, math.ldexp(rng.random(), -1022)))])
    elif name in ("frexp", "modf"):
        for x in SPECIAL_D + [1.5, -1.5, 2.5, 1e15 + 0.5, 4503599627370495.5]:
            add("special", x)
        mix([(40, "small", lambda c: add(c, U(-100, 100))),
             (40, "wide", lambda c: add(c, rand_mant_exp(rng, -1022, 1023))),
             (10, "int", lambda c: add(c, float(rng.randint(-10 ** 6, 10 ** 6)))),
             (10, "subnormal", lambda c: add(c, math.ldexp(rng.random(), -1022)))])
    elif name == "ldexp":
        for x in (0.0, -0.0, 1.0, -1.0, 1.5, 5e-324, 2.2250738585072014e-308, 1.7976931348623157e308, INF, -INF, float("nan"),
                  3.0, 0.1):
            for n in (0, 1, -1, 10, -10, 1023, 1024, -1022, -1023, -1074, -1075, 2000, -2000, 2200, -2200, 100000, -100000):
                add("special", x, 0.0, n)
        mix([(40, "small", lambda c: add(c, rand_mant_exp(rng, -10, 10), 0.0, rng.randint(-60, 60))),
             (30, "wide", lambda c: add(c, rand_mant_exp(rng, -1022, 1023), 0.0, rng.randint(-2200, 2200))),
             (30, "subnormal", lambda c: add(c, rand_mant_exp(rng, -60, 60), 0.0, rng.randint(-1100, -980)))])
    elif name == "copysign":
        sp = SPECIAL_D[:30]
        for x in sp:
            for y in (0.0, -0.0, 1.0, -1.0, INF, -INF, float("nan")):
                add("special", x, y)
        mix([(100, "rand", lambda c: add(c, rand_mant_exp(rng, -1022, 1023), rand_mant_exp(rng, -10, 10)))])
    elif name == "kernel_cos":
        for x in (0.0, -0.0, 5e-324, 1e-10, 2.0 ** -27, 2.0 ** -28, 0.3, 0.30000001, 0.6, 0.7853981633974483, -0.7853981633974483,
                  0.78125, 0.7890625):
            for y in (0.0, 1e-18, -1e-18):
                add("special", x, y)
        mix([(40, "small", lambda c: (lambda x: add(c, x, x * rng.uniform(-1, 1) * 2.0 ** -53))(U(-0.3, 0.3))),
             (40, "wide", lambda c: (lambda x: add(c, x, x * rng.uniform(-1, 1) * 2.0 ** -53))(U(-PI / 4, PI / 4))),
             (10, "noy", lambda c: add(c, U(-PI / 4, PI / 4), 0.0)),
             (10, "tiny", lambda c: add(c, rand_mant_exp(rng, -1074, -20), 0.0))])
    elif name in ("kernel_sin", "kernel_tan"):
        ivals = (0, 1) if name == "kernel_sin" else (1, -1)
        for x in (0.0, -0.0, 5e-324, 1e-10, 2.0 ** -27, 2.0 ** -28, 0.3, 0.6744, 0.67435, 0.7, 0.7853981633974483, -0.7853981633974483):
            for iy in ivals:
                for y in ((0.0,) if (name == "kernel_sin" and iy == 0) else (0.0, 1e-18, -1e-18)):
                    add("special", x, y, iy)
        mix([(40, "small", lambda c: (lambda x: add(c, x, x * rng.uniform(-1, 1) * 2.0 ** -53, rng.choice(ivals)))(U(-0.3, 0.3))),
             (40, "wide", lambda c: (lambda x: add(c, x, x * rng.uniform(-1, 1) * 2.0 ** -53, rng.choice(ivals)))(U(-PI / 4, PI / 4))),
             (10, "noy", lambda c: add(c, U(-PI / 4, PI / 4), 0.0, rng.choice(ivals))),
             (10, "tiny", lambda c: add(c, rand_mant_exp(rng, -1074, -20), 0.0, rng.choice(ivals)))])
    elif name == "rem_pio2":
        for x in SPECIAL_D + [k * PI / 2 for k in range(-20, 21)] + [1647099.3, 1647099.4, 2.0 ** 20 * PI / 2]:
            if math.isfinite(x):
                add("special", x)
        mix([(30, "angle", lambda c: add(c, U(-4 * PI, 4 * PI))),
             (30, "medium", lambda c: add(c, rand_mant_exp(rng, -1, 20))),
             (30, "huge", lambda c: add(c, rand_mant_exp(rng, 21, 1023))),
             (10, "near", lambda c: add(c, (rng.randint(-2000, 2000) * PI / 2) * (1 + rng.uniform(-1, 1) * 2.0 ** -40)))])
    else:
        raise KeyError(name)
    return out


# ============================================================================================================== retail
class Retail:
    """The retail libm cluster in one emulated program."""

    def __init__(self, version="GFZE01"):
        asmdir = REPO / "build" / version / "asm" / "dol"
        names = ["fn_800883E8", "fn_80087E80", "fn_800884C0", "fn_80087BA4", "fn_80087C44", "__ieee754_rem_pio2", "__kernel_cos",
                 "__kernel_rem_pio2", "fn_8008596C", "fn_80086008", "__ieee754_log", "__ieee754_log10", "floor", "frexp", "ldexp",
                 "modf", "fn_80087E58", "fn_80088538", "fn_80088558", "fn_80088578", "fn_80088598", "fn_800885B8"]
        self.files = [asmdir / (n + ".s") for n in names]
        missing = [str(p) for p in self.files if not p.exists()]
        if missing:
            raise SystemExit("retail asm missing (run the build first): " + ", ".join(missing[:3]))
        insns, labels = load_asm(self.files)
        symbols = read_symbols(REPO / "config" / version / "symbols.txt")
        dol = REPO / "build" / version / "main.dol"
        if not dol.exists():
            dol = REPO / "orig" / version / "sys" / "main.dol"
        self.dol = dol
        self.regions = load_dol(dol)
        self.prog = Prog(insns, labels, symbols)
        h = hashlib.sha1()
        for p in self.files + [dol]:
            h.update(p.read_bytes())
        h.update(str(VERSION).encode())
        self.digest = h.hexdigest()[:16]

    def run(self, f, n, a, b):
        """Outputs (list of ints, as the harness reports them) of the retail function for one input."""
        k = f["kind"]
        m = Machine(self.prog, self.regions)
        ptr = 0x20000000 + 0x100
        if k in ("f_f", "f_ff"):
            m.f[1] = [flt(a), flt(a)]
            m.f[2] = [flt(b), flt(b)]
        else:
            m.f[1][0] = dbl(a)
            m.f[2][0] = dbl(b)
        if k in ("d_di", "d_ddi"):
            m.r[3] = n & M32
        if k in ("frexp", "modf", "rem"):
            m.r[3] = ptr
        m.run(f["retail"])
        x = m.f[1][0]
        if k in ("d_d", "d_dd", "d_di", "d_ddi"):
            return [bits(x)]
        if k in ("f_f", "f_ff"):
            return [fbits(rnd32s(x))]
        if k == "frexp":
            return [bits(x), int.from_bytes(m.rd(ptr, 4), "big")]
        if k == "modf":
            return [bits(x), bits(b2f(int.from_bytes(m.rd(ptr, 8), "big")))]
        return [m.r[3], bits(b2f(int.from_bytes(m.rd(ptr, 8), "big"))), bits(b2f(int.from_bytes(m.rd(ptr + 8, 8), "big")))]


_RETAIL = None


def _retail_worker(args):
    global _RETAIL
    if _RETAIL is None:
        _RETAIL = Retail()
    fname, rows = args
    f = BY_NAME[fname]
    res = []
    for n, a, b in rows:
        try:
            res.append(_RETAIL.run(f, n, a, b))
        except Fail as e:
            res.append(["fail", str(e)])
        except (OverflowError, ValueError, ZeroDivisionError, struct.error) as e:
            res.append(["fail", "arith " + repr(e)])
    return res


def retail_results(f, inputs, jobs, use_cache, cache_dir):
    """[outputs or ['fail', why]] per input, cached by (retail digest, input)."""
    ret = Retail()
    path = cache_dir / ("retail_%s.json" % f["name"])
    cache = {}
    if use_cache and path.exists():
        try:
            d = json.loads(path.read_text())
            if d.get("digest") == ret.digest:
                cache = d["rows"]
        except (ValueError, KeyError):
            cache = {}
    keys = ["%d:%x:%x" % (n, a, b) for _c, n, a, b in inputs]
    todo = sorted({k for k in keys if k not in cache})
    if todo:
        rows = []
        for k in todo:
            n, a, b = k.split(":")
            rows.append((int(n), int(a, 16), int(b, 16)))
        step = max(1, min(64, len(rows) // (jobs * 4) + 1))
        chunks = [(f["name"], rows[i:i + step]) for i in range(0, len(rows), step)]
        if jobs > 1:
            with concurrent.futures.ProcessPoolExecutor(max_workers=jobs) as ex:
                parts = list(ex.map(_retail_worker, chunks))
        else:
            parts = [_retail_worker(c) for c in chunks]
        flat = [r for p in parts for r in p]
        for k, r in zip(todo, flat):
            cache[k] = r
        cache_dir.mkdir(parents=True, exist_ok=True)
        path.write_text(json.dumps({"digest": ret.digest, "rows": cache}))
    return [cache[k] for k in keys]


# ============================================================================================================== builds
def sh(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, **kw)


def port_dir(arg):
    p = arg or os.environ.get("FZGX_PORT") or str(REPO / ".fzgx/portable/port")
    return Path(p).resolve()


class Builder:
    def __init__(self, a):
        self.a = a
        self.port = port_dir(a.port)
        self.dk = Path(os.environ.get("DEVKITA64", "/opt/devkitpro/devkitA64")) / "bin"
        self.gcc64 = str(self.dk / "aarch64-none-elf-gcc")
        self.nm64 = str(self.dk / "aarch64-none-elf-nm")
        self.qemu = "qemu-aarch64-static"
        self.root = REPO / ".fzgx" / "portable" / "libmcheck_build"
        if a.overlay:
            self.root = self.root / ("overlay_" + hashlib.sha1(str(Path(a.overlay).resolve()).encode()).hexdigest()[:8])
        self.version = a.version
        import portflags
        self.nx = portflags.nx_arch()  # -march ... -fPIE: it selects newlib's `pic` multilib, the port's libm
        self.inc = REPO / ".fzgx" / "portable" / "port_include" / a.version
        self.owner = None
        self.msgs = []

    # ---- sources
    def owners(self):
        if self.owner is None:
            self.owner = {}
            for u in json.loads((REPO / "config/GFZE01/units.json").read_text()):
                if u.get("asm"):
                    continue
                src = u.get("tu") or u["source"]
                for s in u.get("symbols", []):
                    self.owner.setdefault(s, src)
        return self.owner

    def flags(self, arch):
        import portflags
        if arch == "a64":
            fl = portflags.gcc_flags("aarch64", self.version, self.port)
        else:
            fl = portflags.gcc_flags("host", self.version) + portflags.version_defines(self.version) + portflags.intrinsics(self.port)
            fl = [f for f in fl if f != "-w"] + ["-w"]
            fl += ["-O2", "-g0", "-fcommon", "-fno-builtin"]
            # x86: contraction off (the macros alone must give retail's bits); x86f: GCC's default contraction with FMA hardware
            # (what a host with fused multiply-add would do to code that is not pinned)
            fl += ["-mfma", "-ffp-contract=fast"] if arch == "x86f" else ["-ffp-contract=off"]
            fl += shlex.split(self.a.x86_flags or "")
        return fl + ["-I", str(REPO / "include"), "-I", str(self.inc)]

    def ensure_include(self):
        if not (self.inc / "sdk_addresses.h").exists():
            src = REPO / "build" / self.version / "include" / "sdk_addresses.h"
            if not src.exists():
                raise SystemExit("run configure.py first (build/%s/include/sdk_addresses.h)" % self.version)
            self.inc.mkdir(parents=True, exist_ok=True)
            (self.inc / "sdk_addresses.h").write_bytes(src.read_bytes())

    def compile(self, arch, src_rel):
        """Object of src/<src_rel> for arch (cached by flags and the bytes of every file the compile read)."""
        cc = self.gcc64 if arch == "a64" else "gcc"
        nm_arch = arch
        out = self.root / arch / (src_rel.replace("/", "__")[:-2] + ".o")
        meta = out.with_suffix(".json")
        flags = self.flags(arch)
        out.parent.mkdir(parents=True, exist_ok=True)
        key = {"flags": flags, "cc": cc, "tool": VERSION,
               "src": str(Path(self.a.overlay) / src_rel) if self.a.overlay and (Path(self.a.overlay) / src_rel).exists() else None}
        if out.exists() and meta.exists() and not self.a.no_cache:
            try:
                m = json.loads(meta.read_text())
                if m["key"] == key and all(hashlib.sha1(Path(p).read_bytes()).hexdigest() == h
                                           for p, h in m["deps"].items() if Path(p).exists()) \
                        and all(Path(p).exists() for p in m["deps"]):
                    return out, m["syms"], None
            except (ValueError, KeyError, OSError):
                pass
        dep = out.with_suffix(".d")
        src = REPO / "src" / src_rel
        if self.a.overlay and (Path(self.a.overlay) / src_rel).exists():
            src = Path(self.a.overlay) / src_rel
        r = sh([cc] + flags + ["-MMD", "-MF", str(dep), "-c", str(src), "-o", str(out)])
        if r.returncode:
            return None, None, "compile %s [%s]: %s" % (src_rel, arch, "\n".join(r.stderr.splitlines()[:8]))
        deps = {}
        txt = dep.read_text().replace("\\\n", " ")
        for tok in txt.split(":", 1)[1].split():
            p = os.path.realpath(tok)
            if os.path.isfile(p):
                deps[p] = hashlib.sha1(Path(p).read_bytes()).hexdigest()
        nm = self.nm64 if arch == "a64" else "nm"
        syms = {"def": [], "undef": []}
        for ln in sh([nm, "-P", "-g", str(out)]).stdout.splitlines():
            p = ln.split()
            if len(p) >= 2:
                (syms["undef"] if p[1] == "U" else syms["def"]).append((p[0], p[1]))
        meta.write_text(json.dumps({"key": key, "deps": deps, "syms": syms}))
        return out, syms, None

    def closure(self, arch):
        """Objects of the decomp libm and of every unit they reference (data, helpers): {src: (obj, syms)} and errors."""
        owners = self.owners()
        todo = [owners[s] for s in ROOT_SYMBOLS if s in owners]
        done, errs = {}, []
        while todo:
            batch = []
            for s in todo:
                if s not in done and s not in batch:
                    batch.append(s)
            todo = []
            with concurrent.futures.ThreadPoolExecutor(max_workers=self.a.jobs) as ex:
                results = list(ex.map(lambda s: (s, self.compile(arch, s)), batch))
            for s, (obj, syms, err) in results:
                done[s] = (obj, syms)
                if err:
                    errs.append(err)
                    continue
                for n, _t in syms["undef"]:
                    o = owners.get(n)
                    if o and o not in done and o not in batch and o not in todo:
                        todo.append(o)
        return done, errs

    def libc_syms(self):
        libdir = Path(sh([self.gcc64] + self.nx + ["-print-file-name=libc.a"]).stdout.strip()).parent
        out = set()
        for lib in ("libc.a", "libm.a"):
            p = libdir / lib
            if p.exists():
                for ln in sh([self.nm64, "-P", "-g", "--defined-only", str(p)]).stdout.splitlines():
                    q = ln.split()
                    if len(q) >= 2 and not ln.endswith(":") and q[1].upper() in "TDBRGSVWCI":
                        out.add(q[0])
        return out

    # ---- executables
    def exe(self, column):
        """Path of the executable for a column (building it), or (None, why)."""
        a = self.a
        arch = "a64" if column in ("a64", "port", "newlib") else ("x86f" if column == "x86f" else "x86")
        flavor = "nl" if column in ("newlib", "glibc") else "dec"
        d_arch = arch
        d = self.root / column
        d.mkdir(parents=True, exist_ok=True)
        hsrc = d / "harness.c"
        text = harness_source(flavor)
        if not hsrc.exists() or hsrc.read_text() != text:
            hsrc.write_text(text)
        objs = []
        if flavor == "dec":
            done, errs = self.closure(arch)
            if errs:
                return None, "; ".join(errs[:2])
            drop = set()
            if column == "port":
                lib = self.libc_syms()
                for s, (obj, syms) in done.items():
                    if any(n in lib and t.upper() in "TDBRGSI" for n, t in syms["def"]):
                        drop.add(s)
                self.dropped = sorted(drop)
            self.closure_srcs = sorted(done)
            objs = [str(obj) for s, (obj, _syms) in sorted(done.items()) if s not in drop]
        ho = d / "harness.o"
        if arch == "a64":
            cc = [self.gcc64] + self.nx + ["-O1", "-fno-builtin", "-ffp-contract=off", "-fno-math-errno", "-DBARE=1", "-w", "-c", str(hsrc), "-o", str(ho)]
            r = sh(cc)
            if r.returncode:
                return None, "harness: " + r.stderr[:300]
            exe = d / "bench"
            r = sh([self.gcc64] + self.nx + ["-static", "-nostartfiles", "-Wl,--gc-sections", "-o", str(exe), str(ho)] + objs + ["-lm"])
        else:
            cc = ["gcc", "-O1", "-fno-builtin", "-ffp-contract=off", "-fno-math-errno", "-w"] + (["-DNO_INTERNAL=1"] if column == "glibc" else []) + ["-c", str(hsrc), "-o", str(ho)]
            r = sh(cc)
            if r.returncode:
                return None, "harness: " + r.stderr[:300]
            exe = d / "bench"
            r = sh(["gcc", "-o", str(exe), str(ho)] + objs + ["-lm"])
        if r.returncode:
            return None, "link %s: %s" % (column, "\n".join(r.stderr.splitlines()[:6]))
        return exe, None

    def run_exe(self, column, exe, recs):
        data = b"".join(struct.pack("<IiQQ", i, n, a, b) for i, n, a, b in recs)
        cmd = ([self.qemu, str(exe)] if column in ("a64", "port", "newlib") else [str(exe)])
        r = subprocess.run(cmd, input=data, capture_output=True, timeout=1800)
        if r.returncode:
            return None, "run %s exited %d: %s" % (column, r.returncode, r.stderr[:200].decode(errors="replace"))
        out = r.stdout
        if len(out) != 32 * len(recs):
            return None, "run %s: %d bytes for %d records" % (column, len(out), len(recs))
        return [list(struct.unpack_from("<4Q", out, 32 * i)) for i in range(len(recs))], None


# ============================================================================================================== compare
def is_nan_bits(v, t):
    if t == "d":
        return (v & 0x7FF0000000000000) == 0x7FF0000000000000 and (v & 0x000FFFFFFFFFFFFF) != 0
    if t == "f":
        return (v & 0x7F800000) == 0x7F800000 and (v & 0x007FFFFF) != 0
    return False


def is_special_bits(v, t):
    """NaN or infinity."""
    return (v & 0x7FF0000000000000) == 0x7FF0000000000000 if t == "d" else (v & 0x7F800000) == 0x7F800000


def ordered(v, t):
    if t == "d":
        return v ^ M64 if v >> 63 else v | (1 << 63)
    return (v ^ M32 if v >> 31 else v | (1 << 31))


def fields(kind):
    return {"d": "d", "f": "f", "di": "di", "dd": "dd", "idd": "idd"}[KINDS[kind]]


def compare(kind, ref, got):
    """(equal, max ulp distance over the double/float fields, which field differs first)."""
    ts = fields(kind)
    ulp = 0
    first = None
    for i, t in enumerate(ts):
        r, g = ref[i], got[i]
        if t == "i":
            r &= M32
            g &= M32
        if is_nan_bits(r, t) and is_nan_bits(g, t):
            continue
        if r != g:
            if first is None:
                first = i
            if t in "df" and not is_special_bits(r, t) and not is_special_bits(g, t):
                ulp = max(ulp, abs(ordered(r, t) - ordered(g, t)))
            elif ulp == 0:
                ulp = -1
    return first is None, ulp, first


def shown(kind, ins, outs):
    ts = fields(kind)
    a, b = ins[1], ins[2]
    if kind in ("f_f", "f_ff"):
        ia = "%r" % flt(a) + ("" if kind == "f_f" else ", %r" % flt(b))
    elif kind in ("d_dd", "d_ddi"):
        ia = "%r, %r" % (dbl(a), dbl(b))
    else:
        ia = "%r" % dbl(a)
    if kind in ("d_di", "d_ddi"):
        ia += ", n=%d" % ins[0]
    vals = []
    for i, t in enumerate(ts):
        v = outs[i]
        vals.append("%r" % (dbl(v) if t == "d" else flt(v) if t == "f" else _s32(v & M32)))
    return "(%s) -> %s" % (ia, ", ".join(vals))


def call_sites(version):
    """{symbol: number of `bl symbol` in the split asm of the build}: how much the game uses each libm entry."""
    want = {f["retail"] for f in FUNCS}
    out = {}
    pat = re.compile(r"\tbl (\w+)\s*$", re.M)
    for p in glob.glob(str(REPO / "build" / version / "asm" / "**" / "*.s"), recursive=True):
        try:
            txt = Path(p).read_text()
        except OSError:
            continue
        for m in pat.finditer(txt):
            if m.group(1) in want:
                out[m.group(1)] = out.get(m.group(1), 0) + 1
    return out


def load_triage():
    p = HERE / "libmcheck_triage.json"
    if not p.exists():
        return []
    rows = json.loads(p.read_text())
    for r in rows:
        if not r.get("why"):
            raise SystemExit("libmcheck_triage.json: a row without `why`: %r" % r)
    return rows


def triaged(rows, fn, col):
    for r in rows:
        if r.get("fn") in (fn, "*") and r.get("col") in (None, col):
            return r["why"]
    return None


# ============================================================================================================== selftest
def selftest():
    rng = random.Random(1)
    bad = 0
    for _ in range(2000):
        a, c, b = (rng.uniform(-1, 1) * 2.0 ** rng.randint(-30, 30) for _ in range(3))
        for sub in (False, True):
            x, y = fma_double(a, c, b, sub), fma_exact(a, c, b, sub, rnd64, False)
            if f2b(x) != f2b(y):
                bad += 1
    print("selftest: fma_double vs rational fma: %d differences in 4000" % bad)
    # frsqrte of exact squares against the closed form of the table
    ok = frsqrte(4.0) == b2f(f2b(frsqrte(4.0))) and abs(frsqrte(4.0) - 0.5) < 0.5 * 2.0 ** -5
    print("selftest: frsqrte(4) = %r (%s)" % (frsqrte(4.0), "ok" if ok else "FAIL"))
    ret = Retail()
    # copysign, floor, frexp, modf have exact closed forms
    checks = [("copysign", lambda a, b: math.copysign(a, b)), ("floor", lambda a, b: math.floor(a) if math.isfinite(a) else a)]
    for fn, ref in checks:
        f = BY_NAME[fn]
        n = bad2 = 0
        for _c, nn, a, b in gen_inputs(f, 300, 5):
            r = ret.run(f, nn, a, b)
            e = ref(dbl(a), dbl(b))
            if isnan(e) and is_nan_bits(r[0], "d"):
                continue
            n += 1
            if isinstance(e, int):
                e = float(e)
            if r[0] != bits(e) and not (e == 0 and dbl(r[0]) == 0):
                bad2 += 1
        print("selftest: retail %s vs closed form: %d/%d" % (fn, n - bad2, n))
        bad += bad2
    f = BY_NAME["frexp"]
    n = bad2 = 0
    for _c, nn, a, b in gen_inputs(f, 300, 5):
        x = dbl(a)
        if not math.isfinite(x):
            continue
        r = ret.run(f, nn, a, b)
        m, e = math.frexp(x)
        n += 1
        if r[0] != bits(m) or _s32(r[1]) != e:
            bad2 += 1
    print("selftest: retail frexp vs closed form: %d/%d" % (n - bad2, n))
    bad += bad2
    return bad


# ============================================================================================================== main
ALL_COLUMNS = ["x86", "x86f", "a64", "port", "newlib", "glibc"]


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--only")
    ap.add_argument("--count", type=int, default=1500)
    ap.add_argument("--seed", type=int, default=1)
    ap.add_argument("--json")
    ap.add_argument("--md")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--columns", default=",".join(ALL_COLUMNS))
    ap.add_argument("--no-cache", action="store_true")
    ap.add_argument("--show-mismatches", type=int, default=3)
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--selftest", action="store_true")
    ap.add_argument("--x86-flags", default="")
    ap.add_argument("--overlay", help="directory of replacement sources (<DIR>/dol/__ieee754_log.c ...) compiled instead of src/: "
                    "try a fix before touching the tree")
    ap.add_argument("--rev", help="measure the sources of src/dol at a git revision (HEAD, a commit): exported from git, the "
                    "headers stay the working tree's")
    ap.add_argument("--port")
    ap.add_argument("--version", default="GFZE01")
    a = ap.parse_args()
    if a.rev:
        if a.overlay:
            raise SystemExit("--rev and --overlay are exclusive")
        sha = sh(["git", "-C", str(REPO), "rev-parse", "--verify", a.rev + "^{commit}"]).stdout.strip()
        if not sha:
            raise SystemExit("unknown revision " + a.rev)
        dest = REPO / ".fzgx" / "portable" / "libmcheck_build" / ("src_" + sha[:12])
        if not (dest / "src" / "dol").is_dir():
            dest.mkdir(parents=True, exist_ok=True)
            arc = subprocess.run(["git", "-C", str(REPO), "archive", sha, "src/dol"], capture_output=True)
            if arc.returncode:
                raise SystemExit("git archive failed: " + arc.stderr.decode()[:200])
            subprocess.run(["tar", "-x", "-C", str(dest)], input=arc.stdout, check=True)
        a.overlay = str(dest / "src")
        a.rev_sha = sha[:12]
    else:
        a.rev_sha = None
    if a.list:
        for f in FUNCS:
            print("%-11s %-6s retail %s" % (f["name"], f["kind"], f["retail"]))
        return 0
    if a.selftest and selftest():
        print("selftest FAILED")
        return 2
    funcs = [f for f in FUNCS if not a.only or a.only in f["name"]]
    if not funcs:
        raise SystemExit("no function matches --only %s" % a.only)
    cols = [c for c in a.columns.split(",") if c]
    cache_dir = REPO / ".fzgx" / "portable" / "libmcheck_cache"
    b = Builder(a)
    b.ensure_include()
    triage = load_triage()
    exes, notes = {}, {}
    for c in cols:
        if c in ("a64", "port", "newlib") and not (os.path.exists(b.gcc64) and sh(["which", b.qemu]).returncode == 0):
            notes[c] = "devkitA64 or qemu-aarch64-static not found"
            continue
        exe, err = b.exe(c)
        if err:
            notes[c] = err
            print("column %s unavailable: %s" % (c, err), file=sys.stderr)
        else:
            exes[c] = exe
    dropped = getattr(b, "dropped", [])
    dirty = []
    if not a.overlay and getattr(b, "closure_srcs", None):
        st = sh(["git", "-C", str(REPO), "status", "--porcelain", "--"] + ["src/" + x for x in b.closure_srcs]).stdout
        dirty = sorted(ln[3:].removeprefix("src/") for ln in st.splitlines())
    t0 = time.time()
    results = []
    for f in funcs:
        inputs = gen_inputs(f, a.count, a.seed)
        ref = retail_results(f, inputs, a.jobs, not a.no_cache, cache_dir)
        valid = [i for i, r in enumerate(ref) if r and r[0] != "fail"]
        emu_fail = len(inputs) - len(valid)
        recs = [(FUNCS.index(f), inputs[i][1], inputs[i][2], inputs[i][3]) for i in valid]
        row = dict(fn=f["name"], kind=f["kind"], retail=f["retail"], inputs=len(valid), emu_fail=emu_fail, cols={})
        fails = [ref[i][1] for i in range(len(inputs)) if ref[i] and ref[i][0] == "fail"]
        if fails:
            row["emu_fail_why"] = sorted(set(fails))[:3]
        for c, exe in exes.items():
            if c == "glibc" and f["name"] in INTERNAL:
                row["cols"][c] = dict(na="glibc has no fdlibm internals")
                continue
            got, err = b.run_exe(c, exe, recs)
            if err:
                row["cols"][c] = dict(error=err)
                continue
            exact, worst, special, cats, mism = 0, 0, 0, {}, []
            for j, i in enumerate(valid):
                ok, ulp, _fi = compare(f["kind"], ref[i], got[j])
                if ulp < 0:
                    special += 1
                    ulp = 0
                cat = inputs[i][0]
                cc = cats.setdefault(cat, [0, 0])
                cc[1] += 1
                if ok:
                    exact += 1
                    cc[0] += 1
                else:
                    worst = max(worst, ulp)
                    if len(mism) < a.show_mismatches:
                        mism.append(dict(cat=cat, input=shown(f["kind"], (inputs[i][1], inputs[i][2], inputs[i][3]), ref[i]).split(" -> ")[0],
                                         retail=shown(f["kind"], (inputs[i][1], inputs[i][2], inputs[i][3]), ref[i]).split(" -> ")[1],
                                         got=shown(f["kind"], (inputs[i][1], inputs[i][2], inputs[i][3]), got[j]).split(" -> ")[1], ulp=ulp))
            n = len(valid)
            ut = ("max %d ulp" % worst) if worst else ""
            if special:
                ut += (", " if ut else "") + "%d nan/inf/int" % special
            row["cols"][c] = dict(exact=exact, total=n, pct=(100.0 * exact / n if n else 0.0), max_ulp=worst, special=special,
                                  ulp_text=ut or "-",
                                  categories={k: v for k, v in sorted(cats.items())}, mismatches=mism)
        results.append(row)
        print("%-11s %5d inputs %s" % (f["name"], len(valid), "  ".join(
            "%s %6.2f%%" % (c, r["pct"]) if "pct" in r else ("%s    n/a" % c if "na" in r else "%s ERR" % c)
            for c, r in row["cols"].items())), flush=True)

    # verdicts
    status = 0
    callers = call_sites(a.version)
    for r in results:
        cs = r["cols"]
        pct = lambda c: cs.get(c, {}).get("pct")
        dec = {c: pct(c) for c in ("x86", "x86f", "a64") if pct(c) is not None}
        decomp_ok = bool(dec) and all(p == 100.0 for p in dec.values())
        port_ok = pct("port") == 100.0 if pct("port") is not None else None
        r["callers"] = callers.get(r["retail"], 0)
        if r["inputs"] == 0:
            v = "not emulable (%s)" % "; ".join(r.get("emu_fail_why", ["no input"]))
        else:
            weak = ", ".join("%s %.2f%%" % (c, p) for c, p in dec.items() if p < 100.0)
            if decomp_ok and port_ok is not False:
                v = "exact: the decomp C is exact" + (", the port's link too" if port_ok else "")
            elif decomp_ok:
                v = "LINK THE DECOMP C: it is exact, the port's link is %.2f%%" % pct("port")
            elif port_ok:
                v = "FIX THE DECOMP C (%s): the port is exact today only through newlib or the compiler's fusion" % weak
            else:
                v = "FIX THE DECOMP C (%s), then link it: the port's link is %s" % (weak, "%.2f%%" % pct("port") if pct("port") is not None else "not measured")
        r["verdict"] = v
        r["decomp_exact"] = decomp_ok
        r["port_exact"] = port_ok
        bad = [c for c, p in dec.items() if p < 100.0] + (["port"] if port_ok is False else [])
        why = None
        if bad:
            whys = [triaged(triage, r["fn"], c) for c in bad]
            why = whys[0] if all(whys) else None
            if why is None:
                status = 1
        r["triaged"] = why
        r["rank"] = "OK" if not bad else ("triaged" if why else "HIGH")
    for row in triage:
        fn = row.get("fn")
        if fn in ("*", None):
            continue
        r = next((x for x in results if x["fn"] == fn), None)
        if r is not None and r["rank"] == "OK":
            print("stale triage row (the function is exact now): %s: %s" % (fn, row["why"][:100]), file=sys.stderr)

    report = dict(version=VERSION, count=a.count, seed=a.seed, columns=cols, notes=notes, dropped_tus=dropped,
                  overlay=a.overlay, rev=a.rev_sha, modified_sources=dirty, qemu=b.qemu, results=results, seconds=round(time.time() - t0, 1))
    if a.json:
        Path(a.json).write_text(json.dumps(report, indent=1))
    lines = ["# libm exactness bench", "",
             "Inputs per function: %d random + the special values; seed %d. Percentages are bit-identical outputs against the "
             "retail code emulated (NaN equals NaN). Zero mismatches in N samples bound the true mismatch rate below 3/N (95%%)." %
             (a.count, a.seed), ""]
    if a.rev_sha:
        lines += ["Measured at revision %s: the sources of src/dol come from git, the headers from the working tree." % a.rev_sha, ""]
    elif a.overlay:
        lines += ["Overlay: replacement sources from `%s`." % a.overlay, ""]
    elif dirty:
        lines += ["Modified in the working tree, measured as they are (`--rev HEAD` measures the committed state): " +
                  ", ".join("`%s`" % x for x in dirty), ""]
    if dropped:
        lines += ["Decomp TUs the port drops (newlib defines the same symbols): " + ", ".join("`%s`" % x for x in dropped), ""]
    for c, why in notes.items():
        lines += ["Column `%s` not run: %s" % (c, why), ""]
    head = ["function", "retail call sites", "inputs"] + cols + ["verdict"]
    lines += ["| " + " | ".join(head) + " |", "|" + "---|" * len(head)]
    for r in results:
        cells = [r["fn"], str(r["callers"]), str(r["inputs"])]
        for c in cols:
            x = r["cols"].get(c)
            cells.append("n/a" if not x or "pct" not in x else "%.2f" % x["pct"] + (" (%s)" % x["ulp_text"] if x["pct"] < 100 else ""))
        cells.append(r["verdict"] + (" [triaged: %s]" % r["triaged"] if r.get("triaged") else ""))
        lines.append("| " + " | ".join(cells) + " |")
    lines.append("")
    for r in results:
        for c, x in r["cols"].items():
            if x.get("mismatches"):
                lines.append("### %s / %s: %d of %d differ (%s)" % (r["fn"], c, x["total"] - x["exact"], x["total"], x["ulp_text"]))
                badc = {k: v for k, v in x["categories"].items() if v[0] != v[1]}
                lines.append("categories (exact/total): " + ", ".join("%s %d/%d" % (k, v[0], v[1]) for k, v in badc.items()))
                for m in x["mismatches"]:
                    lines.append("- [%s] `(%s)` retail `%s` got `%s`" % (m["cat"], m["input"], m["retail"], m["got"]))
                lines.append("")
    if a.md:
        Path(a.md).write_text("\n".join(lines) + "\n")
    first_blank = [k for k, ln in enumerate(lines) if ln.startswith("###")]
    print("\n".join(lines[: first_blank[0] if first_blank else len(lines)]))
    return status


if __name__ == "__main__":
    sys.exit(main())
