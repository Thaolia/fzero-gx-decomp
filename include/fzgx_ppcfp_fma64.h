#ifndef FZGX_PPCFP_FMA64_H
#define FZGX_PPCFP_FMA64_H

#include "fzgx_ppcfp_f64.h"

/* The double-precision fused operations (fmadd, fmsub) that fzgx_ppcfp_f64.h (FZGX_DMUL, FZGX_DNMSUB) does
 * not cover. Under MWCC each macro is the original expression, operands in the original order, so the code is
 * unchanged; elsewhere one explicit __builtin_fma, which no -ffp-contract mode can change.
 *   FZGX_DMUL_ADD(a, c, b)  a * c + b
 *   FZGX_DADD_MUL(b, a, c)  b + a * c
 *   FZGX_DMUL_SUB(a, c, b)  a * c - b
 *   FZGX_DMADD_EQ(acc, a, c) the statement acc += a * c */
#ifdef __MWERKS__
#define FZGX_DMUL_ADD(a, c, b) ((a) * (c) + (b))
#define FZGX_DADD_MUL(b, a, c) ((b) + (a) * (c))
#define FZGX_DMUL_SUB(a, c, b) ((a) * (c) - (b))
#define FZGX_DMADD_EQ(acc, a, c) ((acc) += (a) * (c))
#else
#define FZGX_DMUL_ADD(a, c, b) __builtin_fma((a), (c), (b))
#define FZGX_DADD_MUL(b, a, c) __builtin_fma((a), (c), (b))
#define FZGX_DMUL_SUB(a, c, b) __builtin_fma((a), (c), -(b))
#define FZGX_DMADD_EQ(acc, a, c) ((acc) = __builtin_fma((a), (c), (acc)))
#endif

#endif
