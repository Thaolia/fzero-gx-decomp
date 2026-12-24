/* JP (GFZJ01) copy of dol/runtime/ansi_fp.c (fn_8007CF18): the JP runtime is built at optimisation level 0. */
#include "types.h"
#include "msl/decimal.h"

extern char lbl_80094ED8[];

void __str2dec(decimal *d, const char *s, s16 exp);
void fn_8007CF18(decimal *d, s32 n);
void fn_8007E69C(decimal *result, const decimal *x, const decimal *y);

void fn_8007CF18(decimal *d, s32 n) {
    decimal tmp;
    decimal save;

    switch (n) {
    case -64:
        __str2dec(d, &lbl_80094ED8[37], -20);
        return;
    case -53:
        __str2dec(d, &lbl_80094ED8[83], -16);
        return;
    case -32:
        __str2dec(d, &lbl_80094ED8[122], -10);
        return;
    case -16:
        __str2dec(d, &lbl_80094ED8[146], -5);
        return;
    case -8:
        __str2dec(d, &lbl_80094ED8[159], -3);
        return;
    case -7:
        __str2dec(d, &lbl_80094ED8[166], -3);
        return;
    case -6:
        __str2dec(d, &lbl_80094ED8[172], -2);
        return;
    case -5:
        __str2dec(d, &lbl_80094ED8[178], -2);
        return;
    case -4:
        __str2dec(d, &lbl_80094ED8[183], -2);
        return;
    case -3:
        __str2dec(d, &lbl_80094ED8[187], -1);
        return;
    case -2:
        __str2dec(d, &lbl_80094ED8[191], -1);
        return;
    case -1:
        __str2dec(d, &lbl_80094ED8[194], -1);
        return;
    case 0:
        __str2dec(d, &lbl_80094ED8[196], 0);
        return;
    case 1:
        __str2dec(d, &lbl_80094ED8[198], 0);
        return;
    case 2:
        __str2dec(d, &lbl_80094ED8[200], 0);
        return;
    case 3:
        __str2dec(d, &lbl_80094ED8[202], 0);
        return;
    case 4:
        __str2dec(d, &lbl_80094ED8[204], 1);
        return;
    case 5:
        __str2dec(d, &lbl_80094ED8[207], 1);
        return;
    case 6:
        __str2dec(d, &lbl_80094ED8[210], 1);
        return;
    case 7:
        __str2dec(d, &lbl_80094ED8[213], 2);
        return;
    case 8:
        __str2dec(d, &lbl_80094ED8[217], 2);
        return;
    default:
        fn_8007CF18(&tmp, n / 2);
        fn_8007E69C(d, &tmp, &tmp);
        if (((1) & n)) {
            save = *d;
            if (n > 0) {
                __str2dec(&tmp, &lbl_80094ED8[198], 0);
            } else {
                __str2dec(&tmp, &lbl_80094ED8[194], -1);
            }
            fn_8007E69C(d, &save, &tmp);
        }
        return;
    }
}
