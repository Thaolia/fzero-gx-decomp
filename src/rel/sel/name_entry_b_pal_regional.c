/* PAL (GFZP01) regional fragments of rel/sel/name_entry_b.c: the USA blocks with the values the PAL retail object carries (data layout offsets,
   source line numbers of assert calls, symbol names of PAL's own data). USA does not build this file. */
#include "types.h"
#include "rel/sel/globals.h"
#include "rel/sel/name_entry.h"
#ifndef __MWERKS__
/* sel_static_disp_bss.h: the objects 0x8E51D..0x8E594 are members of lbl_1_bss_8E518 */
#include "rel/main_rel/sel_static_disp_bss.h"
#endif


extern void fn_1_48140(int value);
extern u8 fn_1_B7C00(void);
extern u8 fn_10_26434(void);
extern void fn_10_26554(void);
extern void fn_1_14BD94(void *);
extern void fn_10_26424(void);
extern u16 lbl_1_bss_9F8[40];
extern u8 lbl_1_bss_8B3A0[0x9f];
extern void fn_1_A2D84(u32);
extern void fn_1_14BCBC(void *, u8);
#ifdef __MWERKS__
extern u8 lbl_1_bss_8E51D;
#else
#define lbl_1_bss_8E51D (lbl_1_bss_8E518.unk_8E51D)
#endif
extern u8 lbl_1_data_2B0D4[];
extern u8 lbl_1_data_2B144[];
extern s16 fn_1_12EF24(s16, s16);
extern s32 fn_1_F89E4(u8);
extern void fn_1_14A1AC(u8);
extern void fn_1_14BC40(void);
extern void fn_1_1554D0(void);
extern void fn_1_1555B0(u8);
extern void fn_1_47F74(s32);
extern void fn_1_15555C(void);
extern void fn_1_14BD74(void);
extern s32 lbl_801A66B4;
extern void fn_1_49410(void);
extern void fn_1_4955C(f32, f32);
extern void fn_1_4954C(f32);
extern void fn_1_495C8(u8);
extern void fn_1_495B0(u32);
extern void fn_1_49590(f32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4D494(void);
extern void fn_1_4AE0C(const char *, ...);
#ifdef __MWERKS__
extern void fzgx_pool_use(void *);
#endif

#include "types.h"

typedef struct {
    u8 pad[0x8c];
    s16 value;
} fn_10_25E1C_NameEntryState;

typedef struct {
    s16 v[14];
} fn_10_25E1C_SndTable;

extern fn_10_25E1C_SndTable lbl_10_rodata_1D70;
extern u8 lbl_10_bss_55CE0;
extern u8 lbl_10_bss_55CE1;

/* fzgx:begin fn_10_25E1C */
void fn_10_25E1C(void) {
    fn_10_25E1C_NameEntryState *state = &(*(fn_10_25E1C_NameEntryState *)&lbl_1_bss_8B3A0);
    s32 i;
    s16 result;

    for (i = 0; i < 6; i++) {
        result = fn_1_12EF24(state->value, i);
        if (state->value == 5) {
            if (i == 5) {
                if (fn_1_F89E4(0) == 0) {
                    goto set_neg; // shared tail: retail merges both -1 arms
                }
            }
            if (i != 5) {
                if (fn_1_F89E4((i + 1)) == 0) {
                    goto set_neg; // shared tail: retail merges both -1 arms
                }
            }
            goto after_neg; // skip the merged -1 arm
        set_neg:
            result = -1;
        after_neg: ;
        }
        if (result != -1) {
            break;
        }
    }

    if (result != -1) {
        lbl_10_bss_55CE0 = result;
    } else {
        lbl_10_bss_55CE0 = fn_1_12EF24(state->value, 0);
    }

    fn_1_14A1AC(lbl_1_bss_8E51D);
    fn_1_14BC40();
    fn_1_1554D0();
    fn_1_1555B0(lbl_10_bss_55CE0);
    fn_1_47F74(0x91);
    fn_1_47F74(0x97);
    fn_1_47F74(0x99);

    for (i = 0; i < 6; i++) {
        result = fn_1_12EF24(state->value, i);
        if (result != -1) {
            u8 key = lbl_1_data_2B0D4[result];
            fn_10_25E1C_SndTable table = lbl_10_rodata_1D70;
            s16 index = lbl_1_data_2B144[key] - 1;

            if ((((u32)index > 13) ? 0 : (index >= 0)) && table.v[index] != -1) {
                fn_1_47F74(table.v[index]);
            }
        }
    }
    lbl_10_bss_55CE1 = 0;
}
/* fzgx:end fn_10_25E1C */

/* fzgx:begin fn_10_26000 */
u8 fn_10_26000(void) {
    u8 result;
    u16 flags;

    if (fn_1_B7C00()) {
        return 0;
    }

    if (lbl_10_bss_55CE1 != 0) {
        result = fn_10_26434();
        if (result == 1) {
            fn_10_26554();
            fn_1_14BD94(&lbl_10_bss_55CE0);
        }
        if (result != 0) {
            lbl_10_bss_55CE1 = 0;
        }
        return result;
    }

    flags = lbl_1_bss_9F8[4];
    if (((flags >> 11) & 1) != 0) {
        // fzgx-allow: A1 target hardware address
        fn_1_A2D84(0xA9011100);
        fn_10_26424();
        lbl_10_bss_55CE1 = 1;
    }
    fn_1_14BCBC(&lbl_10_bss_55CE0, lbl_1_bss_8B3A0[0x9e]);
    return 0;
}
/* fzgx:end fn_10_26000 */

/* fzgx:begin fn_10_260D4 */
typedef struct {
    u8 pad[0x8c];
    s16 value;
} fn_10_260D4_NameEntryState;

typedef struct {
    s16 v[14];
} fn_10_260D4_SndTable;

extern fn_10_260D4_SndTable lbl_10_rodata_1D8C;


void fn_10_260D4(void) {
    fn_10_260D4_NameEntryState *state = &(*(fn_10_260D4_NameEntryState *)&lbl_1_bss_8B3A0);
    s32 i;

    for (i = 5; i >= 0; i--) {
        s16 result = fn_1_12EF24(state->value, i);
        if (result != -1) {
            u8 key = lbl_1_data_2B0D4[result];
            fn_10_260D4_SndTable table = lbl_10_rodata_1D8C;
            s16 index = lbl_1_data_2B144[key] - 1;

            if ((((u32)index > 13) ? 0 : (index >= 0)) && table.v[index] != -1) {
                fn_1_48140(table.v[index]);
            }
        }
    }
    fn_1_48140(0x99);
    fn_1_48140(0x97);
    fn_1_48140(0x91);
    fn_1_15555C();
    fn_1_14BD74();
}
/* fzgx:end fn_10_260D4 */

/* fzgx:begin fn_10_261E4 */
typedef struct { u8 r, g, b, a; } Sig_fn_800081C8_Color;
typedef Sig_fn_800081C8_Color Color;

extern Color fn_800081C8(Color, Color, f32);
extern void fn_1_49514(Color);
extern void fn_1_4D4C8(Color, f32, f32);
extern void fn_1_49528(Color);

/*
 * Layout stand-in for the TU's .data block at lbl_10_data_6A48: the erase-dialog
 * strings and the per-language pointer tables (question, YES, NO). The pointer
 * tables are relocations in retail; here they are zero words so the private
 * section's bytes can be proven equal and bound to the retail objects at submit.
 */
#pragma explicit_zero_data on
static char fn_10_25E1C__fzgx_pool_sQuestionEn[32] = "OK to erase this course record?";
static char fn_10_25E1C__fzgx_pool_sQuestionGe[24] = "Streckenrekord l\xf6schen?";
static char fn_10_25E1C__fzgx_pool_sQuestionFr[48] = "Voulez-vous effacer le\ntemps de cette course?";
static char fn_10_25E1C__fzgx_pool_sQuestionSp[44] = "\xbf" "Quieres borrar el\nr\xe9" "cord de este circuito?";
static char fn_10_25E1C__fzgx_pool_sQuestionIt[36] = "Cancellare il record\ndella pista?";
static char fn_10_25E1C__fzgx_pool_sQuestionJp[52] =
    "\x82\xb1\x82\xcc\x83R\x81[\x83X\x82\xcc\x83\x8c\x83R\x81[\x83h\x82\xf0\x0a"
    "\x83N\x83\x8a\x83\x41\x82\xb5\x82\xc4\x82\xe0\x82\xe6\x82\xeb\x82\xb5\x82\xa2\x82\xc5\x82\xb7\x82\xa9?";
#ifdef __MWERKS__
static char *fn_10_25E1C__fzgx_pool_sEraseQuestion[6] = {0};
#endif
static char fn_10_25E1C__fzgx_pool_sYesEn[4] = "YES";
static char fn_10_25E1C__fzgx_pool_sYesGe[4] = "JA";
static char fn_10_25E1C__fzgx_pool_sYesFr[4] = "OUI";
static char fn_10_25E1C__fzgx_pool_sYesSp[4] = "S\xcd";
static char fn_10_25E1C__fzgx_pool_sYesJp[8] = "\x82\xcd\x82\xa2";
#ifdef __MWERKS__
static char *fn_10_25E1C__fzgx_pool_sEraseYes[6] = {0};
#else
/* PAL retail .data 0x6F3C (relocations): the USA table (lbl_10_data_6B68) holds the English text for every language, so the host builds the PAL one. Spanish and Italian share one string. */
static char *fn_10_25E1C__fzgx_pool_sEraseYes[6] = {
    fn_10_25E1C__fzgx_pool_sYesEn, fn_10_25E1C__fzgx_pool_sYesGe, fn_10_25E1C__fzgx_pool_sYesFr,
    fn_10_25E1C__fzgx_pool_sYesSp, fn_10_25E1C__fzgx_pool_sYesSp, fn_10_25E1C__fzgx_pool_sYesJp,
};
#endif
static char fn_10_25E1C__fzgx_pool_sNoEn[4] = "NO";
static char fn_10_25E1C__fzgx_pool_sNoGe[8] = "NEIN";
static char fn_10_25E1C__fzgx_pool_sNoFr[4] = "NON";
static char fn_10_25E1C__fzgx_pool_sNoJp[8] = "\x82\xa2\x82\xa2\x82\xa6";
#ifdef __MWERKS__
static char *fn_10_25E1C__fzgx_pool_sEraseNo[6] = {0};
#else
/* PAL retail .data 0x6F6C (relocations): Spanish and Italian show the English NO. */
static char *fn_10_25E1C__fzgx_pool_sEraseNo[6] = {
    fn_10_25E1C__fzgx_pool_sNoEn, fn_10_25E1C__fzgx_pool_sNoGe, fn_10_25E1C__fzgx_pool_sNoFr,
    fn_10_25E1C__fzgx_pool_sNoEn, fn_10_25E1C__fzgx_pool_sNoEn, fn_10_25E1C__fzgx_pool_sNoJp,
};
#endif
#pragma explicit_zero_data reset

/* Literal-pool primer: reproduces the order of the TU's shared .rodata pool. */
#ifdef __MWERKS__
#pragma section RX ".fzgxpool"
__declspec(section ".fzgxpool") void fzgx_pool_fn_10_261E4(s32 x) {
    s16 t0[14] = {0xB5, 0xB6, 0xAD, 0xB3, 0xB8, 0xB2, 0xB1, 0xAE, 0xB4, 0xB9, 0xB0, 0xAF, 0xB7, -1};
    s16 t1[14] = {0xB5, 0xB6, 0xAD, 0xB3, 0xB8, 0xB2, 0xB1, 0xAE, 0xB4, 0xB9, 0xB0, 0xAF, 0xB7, -1};
    fzgx_pool_use(t0);
    fzgx_pool_use(t1);
    fzgx_pool_use(fn_10_25E1C__fzgx_pool_sEraseQuestion);
    fn_1_4955C(320.0f, 240.0f);
    fn_1_4955C(0.1f, 400.0f);
    fn_1_4955C(200.0f, 13.0f);
    fn_1_4955C(26.0f, 1.5f);
    fn_1_4955C(0.75f, 0.09f);
    fn_1_4955C(0.5f, -1.0f);
    fn_1_4955C(8.0f, 0.0f);
    fn_1_4954C(x);
}
#endif

void fn_10_261E4(s32 arg0, u8 arg1) {
    Color col = fn_800081C8((Color){0xA0, 0x50, 0x50, 0x00}, (Color){0xA0, 0xA0, 0xA0, 0x00}, 1.0f);

    fn_1_49410();
    fn_1_4955C(0.75f, 0.75f);
    fn_1_4954C(0.09f);
    fn_1_495C8(9);
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_496FC(288.0f, arg0);
    fn_1_495C8(10);
    if (!arg1) {
        fn_1_4D494();
        fn_1_49514((Color){0xFF, 0xFF, 0xFF, 0x00});
        fn_1_4AE0C("%s", fn_10_25E1C__fzgx_pool_sEraseYes[(*(u32 *)&lbl_801A66B4)]);
        fn_1_4D4C8(col, 0.09f, 10.0f);
    } else {
        fn_1_49514((Color){0x70, 0x70, 0x70, 0x00});
        fn_1_49528((Color){0x00, 0x00, 0x00, 0x00});
        fn_1_4AE0C("%s", fn_10_25E1C__fzgx_pool_sEraseYes[(*(u32 *)&lbl_801A66B4)]);
    }
    fn_1_496FC(352.0f, arg0);
    fn_1_495C8(8);
    if (!arg1) {
        fn_1_49514((Color){0x70, 0x70, 0x70, 0x00});
        fn_1_49528((Color){0x00, 0x00, 0x00, 0x00});
        fn_1_4AE0C("%s", fn_10_25E1C__fzgx_pool_sEraseNo[(*(u32 *)&lbl_801A66B4)]);
    } else {
        fn_1_4D494();
        fn_1_49514((Color){0xFF, 0xFF, 0xFF, 0x00});
        fn_1_4AE0C("%s", fn_10_25E1C__fzgx_pool_sEraseNo[(*(u32 *)&lbl_801A66B4)]);
        fn_1_4D4C8(col, 0.09f, 10.0f);
    }
}
/* fzgx:end fn_10_261E4 */

/* fzgx:begin fn_10_26424 */
void fn_10_26424(void);
extern u16 lbl_1_bss_9F8[40];
extern u8 lbl_1_bss_8B3A0[0x9f];
extern void fn_1_A2D84(u32);
extern void fn_1_14BCBC(void *, u8);
#ifdef __MWERKS__
extern u8 lbl_1_bss_8E51D;
#else
#define lbl_1_bss_8E51D (lbl_1_bss_8E518.unk_8E51D)
#endif
extern u8 lbl_1_data_2B0D4[];
extern u8 lbl_1_data_2B144[];
extern s16 fn_1_12EF24(s16, s16);
extern s32 fn_1_F89E4(u8);
extern void fn_1_14A1AC(u8);
extern void fn_1_14BC40(void);
extern void fn_1_1554D0(void);
extern void fn_1_1555B0(u8);
extern void fn_1_47F74(s32);
extern void fn_1_15555C(void);
extern void fn_1_14BD74(void);
extern s32 lbl_801A66B4;
extern void fn_1_49410(void);
extern void fn_1_4955C(f32, f32);
extern void fn_1_4954C(f32);
extern void fn_1_495C8(u8);
extern void fn_1_495B0(u32);
extern void fn_1_49590(f32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4D494(void);
extern void fn_1_4AE0C(const char *, ...);
#ifdef __MWERKS__
extern void fzgx_pool_use(void *);
#endif

void fn_10_26424(void) {
    lbl_10_bss_55CE2 = 1;
}
/* fzgx:end fn_10_26424 */

/* fzgx:begin fn_10_26434 */
typedef struct SelState {
    u8 pad0[8];
    u16 flags8;
    u8 padA[6];
    u16 flags10;
    u16 flags12;
} SelState;



u8 fn_10_26434(void) {
    if (((*(SelState *)&lbl_1_bss_9F8).flags10 & 1) ||
        ((*(SelState *)&lbl_1_bss_9F8).flags12 & 1)) {
        if (lbl_10_bss_55CE2 == 1) {
            lbl_10_bss_55CE2 = 0;
            fn_1_A2D84(0xA9011300);
        }
    }

    if (((((*(SelState *)&lbl_1_bss_9F8).flags10 >> 1) & 1)) ||
        ((((*(SelState *)&lbl_1_bss_9F8).flags12 >> 1) & 1))) {
        if (lbl_10_bss_55CE2 == 0) {
            lbl_10_bss_55CE2 = 1;
            fn_1_A2D84(0xA9011300);
        }
    }

    if ((((*(SelState *)&lbl_1_bss_9F8).flags8 >> 8) & 1)) {
        fn_1_A2D84(0xA9011100);
        if (lbl_10_bss_55CE2 == 0) {
            return 1;
        }
        if (lbl_10_bss_55CE2 == 1) {
            return 2;
        }
    }

    if ((((*(SelState *)&lbl_1_bss_9F8).flags8 >> 9) & 1)) {
        fn_1_A2D84(0xA9011000);
        return 2;
    }

    return 0;
}
/* fzgx:end fn_10_26434 */
