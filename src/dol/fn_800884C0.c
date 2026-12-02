#include "types.h"
#include "fzgx_f64_words.h"


/* --- dol/fn_800884C0.c --- */
extern f64 lbl_801A78F8;
extern f64 fn_80087C44(f64, f64, int);
extern int __ieee754_rem_pio2(f64, f64 *);

f64 fn_800884C0(f64 value) {
    f64 temp[2];
    s32 bits;
    u32 sign;

    bits = FZGX_F64_HI(value);
    bits = bits & 0x7fffffff;
    if (bits <= 0x3fe921fb) {
        return fn_80087C44(value, lbl_801A78F8, 1);
    }
    if (bits >= 0x7ff00000) {
        return value - value;
    }
    sign = __ieee754_rem_pio2(value, temp);
    sign = (sign & 1) << 1;
    return fn_80087C44(temp[0], temp[1], 1 - sign);
}
