#ifndef FZGX_PPCFP_F64_H
#define FZGX_PPCFP_F64_H

#include "fzgx_ppcfp.h"

/* Companion of fzgx_ppcfp.h for the double-precision products it does not cover. */

/* A double-precision product that retail multiplies on its own (fmul) before it is added or subtracted
 * (fadd, fsub), where the C source makes it fusable. Under MWCC the original expression `a * c`; elsewhere
 * an fma with a -0 addend, which gives a * c for every value (signed zero included) and leaves the compiler
 * no multiply to contract (FZGX_FMULS does the same for single precision). */
#ifdef __MWERKS__
#define FZGX_DMUL(a, c) ((a) * (c))
#else
#define FZGX_DMUL(a, c) __builtin_fma((a), (c), -0.0)
#endif

/* `t / 2.0`, which MWCC turns into the multiply by 0.5 that retail keeps separate from the add or subtract
 * after it (fmul, fsub). Halving is exact, so the product and the quotient are the same value; only the
 * compiler's contraction of the multiply into that subtract has to be prevented. */
#ifdef __MWERKS__
#define FZGX_DDIV2(t) ((t) / 2.0)
#else
#define FZGX_DDIV2(t) __builtin_fma((t), 0.5, -0.0)
#endif

/* The Newton step of MSL's double-precision sqrt (and adx's copy of it): `b - a * c` with retail's
 * fnmsub (one rounding to double). */
#ifdef __MWERKS__
#define FZGX_DNMSUB(a, c, b) ((b) - (a) * (c))
#else
#define FZGX_DNMSUB(a, c, b) (-__builtin_fma((a), (c), -(b)))
#endif

/* frsqrte on a double, the instruction under MWCC; elsewhere Gekko's estimate (fzgx_ppcfp.h), which the Newton
 * steps after it refine to the console's exact bits. The port's __frsqrte is the exact value, a different
 * starting point. */
#ifdef __MWERKS__
#define FZGX_FRSQRTE(x) __frsqrte(x)
#else
#define FZGX_FRSQRTE(x) fzgx_frsqrte(x)
#endif

#endif
