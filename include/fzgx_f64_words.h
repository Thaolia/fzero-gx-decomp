#ifndef FZGX_F64_WORDS_H
#define FZGX_F64_WORDS_H

#include "types.h"

/* The high (sign, exponent, top of the mantissa) and low 32-bit words of a double, as lvalues.
 * The console is big-endian, so retail's math library reads the high word at the double's
 * address; a little-endian host keeps it in the second word. */
#if defined(__MWERKS__) || (defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
#define FZGX_F64_HI(x) (*(int *)&(x))
#define FZGX_F64_LO(x) (*(1 + (int *)&(x)))
/* the top 16 bits (sign, exponent, 4 mantissa bits): the first halfword of the double */
#define FZGX_F64_TOP16(x) (*(s16 *)&(x))
#else
#define FZGX_F64_TOP16(x) (*(s16 *)((u8 *)&(x) + 6))
#define FZGX_F64_HI(x) (*(1 + (int *)&(x)))
#define FZGX_F64_LO(x) (*(int *)&(x))
#endif

/* Double number `idx` of a table whose doubles are kept as big-endian word pairs (retail literal pools
 * copied as u32/f32 words: the high word comes first). Under MWCC and on a big-endian host this is the
 * plain `((f64 *)(base))[idx]`; on a little-endian host the halves are rebuilt in order. */
#if defined(__MWERKS__) || (defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
#define FZGX_F64_PAIR(base, idx) (((f64 *)(base))[idx])
#else
static inline f64 fzgx_f64_pair(const void *base, int idx) {
    u32 w[2];
    union { u64 u; f64 d; } c;
    __builtin_memcpy(w, (const u8 *)base + idx * 8, 8);
    c.u = ((u64)w[0] << 32) | w[1];
    return c.d;
}
#define FZGX_F64_PAIR(base, idx) fzgx_f64_pair((base), (idx))
#endif

/* Index of the high and low 32-bit word when a double is viewed as `u32 w[2]` (0 and 1 on the console). */
#if defined(__MWERKS__) || (defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
#define FZGX_F64_HI_IDX 0
#define FZGX_F64_LO_IDX 1
#else
#define FZGX_F64_HI_IDX 1
#define FZGX_F64_LO_IDX 0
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
