#ifndef FZGX_PPCFP_EXPR_H
#define FZGX_PPCFP_EXPR_H

#include "fzgx_ppcfp.h"

/* Multiply-add expressions of the game C whose product retail fuses into one fmadds/fmsubs/fnmsubs
 * (fzgx_ppcfp.h): the macros expand to the original expression under MWCC (operands in the original
 * order, which MWCC contracts as before) and to the explicit fused operation elsewhere, so the result
 * does not depend on the compiler's -ffp-contract mode. The product of a multiply that retail keeps
 * separate (fmuls then fadds) is written FZGX_FMULS(a, c).
 *   FZGX_FMADDS(a, c, b)  a * c + b
 *   FZGX_FMSUBS(a, c, b)  a * c - b
 *   FZGX_FNMSUBS(a, c, b) b - a * c
 *   FZGX_FNMADDS(a, c, b) -(a * c + b)
 *   FZGX_FMULS_CAST(a, c) (f32)(a * c): the cast is what keeps MWCC from contracting the product into
 *                         a following add, so retail has fmuls and fadds
 *   FZGX_DMUL(a, c)       a * c in double precision that retail keeps as fmul before an fadd */
#ifdef __MWERKS__
#define FZGX_FMADDS(a, c, b) ((a) * (c) + (b))
#define FZGX_FMSUBS(a, c, b) ((a) * (c) - (b))
#define FZGX_FNMSUBS(a, c, b) ((b) - (a) * (c))
#define FZGX_FNMADDS(a, c, b) (-((a) * (c) + (b)))
#define FZGX_FMULS_CAST(a, c) ((f32)((a) * (c)))
#define FZGX_DMUL(a, c) ((a) * (c))
#else
#define FZGX_FMADDS(a, c, b) fzgx_fmadds((a), (c), (b))
#define FZGX_FMSUBS(a, c, b) fzgx_fmsubs((a), (c), (b))
#define FZGX_FNMSUBS(a, c, b) fzgx_fnmsubs((a), (c), (b))
#define FZGX_FNMADDS(a, c, b) fzgx_fnmadds((a), (c), (b))
#define FZGX_FMULS_CAST(a, c) fzgx_fmuls((a), (c))
#define FZGX_DMUL(a, c) __builtin_fma((a), (c), -0.0)
#endif

#endif
