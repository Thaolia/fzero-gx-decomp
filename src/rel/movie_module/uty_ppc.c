#include "types.h"
#ifndef __MWERKS__
#include "gqr.h"
#endif

extern void *fn_12_3310C(const void *, u32);
extern int fn_12_32EAC(void *, s32 *);
extern void fn_12_330E0(void *);
extern int fn_12_321E8(void *, s32 *);

/* fzgx:begin fn_12_33664 */
/* Original assembly (CodeWarrior asm function): restores GQR2..GQR7 from words 2..7 of the caller's array (fn_12_33698 saved them). */
#ifdef __MWERKS__
asm void fn_12_33664(u32 saved[8]) {
    nofralloc
    lwz r0, 0x8(r3)
    lwz r4, 0xc(r3)
    lwz r5, 0x10(r3)
    lwz r6, 0x14(r3)
    lwz r7, 0x18(r3)
    lwz r3, 0x1c(r3)
    mtspr GQR2, r0
    mtspr GQR3, r4
    mtspr GQR4, r5
    mtspr GQR5, r6
    mtspr GQR6, r7
    mtspr GQR7, r3
    blr
}
#else
void fn_12_33664(u32 saved[8]) {
    int n;

    for (n = 2; n <= 7; n++) {
        fzgx_platform_set_gqr(n, saved[n]);
    }
}
#endif
/* fzgx:end fn_12_33664 */

/* fzgx:begin fn_12_33698 */
/* Original assembly (CodeWarrior asm function): saves GQR2..GQR7 into words 2..7 of the caller's array. */
#ifdef __MWERKS__
asm void fn_12_33698(u32 saved[8]) {
    nofralloc
    mfspr r0, GQR2
    mfspr r4, GQR3
    mfspr r5, GQR4
    mfspr r6, GQR5
    mfspr r7, GQR6
    mfspr r8, GQR7
    stw r0, 0x8(r3)
    stw r4, 0xc(r3)
    stw r5, 0x10(r3)
    stw r6, 0x14(r3)
    stw r7, 0x18(r3)
    stw r8, 0x1c(r3)
    blr
}
#else
void fn_12_33698(u32 saved[8]) {
    int n;

    for (n = 2; n <= 7; n++) {
        saved[n] = fzgx_platform_get_gqr(n);
    }
}
#endif
/* fzgx:end fn_12_33698 */

/* fzgx:begin fn_12_336CC */
void fn_12_336CC(const void *data, u32 size, void *out) {
    s32 value;
    s32 result;
    void *movie;
    s32 output;
    int i;

    *(s32 *)((u8 *)out + 0x1c) = -1;
    if (size < 0x800 || data == 0) {
        return;
    }
    for (i = 2; i <= 3; i++) {
        movie = fn_12_3310C((const u8 *)data + (i - 1) * 0x800,
                            size - (i - 1) * 0x800);
        if (movie == 0) {
            continue;
        }
        if (fn_12_32EAC(movie, &value) == 0 || value == 0) {
            fn_12_330E0(movie);
            continue;
        }
        if (fn_12_321E8(movie, &result) == 0) {
            output = -1;
        } else {
            output = result;
        }
        *(s32 *)((u8 *)out + 0x1c) = output;
        fn_12_330E0(movie);
        return;
    }
}
/* fzgx:end fn_12_336CC */
