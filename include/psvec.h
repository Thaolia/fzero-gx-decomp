#ifndef PSVEC_H
#define PSVEC_H

#include "types.h"

/* Paired-single vector kernels recovered from retail code (2026-09-15).
 *
 * Retail's x/y lanes are handled by psq_l/psq_st with a displacement and the
 * z lane by lfs/stfs. MWCC's __vec2x32float__ type only ever emits the indexed
 * psq_lx/psq_stx forms, so the displacement form can come only from inline
 * assembly inlined into the caller; the compiler then allocates the registers
 * and schedules these instructions together with the surrounding code, which
 * is what the retail streams show. Pointers are untyped so every per-block Vec
 * typedef can be passed without a cast. */

#ifdef __MWERKS__
/* ab = a - b */
static inline void psvec_sub(const register void *a, const register void *b, register void *ab) {
    register f32 axy, bxy, az, bz;
    asm {
        psq_l axy, 0(a), 0, 0
        psq_l bxy, 0(b), 0, 0
        lfs az, 8(a)
        lfs bz, 8(b)
        ps_sub axy, axy, bxy
        fsubs az, az, bz
        psq_st axy, 0(ab), 0, 0
        stfs az, 8(ab)
    }
}

/* ab = a + b */
static inline void psvec_add(const register void *a, const register void *b, register void *ab) {
    register f32 axy, bxy, az, bz;
    asm {
        psq_l axy, 0(a), 0, 0
        psq_l bxy, 0(b), 0, 0
        lfs az, 8(a)
        lfs bz, 8(b)
        ps_add axy, axy, bxy
        fadds az, az, bz
        psq_st axy, 0(ab), 0, 0
        stfs az, 8(ab)
    }
}

/* dst = a * s */
static inline void psvec_scale(const register void *a, register f32 s, register void *dst) {
    register f32 axy, az;
    asm {
        psq_l axy, 0(a), 0, 0
        lfs az, 8(a)
        ps_muls0 axy, axy, s
        fmuls az, az, s
        psq_st axy, 0(dst), 0, 0
        stfs az, 8(dst)
    }
}

/* dst = acc + v * s (retail loads the accumulator first: fn_1_236CC) */
static inline void psvec_scale_add(const register void *acc, const register void *v, register f32 s, register void *dst) {
    register f32 axy, vxy, az, vz;
    asm {
        psq_l axy, 0(acc), 0, 0
        psq_l vxy, 0(v), 0, 0
        lfs az, 8(acc)
        lfs vz, 8(v)
        ps_madds0 axy, vxy, s, axy
        fmadds az, vz, s, az
        psq_st axy, 0(dst), 0, 0
        stfs az, 8(dst)
    }
}

/* d = a - b; out = b + d * s (the interpolation kernel: fn_1_115BE8, fn_1_108A90) */
static inline void psvec_sub_scale_add(const register void *a, const register void *b, register f32 s, register void *d, register void *out) {
    register f32 axy, bxy, az, bz;
    asm {
        psq_l axy, 0(a), 0, 0
        psq_l bxy, 0(b), 0, 0
        lfs az, 8(a)
        lfs bz, 8(b)
        ps_sub axy, axy, bxy
        fsubs az, az, bz
        psq_st axy, 0(d), 0, 0
        stfs az, 8(d)
        ps_madds0 bxy, axy, s, bxy
        fmadds bz, az, s, bz
        psq_st bxy, 0(out), 0, 0
        stfs bz, 8(out)
    }
}

/* dst = (x, y, z). The parameters are declared z, y, x: an inlined asm block's
 * register parameters take f0, f1, f2 in declaration order, and retail merges
 * x from f2 with y from f1 while z sits in f0 (fn_1_2A694). */
static inline void psvec_set(register void *dst, register f32 z, register f32 y, register f32 x) {
    asm {
        ps_merge00 x, x, y
        psq_st x, 0(dst), 0, 0
        stfs z, 8(dst)
    }
}

#else
/* Portable C with the same results (paired-single lanes are plain f32 here); every input is read
 * before any output is written, since callers may pass the same vector twice. The multiply-adds
 * are the asm's fused ps_madds0/fmadds (fzgx_ppcfp.h), one rounding each. */
#include "fzgx_ppcfp.h"

static inline void psvec_sub(const void *a, const void *b, void *ab) {
    const f32 *x = (const f32 *)a, *y = (const f32 *)b;
    f32 r0 = x[0] - y[0], r1 = x[1] - y[1], r2 = x[2] - y[2];
    f32 *o = (f32 *)ab;
    o[0] = r0; o[1] = r1; o[2] = r2;
}

static inline void psvec_add(const void *a, const void *b, void *ab) {
    const f32 *x = (const f32 *)a, *y = (const f32 *)b;
    f32 r0 = x[0] + y[0], r1 = x[1] + y[1], r2 = x[2] + y[2];
    f32 *o = (f32 *)ab;
    o[0] = r0; o[1] = r1; o[2] = r2;
}

static inline void psvec_scale(const void *a, f32 s, void *dst) {
    const f32 *x = (const f32 *)a;
    f32 r0 = fzgx_fmuls(x[0], s), r1 = fzgx_fmuls(x[1], s), r2 = fzgx_fmuls(x[2], s);   /* ps_muls0: a lone product, never fused into a later add */
    f32 *o = (f32 *)dst;
    o[0] = r0; o[1] = r1; o[2] = r2;
}

static inline void psvec_scale_add(const void *acc, const void *v, f32 s, void *dst) {
    const f32 *a = (const f32 *)acc, *x = (const f32 *)v;
    f32 r0 = fzgx_fmadds(x[0], s, a[0]), r1 = fzgx_fmadds(x[1], s, a[1]), r2 = fzgx_fmadds(x[2], s, a[2]);
    f32 *o = (f32 *)dst;
    o[0] = r0; o[1] = r1; o[2] = r2;
}

static inline void psvec_sub_scale_add(const void *a, const void *b, f32 s, void *d, void *out) {
    const f32 *x = (const f32 *)a, *y = (const f32 *)b;
    f32 d0 = x[0] - y[0], d1 = x[1] - y[1], d2 = x[2] - y[2];
    f32 o0 = fzgx_fmadds(d0, s, y[0]), o1 = fzgx_fmadds(d1, s, y[1]), o2 = fzgx_fmadds(d2, s, y[2]);
    f32 *dd = (f32 *)d, *oo = (f32 *)out;
    dd[0] = d0; dd[1] = d1; dd[2] = d2;
    oo[0] = o0; oo[1] = o1; oo[2] = o2;
}

static inline void psvec_set(void *dst, f32 z, f32 y, f32 x) {
    f32 *o = (f32 *)dst;
    o[0] = x; o[1] = y; o[2] = z;
}
#endif /* __MWERKS__ */

#endif
