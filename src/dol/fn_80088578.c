#include "types.h"


/* --- dol/fn_800884C0.c --- */
extern f64 lbl_801A78F8;
extern f64 fn_80087C44(double, f64, int);
extern u32 __ieee754_rem_pio2(f64, f64 *);

f64 fn_800884C0(f64 value);

/* --- dol/fn_80088538.c --- */
extern double fn_8008596C(void);

void fn_80088538(void);

/* --- dol/fn_80088558.c --- */
extern double __ieee754_log(void);

void fn_80088558(void);

/* --- dol/fn_80088578.c --- */
extern f64 __ieee754_log10(f64 x);

f64 fn_80088578(f64 x) {
    return __ieee754_log10(x);
}
