#include "types.h"

extern void __copy_longs_unaligned(void *destination, const void *source, size_t count);

extern void __copy_longs_rev_unaligned(void *destination, const void *source, size_t count);

extern void __copy_longs_aligned(void *destination, const void *source, size_t count);

extern void __copy_longs_rev_aligned(void *destination, const void *source, size_t count);

s32 memcmp(uptr arg0, uptr arg1, u32 arg2);
void *__memrchr(uptr arg0, u32 arg1, u32 arg2);
void *memchr(uptr arg0, u32 arg1, u32 arg2);
void *memmove(void *destination, const void *source, size_t count);

void *memmove(void *destination, const void *source, size_t count) {
    unsigned char *source_byte;
    unsigned char *destination_byte;
    int reverse = (uptr)source < (uptr)destination;
    if (count >= 32) {
        if (((uptr)destination ^ (uptr)source) & 3) {
            if (!reverse)
                __copy_longs_unaligned(destination, source, count);
            else
                __copy_longs_rev_unaligned(destination, source, count);
        } else if (!reverse) {
            __copy_longs_aligned(destination, source, count);
        } else {
            __copy_longs_rev_aligned(destination, source, count);
        }
        return destination;
    }
    if (!reverse) {
        source_byte = (unsigned char *)source - 1;
        destination_byte = (unsigned char *)destination - 1;
        ++count;
        while (--count > 0)
            *++destination_byte = *++source_byte;
    } else {
        source_byte = (unsigned char *)source + count;
        destination_byte = (unsigned char *)destination + count;
        ++count;
        while (--count > 0)
            *--destination_byte = *--source_byte;
    }
    return destination;
}

void *memchr(uptr arg0, u32 arg1, u32 arg2) {
    u32 unk_1;
    u32 unk_2;
    u32 v2;
    arg1 &= 0xff;
    arg0 -= 1;
    arg2 += 1;
    while (((arg2) -= 1) != 0) {
        arg0 = (uptr)((u8 *)arg0 + 1);
        if (*(u8 *)arg0 == arg1) {
            return (void *)arg0;
        }
    }
    return 0;
}

void *__memrchr(uptr arg0, u32 arg1, u32 arg2) {
    u32 v1;

    arg1 = (u8)arg1;
    arg0 += arg2;
    arg2++;
    while (--arg2 != 0) {
        arg0--;
        if (*(u8 *)arg0 == arg1) {
            return (void *)arg0;
        }
    }
    return 0;
}

s32 memcmp(uptr arg0, uptr arg1, u32 arg2) {
    u8 *v0;
    u8 *v1;
    u32 v2;

#ifndef __MWERKS__
    /* host only: retail reads low memory through a NULL operand (a record base that is not registered, fn_1_12F10C(0)); here a NULL
     * operand compares unequal to a live one */
    if ((arg0 == 0 || arg1 == 0) && arg2 != 0) {
        return arg0 == arg1 ? 0 : (arg0 == 0 ? -1 : 1);
    }
#endif
    v0 = (u8 *)arg0 - 1;
    v1 = (u8 *)arg1 - 1;
    v2 = arg2 + 1;
    /* Loop enters at the bottom test in the retail control flow. */
    goto test;
loop:
    if (*++v0 != *++v1) {
        if (*v0 < *v1) {
            return -1;
        }
        return 1;
    }
test:
    if (--v2 != 0) {
        /* Loop back to the body after the retail bottom-test branch. */
        goto loop;
    }
    return 0;
}
