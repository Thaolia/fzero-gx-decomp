/* PAL (GFZP01) code-only regional fragments of rel/customize/emblem.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are kept as a scaffold for the layout (poolfix retargets every reference to the retail object and drops the sections), symbol names are PAL's.
   USA does not build this file. */
#include "types.h"
#include "rel/main_rel/loadfile.h"
#include "font.h"
#include "rel/main_rel/game_mode.h"
typedef struct EmbColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} EmbColor; /* the edit state of the emblem editor (lbl_3_bss_A17A0) */
typedef struct EmblemEditor {
    u32 flags;
    u32 unk_4;
    EmbColor color;
    s16 unk_C;
    s16 unk_E;
    s16 unk_10;
    s16 unk_12;
    s16 unk_14;
    s16 unk_16;
    s16 unk_18;
    s16 unk_1A;
    u8 unk_1C;
    u8 pad_1D[3];
    uptr unk_20;
    u8 pad_24[4];
    u8 unk_28;
    u8 pad_29[3];
} EmblemEditor; /* one saved canvas of the undo ring (lbl_3_bss_A17D4) */
typedef struct EmblemEntry {
    u32 flags;
    u8 unk_4;
    u8 pad_5;
    u8 unk_6;
    u8 unk_7;
    union {
        EmbColor color;
        u32 rgba;
    };
    u32 unk_C;
    u32 unk_10;
    uptr unk_14;
} EmblemEntry; /* controller records of 0x14 bytes */
typedef struct PadStatus {
    u16 unk_0;
    u8 pad_2[6];
    u16 unk_8;
    u8 pad_A[6];
    u16 unk_10;
    u16 unk_12;
} PadStatus;
extern u32 lbl_801A6410;
extern s32 lbl_801A66B4;
#ifdef __MWERKS__
extern u16 lbl_1_bss_96A;
#endif
/* lbl_1_bss_9F8: table of 0x14-byte entries with a u16 flag word at +8 */
extern PadStatus lbl_1_bss_9F8[];
extern FontDrawPacket lbl_1_rodata_26F8;
extern void **lbl_1_bss_6EAD0[];
extern void *fn_1_45D0(u32, u32, const char *, s32);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern s32 fn_1_3F8C(char *, void *, void *, u32);
extern uptr fn_1_435C(uptr);
extern void fn_1_426C(u32);
extern void fn_1_4A00(s32, u8, void *);
extern void fn_1_47F74(s32);
extern void fn_1_48140(int);
extern void fn_1_A176C(void *, s32);
extern void fn_1_A2D84(u32);
extern void fn_1_4CC0(void);
extern int fn_1_B7E98(int);
extern u8 fn_1_B8338(int);
extern s32 fn_1_B8EDC(u32);
extern void fn_1_1317C4(void);
extern s32 fn_1_1318B8(void);
extern s32 fn_1_1318D4(void);
extern void fn_1_133DBC(s32 arg0);
extern void fn_1_134AD4(void);
extern u32 fn_1_13ABA8(u32);
extern s32 fn_1_F7BE4(u32);
extern u32 fn_1_50A90(void *, u32, u32, u32, u32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_49410(void);
extern void fn_1_495C8(u8);
extern void fn_1_4955C(f32, f32);
extern void fn_1_49738(void (*)(void));
extern void fn_1_49748(f32);
extern void fn_1_4954C(f32);
extern void fn_1_495B0(u32);
extern void fn_1_49590(f32);
extern void fn_1_494DC(s16);
extern void fn_1_5233C(void *, void *);
extern void fn_8006CE1C(f32);
extern void fn_80008BEC(void *, int, u32);
extern void fn_80008BA8(void *, void *, u32);
extern void fn_3_1857C(void);
extern void fn_3_18614(void);
extern void fn_3_18960(s16);
extern void fn_3_19C50(void);
extern u8 fn_3_19C94(void);
extern u32 fn_3_19CE0(void);
extern void fn_3_19D50(void);
extern void fn_3_1552C(void);
extern void fn_3_1563C(void);
extern void fn_3_156D0(void);
extern void fn_3_17098(void);
extern void fn_3_170E0(void);
extern void fn_3_177AC(EmbColor);
extern u32 fn_3_17820(void);
extern void fn_3_17830(void);
extern u32 fn_3_BF1C(void);
extern void fn_3_14778(u16, u16, u8, u32);
void fn_3_13508(void);
void fn_3_137AC(void);
void fn_3_139F0(void);
u32 fn_3_13D98(const char *path, uptr *out);
u32 fn_3_13EA4(const char *path, uptr *out);
void fn_3_14080(void);
void fn_3_142C4(void);
u8 fn_3_14600(void);

static const char *lbl_3_data_345C[10][6] = {
    {"Move Cursor", "", "", "", "", "\x83J\x81[\x83\\\x83\x8B\x82\xCC\x88\xDA\x93\xAE"},
    {"Help", "", "", "", "", "\x90\xE0\x96\xBE\x95\xB6\x82\xCC\x95\\\x8E\xA6"},
    {"Move Cursor", "", "", "", "", "\x83J\x81[\x83\\\x83\x8B\x82\xCC\x88\xDA\x93\xAE"},
    {"Change Pen Size", "", "", "", "", "\x83y\x83\x93\x83T\x83" "C\x83Y\x82\xCC\x95\xCF\x8DX"},
    {"Display Grid", "", "", "", "", "\x83O\x83\x8A\x83" "b\x83h\x82\xCC\x95\\\x8E\xA6"},
    {"Syringe", "", "", "", "", "\x83X\x83|\x83" "C\x83g"},
    {"Select", "", "", "", "", "\x8C\x88\x92\xE8"},
    {"Back", "", "", "", "", "\x82\xE0\x82\xC7\x82\xE9"},
    {"Change Color", "", "", "", "", "\x90" "F\x82\xCC\x95\xCF\x8DX"},
    {"[EMBLEM EDITOR] HELP", "", "", "", "", "[EMBLEM EDITOR] MANUAL"},
};
u32 lbl_3_bss_A1768 = 0;
uptr *lbl_3_bss_A176C = 0;
uptr *lbl_3_bss_A1770 = 0;
uptr *lbl_3_bss_A1774 = 0;
u8 lbl_3_bss_A1778;
uptr lbl_3_bss_A177C;
uptr lbl_3_bss_A1780;
uptr *lbl_3_bss_A1784;
u32 lbl_3_bss_A1788;
u32 lbl_3_bss_A178C[3];
s32 lbl_3_bss_A1798;
u32 lbl_3_bss_A179C;
EmblemEditor lbl_3_bss_A17A0;
s16 lbl_3_bss_A17CC;
u8 lbl_3_bss_A17D0[2];
s16 lbl_3_bss_A17D2;
EmblemEntry lbl_3_bss_A17D4[128];
u8 fn_3_1307C(void);
void fn_3_1308C(uptr *arg0, uptr arg1, uptr arg2);
void fn_3_130A8(void);
void fn_3_130C8(void);
void fn_3_1338C(void);
void fn_3_1349C(void);
void fn_3_13508(void);

void fn_3_139F0(void);
u32 fn_3_13D98(const char *path, uptr *out);
u32 fn_3_13EA4(const char *path, uptr *output);
void fn_3_14008(void);
uptr fn_3_1401C(void);
uptr fn_3_1402C(u8 index);
u32 fn_3_14064(void);
EmblemEditor *fn_3_14074(void);
void fn_3_14080(void);
void fn_3_141A8(u32 flags);
void fn_3_142C4(void);
u8 fn_3_1441C(void);
u8 fn_3_1443C(void);
void fn_3_1445C(void);
u8 fn_3_14600(void);
void fn_3_146BC(u32 unused);

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout_pal33(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order, the TU references them in retail order */
    s = *(u8 *)&lbl_3_bss_A1768;
    s = *(u8 *)&lbl_3_bss_A176C;
    s = *(u8 *)&lbl_3_bss_A1770;
    s = *(u8 *)&lbl_3_bss_A1774;
    s = *(u8 *)&lbl_3_bss_A1778;
    s = *(u8 *)&lbl_3_bss_A177C;
    s = *(u8 *)&lbl_3_bss_A1780;
    s = *(u8 *)&lbl_3_bss_A1784;
    s = *(u8 *)&lbl_3_bss_A1788;
    s = *(u8 *)&lbl_3_bss_A178C;
    s = *(u8 *)&lbl_3_bss_A1798;
    s = *(u8 *)&lbl_3_bss_A179C;
    s = *(u8 *)&lbl_3_bss_A17A0;
    s = *(u8 *)&lbl_3_bss_A17CC;
    s = *(u8 *)&lbl_3_bss_A17D0;
    s = *(u8 *)&lbl_3_bss_A17D2;
    s = *(u8 *)&lbl_3_bss_A17D4;
}
#pragma section code_type ".text"

/* fzgx:begin fn_3_1307C */
u8 fn_3_1307C(void) {
    return lbl_3_bss_A1778;
}
/* fzgx:end fn_3_1307C */

/* fzgx:begin fn_3_1308C */
void fn_3_1308C(uptr *arg0, uptr arg1, uptr arg2) {
    lbl_3_bss_A177C = arg1;
    lbl_3_bss_A1780 = arg2;
    lbl_3_bss_A176C = arg0;
    lbl_3_bss_A1784 = arg0;
}
/* fzgx:end fn_3_1308C */

/* fzgx:begin fn_3_130A8 */
void fn_3_130A8(void) {
    lbl_3_bss_A177C = 0;
    lbl_3_bss_A1780 = 0;
    lbl_3_bss_A1768 = 0;
    lbl_3_bss_A1784 = 0;
}
/* fzgx:end fn_3_130A8 */

/* fzgx:begin fn_3_1338C */
void fn_3_1338C(void) {
    u8 i;
    uptr v;

    fn_1_435C(lbl_3_bss_A177C);
    fn_1_426C(lbl_3_bss_A1788);
    fn_1_435C(lbl_3_bss_A1780);
    fn_1_426C(lbl_3_bss_A178C[1]);
    fn_3_1563C();
    fn_3_19C50();
    fn_3_142C4();
    fn_1_46B4(lbl_801A6410, (void *)lbl_3_bss_A17A0.unk_20, "emblem.c", 0xd1);
    for (i = 0; i < lbl_3_bss_A17CC; i++) {
        v = lbl_3_bss_A176C[i];
        if (v != 0) {
            fn_1_46B4(lbl_801A6410, (void *)v, "emblem.c", 0xd6);
        }
    }
    fn_1_46B4(lbl_801A6410, lbl_3_bss_A176C, "emblem.c", 0xd8);
    fn_1_48140(0x86);
}
/* fzgx:end fn_3_1338C */

/* fzgx:begin fn_3_1349C */
void fn_3_1349C(void) {
    fn_1_4CC0();
    if ((lbl_3_bss_A17A0.flags & 0x20000000) != 0) {
        if (lbl_3_bss_A17D2 > 0) {
            lbl_3_bss_A17D2--;
            if (lbl_3_bss_A17D2 == 0) {
                lbl_1_bss_96A = 0x5c;
                lbl_3_bss_A17A0.flags &= ~0x20000000;
            }
        }
    }
}
/* fzgx:end fn_3_1349C */

/* fzgx:begin fn_3_13508 */
void fn_3_13508(void) {
    u32 flags;
    s32 v;
    u32 saved;

    if (fn_1_1318B8() != 0) return;
    if (lbl_3_bss_A17D0[0] != 0) return;
    if (lbl_3_bss_A17D0[1] != 0) return;

    if (lbl_3_bss_A17A0.flags & 0x40000000) {
        fn_1_4A00(1, 15, (void *)lbl_3_bss_A1780);
        lbl_3_bss_A17A0.flags &= ~0x40000000;
        lbl_3_bss_A17D2 = 15;
        lbl_3_bss_A17A0.flags |= 0x20000000;
        return;
    }

    if (fn_3_19C94() != 16 && fn_3_19C94() != 15 && fn_3_19C94() != 11) {
        flags = lbl_3_bss_A17A0.flags;
        if (!__rlwnm(flags, 7, 31, 31)) {
            if ((lbl_1_bss_9F8[lbl_3_bss_A17A0.unk_28].unk_8 >> 11) & 1) {
                if (flags & 0x80000000) {
                    lbl_3_bss_A17A0.flags = flags & 0x7FFFFFFF;
                } else {
                    lbl_3_bss_A17A0.flags = flags | 0x80000000;
                }
            }
            if ((lbl_1_bss_9F8[lbl_3_bss_A17A0.unk_28].unk_8 >> 4) & 1) {
                fn_1_A2D84(0xA9150600);
                fn_3_19D50();
            }
        }
    }

    flags = lbl_3_bss_A17A0.flags;
    if (__rlwnm(flags, 7, 31, 31)) {
        if ((lbl_1_bss_9F8[lbl_3_bss_A17A0.unk_28].unk_8 >> 9) & 1) {
            lbl_3_bss_A17A0.flags = flags & ~0x02000000;
        }
        return;
    }

    if (((lbl_1_bss_9F8[lbl_3_bss_A17A0.unk_28].unk_8 >> 12) & 1) &&
        fn_3_19C94() != 16 && fn_3_19C94() != 15 &&
        fn_3_19C94() != 17 && fn_3_19C94() != 12) {
        lbl_3_bss_A17A0.flags |= 0x02000000;
        return;
    }

    v = lbl_3_bss_A17A0.unk_14 + 1;
    lbl_3_bss_A17A0.unk_14 = (v < 0) ? 0 : (v > 120 ? 120 : v);
    if (lbl_3_bss_A17A0.flags & 0x60000000) return;

    saved = fn_3_19CE0();
    fn_3_18614();
    if (fn_3_19C94() == 16 || fn_3_19C94() == 15 || fn_3_19C94() == 12 ||
        fn_3_19C94() == 17 || fn_3_19C94() == 11) {
        return;
    }
    if ((u8)saved != 0 && (u8)fn_3_19CE0() == 0) {
        fn_3_170E0();
    } else {
        fn_3_156D0();
        fn_3_170E0();
    }
}
/* fzgx:end fn_3_13508 */

/* fzgx:begin fn_3_14008 */
void fn_3_14008(void) {
    lbl_3_bss_A17A0.flags |= 0x40000000;
}
/* fzgx:end fn_3_14008 */

/* fzgx:begin fn_3_1401C */
uptr fn_3_1401C(void) {
    return lbl_3_bss_A17A0.unk_20;
}
/* fzgx:end fn_3_1401C */

/* fzgx:begin fn_3_1402C */
uptr fn_3_1402C(u8 index) {
    if (lbl_3_bss_A17CC <= index) {
        return 0;
    }
    return lbl_3_bss_A176C[index];
}
/* fzgx:end fn_3_1402C */

/* fzgx:begin fn_3_14064 */
u32 fn_3_14064(void) {
    return lbl_3_bss_A17CC & 0xff;
}
/* fzgx:end fn_3_14064 */

/* fzgx:begin fn_3_14074 */
EmblemEditor *fn_3_14074(void) {
    return &lbl_3_bss_A17A0;
}
/* fzgx:end fn_3_14074 */

/* fzgx:begin fn_3_141A8 */
void fn_3_141A8(u32 flags) {
    if ((flags & ~0x3fffffffU) == 0) {
        return;
    }
    if (flags & 0x40000000U) {
        flags = 0; /* directions are exclusive: consume the mask */
        if (lbl_3_bss_A17A0.unk_1A + 1 == 0x80) {
            lbl_3_bss_A17A0.unk_1A = 0;
        } else {
            lbl_3_bss_A17A0.unk_1A += 1;
        }
    }
    if (flags & 0x80000000U) {
        if (lbl_3_bss_A17A0.unk_1A - 1 < 0) {
            lbl_3_bss_A17A0.unk_1A = 0x7f;
        } else {
            lbl_3_bss_A17A0.unk_1A -= 1;
        }
    }
    if (lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].flags & 0x20000000U) {
        return;
    }
    fn_80008BA8((void *)lbl_3_bss_A17A0.unk_20, (void *)lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].unk_14, 0x2000);
    lbl_3_bss_A17A0.unk_10 = lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].unk_6;
    lbl_3_bss_A17A0.unk_12 = lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].unk_7;
    fn_3_17830();
    fn_3_177AC(lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].color);
}
/* fzgx:end fn_3_141A8 */

/* fzgx:begin fn_3_1441C */
u8 fn_3_1441C(void) {
    return lbl_3_bss_A17A0.unk_1A == lbl_3_bss_A17A0.unk_18;
}
/* fzgx:end fn_3_1441C */

/* fzgx:begin fn_3_1443C */
u8 fn_3_1443C(void) {
    return lbl_3_bss_A17A0.unk_1A == lbl_3_bss_A17A0.unk_16;
}
/* fzgx:end fn_3_1443C */

/* fzgx:begin fn_3_1445C */
void fn_3_1445C(void) {
    s32 next;
    EmblemEditor *state2;
    s32 flags;

    if ((lbl_3_bss_A17A0.flags & 0x04000000) == 0) {
        if (fn_3_14600() != 0)
            return;
    } else {
        lbl_3_bss_A17A0.flags &= ~0x04000000;
    }

    flags = lbl_3_bss_A17A0.flags;
    flags |= 0x10000000;
    lbl_3_bss_A17A0.flags = flags;
    flags = lbl_3_bss_A17A0.unk_1A;
    next = flags;
    next = next + 1;
    if (0x80 == next)
        lbl_3_bss_A17A0.unk_1A = 0;
    else
        lbl_3_bss_A17A0.unk_1A = next;

    if (lbl_3_bss_A17A0.unk_1A == lbl_3_bss_A17A0.unk_16) {
        flags = lbl_3_bss_A17A0.unk_16 + 1;
        next = flags;
        if (0x80 == next)
            lbl_3_bss_A17A0.unk_16 = 0;
        else
            lbl_3_bss_A17A0.unk_16 = next;
    }

    if (lbl_3_bss_A17A0.unk_1A != lbl_3_bss_A17A0.unk_16)
        lbl_3_bss_A17A0.unk_16 = lbl_3_bss_A17A0.unk_1A;

    state2 = &lbl_3_bss_A17A0;
    if (state2->unk_18 == state2->unk_16) {
        state2->unk_18 = state2->unk_18 + 1;
    }

    if (state2->unk_18 == 0x7f)
        lbl_3_bss_A17A0.unk_18 = 0;

    if (lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].unk_C < 0x2000 &&
        lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].unk_C != 0)
        lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].flags = 0x20000000;

    lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].unk_6 = lbl_3_bss_A17A0.unk_10;
    lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].unk_7 = lbl_3_bss_A17A0.unk_12;
    lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].rgba = fn_3_17820();
    lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].unk_4 = fn_3_19C94();
    fn_80008BA8((void *)lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].unk_14, (void *)lbl_3_bss_A17A0.unk_20, 0x2000);
}
/* fzgx:end fn_3_1445C */

/* fzgx:begin fn_3_14600 */
u8 fn_3_14600(void) {
    u8 mode;

    mode = lbl_3_bss_A17A0.unk_1C;
    if (mode == 11 || mode == 16 || mode == 15) {
        return 0;
    }
    if (lbl_3_bss_A17A0.unk_10 == lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].unk_6 &&
        lbl_3_bss_A17A0.unk_12 == lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].unk_7 &&
        lbl_3_bss_A17A0.color.r == lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].color.r &&
        lbl_3_bss_A17A0.color.g == lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].color.g &&
        lbl_3_bss_A17A0.color.b == lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].color.b &&
        lbl_3_bss_A17A0.color.a == lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].color.a &&
        mode == lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].unk_4) {
        return 1;
    }
    return 0;
}
/* fzgx:end fn_3_14600 */

/* fzgx:begin fn_3_146BC */
void fn_3_146BC(u32 unused) {
}
/* fzgx:end fn_3_146BC */
