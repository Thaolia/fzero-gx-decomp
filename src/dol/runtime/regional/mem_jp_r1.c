/* JP (GFZJ01) memory functions. The JP runtime is built at optimisation level 0, so the source shape shows in the code. */
#include "types.h"

extern void __copy_longs_unaligned(void *destination, const void *source, size_t count);
extern void __copy_longs_rev_unaligned(void *destination, const void *source, size_t count);
extern void __copy_longs_aligned(void *destination, const void *source, size_t count);
extern void __copy_longs_rev_aligned(void *destination, const void *source, size_t count);

int memcmp(const void *s1, const void *s2, size_t n) {
    const u8 *p1;
    const u8 *p2;

#ifndef __MWERKS__
    /* host only: retail reads low memory through a NULL operand (a record base that is not registered, fn_1_12F10C(0)); here a NULL
     * operand compares unequal to a live one */
    if ((s1 == 0 || s2 == 0) && n != 0) {
        return s1 == s2 ? 0 : (s1 == 0 ? -1 : 1);
    }
#endif
    for (p1 = (const u8 *)s1 - 1, p2 = (const u8 *)s2 - 1, n++; --n != 0;) {
        if (*++p1 != *++p2) {
            return *p1 < *p2 ? -1 : 1;
        }
    }
    return 0;
}

void *__memrchr(const void *s, int c, size_t n) {
    const u8 *p;
    u32 chr = c & 0xFF;

    for (p = (const u8 *)s + n, n++; --n != 0;) {
        if (*--p == chr) {
            return (void *)p;
        }
    }
    return 0;
}

void *memchr(const void *s, int c, size_t n) {
    const u8 *p;
    u32 chr = c & 0xFF;

    for (p = (const u8 *)s - 1, n++; --n != 0;) {
        if (*++p == chr) {
            return (void *)p;
        }
    }
    return 0;
}

void *memmove(void *destination, const void *source, size_t count) {
    const u8 *s;
    u8 *d;
    int reverse = (uptr)source < (uptr)destination;

    if (count >= 32) {
        if (((uptr)destination ^ (uptr)source) & 3) {
            if (!reverse) {
                __copy_longs_unaligned(destination, source, count);
            } else {
                __copy_longs_rev_unaligned(destination, source, count);
            }
        } else if (!reverse) {
            __copy_longs_aligned(destination, source, count);
        } else {
            __copy_longs_rev_aligned(destination, source, count);
        }
        return destination;
    }
    if (!reverse) {
        for (s = (const u8 *)source - 1, d = (u8 *)destination - 1, count++; --count != 0;) {
            *++d = *++s;
        }
    } else {
        for (s = (const u8 *)source + count, d = (u8 *)destination + count, count++; --count != 0;) {
            *--d = *--s;
        }
    }
    return destination;
}
