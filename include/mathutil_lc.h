#ifndef MATHUTIL_LC_H
#define MATHUTIL_LC_H

#include "types.h"
#include "dolphin/hw_regs.h"

/* The engine math library keeps its working matrix A at the start of the Gekko locked cache
   (LC_BASE), with matrix B after it: the layout of SMB1's struct MathutilData. A port points
   these at an ordinary buffer. */
typedef struct MathutilData {
    /* 0x00 */ f32 mtxA[3][4];
    /* 0x30 */ f32 mtxB[3][4];
} MathutilData;

#define mathutilData ((MathutilData *)LC_BASE)
/* Some callers read or write matrix A in a fixed order; retail keeps that order. */
#define mathutilDataV ((volatile MathutilData *)LC_BASE)  /* volatile: retail access order */

#ifndef __MWERKS__
/* The matrix stack pointer. Retail keeps it in the 32-bit locked-cache word at 0x94 (fn_80070AC0
   writes it, the mathutil asm pushes and pops through it); a host pointer does not fit there. */
extern uptr mathutil_stack_top_ptr;
#endif

#endif
