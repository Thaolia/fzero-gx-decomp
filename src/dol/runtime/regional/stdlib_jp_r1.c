/* JP (GFZJ01) copies of dol/fn_8007E914.c (div) and dol/fn_8007E96C.c (bsearch): the JP runtime is built at optimisation level 0,
 * so the source shape shows in the code. */
#include "types.h"

typedef struct DivResult {
    s32 quot;
    s32 rem;
} DivResult;

DivResult fn_8007E914(s32 numer, s32 denom) {
    s32 numer_sign = 1;
    s32 denom_sign = 1;
    DivResult result;

    if (numer < 0) {
        numer = -numer;
        numer_sign = -1;
    }
    if (denom < 0) {
        denom = -denom;
        denom_sign = -1;
    }

    result.quot = numer / denom * (numer_sign * denom_sign);
    result.rem = numer * numer_sign - denom_sign * (result.quot * denom);
    return result;
}

typedef s32 (*fn_8007E96C_Compare)(uptr, uptr);

uptr fn_8007E96C(uptr key, uptr base, u32 count, u32 size, fn_8007E96C_Compare compare) {
    s32 result;
    uptr element;
    u32 low;
    u32 high;
    u32 middle;

    if (key == 0 || base == 0 || count == 0 || size == 0 || compare == 0) {
        return 0;
    }

    element = base;
    result = compare(key, element);
    if (result == 0) {
        return element;
    }
    if (result < 0) {
        return 0;
    }

    high = count - 1;
    low = 1;

    while (low <= high) {
        middle = (low + high) / 2;
        element = base + size * middle;
        result = compare(key, element);
        if (result == 0) {
            return element;
        }
        if (result < 0) {
            high = middle - 1;
        } else {
            low = middle + 1;
        }
    }

    return 0;
}
