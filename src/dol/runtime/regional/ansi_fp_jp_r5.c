/* JP (GFZJ01) copy of dol/runtime/ansi_fp.c: the JP runtime is built at optimisation level 0; only the functions of this address run. */
#include "types.h"
#include "fzgx_f64_words.h"
#ifndef MSL_DECIMAL_INTERNAL_H
#define MSL_DECIMAL_INTERNAL_H

#include "msl/decimal.h"

void __dorounddecup(decimal *d, int digits);

#endif


/* The nan(...) payload is filled byte by byte from the second byte of the big-endian double. */
#if FZGX_F64_HI_IDX == 0
#define FZGX_F64_BYTE1 1
#define FZGX_F64_BYTESTEP 1
#else
#define FZGX_F64_BYTE1 6
#define FZGX_F64_BYTESTEP (-1)
#endif

extern f64 lbl_8015AF98[8];

/* --- dol/fn_8007B338.c --- */
/* --- dol/fn_8007B0B4.c --- */
/* --- dol/fn_8007B0B4.c --- */
/* --- dol/fn_8007B0B4.c --- */

/* --- dol/__close_all.c --- */

/* --- dol/fn_8007B1CC.c --- */
#include "msl/file.h"

/* --- dol/fn_8007B2A8.c --- */

/* --- dol/fn_8007B338.c --- */
f64 fn_8007B338(const decimal *d);

extern double exp(double);

extern double ldexp(double, int);

extern double fn_80088598(double, double);

extern double fn_80087E58(double, double);

extern f64 lbl_801A6658[];

extern int lbl_801A664C[];

int __fpclassifyf(f32 x);

int __fpclassifyd(f64 x);

extern unsigned char lbl_8015B100[];

extern unsigned char lbl_8015B200[];

int isdigit(int c);

int _tolower(int c);

void __num2dec_internal(decimal *d, f64 x);

void fn_8007C910(decimal *z, const decimal *x, const decimal *y);

BOOL __equals_dec(const decimal *x, const decimal *y);

void __str2dec(decimal *d, const char *s, s16 exp);

BOOL __less_dec(const decimal *x, const decimal *y);

f64 fn_8007B338(const decimal *d);

/* --- dol/ansi_fp_decimal.c --- */
int __must_round(const decimal *d, int digits);

void __rounddec(decimal *d, int digits);

void __num2dec(const decform *form, f64 x, decimal *d);

extern double frexp(double, int *);


extern double modf(double, double *);



void fn_8007CF18(decimal *result, s32 exp);

void fn_8007E69C(decimal *result, const decimal *x, const decimal *y);

int __count_trailing_zerol(u32 x);

int __count_trailing_zero(f64 x);

void __ull2dec(decimal *result, u64 val);

void __num2dec_internal(decimal *d, f64 x);


extern double jn(int, double);

void fn_8007C910(decimal *z, const decimal *x, const decimal *y);

BOOL __equals_dec(const decimal *x, const decimal *y);

extern char lbl_80094ED8[];

void __dec_parse(decimal *d, char *s);

void __dec_str(decimal *d, int exp, char *s);

void fn_8007CF18(decimal *d, s32 n);

/* --- dol/fn_8007E69C.c --- */
/* --- dol/fn_8007E69C.c --- */
#define SIGDIGLEN 36

/* MSL ansi_fp.c __timesdec: decimal significand multiplication with round-half-even */
void fn_8007E69C(decimal *result, const decimal *x, const decimal *y);

void __dorounddecup(decimal *d, int digits) {
    u8 *b = d->sig.text;
    u8 *i = b + digits - 1;
    while (1) {
        if (*i < 9) {
            *i += 1;
            break;
        }
        if (i == b) {
            *i = 1;
            d->exp++;
            break;
        }
        *i-- = 0;
    }
}

int __must_round(const decimal *d, int digits) {
    u8 const *i = d->sig.text + digits;
    if (*i > 5) {
        return 1;
    }
    if (*i < 5) {
        return -1;
    }
    {
        u8 const *e = d->sig.text + d->sig.length;
        for (i++; i < e; i++) {
            if (*i != 0) {
                return 1;
            }
        }
    }
    if (d->sig.text[digits - 1] & 1) {
        return 1;
    }
    return -1;
}

int __count_trailing_zero(f64 x) {
    u32 *l = (u32 *)&x;
    if (l[FZGX_F64_LO_IDX] != 0) {
        return __count_trailing_zerol(l[FZGX_F64_LO_IDX]);
    }
    return (int)(sizeof(u32) * 8 + __count_trailing_zerol(l[FZGX_F64_HI_IDX] | 0x00100000));
}

int __count_trailing_zerol(u32 x) {
    int result = 0;
    int bits_not_checked = sizeof(u32) * 8;
    int n = bits_not_checked / 2;
    int mask_size = n;
    u32 mask = (u32)(~0UL) >> (bits_not_checked - n); /* ~0UL is 64 bits on LP64: the shift must start from the 32-bit all-ones */
    while (bits_not_checked) {
        if (!(x & mask)) {
            result += mask_size;
            x >>= mask_size;
            bits_not_checked -= mask_size;
        } else if (mask == 1) {
            break;
        }
        if (n > 1) {
            n /= 2;
        }
        if (mask > 1) {
            mask >>= n;
            mask_size -= n;
        }
    }
    return result;
}
