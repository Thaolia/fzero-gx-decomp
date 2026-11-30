#ifndef PSVEC_QUANT_H
#define PSVEC_QUANT_H

#include "types.h"

/* Quantized paired-single kernels (non-zero GQR). Not in psvec.h for the same reason as
 * psvec_fill.h: a new inline function there renumbers @N literals in every includer.
 *
 * These are C loops around asm statements, not hand-written functions. Update-form kernels are
 * macros, because an inline function's register parameters are copies and `psq_lu` must advance
 * the caller's pointer. The optimizer still treats the block as loop body: it hoists the constant
 * loads, adds the loop guard and unrolls (`srwi. r0, n, 2; mtctr r0; beq`, then a remainder
 * loop), so `blelr`/`beqlr` and the 4x/8x copies in retail are compiler output. A kernel's
 * physical registers are fixed; its `register` locals are colored by the allocator.
 *
 * Validated byte-exact 2026-11-07: fn_12_12324 (psq3_row), fn_8003B9AC (psq2_merge4),
 * fn_8003BB30 (psq27_merge2). */

#ifdef __MWERKS__
/* Four qr3 pairs from src+0,4,8,12 to dst+0,2,4,6. Declaring the locals d, c, b, a gives retail's
 * ascending f0..f3. Constant offsets on src fold into the displacement. */
static inline void psq3_row(const register void *src, register void *dst) {
    register f32 d, c, b, a;
    asm {
        psq_l a, 0(src), 0, 3
        psq_l b, 4(src), 0, 3
        psq_l c, 8(src), 0, 3
        psq_l d, 12(src), 0, 3
        psq_st a, 0(dst), 0, 3
        psq_st b, 2(dst), 0, 3
        psq_st c, 4(dst), 0, 3
        psq_st d, 6(dst), 0, 3
    }
}

/* Two pairs from a and one each from b and c, scaled (ps_madd x, x, k, k0), merged, then four
 * pairs stored; every access pre-increments by 2 and uses qr2. Use with `i += 4`. */
#define psq2_merge4(d, a, b, c, k0, k1, k2, k3) \
    asm { \
        psq_lu f4, 2(a), 0, 2; \
        psq_lu f6, 2(b), 0, 2; \
        ps_madd f4, f4, k1, k0; \
        ps_madd f6, f6, k2, k0; \
        psq_lu f5, 2(a), 0, 2; \
        psq_lu f7, 2(c), 0, 2; \
        ps_madd f5, f5, k1, k0; \
        ps_madd f7, f7, k3, k0; \
        ps_merge00 f8, f4, f6; \
        ps_merge10 f4, f4, f7; \
        psq_stu f8, 2(d), 0, 2; \
        psq_stu f4, 2(d), 0, 2; \
        ps_merge01 f4, f5, f6; \
        ps_merge11 f5, f5, f7; \
        psq_stu f4, 2(d), 0, 2; \
        psq_stu f5, 2(d), 0, 2; \
    }

/* The scale pairs psq27_merge2 reads from f4 and f5, set up before the loop. */
#define psq27_merge2_setup(k1, k2, k3) \
    asm { \
        ps_merge00 f4, k1, k2; \
        ps_merge00 f5, k1, k3; \
    }

/* One pair from a (qr2) and one each from b and c (qr7), summed, scaled by f4/f5, two pairs
 * stored; every access pre-increments by 2. Use with `i += 2`. Declare the temporaries
 * t1, t2, t3 after the constants: they reuse the constants' registers once those are dead. */
#define psq27_merge2(d, a, b, c, k0, t1, t2, t3) \
    asm { \
        psq_lu t1, 2(a), 0, 2; \
        psq_lu t3, 2(c), 0, 7; \
        psq_lu t2, 2(b), 0, 7; \
        ps_sum0 t3, t3, t1, t3; \
        ps_sum1 t1, t2, t1, t2; \
        ps_merge10 t3, t3, t3; \
        ps_madd t1, t1, f4, k0; \
        ps_madd t3, t3, f5, k0; \
        psq_stu t1, 2(d), 0, 2; \
        psq_stu t3, 2(d), 0, 2; \
    }

#else
/* Portable C over the quantizer model of gqr.h, reading GQR2/GQR3/GQR7 through
 * fzgx_platform_get_gqr at each use (the THP decoder programs GQR2 and GQR7, see gqr_set*_decode;
 * the movie decoder programs GQR3). Pairs are lane 0 then lane 1; every update-form access
 * advances the caller's pointer by 2 before it is used, as psq_lu/psq_stu do. The k operands
 * are scalars, so both lanes of each ps_madd use the same value. ps_madd rounds the fused
 * a * c + b once to single precision; here the product is exact in f64 and the sum rounds to
 * f64, then to f32 (one ulp apart in rare halfway cases). ps_sum0/ps_sum1 are single adds.
 * The asm's fixed f4..f8 are locals of each expansion; the scale pairs of psq27_merge2_setup
 * are two arrays it declares (psq27_f4, psq27_f5) in the caller's scope, which psq27_merge2
 * reads. The t1..t3 arguments name the asm's register temporaries and are not used here. */
#include "gqr.h"

#define PSQ_MADD(x, k, k0) ((f32)((f64)(x) * (k) + (k0)))
#define PSQ_ADVANCE(p) ((p) = (void *)((u8 *)(p) + 2))

static inline void psq3_row(const void *src, void *dst) {
    u32 q3 = fzgx_platform_get_gqr(3);
    f32 v[8];
    u32 k;
    for (k = 0; k < 4; k++) {
        v[k * 2 + 0] = gqr_load(q3, (const u8 *)src + k * 4, 0);
        v[k * 2 + 1] = gqr_load(q3, (const u8 *)src + k * 4, 1);
    }
    for (k = 0; k < 4; k++) {
        gqr_store(q3, (u8 *)dst + k * 2, 0, v[k * 2 + 0]);
        gqr_store(q3, (u8 *)dst + k * 2, 1, v[k * 2 + 1]);
    }
}

#define psq2_merge4(d, a, b, c, k0, k1, k2, k3) \
    { \
        u32 psq_q2 = fzgx_platform_get_gqr(2); \
        f32 psq_f4[2], psq_f5[2], psq_f6[2], psq_f7[2]; \
        PSQ_ADVANCE(a); \
        psq_f4[0] = PSQ_MADD(gqr_load(psq_q2, (a), 0), k1, k0); \
        psq_f4[1] = PSQ_MADD(gqr_load(psq_q2, (a), 1), k1, k0); \
        PSQ_ADVANCE(b); \
        psq_f6[0] = PSQ_MADD(gqr_load(psq_q2, (b), 0), k2, k0); \
        psq_f6[1] = PSQ_MADD(gqr_load(psq_q2, (b), 1), k2, k0); \
        PSQ_ADVANCE(a); \
        psq_f5[0] = PSQ_MADD(gqr_load(psq_q2, (a), 0), k1, k0); \
        psq_f5[1] = PSQ_MADD(gqr_load(psq_q2, (a), 1), k1, k0); \
        PSQ_ADVANCE(c); \
        psq_f7[0] = PSQ_MADD(gqr_load(psq_q2, (c), 0), k3, k0); \
        psq_f7[1] = PSQ_MADD(gqr_load(psq_q2, (c), 1), k3, k0); \
        PSQ_ADVANCE(d); \
        gqr_store(psq_q2, (d), 0, psq_f4[0]); /* ps_merge00 f8, f4, f6 */ \
        gqr_store(psq_q2, (d), 1, psq_f6[0]); \
        PSQ_ADVANCE(d); \
        gqr_store(psq_q2, (d), 0, psq_f4[1]); /* ps_merge10 f4, f4, f7 */ \
        gqr_store(psq_q2, (d), 1, psq_f7[0]); \
        PSQ_ADVANCE(d); \
        gqr_store(psq_q2, (d), 0, psq_f5[0]); /* ps_merge01 f4, f5, f6 */ \
        gqr_store(psq_q2, (d), 1, psq_f6[1]); \
        PSQ_ADVANCE(d); \
        gqr_store(psq_q2, (d), 0, psq_f5[1]); /* ps_merge11 f5, f5, f7 */ \
        gqr_store(psq_q2, (d), 1, psq_f7[1]); \
    }

#define psq27_merge2_setup(k1, k2, k3) \
    f32 psq27_f4[2] = {(k1), (k2)}, psq27_f5[2] = {(k1), (k3)};

#define psq27_merge2(d, a, b, c, k0, t1, t2, t3) \
    { \
        u32 psq_q2 = fzgx_platform_get_gqr(2), psq_q7 = fzgx_platform_get_gqr(7); \
        f32 psq_a[2], psq_b[2], psq_c[2], psq_lo[2], psq_hi[2]; \
        PSQ_ADVANCE(a); \
        psq_a[0] = gqr_load(psq_q2, (a), 0); \
        psq_a[1] = gqr_load(psq_q2, (a), 1); \
        PSQ_ADVANCE(c); \
        psq_c[0] = gqr_load(psq_q7, (c), 0); \
        psq_c[1] = gqr_load(psq_q7, (c), 1); \
        PSQ_ADVANCE(b); \
        psq_b[0] = gqr_load(psq_q7, (b), 0); \
        psq_b[1] = gqr_load(psq_q7, (b), 1); \
        /* ps_sum1 t1 = (a0, b0 + b1); ps_sum0 + ps_merge10 t3 = (a1, c0 + c1) */ \
        psq_lo[0] = PSQ_MADD(psq_a[0], psq27_f4[0], k0); \
        psq_lo[1] = PSQ_MADD(psq_b[0] + psq_b[1], psq27_f4[1], k0); \
        psq_hi[0] = PSQ_MADD(psq_a[1], psq27_f5[0], k0); \
        psq_hi[1] = PSQ_MADD(psq_c[0] + psq_c[1], psq27_f5[1], k0); \
        PSQ_ADVANCE(d); \
        gqr_store(psq_q2, (d), 0, psq_lo[0]); \
        gqr_store(psq_q2, (d), 1, psq_lo[1]); \
        PSQ_ADVANCE(d); \
        gqr_store(psq_q2, (d), 0, psq_hi[0]); \
        gqr_store(psq_q2, (d), 1, psq_hi[1]); \
    }
#endif /* __MWERKS__ */

#endif  // PSVEC_QUANT_H
