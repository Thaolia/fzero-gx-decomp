/* JP (GFZJ01) copy of dol/runtime/ansi_fp.c (fn_8007B338): the JP runtime is built at optimisation level 0. */
#include "types.h"
#include "fzgx_f64_words.h"
#include "msl/decimal.h"

/* The nan(...) payload is filled byte by byte from the second byte of the big-endian double. */
#if FZGX_F64_HI_IDX == 0
#define FZGX_F64_BYTE1 1
#define FZGX_F64_BYTESTEP 1
#else
#define FZGX_F64_BYTE1 6
#define FZGX_F64_BYTESTEP (-1)
#endif

extern f64 lbl_8015A7F8[8];
extern char lbl_80094ED8[];
extern f64 lbl_801A6658[];
extern int lbl_801A664C[];

extern double ldexp(double, int);
extern double fn_80088598(double, double);
extern double fn_80087E58(double, double);
int __fpclassifyf(f32 x);
int __fpclassifyd(f64 x);
int isdigit(int c);
int fn_8007ED90(int c);
void __num2dec_internal(decimal *d, f64 x);
void fn_8007C910(decimal *z, const decimal *x, const decimal *y);
BOOL __equals_dec(const decimal *x, const decimal *y);
void __str2dec(decimal *d, const char *s, s16 exp);
BOOL __less_dec(const decimal *x, const decimal *y);

f64 fn_8007B338(const decimal *d) {
    if (d->sig.length <= 0) {
        return fn_80087E58(0.0, d->sign == 0 ? 1.0 : -1.0);
    }
    switch (d->sig.text[0]) {
    case '0':
        return fn_80087E58(0.0, d->sign == 0 ? 1.0 : -1.0);
    case 'I':
        return fn_80087E58((*(f32 *)lbl_801A664C), d->sign == 0 ? 1.0 : -1.0);
    case 'N': {
        f64 result;
        u64 *ll = (u64 *)&result;
        *ll = 0x7FF0000000000000;
        if (d->sign)
            *ll |= 0x8000000000000000;
        if (d->sig.length == 1)
            *ll |= 0x8000000000000;
        else {
            u8 *p = (u8 *)&result + FZGX_F64_BYTE1;
            int placed_non_zero = 0;
            int low = 1;
            int i;
            int e = d->sig.length;
            if (e > 14)
                e = 14;
            for (i = 1; i < e; ++i) {
                u8 c = d->sig.text[i];
                if (isdigit(c)) {
                    c -= '0';
                } else {
                    c = (fn_8007ED90(c) - 'a' + 10);
                }
                if (c != 0) {
                    placed_non_zero = 1;
                }
                if (low) {
#ifdef __MWERKS__
                    *p++ |= c;
#else
                    *p |= c;
                    p += FZGX_F64_BYTESTEP; /* a little-endian host walks the double downwards */
#endif
                } else {
                    *p = (u8)(c << 4);
                }
                low = !low;
            }
            if (!placed_non_zero) {
                *ll |= 0x0008000000000000;
            }
        }
        return result;
    }
    }
    {

        decimal dec = *d;
        u8 *i = dec.sig.text;
        u8 *e = i + dec.sig.length;
        f64 first_guess;
        int exponent;
        for (; i < e; ++i)
            *i -= '0';
        dec.exp += dec.sig.length - 1;
        exponent = dec.exp;
        i = dec.sig.text;
        first_guess = *i++;
        while (i < e) {
            u32 ival = 0;
            int j;
            f64 temp1, temp2;
            int ndig = (e - i) % 8;
            if (ndig == 0)
                ndig = 8;
            for (j = 0; j < ndig; ++j, ++i) {
                ival = ival * 10 + *i;
            }
            temp1 = first_guess * lbl_8015A7F8[ndig - 1];
            temp2 = temp1 + ival;
            if (ival != 0 && temp1 == temp2)
                break;
            first_guess = temp2;
            exponent -= ndig;
        }
        if (exponent < 0) {
            first_guess /= fn_80088598(5.0, -exponent);
        } else {
            first_guess *= fn_80088598(5.0, exponent);
        }
        first_guess = ldexp(first_guess, exponent);
        do {
            decimal max;
            decimal feedback1;
            if ((((sizeof(first_guess) == sizeof(f32)) ? __fpclassifyf(first_guess)
                                                       : __fpclassifyd(first_guess)) == 2)) {
                __str2dec(&max, lbl_80094ED8, 308);
                if (__less_dec(&max, &dec))
                    break;
                first_guess = lbl_801A6658[0];
            }
            __num2dec_internal(&feedback1, first_guess);
            if (__equals_dec(&feedback1, &dec))
                break;
            if (__less_dec(&feedback1, &dec)) {
                decimal feedback2, difflow, diffhigh;
                f64 next_guess = first_guess;
                u64 *ull = (u64 *)&next_guess;
                ++*ull;
                if ((((sizeof(next_guess) == sizeof(f32))
                          ? __fpclassifyf(next_guess)
                          : __fpclassifyd(next_guess)) == 2)) {
                    first_guess = next_guess;
                    break;
                }
                __num2dec_internal(&feedback2, next_guess);
                while (__less_dec(&feedback2, &dec)) {
                    feedback1 = feedback2;
                    first_guess = next_guess;
                    ++*ull;
                    if ((((sizeof(next_guess) == sizeof(f32))
                              ? __fpclassifyf(next_guess)
                              : __fpclassifyd(next_guess)) == 2)) {
                        first_guess = next_guess;
                        goto done; /* next_guess reached infinity: value settled */
                    }
                    __num2dec_internal(&feedback2, next_guess);
                }
                fn_8007C910(&difflow, &dec, &feedback1);
                fn_8007C910(&diffhigh, &feedback2, &dec);
                if (__equals_dec(&difflow, &diffhigh)) {
                    if (*(u64 *)&first_guess & 1) {
                        first_guess = next_guess;
                    }
                } else if (!__less_dec(&difflow, &diffhigh)) {
                    first_guess = next_guess;
                }
            } else {
                decimal feedback2, difflow, diffhigh;
                f64 next_guess = first_guess;
                u64 *ull = (u64 *)&next_guess;
                --*ull;
                __num2dec_internal(&feedback2, next_guess);
                while (__less_dec(&dec, &feedback2)) {
                    feedback1 = feedback2;
                    first_guess = next_guess;
                    --*ull;
                    __num2dec_internal(&feedback2, next_guess);
                }
                fn_8007C910(&difflow, &dec, &feedback2);
                fn_8007C910(&diffhigh, &feedback1, &dec);
                if (__equals_dec(&difflow, &diffhigh)) {
                    if (*(u64 *)&first_guess & 1) {
                        first_guess = next_guess;
                    }
                } else if (__less_dec(&difflow, &diffhigh)) {
                    first_guess = next_guess;
                }
            }
        } while (0);
    done:
        if (dec.sign) {
            first_guess = -first_guess;
        }
        return first_guess;
    }
}
