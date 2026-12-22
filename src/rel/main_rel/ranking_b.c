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

/* fzgx:begin fn_1_1577D0 */
typedef CreditRecord Obj_1_bss_8F574_At0;
CHECK_SIZE(Obj_1_bss_8F574_At0, 0x1C);

u8 lbl_1_bss_8F568;
f32 lbl_1_bss_8F56C;
f32 lbl_1_bss_8F570;
Obj_1_bss_8F574_At0 *lbl_1_bss_8F574;
u32 lbl_1_bss_8F578;
s32 lbl_1_bss_8F57C;
s32 lbl_1_bss_8F580;

#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* PAL host: ranking_b_pal35_regional.c defines lbl_1_data_4C788 with PAL's credit tables (this one points at USA's): two strong definitions with other contents left the link to pick one (M-167 class) */
#else
uptr lbl_1_data_4C788[3] = {(uptr)lbl_1_data_4A430, (uptr)lbl_1_data_4B368, (uptr)lbl_1_data_4BDCC};
#endif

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
// Return the current ranking value.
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

/* fzgx:begin fn_1_157950 */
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
/* WARNING: compiler-diff device, not original code: see font_color.h */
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

void fn_1_157950(void) {
    f32 v0;
    Obj_1_bss_8F574_At0 *v1;
    f32 v3;
    f32 v2;
    Obj_1_bss_8F574_At0 *v4;
    f32 pos;
    f32 alpha;
    v0 = lbl_1_bss_8F56C;
    v1 = lbl_1_bss_8F574;
    v4 = v1;
    v3 = 0.0f;
    v2 = (v0 - (448.0f / lbl_1_bss_8F570));
    while (v4->unk_0 != -2) {
        v3 += (f32)v4->unk_0 / lbl_1_bss_8F570;
        if (v3 >= v2 && v3 <= lbl_1_bss_8F56C) {
            pos = lbl_1_bss_8F570 * (v3-v2);
            alpha = 1.0f;
            fn_1_49410();
            if (pos < v4->unk_E) alpha = pos / v4->unk_E;
            else if (pos > 448.0f-v4->unk_E) alpha = (448.0f-pos) / v4->unk_E;
            if (lbl_1_bss_8F580 < 30)
                alpha = lbl_1_bss_8F580 / 30.0f;
            switch (v4->unk_10) {
            case 0: {
                u32 color;
                fn_1_495B0(FONT_DRAW_FLAGS);
                fn_1_49738(fn_1_5233C);
                fn_1_49748(5.0f);
                fn_1_495C8((s8)v4->unk_8);
                fn_1_49590(0.5f);
                fn_1_4955C(v4->unk_C/24.0f,v4->unk_E/24.0f);
                color = v4->unk_14; fn_1_49514(FONT_COLOR_WORD_AT(&color));
                break;
            }
            case 1: {
                u32 color;
                fn_1_494DC(5);
                fn_1_495B0(FONT_DRAW_FLAGS);
                fn_1_495C8((s8)v4->unk_8);
                fn_1_49590(0.5f);
                fn_1_4955C(v4->unk_C/18.0f,v4->unk_E/18.0f);
                color = v4->unk_14; fn_1_49514(FONT_COLOR_WORD_AT(&color));
                break;
            }
            case 2: {
                u32 color;
                fn_1_495B0(FONT_DRAW_FLAGS);
                fn_1_49738(fn_1_5233C);
                fn_1_49748(3.0f);
                fn_1_495C8((s8)v4->unk_8);
                fn_1_49590(0.5f);
                fn_1_4955C(v4->unk_C/24.0f,v4->unk_E/24.0f);
                color = v4->unk_14; fn_1_49514(FONT_COLOR_WORD_AT(&color));
                break;
            }
            case 6: {
                u32 color;
                fn_1_495B0(FONT_DRAW_FLAGS);
                fn_1_4965C(2);
                fn_1_49738(fn_1_5233C);
                fn_1_49748(1.0f);
                fn_1_495C8((s8)v4->unk_8);
                fn_1_49590(0.5f);
                fn_1_4955C(v4->unk_C/24.0f,v4->unk_E/24.0f);
                color = v4->unk_14; fn_1_49514(FONT_COLOR_WORD_AT(&color));
                break;
            }
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
            /* PAL jump table has two more line types, drawn like case 2 with the glyph size 9.0 and 7.0 */
            case 7: {
                u32 color;
                fn_1_495B0(FONT_DRAW_FLAGS);
                fn_1_49738(fn_1_5233C);
                fn_1_49748(9.0f);
                fn_1_495C8((s8)v4->unk_8);
                fn_1_49590(0.5f);
                fn_1_4955C(v4->unk_C/24.0f,v4->unk_E/24.0f);
                color = v4->unk_14; fn_1_49514(FONT_COLOR_WORD_AT(&color));
                break;
            }
            case 8: {
                u32 color;
                fn_1_495B0(FONT_DRAW_FLAGS);
                fn_1_49738(fn_1_5233C);
                fn_1_49748(7.0f);
                fn_1_495C8((s8)v4->unk_8);
                fn_1_49590(0.5f);
                fn_1_4955C(v4->unk_C/24.0f,v4->unk_E/24.0f);
                color = v4->unk_14; fn_1_49514(FONT_COLOR_WORD_AT(&color));
                break;
            }
#endif
            case 3: {
                FontDrawPacket packet = lbl_1_rodata_26F8;
                packet.x = v4->unk_4;
                packet.y = pos;
                packet.z = 0.1f;
                packet.flags = 5;
                packet.image = 0x100;
                packet.alpha = alpha;
                fn_1_51678(&packet,0x100,0,0,120,16);
                fn_1_4F734(&packet);
                break;
            }
            case 4: {
                FontDrawPacket packet = lbl_1_rodata_26F8;
                packet.x = v4->unk_4;
                packet.y = pos;
                packet.z = 0.1f;
                packet.flags = 5;
                packet.image = 0x100;
                packet.alpha = alpha;
                fn_1_51678(&packet,0x100,0,18,248,16);
                fn_1_4F734(&packet);
                break;
            }
            case 5: {
                FontDrawPacket packet = lbl_1_rodata_26F8;
                packet.x = v4->unk_4;
                packet.y = pos;
                packet.z = 0.1f;
                packet.flags = 5;
                packet.image = 0x8700;
                packet.alpha = alpha;
                fn_1_4F734(&packet);
                break;
            }
            }
            fn_1_496FC(v4->unk_4,pos);
            fn_1_495A0(alpha);
            if ((s32)v4->unk_10 != 6) fn_1_4CF3C((const char*)v4->unk_18,284.0f-v4->unk_4);
            else fn_1_4AE0C((const char*)v4->unk_18);
        }
        v4++;
    }
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* PAL compares the closing entry's time with the scroll position times the scroll speed over 0.75 (single precision, in this order) */
#define RANKING_ROLL_END_LIMIT (lbl_1_bss_8F56C * lbl_1_bss_8F570 / 0.75f)
#else
#define RANKING_ROLL_END_LIMIT lbl_1_bss_8F56C
#endif
    if (v4->unk_2 < RANKING_ROLL_END_LIMIT)
        lbl_1_bss_8F57C = 1;
}
/* fzgx:end fn_1_157950 */

/* fzgx:begin fn_1_157FC8 */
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
/* WARNING: compiler-diff device, not original code: see font_color.h */
extern void fn_1_49514(u32 *);
#endif
extern void fn_1_494DC(s16);
extern void fn_1_4965C(u8);
extern void fn_1_51678(FontDrawPacket *, u32, s16, s16, s16, s16);
extern int fn_1_4F734(FontDrawPacket *);
extern void fn_1_495A0(f32);
extern void fn_1_4A0D8(const char *);


void fn_1_157FC8(void) {
    Obj_1_bss_8F574_At0 *v2;
    s32 v3;
    f32 v4;
    s16 x;
    s16 y;
    f32 alpha;
    s32 end;
    f32 elapsed;
    f32 remaining;
    v2 = lbl_1_bss_8F574;
    while ((v3 = v2->unk_0) != -2) {
        v4 = lbl_1_bss_8F56C;
        if (v3 <= v4 && (end = v3 + v2->unk_2) > v4) {
            x = v2->unk_4;
            y = v2->unk_6;
            alpha = 1.0f;
            elapsed = v4 - v3;
            if (elapsed <= 30.0f) {
                alpha = elapsed / 30.0f;
            }
            remaining = end - v4;
            if (remaining <= 30.0f && remaining >= 0.0f) {
                alpha = remaining / 30.0f;
            }
            do {
                fn_1_49410();
                switch (v2->unk_10) {
                case 0: {
                    u32 color;
                    fn_1_496FC(x, y);
                    fn_1_495B0(FONT_DRAW_TEXT_FLAGS);
                    fn_1_49738(fn_1_5233C);
                    fn_1_49748(5.0f);
                    fn_1_495C8((s8)v2->unk_8);
                    fn_1_49590(0.5f);
                    fn_1_4955C(v2->unk_C / 24.0f, v2->unk_E / 24.0f);
                    color = v2->unk_14;
                    fn_1_49514(FONT_COLOR_WORD_AT(&color));
                    break;
                }
                case 1: {
                    u32 color;
                    fn_1_494DC(5);
                    fn_1_496FC(x, y);
                    fn_1_495B0(FONT_DRAW_TEXT_FLAGS);
                    fn_1_495C8((s8)v2->unk_8);
                    fn_1_49590(0.5f);
                    fn_1_4955C(v2->unk_C / 18.0f, v2->unk_E / 18.0f);
                    color = v2->unk_14;
                    fn_1_49514(FONT_COLOR_WORD_AT(&color));
                    break;
                }
                case 2: {
                    u32 color;
                    fn_1_496FC(x, y);
                    fn_1_495B0(FONT_DRAW_TEXT_FLAGS);
                    fn_1_49738(fn_1_5233C);
                    fn_1_49748(3.0f);
                    fn_1_495C8((s8)v2->unk_8);
                    fn_1_49590(0.5f);
                    fn_1_4955C(v2->unk_C / 24.0f, v2->unk_E / 24.0f);
                    color = v2->unk_14;
                    fn_1_49514(FONT_COLOR_WORD_AT(&color));
                    break;
                }
                case 6: {
                    u32 color;
                    fn_1_496FC(x, y);
                    fn_1_495B0(FONT_DRAW_TEXT_FLAGS);
                    fn_1_4965C(2);
                    fn_1_49738(fn_1_5233C);
                    fn_1_49748(1.0f);
                    fn_1_495C8((s8)v2->unk_8);
                    fn_1_49590(0.5f);
                    fn_1_4955C(v2->unk_C / 24.0f, v2->unk_E / 24.0f);
                    color = v2->unk_14;
                    fn_1_49514(FONT_COLOR_WORD_AT(&color));
                    break;
                }
                case 3: {
                    FontDrawPacket packet = lbl_1_rodata_26F8;
                    packet.x = (f32)x;
                    packet.y = (f32)y;
                    packet.z = 0.1f;
                    packet.flags = 10;
                    packet.image = 0x100;
                    packet.alpha = alpha;
                    fn_1_51678(&packet, 0x100, 0, 0, 0x78, 0x10);
                    fn_1_4F734(&packet);
                    break;
                }
                case 4: {
                    FontDrawPacket packet = lbl_1_rodata_26F8;
                    packet.x = (f32)x;
                    packet.y = (f32)y;
                    packet.z = 0.1f;
                    packet.flags = 10;
                    packet.image = 0x100;
                    packet.alpha = alpha;
                    fn_1_51678(&packet, 0x100, 0, 0x12, 0xF8, 0x10);
                    fn_1_4F734(&packet);
                    break;
                }
                case 5: {
                    FontDrawPacket packet = lbl_1_rodata_26F8;
                    packet.x = (f32)x;
                    packet.y = (f32)y;
                    packet.z = 0.1f;
                    packet.flags = 10;
                    packet.image = 0x8700;
                    packet.alpha = alpha;
                    fn_1_4F734(&packet);
                    break;
                }
                }
                fn_1_495A0(alpha);
                fn_1_4A0D8((const char *)v2->unk_18);
                x += v2[1].unk_4;
                y += v2[1].unk_6;
                v2++;
            } while (v2->unk_0 == -1);
        } else {
            v2++;
        }
    }
    if (v2->unk_2 < lbl_1_bss_8F56C) {
        lbl_1_bss_8F578 = 0;
    }
}
#undef FONT_DRAW_TEXT_FLAGS
/* fzgx:end fn_1_157FC8 */
