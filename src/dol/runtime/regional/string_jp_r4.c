/* JP (GFZJ01) string functions. The JP runtime is built at optimisation level 0, so the source shape shows in the code. */
#include "types.h"

extern char *lbl_801A6640;
extern char *lbl_801A6644;

char *strstr(const char *str, const char *needle) {
    const u8 *p = (const u8 *)str - 1;
    const u8 *n = (const u8 *)needle - 1;
    u32 first;
    u32 c1;

    if (needle == 0 || (first = *++n) == 0) {
        return (char *)str;
    }
    while ((c1 = *++p) != 0) {
        if (c1 == first) {
            const u8 *s = p - 1;
            const u8 *t = n - 1;
            u32 c2;

            while ((c1 = *++s) == (c2 = *++t) && c1 != 0) {
            }
            if (c2 == 0) {
                return (char *)p;
            }
        }
    }
    return 0;
}

char *strtok(char *string, const char *delimiters) {
    u8 map[32] = { 0 };
    const u8 *p;
    char *token;
    int c;

    if (string != 0) {
        lbl_801A6644 = string;
    }
    p = (const u8 *)delimiters - 1;
    while ((c = *++p) != 0) {
        map[(u8)c >> 3] |= 1 << (c & 7);
    }
    p = (const u8 *)lbl_801A6644 - 1;
    while ((c = *++p) != 0) {
        if ((map[(u8)c >> 3] & (1 << (c & 7))) == 0) {
            break;
        }
    }
    if (c == 0) {
        lbl_801A6644 = lbl_801A6640;
        return 0;
    }
    token = (char *)p;
    while ((c = *++p) != 0) {
        if ((map[(u8)c >> 3] & (1 << (c & 7))) != 0) {
            break;
        }
    }
    if (c == 0) {
        lbl_801A6644 = lbl_801A6640;
    } else {
        lbl_801A6644 = (char *)p + 1;
        *(u8 *)p = 0;
    }
    return token;
}

char *strrchr(const char *str, int c) {
    const u8 *p = (const u8 *)str - 1;
    u32 chr = c & 0xFF;
    const u8 *q = 0;
    u32 ch;

    while ((ch = *++p) != 0) {
        if (ch == chr) {
            q = p;
        }
    }
    if (q != 0) {
        return (char *)q;
    }
    return chr ? 0 : (char *)p;
}

char *strchr(const char *str, int c) {
    const u8 *p = (const u8 *)str - 1;
    u32 chr = (u8)c;
    u32 ch;

    while ((ch = *++p) != 0) {
        if (ch == chr) {
            return (char *)p;
        }
    }
    return chr ? 0 : (char *)p;
}
