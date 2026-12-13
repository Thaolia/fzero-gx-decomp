/* PAL (GFZP01) code-only regional fragments of rel/main_rel/ranking_b.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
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
extern uptr lbl_1_data_4C788[3];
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

/* fzgx:begin fn_1_1578C4 */
void fn_1_1578C4(void) {
    s8 v0;
    u32 t2;
    v0 = lbl_1_bss_8F568;
    switch (v0) {
    case 0:
    fn_1_157950();
    break;
    case 1:
    fn_1_157FC8();
    }
    t2 = fn_1_157920();
    if ((s32)t2 == 0) {
    fn_1_4060();
    }
}
/* fzgx:end fn_1_1578C4 */

/* fzgx:begin fn_1_157920 */
u32 fn_1_157920(void) {
    return lbl_1_bss_8F578;
}
/* fzgx:end fn_1_157920 */

/* fzgx:begin fn_1_157930 */
u32 fn_1_157930(void) {
    return lbl_1_bss_8F57C;
}
/* fzgx:end fn_1_157930 */

/* fzgx:begin fn_1_157940 */
void fn_1_157940(void) {
    lbl_1_bss_8F578 = 0;
}
/* fzgx:end fn_1_157940 */
