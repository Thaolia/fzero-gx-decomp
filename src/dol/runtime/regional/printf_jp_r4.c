/* JP (GFZJ01) copy of dol/printf.c: the JP runtime is built at optimisation level 0; only the functions of this address run. */
#include "msl/decimal.h"

/* MSL C printf.c (Metrowerks runtime library). The formatter body is adapted
 * from CC0 ShulkMaster/mk-deception, src/runtime/printf.c, donor revision
 * 33b1e0082c7630ee4f20b828559966872ae670e1. The functions are in retail order. */

#include "runtime/va_list.h"
#include "fzgx_f64_words.h"

typedef __va_list va_list;

#ifdef __MWERKS__
#define FZGX_VA_LIST_PTR(ap) ((va_list *)(ap))
#else
#define _var_arg_typeof(T) T
#define __va_arg(ap, T) (&(T){__builtin_va_arg(ap, T)})
#define FZGX_VA_LIST_PTR(ap) (&(ap))
#endif

typedef unsigned short wchar_t;

#include "msl/file.h"

typedef struct __OutStrCtrl {
    char *CharStr;
    size_t MaxCharCount;
    size_t CharsWritten;
} __OutStrCtrl;

enum justification_options { left_justification, right_justification, zero_fill };

enum sign_options { only_minus, sign_always, space_holder };

enum argument_options {
    normal_argument,
    char_argument,
    short_argument,
    long_argument,
    long_long_argument,
    long_double_argument,
    wchar_argument
};

typedef struct {
    unsigned char justification_options;
    unsigned char sign_options;
    unsigned char precision_specified;
    unsigned char alternate_form;
    unsigned char argument_options;
    unsigned char conversion_char;
    int field_width;
    int precision;
} print_format;

extern FILE __files[4];

/* __ctype_map */
extern unsigned char lbl_8015B100[];

int fwide(FILE *file, int mode);
void __begin_critical_region(int region);
void __end_critical_region(int region);
size_t fwrite(const void *buffer, size_t size, size_t count, FILE *file);
void *memcpy(void *dst, const void *src, size_t n);
void *memchr(const void *src, int val, size_t n);
char *strchr(const char *string, int character);
size_t strlen(const char *string);
/* strcpy */
char *strcpy(char *destination, const char *source);
int wcstombs(char *dst, const wchar_t *src, size_t n);
#ifdef __MWERKS__
void *__va_arg(__va_list args, int type);
#endif

int __pformatter(void *(*WriteProc)(void *, const char *, size_t), void *WriteProcArg,
                 const char *format_str, va_list arg);
void *__StringWrite(void *pCtrl, const char *pBuffer, size_t char_num);
void *__FileWrite(void *pFile, const char *pBuffer, size_t char_num);
const char *parse_format(const char *format_string, va_list *arg, print_format *format);
char *long2str(long num, char *buff, print_format format);
char *longlong2str(long long num, char *buff, print_format format);
char *double2hex(long double num, char *buff, print_format format);
/* round_decimal */
void fn_800818C8(decimal *dec, int new_length);
char *float2str(long double num, char *buff, print_format format);

int sprintf(char *s, const char *format, ...);
int vsnprintf(char *s, size_t n, const char *format, va_list arg);
int isupper(int c);
int isdigit(int c);
int fn_8008077C(char *s, const char *format, va_list arg);
int vprintf(const char *format, va_list arg);
int printf(const char *format, ...);
void *__StringWrite(void *pCtrl, const char *pBuffer, size_t char_num);
void *__FileWrite(void *pFile, const char *pBuffer, size_t char_num);
int __pformatter(void *(*WriteProc)(void *, const char *, size_t), void *WriteProcArg, const char *format_str, va_list arg);
char *float2str(long double num, char *buff, print_format format);
void fn_800818C8(decimal *dec, int new_length);
char *double2hex(long double num, char *buff, print_format format);
char *longlong2str(long long num, char *buff, print_format format);
char *long2str(long num, char *buff, print_format format);
const char *parse_format(const char *format_string, va_list *arg, print_format *format);

const char *parse_format(const char *format_string, va_list *arg, print_format *format);

char *long2str(long num, char *buff, print_format format);

char *longlong2str(long long num, char *buff, print_format format);

char *double2hex(long double num, char *buff, print_format format);

void fn_800818C8(decimal *dec, int new_length);

char *float2str(long double num, char *buff, print_format format);

int __pformatter(void *(*WriteProc)(void *, const char *, size_t), void *WriteProcArg,
                 const char *format_str, va_list arg);

void *__FileWrite(void *pFile, const char *pBuffer, size_t char_num);

/* __StringWrite */
void *__StringWrite(void *pCtrl, const char *pBuffer, size_t char_num);

int printf(const char *format, ...);

int vprintf(const char *format, va_list arg);

/* vsprintf */
int fn_8008077C(char *s, const char *format, va_list arg);

int sprintf(char *s, const char *format, ...);

int vsnprintf(char *s, size_t n, const char *format, va_list arg);

int isupper(int c);

int isdigit(int c);

void fn_800818C8(decimal *dec, int new_length) {
    char c;
    char *p;
    int carry;
    if (new_length < 0) {
    return_zero:
        dec->exp = 0;
        dec->sig.length = 1;
        *dec->sig.text = '0';
        return;
    }
    if (new_length >= dec->sig.length) {
        return;
    }
    p = (char *)dec->sig.text + new_length + 1;
    c = *--p - '0';
    if (c == 5) {
        char *q = &((char *)dec->sig.text)[dec->sig.length];
        while (--q > p && *q == '0')
            ;
        carry = (q == p) ? p[-1] & 1 : 1;
    } else {
        carry = (c > 5);
    }
    while (new_length != 0) {
        c = *--p - '0' + carry;
        if ((carry = (c > 9)) != 0 || c == 0) {
            --new_length;
        } else {
            *p = c + '0';
            break;
        }
    }
    if (carry != 0) {
        dec->exp += 1;
        dec->sig.length = 1;
        *dec->sig.text = '1';
        return;
    } else if (new_length == 0) {
        /* Shared zeroing path keeps the negative-length and rounded-zero exits identical. */
        goto return_zero;
    }
    dec->sig.length = new_length;
}
