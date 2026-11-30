#ifndef RUNTIME_VA_LIST_H
#define RUNTIME_VA_LIST_H

#ifdef __MWERKS__
/* CodeWarrior's PowerPC EABI argument cursor. */
typedef struct __va_list_struct {
    signed char gpr;
    signed char fpr;
    unsigned short reserved;
    char* input_arg_area;
    char* reg_save_area;
} __va_list[1];

/* CodeWarrior's own stdarg.h spelling: the named parameter is only evaluated. */
#define fzgx_va_start(ap, last) ((void)(last), __builtin_va_info(&(ap)))
#define fzgx_va_end(ap) ((void)0)
#else
/* Every other compiler keeps its own cursor layout. */
typedef __builtin_va_list __va_list;

#define fzgx_va_start(ap, last) __builtin_va_start(ap, last)
#define fzgx_va_end(ap) __builtin_va_end(ap)
#endif

#endif
