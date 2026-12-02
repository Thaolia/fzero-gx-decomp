#ifndef FZGX_F64_WORDS_H
#define FZGX_F64_WORDS_H

#include "types.h"

/* The high (sign, exponent, top of the mantissa) and low 32-bit words of a double, as lvalues.
 * The console is big-endian, so retail's math library reads the high word at the double's
 * address; a little-endian host keeps it in the second word. */
#if defined(__MWERKS__) || (defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
#define FZGX_F64_HI(x) (*(int *)&(x))
#define FZGX_F64_LO(x) (*(1 + (int *)&(x)))
#else
#define FZGX_F64_HI(x) (*(1 + (int *)&(x)))
#define FZGX_F64_LO(x) (*(int *)&(x))
#endif

/* A double built from (or split into) its two 32-bit words, `w.hi` being the high word on every target
 * (the 0x43300000 bias of MWCC's integer-to-double conversion goes there). */
typedef union FzgxF64Words {
    f64 d;
    struct {
#if defined(__MWERKS__) || (defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
        u32 hi, lo;
#else
        u32 lo, hi;
#endif
    } w;
} FzgxF64Words;

#endif
