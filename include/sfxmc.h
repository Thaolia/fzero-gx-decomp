#ifndef SFXMC_H
#define SFXMC_H

#include "types.h"

/* Sofdec motion-compensation row kernel recovered from retail movie_module code.
 *
 * One 8-pixel row: four s16 coefficient pairs (GQR3) plus four u8 prediction
 * pairs (GQR4), stored back as u8 pixels (GQR4). Only inline assembly can
 * produce the displacement psq_l/psq_st forms with a non-zero GQR, so the row
 * is a helper the compiler inlines and schedules with the surrounding code
 * (same approach as psvec.h). The second row of a pair reads its coefficients
 * and prediction at larger displacements, hence the two variants. */

#ifdef __MWERKS__
static inline void sfxmc_add_row0(const register void *coef, const register void *pred, register void *dst) {
    asm {
        psq_l f0, 0x0(coef), 0, 3
        psq_l f4, 0x0(pred), 0, 4
        psq_l f1, 0x4(coef), 0, 3
        psq_l f5, 0x2(pred), 0, 4
        psq_l f2, 0x8(coef), 0, 3
        psq_l f6, 0x4(pred), 0, 4
        psq_l f3, 0xc(coef), 0, 3
        psq_l f7, 0x6(pred), 0, 4
        ps_add f0, f0, f4
        ps_add f1, f1, f5
        ps_add f2, f2, f6
        ps_add f3, f3, f7
        psq_st f0, 0x0(dst), 0, 4
        psq_st f1, 0x2(dst), 0, 4
        psq_st f2, 0x4(dst), 0, 4
        psq_st f3, 0x6(dst), 0, 4
    }
}

static inline void sfxmc_add_row1(const register void *coef, const register void *pred, register void *dst) {
    asm {
        psq_l f0, 0x10(coef), 0, 3
        psq_l f4, 0x8(pred), 0, 4
        psq_l f1, 0x14(coef), 0, 3
        psq_l f5, 0xa(pred), 0, 4
        psq_l f2, 0x18(coef), 0, 3
        psq_l f6, 0xc(pred), 0, 4
        psq_l f3, 0x1c(coef), 0, 3
        psq_l f7, 0xe(pred), 0, 4
        ps_add f0, f0, f4
        ps_add f1, f1, f5
        ps_add f2, f2, f6
        ps_add f3, f3, f7
        psq_st f0, 0x0(dst), 0, 4
        psq_st f1, 0x2(dst), 0, 4
        psq_st f2, 0x4(dst), 0, 4
        psq_st f3, 0x6(dst), 0, 4
    }
}

static inline void sfxmc_load_bias(const register void *bias) {
    asm {
        psq_l f8, 0x0(bias), 1, 0
        ps_merge11 f8, f8, f8
    }
}

static inline void sfxmc_avg_row0(const register void *pred0, const register void *pred1, register void *dst) {
    asm {
        psq_l f0, 0x0(pred0), 0, 4
        psq_l f4, 0x0(pred1), 0, 4
        psq_l f1, 0x2(pred0), 0, 4
        psq_l f5, 0x2(pred1), 0, 4
        psq_l f2, 0x4(pred0), 0, 4
        psq_l f6, 0x4(pred1), 0, 4
        psq_l f3, 0x6(pred0), 0, 4
        psq_l f7, 0x6(pred1), 0, 4
        ps_add f0, f0, f4
        ps_add f1, f1, f5
        ps_add f2, f2, f6
        ps_add f3, f3, f7
        ps_add f0, f0, f8
        ps_add f1, f1, f8
        ps_add f2, f2, f8
        ps_add f3, f3, f8
        psq_st f0, 0x0(dst), 0, 5
        psq_st f1, 0x2(dst), 0, 5
        psq_st f2, 0x4(dst), 0, 5
        psq_st f3, 0x6(dst), 0, 5
    }
}

static inline void sfxmc_avg_row1(const register void *pred0, const register void *pred1, register void *dst) {
    asm {
        psq_l f0, 0x8(pred0), 0, 4
        psq_l f4, 0x8(pred1), 0, 4
        psq_l f1, 0xa(pred0), 0, 4
        psq_l f5, 0xa(pred1), 0, 4
        psq_l f2, 0xc(pred0), 0, 4
        psq_l f6, 0xc(pred1), 0, 4
        psq_l f3, 0xe(pred0), 0, 4
        psq_l f7, 0xe(pred1), 0, 4
        ps_add f0, f0, f4
        ps_add f1, f1, f5
        ps_add f2, f2, f6
        ps_add f3, f3, f7
        ps_add f0, f0, f8
        ps_add f1, f1, f8
        ps_add f2, f2, f8
        ps_add f3, f3, f8
        psq_st f0, 0x0(dst), 0, 5
        psq_st f1, 0x2(dst), 0, 5
        psq_st f2, 0x4(dst), 0, 5
        psq_st f3, 0x6(dst), 0, 5
    }
}

static inline void sfxmc_avg_add_row0(const register void *coef, const register void *pred0, const register void *pred1, register void *dst) {
    asm {
        psq_l f0, 0x0(pred0), 0, 4
        psq_l f4, 0x0(pred1), 0, 4
        psq_l f1, 0x2(pred0), 0, 4
        psq_l f5, 0x2(pred1), 0, 4
        psq_l f2, 0x4(pred0), 0, 4
        psq_l f6, 0x4(pred1), 0, 4
        psq_l f3, 0x6(pred0), 0, 4
        psq_l f7, 0x6(pred1), 0, 4
        ps_add f0, f0, f4
        ps_add f1, f1, f5
        ps_add f2, f2, f6
        ps_add f3, f3, f7
        psq_l f4, 0x0(coef), 0, 5
        psq_l f5, 0x4(coef), 0, 5
        psq_l f6, 0x8(coef), 0, 5
        psq_l f7, 0xc(coef), 0, 5
        ps_add f0, f0, f8
        ps_add f1, f1, f8
        ps_add f2, f2, f8
        ps_add f3, f3, f8
        ps_add f0, f0, f4
        ps_add f1, f1, f5
        ps_add f2, f2, f6
        ps_add f3, f3, f7
        psq_st f0, 0x0(dst), 0, 5
        psq_st f1, 0x2(dst), 0, 5
        psq_st f2, 0x4(dst), 0, 5
        psq_st f3, 0x6(dst), 0, 5
    }
}

static inline void sfxmc_avg_add_row1(const register void *coef, const register void *pred0, const register void *pred1, register void *dst) {
    asm {
        psq_l f0, 0x8(pred0), 0, 4
        psq_l f4, 0x8(pred1), 0, 4
        psq_l f1, 0xa(pred0), 0, 4
        psq_l f5, 0xa(pred1), 0, 4
        psq_l f2, 0xc(pred0), 0, 4
        psq_l f6, 0xc(pred1), 0, 4
        psq_l f3, 0xe(pred0), 0, 4
        psq_l f7, 0xe(pred1), 0, 4
        ps_add f0, f0, f4
        ps_add f1, f1, f5
        ps_add f2, f2, f6
        ps_add f3, f3, f7
        psq_l f4, 0x10(coef), 0, 5
        psq_l f5, 0x14(coef), 0, 5
        psq_l f6, 0x18(coef), 0, 5
        psq_l f7, 0x1c(coef), 0, 5
        ps_add f0, f0, f8
        ps_add f1, f1, f8
        ps_add f2, f2, f8
        ps_add f3, f3, f8
        ps_add f0, f0, f4
        ps_add f1, f1, f5
        ps_add f2, f2, f6
        ps_add f3, f3, f7
        psq_st f0, 0x0(dst), 0, 5
        psq_st f1, 0x2(dst), 0, 5
        psq_st f2, 0x4(dst), 0, 5
        psq_st f3, 0x6(dst), 0, 5
    }
}

#else
/* Portable C over the quantizer model of gqr.h, reading the formats the movie decoder programs
 * (fn_12_12564: GQR3 load s16 / store u8, GQR4 u8 / u8, GQR5 load s16 x2 / store u8 x1/2, all
 * read through fzgx_platform_get_gqr). Each row is four lane pairs at the kernel's fixed byte
 * displacements; every pair is loaded before the first store, as the kernels do.
 *
 * The asm keeps the rounding bias in f8 between calls. psq_l with W=1 sets lane 1 to 1.0 and
 * ps_merge11 copies lane 1 to both, so f8 is (1.0, 1.0) whatever the bias table holds (retail's
 * lbl_12_rodata_9E8 is {1.0f, 0.0f}); sfxmc_load_bias therefore keeps no state here and the
 * averaging rows add 1.0. The sums are small integers, exact in f32. */
#include "gqr.h"

#define SFXMC_BIAS 1.0f

static inline void sfxmc_row(u32 qa, const void *a, u32 a_off, u32 a_step,
                             u32 qb, const void *b, u32 b_off, f32 bias,
                             u32 qc, const void *c, u32 c_off, u32 c_step,
                             u32 qd, void *dst) {
    f32 v[8];
    u32 k, l;
    for (k = 0; k < 4; k++) {
        for (l = 0; l < 2; l++) {
            f32 x = gqr_load(qa, (const u8 *)a + a_off + k * a_step, l)
                  + gqr_load(qb, (const u8 *)b + b_off + k * 2, l);
            x = x + bias;
            if (c != NULL) {
                x = x + gqr_load(qc, (const u8 *)c + c_off + k * c_step, l);
            }
            v[k * 2 + l] = x;
        }
    }
    for (k = 0; k < 4; k++) {
        for (l = 0; l < 2; l++) {
            gqr_store(qd, (u8 *)dst + k * 2, l, v[k * 2 + l]);
        }
    }
}

static inline void sfxmc_add_row0(const void *coef, const void *pred, void *dst) {
    u32 q3 = fzgx_platform_get_gqr(3), q4 = fzgx_platform_get_gqr(4);
    sfxmc_row(q3, coef, 0x0, 4, q4, pred, 0x0, 0.0f, 0, NULL, 0, 0, q4, dst);
}

static inline void sfxmc_add_row1(const void *coef, const void *pred, void *dst) {
    u32 q3 = fzgx_platform_get_gqr(3), q4 = fzgx_platform_get_gqr(4);
    sfxmc_row(q3, coef, 0x10, 4, q4, pred, 0x8, 0.0f, 0, NULL, 0, 0, q4, dst);
}

static inline void sfxmc_load_bias(const void *bias) {
    (void)bias;
}

static inline void sfxmc_avg_row0(const void *pred0, const void *pred1, void *dst) {
    u32 q4 = fzgx_platform_get_gqr(4), q5 = fzgx_platform_get_gqr(5);
    sfxmc_row(q4, pred0, 0x0, 2, q4, pred1, 0x0, SFXMC_BIAS, 0, NULL, 0, 0, q5, dst);
}

static inline void sfxmc_avg_row1(const void *pred0, const void *pred1, void *dst) {
    u32 q4 = fzgx_platform_get_gqr(4), q5 = fzgx_platform_get_gqr(5);
    sfxmc_row(q4, pred0, 0x8, 2, q4, pred1, 0x8, SFXMC_BIAS, 0, NULL, 0, 0, q5, dst);
}

static inline void sfxmc_avg_add_row0(const void *coef, const void *pred0, const void *pred1, void *dst) {
    u32 q4 = fzgx_platform_get_gqr(4), q5 = fzgx_platform_get_gqr(5);
    sfxmc_row(q4, pred0, 0x0, 2, q4, pred1, 0x0, SFXMC_BIAS, q5, coef, 0x0, 4, q5, dst);
}

static inline void sfxmc_avg_add_row1(const void *coef, const void *pred0, const void *pred1, void *dst) {
    u32 q4 = fzgx_platform_get_gqr(4), q5 = fzgx_platform_get_gqr(5);
    sfxmc_row(q4, pred0, 0x8, 2, q4, pred1, 0x8, SFXMC_BIAS, q5, coef, 0x10, 4, q5, dst);
}
#endif /* __MWERKS__ */

#endif
