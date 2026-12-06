#ifndef FZGX_PPCFP_H
#define FZGX_PPCFP_H

#include "types.h"

/* Gekko floating-point operations for the portable C that replaces retail's asm kernels (mathutil.s,
 * the inline-asm kernels of include/mathutil_*.h and psvec_*.h). Outside MWCC only: under MWCC the
 * kernels are the original asm. Each helper performs one PowerPC instruction with its rounding:
 *   fmadds etc.  one rounding to single of the exact a*c +- b;
 *   fmuls/fadds  one rounding to single.
 * The results do not depend on the compiler's -ffp-contract mode, because
 *   - every fused operation is an explicit __builtin_fmaf (never a separate mul and add);
 *   - a plain product that feeds a plain add or subtract goes through fzgx_fmuls, which is an fma
 *     with a -0 addend (a*c + -0 == a*c for every value, signed zero included), so the compiler has no
 *     multiply left to contract into the add.
 * A one-ulp difference here is amplified by the physics and the collision code until a replay of a
 * real console run diverges, so these are not "close enough" operations. */
#ifndef __MWERKS__

#define FZGX_PPCFP static inline __attribute__((always_inline, unused))

/* a * c + b */
FZGX_PPCFP f32 fzgx_fmadds(f32 a, f32 c, f32 b) { return __builtin_fmaf(a, c, b); }
/* a * c - b */
FZGX_PPCFP f32 fzgx_fmsubs(f32 a, f32 c, f32 b) { return __builtin_fmaf(a, c, -b); }
/* -(a * c + b); the sign of an exact zero differs from fma(-a, c, -b) */
FZGX_PPCFP f32 fzgx_fnmadds(f32 a, f32 c, f32 b) { return -__builtin_fmaf(a, c, b); }
/* -(a * c - b) = b - a * c */
FZGX_PPCFP f32 fzgx_fnmsubs(f32 a, f32 c, f32 b) { return -__builtin_fmaf(a, c, -b); }
/* a * c */
FZGX_PPCFP f32 fzgx_fmuls(f32 a, f32 c) { return __builtin_fmaf(a, c, -0.0f); }
/* a + b, a - b: their operands never come from a bare multiply (see above) */
FZGX_PPCFP f32 fzgx_fadds(f32 a, f32 b) { return a + b; }
FZGX_PPCFP f32 fzgx_fsubs(f32 a, f32 b) { return a - b; }

typedef union FzgxPpcFpBits {
    f64 d;
    u64 u;
} FzgxPpcFpBits;

/* Round the mantissa of the C operand of a single-precision multiply to 25 bits, as Gekko's
 * multiplier does (it only matters for operands that are not already single precision: the
 * frsqrte estimate). Rounds half up on the first dropped bit. */
FZGX_PPCFP f64 fzgx_ppc_force25(f64 d)
{
    FzgxPpcFpBits b;
    b.d = d;
    b.u = (b.u & 0xFFFFFFFFF8000000ULL) + (b.u & 0x8000000ULL);
    return b.d;
}

/* round_single(a * c + b) for single a and c and a double b that is the exact product of two
 * singles (retail's `fmul` of two singles followed by fmadds/fmsubs). One rounding to single of the
 * exact sum: a*c is exact in f64, p + b rounds to f64 once, and that second rounding is the only one
 * that can disagree with a direct single rounding, when the f64 sum lands exactly on a tie between
 * two singles. The tie is broken by the sign of the error of the f64 sum (TwoSum). Results in the
 * single subnormal range are not handled (not reached by the callers). */
FZGX_PPCFP f32 fzgx_fmadds_wide(f32 a, f32 c, f64 b)
{
    f64 p = (f64)a * (f64)c;
    f64 s = p + b;
    f64 bb = s - p;
    f64 err = (p - (s - bb)) + (b - bb);
    FzgxPpcFpBits t;

    t.d = s;
    if ((t.u & 0x1FFFFFFFULL) == 0x10000000ULL && err != 0.0) {
        /* move one f64 ulp towards the exact value: away from the tie */
        if ((err > 0.0) == (s > 0.0)) {
            t.u += 1;
        } else {
            t.u -= 1;
        }
        s = t.d;
    }
    return (f32)s;
}

FZGX_PPCFP f32 fzgx_fmsubs_wide(f32 a, f32 c, f64 b) { return fzgx_fmadds_wide(a, c, -b); }

/* fzgx_fmadds_wide / fzgx_fmsubs_wide with the product of the two singles pinned as a plain product (an fma
 * with a -0 addend, what FZGX_DMUL expands to outside MWCC), so that no -ffp-contract mode can fuse it into the
 * sum, the error terms or the double product the caller passes as `b` (which the caller writes with FZGX_DMUL
 * too). The product of two singles is exact in double, so the fused and the plain forms hold the same value;
 * what this changes is the number of fused instructions the host emits, which is then the same in all three
 * modes (retail's fused operation here is the fmadds/fmsubs only). */
FZGX_PPCFP f32 fzgx_fmadds_widep(f32 a, f32 c, f64 b)
{
    f64 p = __builtin_fma((f64)a, (f64)c, -0.0);
    f64 s = p + b;
    f64 bb = s - p;
    f64 err = (p - (s - bb)) + (b - bb);
    FzgxPpcFpBits t;

    t.d = s;
    if ((t.u & 0x1FFFFFFFULL) == 0x10000000ULL && err != 0.0) {
        if ((err > 0.0) == (s > 0.0)) {
            t.u += 1;
        } else {
            t.u -= 1;
        }
        s = t.d;
    }
    return (f32)s;
}

FZGX_PPCFP f32 fzgx_fmsubs_widep(f32 a, f32 c, f64 b) { return fzgx_fmadds_widep(a, c, -b); }

/* WARNING (owner decision 2026-12-05, see docs/SOURCE_IMPORT_POLICY.md): the 32-entry table below is not
 * ours. It is the hardware-measured frsqrte_expected of Dolphin (Source/Core/Common/FloatUtils.cpp), a
 * GPL-2.0-or-later project, and this repository is CC0. The owner admitted it as factual hardware data
 * (32 base/decrement pairs measured on silicon, not derivable from a formula, no code copied), knowing the
 * licence question is unsettled. Do not copy this table out of the repository as CC0 data, and do not
 * extend it with more Dolphin material. If the question is ever settled against us, delete the table
 * and replace it with values measured on a console; nothing else in this file depends on its origin.
 *
 * One round of frsqrte: Gekko's 1/sqrt estimate. Index: the low bit of the biased exponent and the top
 * 4 bits of the mantissa (32 entries), then a linear step of 11 more mantissa bits. The table is the
 * hardware-measured frsqrte_expected of Dolphin (Source/Core/Common/FloatUtils.cpp, GPL-2.0-or-later);
 * the retail kernels refine it with Newton steps, and the estimate's last bits are visible in the
 * refined result. Zero gives infinity of the sign of the zero, a negative number NaN, +inf zero. */
typedef struct FzgxFrsqrteEntry {
    s32 base;
    s32 dec;
} FzgxFrsqrteEntry;

static const FzgxFrsqrteEntry fzgx_frsqrte_table[32] = {
    {0x1a7e800, -0x568}, {0x17cb800, -0x4f3}, {0x1552800, -0x48d}, {0x130c000, -0x435},
    {0x10f2000, -0x3e7}, {0x0eff000, -0x3a2}, {0x0d2e000, -0x365}, {0x0b7c000, -0x32e},
    {0x09e5000, -0x2fc}, {0x0867000, -0x2d0}, {0x06ff000, -0x2a8}, {0x05ab800, -0x283},
    {0x046a000, -0x261}, {0x0339800, -0x243}, {0x0218800, -0x226}, {0x0105800, -0x20b},
    {0x3ffa000, -0x7a4}, {0x3c29000, -0x700}, {0x38aa000, -0x670}, {0x3572000, -0x5f2},
    {0x3279000, -0x584}, {0x2fb7000, -0x524}, {0x2d26000, -0x4cc}, {0x2ac0000, -0x47e},
    {0x2881000, -0x43a}, {0x2665000, -0x3fa}, {0x2468000, -0x3c2}, {0x2287000, -0x38e},
    {0x20c1000, -0x35e}, {0x1f12000, -0x332}, {0x1d79000, -0x30a}, {0x1bf4000, -0x2e6},
};

FZGX_PPCFP f64 fzgx_frsqrte(f64 val)
{
    FzgxPpcFpBits v;
    u64 mant;
    u64 sign;
    u64 exp;
    u64 exp_lsb;
    s64 half;
    s32 i;
    FzgxPpcFpBits out;

    v.d = val;
    mant = v.u & ((1ULL << 52) - 1);
    sign = v.u & (1ULL << 63);
    exp = v.u & (0x7FFULL << 52);
    if (mant == 0 && exp == 0) {
        out.u = sign | (0x7FFULL << 52);
        return out.d;
    }
    if (exp == (0x7FFULL << 52)) {
        if (mant == 0) {
            out.u = sign ? 0x7FF8000000000000ULL : 0;
            return out.d;
        }
        return val;
    }
    if (sign) {
        out.u = 0x7FF8000000000000ULL;
        return out.d;
    }
    if (exp == 0) {
        /* denormal: normalise */
        do {
            exp -= 1ULL << 52;
            mant <<= 1;
        } while (!(mant & (1ULL << 52)));
        mant &= (1ULL << 52) - 1;
        exp += 1ULL << 52;
    }
    exp_lsb = exp & (1ULL << 52);
    half = (s64)(exp - (0x3FEULL << 52));
    half = half < 0 ? -((-half) / 2) : half / 2;
    exp = (u64)(((s64)(0x3FFULL << 52) - half)) & (0x7FFULL << 52);
    i = (s32)((exp_lsb | mant) >> 37);
    out.u = sign | exp | ((u64)(s64)(fzgx_frsqrte_table[i / 2048].base + fzgx_frsqrte_table[i / 2048].dec * (i % 2048)) << 26);
    return out.d;
}

/* The shared Newton refinement of mathutil.s (approx_rsqrt), 0.5f = the locked cache constant at
 * +0x1A0: two steps y = y * (1.5 - (0.5 * x) * y * y) from the frsqrte estimate. Only the first
 * y * y sees a non-single operand (the estimate): its C operand goes through force25. x is a positive
 * normal single. */
FZGX_PPCFP f32 fzgx_ppc_rsqrt(f32 x)
{
    f32 half_x = fzgx_fmuls(0.5f, x);
    f64 est = fzgx_frsqrte((f64)x);
    f32 sq = (f32)(est * fzgx_ppc_force25(est));
    f32 corr = fzgx_fnmsubs(sq, half_x, 1.5f);
    f32 y = (f32)(est * (f64)corr);

    sq = fzgx_fmuls(y, y);
    corr = fzgx_fnmsubs(sq, half_x, 1.5f);
    return fzgx_fmuls(y, corr);
}

#undef FZGX_PPCFP
#endif /* !__MWERKS__ */

/* A product that retail multiplies on its own (fmuls) before it is added or subtracted, in code that
 * is compiled from C under MWCC with `#pragma fp_contract off`. MWCC keeps the original expression
 * `a * c`; every other compiler gets the multiply that cannot be contracted into the add. */
#ifdef __MWERKS__
#define FZGX_FMULS(a, c) ((a) * (c))
#else
#define FZGX_FMULS(a, c) fzgx_fmuls((a), (c))
#endif

/* The statements `acc += a * c;` and `acc -= a * c;` where retail fuses the product (fmadds, fnmsubs):
 * the same statement under MWCC, one explicit fused operation elsewhere. */
#ifdef __MWERKS__
#define FZGX_MADD_EQ(acc, a, c) ((acc) += (a) * (c))
#define FZGX_MSUB_EQ(acc, a, c) ((acc) -= (a) * (c))
#define FZGX_ADD_MUL(b, a, c) ((b) + (a) * (c))
#else
#define FZGX_MADD_EQ(acc, a, c) ((acc) = fzgx_fmadds((a), (c), (acc)))
#define FZGX_MSUB_EQ(acc, a, c) ((acc) = fzgx_fnmsubs((a), (c), (acc)))
#define FZGX_ADD_MUL(b, a, c) fzgx_fmadds((a), (c), (b))
#endif

#endif
