/* JP (GFZJ01) copies of the atof / strtod part of dol/runtime/strtold.c: at optimisation level 0 atof calls strtod, and strtod calls
 * fabs out of line. */
#include "types.h"

typedef struct __InStrCtrl {
    char *NextChar;
    int NullCharDetected;
} __InStrCtrl;

extern int lbl_801A6DE0;
extern f64 lbl_801A6650[];
extern f64 lbl_801A6658[];
extern f64 lbl_801A74F8;

extern int __StringRead(void *context, int character, int action);
long double fn_80083F10(int max_width, int (*ReadProc)(void *, int, int), void *ReadProcArg, int *chars_scanned, int *overflow);
f64 fn_800842A4(f64 x);
f64 fn_80082BC4(const char *str, char **end);

f64 fn_80083E84(char *str) {
    return fn_80082BC4(str, 0);
}

f64 fn_80082BC4(const char *str, char **end) {
    f64 value;
    f64 abs_value;
    int chars;
    int overflow;
    __InStrCtrl input;

    input.NextChar = (char *)str;
    input.NullCharDetected = 0;
    value = fn_80083F10(0x80000000 - 1, __StringRead, &input, &chars, &overflow);
    if (end != 0) {
        *end = (char *)str + chars;
    }
    abs_value = fn_800842A4(value);
    if (overflow != 0 || (lbl_801A74F8 != value && (abs_value < lbl_801A6650[0] || abs_value > lbl_801A6658[0]))) {
        lbl_801A6DE0 = 34;
    }
    return value;
}
