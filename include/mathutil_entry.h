#ifndef MATHUTIL_ENTRY_H
#define MATHUTIL_ENTRY_H

#include "types.h"

/* Rotations of matrix A by a sine and cosine the caller already has: the asm bodies of
 * mathutil_mtxA_rotate_x/_z past their angle-to-sine/cosine call (+ 0xC). Retail names the z one
 * (mathutil_mtxA_rotate_z_s_c) and reaches the x one only as mathutil_mtxA_rotate_x + 0xC, so the
 * x name exists outside MWCC only, where mathutil.c defines both in C. Under MWCC mathutil.c
 * declares its asm labels itself; this header is for other compilers. */
#ifndef __MWERKS__
void mathutil_mtxA_rotate_x_s_c(f32 sine, f32 cosine);
void mathutil_mtxA_rotate_z_s_c(f32 sine, f32 cosine);
#endif

#endif
