/* JP (GFZJ01) copy of dol/runtime/strtoul.c (atoi, strtol): the JP runtime is built at optimisation level 0. */
#include "types.h"

typedef struct __InStrCtrl {
    char *NextChar;
    int NullCharDetected;
} __InStrCtrl;

extern int lbl_801A6DE0;

int __StringRead(void *context, int character, int action);
unsigned long __strtoul(int base, int max_width, int (*read_proc)(void *, int, int), void *read_context, int *chars_scanned,
                        int *negative, int *overflow);
long strtol(const char *str, char **end, int base);

int atoi(const char *str) {
    return strtol(str, 0, 10);
}

long strtol(const char *str, char **end, int base) {
    unsigned long value;
    int count;
    int negative;
    int overflow;
    long result;
    __InStrCtrl input;
    input.NextChar = (char *)str;
    input.NullCharDetected = 0;
    value = __strtoul(base, 0x7FFFFFFF, &__StringRead, (void *)&input, &count, &negative, &overflow);
    if (end != 0) {
        *end = (char *)str + count;
    }
    if (overflow || (!negative && value > 0x7FFFFFFFUL) || (negative && value > 0x80000000UL)) {
        result = negative ? -0x7FFFFFFF - 1 : 0x7FFFFFFF;
        lbl_801A6DE0 = 34;
    } else {
        result = negative ? -(long)value : (long)value;
    }
    return result;
}
