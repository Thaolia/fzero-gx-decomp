#include "types.h"


/* --- dol/fn_800884C0.c --- */
extern f64 lbl_801A78F8;
extern f64 fn_80087C44(f64, f64, int);
extern int __ieee754_rem_pio2(f64, f64 *);

f64 fn_800884C0(f64 value);

/* --- dol/fn_80088538.c --- */
extern f64 fn_8008596C(f64);

f64 fn_80088538(f64 x);

/* --- dol/fn_80088558.c --- */
extern f64 __ieee754_log(f64);

f64 fn_80088558(f64 x);

/* --- dol/fn_80088578.c --- */
extern f64 __ieee754_log10(f64 x);

f64 fn_80088578(f64 x);

/* --- dol/fn_80088598.c --- */
extern f64 fn_80086008(f64, f64);

f64 fn_80088598(f64 x, f64 y) {
    return fn_80086008(x, y);
}
