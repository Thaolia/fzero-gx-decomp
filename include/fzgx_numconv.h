#ifndef FZGX_NUMCONV_H
#define FZGX_NUMCONV_H

#include "types.h"

/* Numeric conversions whose result C leaves open and PowerPC and AArch64 settle differently
 * (tools/portable/numconv_audit.py has the table). Under MWCC they are the plain cast, so the code is
 * unchanged (macros only: an inline function in a header shifts MWCC's anonymous literal numbering in
 * every includer, see include/ppc_ops.h).
 *
 * FZGX_F2S32(x): float/double to a signed word as `fctiwz` gives it: truncation toward zero, saturated to
 * [-2^31, 2^31 - 1], and NaN giving 0x80000000 (AArch64's `fcvtzs` gives 0 for NaN, and a constant out of
 * range folds to an unspecified value). Use it where a possibly NaN float becomes a printed number, an
 * index or a narrow unsigned value: `(u8)FZGX_F2S32(x)` wraps a negative float to 255 as the PowerPC does,
 * where AArch64's `(u8)x` (fcvtzu) gives 0. `x` is evaluated once. */
#ifdef __MWERKS__
#define FZGX_F2S32(x) ((s32)(x))
#else
static inline s32 fzgx_f2s32(f64 d) {
    if (d != d || d <= -2147483648.0) {
        return (s32)0x80000000u;
    }
    if (d >= 2147483648.0) {
        return 0x7FFFFFFF;
    }
    return (s32)d;
}

#define FZGX_F2S32(x) fzgx_f2s32(x)
#endif

#endif
