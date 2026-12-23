/* JP (GFZJ01) copy of dol/runtime/scanf.c: the JP runtime is built at optimisation level 0; only the functions of this address run. */
#include "types.h"
#include "runtime/va_list.h"

int isspace(int c);
int isdigit(int c);

typedef struct FnState {
    char *cursor;
    s32 state;
} FnState;

typedef unsigned int uint;

typedef long double f128;

typedef unsigned short wchar_t;

typedef __va_list va_list;

#ifndef __MWERKS__
#define _var_arg_typeof(T) T
#define __va_arg(ap, T) (&(T){__builtin_va_arg(ap, T)})
#endif

enum __ReadProcActions { __GetAChar, __UngetAChar, __TestForError };

enum argument_options {
    normal_argument,
    char_argument,
    short_argument,
    long_argument,
    long_long_argument,
    double_argument,
    long_double_argument,
    wchar_argument
};

typedef u8 char_map[32];

typedef struct {
    u8 suppress_assignment;
    u8 field_width_specified;
    u8 argument_options;
    u8 conversion_char;
    int field_width;
    char_map char_set;
} scan_format;

int fn_80082A7C(int (*ReadProc)(void *, int, int), void *ReadProcArg, const char *format_str,
                va_list arg);
int __StringRead(void *context, int character, int action);

#ifdef __MWERKS__
void *__va_arg(va_list v_list, u8 type);
#endif

extern const u8 lbl_8015B100[256];

int mbtowc(wchar_t *pwc, const char *s, size_t n);

extern f128 fn_80083F10(int max_width, int (*ReadProc)(void *, int, int), void *ReadProcArg,
                        int *chars_scanned, int *overflow);

extern u32 __strtoul(int base, int max_width, int (*ReadProc)(void *, int, int), void *ReadProcArg,
                     int *chars_scanned, int *negative, int *overflow);

extern u64 __strtoull(int base, int max_width, int (*ReadProc)(void *, int, int), void *ReadProcArg,
                      int *chars_scanned, int *negative, int *overflow);

void exit(int);
const char *fn_80083428(const char *format_string, scan_format *format);

int sscanf(const char *input, const char *format_string, ...);
int __StringRead(void *context, int character, int action);
int fn_80082A7C(int (*ReadProc)(void *, int, int), void *ReadProcArg, const char *format_str, va_list arg);
const char *fn_80083428(const char *format_string, scan_format *format);

const char *fn_80083428(const char *format_string, scan_format *format);

int fn_80082A7C(int (*ReadProc)(void *, int, int), void *ReadProcArg, const char *format_str,
                va_list arg);

int isspace(int c);

int isdigit(int c);

int __StringRead(void *context, int character, int action);

int sscanf(const char *input, const char *format_string, ...);

int __StringRead(void *context, int character, int action) {
    FnState *control = (FnState *)context;
    char result;

    switch (action) {
    case __GetAChar:
        result = *control->cursor;
        if (result == '\0') {
            control->state = 1;
            return -1;
        }
        control->cursor++;
        return (unsigned char)result;
    case __UngetAChar:
        if (control->state == 0) {
            control->cursor--;
        } else {
            control->state = 0;
        }
        return character;
    case __TestForError:
        return control->state;
    }
    return 0;
}
