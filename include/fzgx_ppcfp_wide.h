#ifndef FZGX_PPCFP_WIDE_H
#define FZGX_PPCFP_WIDE_H

#include "fzgx_ppcfp.h"
#include "fzgx_ppcfp_f64.h"

/* fzgx_fmadds_wide / fzgx_fmsubs_wide (fzgx_ppcfp.h) with the product of the two singles pinned as a plain
 * product (FZGX_DMUL: an fma with a -0 addend), so that no -ffp-contract mode can fuse it into the sum, the
 * error terms or the double product the caller passes as `b` (which the caller writes with FZGX_DMUL
 * too). The product of two singles is exact in double, so the fused and the plain forms hold the same value;
 * what this changes is the number of fused instructions the host emits, which is then the same in all three
 * modes (retail's fused operation here is the fmadds/fmsubs only). Outside MWCC. */
#ifndef __MWERKS__
static inline __attribute__((always_inline, unused)) f32 fzgx_fmadds_widep(f32 a, f32 c, f64 b)
{
    f64 p = FZGX_DMUL((f64)a, (f64)c);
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

static inline __attribute__((always_inline, unused)) f32 fzgx_fmsubs_widep(f32 a, f32 c, f64 b) { return fzgx_fmadds_widep(a, c, -b); }
#endif

#endif
