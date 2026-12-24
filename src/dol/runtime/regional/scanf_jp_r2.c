/* JP (GFZJ01) copy of dol/runtime/scanf.c (sscanf, vsscanf): the JP runtime is built at optimisation level 0. */
#include "types.h"
#include "runtime/va_list.h"

typedef __va_list va_list;

typedef struct FnState {
    char *cursor;
    s32 state;
} FnState;

int __StringRead(void *context, int character, int action);
int fn_80082A7C(int (*ReadProc)(void *, int, int), void *ReadProcArg, const char *format_str, va_list arg);
int fn_800813C4(const char *input, const char *format_string, va_list arg);
int sscanf(const char *input, const char *format_string, ...);

int sscanf(const char *input, const char *format_string, ...) {
    va_list arguments;

    fzgx_va_start(arguments, format_string);
    return fn_800813C4(input, format_string, arguments);
}

int fn_800813C4(const char *input, const char *format_string, va_list arg) {
    FnState control;

    control.cursor = (char *)input;
    if (input == 0 || *control.cursor == '\0') {
        return -1;
    }
    control.state = 0;
    return fn_80082A7C(__StringRead, &control, format_string, arg);
}
