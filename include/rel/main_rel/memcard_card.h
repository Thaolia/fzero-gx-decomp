#ifndef REL_MAIN_REL_MEMCARD_CARD_H
#define REL_MAIN_REL_MEMCARD_CARD_H

#include "version.h"
#include "types.h"
#include "dolphin/card.h"
#include "layout_check.h"

/* Hand-owned: memcard.c's card records. The generated rel/main_rel/memcard.h declares
 * lbl_1_bss_716C8 with a fallback of the same layout under the guards below; include this
 * header first. */

/* One kind of save file (lbl_1_rodata_4AE0[6]); pointer-free, retail's layout everywhere. */
typedef struct MemcardKind {
    char name[31];
    u8 index;
    char file[28];
    u8 unk_3C;
    u8 unk_3D;
    u8 unk_3E;
    u8 caption; /* row of the caption table lbl_1_data_3B74C */
    u32 unk_40;
    s32 unk_44;
    s32 unk_48;
} MemcardKind;

/* The 0xF0-byte heap work object of one card operation (fn_1_4630(..., 0xF0, ...)). */
#ifndef FZGX_TYPEDEF_fn_1_AAB98_Obj
#define FZGX_TYPEDEF_fn_1_AAB98_Obj
typedef struct fn_1_AAB98_Obj {
    u8 unk_0; /* MemcardKind index */
    u8 unk_1;
    u16 unk_2;
    s32 unk_4;
    u32 unk_8;
    u32 unk_C;
    s32 unk_10;
    s32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    CARDStat unk_20;
    const MemcardKind *unk_8C;
    uptr unk_90;
    void *unk_94;
    char unk_98[0x20];
    u32 unk_B8;
    char unk_BC[0x20];
    void *unk_DC;
    s32 unk_E0;
    u32 unk_E4;
    u32 unk_E8;
    u32 unk_EC;
} fn_1_AAB98_Obj;
#endif

/* One file of a card's directory listing, lbl_1_bss_77380[card][file] (run-time memory, never
 * written to the card as such: info is a heap block of the file's data). */
#ifndef FZGX_TYPEDEF_McFile
#define FZGX_TYPEDEF_McFile
typedef struct McFile {
    u8 used;
    u8 type; /* MemcardKind index */
    u8 name[0x22];
    u32 size;
    u32 time; /* seconds */
    void *info;
} McFile;
#endif

/* The request handed to fn_1_AA6D8 and on to the lbl_1_data_3C630 handlers (0x24 bytes under MWCC;
 * callers clear it with sizeof). */
typedef struct MemcardRequest {
    u8 unk_0; /* MemcardKind index */
    u8 pad_1[3];
    u32 unk_4; /* initial work flags */
    void *unk_8; /* comment text copied into the save image */
    void *unk_C; /* data buffer, or the file list to fill */
    u32 unk_10; /* data size */
    char *unk_14; /* file name suffix */
    char *unk_18; /* second file name suffix */
    u8 pad_1C[4];
    u32 unk_20;
} MemcardRequest;

/* One memory card slot: lbl_1_bss_716C8[0] and [1] are channels 0 and 1, lbl_1_bss_71810 the
 * record used when no slot is selected. */
#ifndef FZGX_TYPEDEF_fn_1_AAB98_Entry
#define FZGX_TYPEDEF_fn_1_AAB98_Entry
typedef struct fn_1_AAB98_Entry {
    u8 unk_0;
    s8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u8 unk_4;
    u8 unk_5;
    u8 unk_6;
    u8 unk_7;
    s16 unk_8;
    s16 unk_A;
    void *unk_C;
    CARDFileInfo unk_10;
    fn_1_AAB98_Obj *unk_24;
    s8 unk_28;
    u8 pad_29;
    u8 unk_2A;
    s8 unk_2B;
    u8 unk_2C;
    u8 unk_2D;
    u8 pad_2E[2];
    s32 unk_30;
    f32 unk_34;
    f32 unk_38;
    s32 unk_3C;
    s32 unk_40;
    u8 pad_44[4];
    s64 unk_48;
    s32 unk_50;
    char unk_54[32];
    u8 pad_74[VERSION_SELECT(0x24, 0x24, 0x1C)]; /* GFZJ01 entries are 8 bytes shorter (0x98) */
    u64 unk_98;
} fn_1_AAB98_Entry;
#endif

CHECK_SIZE_FIXED(MemcardKind, 0x4C);
CHECK_OFFSET_FIXED(MemcardKind, unk_40, 0x40);
CHECK_SIZE(fn_1_AAB98_Obj, 0xF0);
CHECK_OFFSET(fn_1_AAB98_Obj, unk_20, 0x20);
CHECK_OFFSET(fn_1_AAB98_Obj, unk_8C, 0x8C);
CHECK_OFFSET(fn_1_AAB98_Obj, unk_90, 0x90);
CHECK_OFFSET(fn_1_AAB98_Obj, unk_94, 0x94);
CHECK_OFFSET(fn_1_AAB98_Obj, unk_98, 0x98);
CHECK_OFFSET(fn_1_AAB98_Obj, unk_BC, 0xBC);
CHECK_OFFSET(fn_1_AAB98_Obj, unk_DC, 0xDC);
CHECK_OFFSET(fn_1_AAB98_Obj, unk_E8, 0xE8);
CHECK_SIZE(McFile, 0x30);
CHECK_OFFSET(McFile, size, 0x24);
CHECK_OFFSET(McFile, info, 0x2C);
CHECK_SIZE(MemcardRequest, 0x24);
CHECK_OFFSET(MemcardRequest, unk_C, 0xC);
CHECK_OFFSET(MemcardRequest, unk_14, 0x14);
CHECK_OFFSET(MemcardRequest, unk_20, 0x20);
CHECK_SIZE(fn_1_AAB98_Entry, VERSION_SELECT(0xA0, 0xA0, 0x98));
CHECK_OFFSET(fn_1_AAB98_Entry, unk_C, 0xC);
CHECK_OFFSET(fn_1_AAB98_Entry, unk_10, 0x10);
CHECK_OFFSET(fn_1_AAB98_Entry, unk_24, 0x24);
CHECK_OFFSET(fn_1_AAB98_Entry, unk_2A, 0x2A);
CHECK_OFFSET(fn_1_AAB98_Entry, unk_30, 0x30);
CHECK_OFFSET(fn_1_AAB98_Entry, unk_48, 0x48);
CHECK_OFFSET(fn_1_AAB98_Entry, unk_50, 0x50);
CHECK_OFFSET(fn_1_AAB98_Entry, unk_54, 0x54);
CHECK_OFFSET(fn_1_AAB98_Entry, unk_98, VERSION_SELECT(0x98, 0x98, 0x90));

extern McFile lbl_1_bss_77380[2][128];
extern fn_1_AAB98_Entry lbl_1_bss_716C8[2];
extern fn_1_AAB98_Entry lbl_1_bss_71810;

#endif
