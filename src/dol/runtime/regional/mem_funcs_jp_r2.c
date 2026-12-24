/* JP (GFZJ01) aligned word copies. The JP runtime is built at optimisation level 0, so the source shape shows in the code: the
 * pointers are integers that are stepped and cast at each access. */
#include "types.h"

void __copy_longs_rev_aligned(uptr d, uptr s, size_t n) {
    u32 i;

    d += n;
    s += n;
    i = d & 3;
    if (i) {
        n -= i;
        do {
            *(u8 *)--d = *(u8 *)--s;
        } while (--i);
    }
    i = n >> 5;
    if (i) {
        do {
            *(u32 *)(d - 4) = *(u32 *)(s - 4);
            *(u32 *)(d - 8) = *(u32 *)(s - 8);
            *(u32 *)(d - 12) = *(u32 *)(s - 12);
            *(u32 *)(d - 16) = *(u32 *)(s - 16);
            *(u32 *)(d - 20) = *(u32 *)(s - 20);
            *(u32 *)(d - 24) = *(u32 *)(s - 24);
            *(u32 *)(d - 28) = *(u32 *)(s - 28);
            *(u32 *)(d -= 32) = *(u32 *)(s -= 32);
        } while (--i);
    }
    i = (n >> 2) & 7;
    if (i) {
        do {
            *(u32 *)(d -= 4) = *(u32 *)(s -= 4);
        } while (--i);
    }
    n &= 3;
    if (n) {
        do {
            *(u8 *)--d = *(u8 *)--s;
        } while (--n);
    }
}

void __copy_longs_aligned(uptr d, uptr s, size_t n) {
    u32 i;

    i = -d & 3;
    s--;
    d--;
    if (i) {
        n -= i;
        do {
            *(u8 *)++d = *(u8 *)++s;
        } while (--i);
    }
    i = n >> 5;
    s -= 3;
    d -= 3;
    if (i) {
        do {
            *(u32 *)(d + 4) = *(u32 *)(s + 4);
            *(u32 *)(d + 8) = *(u32 *)(s + 8);
            *(u32 *)(d + 12) = *(u32 *)(s + 12);
            *(u32 *)(d + 16) = *(u32 *)(s + 16);
            *(u32 *)(d + 20) = *(u32 *)(s + 20);
            *(u32 *)(d + 24) = *(u32 *)(s + 24);
            *(u32 *)(d + 28) = *(u32 *)(s + 28);
            *(u32 *)(d += 32) = *(u32 *)(s += 32);
        } while (--i);
    }
    i = (n >> 2) & 7;
    if (i) {
        do {
            *(u32 *)(d += 4) = *(u32 *)(s += 4);
        } while (--i);
    }
    n &= 3;
    s += 3;
    d += 3;
    if (n) {
        do {
            *(u8 *)++d = *(u8 *)++s;
        } while (--n);
    }
}
