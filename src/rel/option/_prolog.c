#include "types.h"

/* fzgx:begin fn_4_0 noprologue */
#include "types.h"
#include "game/pad.h"

/* A pad state (0x14 bytes); lbl_1_bss_9F8 holds one per port. */
#ifndef FZGX_TYPEDEF_PadInput
#define FZGX_TYPEDEF_PadInput
typedef struct {
    u16 unk_0;
    u16 unk_2;
    u8 pad_4[0x4];
    u16 trig;    /* 0x08: buttons newly pressed */
    u8 pad_A[0x6];
    u16 rep;     /* 0x10: buttons with auto-repeat */
    u16 unk_12;  /* 0x12: stick directions with auto-repeat */
} PadInput;
#endif

extern PadInput lbl_1_bss_9F8[4];

extern void fn_1_A2D84(u32);

s32 fn_4_0(u32 out0, u32 a, u32 b, s32 index, u32 select)
{
    u32 x, y;
    s32 n;
    u32 res, mid;

    n = 0;
    res = out0;
    if (index == -1) {
        if (select == 0) {
            x = PAD_BIT(lbl_1_bss_9F8[0].rep, 3) || PAD_BIT(lbl_1_bss_9F8[0].unk_12, 3);
            y = PAD_BIT(lbl_1_bss_9F8[0].rep, 2) || PAD_BIT(lbl_1_bss_9F8[0].unk_12, 2);
        } else {
            x = PAD_BIT(lbl_1_bss_9F8[0].rep, 0) || PAD_BIT(lbl_1_bss_9F8[0].unk_12, 0);
            y = PAD_BIT(lbl_1_bss_9F8[0].rep, 1) || PAD_BIT(lbl_1_bss_9F8[0].unk_12, 1);
        }
    } else {
        if (select == 0) {
            x = PAD_BIT(lbl_1_bss_9F8[index].rep, 3) || PAD_BIT(lbl_1_bss_9F8[index].unk_12, 3);
            y = PAD_BIT(lbl_1_bss_9F8[index].rep, 2) || PAD_BIT(lbl_1_bss_9F8[index].unk_12, 2);
        } else {
            x = PAD_BIT(lbl_1_bss_9F8[index].rep, 0) || PAD_BIT(lbl_1_bss_9F8[index].unk_12, 0);
            y = PAD_BIT(lbl_1_bss_9F8[index].rep, 1) || PAD_BIT(lbl_1_bss_9F8[index].unk_12, 1);
        }
    }
    if (x) n = -1;
    if (y) n++;
    if ((b - a) == 1) {
        if (n == -1) res = a;
        else if (n == 1) res = b;
    } else {
        mid = out0 + n;
        if ((s32)mid < (s32)a) res = b;
        else if (mid > b) res = a;
        else res = mid;
    }
    if (out0 != res) fn_1_A2D84(0xA9010000);
    return res;
}
/* fzgx:end fn_4_0 */
