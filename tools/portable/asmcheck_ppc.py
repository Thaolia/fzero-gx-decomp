#!/usr/bin/env python3
"""PowerPC (Gekko; paired singles only as MWCC frame saves) interpreter for asmcheck.py: decodes the retail words of one function and runs them.

Instructions are decoded from the 32-bit words of the REL; the relocation records patch the immediate (@ha/@l/@h) or the branch
target (REL24/REL14) exactly as the loader does, so no symbol name is ever interpreted. Everything is decoded before the first
instruction runs: one unsupported opcode stops the tool (Unsupported, with every such address) rather than a partial run.

Supported (everything else raises Unsupported with the opcode name and address):
  integer   addi addis addic addic. subfic mulli add add. addc adde addze subf subf. subfc subfe subfze neg mullw mulhw mulhwu divw
            divwu and andc or orc xor nand nor eqv andi. andis. ori oris xori xoris slw srw sraw srawi rlwinm rlwimi rlwnm
            cntlzw extsb extsh (Rc variants; OE=1 is refused: no XER.OV model)
  compare   cmpi cmpli cmp cmpl (32-bit), fcmpu fcmpo, mcrf, cr logic (crand cror crxor crnor crandc crorc creqv crnand)
  branch    b bl bc bclr bcctr (all BO/BI forms, ctr), blr, bctr, bctrl, blrl; a branch whose target is outside the function is
            a call (bl / bctrl) or a tail call (b / bc / bctr) of a stub
  memory    lbz lbzu lbzx lbzux lhz lhzu lhzx lhzux lha lhau lhax lhaux lwz lwzu lwzx lwzux stb stbu stbx stbux sth sthu sthx sthux
            stw stwu stwx stwux lmw stmw lwbrx lhbrx stwbrx sthbrx, lfs lfsu lfsx lfsux lfd lfdu lfdx lfdux stfs stfsu stfsx stfsux
            stfd stfdu stfdx stfdux stfiwx
  float     fmr fneg fabs fnabs frsp fctiw fctiwz fadd fsub fmul fdiv (+ the s forms) fmadd fmsub fnmadd fnmsub (+ s) fsel
  special   mflr mtlr mfctr mtctr mfxer mtxer mfcr mtcrf; sync isync eieio (no-ops: one thread)
  paired    psq_l / psq_st ONLY as MWCC's frame saves of f14..f31 (qr0, W=0, off r1, each paired with an stfd / lfd of the same register 8
            bytes lower: checked over the whole function, anything else is refused); ps1 is not modelled (stored as 0.0f, read back unused)
  helpers   `bl` to MWCC's _savegpr_N / _restgpr_N / _savefpr_N / _restfpr_N (recognised by the words at the call target in the DOL: only
            `stw|lwz|stfd|lfd rK, (K-32)*size(r11)` for K = N..31 and `blr`) run inline as the real code: no log event, no register is poisoned
Not supported (named, address given): other paired singles (ps_*, psq_lx, psq_lu...), fres/frsqrte (Gekko's table, a port function), sc/rfi,
mfmsr/mtmsr, mftb, mfspr/mtspr other than LR/CTR/XER, lwarx/stwcx., dcbz/dcbf/dcbst/icbi, lswi/stswi, mffs/mtfs*, mcrxr, fsqrt.

Model notes (what is NOT modelled): XER.SO/OV (always 0), FPSCR, exceptions and alignment traps, floating-point rounding
modes (round to nearest), denormal flush; fmadds/fnmadds round once to double then once to single (the hardware rounds once);
division by zero and the INT_MIN/-1 case stop the run (undefined on PowerPC). Registers not set by the spec hold poison values;
after a stub call r0, r4-r12, f0, f(n>=1 not used for the return), cr0-cr1, cr5-cr7 and ctr are poisoned, as a real callee may
clobber them (not after a frame helper, which only moves the saved registers).
"""
import math
import struct

M32 = 0xFFFFFFFF


class Unsupported(Exception):
    def __init__(self, items):
        self.items = items  # [(address, word, mnemonic guess, reason)]
        super().__init__("; ".join("%#x %08X %s: %s" % i for i in items))


class EmuError(Exception):
    pass


def s32(v):
    v &= M32
    return v - (1 << 32) if v & 0x80000000 else v


def sx16(v):
    v &= 0xFFFF
    return v - 0x10000 if v & 0x8000 else v


def rotl(v, n):
    n &= 31
    v &= M32
    return ((v << n) | (v >> (32 - n))) & M32 if n else v


def mask(mb, me):
    if mb <= me:
        return (M32 >> mb) & ~(M32 >> (me + 1)) & M32
    return ((M32 >> mb) | (M32 << (31 - me))) & M32


def f2b(x):
    return struct.unpack(">Q", struct.pack(">d", x))[0]


def b2f(b):
    return struct.unpack(">d", struct.pack(">Q", b & 0xFFFFFFFFFFFFFFFF))[0]


def to_single(x):
    try:
        return struct.unpack(">f", struct.pack(">f", x))[0]
    except OverflowError:
        return math.copysign(math.inf, x)


def ctiw(x, trunc):
    if x != x:
        return 0x80000000
    if x >= 2147483648.0:
        return 0x7FFFFFFF
    if x <= -2147483649.0:
        return 0x80000000
    return (int(x) if trunc else round(x)) & M32


POISON_R = 0xCAFE0000
POISON_F = 0x7FF8DEAD00000000


class Mem:
    """Per-run memory: the shared base regions plus a sparse byte overlay of this run's writes."""

    def __init__(self, retail):
        self.retail = retail
        self.ov = {}
        self._last = None
        self.reads = 0
        self.watch = None

    def _reg(self, a, n, what):
        r = self._last
        if r is None or not (r.start <= a and a + n <= r.end):
            r = self.retail.region_for(a)
            if r is None or not (r.start <= a and a + n <= r.end):
                raise EmuError("%s of %d bytes at %#x (%s) is outside every mapped region" % (what, n, a, self.retail.name_at(a)))
            self._last = r
        return r

    def rd(self, a, n):
        r = self._reg(a, n, "read")
        o = a - r.start
        if self.ov:
            ov = self.ov
            v = 0
            d = r.data
            for i in range(n):
                v = (v << 8) | ov.get(a + i, d[o + i])
            return v
        return int.from_bytes(r.data[o:o + n], "big")

    def wr(self, a, n, v):
        self._reg(a, n, "write")
        ov = self.ov
        for i in range(n):
            ov[a + n - 1 - i] = (v >> (8 * i)) & 0xFF

    def bytes_at(self, a, n):
        return bytes((self.rd(a + i, 1)) for i in range(n))

    def cstr(self, a, limit=4096):
        out = bytearray()
        while len(out) < limit:
            c = self.rd(a + len(out), 1)
            if not c:
                break
            out.append(c)
        return bytes(out)


class State:
    def __init__(self, mem):
        self.mem = mem
        self.r = [POISON_R + i for i in range(32)]
        self.f = [POISON_F + i for i in range(32)]
        self.cr = 0
        self.lr = 0
        self.ctr = 0
        self.ca = 0
        self.xer = 0
        self.pc = 0
        self.steps = 0
        self.callbacks = None
        self.trace = None


def decode(words, start, func_off, relocs, target_of, asm=None):
    """words: the function's words; start: fake address of word 0; func_off: its offset in the module's .text (the key of `relocs`, {text
    offset: Reloc}, and of `asm`, {text offset: (text, bytes)}); target_of(Reloc) -> fake address. Returns {address: closure(State)}."""
    code, bad = {}, []
    lo, hi = start, start + 4 * len(words)
    psq = _frame_psq(words)
    for idx, w in enumerate(words):
        pc = start + 4 * idx
        off = func_off + 4 * idx
        try:
            code[pc] = _one(w, pc, relocs.get(off), relocs.get(off + 2), target_of, lo, hi, psq.get(idx))
        except Unsupported as e:
            bad.extend((pc if a == 0 else a, w, m, r) for a, _, m, r in e.items)
    if bad:
        if asm:
            bad = [(a, w, m + ("  [asm: %s]" % asm[func_off + a - start][0] if (func_off + a - start) in asm else ""), r) for a, w, m, r in bad]
        raise Unsupported(bad)
    return code


def _imm_with_reloc(w, reloc_h, target_of):
    if reloc_h is None:
        return w & 0xFFFF
    t = target_of(reloc_h) & M32
    if reloc_h.type == 4:
        return t & 0xFFFF
    if reloc_h.type == 5:
        return (t >> 16) & 0xFFFF
    if reloc_h.type == 6:
        return ((t + 0x8000) >> 16) & 0xFFFF
    raise Unsupported([(0, w, "reloc", "16-bit relocation type %d (SDA/other) is not modelled" % reloc_h.type)])


def _setcr0(st, v):
    v = s32(v)
    f = 8 if v < 0 else (4 if v > 0 else 2)
    st.cr = (st.cr & 0x0FFFFFFF) | (f << 28)


def _setcrf(st, n, bits):
    sh = 28 - 4 * n
    st.cr = (st.cr & ~(0xF << sh) & M32) | (bits << sh)


def _one(w, pc, rb, rh, target_of, lo, hi, psq=None):
    op = w >> 26
    D = (w >> 21) & 31
    A = (w >> 16) & 31
    B = (w >> 11) & 31
    Rc = w & 1

    def nope(name, why="not modelled"):
        raise Unsupported([(pc, w, name, why)])

    if rh is not None and op not in (14, 15, 12, 13, 24, 25, 26, 27, 28, 29, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47,
                                      48, 49, 50, 51, 52, 53, 54, 55, 11, 10, 7, 8):
        nope("reloc", "a 16-bit relocation on an opcode that is not an immediate/displacement form")
    imm = _imm_with_reloc(w, rh, target_of) if rh is not None else w & 0xFFFF
    simm = sx16(imm)

    # ---------------------------------------------------------------- integer immediates
    if op == 14:      # addi
        if A == 0:
            def f(st, D=D, v=simm & M32):
                st.r[D] = v
        else:
            def f(st, D=D, A=A, v=simm):
                st.r[D] = (st.r[A] + v) & M32
        return f
    if op == 15:      # addis
        if A == 0:
            def f(st, D=D, v=(simm << 16) & M32):
                st.r[D] = v
        else:
            def f(st, D=D, A=A, v=simm << 16):
                st.r[D] = (st.r[A] + v) & M32
        return f
    if op in (12, 13):  # addic addic.
        def f(st, D=D, A=A, v=simm & M32, rc=(op == 13)):
            t = st.r[A] + v
            st.ca = 1 if t > M32 else 0
            st.r[D] = t & M32
            if rc:
                _setcr0(st, t)
        return f
    if op == 8:       # subfic
        def f(st, D=D, A=A, v=simm & M32):
            t = (~st.r[A] & M32) + v + 1
            st.ca = 1 if t > M32 else 0
            st.r[D] = t & M32
        return f
    if op == 7:       # mulli
        def f(st, D=D, A=A, v=simm):
            st.r[D] = (s32(st.r[A]) * v) & M32
        return f
    if op in (24, 25, 26, 27):  # ori oris xori xoris   (rS = D field, rA = A field)
        sh = 16 if op in (25, 27) else 0
        k = imm << sh

        def f(st, S=D, A=A, k=k, op=op):
            if op in (24, 25):
                st.r[A] = st.r[S] | k
            else:
                st.r[A] = st.r[S] ^ k
        return f
    if op in (28, 29):  # andi. andis.
        k = imm << (16 if op == 29 else 0)

        def f(st, S=D, A=A, k=k):
            v = st.r[S] & k
            st.r[A] = v
            _setcr0(st, v)
        return f
    if op in (10, 11):  # cmpli cmpi
        crf = (w >> 23) & 7
        if (w >> 21) & 1:
            nope("cmpi/cmpli L=1", "64-bit compare does not exist on Gekko")
        sg = op == 11

        def f(st, A=A, crf=crf, k=(simm if sg else imm), sg=sg):
            a = st.r[A]
            if sg:
                a = s32(a)
            _setcrf(st, crf, 8 if a < k else (4 if a > k else 2))
        return f

    # ---------------------------------------------------------------- loads / stores (D-form)
    if 32 <= op <= 47:
        return _dform(op, w, D, A, simm, pc, nope)
    if 48 <= op <= 55:
        return _fdform(op, D, A, simm)
    if op in (56, 57, 60, 61):
        if psq is not True:
            nope("psq_l" if op in (56, 57) else "psq_st", psq or "not an MWCC frame save of f14..f31")
        return _psq_frame(op == 56, D, A, w & 0xFFF)
    if op == 4:
        nope("paired single", "paired singles are not modelled")

    # ---------------------------------------------------------------- rotate
    if op in (20, 21, 23):
        SH = B
        MB = (w >> 6) & 31
        ME = (w >> 1) & 31
        m = mask(MB, ME)
        if op == 21:
            def f(st, S=D, A=A, SH=SH, m=m, rc=Rc):
                v = rotl(st.r[S], SH) & m
                st.r[A] = v
                if rc:
                    _setcr0(st, v)
        elif op == 20:
            def f(st, S=D, A=A, SH=SH, m=m, rc=Rc):
                v = (rotl(st.r[S], SH) & m) | (st.r[A] & ~m & M32)
                st.r[A] = v
                if rc:
                    _setcr0(st, v)
        else:
            def f(st, S=D, A=A, Bq=B, m=m, rc=Rc):
                v = rotl(st.r[S], st.r[Bq]) & m
                st.r[A] = v
                if rc:
                    _setcr0(st, v)
        return f

    # ---------------------------------------------------------------- branches
    if op == 18:      # b / bl / ba
        aa, lk = (w >> 1) & 1, w & 1
        if rb is not None:
            tgt = target_of(rb) & M32
        else:
            disp = w & 0x03FFFFFC
            if disp & 0x02000000:
                disp -= 0x04000000
            tgt = (disp if aa else pc + disp) & M32
        return _branch(tgt, lk, None, pc, lo, hi)
    if op == 16:      # bc
        aa, lk = (w >> 1) & 1, w & 1
        if rb is not None:
            tgt = target_of(rb) & M32
        else:
            disp = sx16(w & 0xFFFC)
            tgt = (disp if aa else pc + disp) & M32
        return _branch(tgt, lk, ((w >> 21) & 31, (w >> 16) & 31), pc, lo, hi)
    if op == 19:
        xo = (w >> 1) & 0x3FF
        if xo == 16:   # bclr
            return _bclr(w, pc, False)
        if xo == 528:  # bcctr
            return _bclr(w, pc, True)
        if xo == 0:    # mcrf
            def f(st, d=(w >> 23) & 7, s=(w >> 18) & 7):
                _setcrf(st, d, (st.cr >> (28 - 4 * s)) & 0xF)
            return f
        if xo in (150,):
            return lambda st: None   # isync
        logic = {257: lambda a, b: a & b, 449: lambda a, b: a | b, 193: lambda a, b: a ^ b, 33: lambda a, b: 1 - (a | b),
                 129: lambda a, b: a & (1 - b), 417: lambda a, b: a | (1 - b), 289: lambda a, b: 1 - (a ^ b), 225: lambda a, b: 1 - (a & b)}
        if xo in logic:
            fn = logic[xo]

            def f(st, d=D, a=A, b=B, fn=fn):
                x, y = (st.cr >> (31 - a)) & 1, (st.cr >> (31 - b)) & 1
                v = fn(x, y) & 1
                st.cr = (st.cr & ~(1 << (31 - d)) & M32) | (v << (31 - d))
            return f
        nope("op19 xo=%d" % xo)

    # ---------------------------------------------------------------- X / XO forms
    if op == 31:
        return _op31(w, pc, D, A, B, Rc, nope)
    if op in (59, 63):
        return _fp(w, op, pc, D, A, B, Rc, nope)
    if op == 17:
        nope("sc")
    nope("opcode %d" % op)



def _frame_psq(words):
    """{word index: True | reason}: which psq_l / psq_st words are MWCC paired-single FRAME SAVES. A frame save is `psq_st fK, d(r1), 0, qr0`
    (W=0, I=0, 14 <= K <= 31) with `stfd fK, d-8(r1)` earlier in the function, and `psq_l fK, d(r1), 0, qr0` with `lfd fK, d-8(r1)` later and
    the same-offset psq_st. Anything else is refused with the reason: paired singles used as data are not modelled."""
    out = {}
    stfd, lfd, st = {}, {}, set()
    for i, w in enumerate(words):
        op, d, a = w >> 26, (w >> 21) & 31, (w >> 16) & 31
        if op == 54 and a == 1:
            stfd.setdefault((d, sx16(w)), i)
        elif op == 50 and a == 1:
            lfd.setdefault((d, sx16(w)), []).append(i)
        elif op == 60 and a == 1 and not (w >> 15) & 1 and not (w >> 12) & 7 and 14 <= d <= 31:
            st.add((d, _sx12(w & 0xFFF)))
    for i, w in enumerate(words):
        op = w >> 26
        if op not in (56, 57, 60, 61):
            continue
        d, a, wbit, gq, disp = (w >> 21) & 31, (w >> 16) & 31, (w >> 15) & 1, (w >> 12) & 7, _sx12(w & 0xFFF)
        name = {56: "psq_l", 57: "psq_lu", 60: "psq_st", 61: "psq_stu"}[op]
        if op in (57, 61):
            out[i] = "%s (update form) is not an MWCC frame save" % name
        elif a != 1 or wbit or gq or not 14 <= d <= 31:
            out[i] = "%s f%d, %d(r%d), W=%d, qr%d is not a frame save (needs fK with 14<=K<=31, off r1, W=0, qr0)" % (name, d, disp, a, wbit, gq)
        elif op == 60:
            j = stfd.get((d, disp - 8))
            out[i] = True if j is not None and j < i else "psq_st f%d, %#x(r1) has no earlier stfd f%d, %#x(r1): not a frame save" % (d, disp, d, disp - 8)
        else:
            later = [j for j in lfd.get((d, disp - 8), []) if j > i]
            out[i] = True if later and (d, disp) in st else "psq_l f%d, %#x(r1) is not paired with a psq_st of the same slot and a later lfd f%d, %#x(r1): not a frame save" % (d, disp, d, disp - 8)
    return out


def _sx12(v):
    v &= 0xFFF
    return v - 0x1000 if v & 0x800 else v


def _psq_frame(load, K, A, d12):
    """psq_l / psq_st fK, d(r1), 0, qr0 as a frame save: ps0 as a single, ps1 (never used by a function that passes _frame_psq) as 0.0f."""
    d = _sx12(d12)
    if load:
        def f(st, K=K, d=d):
            ea = (st.r[1] + d) & M32
            st.f[K] = f2b(struct.unpack(">f", st.mem.rd(ea, 4).to_bytes(4, "big"))[0])
    else:
        def f(st, K=K, d=d):
            ea = (st.r[1] + d) & M32
            st.mem.wr(ea, 4, struct.unpack(">I", struct.pack(">f", to_single(b2f(st.f[K]))))[0])
            st.mem.wr(ea + 4, 4, 0)
    return f


def _dform(op, w, D, A, d, pc, nope):
    base = lambda st, A=A, d=d: ((st.r[A] if A else 0) + d) & M32
    kind = {32: ("l", 4, 0, 0), 33: ("l", 4, 1, 0), 34: ("l", 1, 0, 0), 35: ("l", 1, 1, 0), 40: ("l", 2, 0, 0), 41: ("l", 2, 1, 0),
            42: ("l", 2, 0, 1), 43: ("l", 2, 1, 1), 36: ("s", 4, 0, 0), 37: ("s", 4, 1, 0), 38: ("s", 1, 0, 0), 39: ("s", 1, 1, 0),
            44: ("s", 2, 0, 0), 45: ("s", 2, 1, 0)}.get(op)
    if kind:
        ls, n, upd, alg = kind
        if ls == "l":
            if upd and (A == 0 or A == D):
                nope("load with update, invalid form")

            def f(st, D=D, A=A, d=d, n=n, upd=upd, alg=alg):
                ea = ((st.r[A] if (A or upd) else 0) + d) & M32
                v = st.mem.rd(ea, n)
                if alg:
                    v = sx16(v) & M32
                st.r[D] = v
                if upd:
                    st.r[A] = ea
        else:
            if upd and A == 0:
                nope("store with update, rA=0")

            def f(st, D=D, A=A, d=d, n=n, upd=upd):
                ea = ((st.r[A] if (A or upd) else 0) + d) & M32
                st.mem.wr(ea, n, st.r[D] & ((1 << (8 * n)) - 1))
                if upd:
                    st.r[A] = ea
        return f
    if op == 46:  # lmw
        def f(st, D=D, A=A, d=d):
            ea = ((st.r[A] if A else 0) + d) & M32
            for k in range(D, 32):
                st.r[k] = st.mem.rd(ea, 4)
                ea = (ea + 4) & M32
        return f
    if op == 47:  # stmw
        def f(st, D=D, A=A, d=d):
            ea = ((st.r[A] if A else 0) + d) & M32
            for k in range(D, 32):
                st.mem.wr(ea, 4, st.r[k])
                ea = (ea + 4) & M32
        return f
    nope("opcode %d" % op)


def _fdform(op, D, A, d):
    n = {48: 4, 49: 4, 50: 8, 51: 8, 52: 4, 53: 4, 54: 8, 55: 8}[op]
    upd = op in (49, 51, 53, 55)
    sg = op in (48, 49, 50, 51)
    dbl = n == 8
    if sg:
        def f(st, D=D, A=A, d=d, n=n, upd=upd, dbl=dbl):
            ea = ((st.r[A] if (A or upd) else 0) + d) & M32
            v = st.mem.rd(ea, n)
            st.f[D] = v if dbl else f2b(struct.unpack(">f", struct.pack(">I", v))[0])
            if upd:
                st.r[A] = ea
    else:
        def f(st, D=D, A=A, d=d, n=n, upd=upd, dbl=dbl):
            ea = ((st.r[A] if (A or upd) else 0) + d) & M32
            st.mem.wr(ea, n, st.f[D] if dbl else struct.unpack(">I", struct.pack(">f", to_single(b2f(st.f[D]))))[0])
            if upd:
                st.r[A] = ea
    return f


def _cond(st, bo, bi):
    ok = True
    if not bo & 0x04:
        st.ctr = (st.ctr - 1) & M32
        ok = ((st.ctr != 0) != bool(bo & 0x02))
    if ok and not bo & 0x10:
        ok = bool((st.cr >> (31 - bi)) & 1) == bool(bo & 0x08)
    return ok


def _branch(tgt, lk, cond, pc, lo, hi):
    inside = lo <= tgt < hi
    if cond is None:
        if lk:
            if inside:
                def f(st, tgt=tgt, pc=pc):
                    st.lr = pc + 4
                    return tgt
            else:
                def f(st, tgt=tgt, pc=pc):
                    st.callbacks.call(st, tgt, pc + 4)
        elif inside:
            def f(st, tgt=tgt):
                return tgt
        else:
            def f(st, tgt=tgt):
                st.callbacks.call(st, tgt, None)
                return st.callbacks.ret(st)
        return f
    bo, bi = cond
    if lk:
        raise Unsupported([(pc, 0, "bcl", "conditional branch and link is not modelled")])

    def f(st, tgt=tgt, bo=bo, bi=bi):
        if not _cond(st, bo, bi):
            return None
        if inside:
            return tgt
        st.callbacks.call(st, tgt, None)
        return st.callbacks.ret(st)
    return f


def _bclr(w, pc, ctr):
    bo, bi, lk = (w >> 21) & 31, (w >> 16) & 31, w & 1

    def f(st, bo=bo, bi=bi, lk=lk, ctr=ctr, pc=pc):
        if not _cond(st, bo, bi):
            return None
        tgt = (st.ctr if ctr else st.lr) & ~3 & M32
        if lk:
            st.callbacks.call(st, tgt, pc + 4)
            return None
        if ctr:
            if st.callbacks.inside(tgt):
                return tgt
            st.callbacks.call(st, tgt, None)
        return st.callbacks.ret(st)
    return f


def _op31(w, pc, D, A, B, Rc, nope):
    xo = (w >> 1) & 0x3FF
    oe = (w >> 10) & 1
    xa = xo & 0x1FF   # XO forms: OE is bit 10

    def need_no_oe(name):
        if oe:
            nope(name + "o", "OE=1 (XER.OV) is not modelled")

    def setrc(st, v):
        if Rc:
            _setcr0(st, v)

    arith = {266: "add", 40: "subf", 104: "neg", 235: "mullw", 75: "mulhw", 11: "mulhwu", 491: "divw", 459: "divwu", 10: "addc", 8: "subfc",
             138: "adde", 136: "subfe", 202: "addze", 200: "subfze", 234: "addme", 232: "subfme"}
    if xa in arith:
        nm = arith[xa]
        if oe:
            nope(nm + "o", "OE=1 (XER.OV) is not modelled")

        def f(st, D=D, A=A, B=B, nm=nm, rc=Rc, pc=pc):
            a, b = st.r[A], st.r[B]
            ca = st.ca
            if nm == "add":
                v = a + b
            elif nm == "subf":
                v = (~a & M32) + b + 1
            elif nm == "neg":
                v = (~a & M32) + 1
            elif nm == "mullw":
                v = s32(a) * s32(b)
            elif nm == "mulhw":
                v = (s32(a) * s32(b)) >> 32
            elif nm == "mulhwu":
                v = (a * b) >> 32
            elif nm == "divw":
                if s32(b) == 0 or (a == 0x80000000 and b == M32):
                    raise EmuError("divw with a zero divisor / INT_MIN/-1 at %#x: the result is undefined on PowerPC" % pc)
                q = abs(s32(a)) // abs(s32(b))
                v = q if (s32(a) < 0) == (s32(b) < 0) else -q
            elif nm == "divwu":
                if b == 0:
                    raise EmuError("divwu by zero at %#x: the result is undefined on PowerPC" % pc)
                v = a // b
            elif nm == "addc":
                v = a + b
                st.ca = 1 if v > M32 else 0
            elif nm == "subfc":
                v = (~a & M32) + b + 1
                st.ca = 1 if v > M32 else 0
            elif nm == "adde":
                v = a + b + ca
                st.ca = 1 if v > M32 else 0
            elif nm == "subfe":
                v = (~a & M32) + b + ca
                st.ca = 1 if v > M32 else 0
            elif nm == "addze":
                v = a + ca
                st.ca = 1 if v > M32 else 0
            elif nm == "subfze":
                v = (~a & M32) + ca
                st.ca = 1 if v > M32 else 0
            elif nm == "addme":
                v = a + ca + M32
                st.ca = 1 if v > M32 else 0
            else:
                v = (~a & M32) + ca + M32
                st.ca = 1 if v > M32 else 0
            st.r[D] = v & M32
            if rc:
                _setcr0(st, v)
        return f

    S = D
    logical = {28: lambda a, b: a & b, 60: lambda a, b: a & ~b, 444: lambda a, b: a | b, 412: lambda a, b: a | ~b, 316: lambda a, b: a ^ b,
               476: lambda a, b: ~(a & b), 124: lambda a, b: ~(a | b), 284: lambda a, b: ~(a ^ b)}
    if xo in logical:
        fn = logical[xo]

        def f(st, S=S, A=A, B=B, fn=fn, rc=Rc):
            v = fn(st.r[S], st.r[B]) & M32
            st.r[A] = v
            if rc:
                _setcr0(st, v)
        return f
    if xo in (24, 536):      # slw srw
        left = xo == 24

        def f(st, S=S, A=A, B=B, left=left, rc=Rc):
            n = st.r[B] & 0x3F
            v = 0 if n > 31 else (((st.r[S] << n) & M32) if left else (st.r[S] >> n))
            st.r[A] = v
            if rc:
                _setcr0(st, v)
        return f
    if xo in (792, 824):     # sraw srawi
        imm = xo == 824

        def f(st, S=S, A=A, B=B, imm=imm, rc=Rc):
            n = B if imm else st.r[B] & 0x3F
            x = s32(st.r[S])
            if n > 31:
                v = -1 if x < 0 else 0
                st.ca = 1 if x < 0 else 0
            else:
                v = x >> n
                st.ca = 1 if (x < 0 and n and (x & ((1 << n) - 1))) else 0
            st.r[A] = v & M32
            if rc:
                _setcr0(st, v)
        return f
    if xo == 26:             # cntlzw
        def f(st, S=S, A=A, rc=Rc):
            v = 32 - st.r[S].bit_length()
            st.r[A] = v
            if rc:
                _setcr0(st, v)
        return f
    if xo in (954, 922):     # extsb extsh
        n = 8 if xo == 954 else 16

        def f(st, S=S, A=A, n=n, rc=Rc):
            v = st.r[S] & ((1 << n) - 1)
            if v >> (n - 1):
                v -= 1 << n
            st.r[A] = v & M32
            if rc:
                _setcr0(st, v)
        return f
    if xo in (0, 32):        # cmp cmpl
        if (w >> 21) & 1:
            nope("cmp/cmpl L=1")
        crf, sg = (w >> 23) & 7, xo == 0

        def f(st, A=A, B=B, crf=crf, sg=sg):
            a, b = st.r[A], st.r[B]
            if sg:
                a, b = s32(a), s32(b)
            _setcrf(st, crf, 8 if a < b else (4 if a > b else 2))
        return f
    # indexed load/store
    ix = {23: ("l", 4, 0, 0), 55: ("l", 4, 1, 0), 87: ("l", 1, 0, 0), 119: ("l", 1, 1, 0), 279: ("l", 2, 0, 0), 311: ("l", 2, 1, 0),
          343: ("l", 2, 0, 1), 375: ("l", 2, 1, 1), 151: ("s", 4, 0, 0), 183: ("s", 4, 1, 0), 215: ("s", 1, 0, 0), 247: ("s", 1, 1, 0),
          407: ("s", 2, 0, 0), 439: ("s", 2, 1, 0), 534: ("l", 4, 0, 2), 790: ("l", 2, 0, 2), 662: ("s", 4, 0, 2), 918: ("s", 2, 0, 2)}
    if xo in ix:
        ls, n, upd, alg = ix[xo]
        if ls == "l":
            def f(st, D=D, A=A, B=B, n=n, upd=upd, alg=alg):
                ea = ((st.r[A] if A else 0) + st.r[B]) & M32
                v = st.mem.rd(ea, n)
                if alg == 1:
                    v = sx16(v) & M32
                elif alg == 2:
                    v = int.from_bytes(v.to_bytes(n, "big"), "little")
                st.r[D] = v
                if upd:
                    st.r[A] = ea
        else:
            def f(st, D=D, A=A, B=B, n=n, upd=upd, alg=alg):
                ea = ((st.r[A] if A else 0) + st.r[B]) & M32
                v = st.r[D] & ((1 << (8 * n)) - 1)
                if alg == 2:
                    v = int.from_bytes(v.to_bytes(n, "big"), "little")
                st.mem.wr(ea, n, v)
                if upd:
                    st.r[A] = ea
        return f
    fx = {535: ("l", 4, 0), 567: ("l", 4, 1), 599: ("l", 8, 0), 631: ("l", 8, 1), 663: ("s", 4, 0), 695: ("s", 4, 1), 727: ("s", 8, 0),
          759: ("s", 8, 1), 983: ("w", 4, 0)}
    if xo in fx:
        ls, n, upd = fx[xo]

        def f(st, D=D, A=A, B=B, ls=ls, n=n, upd=upd):
            ea = ((st.r[A] if A else 0) + st.r[B]) & M32
            if ls == "l":
                v = st.mem.rd(ea, n)
                st.f[D] = v if n == 8 else f2b(struct.unpack(">f", struct.pack(">I", v))[0])
            elif ls == "w":
                st.mem.wr(ea, 4, st.f[D] & M32)
            else:
                st.mem.wr(ea, n, st.f[D] if n == 8 else struct.unpack(">I", struct.pack(">f", to_single(b2f(st.f[D]))))[0])
            if upd:
                st.r[A] = ea
        return f
    if xo == 339 or xo == 467:   # mfspr mtspr
        spr = ((w >> 16) & 31) | (((w >> 11) & 31) << 5)
        nm = {1: "xer", 8: "lr", 9: "ctr"}.get(spr)
        if nm is None:
            nope("%s %d" % ("mfspr" if xo == 339 else "mtspr", spr), "only LR, CTR and XER are modelled")
        if xo == 339:
            def f(st, D=D, nm=nm):
                st.r[D] = {"lr": st.lr, "ctr": st.ctr, "xer": (st.ca << 29)}[nm]
        else:
            def f(st, D=D, nm=nm):
                v = st.r[D]
                if nm == "lr":
                    st.lr = v
                elif nm == "ctr":
                    st.ctr = v
                else:
                    st.ca = (v >> 29) & 1
        return f
    if xo == 19:                 # mfcr
        def f(st, D=D):
            st.r[D] = st.cr
        return f
    if xo == 144:                # mtcrf
        fxm = (w >> 12) & 0xFF
        m = 0
        for i in range(8):
            if fxm & (0x80 >> i):
                m |= 0xF << (28 - 4 * i)

        def f(st, S=S, m=m):
            st.cr = (st.cr & ~m & M32) | (st.r[S] & m)
        return f
    if xo in (598, 854):         # sync eieio
        return lambda st: None
    names = {1014: "dcbz", 86: "dcbf", 54: "dcbst", 982: "icbi", 20: "lwarx", 150: "stwcx.", 597: "lswi", 725: "stswi", 83: "mfmsr", 146: "mtmsr",
             371: "mftb", 512: "mcrxr", 566: "tlbsync", 306: "tlbie", 4: "tw", 1010: "dcbi", 470: "dcbi"}
    nope(names.get(xo, "op31 xo=%d" % xo))


def _fp(w, op, pc, D, A, B, Rc, nope):
    xo5 = (w >> 1) & 0x1F
    xo10 = (w >> 1) & 0x3FF
    C = (w >> 6) & 31
    single = op == 59

    def rec(st):
        if Rc:
            # CR1 copies FPSCR[FX,FEX,VX,OX]: not modelled
            raise EmuError("floating-point record form (CR1) at %#x is not modelled" % pc)

    if xo5 in (18, 20, 21, 25, 28, 29, 30, 31, 23, 24, 26):
        if xo5 in (24, 26):
            nope("fres" if xo5 == 24 else "frsqrte", "the Gekko estimate table is not modelled")
        if Rc:
            nope("fp record form")
        if op == 59 and xo5 == 23:
            nope("op59 xo=23")
        rnd = to_single if single else (lambda x: x)

        def f(st, D=D, A=A, B=B, C=C, xo5=xo5, rnd=rnd):
            a, b, c = b2f(st.f[A]), b2f(st.f[B]), b2f(st.f[C])
            try:
                if xo5 == 18:
                    v = a / b if b != 0 else (math.nan if a == 0 or a != a else math.copysign(math.inf, a) * math.copysign(1, b))
                elif xo5 == 20:
                    v = a - b
                elif xo5 == 21:
                    v = a + b
                elif xo5 == 25:
                    v = a * c           # fmul: rC is in the C field (bits 6-10)
                elif xo5 == 23:
                    v = c if a >= 0 else b
                else:
                    v = _fma(a, c, b, xo5)
            except (OverflowError, ZeroDivisionError):
                v = math.inf
            st.f[D] = f2b(rnd(v))
        return f
    if op == 63 and xo10 == 0 or op == 63 and xo10 == 32:   # fcmpu fcmpo
        crf = (w >> 23) & 7

        def f(st, A=A, B=B, crf=crf):
            a, b = b2f(st.f[A]), b2f(st.f[B])
            _setcrf(st, crf, 1 if (a != a or b != b) else (8 if a < b else (4 if a > b else 2)))
        return f
    if op == 63:
        if Rc:
            nope("fp record form")
        if xo10 == 72:
            return lambda st, D=D, B=B: st.f.__setitem__(D, st.f[B])
        if xo10 == 40:
            return lambda st, D=D, B=B: st.f.__setitem__(D, st.f[B] ^ (1 << 63))
        if xo10 == 264:
            return lambda st, D=D, B=B: st.f.__setitem__(D, st.f[B] & ~(1 << 63))
        if xo10 == 136:
            return lambda st, D=D, B=B: st.f.__setitem__(D, st.f[B] | (1 << 63))
        if xo10 == 12:
            return lambda st, D=D, B=B: st.f.__setitem__(D, f2b(to_single(b2f(st.f[B]))))
        if xo10 in (14, 15):
            tr = xo10 == 15
            return lambda st, D=D, B=B, tr=tr: st.f.__setitem__(D, 0xFFF8000000000000 | ctiw(b2f(st.f[B]), tr))
        nope({583: "mffs", 711: "mtfsf", 134: "mtfsfi", 38: "mtfsb1", 70: "mtfsb0", 64: "mcrfs"}.get(xo10, "op63 xo=%d" % xo10))
    nope("op59 xo=%d" % xo5)


def _fma(a, c, b, xo5):
    # fmsub: a*c - b; fmadd: a*c + b; fnmsub: -(a*c - b); fnmadd: -(a*c + b)
    from fractions import Fraction
    sub = xo5 in (28, 30)
    neg = xo5 in (30, 31)
    if all(math.isfinite(x) for x in (a, b, c)):
        t = Fraction(a) * Fraction(c) + (-Fraction(b) if sub else Fraction(b))
        v = float(t)
        if v == 0 and (a * c) == 0 and b == 0:
            v = a * c + (-b if sub else b)
    else:
        v = a * c + (-b if sub else b)
    return -v if neg else v


def frame_helper(mem, target):
    """[(op, K, disp)] if the words at `target` are an MWCC frame helper, else None: `stw|lwz|stfd|lfd rK, (K-32)*size(r11)` for K = N..31
    (N >= 14) then `blr` (_savegpr_N, _restgpr_N, _savefpr_N, _restfpr_N). Recognised by the bytes, never by a name: symbols.txt has
    `__save_gpr+0x8` where the asm says `_savegpr_16`."""
    try:
        w = mem.rd(target, 4)
        op, k = w >> 26, (w >> 21) & 31
        size = {36: 4, 32: 4, 54: 8, 50: 8}.get(op)
        if size is None or k < 14:
            return None
        out = []
        for j in range(k, 32):
            w = mem.rd(target + 4 * (j - k), 4)
            if w >> 26 != op or (w >> 21) & 31 != j or (w >> 16) & 31 != 11 or sx16(w) != (j - 32) * size:
                return None
            out.append((op, j, sx16(w)))
        return out if mem.rd(target + 4 * (32 - k), 4) == 0x4E800020 else None
    except EmuError:
        return None


class Callbacks:
    """Interface the runner gives the interpreter: stubs for calls, the return path."""
    SENTINEL = 0xFFFFFFFC

    def __init__(self, stubs, lo, hi):
        self.stubs, self.lo, self.hi = stubs, lo, hi
        self.helpers = {}

    def inside(self, addr):
        return self.lo <= addr < self.hi

    def helper(self, st, target):
        if target not in self.helpers:
            self.helpers[target] = frame_helper(st.mem, target)
        return self.helpers[target]

    def call(self, st, target, ret):
        h = self.helper(st, target)
        if h is not None:      # a frame helper moves registers to / from the frame at r11: it is part of the function, not a call
            for op, k, d in h:
                ea = (st.r[11] + d) & M32
                if op == 36:
                    st.mem.wr(ea, 4, st.r[k])
                elif op == 32:
                    st.r[k] = st.mem.rd(ea, 4)
                elif op == 54:
                    st.mem.wr(ea, 8, st.f[k])
                else:
                    st.f[k] = st.mem.rd(ea, 8)
            if ret is not None:
                st.lr = ret
            return
        fn = self.stubs.get(target)
        if fn is None:
            raise EmuError("call to %#x (%s) which the spec has no stub for: add it to \"callees\"" % (target, st.mem.retail.name_at(target)))
        if ret is not None:
            st.lr = ret
        res = fn(st)                 # the stub reads its arguments, then the volatile registers are lost, then it returns
        for i in (0, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12):
            st.r[i] = POISON_R + 0x100 + i
        for i in range(0, 14):
            st.f[i] = POISON_F + 0x100 + i
        for fld in (0, 1, 5, 6, 7):
            _setcrf(st, fld, 0x5)
        st.ctr = POISON_R + 0x200
        if res:
            if res[0] == "i":
                st.r[3] = res[1] & M32
            else:
                st.f[1] = f2b(res[1])

    def ret(self, st):
        if st.lr == self.SENTINEL:
            return "done"
        return st.lr


def run(st, code, entry, cb, max_steps=2_000_000):
    st.callbacks = cb
    st.pc = entry
    st.lr = cb.SENTINEL
    pc = entry
    tr = st.trace
    while True:
        st.steps += 1
        if st.steps > max_steps:
            raise EmuError("more than %d instructions: a loop that does not end?" % max_steps)
        f = code.get(pc)
        if f is None:
            raise EmuError("pc %#x is outside the decoded function (%s)" % (pc, st.mem.retail.name_at(pc)))
        if tr is not None:
            tr(pc, st)
        n = f(st)
        if n is None:
            pc += 4
        elif n == "done":
            return
        else:
            pc = n



def _selftest():
    """Negative and positive cases of the two recognisers that decide what is NOT a call / NOT a paired single (hand-assembled words)."""
    def d_form(op, rt, ra, d):
        return (op << 26) | (rt << 21) | (ra << 16) | (d & 0xFFFF)

    def psq(op, fr, ra, d, w=0, i=0):
        return (op << 26) | (fr << 21) | (ra << 16) | (w << 15) | (i << 12) | (d & 0xFFF)
    fails = []

    def check(name, got, want):
        if got != want:
            fails.append("%s: got %r, wanted %r" % (name, got, want))
    stfd, lfd = d_form(54, 31, 1, 0x1E0), d_form(50, 31, 1, 0x1E0)
    good = [stfd, psq(60, 31, 1, 0x1E8), 0x60000000, psq(56, 31, 1, 0x1E8), lfd]
    r = _frame_psq(good)
    check("frame save pair accepted", (r.get(1), r.get(3)), (True, True))
    check("psq_st without an earlier stfd", _frame_psq([psq(60, 31, 1, 0x1E8)])[0] is True, False)
    check("psq_st stfd after it", _frame_psq([psq(60, 31, 1, 0x1E8), stfd])[0] is True, False)
    check("psq_l without a later lfd", _frame_psq([stfd, psq(60, 31, 1, 0x1E8), psq(56, 31, 1, 0x1E8)])[2] is True, False)
    check("psq_l without the psq_st", _frame_psq([psq(56, 31, 1, 0x1E8), lfd])[0] is True, False)
    check("psq_l lfd 16 bytes apart", _frame_psq([stfd, psq(60, 31, 1, 0x1F0), psq(56, 31, 1, 0x1F0), lfd])[1] is True, False)
    check("W=1 (single float)", _frame_psq([stfd, psq(60, 31, 1, 0x1E8, w=1)])[1] is True, False)
    check("GQR 1", _frame_psq([stfd, psq(60, 31, 1, 0x1E8, i=1)])[1] is True, False)
    check("base r3 (data, not the frame)", _frame_psq([d_form(54, 31, 3, 0x1E0), psq(60, 31, 3, 0x1E8)])[1] is True, False)
    check("f13 (a volatile register)", _frame_psq([d_form(54, 13, 1, 0x1E0), psq(60, 13, 1, 0x1E8)])[1] is True, False)
    check("update form", _frame_psq([stfd, psq(61, 31, 1, 0x1E8)])[1] is True, False)

    class FakeMem:
        def __init__(self, words):
            self.w = words

        def rd(self, a, n):
            i = a // 4
            if a % 4 or not 0 <= i < len(self.w):
                raise EmuError("unmapped")
            return self.w[i]
    blr = 0x4E800020
    save26 = [d_form(36, k, 11, (k - 32) * 4) for k in range(26, 32)] + [blr]
    rest26 = [d_form(32, k, 11, (k - 32) * 4) for k in range(26, 32)] + [blr]
    fsave29 = [d_form(54, k, 11, (k - 32) * 8) for k in range(29, 32)] + [blr]
    check("_savegpr_26 shape", frame_helper(FakeMem(save26), 0), [(36, k, (k - 32) * 4) for k in range(26, 32)])
    check("_restgpr_26 shape", len(frame_helper(FakeMem(rest26), 0) or []), 6)
    check("_savefpr_29 shape", len(frame_helper(FakeMem(fsave29), 0) or []), 3)
    check("entry in the middle of the helper", len(frame_helper(FakeMem(save26), 8) or []), 4)
    bad_disp = list(save26)
    bad_disp[2] = d_form(36, 28, 11, -8)
    check("wrong displacement", frame_helper(FakeMem(bad_disp), 0), None)
    check("base r12", frame_helper(FakeMem([d_form(36, k, 12, (k - 32) * 4) for k in range(26, 32)] + [blr]), 0), None)
    check("no blr", frame_helper(FakeMem(save26[:-1] + [0x60000000]), 0), None)
    check("a store that stops at r30", frame_helper(FakeMem([d_form(36, k, 11, (k - 32) * 4) for k in range(26, 31)] + [blr]), 0), None)
    check("below r14", frame_helper(FakeMem([d_form(36, k, 11, (k - 32) * 4) for k in range(13, 32)] + [blr]), 0), None)
    check("unmapped target", frame_helper(FakeMem([]), 0), None)
    for f in fails:
        print("FAIL " + f)
    print("asmcheck_ppc selftest: %d check(s) failed" % len(fails) if fails else "asmcheck_ppc selftest: ok")
    return 1 if fails else 0


if __name__ == "__main__":
    import sys
    if "--selftest" in sys.argv[1:]:
        sys.exit(_selftest())
    print("asmcheck_ppc.py is the interpreter module of asmcheck.py (see its docstring); `--selftest` checks the frame-save and frame-helper recognisers")
    sys.exit(0 if "-h" in sys.argv[1:] or "--help" in sys.argv[1:] else 2)
