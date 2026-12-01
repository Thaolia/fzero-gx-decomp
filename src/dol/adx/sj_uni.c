#include "types.h"

struct SjUniCounter {
    u32 unk_0;
};

extern struct SjUniCounter lbl_8018F2A8[];
extern u32 lbl_8018F2AC[];
extern void *memset(void *dest, int value, size_t n);

void fn_8005870C(void) {
    struct SjUniCounter *p;

    p = (struct SjUniCounter *)&lbl_8018F2A8;
    if (--p->unk_0 == 0) {
        memset(lbl_8018F2AC, 0, 3072);
    }
}

void fn_80058754(void) {
    if ((s32)lbl_8018F2A8[0].unk_0 == 0) {
        memset(lbl_8018F2AC, 0, 3072);
    }
    lbl_8018F2A8[0].unk_0++;
}
