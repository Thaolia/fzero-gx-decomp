/* JP (GFZJ01) copy of dol/printf.c (__pformatter, float2str): the JP runtime is built at optimisation level 0; only the functions of this address run. */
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
char *double2hex_8008039C(long double num, char *buff, print_format format);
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
char *double2hex_8008039C(long double num, char *buff, print_format format);
char *longlong2str(long long num, char *buff, print_format format);
char *long2str(long num, char *buff, print_format format);
const char *parse_format(const char *format_string, va_list *arg, print_format *format);

const char *parse_format(const char *format_string, va_list *arg, print_format *format);

char *long2str(long num, char *buff, print_format format);

char *longlong2str(long long num, char *buff, print_format format);

char *double2hex_8008039C(long double num, char *buff, print_format format);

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

int __pformatter(void *(*WriteProc)(void *, const char *, size_t), void *WriteProcArg,
                 const char *format_str, va_list arg) {
    int num_chars, chars_written, field_width;
    const char *format_ptr;
    const char *curr_format;
    print_format format;
    long long_num;
    long long long_long_num;
    long double long_double_num;
    char buff[512];
    char *buff_ptr;
    char *string_end;
    char fill_char = ' ';
    format_ptr = format_str;
    chars_written = 0;
    while (*format_ptr) {
        if (!(curr_format = strchr(format_ptr, '%'))) {
            num_chars = strlen(format_ptr);
            chars_written += num_chars;
            if (num_chars && !(*WriteProc)(WriteProcArg, format_ptr, num_chars)) {
                return -1;
            }
            break;
        }
        num_chars = curr_format - format_ptr;
        chars_written += num_chars;
        if (num_chars && !(*WriteProc)(WriteProcArg, format_ptr, num_chars)) {
            return -1;
        }
        format_ptr = curr_format;
        format_ptr = parse_format(format_ptr, FZGX_VA_LIST_PTR(arg), &format);
        switch (format.conversion_char) {
        case 'd':
        case 'i':
            if (format.argument_options == long_argument) {
                long_num = (*((long *)__va_arg((arg), _var_arg_typeof(long))));
            } else if (format.argument_options == long_long_argument) {
                long_long_num = (*((long long *)__va_arg((arg), _var_arg_typeof(long long))));
            } else {
                long_num = (*((int *)__va_arg((arg), _var_arg_typeof(int))));
            }
            if (format.argument_options == short_argument) {
                long_num = (short)long_num;
            }
            if (format.argument_options == char_argument) {
                long_num = (signed char)long_num;
            }
            if ((format.argument_options == long_long_argument)) {
                if (!(buff_ptr = longlong2str(long_long_num, buff + 512, format))) {
                    goto conversion_error; // Preserve the verified SDK control flow.
                }
            } else {
                if (!(buff_ptr = long2str(long_num, buff + 512, format))) {
                    goto conversion_error; // Preserve the verified SDK control flow.
                }
            }
            num_chars = buff + 512 - 1 - buff_ptr;
            break;
        case 'o':
        case 'u':
        case 'x':
        case 'X':
            if (format.argument_options == long_argument) {
                long_num = (*((unsigned long *)__va_arg((arg), _var_arg_typeof(unsigned long))));
            } else if (format.argument_options == long_long_argument) {
                long_long_num = (*((long long *)__va_arg((arg), _var_arg_typeof(long long))));
            } else {
                long_num = (*((unsigned int *)__va_arg((arg), _var_arg_typeof(unsigned int))));
            }
            if (format.argument_options == short_argument) {
                long_num = (unsigned short)long_num;
            }
            if (format.argument_options == char_argument) {
                long_num = (unsigned char)long_num;
            }
            if ((format.argument_options == long_long_argument)) {
                if (!(buff_ptr = longlong2str(long_long_num, buff + 512, format))) {
                    goto conversion_error; // Preserve the verified SDK control flow.
                }
            } else {
                if (!(buff_ptr = long2str(long_num, buff + 512, format))) {
                    goto conversion_error; // Preserve the verified SDK control flow.
                }
            }
            num_chars = buff + 512 - 1 - buff_ptr;
            break;
        case 'f':
        case 'F':
        case 'e':
        case 'E':
        case 'g':
        case 'G':
            if (format.argument_options == long_double_argument) {
                long_double_num = (*((long double *)__va_arg((arg), _var_arg_typeof(long double))));
            } else {
                long_double_num = (*((double *)__va_arg((arg), _var_arg_typeof(double))));
            }
            if (!(buff_ptr = float2str(long_double_num, buff + 512, format))) {
                goto conversion_error; // Preserve the verified SDK control flow.
            }
            num_chars = buff + 512 - 1 - buff_ptr;
            break;
        case 'a':
        case 'A':
            if (format.argument_options == long_double_argument) {
                long_double_num = (*((long double *)__va_arg((arg), _var_arg_typeof(long double))));
            } else {
                long_double_num = (*((double *)__va_arg((arg), _var_arg_typeof(double))));
            }
            if (!(buff_ptr = double2hex_8008039C(long_double_num, buff + 512, format))) {
                goto conversion_error; // Preserve the verified SDK control flow.
            }
            num_chars = buff + 512 - 1 - buff_ptr;
            break;
        case 's':
            if (format.argument_options == wchar_argument) {
                wchar_t *wcs_ptr = (*((wchar_t **)__va_arg((arg), _var_arg_typeof(wchar_t *))));
                if (wcs_ptr == 0) {
                    wcs_ptr = (wchar_t *)L"";
                }
                if ((num_chars = wcstombs(buff, wcs_ptr, sizeof(buff))) < 0) {
                    goto conversion_error; // Preserve the verified SDK control flow.
                }
                buff_ptr = &buff[0];
            } else {
                buff_ptr = (*((char **)__va_arg((arg), _var_arg_typeof(char *))));
            }
            if (buff_ptr == 0) {
                buff_ptr = "";
            }
            if (format.alternate_form) {
                num_chars = (unsigned char)*buff_ptr++;
                if (format.precision_specified && num_chars > format.precision) {
                    num_chars = format.precision;
                }
            } else if (format.precision_specified) {
                num_chars = format.precision;
                if ((string_end = (char *)memchr((unsigned char *)buff_ptr, 0, num_chars)) != 0) {
                    num_chars = string_end - buff_ptr;
                }
            } else {
                num_chars = strlen(buff_ptr);
            }
            break;
        case 'n':
            buff_ptr = (*((char **)__va_arg((arg), _var_arg_typeof(char *))));
            switch (format.argument_options) {
            case normal_argument:
                *(int *)buff_ptr = chars_written;
                break;
            case short_argument:
                *(short *)buff_ptr = chars_written;
                break;
            case long_argument:
                *(long *)buff_ptr = chars_written;
                break;
            case long_long_argument:
                *(long long *)buff_ptr = chars_written;
                break;
            }
            continue;
        case 'c':
            buff_ptr = buff;
            *buff_ptr = (*((int *)__va_arg((arg), _var_arg_typeof(int))));
            num_chars = 1;
            break;
        case '%':
            buff_ptr = buff;
            *buff_ptr = '%';
            num_chars = 1;
            break;
        case 0xFF:
        default:
        conversion_error:
            num_chars = strlen(curr_format);
            chars_written += num_chars;
            if (num_chars && !(*WriteProc)(WriteProcArg, curr_format, num_chars)) {
                return -1;
            }
            return chars_written;
            break;
        }
        field_width = num_chars;
        if (format.justification_options != left_justification) {
            fill_char = (format.justification_options == zero_fill) ? '0' : ' ';
            if (((*buff_ptr == '+') || (*buff_ptr == '-') || (*buff_ptr == ' ')) &&
                (fill_char == '0')) {
                if ((*WriteProc)(WriteProcArg, buff_ptr, 1) == 0) {
                    return -1;
                }
                ++buff_ptr;
                num_chars--;
            }
            while (field_width < format.field_width) {
                if ((*WriteProc)(WriteProcArg, &fill_char, 1) == 0) {
                    return -1;
                }
                ++field_width;
            }
        }
        if (num_chars && !(*WriteProc)(WriteProcArg, buff_ptr, num_chars)) {
            return -1;
        }
        if (format.justification_options == left_justification) {
            while (field_width < format.field_width) {
                char blank = ' ';
                if ((*WriteProc)(WriteProcArg, &blank, 1) == 0) {
                    return -1;
                }
                ++field_width;
            }
        }
        chars_written += field_width;
    }
    return chars_written;
}

char *float2str(long double num, char *buff, print_format format) {
    decimal dec;
    decform form;
    char *p;
    char *q;
    int n, digits, sign;
    int int_digits, frac_digits;
    if (format.precision > 509) {
        return 0;
    }
    form.style = 0;
    form.digits = 0x20;
    __num2dec(&form, num, &dec);
    p = (char *)dec.sig.text + dec.sig.length;
    while (dec.sig.length > 1 && *--p == '0') {
        --dec.sig.length;
        ++dec.exp;
    }
    switch (*dec.sig.text) {
    case '0':
        dec.exp = 0;
        break;
    case 'I':
        if (num < 0) {
            p = buff - 5;
            if (isupper(format.conversion_char)) {
                strcpy(p, "-INF");
            } else {
                strcpy(p, "-inf");
            }
        } else {
            p = buff - 4;
            if (isupper(format.conversion_char)) {
                strcpy(p, "INF");
            } else {
                strcpy(p, "inf");
            }
        }
        return p;
    case 'N':
        if (dec.sign) {
            p = buff - 5;
            if (isupper(format.conversion_char)) {
                strcpy(p, "-NAN");
            } else {
                strcpy(p, "-nan");
            }
        } else {
            p = buff - 4;
            if (isupper(format.conversion_char)) {
                strcpy(p, "NAN");
            } else {
                strcpy(p, "nan");
            }
        }
        return p;
    }
    dec.exp += dec.sig.length - 1;
    p = buff;
    *--p = 0;
    switch (format.conversion_char) {
    case 'g':
    case 'G':
        if (dec.sig.length > format.precision) {
            fn_800818C8(&dec, format.precision);
        }
        if (dec.exp < -4 || dec.exp >= format.precision) {
            if (format.alternate_form) {
                --format.precision;
            } else {
                format.precision = dec.sig.length - 1;
            }
            if (format.conversion_char == 'g') {
                format.conversion_char = 'e';
            } else {
                format.conversion_char = 'E';
            }
            goto e_format; // Preserve the verified SDK control flow.
        }
        if (format.alternate_form) {
            format.precision -= dec.exp + 1;
        } else if ((format.precision = dec.sig.length - (dec.exp + 1)) < 0) {
            format.precision = 0;
        }
        goto f_format; // Preserve the verified SDK control flow.
    case 'e':
    case 'E':
    e_format:
        if (dec.sig.length > format.precision + 1) {
            fn_800818C8(&dec, format.precision + 1);
        }
        n = dec.exp;
        sign = '+';
        if (n < 0) {
            n = -n;
            sign = '-';
        }
        for (digits = 0; n || digits < 2; ++digits) {
            *--p = n % 10 + '0';
            n /= 10;
        }
        *--p = sign;
        *--p = format.conversion_char;
        if (buff - p + format.precision > 509) {
            return 0;
        }
        if (dec.sig.length < format.precision + 1) {
            for (n = format.precision + 1 - dec.sig.length + 1; --n;) {
                *--p = '0';
            }
        }
        for (n = dec.sig.length, q = (char *)dec.sig.text + dec.sig.length; --n;) {
            *--p = *--q;
        }
        if (format.precision || format.alternate_form) {
            *--p = '.';
        }
        *--p = *dec.sig.text;
        if (dec.sign)
            *--p = '-';
        else if (format.sign_options == sign_always)
            *--p = '+';
        else if (format.sign_options == space_holder)
            *--p = ' ';
        break;
    case 'f':
    case 'F':
    f_format:
        if ((frac_digits = -dec.exp + dec.sig.length - 1) < 0)
            frac_digits = 0;
        if (frac_digits > format.precision) {
            fn_800818C8(&dec, dec.sig.length - (frac_digits - format.precision));
            if ((frac_digits = -dec.exp + dec.sig.length - 1) < 0)
                frac_digits = 0;
        }
        if ((int_digits = dec.exp + 1) < 0)
            int_digits = 0;
        if (int_digits + frac_digits > 509)
            return 0;
        q = (char *)dec.sig.text + dec.sig.length;
        for (digits = 0; digits < (format.precision - frac_digits); ++digits)
            *--p = '0';
        for (digits = 0; digits < frac_digits && digits < dec.sig.length; ++digits)
            *--p = *--q;
        for (; digits < frac_digits; ++digits)
            *--p = '0';
        if (format.precision || format.alternate_form)
            *--p = '.';
        if (int_digits) {
            for (digits = 0; digits < int_digits - dec.sig.length; ++digits) {
                *--p = '0';
            }
            for (; digits < int_digits; ++digits) {
                *--p = *--q;
            }
        } else {
            *--p = '0';
        }
        if (dec.sign) {
            *--p = '-';
        } else if (format.sign_options == sign_always) {
            *--p = '+';
        } else if (format.sign_options == space_holder) {
            *--p = ' ';
        }
        break;
    }
    return p;
}
