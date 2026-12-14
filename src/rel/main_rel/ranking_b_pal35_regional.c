/* PAL (GFZP01) code-only regional fragments of rel/main_rel/ranking_b.c: the USA blocks of the functions whose PAL retail code is the same. The TU's data is a static section
   scaffold (its objects in retail order; tentative .bss objects get a first-access primer in .fzgxpool; fzgx_gap_* objects stand for the strings and literals the
   other functions of the TU put between them), so that MWCC addresses it off one base register per section as in the whole TU. poolfix retargets the base and
   every scaffold object to the PAL retail symbol and empties the data sections: the data stays the retail one. Symbol names are PAL's. USA does not build this file. */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/ranking.h"
#include "rel/main_rel/game_mode.h"
#include "layout_check.h"
#include "rel/main_rel/credit_record.h"
#include "rel/main_rel/data/lbl_1_data_4A430.h"
#include "rel/main_rel/data/lbl_1_data_4B368.h"
#include "rel/main_rel/data/lbl_1_data_4BDCC.h"
#ifdef __MWERKS__
extern s16 lbl_1_bss_962;
extern s16 lbl_1_bss_96A;
#endif
extern void fn_1_157950(void);
extern void fn_1_157FC8(void);
extern u32 fn_1_157920(void);
extern void fn_1_4060(void);

typedef CreditRecord Obj_1_bss_8F574_At0;
CHECK_SIZE(Obj_1_bss_8F574_At0, 0x1C);
extern u8 lbl_1_bss_8F568;
extern f32 lbl_1_bss_8F56C;
extern f32 lbl_1_bss_8F570;
extern Obj_1_bss_8F574_At0 *lbl_1_bss_8F574;
extern u32 lbl_1_bss_8F578;
extern s32 lbl_1_bss_8F57C;
extern s32 lbl_1_bss_8F580;
uptr lbl_1_data_4C788[3] = {(uptr)lbl_1_data_4A430, (uptr)lbl_1_data_4B368, (uptr)lbl_1_data_4BDCC};
f32 fn_1_1577D0(u32 arg0, u32 arg1, f32 arg2);
void fn_1_157820(void);
void fn_1_1578C4(void);
u32 fn_1_157920(void);
u32 fn_1_157930(void);
void fn_1_157940(void);
#include "font.h"
#ifdef __MWERKS__
extern s16 lbl_1_bss_962;
extern s16 lbl_1_bss_96A;
#endif
extern void fn_1_157950(void);
extern void fn_1_157FC8(void);
extern u32 fn_1_157920(void);
extern void fn_1_4060(void);
extern FontDrawPacket lbl_1_rodata_26F8;
extern void fn_1_49410(void);
extern void fn_1_495B0(u32);
enum { FONT_DRAW_FLAGS = 3u << 30 };
extern void fn_1_5233C(void *arg0, void *arg1);
extern void fn_1_49738(void *);
extern void fn_1_49748(f32);
extern void fn_1_495C8(int);
extern void fn_1_49590(f32);
extern void fn_1_4955C(f32,f32);
#include "font_color.h"
#ifdef __MWERKS__
extern void fn_1_49514(u32*);
#endif
extern void fn_1_494DC(s16);
extern void fn_1_4965C(u8);
extern void fn_1_51678(FontDrawPacket*,u32,s16,s16,s16,s16);
extern int fn_1_4F734(FontDrawPacket*);
extern void fn_1_496FC(f32,f32);
extern void fn_1_495A0(f32);
extern void fn_1_4CF3C(const char*,f32,...);
extern void fn_1_4AE0C(const char*,...);
void fn_1_157950(void);
#include "font.h"
#ifdef __MWERKS__
extern s16 lbl_1_bss_962;
extern s16 lbl_1_bss_96A;
#endif
extern void fn_1_157950(void);
extern void fn_1_157FC8(void);
extern u32 fn_1_157920(void);
extern void fn_1_4060(void);
extern void fn_1_49410(void);
extern void fn_1_496FC(f32, f32);
extern void fn_1_495B0(u32);
#define FONT_DRAW_TEXT_FLAGS ((1U << 31) | (1U << 30))
extern void fn_1_49748(f32);
extern void fn_1_49590(f32);
extern void fn_1_4955C(f32, f32);
#include "font_color.h"
#ifdef __MWERKS__
extern void fn_1_49514(u32 *);
#endif
extern void fn_1_494DC(s16);
extern void fn_1_4965C(u8);
extern void fn_1_51678(FontDrawPacket *, u32, s16, s16, s16, s16);
extern int fn_1_4F734(FontDrawPacket *);
extern void fn_1_495A0(f32);
extern void fn_1_4A0D8(const char *);
void fn_1_157FC8(void);
#undef FONT_DRAW_TEXT_FLAGS
/* .bss objects in retail address order */
#pragma section RX ".fzgxpool"
u8 lbl_1_bss_8F568;
f32 lbl_1_bss_8F56C;
f32 lbl_1_bss_8F570;
Obj_1_bss_8F574_At0 *lbl_1_bss_8F574;
u32 lbl_1_bss_8F578;
s32 lbl_1_bss_8F57C;
s32 lbl_1_bss_8F580;
__declspec(section ".fzgxpool") static void fzgx_bss_layout_0(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&lbl_1_bss_8F568;
    s = *(u8 *)&lbl_1_bss_8F56C;
    s = *(u8 *)&lbl_1_bss_8F570;
    s = *(u8 *)&lbl_1_bss_8F574;
    s = *(u8 *)&lbl_1_bss_8F578;
    s = *(u8 *)&lbl_1_bss_8F57C;
    s = *(u8 *)&lbl_1_bss_8F580;
}

/* fzgx:begin fn_1_1577D0 */
f32 fn_1_1577D0(u32 arg0, u32 arg1, f32 arg2) {
    lbl_1_bss_8F568 = arg0;
    lbl_1_bss_8F56C = 0.0f;
    lbl_1_bss_8F570 = arg2;
    lbl_1_bss_8F574 = (Obj_1_bss_8F574_At0 *)lbl_1_data_4C788[(s8)arg1];
    lbl_1_bss_8F578 = 1;
    lbl_1_bss_8F57C = 0;
    lbl_1_bss_8F580 = 600;
    return arg2;
}
/* fzgx:end fn_1_1577D0 */

/* fzgx:begin fn_1_157820 */
void fn_1_157820(void) {
    u8 index;

    if (lbl_1_bss_8F57C == 0) {
        lbl_1_bss_8F56C += lbl_1_bss_8F570;
    } else {
        if (lbl_1_bss_8F580 > 0) {
            lbl_1_bss_8F580 -= 1;
        }

        index = lbl_1_bss_8B3A0.unk_9E;
        if (((*(&lbl_1_bss_9F8[0].unk_8 + index * 10) >> 8) & 1) ||
            lbl_1_bss_8F580 == 0) {
            lbl_1_bss_8F578 = 0;
        }
    }

    if ((s32)fn_1_157920() == 0) {
        fn_1_4060();
    }
}
/* fzgx:end fn_1_157820 */
