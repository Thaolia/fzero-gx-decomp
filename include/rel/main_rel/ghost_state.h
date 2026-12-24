#ifndef REL_MAIN_REL_GHOST_STATE_H
#define REL_MAIN_REL_GHOST_STATE_H

#include "types.h"
#include "layout_check.h"
#include "version.h"

/* lbl_1_bss_7C94C's run after its first word; GFZJ01 places it after arr_1828 */
#define GHOST_RUN_17D0 \
    u16 unk_17D0; \
    u16 unk_17D2; \
    u16 unk_17D4; \
    u16 unk_17D6; \
    u16 unk_17D8; \
    u8 pad_17DA[0x2]; \
    u32 unk_17DC; \
    u32 unk_17E0; \
    u32 unk_17E4; \
    u32 unk_17E8; \
    u32 unk_17EC; \
    u8 unk_17F0; \
    u8 unk_17F1; \
    u8 unk_17F2; \
    u8 unk_17F3; \
    u8 unk_17F4; \
    u8 unk_17F5; \
    u8 unk_17F6; \
    u8 unk_17F7; \
    u8 unk_17F8; \
    u8 unk_17F9; \
    u8 unk_17FA; \
    u8 unk_17FB; \
    u8 unk_17FC; \
    u8 unk_17FD; \
    u8 unk_17FE; \
    u8 pad_17FF[0x1];

/* Hand-owned: the .bss of ghost.c's retail TU, 0x7B180-0x7EFCF (lbl_1_bss_7B180 .. lbl_1_bss_7ED58).
 * Retail defines every object separately (src/rel/main_rel/data/lbl_1_bss_7*.c) and ghost.c's
 * functions address them off one section base: its views run from &lbl_1_bss_7B180 over the whole
 * block, and the matching build's per-function copies are bound to the retail addresses. Outside
 * MWCC lbl_1_bss_7B180 is one GhostBssState: every other name of the block, view and copy is #defined
 * to its members, and byte offsets from the base go through GHOST_OFS(), since the pointers below
 * (heap blocks, the recorded ghosts' tables, the record cursor) widen on LP64.
 *
 * Members are named by their retail offset from lbl_1_bss_7B180; the comments name the retail
 * object each run starts. */
/* lbl_1_bss_7ECB4: the memory card request fn_1_EF768 hands fn_1_C0510 (memcard.c) */
typedef struct GhostCardRequest {
    u32 unk_0;
    u8 unk_4;
    u8 pad_5[0x3];
    uptr unk_8;   /* buffer: the save block in lbl_1_bss_7B19C */
    u32 unk_C;    /* its size */
    u32 unk_10;
    s8 unk_14;
    u8 pad_15[0x1];
    s16 unk_16;
    u8 pad_18[0x30];
} GhostCardRequest;

#ifdef __MWERKS__
#define GHOST_STATE_TAG GhostStateLayout
#else
#define GHOST_STATE_TAG GhostBss
#endif
typedef struct GHOST_STATE_TAG {
    /* lbl_1_bss_7B180 */
    u32 unk_0;
    u32 unk_4;
    /* lbl_1_bss_7B188 */
    u32 unk_8;
    u32 unk_C;
    /* lbl_1_bss_7B190 */
    u32 unk_10;
    u32 unk_14;
    /* lbl_1_bss_7B198 */
    u32 unk_18;
    /* lbl_1_bss_7B19C */
    uptr unk_1C;  /* fn_1_EF768: the 0x3EA8-byte save block (records + replay table) */
    u32 unk_20;
    /* lbl_1_bss_7B1A4 */
    u32 unk_24;
    u8 pad_28[0x4];
    /* lbl_1_bss_7B1AC: 127 0x28-byte ghost records */
    u8 arr_2C[0x1];
    u8 unk_2D;
    u8 unk_2E;
    u8 unk_2F;
    u8 arr_30[0x1];
    u8 unk_31;
    u8 unk_32;
    u8 unk_33;
    u8 arr_34[0x1];
    u8 unk_35;
    u8 unk_36;
    u8 pad_37[0x1];
    u32 unk_38;
    u32 unk_3C;
    u32 unk_40;
    u8 arr_44[0x4];
    u32 unk_48;
    u32 unk_4C;
    u8 arr_50[0x1];
    u8 unk_51;
    u16 unk_52;
    u8 arr_54[0x13B0];
    /* lbl_1_bss_7C584: the replay data of each record, then ten per-player tables */
    void *unk_1404[127];
    f32 *unk_1600[5];
    f32 *unk_1614[5];
    f32 *unk_1628[5];
    f32 *unk_163C[5];
    u8 *unk_1650[5];
    s16 *unk_1664[5];
    u8 *unk_1678[5];
    s8 *unk_168C[5];
    u16 *unk_16A0[5];
    uptr unk_16B4;
    uptr arr_16B8[4];
    /* lbl_1_bss_7C848 */
    u32 unk_16C8;
    u8 unk_16CC;
    u8 pad_16CD[0x3];
    /* lbl_1_bss_7C850 */
    u32 unk_16D0;
    u32 unk_16D4;
    u32 unk_16D8;
    /* lbl_1_bss_7C85C */
    u32 unk_16DC;
    u8 unk_16E0;
    u8 pad_16E1[0x3];
    void *unk_16E4;  /* the 0x119400-byte record buffer */
    uptr unk_16E8;   /* the 0x1C200-byte lap marks */
    f32 *unk_16EC[5];
    f32 *unk_1700[5];
    f32 *unk_1714[5];
    void *unk_1728[5];
    s32 unk_173C;
    s32 unk_1740;
    uptr unk_1744;  /* heap handles of fn_1_E9770's a and b */
    uptr unk_1748;
    u8 unk_174C;
    u8 unk_174D;
    u8 unk_174E;
    u8 pad_174F[0x1];
    void *unk_1750;  /* the loaded staff/story ghost file */
    u8 unk_1754;
    u8 pad_1755[0x3];
    f32 unk_1758;
    f32 unk_175C;
    f32 unk_1760;
    u8 pad_1764[0x30];
    /* lbl_1_bss_7C914 */
    void *unk_1794[5];
    void *unk_17A8[5];
    u32 unk_17BC;
    u32 unk_17C0;
    u32 unk_17C4;
    /* lbl_1_bss_7C948 */
    u32 unk_17C8;
    /* lbl_1_bss_7C94C */
    u32 unk_17CC;
#if !(defined(__MWERKS__) && VERSION == VERSION_JPN)
    GHOST_RUN_17D0
#endif
    u16 unk_1800;
    u8 arr_1802[0xA];
    u8 arr_180C[0x14];
    u32 unk_1820;
    u32 unk_1824;
    u8 arr_1828[0x10];
#if defined(__MWERKS__) && VERSION == VERSION_JPN
    GHOST_RUN_17D0  /* GFZJ01 keeps this 0x30-byte run here */
#endif
    u16 unk_1838;
    s16 unk_183A;
    u32 unk_183C;
    u8 pad_1840[0x18];
    u8 arr_1858[0x80];
    /* lbl_1_bss_7CA58 */
    u8 arr_18D8[0x30];
    u8 arr_1908[0xC0];
    u8 arr_19C8[0x620];
    u32 unk_1FE8;
    u16 unk_1FEC;
    u8 pad_1FEE[0x76];
    u32 unk_2064;
    u32 unk_2068;
    u32 unk_206C;
    u8 pad_2070[0x64];
    u8 arr_20D4[0x60];
    u8 arr_2134[0xB4];
    f32 unk_21E8;
    u8 pad_21EC[0x20];
    f32 unk_220C;
    u8 pad_2210[0x24D];
    u8 unk_245D;
    u8 pad_245E[0x140A];
    /* lbl_1_bss_7E9E8 */
    u8 arr_3868[0x10];
    u32 unk_3878;
    u32 unk_387C;
    /* lbl_1_bss_7EA00 */
    u8 unk_3880;
    u8 pad_3881[0x3];
    u32 unk_3884;
    u32 unk_3888;
    u8 unk_388C;
    u8 pad_388D[0x3];
    u32 unk_3890;
    u32 unk_3894;
    uptr unk_3898;
    f32 unk_389C;
    f32 unk_38A0;
    u8 unk_38A4;
    u8 unk_38A5;
    u8 unk_38A6;
    u8 pad_38A7[0x1];
    u32 unk_38A8;
    uptr unk_38AC;  /* record cursor in unk_16E4 */
    uptr unk_38B0;  /* lap mark cursor in unk_16E8 */
    u32 unk_38B4;
    /* lbl_1_bss_7EA38 */
    u32 unk_38B8;
    f32 unk_38BC;
    u32 unk_38C0;
    u8 arr_38C4[0x30];
    u8 arr_38F4[0xC0];
    u32 unk_39B4;
    u32 unk_39B8;
    u32 unk_39BC;
    u8 arr_39C0[0x30];
    u32 unk_39F0;
    u8 arr_39F4[0x10];
    u8 arr_3A04[0x30];
    u8 arr_3A34[0xC0];
    u8 arr_3AF4[0xC];
    u8 arr_3B00[0x30];
    u32 unk_3B30;
    /* lbl_1_bss_7ECB4 */
    GhostCardRequest unk_3B34;
    /* lbl_1_bss_7ECFC */
    u32 unk_3B7C;
    u8 arr_3B80[0x58];
    /* lbl_1_bss_7ED58 */
    u32 unk_3BD8;
    u32 arr_3BDC[157];
} GhostBssState;

/* A member's offset from lbl_1_bss_7B180: retail's under MWCC, the host's elsewhere. */
#define GHOST_OFS(member) LAYOUT_OFFSETOF(GhostBssState, member)
#define GHOST_SIZE(member) sizeof(((GhostBssState *)0)->member)

CHECK_OFFSET(GhostBssState, unk_1C, 0x1C);
CHECK_OFFSET(GhostBssState, unk_24, 0x24);
CHECK_OFFSET(GhostBssState, arr_2C, 0x2C);
CHECK_OFFSET(GhostBssState, unk_1404, 0x1404);
CHECK_OFFSET(GhostBssState, unk_1600, 0x1600);
CHECK_OFFSET(GhostBssState, unk_16B4, 0x16B4);
CHECK_OFFSET(GhostBssState, unk_16C8, 0x16C8);
CHECK_OFFSET(GhostBssState, unk_16D0, 0x16D0);
CHECK_OFFSET(GhostBssState, unk_16DC, 0x16DC);
CHECK_OFFSET(GhostBssState, unk_16E4, 0x16E4);
CHECK_OFFSET(GhostBssState, unk_173C, 0x173C);
CHECK_OFFSET(GhostBssState, unk_1750, 0x1750);
CHECK_OFFSET(GhostBssState, unk_1794, 0x1794);
CHECK_OFFSET(GhostBssState, unk_17C8, 0x17C8);
CHECK_OFFSET(GhostBssState, unk_17CC, 0x17CC);
CHECK_OFFSET(GhostBssState, arr_18D8, 0x18D8);
CHECK_OFFSET(GhostBssState, arr_3868, 0x3868);
/* The five 0x620-byte player records (views of arr_19C8 in ghost.c; the members named inside them are
 * those records' fields) hold no pointer, so the run keeps retail's distances on every target. */
typedef char ghost_records_span_check
    [(LAYOUT_OFFSETOF(GhostBssState, arr_3868) - LAYOUT_OFFSETOF(GhostBssState, arr_19C8) == 0x3868 - 0x19C8) ? 1 : -1];
CHECK_OFFSET(GhostBssState, unk_3880, 0x3880);
CHECK_OFFSET(GhostBssState, unk_3898, 0x3898);
CHECK_OFFSET(GhostBssState, unk_38AC, 0x38AC);
CHECK_OFFSET(GhostBssState, unk_38B8, 0x38B8);
CHECK_OFFSET(GhostBssState, unk_3B34, 0x3B34);
CHECK_OFFSET(GhostCardRequest, unk_14, 0x14);
CHECK_SIZE(GhostCardRequest, 0x48);
CHECK_OFFSET(GhostBssState, unk_3B7C, 0x3B7C);
CHECK_OFFSET(GhostBssState, unk_3BD8, 0x3BD8);
CHECK_SIZE(GhostBssState, 0x3E50);

#ifndef __MWERKS__
#include "fzgx_interior.h"
/* The block under a name that no file-local view macro of lbl_1_bss_7B180 captures. */
FZGX_OWNER(lbl_1_bss_7B180);
#define GHOST_BSS (*(GhostBssState *)lbl_1_bss_7B180__fzgx_owner)
#endif

#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: under MWCC globals.h's declaration is the ghost
 * block seen from its base as 0x3BDC bytes; MWCC schedules the base-relative accesses by that
 * declared object. */
struct GhostBss {
    u8 bytes[0x3BDC];
};
#endif

#endif  // REL_MAIN_REL_GHOST_STATE_H
