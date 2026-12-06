#ifndef FZGX_PPCFP_MULEQ_H
#define FZGX_PPCFP_MULEQ_H

#include "fzgx_ppcfp.h"

/* The statement `x *= c;` where retail multiplies on its own (fmuls) and the product is added or subtracted
 * afterwards. Under MWCC the compound assignment itself: `x = x * c` swaps the operands of its fmuls. Elsewhere
 * the multiply that cannot be contracted into the following add (FZGX_FMULS). */
#ifdef __MWERKS__
#define FZGX_MUL_EQ(x, c) ((x) *= (c))
#else
#define FZGX_MUL_EQ(x, c) ((x) = FZGX_FMULS((x), (c)))
#endif

/* A single-precision division by a constant power of two (a / 16.0f) whose quotient is added or subtracted
 * afterwards. GCC turns it into the exact multiply by the reciprocal and contracts that into the add; retail
 * divides (fdivs) and adds. Under MWCC the division itself; elsewhere the same value as a multiply that cannot
 * be contracted (a / 2^k == a * 2^-k for every single, so the result is bit-identical). */
#ifdef __MWERKS__
#define FZGX_FDIV_P2(a, c) ((a) / (c))
#else
#define FZGX_FDIV_P2(a, c) FZGX_FMULS((a), 1.0f / (c))
#endif

#endif
