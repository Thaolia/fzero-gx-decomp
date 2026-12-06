#include "types.h"
#include "fzgx_f64_words.h"
#include "fzgx_ppcfp_fma64.h"


/* --- dol/__kernel_rem_pio2.c --- */

static const double zero = 0.0;

static const double one = 1.0;

static const double two24 = 1.67772160000000000000e+07;

static const double twon24 = 5.96046447753906250000e-08;

/* --- dol/fn_80087BA4.c --- */
extern f64 lbl_801A7838;
extern f64 lbl_801A7840;
extern f64 lbl_801A7848;
extern f64 lbl_801A7850;
extern f64 lbl_801A7858;
extern f64 lbl_801A7860;
extern f64 lbl_801A7868;

f64 fn_80087BA4(f64 x, f64 y, u32 mode) {
    union {
        f64 d;
        struct {
#if FZGX_F64_HI_IDX == 0
            u32 hi;
            u32 lo;
#else
            u32 lo;
            u32 hi;
#endif
        } words;
    } value;
    f64 z;
    f64 x2;
    f64 x3;
    f64 t;
    f64 p;

    value.d = x;
    if ((s32)(value.words.hi & 0x7fffffff) < (s32)0x3e400000) {
        if ((s32)x == 0) {
            return x;
        }
    }

    z = value.d;
    x2 = z * z;
    x3 = x2 * z;
    p = FZGX_DMUL_ADD(x2, FZGX_DMUL_ADD(x2, FZGX_DMUL_ADD(lbl_801A7858, x2, lbl_801A7850), lbl_801A7848), lbl_801A7840);
    p = FZGX_DMUL_ADD(x2, p, lbl_801A7838);

    if ((s32)mode == 0) {
        p = FZGX_DMUL_ADD(x3, FZGX_DMUL_ADD(x2, p, lbl_801A7860), z);
        return p;
    } else {
        f64 t;
        t = x3 * p;
        return z - FZGX_DNMSUB(lbl_801A7860, x3, FZGX_DMUL_SUB(x2, FZGX_DMUL_SUB(lbl_801A7868, y, t), y));
    }
}
