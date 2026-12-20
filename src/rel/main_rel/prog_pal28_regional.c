/* PAL (GFZP01) code-only regional fragments of rel/main_rel/prog.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
#include "dolphin/hw_regs.h"
#include "dolphin/os/OSTime.h"
#include "dol/gx_tables.h"
#include "rel/main_rel/game_mode.h"
/* The progressive scan prompt. */
typedef struct {
    u32 enabled;
    s8 state;
    u8 progressive;
    s16 timer;
} ProgScan; /* A controller state (0x14 bytes). */
typedef struct {
    u16 button;
    u16 unk_2;
    u8 pad_4[0x4];
    u16 down;
    u16 unk_A;
    u8 pad_C[0x8];
} ProgPad;
typedef struct {
    u32 unk_0;
    uptr unk_4;
    uptr unk_8;
} ProgDisplay;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} ProgColor;
extern GXRenderModeObj *lbl_801A6CF4;
extern GXRenderModeObj lbl_8012B030;
extern GXRenderModeObj lbl_8012AFB8;
extern GXRenderModeObj lbl_8012B0A8;
extern GXRenderModeObj lbl_8012B06C;
extern GXRenderModeObj lbl_8019E150;
extern ProgDisplay *lbl_801A6D30;
extern u8 lbl_801A66B0[];
extern s32 lbl_801A66B4;
extern ProgPad lbl_1_bss_9F8[4];
#ifdef __MWERKS__
extern s16 lbl_1_bss_962;
#endif
extern ProgPad lbl_1_bss_D58;
#include "game/pad.h"
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern s32 OSGetResetCode(void);
extern u32 OSGetProgressiveMode(void);
extern void OSSetProgressiveMode(s32 mode);
extern u32 VIGetDTVStatus(void);
extern u32 VIGetTvFormat(void);
extern void VIConfigure(GXRenderModeObj *rmode);
extern void VIWaitForRetrace(void);
extern void VIFlush(void);
extern void GXAdjustForOverscan(GXRenderModeObj *rmIn, GXRenderModeObj *rmOut, u16 hor, u16 ver);
extern void fn_80034ECC(u8 aa, u8 *pattern, u8 vf, u8 *filter);
extern void fn_80035110(void *buf, u8 flag);
extern void fn_80038EEC(f32 x, f32 y, f32 w, f32 h, f32 nearZ, f32 farZ);
extern void fn_8006CE1C(f32 value);
extern void fn_80070620(s32 value);
extern void fn_80074188(u32 x, u32 y, u32 w, u32 h);
extern void fn_8007423C(u32 x, u32 y, u32 w, u32 h);
extern void fn_800743C4(s32 w, u32 h);
extern void fn_1_3308(void);
extern void fn_1_4A00(s32 enabled, u8 mode, void *value);
extern s32 fn_1_4C10(void);
extern void fn_1_49410(void);
extern void fn_1_494DC(s16 size);
extern void fn_1_4954C(f32 value);
extern void fn_1_495B0(u32 flags);
extern void fn_1_495C8(u8 value);
extern void fn_1_4965C(u8 value);
extern void fn_1_496FC(f32 x, f32 y);
extern void fn_1_4A0D8(const char *text);
extern void fn_1_4AF10(const char *text);
extern void fn_1_549F4(void *mtx, void *pos, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
extern void fn_1_54DCC(u8 *buf);
extern void fn_1_A9868(void);
extern void fn_1_AA538(void);
extern f32 fn_1_A6FE8(void);
extern void fn_1_A7024(f32 fovy, f32 aspect, f32 near, f32 far);
extern void fn_1_A714C(f32 *fovy, f32 *aspect, f32 *near, f32 *far);
void fn_1_A5F44(void);
s32 fn_1_A6480(void);
void fn_1_A6870(u32 *mode);
extern u32 lbl_1_bss_6F5F0;
extern uptr lbl_1_bss_6F5F4;
extern s32 lbl_1_bss_6F600;
extern ProgScan lbl_1_bss_6F5F8;
extern ProgScan *lbl_1_data_341B8;

u16 fn_1_A5D88(void);
u16 fn_1_A5D9C(void);
u16 fn_1_A5DB0(void);
s8 fn_1_A5DC4(void);
void fn_1_A5DEC(void);
void fn_1_A5EFC(void);

s32 fn_1_A6480(void);
s32 fn_1_A66FC(uptr value);
void fn_1_A67E8(void);
void fn_1_A6840(u32 value);
void fn_1_A6870(u32 *mode);

u32 *fn_1_A6F10(void);
u32 fn_1_A6F1C(void);
s32 fn_1_A6F2C(void);
s32 fn_1_A6F6C(void);
void fn_1_A6FA0(void);

/* fzgx:begin fn_1_A5D88 */
u16 fn_1_A5D88(void) {
    return lbl_801A6CF4->fbWidth;
}
/* fzgx:end fn_1_A5D88 */

/* fzgx:begin fn_1_A5D9C */
u16 fn_1_A5D9C(void) {
    return lbl_801A6CF4->efbHeight;
}
#ifndef __MWERKS__
/* Host definition of the function that follows (retail: PAL's own asm, which returns this constant; USA returns the xfbHeight of the
 * current render mode, so the USA body answers another height). */
u16 fn_1_A5DB0(void) {
    return 448;
}
#endif
/* fzgx:end fn_1_A5D9C */

/* fzgx:begin fn_1_A5DC4 */
s8 fn_1_A5DC4(void) {
    if ((s32)lbl_1_bss_6F5F0 == 1 || (s32)lbl_1_bss_6F5F0 == 2) {
        return 1;
    }
    return 0;
}
/* fzgx:end fn_1_A5DC4 */

/* fzgx:begin fn_1_A5DEC */
void fn_1_A5DEC(void) {
    u32 ticks;
    u32 start;

    if (VIGetDTVStatus() != 0) {
        fn_1_3308();
        start = OSGetTick();
        do {
            ticks = (OS_BUS_CLOCK >> 2) / 1000;
        } while (((OSGetTick() / ticks) - (start / ticks)) < 500);
        fn_1_3308();
        if (PAD_BIT(lbl_1_bss_9F8[0].button, 9) || PAD_BIT(lbl_1_bss_9F8[1].button, 9) ||
            PAD_BIT(lbl_1_bss_9F8[2].button, 9) || PAD_BIT(lbl_1_bss_9F8[3].button, 9) ||
            OSGetProgressiveMode() != 0) {
            lbl_1_data_341B8->enabled = 1;
            return;
        }
        lbl_1_data_341B8->enabled = 0;
        return;
    }
    lbl_1_data_341B8->enabled = 0;
}
/* fzgx:end fn_1_A5DEC */

/* fzgx:begin fn_1_A67E8 */
void fn_1_A67E8(void) {
    s32 mode;
    s32 next;

    next = lbl_1_bss_6F5F0 + 1;
    if (next > 3) {
        mode = 0;
    } else {
        mode = 3;
        if (next >= 0) {
            mode = next;
        }
    }
    lbl_1_bss_6F5F0 = mode;
    fn_1_A6870(&lbl_1_bss_6F5F0);
}
/* fzgx:end fn_1_A67E8 */

/* fzgx:begin fn_1_A6840 */
void fn_1_A6840(u32 value) {
    u32 *value_ptr;

    value_ptr = &lbl_1_bss_6F5F0;
    *value_ptr = value & 0xff;
    fn_1_A6870(value_ptr);
}
/* fzgx:end fn_1_A6840 */

/* fzgx:begin fn_1_A6F10 */
u32 *fn_1_A6F10(void) {
    return &lbl_1_bss_6F5F0;
}
/* fzgx:end fn_1_A6F10 */

/* fzgx:begin fn_1_A6F1C */
u32 fn_1_A6F1C(void) {
    return lbl_1_bss_6F5F0;
}
/* fzgx:end fn_1_A6F1C */

/* fzgx:begin fn_1_A6F2C */
s32 fn_1_A6F2C(void) {
    s32 result = 0;
    s8 state;

    if (lbl_1_bss_962 == 0x99) {
        state = lbl_1_data_341B8->state;
        if (state == 0 || state == 5) {
            result = 1;
        }
    }

    return result;
}
/* fzgx:end fn_1_A6F2C */

/* fzgx:begin fn_1_A6F6C */
s32 fn_1_A6F6C(void) {
    s32 result = 0;

    if (lbl_1_bss_962 == 0x99) {
        if (lbl_1_data_341B8->state == 5) {
            result = 1;
        }
    }

    return result;
}
/* fzgx:end fn_1_A6F6C */

/* fzgx:begin fn_1_A6FA0 */
void fn_1_A6FA0(void) {
    fn_1_4A00(0, 0x3c, (void *)lbl_1_bss_6F5F4);
    lbl_1_data_341B8->state = 5;
}
/* fzgx:end fn_1_A6FA0 */
