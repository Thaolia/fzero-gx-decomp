#include "types.h"


/* --- dol/fn_80058754.c --- */

/* --- dol/SJ_SearchTag.c --- */

static inline int sj_hexstr_to_val(const unsigned char *text, const int *table) {
    int value;
    value = table[(signed char)text[0]];
    value = (value << 4) + table[(signed char)text[1]];
    value = (value << 4) + table[(signed char)text[2]];
    value = (value << 4) + table[(signed char)text[3]];
    value = (value << 4) + table[(signed char)text[4]];
    value = (value << 4) + table[(signed char)text[5]];
    value = (value << 4) + table[(signed char)text[6]];
    return value;
}

/* --- dol/fn_800589BC.c --- */

/* --- dol/fn_80058A20.c --- */
extern void fn_800595A4(const char *);

void fn_80058A20(const char *msg) {
    fn_800595A4(msg);
}
