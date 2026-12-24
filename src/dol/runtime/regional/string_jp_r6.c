/* JP (GFZJ01) string functions. The JP runtime is built at optimisation level 0, so the source shape shows in the code. */
#include "types.h"

char *strncpy(char *dst, const char *src, size_t n) {
    u8 zero = 0; /* unused: the retail code still stores it (level 0) */
    u8 *p = (u8 *)dst - 1;
    const u8 *q = (const u8 *)src - 1;

    n++;
    while (--n != 0) {
        if ((*++p = *++q) == 0) {
            while (--n != 0) {
                *++p = 0;
            }
            break;
        }
    }
    return dst;
}

char *strcpy(char *dst, const char *src) {
    const u8 *q = (const u8 *)src;
    u8 *p = (u8 *)dst;
    u32 align;
    u32 w;
    u32 t;
    u32 k2;
    u32 k1;

    if (((uptr)dst & 3) == (align = (uptr)src & 3)) {
        if (align) {
            if ((*p = *q) == 0) {
                return dst;
            }
            for (align = 3 - align; align; align--) {
                if ((*++p = *++q) == 0) {
                    return dst;
                }
            }
            p++;
            q++;
        }
        k1 = 0xFEFEFEFF;
        w = *(const u32 *)q;
        k2 = 0x80808080; /* fzgx-allow: A1 zero-byte mask of the word loop, not an address */
        t = w + k1;
        t &= k2;
        if (!t) {
            p -= 4;
            do {
                *(u32 *)(p += 4) = w;
                w = *(const u32 *)(q += 4);
                t = w + k1;
                t &= k2;
            } while (!t);
            p += 4;
        }
    }
    if ((*p = *q) == 0) {
        return dst;
    }
    while ((*++p = *++q) != 0) {
    }
    return dst;
}
