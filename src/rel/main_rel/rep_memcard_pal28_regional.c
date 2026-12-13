/* PAL (GFZP01) code-only regional fragments of rel/main_rel/rep_memcard.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
#include "layout_check.h"
#include "rel/main_rel/game_mode.h"
/* replay data loaded from or saved to the memory card, 0x4C bytes */
typedef struct {
    u32 unk_0;
    u8 unk_4;
    u8 pad_5[0x3];
    uptr unk_8;
    u32 unk_C;
    u32 unk_10;
    s8 unk_14;
    u8 pad_15[0x37];
} RepMemcardReplay;
typedef struct {
    u8 unk_0;
    u8 unk_1;
} RepMemcardChar; /* message text state, 0x130 bytes */
typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    uptr unk_C;
    RepMemcardChar *unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    f32 unk_28;
    f32 unk_2C;
    u32 unk_30;
    u8 unk_34;
    u8 unk_35;
    u8 pad_36[0xFA];
} RepMemcardText;
typedef struct {
    u8 pad_0[0x134];
    RepMemcardChar *unk_134;
} RepMemcardSource;
extern int lbl_801A6410;
#ifdef __MWERKS__
extern s16 lbl_1_bss_960;
#endif
extern void *memset(void *dest, int value, u32 size);
extern s32 atoi(u8 *text);
extern void fn_80008BA8(void *dest, void *src, u32 size);
extern f64 fn_80083E84(u8 *text);
extern s32 fn_1_3F8C(char *name, void *func, void *arg, u32 priority);
extern void fn_1_426C(s32 id);
extern void fn_1_435C(uptr arg0);
extern void *fn_1_4630(int heap, s32 size, const char *file, int line);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern void fn_1_48418(s32 arg0);
extern void fn_1_484CC(s32 arg0);
extern void fn_1_4955C(f32 x, f32 y);
extern void fn_1_495FC(void);
extern void fn_1_49614(void);
extern void fn_1_4966C(f32 x, f32 y);
extern void fn_1_496FC(f32 x, f32 y);
extern void fn_1_4AF64(void *text, ...);
extern f32 fn_1_4B090(void *text);
extern s32 fn_1_4B16C(void *text);
extern void fn_1_A8EB0(s32 x, s32 y);
extern u8 fn_1_B7C00(void);
extern void fn_1_B9BE0(void);
extern void fn_1_B9C0C(void);
extern void fn_1_B9DE8(RepMemcardReplay *replay);
extern s32 fn_1_BA144(RepMemcardReplay *replay);
extern void fn_1_BC310(RepMemcardReplay *replay);
extern void fn_1_C1394(RepMemcardReplay *replay);
extern s32 fn_1_FA638(void);
extern void fn_1_159440(s32 arg0, s32 arg1);
extern void fn_1_1596DC(s32 arg0);
void fn_1_154798(void);
void fn_1_1548A8(void);
void fn_1_154930(void);
void fn_1_1549B8(void);
void fn_1_154A08(void);
void fn_1_154BE4(void);
void fn_1_154F1C(void);
void fn_1_154FA8(void);
void fn_1_155120(void);
u8 *fn_1_15530C(u8 *text); /* state handlers and their names */
extern void (*lbl_1_data_49A18[5])(void);
extern char *lbl_1_data_49A94[5];
extern s32 lbl_1_data_49AA8; /* event id */
extern s32 lbl_1_data_49AAC; /* previous state */
extern s32 lbl_1_data_49AB0; /* current state */
extern s32 lbl_1_data_49AB4; /* next state */
extern void *lbl_1_bss_8ED90; /* saved replay data */
extern u32 lbl_1_bss_8ED94; /* its size */
extern void *lbl_1_bss_8ED98;
extern uptr lbl_1_bss_8ED9C;
extern u8 lbl_1_bss_8EDA0;
extern RepMemcardReplay lbl_1_bss_8EDA4;
extern RepMemcardText lbl_1_bss_8EDF0;

void fn_1_154708(uptr arg0);
void fn_1_154798(void);
void fn_1_1547FC(void);
void fn_1_1548A8(void);
void fn_1_154930(void);


void fn_1_154BE4(void);
s32 fn_1_154C84(void);
void fn_1_154CC4(s32 state);
void fn_1_154CD0(void *data, u32 size);
u32 fn_1_154D84(void *dest);
u8 fn_1_154E24(void);
void *fn_1_154E34(u32 *size);
void fn_1_154E4C(void);
void fn_1_154ED0(RepMemcardSource *src);
void fn_1_154F1C(void);
void fn_1_154F74(u32 x, u32 y);
void fn_1_154F88(f32 value);
void fn_1_154F98(u32 value);
void fn_1_154FA8(void);
void fn_1_154FC0(void);
void fn_1_154FD8(void);
void fn_1_155120(void);
u8 *fn_1_15530C(u8 *text);

/* fzgx:begin fn_1_1548A8 */
void fn_1_1548A8(void) {
    s16 mode;
    RepMemcardReplay *replay;

    fn_1_B9BE0();
    fn_1_B9DE8(&lbl_1_bss_8EDA4);
    replay = &lbl_1_bss_8EDA4;
    mode = lbl_1_bss_960;
    replay->unk_0 = 0x20;
    if (mode == 0xc) {
        replay->unk_4 = 0xa;
    } else {
        replay->unk_4 = 9;
    }
    if (mode != 2) {
        fn_1_48418(2);
        fn_1_159440(2, 0);
    }
    lbl_1_data_49AB4 = 1;
}
/* fzgx:end fn_1_1548A8 */

/* fzgx:begin fn_1_154930 */
void fn_1_154930(void) {
    s8 result;

    result = fn_1_BA144(&lbl_1_bss_8EDA4);
    if (result == 0) {
        lbl_1_data_49AB4 = 2;
    } else if (result == 1) {
        lbl_1_data_49AB4 = 4;
        lbl_1_bss_8EDA0 = 1;
        fn_1_1596DC(2);
        fn_1_484CC(2);
    } else {
        fn_1_BC310(&lbl_1_bss_8EDA4);
    }
}
/* fzgx:end fn_1_154930 */

/* fzgx:begin fn_1_154C84 */
s32 fn_1_154C84(void) {
    if (lbl_1_data_49AB0 == 4) {
        return 0;
    }
    if (lbl_1_data_49AB0 != -1 || lbl_1_data_49AB4 != -1) {
        return 1;
    }
    return 0;
}
/* fzgx:end fn_1_154C84 */

/* fzgx:begin fn_1_154CC4 */
void fn_1_154CC4(s32 state) {
    lbl_1_data_49AB4 = state;
}
/* fzgx:end fn_1_154CC4 */

/* fzgx:begin fn_1_154CD0 */
void fn_1_154CD0(void *data, u32 size) {
    if (lbl_1_bss_8ED90 != 0) {
        fn_1_46B4(lbl_801A6410, lbl_1_bss_8ED90, "rep_memcard.c", 0x12f);
        lbl_1_bss_8ED90 = 0;
        lbl_1_bss_8ED94 = 0;
    }
    lbl_1_bss_8ED90 = fn_1_4630(lbl_801A6410, size, "rep_memcard.c", 0x133);
    fn_80008BA8(lbl_1_bss_8ED90, data, size);
    lbl_1_bss_8ED94 = size;
}
/* fzgx:end fn_1_154CD0 */

/* fzgx:begin fn_1_154D84 */
u32 fn_1_154D84(void *dest) {
    if (lbl_1_bss_8ED90 == 0) {
        return 0;
    }
    if (dest == 0) {
        return 0;
    }
    fn_80008BA8(dest, lbl_1_bss_8ED90, lbl_1_bss_8ED94);
    fn_1_46B4(lbl_801A6410, lbl_1_bss_8ED90, "rep_memcard.c", 0x13f);
    lbl_1_bss_8ED90 = 0;
    lbl_1_bss_8ED94 = 0;
    return 1;
}
/* fzgx:end fn_1_154D84 */

/* fzgx:begin fn_1_154E24 */
u8 fn_1_154E24(void) {
    return lbl_1_bss_8EDA0;
}
/* fzgx:end fn_1_154E24 */

/* fzgx:begin fn_1_154E34 */
void *fn_1_154E34(u32 *size) {
    *size = lbl_1_bss_8ED94;
    return lbl_1_bss_8ED90;
}
/* fzgx:end fn_1_154E34 */

/* fzgx:begin fn_1_154E4C */
void fn_1_154E4C(void) {
    memset(&lbl_1_bss_8EDF0, 0, sizeof(lbl_1_bss_8EDF0));
    lbl_1_bss_8EDF0.unk_C = 0;
    lbl_1_bss_8EDF0.unk_28 = 1.0f;
    lbl_1_bss_8EDF0.unk_30 = 2;
    lbl_1_bss_8EDF0.unk_8 &= ~2;
    lbl_1_bss_8EDF0.unk_10 = 0;
    lbl_1_bss_8EDF0.unk_20 = 80;
    lbl_1_bss_8EDF0.unk_24 = 385;
    lbl_1_bss_8EDF0.unk_2C = 0.5f;
    fn_1_154FA8();
}
/* fzgx:end fn_1_154E4C */

/* fzgx:begin fn_1_154ED0 */
void fn_1_154ED0(RepMemcardSource *src) {
    fn_1_154F1C();
    lbl_1_bss_8EDF0.unk_C = (uptr)src;
    lbl_1_bss_8EDF0.unk_10 = src->unk_134;
    lbl_1_bss_8EDF0.unk_0 = 0;
    lbl_1_bss_8EDF0.unk_4 = 0;
}
/* fzgx:end fn_1_154ED0 */

/* fzgx:begin fn_1_154F1C */
void fn_1_154F1C(void) {
    lbl_1_bss_8EDF0.unk_1C = 0;
    lbl_1_bss_8EDF0.unk_14 = 0;
    lbl_1_bss_8EDF0.unk_18 = 0;
    memset(&lbl_1_bss_8EDF0.unk_34, 0, 250);
    lbl_1_bss_8EDF0.unk_34 = 0;
}
/* fzgx:end fn_1_154F1C */

/* fzgx:begin fn_1_154F74 */
void fn_1_154F74(u32 x, u32 y) {
    lbl_1_bss_8EDF0.unk_20 = x;
    lbl_1_bss_8EDF0.unk_24 = y;
}
/* fzgx:end fn_1_154F74 */

/* fzgx:begin fn_1_154F88 */
void fn_1_154F88(f32 value) {
    lbl_1_bss_8EDF0.unk_2C = value;
}
/* fzgx:end fn_1_154F88 */

/* fzgx:begin fn_1_154F98 */
void fn_1_154F98(u32 value) {
    lbl_1_bss_8EDF0.unk_30 = value;
}
/* fzgx:end fn_1_154F98 */

/* fzgx:begin fn_1_154FA8 */
void fn_1_154FA8(void) {
    lbl_1_bss_8EDF0.unk_8 |= 4;
}
/* fzgx:end fn_1_154FA8 */

/* fzgx:begin fn_1_154FC0 */
void fn_1_154FC0(void) {
    lbl_1_bss_8EDF0.unk_8 &= ~4;
}
/* fzgx:end fn_1_154FC0 */

/* fzgx:begin fn_1_154FD8 */
void fn_1_154FD8(void) {
    RepMemcardText *obj;
    f32 value;
    f32 ratio;

    obj = &lbl_1_bss_8EDF0;
    if ((obj->unk_8 & 1) == 0) {
        obj->unk_0++;
        if ((s32)obj->unk_4 != 0) {
            obj->unk_4--;
        }
    }
    if ((s32)obj->unk_4 <= 0) {
        if (((s32)obj->unk_0 % (s32)obj->unk_30) == 0) {
            fn_1_155120();
        }
    }
    fn_1_496FC((s32)obj->unk_20, (s32)obj->unk_24);
    fn_1_4955C(obj->unk_28, obj->unk_28);
    fn_1_495FC();
    value = fn_1_4B090(&obj->unk_34);
    ratio = value / (fn_1_4B16C(&obj->unk_34));
    fn_1_4966C(0.0f, ratio * obj->unk_2C);
    if (fn_1_FA638() != 0) {
        fn_1_4AF64(&obj->unk_34);
    }
    fn_1_49614();
}
/* fzgx:end fn_1_154FD8 */
