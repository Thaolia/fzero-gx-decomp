#include "types.h"

extern s32 lbl_801A6410;
extern char lbl_80094E48[54];
extern char lbl_80094E80[57];

extern void OSReport(const char *, ...);
#include "dolphin/os/OSArena.h"
extern void *fn_80008EC8(void *arenaStart, void *arenaEnd, int maxHeaps); /* OSInitAlloc */
extern int fn_80008F60(void *start, void *end);                            /* OSCreateHeap */
extern int fn_80008E84(int heap);                                          /* OSSetCurrentHeap */
extern void fn_80008E5C(int heap, void *ptr);                              /* OSFreeToHeap */

extern void *fn_80008E34(int heap, u32 size);                              /* OSAllocFromHeap */

void fn_80079EF0(void *arg);
void *fn_80079FA8(u32 arg0);

void *fn_80079FA8(u32 arg0) {
    s32 status;
    uptr v0;
    struct { uptr value; } v1;
    uptr v2;

    status = lbl_801A6410;
    if (status == -1) {
        OSReport(lbl_80094E48);
        OSReport(lbl_80094E80);
        v0 = (uptr)OSGetArenaLo();
        v1.value = (uptr)OSGetArenaHi();
        v0 = (uptr)fn_80008EC8((void *)v0, (void *)v1.value, 1);
        OSSetArenaLo((void *)v0);
        v2 = v1.value & ~0x1F;
        v0 = (v0 + 0x1F) & ~0x1F;
        fn_80008E84(fn_80008F60((void *)v0, (void *)v2));
        OSSetArenaLo((void *)v2);
    }
    return fn_80008E34(lbl_801A6410, arg0);
}

void fn_80079EF0(void *arg) {
    uptr lo;
    struct { uptr value; } hi;
    uptr masked;

    if (lbl_801A6410 == -1) {
        OSReport(lbl_80094E48);
        OSReport(lbl_80094E80);
        lo = (uptr)OSGetArenaLo();
        hi.value = (uptr)OSGetArenaHi();
        lo = (uptr)fn_80008EC8((void *)lo, (void *)hi.value, 1);
        OSSetArenaLo((void *)lo);
        lo = (lo + 0x1f) & ~(uptr)0x1f;
        masked = hi.value & ~(uptr)0x1f;
        fn_80008E84(fn_80008F60((void *)lo, (void *)masked));
        OSSetArenaLo((void *)masked);
    }
    fn_80008E5C(lbl_801A6410, arg);
}
