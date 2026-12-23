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

BOOL __less_dec(const decimal *x, const decimal *y) {
    if (x->sig.text[0] == 0) {
        if (y->sig.text[0] != 0)
            return 1;
        return 0;
    }
    if (y->sig.text[0] == 0) {
        return 0;
    }
    if (x->exp == y->exp) {
        int i;
        int l = x->sig.length;
        if (l > y->sig.length) {
            l = y->sig.length;
        }
        for (i = 0; i < l; i++) {
            if (x->sig.text[i] < y->sig.text[i]) {
                return 1;
            } else if (y->sig.text[i] < x->sig.text[i]) {
                return 0;
            }
        }
        if (l == x->sig.length) {
            for (; i < y->sig.length; i++) {
                if (y->sig.text[i] != 0) {
                    return 1;
                }
            }
        }
        return 0;
    }
    return x->exp < y->exp;
}

BOOL __equals_dec(const decimal *x, const decimal *y) {
    if (x->sig.text[0] == 0) {
        if (y->sig.text[0] == 0)
            return 1;
        return 0;
    }
    if (y->sig.text[0] == 0) {
        if (x->sig.text[0] == 0)
            return 1;
        return 0;
    }
    if (x->exp == y->exp) {
        int i;
        int l = x->sig.length;
        if (l > y->sig.length) {
            l = y->sig.length;
        }
        for (i = 0; i < l; i++) {
            if (x->sig.text[i] != y->sig.text[i]) {
                return 0;
            }
        }
        if (l == x->sig.length) {
            for (; i < y->sig.length; ++i) {
                if (y->sig.text[i] != 0) {
                    return 0;
                }
            }
        } else {
            for (; i < x->sig.length; ++i) {
                if (x->sig.text[i] != 0) {
                    return 0;
                }
            }
        }
        return 1;
    }
    return 0;
}
