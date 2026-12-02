#include "types.h"

#include "dolphin/thp/thp_dec.h"

#pragma opt_propagation off
#pragma peephole off
u32 fn_8003D42C(JpegDec *arg0) {
    u32 v0;
    u32 v1_2;
    uptr v1;
    uptr v2;
    if ((s32)arg0->unk_414 == 33) {
        v1 = (uptr)arg0->ptr;
        {
            u32 state = 26;
            v0 = *(u8 *)v1;
            arg0->unk_414 = state;
        }
        if (v0 != 255) {
            v2 = v1 + 1;
            arg0->unk_410 = v0;
            v0 = (v0 >> 7) & 1;
            arg0->ptr = (u8 *)v2;
        } else {
            /* Resume marker scanning at its shared test. */
            goto test;
retry:
            v1--;
test:
            if (*(u8 *)(v1 + 1) != 0) {
                v0 = *(u8 *)(v1 + 2);
                v1 += 3;
                if (v0 == 255) {
                    /* Skip another marker triple. */
                    goto retry;
                }
                arg0->unk_410 = v0;
                v0 = (v0 >> 7) & 1;
                arg0->ptr = (u8 *)v1;
            } else {
                v1 += 2;
                arg0->unk_410 = v0;
                v0 = (v0 >> 7) & 1;
                arg0->ptr = (u8 *)v1;
            }
        }
    } else {
        v1_2 = arg0->unk_414;
        v0 = arg0->unk_410;
        arg0->unk_414 = v1_2 + 1;
        v0 = __rlwnm(v0, v1_2, 31, 31);
    }
    return v0;
}
#pragma peephole reset

