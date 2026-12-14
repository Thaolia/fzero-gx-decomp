/* PAL (GFZP01) code-only regional fragments of rel/customize/emblem.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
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


extern u32 lbl_3_bss_A1768;
extern uptr *lbl_3_bss_A176C;
extern uptr *lbl_3_bss_A1770;
extern uptr *lbl_3_bss_A1774;
extern u8 lbl_3_bss_A1778;
extern uptr lbl_3_bss_A177C;
extern uptr lbl_3_bss_A1780;
extern uptr *lbl_3_bss_A1784;
extern u32 lbl_3_bss_A1788;
extern u32 lbl_3_bss_A178C[3];
extern s32 lbl_3_bss_A1798;
extern u32 lbl_3_bss_A179C;
extern EmblemEditor lbl_3_bss_A17A0;
extern s16 lbl_3_bss_A17CC;
extern u8 lbl_3_bss_A17D0[2];
extern s16 lbl_3_bss_A17D2;
extern EmblemEntry lbl_3_bss_A17D4[128];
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
/* .bss objects in retail address order */
#pragma section RX ".fzgxpool"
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
__declspec(section ".fzgxpool") static void fzgx_bss_layout_0(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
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

/* fzgx:begin fn_3_13D98 */
u32 fn_3_13D98(const char *path, uptr *out) {
    LoadFile header;
    u8 buffer[0x2000] __attribute__((aligned(32)));
    u8 i;
#ifdef __MWERKS__
    u32 count;
#else
    u32 count = 0; /* retail returns whatever the register held when the file does not open */
#endif
    u32 size;

    if (fn_1_45730(path, &header) != 0) {
        size = fn_1_45B2C(&header);
        count = size >> 13;
        if (count >= 0xc2) {
            count = 0xc2;
        }
        if (size != 0) {
            for (i = 0; i < count; i++) {
                lbl_3_bss_A176C[i] = (uptr)fn_1_45D0(lbl_801A6410, 0x2000, "emblem.c", 0x23b);
                fn_80008BEC((void *)lbl_3_bss_A176C[i], 0, 0x2000);
                fn_1_458A0(&header, buffer, 0x2000, ((i << 13) + 0x1f) & ~0x1f);
                fn_80008BA8((void *)lbl_3_bss_A176C[i], buffer, 0x2000);
            }
            fn_1_45850(&header);
        }
    }
    return count;
}
/* fzgx:end fn_3_13D98 */

/* fzgx:begin fn_3_13EA4 */
u32 fn_3_13EA4(const char *path, uptr *output) {
    LoadFile header;
    u8 buffer[0x2000] __attribute__((aligned(32)));
    uptr *out;
    u8 i;
    u32 count;
    u32 limit;
    u32 size;

    out = output;
    count = 0;
    if (fn_1_45730(path, &header) != 0) {
        size = fn_1_45B2C(&header);
        limit = size >> 13;
        if (limit >= 0x2c) {
            limit = 0x2c;
        }
        if (size != 0) {
            for (i = 0; i < limit; i++) {
                if ((i == limit - 3 && fn_1_F7BE4(0x15) != 0) ||
                    (i == limit - 2 && fn_1_F7BE4(0x21) != 0) ||
                    (i == limit - 1 && fn_1_F7BE4(0x21) != 0) ||
                    (fn_1_F7BE4(i) != 0)) {
                    out[(u8)count] = (uptr)fn_1_45D0(lbl_801A6410, 0x2000, "emblem.c", 0x280);
                    fn_80008BEC((void *)out[(u8)count], 0, 0x2000);
                    fn_1_458A0(&header, buffer, 0x2000, ((i << 13) + 0x1f) & ~0x1f);
                    fn_80008BA8((void *)out[(u8)count], buffer, 0x2000);
                    count++;
                }
            }
        }
        fn_1_45850(&header);
    }
    return (u8)count;
}
/* fzgx:end fn_3_13EA4 */

/* fzgx:begin fn_3_14080 */
void fn_3_14080(void) {
    u8 i;
    EmblemEntry *entry;

    i = 0;
    lbl_3_bss_A1770 = (uptr *)fn_1_45D0(lbl_801A6410, 0x80 * sizeof(uptr), "emblem.c", 0x2d6);
    lbl_3_bss_A1774 = (uptr *)fn_1_45D0(lbl_801A6410, 0x80 * sizeof(uptr), "emblem.c", 0x2d7);
    for (; i < 0x80; i++) {
        lbl_3_bss_A1770[i] = (uptr)fn_1_45D0(lbl_801A6410, 0x2000, "emblem.c", 0x2db);
        lbl_3_bss_A1774[i] = 0;
        fn_80008BEC((void *)lbl_3_bss_A1770[i], 0, 0x2000);
        entry = lbl_3_bss_A17D4;
        entry += i;
        fn_80008BEC(entry, 0, sizeof(EmblemEntry));
        entry->unk_14 = lbl_3_bss_A1770[i];
        entry->unk_6 = 0x1f;
        entry->unk_7 = 0x1f;
        entry->rgba = fn_3_17820();
        entry->unk_10 = 0;
    }
}
/* fzgx:end fn_3_14080 */

/* fzgx:begin fn_3_142C4 */
void fn_3_142C4(void) {
    u8 i;

    for (i = 0; i < 0x80; i++) {
        if (lbl_3_bss_A1770[i] != 0) {
            fn_1_46B4(lbl_801A6410, (void *)lbl_3_bss_A1770[i], "emblem.c", 0x326);
            lbl_3_bss_A1770[i] = 0;
        }

        if (lbl_3_bss_A1774[i] != 0) {
            fn_1_46B4(lbl_801A6410, (void *)lbl_3_bss_A1774[i], "emblem.c", 0x32b);
            lbl_3_bss_A1774[i] = 0;
        }
    }

    if (lbl_3_bss_A1774 != 0) {
        fn_1_46B4(lbl_801A6410, lbl_3_bss_A1774, "emblem.c", 0x333);
        lbl_3_bss_A1774 = 0;
    }

    if (lbl_3_bss_A1770 != 0) {
        fn_1_46B4(lbl_801A6410, lbl_3_bss_A1770, "emblem.c", 0x339);
        lbl_3_bss_A1770 = 0;
    }
}
/* fzgx:end fn_3_142C4 */
