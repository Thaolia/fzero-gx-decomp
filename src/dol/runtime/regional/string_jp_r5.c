/* JP (GFZJ01) string functions. The JP runtime is built at optimisation level 0, so the source shape shows in the code. */
#include "types.h"
#include "fzgx_endian.h"

int strcmp(const char *s1, const char *s2) {
    const u8 *p1 = (const u8 *)s1;
    const u8 *p2 = (const u8 *)s2;
    u32 c1 = *p1;
    u32 c2 = *p2;
    u32 align;

    if (c1 - c2) {
        return c1 - c2;
    }
    if (((uptr)p2 & 3) == (align = (uptr)p1 & 3)) {
        u32 t;
        u32 k2;
        u32 k1;

        if (align) {
            if (c1 == 0) {
                return 0;
            }
            for (align = 3 - align; align; align--) {
                c1 = *++p1;
                c2 = *++p2;
                if (c1 - c2) {
                    return c1 - c2;
                }
                if (c1 == 0) {
                    return 0;
                }
            }
            p1++;
            p2++;
        }
        k1 = 0xFEFEFEFF;
        c1 = FZGX_BE32_LOAD(p1); /* big-endian words: the ordering after the loop is the byte order */
        k2 = 0x80808080; /* fzgx-allow: A1 zero-byte mask of the word loop, not an address */
        c2 = FZGX_BE32_LOAD(p2);
        t = c1 + k1;
        if (!(t & k2)) {
            while (c1 == c2) {
                c1 = FZGX_BE32_LOAD(p1 += 4);
                c2 = FZGX_BE32_LOAD(p2 += 4);
                t = c1 + k1;
                if (t & k2) {
                    goto bytes; /* a zero or different byte in this word: finish byte by byte */
                }
            }
            if (c1 > c2) {
                return 1;
            }
            return -1;
        }
    bytes:
        c1 = *p1;
        c2 = *p2;
        if (c1 - c2) {
            return c1 - c2;
        }
    }
    if (c1 == 0) {
        return 0;
    }
    do {
        c1 = *++p1;
        c2 = *++p2;
        if (c1 - c2) {
            return c1 - c2;
        }
    } while (c1 != 0);
    return 0;
}

char *strncat(char *dst, const char *src, size_t n) {
    u8 *p = (u8 *)dst - 1;
    const u8 *q = (const u8 *)src - 1;

    while (*++p != 0) {
    }
    p--;
    n++;
    while (--n != 0) {
        if ((*++p = *++q) == 0) {
            p--;
            break;
        }
    }
    *++p = 0;
    return dst;
}
