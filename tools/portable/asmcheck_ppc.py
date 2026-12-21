#!/usr/bin/env python3
"""PowerPC (Gekko, paired singles with qr0) interpreter for asmcheck.py: decodes the retail words of one function and runs them.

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
  paired    psq_l psq_lu psq_st psq_stu psq_lx psq_lux psq_stx psq_stux with qr0 (W = 0: two singles; W = 1: one, ps1 = 1.0 on a load), ps_add
            ps_sub ps_mul ps_div ps_madd ps_msub ps_nmadd ps_nmsub ps_muls0/1 ps_madds0/1 ps_sum0/1 ps_sel ps_merge00/01/10/11 ps_mr ps_neg
            ps_abs ps_nabs ps_cmpu0/o0/u1/o1. Every FPR has ps0 (a double, as for the scalar instructions) and ps1 (a single or None =
            undefined). Defined by: lfs family (both slots), psq_l, the ps ops. Left alone by lfd; undefined after a scalar arithmetic result and
            in a callee's volatile registers. Arithmetic / compares that read an undefined ps1 stop the run; a psq_st of one writes 0x7FC0DEAD.
  helpers   `bl` to MWCC's _savegpr_N / _restgpr_N / _savefpr_N / _restfpr_N (recognised by the words at the call target in the DOL: only
            `stw|lwz|stfd|lfd rK, (K-32)*size(r11)` for K = N..31 and `blr`) run inline as the real code: no log event, no register is poisoned
Not supported (named, address given): quantized paired singles (psq_* with qr1..qr7: GQR2..5 are set by OSInitFastCast), ps_res / ps_rsqrte,
fres/frsqrte (Gekko's estimate tables), record forms of the ps ops, sc/rfi,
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
        self.p1 = [None] * 32      # ps1 of each FPR (a single as a float); None = no instruction defined it (the caller's value)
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
    for idx, w in enumerate(words):
        pc = start + 4 * idx
        off = func_off + 4 * idx
        try:
            code[pc] = _one(w, pc, relocs.get(off), relocs.get(off + 2), target_of, lo, hi)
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


def _one(w, pc, rb, rh, target_of, lo, hi):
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
        return _psq_d(w, op, D, A, nope)
    if op == 4:
        return _ps(w, pc, D, A, B, Rc, nope)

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



def _sx12(v):
    v &= 0xFFF
    return v - 0x1000 if v & 0x800 else v


def _qsingle(mem, ea):
    return struct.unpack(">f", mem.rd(ea, 4).to_bytes(4, "big"))[0]


def _wsingle(mem, ea, x):
    mem.wr(ea, 4, struct.unpack(">I", struct.pack(">f", to_single(x)))[0])


PS1_POISON = 0x7FC0DEAD      # what a store of an undefined ps1 writes: a quiet NaN that no real value equals


def _psq_load(st, ea, K, w1):
    """psq_l / psq_lx with qr0 (unquantized singles): ps0 and ps1 from two words, or ps0 from one and ps1 = 1.0 (W = 1)."""
    st.f[K] = f2b(_qsingle(st.mem, ea))
    st.p1[K] = 1.0 if w1 else _qsingle(st.mem, (ea + 4) & M32)


def _psq_store(st, ea, K, w1):
    _wsingle(st.mem, ea, b2f(st.f[K]))
    if not w1:
        if st.p1[K] is None:
            st.mem.wr((ea + 4) & M32, 4, PS1_POISON)
        else:
            _wsingle(st.mem, (ea + 4) & M32, st.p1[K])


def _psq_d(w, op, D, A, nope):
    """psq_l psq_lu psq_st psq_stu (D-form): W = bit 15, I = bits 12-14 (the GQR), 12-bit displacement. Only qr0 is modelled: PAL's __OSPSInit and
    mathutil_init set GQR0 to 0 (unquantized singles) and nothing else writes it but OSLoadContext's restore of a saved value; GQR2..5 hold the
    u8 / u16 / s8 / s16 pairs mathutil_init loads (0x00040004 ...): not modelled."""
    name = {56: "psq_l", 57: "psq_lu", 60: "psq_st", 61: "psq_stu"}[op]
    w1, gq, d = (w >> 15) & 1, (w >> 12) & 7, _sx12(w & 0xFFF)
    if gq:
        nope(name, "%s f%d, %d(r%d), %d, qr%d: a quantized pair depends on GQR%d (set by mathutil_init to a u8 / u16 / s8 / s16 pair); only qr0 (unquantized singles) is modelled" % (name, D, d, A, w1, gq, gq))
    upd = op in (57, 61)
    if upd and A == 0:
        nope(name, "update form with rA = 0")
    load = op in (56, 57)

    def f(st, K=D, A=A, d=d, w1=w1, upd=upd, load=load):
        ea = ((st.r[A] if (A or upd) else 0) + d) & M32
        (_psq_load if load else _psq_store)(st, ea, K, w1)
        if upd:
            st.r[A] = ea
    return f


def _psq_x(w, xo6, D, A, B, nope):
    """psq_lx psq_stx psq_lux psq_stux (X-form, in opcode 4): W = bit 10, I = bits 7-9."""
    name = {6: "psq_lx", 7: "psq_stx", 38: "psq_lux", 39: "psq_stux"}[xo6]
    w1, gq = (w >> 10) & 1, (w >> 7) & 7
    if gq:
        nope(name, "%s with qr%d: only qr0 (unquantized singles) is modelled" % (name, gq))
    upd = xo6 in (38, 39)
    if upd and A == 0:
        nope(name, "update form with rA = 0")
    load = xo6 in (6, 38)

    def f(st, K=D, A=A, B=B, w1=w1, upd=upd, load=load):
        ea = ((st.r[A] if (A or upd) else 0) + st.r[B]) & M32
        (_psq_load if load else _psq_store)(st, ea, K, w1)
        if upd:
            st.r[A] = ea
    return f


def _ps_operand(st, i, which, pc):
    """ps0 / ps1 of FPR i as a float; an undefined ps1 stops the run (the value is whatever the caller left in the register)."""
    if which == 0:
        return b2f(st.f[i])
    v = st.p1[i]
    if v is None:
        raise EmuError("the paired-single instruction at %#x reads ps1 of f%d, which no instruction of the function defined (the caller's value is not modelled)" % (pc, i))
    return v


def _ps(w, pc, D, A, B, Rc, nope):
    """Opcode 4: paired-single arithmetic (A-form), moves / merges / compares (X-form) and the indexed psq forms. Every result is rounded to
    single, per slot; fused forms use the exact product (as the scalar fmadds). ps_res and ps_rsqrte (Gekko's estimate tables) are refused."""
    C = (w >> 6) & 31
    xo5 = (w >> 1) & 0x1F
    xo6 = (w >> 1) & 0x3F
    xo10 = (w >> 1) & 0x3FF
    if xo6 in (6, 7, 38, 39):
        return _psq_x(w, xo6, D, A, B, nope)
    aform = {10: "ps_sum0", 11: "ps_sum1", 12: "ps_muls0", 13: "ps_muls1", 14: "ps_madds0", 15: "ps_madds1", 18: "ps_div", 20: "ps_sub", 21: "ps_add",
             23: "ps_sel", 24: "ps_res", 25: "ps_mul", 26: "ps_rsqrte", 28: "ps_msub", 29: "ps_madd", 30: "ps_nmsub", 31: "ps_nmadd"}
    xform = {0: "ps_cmpu0", 32: "ps_cmpo0", 64: "ps_cmpu1", 96: "ps_cmpo1", 40: "ps_neg", 72: "ps_mr", 136: "ps_nabs", 264: "ps_abs",
             528: "ps_merge00", 560: "ps_merge01", 592: "ps_merge10", 624: "ps_merge11"}
    if xo5 in aform:
        nm = aform[xo5]
        if nm in ("ps_res", "ps_rsqrte"):
            nope(nm, "Gekko's estimate table is not modelled")
        if Rc:
            nope(nm, "record form (CR1) is not modelled")

        def f(st, D=D, A=A, B=B, C=C, nm=nm, pc=pc, xo5=xo5):
            def g(i, s):
                return _ps_operand(st, i, s, pc)
            res = []
            for s in (0, 1):
                if nm in ("ps_sum0", "ps_sum1"):
                    # ps_sum0: d0 = a0 + b1, d1 = c1.  ps_sum1: d0 = c0, d1 = a0 + b1
                    if (nm == "ps_sum0") == (s == 0):
                        v = g(A, 0) + g(B, 1)
                    else:
                        v = g(C, s)
                elif nm in ("ps_muls0", "ps_muls1"):
                    v = g(A, s) * g(C, 0 if nm == "ps_muls0" else 1)
                elif nm in ("ps_madds0", "ps_madds1"):
                    v = _fma(g(A, s), g(C, 0 if nm == "ps_madds0" else 1), g(B, s), 29)
                elif nm == "ps_div":
                    a, b = g(A, s), g(B, s)
                    v = a / b if b != 0 else (math.nan if a == 0 or a != a else math.copysign(math.inf, a) * math.copysign(1, b))
                elif nm == "ps_sub":
                    v = g(A, s) - g(B, s)
                elif nm == "ps_add":
                    v = g(A, s) + g(B, s)
                elif nm == "ps_sel":
                    v = g(C, s) if g(A, s) >= 0 else g(B, s)
                elif nm == "ps_mul":
                    v = g(A, s) * g(C, s)
                else:
                    v = _fma(g(A, s), g(C, s), g(B, s), xo5)
                res.append(to_single(v))
            st.f[D] = f2b(res[0])
            st.p1[D] = res[1]
        return f
    if xo10 in xform:
        nm = xform[xo10]
        if Rc:
            nope(nm, "record form (CR1) is not modelled")
        if nm.startswith("ps_cmp"):
            s = 0 if nm.endswith("0") else 1
            crf = (w >> 23) & 7

            def f(st, A=A, B=B, crf=crf, s=s, pc=pc):
                a, b = _ps_operand(st, A, s, pc), _ps_operand(st, B, s, pc)
                _setcrf(st, crf, 1 if (a != a or b != b) else (8 if a < b else (4 if a > b else 2)))
            return f
        if nm in ("ps_neg", "ps_mr", "ps_nabs", "ps_abs"):
            def f(st, D=D, B=B, nm=nm):
                b0, b1 = st.f[B], st.p1[B]
                if nm == "ps_neg":
                    b0, b1 = b0 ^ (1 << 63), None if b1 is None else -b1
                elif nm == "ps_abs":
                    b0, b1 = b0 & ~(1 << 63), None if b1 is None else abs(b1)
                elif nm == "ps_nabs":
                    b0, b1 = b0 | (1 << 63), None if b1 is None else -abs(b1)
                st.f[D], st.p1[D] = b0, b1
            return f
        pick_a, pick_b = int(nm[-2]), int(nm[-1])       # ps_mergeXY: d0 = slot X of a, d1 = slot Y of b (a moved value may be undefined)

        def f(st, D=D, A=A, B=B, pa=pick_a, pb=pick_b, pc=pc):
            v0 = _ps_operand(st, A, pa, pc)      # slot pa of a becomes ps0 (data): an undefined ps1 stops the run
            v1 = b2f(st.f[B]) if pb == 0 else st.p1[B]      # slot pb of b becomes ps1: an undefined one just moves
            st.f[D] = f2b(to_single(v0))
            st.p1[D] = v1
        return f
    nope("op4 xo=%d" % xo10)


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
            if not dbl:
                st.p1[D] = b2f(st.f[D])      # lfs fills both slots (the SDK's PSMTXIdentity relies on it); lfd leaves ps1 alone (MWCC's frame restore does)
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
                if n == 4:
                    st.p1[D] = b2f(st.f[D])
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
            st.p1[D] = None      # whether a scalar result also fills ps1 is not modelled: reading it later stops the run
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
        if xo10 in (72, 40, 264, 136, 12, 14, 15):
            def f(st, D=D, B=B, xo10=xo10):
                b = st.f[B]
                if xo10 == 72:
                    v = b
                elif xo10 == 40:
                    v = b ^ (1 << 63)
                elif xo10 == 264:
                    v = b & ~(1 << 63)
                elif xo10 == 136:
                    v = b | (1 << 63)
                elif xo10 == 12:
                    v = f2b(to_single(b2f(b)))
                else:
                    v = 0xFFF8000000000000 | ctiw(b2f(b), xo10 == 15)
                st.f[D] = v
                st.p1[D] = None
            return f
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
            st.p1[i] = None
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
    """Hand-assembled checks of what the interpreter decides without a retail image: paired-single semantics (both slots, W, the merges, sum,
    muls / madds, fused forms, moves, compares, an undefined ps1, quantized forms refused) and the MWCC frame-helper recogniser. The expected
    values are written out by hand from the Gekko manual, not computed by the code under test."""
    def d_form(op, rt, ra, d):
        return (op << 26) | (rt << 21) | (ra << 16) | (d & 0xFFFF)

    def psq(op, fr, ra, d, w=0, i=0):
        return (op << 26) | (fr << 21) | (ra << 16) | (w << 15) | (i << 12) | (d & 0xFFF)

    def pa(xo5, d, a, b, c=0):
        return (4 << 26) | (d << 21) | (a << 16) | (b << 11) | (c << 6) | (xo5 << 1)

    def px(xo10, d, a, b):
        return (4 << 26) | (d << 21) | (a << 16) | (b << 11) | (xo10 << 1)

    def pxx(xo6, d, a, b, w=0, i=0):
        return (4 << 26) | (d << 21) | (a << 16) | (b << 11) | (w << 10) | (i << 7) | (xo6 << 1)
    BLR = 0x4E800020
    fails = []

    def check(name, got, want):
        if got != want:
            fails.append("%s: got %r, wanted %r" % (name, got, want))

    class Region:
        start, end = 0, 0x10000

        def __init__(self):
            self.data = bytearray(0x10000)

    class Retail:
        def __init__(self):
            self.r = Region()

        def region_for(self, a):
            return self.r

        def name_at(self, a):
            return "%#x" % a

    def go(words, floats=(), regs=None, setup=None):
        """run `words` (+ blr) at 0x2000 on memory holding `floats` (singles) from 0x100; returns (state, [floats read back from 0x200..])."""
        rt = Retail()
        for i, x in enumerate(floats):
            rt.r.data[0x100 + 4 * i:0x104 + 4 * i] = struct.pack(">f", x)
        st = State(Mem(rt))
        st.r[3], st.r[4] = 0x100, 0x200
        for k, v in (regs or {}).items():
            st.r[k] = v
        if setup:
            setup(st)
        code = decode(list(words) + [BLR], 0x2000, 0, {}, lambda r: 0)
        run(st, code, 0x2000, Callbacks({}, 0x2000, 0x2000 + 4 * (len(words) + 1)))
        out = [struct.unpack(">f", st.mem.rd(0x200 + 4 * i, 4).to_bytes(4, "big"))[0] for i in range(8)]
        return st, out
    # psq_l / psq_st of qr0: both slots; W = 1 loads one float and ps1 = 1.0, stores one
    check("psq_l + psq_st copy the pair", go([psq(56, 1, 3, 0), psq(60, 1, 4, 0)], [1.5, -2.5])[1][:2], [1.5, -2.5])
    check("psq_l W=1: ps1 is 1.0", go([psq(56, 1, 3, 0, w=1), psq(60, 1, 4, 0)], [1.5, -2.5])[1][:2], [1.5, 1.0])
    check("psq_st W=1 stores one word", go([psq(56, 1, 3, 0), psq(60, 1, 4, 0, w=1)], [1.5, -2.5])[1][:2], [1.5, 0.0])
    check("lfs fills both slots", go([d_form(48, 1, 3, 0), psq(60, 1, 4, 0)], [7.25])[1][:2], [7.25, 7.25])
    st, _ = go([psq(57, 1, 3, 4)], [0.0, 0.0, 0.0, 9.0, 3.5])      # psq_lu f1, 4(r3): r3 += 4, loads (0.0 at +4, 0.0 at +8)
    check("psq_lu updates rA", st.r[3], 0x104)
    check("psq_lx / psq_stx pair", go([pxx(6, 1, 3, 5), pxx(7, 1, 4, 5)], regs={5: 0}, floats=[1.0, 2.0])[1][:2], [1.0, 2.0])
    # arithmetic, per slot, every result a single: ps_add 3.0 / -5.0 ...
    f0 = [1.5, -2.5, 4.0, 0.5]       # f1 = (1.5, -2.5), f2 = (4.0, 0.5)
    pre = [psq(56, 1, 3, 0), psq(56, 2, 3, 8)]
    for name, ins, want in (
            ("ps_add", pa(21, 3, 1, 2), [5.5, -2.0]), ("ps_sub", pa(20, 3, 1, 2), [-2.5, -3.0]), ("ps_mul", pa(25, 3, 1, 0, 2), [6.0, -1.25]),
            ("ps_div", pa(18, 3, 1, 2), [0.375, -5.0]),
            ("ps_madd (a*c + b)", pa(29, 3, 1, 1, 2), [7.5, -3.75]), ("ps_msub (a*c - b)", pa(28, 3, 1, 1, 2), [4.5, 1.25]),
            ("ps_nmadd", pa(31, 3, 1, 1, 2), [-7.5, 3.75]), ("ps_nmsub", pa(30, 3, 1, 1, 2), [-4.5, -1.25]),
            ("ps_muls0 (c0 in both)", pa(12, 3, 1, 0, 2), [6.0, -10.0]), ("ps_muls1 (c1 in both)", pa(13, 3, 1, 0, 2), [0.75, -1.25]),
            ("ps_madds0", pa(14, 3, 1, 1, 2), [7.5, -12.5]), ("ps_madds1", pa(15, 3, 1, 1, 2), [2.25, -3.75]),
            ("ps_sum0 (a0 + b1, c1)", pa(10, 3, 1, 2, 1), [2.0, -2.5]),
            ("ps_sum1 (c0, a0 + b1)", pa(11, 3, 1, 2, 2), [4.0, 2.0]),
            ("ps_sel (a >= 0 ? c : b)", pa(23, 3, 1, 2, 1), [1.5, 0.5]),
            ("ps_merge00", px(528, 3, 1, 2), [1.5, 4.0]), ("ps_merge01", px(560, 3, 1, 2), [1.5, 0.5]),
            ("ps_merge10", px(592, 3, 1, 2), [-2.5, 4.0]), ("ps_merge11", px(624, 3, 1, 2), [-2.5, 0.5]),
            ("ps_mr", px(72, 3, 0, 2), [4.0, 0.5]), ("ps_neg", px(40, 3, 0, 1), [-1.5, 2.5]), ("ps_abs", px(264, 3, 0, 1), [1.5, 2.5]),
            ("ps_nabs", px(136, 3, 0, 1), [-1.5, -2.5])):
        check(name, go(pre + [ins, psq(60, 3, 4, 0)], f0)[1][:2], want)
    check("ps_sel takes c when a == 0.0", go(pre + [pa(23, 3, 1, 2, 1), psq(60, 3, 4, 0)], [0.0, 1.0, 4.0, 0.5])[1][:2], [0.0, 1.0])
    # an undefined ps1 moved into ps0 stops the run; into ps1 it just moves (and is still undefined)
    for name, ins in (("ps_merge10", px(592, 3, 1, 2)), ("ps_merge11", px(624, 3, 1, 2))):
        try:
            go([d_form(50, 1, 3, 0), d_form(50, 2, 3, 0), ins])
            fails.append("%s of an undefined a1 into ps0 did not stop" % name)
        except EmuError as e:
            check(name + " message", "reads ps1 of f1" in str(e), True)
    st, _ = go([d_form(48, 1, 3, 0), d_form(50, 2, 3, 0), px(560, 3, 1, 2), psq(60, 3, 4, 0)], [2.0, 2.0])      # ps_merge01: (a0, b1), b1 undefined
    check("ps_merge01 moves an undefined b1 into ps1", (st.p1[3] is None, st.mem.rd(0x204, 4)), (True, PS1_POISON))
    # a result is rounded to single in both slots (the exact double product of two singles is not a single)
    st, _ = go([psq(56, 1, 3, 0), pa(25, 2, 1, 0, 1)], [0.1, 0.3])
    prod = [struct.unpack(">f", struct.pack(">f", 0.1))[0] ** 2, struct.unpack(">f", struct.pack(">f", 0.3))[0] ** 2]
    check("ps_mul result is a single (ps0)", (b2f(st.f[2]) == to_single(prod[0]), b2f(st.f[2]) != prod[0]), (True, True))
    check("ps_mul result is a single (ps1)", (st.p1[2] == to_single(prod[1]), st.p1[2] != prod[1]), (True, True))
    # compares: ps_cmpu0 sets CR field from ps0, ps_cmpu1 from ps1
    st, _ = go(pre + [px(0, 0, 1, 2), px(64, 4, 1, 2)], f0)
    check("ps_cmpu0 (1.5 < 4.0) -> cr0 LT", (st.cr >> 28) & 0xF, 8)
    check("ps_cmpu1 (-2.5 < 0.5) -> cr1 LT", (st.cr >> 24) & 0xF, 8)
    # ps1 that nothing defined: arithmetic on it stops the run, a store writes a poison word
    try:
        go([d_form(50, 1, 3, 0), pa(21, 2, 1, 1)], [0.0, 0.0])        # lfd leaves ps1 alone: undefined
        fails.append("ps_add on an undefined ps1 did not stop")
    except EmuError as e:
        check("undefined ps1 message", "reads ps1 of f1" in str(e), True)
    check("a store of an undefined ps1 writes the poison word", go([d_form(50, 1, 3, 0), psq(60, 1, 4, 0)], [0.0, 0.0])[0].mem.rd(0x204, 4), PS1_POISON)
    check("a scalar result leaves ps1 undefined", go([d_form(48, 1, 3, 0), d_form(48, 2, 3, 4), 0xEC22082A, psq(60, 1, 4, 0)], [1.0, 2.0])[0].mem.rd(0x204, 4), PS1_POISON)    # fadds f1, f2, f1
    # refused: quantized, estimate tables, records
    for name, words, why in (("psq_l qr2", [psq(56, 1, 3, 0, i=2)], "GQR2"), ("psq_st qr3", [psq(60, 1, 3, 0, i=3)], "qr3"), ("psq_lx qr2", [pxx(6, 1, 3, 4, i=2)], "qr2"),
                             ("ps_res", [pa(24, 1, 0, 2)], "estimate table"), ("ps_rsqrte", [pa(26, 1, 0, 2)], "estimate table"), ("ps_add.", [pa(21, 1, 1, 2) | 1], "record form")):
        try:
            decode(words + [BLR], 0x2000, 0, {}, lambda r: 0)
            fails.append("%s was accepted" % name)
        except Unsupported as e:
            check(name + " reason", why in str(e), True)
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
    print("asmcheck_ppc.py is the interpreter module of asmcheck.py (see its docstring); `--selftest` checks the paired-single semantics and the frame-helper recogniser")
    sys.exit(0 if "-h" in sys.argv[1:] or "--help" in sys.argv[1:] else 2)
