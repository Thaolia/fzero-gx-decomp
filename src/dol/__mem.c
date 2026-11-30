#include "types.h"

void __fill_mem(void *dst, int value, size_t size);

__declspec(section ".init") void *memset(void *dest, int value, size_t size) {
    __fill_mem(dest, value, size);
    return dest;
}

#ifdef __MWERKS__
#define cpd ((unsigned char *)dst)
#define lpd ((unsigned long *)dst)
#define deref_auto_inc(p) *++(p)

__declspec(section ".init") void __fill_mem(void *dst, int val, size_t n) {
    unsigned long v = (unsigned char)val;
    unsigned long i;

    cpd = ((unsigned char *)dst) - 1;

    if (n >= 32) {
        i = (~(uptr)dst) & 3;

        if (i) {
            n -= i;

            do {
                deref_auto_inc(cpd) = v;
            } while (--i);
        }

        if (v) {
            v |= v << 24 | v << 16 | v << 8;
        }

        lpd = ((unsigned long *)(cpd + 1)) - 1;

        i = n >> 5;

        if (i) {
            do {
                deref_auto_inc(lpd) = v;
                deref_auto_inc(lpd) = v;
                deref_auto_inc(lpd) = v;
                deref_auto_inc(lpd) = v;
                deref_auto_inc(lpd) = v;
                deref_auto_inc(lpd) = v;
                deref_auto_inc(lpd) = v;
                deref_auto_inc(lpd) = v;
            } while (--i);
        }

        i = (n & 31) >> 2;

        if (i) {
            do {
                deref_auto_inc(lpd) = v;
            } while (--i);
        }

        cpd = ((unsigned char *)(lpd + 1)) - 1;

        n &= 3;
    }

    if (n) {
        do {
            deref_auto_inc(cpd) = v;
        } while (--n);
    }
}

#undef deref_auto_inc
#undef lpd
#undef cpd
#else
/* The original stores through lvalue casts and assumes a 32-bit unsigned long. */
__declspec(section ".init") void __fill_mem(void *dst, int val, size_t n) {
    unsigned char *p = (unsigned char *)dst;

    while (n != 0) {
        *p++ = (unsigned char)val;
        n--;
    }
}
#endif

__declspec(section ".init") void *memcpy(void *dest, const void *src, size_t n) {
    const u8 *s;
    u8 *d;

    d = (u8 *)dest;
    s = (const u8 *)src;
    if (s >= d) {
        s--;
        d--;
        n++;
        while (--n != 0) {
            *++d = *++s;
        }
    } else {
        s += n;
        d += n;
        n++;
        while (--n != 0) {
            *--d = *--s;
        }
    }
    return dest;
}
