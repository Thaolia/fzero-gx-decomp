#include "dol/trk_memory.h"

__declspec(section ".init") void *fn_80003590(void *dst, int value, size_t size) {
    TRK_fill_mem(dst, value, size);
    return dst;
}

__declspec(section ".init") void *fn_800035C0(void *dest, const void *src, size_t n) {
    const u8 *s = src;
    u8 *d = dest;

    s--;
    d--;
    n++;
    while (--n != 0) {
        *++d = *++s;
    }
    return dest;
}

/* The original casts dst as an lvalue (a CodeWarrior extension); other compilers need a
 * union, which MWCC allocates differently, so it is kept for MWCC only. */
#ifdef __MWERKS__
void TRK_fill_mem(void *dst, int val, size_t n) {
    u32 v, i, j;
    v = (u8)val;
    ((u8 *)dst) = ((u8 *)dst) - 1;
    if (n >= 32) {
        i = (~(uptr)dst) & 3;
        if (i) {
            n -= i;
            do {
                *++(((u8 *)dst)) = v;
            } while (--i);
        }
        if (v)
            v |= v << 24 | v << 16 | v << 8;
        ((u32 *)dst) = ((u32 *)(((u8 *)dst) + 4)) - 1;
        ((u32 *)dst) = ((u32 *)(((u8 *)dst) + 1)) - 1;
        i = n / 32;
        if (i) {
            do {
                for (j = 0; j < 8; j++)
                    *++((u32 *)dst) = v;
            } while (--i);
        }
        i = (n / 4) % 8;
        if (i) {
            do {
                *++((u32 *)dst) = v;
            } while (--i);
        }
        ((u8 *)dst) = ((u8 *)(((u32 *)dst) + 1)) - 1;
        n %= 4;
    }
    if (n)
        do {
            *++((u8 *)dst) = v;
        } while (--n);
}
#else
void TRK_fill_mem(void *dest, int val, size_t n) {
    union {
        u8 *b;
        u32 *w;
    } dst;
    u32 v, j;
    size_t i;
    v = (u8)val;
    dst.b = dest;
    dst.b = dst.b - 1;
    if (n >= 32) {
        i = (~(uptr)dst.b) & 3;
        if (i) {
            n -= i;
            do {
                *++dst.b = v;
            } while (--i);
        }
        if (v)
            v |= v << 24 | v << 16 | v << 8;
        dst.w = ((u32 *)(dst.b + 4)) - 1;
        dst.w = ((u32 *)(dst.b + 1)) - 1;
        i = n / 32;
        if (i) {
            do {
                for (j = 0; j < 8; j++)
                    *++dst.w = v;
            } while (--i);
        }
        i = (n / 4) % 8;
        if (i) {
            do {
                *++dst.w = v;
            } while (--i);
        }
        dst.b = ((u8 *)(dst.w + 1)) - 1;
        n %= 4;
    }
    if (n)
        do {
            *++dst.b = v;
        } while (--n);
}
#endif
