/* JP (GFZJ01) copy of dol/runtime/strtoul.c (__strtoull, __strtoul): the JP runtime is built at optimisation level 0. */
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

enum ScanState {
    SCAN_START = 0x01,
    SCAN_CHECK_FOR_ZERO = 0x02,
    SCAN_LEADING_ZERO = 0x04,
    SCAN_NEED_DIGIT = 0x08,
    SCAN_DIGIT_LOOP = 0x10,
    SCAN_FINISHED = 0x20,
    SCAN_FAILURE = 0x40,
};

unsigned long long __strtoull(int base, int max_width, int (*read_proc)(void *, int, int),
                              void *read_context, int *chars_scanned, int *negative,
                              int *overflow) {
    int scan_state = SCAN_START;
    int count = 0;
    int spaces = 0;
    unsigned long long value = 0;
    unsigned long long value_max = 0;
    unsigned long long ullong_max = 0xFFFFFFFFFFFFFFFFULL;
    int c;
#ifndef __MWERKS__
    c = -1; /* an invalid base leaves the first character unread, and the loop tests it */
#endif
    *negative = *overflow = 0;
    if (base < 0 || base == 1 || base > 36 || max_width < 1) {
        scan_state = SCAN_FAILURE;
    } else {
        c = (count++, read_proc(read_context, 0, __GetAChar));
    }
    if (base != 0) {
        value_max = ullong_max / base;
    }
    while (count <= max_width && c != -1 && !((scan_state) & (SCAN_FINISHED | SCAN_FAILURE))) {
        switch (scan_state) {
        case SCAN_START:
            if (isspace(c)) {
                c = (count++, read_proc(read_context, 0, __GetAChar));
                count--;
                spaces++;
                break;
            }
            if (c == '+') {
                c = (count++, read_proc(read_context, 0, __GetAChar));
            } else if (c == '-') {
                c = (count++, read_proc(read_context, 0, __GetAChar));
                *negative = 1;
            }
            scan_state = SCAN_CHECK_FOR_ZERO;
            break;
        case SCAN_CHECK_FOR_ZERO:
            if ((base == 0 || base == 16) && c == '0') {
                scan_state = SCAN_LEADING_ZERO;
                c = (count++, read_proc(read_context, 0, __GetAChar));
                break;
            }
            scan_state = SCAN_NEED_DIGIT;
            break;
        case SCAN_LEADING_ZERO:
            if (c == 'X' || c == 'x') {
                base = 16;
                scan_state = SCAN_NEED_DIGIT;
                c = (count++, read_proc(read_context, 0, __GetAChar));
                break;
            }
            if (base == 0) {
                base = 8;
            }
            scan_state = SCAN_DIGIT_LOOP;
            break;
        case SCAN_NEED_DIGIT:
        case SCAN_DIGIT_LOOP:
            if (base == 0) {
                base = 10;
            }
            if (!value_max) {
                value_max = ullong_max / base;
            }
            if (isdigit(c)) {
                if ((c -= '0') >= base) {
                    if (scan_state == SCAN_DIGIT_LOOP) {
                        scan_state = SCAN_FINISHED;
                    } else {
                        scan_state = SCAN_FAILURE;
                    }
                    c += '0';
                    break;
                }
            } else if (!isalpha(c) || (toupper(c) - 'A' + 10) >= base) {
                if (scan_state == SCAN_DIGIT_LOOP) {
                    scan_state = SCAN_FINISHED;
                } else {
                    scan_state = SCAN_FAILURE;
                }
                break;
            } else {
                c = toupper(c) - 'A' + 10;
            }
            if (value > value_max) {
                *overflow = 1;
            }
            value *= base;
            if (c > ullong_max - value) {
                *overflow = 1;
            }
            value += c;
            scan_state = SCAN_DIGIT_LOOP;
            c = (count++, read_proc(read_context, 0, __GetAChar));
            break;
        }
    }
    if (!((scan_state) & (SCAN_LEADING_ZERO | SCAN_DIGIT_LOOP | SCAN_FINISHED))) {
        count = value = *chars_scanned = 0;
    } else {
        count--;
        *chars_scanned = count + spaces;
    }
    read_proc(read_context, (c), __UngetAChar);
    return value;
}

unsigned long __strtoul(int base, int max_width, int (*read_proc)(void *, int, int),
                        void *read_context, int *chars_scanned, int *negative, int *overflow) {
    int scan_state = SCAN_START;
    int count = 0;
    int spaces = 0;
    unsigned long value = 0;
    unsigned long value_max = 0;
    int c;
#ifndef __MWERKS__
    c = -1; /* an invalid base leaves the first character unread, and the loop tests it */
#endif
    *negative = *overflow = 0;
    if (base < 0 || base == 1 || base > 36 || max_width < 1) {
        scan_state = SCAN_FAILURE;
    } else {
        c = (count++, read_proc(read_context, 0, __GetAChar));
    }
    if (base != 0) {
        value_max = 0xFFFFFFFFUL / base;
    }
    while (count <= max_width && c != -1 && !((scan_state) & (SCAN_FINISHED | SCAN_FAILURE))) {
        switch (scan_state) {
        case SCAN_START:
            if (isspace(c)) {
                c = (count++, read_proc(read_context, 0, __GetAChar));
                count--;
                spaces++;
                break;
            }
            if (c == '+') {
                c = (count++, read_proc(read_context, 0, __GetAChar));
            } else if (c == '-') {
                c = (count++, read_proc(read_context, 0, __GetAChar));
                *negative = 1;
            }
            scan_state = SCAN_CHECK_FOR_ZERO;
            break;
        case SCAN_CHECK_FOR_ZERO:
            if ((base == 0 || base == 16) && c == '0') {
                scan_state = SCAN_LEADING_ZERO;
                c = (count++, read_proc(read_context, 0, __GetAChar));
                break;
            }
            scan_state = SCAN_NEED_DIGIT;
            break;
        case SCAN_LEADING_ZERO:
            if (c == 'X' || c == 'x') {
                base = 16;
                scan_state = SCAN_NEED_DIGIT;
                c = (count++, read_proc(read_context, 0, __GetAChar));
                break;
            }
            if (base == 0) {
                base = 8;
            }
            scan_state = SCAN_DIGIT_LOOP;
            break;
        case SCAN_NEED_DIGIT:
        case SCAN_DIGIT_LOOP:
            if (base == 0) {
                base = 10;
            }
            if (!value_max) {
                value_max = 0xFFFFFFFFUL / base;
            }
            if (isdigit(c)) {
                if ((c -= '0') >= base) {
                    if (scan_state == SCAN_DIGIT_LOOP) {
                        scan_state = SCAN_FINISHED;
                    } else {
                        scan_state = SCAN_FAILURE;
                    }
                    c += '0';
                    break;
                }
            } else if (!isalpha(c) || (toupper(c) - 'A' + 10) >= base) {
                if (scan_state == SCAN_DIGIT_LOOP) {
                    scan_state = SCAN_FINISHED;
                } else {
                    scan_state = SCAN_FAILURE;
                }
                break;
            } else {
                c = toupper(c) - 'A' + 10;
            }
            if (value > value_max) {
                *overflow = 1;
            }
            value *= base;
            if (c > 0xFFFFFFFFUL - value) {
                *overflow = 1;
            }
            value += c;
            scan_state = SCAN_DIGIT_LOOP;
            c = (count++, read_proc(read_context, 0, __GetAChar));
            break;
        }
    }
    if (!((scan_state) & (SCAN_LEADING_ZERO | SCAN_DIGIT_LOOP | SCAN_FINISHED))) {
        count = value = *chars_scanned = 0;
    } else {
        count--;
        *chars_scanned = count + spaces;
    }
    read_proc(read_context, (c), __UngetAChar);
    return value;
}
