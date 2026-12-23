/* JP (GFZJ01) copy of dol/runtime/strtoul.c: the JP runtime is built at optimisation level 0; only the functions of this address run. */
#include "types.h"

int toupper(int c);
int isspace(int c);
int isdigit(int c);
int isalpha(int c);

enum __ReadProcActions {
    __GetAChar,
    __UngetAChar,
    __TestForError,
};

typedef struct __InStrCtrl {
    char *NextChar;
    int NullCharDetected;
} __InStrCtrl;

enum ScanState {
    SCAN_START = 0x01,
    SCAN_CHECK_FOR_ZERO = 0x02,
    SCAN_LEADING_ZERO = 0x04,
    SCAN_NEED_DIGIT = 0x08,
    SCAN_DIGIT_LOOP = 0x10,
    SCAN_FINISHED = 0x20,
    SCAN_FAILURE = 0x40,
};

extern unsigned char lbl_8015B100[];
extern unsigned char lbl_8015B300[];
extern int lbl_801A6DE0;

int __StringRead(void *context, int character, int action);

unsigned long __strtoul(int base, int max_width, int (*read_proc)(void *, int, int),
                        void *read_context, int *chars_scanned, int *negative, int *overflow);
unsigned long long __strtoull(int base, int max_width, int (*read_proc)(void *, int, int),
                              void *read_context, int *chars_scanned, int *negative, int *overflow);

int atoi(const char *str);
unsigned long strtoul(const char *str, char **end, int base);
unsigned long long __strtoull(int base, int max_width, int (*read_proc)(void *, int, int), void *read_context, int *chars_scanned, int *negative, int *overflow);
unsigned long __strtoul(int base, int max_width, int (*read_proc)(void *, int, int), void *read_context, int *chars_scanned, int *negative, int *overflow);

unsigned long __strtoul(int base, int max_width, int (*read_proc)(void *, int, int),
                        void *read_context, int *chars_scanned, int *negative, int *overflow);

unsigned long long __strtoull(int base, int max_width, int (*read_proc)(void *, int, int),
                              void *read_context, int *chars_scanned, int *negative,
                              int *overflow);

unsigned long strtoul(const char *str, char **end, int base);

int atoi(const char *str);

int toupper(int c);

int isspace(int c);

int isdigit(int c);

int isalpha(int c);

unsigned long strtoul(const char *str, char **end, int base) {
    unsigned long value;
    int count;
    int negative;
    int overflow;
    __InStrCtrl input;
    input.NextChar = (char *)str;
    input.NullCharDetected = 0;
    value =
        __strtoul(base, 0x7FFFFFFF, &__StringRead, (void *)&input, &count, &negative, &overflow);
    if (end != 0) {
        *end = (char *)str + count;
    }
    if (overflow) {
        value = 0xFFFFFFFFUL;
        lbl_801A6DE0 = 34;
    } else if (negative) {
        value = (unsigned long)-(long)value;
    }
    return value;
}
