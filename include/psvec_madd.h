#ifndef PSVEC_MADD_H
#define PSVEC_MADD_H

#include "types.h"

/* acc += v * s, in place: the paired-single multiply-add of psvec_scale_add with the accumulator as its own
 * destination. One pointer parameter fewer than psvec_scale_add(acc, v, s, acc) means one argument copy fewer
 * in the inlined code; the emitted kernel is the same (fn_1_105CC8). */
#ifdef __MWERKS__
static inline void psvec_madd(register void *acc, const register void *v, register f32 s) {
    register f32 axy, vxy, az, vz;
    asm {
        psq_l axy, 0(acc), 0, 0
        psq_l vxy, 0(v), 0, 0
        lfs az, 8(acc)
        lfs vz, 8(v)
        ps_madds0 axy, vxy, s, axy
        fmadds az, vz, s, az
        psq_st axy, 0(acc), 0, 0
        stfs az, 8(acc)
    }
}
#else
/* Portable C: acc[i] += v[i] * s for i = 0..2, v read before acc is written. ps_madds0 and
 * fmadds round once to single precision; here the product is exact in f64 and the sum rounds
 * to f64, then to f32, which can differ from the fused result by one ulp in rare halfway cases. */
static inline void psvec_madd(void *acc, const void *v, f32 s) {
    f32 *a = (f32 *)acc;
    const f32 *x = (const f32 *)v;
    f32 r0 = (f32)((f64)x[0] * s + a[0]);
    f32 r1 = (f32)((f64)x[1] * s + a[1]);
    f32 r2 = (f32)((f64)x[2] * s + a[2]);
    a[0] = r0;
    a[1] = r1;
    a[2] = r2;
}
#endif /* __MWERKS__ */

#endif
