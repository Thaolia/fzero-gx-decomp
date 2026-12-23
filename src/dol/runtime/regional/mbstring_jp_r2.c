/* JP (GFZJ01) copy of dol/runtime/mbstring.c: the JP runtime is built at optimisation level 0; only the functions of this address run. */
#include "types.h"

/* --- dol/wcstombs.c --- */
typedef unsigned short wchar_t;

char *strncpy(char *destination, const char *source, unsigned long count);

int unicode_to_UTF8(char *s, wchar_t wchar);

int wctomb(char *s, wchar_t wchar);

size_t wcstombs(char *s, const wchar_t *pwcs, size_t n);

/* --- dol/mbtowc.c --- */
/* --- dol/mbtowc.c --- */
/* --- dol/mbtowc.c --- */

int is_utf8_complete(const char *s, size_t n);

int mbstowcs_one(wchar_t *pwc, const char *s, size_t n);

int mbtowc(wchar_t *pwc, const char *s, size_t n);

/* --- dol/is_utf8_complete.c --- */
int is_utf8_complete(const char *s, size_t n);

int is_utf8_complete(const char *s, size_t n) {
    if (n == 0)
        return -1;
    if (s[0] == 0)
        return 0;
    if ((s[0] & 0x80) == 0)
        return 1;
    if ((s[0] & 0xe0) == 0xc0) {
        if (n >= 2) {
            if ((s[1] & 0x80) == 0x80)
                return 2;
            return -1;
        }
        return -2;
    } else if ((s[0] & 0xf0) == 0xe0) {
        if (n >= 3) {
            if ((s[1] & 0x80) == 0x80) {
                if ((s[2] & 0x80) == 0x80)
                    return 3;
            }
            return -1;
        } else if ((n == 2 && (s[1] & 0x80) == 0x80) || n == 1) {
            return -2;
        }
        return -1;
    }
    return -1;
}
