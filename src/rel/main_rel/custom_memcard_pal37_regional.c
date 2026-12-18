/* PAL (GFZP01) code-only regional fragments of rel/main_rel/custom_memcard.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
#include "fzgx_layout.h"
#include "layout_check.h"
#include "rel/customize/customize_slot.h"
#include "game/main_rel/car_types.h"
#include "rel/main_rel/memcard_card.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/game_link.h"
#include "rel/main_rel/custom_memcard.h"
#include "fzgx_interior.h"
#include "rel/main_rel/rob_offsets.h"
#include "rel/main_rel/rob_size.h"
#include "rel/main_rel/memcard_task.h"
#include "rel/main_rel/archive.h"
/* fn_1_130EE8..fn_1_131194 (the tail of the former archive.c) take their declarations from archive.h */
#define ARCHIVE_C_PROLOGUE
extern uptr fn_1_435C(uptr);
extern void OSPanic(const char *arg0, s32 arg1, const char *arg2, ...);
extern void fn_80008BEC(void *dst, s32 value, u32 size);
extern u32 lbl_801A6410;
extern u8 fn_1_B7C00(void);
extern s32 fn_1_B7CD4(void);
extern s32 fn_1_B7C5C(void);
extern void OSReport(const char* format, ...);
extern void fn_1_46B4(u32 arg0, void* arg1, u8* arg2, s32 arg3);
extern void fn_80008BA8(void*, void*, s32);
#ifdef __MWERKS__
extern u32 lbl_1_bss_8CA6C[1605];
#endif
extern void fn_1_1324C4(void *arg0);
extern void fn_1_132774(void *arg0);
extern u32 lbl_801A6410;
extern void OSReport(const char* format, ...);
extern u8 lbl_1_data_41930[0x10];
#pragma explicit_zero_data on
extern u8 lbl_1_data_41930[0x10];
#pragma explicit_zero_data reset

#include "types.h"
#include "rel/main_rel/memcard_task.h"
struct fn_1_130EE8_lbl_1_bss_8CA40 {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    u32 unk_28;
};
extern s32 fn_1_3F8C(char *name, void *func, void *arg, u32 priority);
#ifndef ARCHIVE_C_PROLOGUE
#ifdef __MWERKS__
extern struct fn_1_130EE8_lbl_1_bss_8CA40 lbl_1_bss_8CA40;
#endif
extern uptr fn_1_435C(uptr);
extern u32 lbl_1_data_40E7C;
extern u32 lbl_1_data_40E90;
#endif
extern void fn_1_130F98(void);
extern void fn_1_131000(void);
void fn_1_130EE8(uptr arg0, uptr arg1);
#include "types.h"
#include "fzgx_ppcfp_expr.h"
#include "rel/main_rel/memcard_card.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/rob_size.h"
#include "rel/main_rel/rob_offsets.h"
#include "rel/main_rel/archive.h"
#include "rel/main_rel/loadfile.h"
#include "dolphin/hw_regs.h"
#include "psvec.h"
#include "dolphin/os/OSTime.h"
#include "fzgx_interior.h"
#include "fzgx_endian.h"
#include "rel/main_rel/game_mode.h"
#include "rel/main_rel/memcard_task.h"
#include "rel/main_rel/archive_state.h"
#include "rel/main_rel/car_panel.h"
#include "game/main_rel/car_types.h"
#include "rel/main_rel/game_link.h"
#define ARCHIVE_C_PROLOGUE
typedef unsigned char u8;
#ifdef __MWERKS__
#endif
#define ARC_FILE_INFO_SIZE (8 + sizeof(void *))
extern void fn_1_426C(u32 arg0);
extern void fn_1_C2454(void);
extern s32 fn_1_C24A4(void);
extern u8 fn_1_B7C00(void);
#ifdef __MWERKS__
extern s32 lbl_1_bss_8CA44[10];
#endif
extern uptr fn_1_435C(uptr value);
extern void fn_1_130F98(void);
extern void fn_1_131000(void);
void fn_1_130F98(void);
void fn_1_131000(void);
void fn_1_131004(void);
void fn_1_131050(void *value, u32 state);
void fn_1_131084(void *arg0, u32 arg1);
void fn_1_1310B8(void);
s32 fn_1_1310E0(void);
void fn_1_1310FC(void);
void fn_1_131154(void);
#include "types.h"
#include "rel/main_rel/memcard_card.h"
#include "dolphin/os/OSTime.h"
#include "rel/main_rel/memcard_task.h"
typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    uptr unk_0C;
    u8 pad_10[8];
    uptr unk_18;
    u8 pad_1C[0x18];
    char unk_34[0x1C];
} MemcardState;
typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;  /* OSCalendarTime is 40 bytes */
} CalTime;
#if !defined(ARCHIVE_C_PROLOGUE) && defined(__MWERKS__)
extern MemcardState lbl_1_bss_8CA40;
#endif
extern u8 lbl_1_data_40D50[8 * sizeof(void *)];
extern u32 lbl_801A6410;
#ifndef ARCHIVE_C_PROLOGUE
extern void OSPanic(const char *arg0, s32 arg1, const char *arg2, ...);
#endif
extern void *fn_1_4630(u32 arg0, u32 arg1, u8* arg2, u32 arg3);
extern void fn_80008BA8(void *dst, void *src, s32 size);
#ifndef ARCHIVE_C_PROLOGUE
extern void fn_80008BEC(void *dst, s32 value, u32 size);
#endif
extern void fn_1_AA6D8(s32 arg0, u8 arg1, void *arg2);
extern int sprintf(char *dst, const char *fmt, ...); /* The memory-card strings at lbl_1_data_40D50 + 0x154 and up are lbl_1_data_40EA4. */
void fn_1_131194(void);
void fn_1_1312F0(void);
#include "dolphin/os/OSTime.h"
extern u32 lbl_801A6410;
extern u8 lbl_1_data_40EA4[0x54];
extern u8 lbl_1_data_40F0C[0x22];
extern void OSPanic(const char* arg0, s32 arg1, const char* arg2, ...);
extern void *fn_1_4630(u32 arg0, u32 arg1, u8* arg2, u32 arg3);
extern void fn_80008BEC(void* dst, s32 value, u32 size);
extern void fn_1_AA6D8(s32 arg0, u8 arg1, void* arg2);
void fn_1_131390(void);
void fn_1_1314A4(void);
extern u8 lbl_1_data_40EA4[84];
extern void OSPanic(const char* arg0, s32 arg1, const char* arg2, ...);
void fn_1_131558(void);
extern u32 lbl_801A6410;
extern void OSReport(const char* format, ...);
#ifdef __MWERKS__
extern u32 lbl_1_bss_8CA6C[1605];
#endif
extern u32 lbl_801A6410;
extern void OSReport(const char* format, ...);
extern u32 lbl_801A6410;
extern void OSReport(const char*, ...); /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
extern s32 fn_1_1312F0__fzgx_obj_lbl_1_bss_8CA40;
extern u32 fn_1_1312F0__lbl_1_bss_8CA44__fzgx_offset_0;
extern s32 fn_1_1312F0__lbl_1_bss_8CA44__fzgx_offset_4;
extern u32 fn_1_1312F0__lbl_1_bss_8CA44__fzgx_offset_8[2];
#else
#define fn_1_1312F0__fzgx_obj_lbl_1_bss_8CA40 (memcard_task.unk_0)
#define fn_1_1312F0__lbl_1_bss_8CA44__fzgx_offset_0 (memcard_task.unk_4)
#define fn_1_1312F0__lbl_1_bss_8CA44__fzgx_offset_4 (memcard_task.unk_8)
#define fn_1_1312F0__lbl_1_bss_8CA44__fzgx_offset_8 (memcard_task.unk_C)
#endif
#ifdef __MWERKS__
extern void**fn_1_1312F0__lbl_1_bss_8CA44__fzgx_offset_10;
#else
#define fn_1_1312F0__lbl_1_bss_8CA44__fzgx_offset_10 (memcard_task.unk_14)
#endif
#ifdef __MWERKS__
extern u32 fn_1_1312F0__lbl_1_bss_8CA44__fzgx_offset_14[5];
extern u32 fn_1_1312F0__lbl_1_bss_8CA6C__fzgx_offset_0[69];
#else
#define fn_1_1312F0__lbl_1_bss_8CA44__fzgx_offset_14 (memcard_task.unk_18)
#define fn_1_1312F0__lbl_1_bss_8CA6C__fzgx_offset_0 (memcard_task.unk_2C)
#endif
#ifdef __MWERKS__
extern McFile fn_1_1312F0__lbl_1_bss_8CA6C__fzgx_offset_114[128];
#else
#define fn_1_1312F0__lbl_1_bss_8CA6C__fzgx_offset_114 (memcard_task.unk_140)
#endif
#ifdef __MWERKS__
extern u8 fn_1_1312F0__fzgx_obj_lbl_1_bss_8E380;
#else
FZGX_OWNER(lbl_1_bss_8E380);
#define fn_1_1312F0__fzgx_obj_lbl_1_bss_8E380 (*(u8 *)(lbl_1_bss_8E380__fzgx_owner + 0x0))
#endif
extern u8 fn_1_1312F0__fzgx_pool_lbl_1_bss_8CA40_gap_8E381;
extern u16 fn_1_1312F0__fzgx_pool_lbl_1_bss_8CA40_gap_8E381_fill_8E382;
#ifdef __MWERKS__
extern u32 fn_1_1312F0__fzgx_obj_lbl_1_bss_8E384[17];
#else
FZGX_OWNER(lbl_1_bss_8E384);
#define fn_1_1312F0__fzgx_obj_lbl_1_bss_8E384 (*(u32 (*)[17])(lbl_1_bss_8E384__fzgx_owner + 0x0))
#endif
#pragma section code_type ".fzgxpool"
void fzgx_bss_layout(void);
#pragma section code_type ".text"
void fn_1_131620(void);
u32 fn_1_1317B4(void);
extern u32 lbl_801A6410;
extern s32 fn_1_B7E98(s32 arg0);
void fn_1_1317C4(void);
u8 fn_1_1318B8(void);
s32 fn_1_1318D4(void);
extern void fn_1_F7870(void *);
extern void fn_8006F038(void *arg0, void *arg1, s16 arg2); /* a view of Fn8E7D0Car (rob_car.h): the pads take the host offsets from rob_offsets.h */
typedef struct {
    u8 pad_0[ROB_VIEW_OFF(0x98, unk_98)];
    u8 unk_98;
    u8 pad_99[ROB_VIEW_OFF(0xA8, unk_A8) - ROB_VIEW_OFF(0x98, unk_98) - 1];
    f32 unk_A8;
    f32 unk_AC;
    f32 unk_B0;
    u8 pad_B4[FZGX_ROB_SIZE - ROB_VIEW_OFF(0xA8, unk_A8) - 12];
} EntryObj;
extern void OSReport(const char *, ...);
extern void lbl_8006DCDC(void);
extern u32 lbl_1_rodata_8610[3];
extern const f32 lbl_1_rodata_861C;
extern void lbl_8006D7DC(void *);
extern void *lbl_8006DB74(void *);
extern u32 lbl_8006DFE8(void *);
extern void fn_1_8E728(void *, u8);
extern void fn_1_13C134(void);
extern void fn_1_9250C(void *);
extern void fn_1_13C16C(void);
extern s32 fn_1_12CB04(s16);
void fn_1_13198C(s16 idx, void *a1, void *a2, EntryObj *a3, EntryObj *a4, s32 mode);
typedef struct Obj Obj;
struct Obj { GameLink link; };
s32 fn_1_131B90(Obj* obj);
extern void fn_1_F7870(void *);
extern void fn_8006F038(void *arg0, void *arg1, s16 arg2);
#include "psvec.h"
#include "rel/main_rel/game_mode.h"
#ifndef REL_MAIN_REL_CUSTOM_MEMCARD_H
#define REL_MAIN_REL_CUSTOM_MEMCARD_H
#ifndef REL_MAIN_REL_GLOBALS_H
#define REL_MAIN_REL_GLOBALS_H
#ifdef __MWERKS__
extern u16 lbl_1_bss_960;
#endif
typedef struct {
    u8 pad_0[0x19];
    u8 unk_19;  // 1 loads, 0 stores
} Obj_1_bss_8B3A0_AtA4;
typedef struct {
    s16 unk_0;  // 12 loads, 2 stores
    u8 pad_2[0x2];
    s16 unk_4;  // 13 loads, 0 stores
    u8 pad_6[0x2];
    s16 unk_8;  // 7 loads, 2 stores
    u8 pad_A[0x4];
    s16 unk_E;  // 24 loads, 0 stores
    u8 pad_10[0x4];
    u8 unk_14;  // 7 loads, 2 stores
    u8 pad_15[0x19];
    s16 unk_2E;  // 1 loads, 0 stores
    u8 pad_30[0x5C];
    s16 unk_8C;  // 2 loads, 0 stores
    u8 pad_8E[0x2];
    s16 unk_90;  // 15 loads, 0 stores
    s16 unk_92;  // 1 loads, 0 stores
    u32 unk_94;  // 60 loads, 3 stores
    u8 pad_98[0x6];
    u8 unk_9E;  // 7 loads, 0 stores
    u8 unk_9F;  // 8 loads, 3 stores
    u8 pad_A0[0x4];
    Obj_1_bss_8B3A0_AtA4 *unk_A4;  // 4 loads, 0 stores
    u8 pad_A8[0x8];
    s16 unk_B0;  // 1 loads, 1 stores
    s16 unk_B2;  // 1 loads, 1 stores
    u8 pad_B4[0xC];
    s16 unk_C0;  // 2 loads, 4 stores
    s16 unk_C2;  // 2 loads, 4 stores
    u8 pad_C4[0xC];
    s16 unk_D0;  // 1 loads, 2 stores
    s16 unk_D2;  // 1 loads, 2 stores
    u8 pad_D4[0xC];
    u32 unk_E0;  // 0 loads, 2 stores
    u32 unk_E4;  // 0 loads, 1 stores
    u32 unk_E8;  // 0 loads, 1 stores
    u32 unk_EC;  // 0 loads, 1 stores
    u32 unk_F0;  // 2 loads, 2 stores
    u32 unk_F4;  // 0 loads, 1 stores
    u32 unk_F8;  // 0 loads, 1 stores
    u32 unk_FC;  // 0 loads, 1 stores
    u32 unk_100;  // 2 loads, 2 stores
    u32 unk_104;  // 0 loads, 1 stores
    u32 unk_108;  // 0 loads, 1 stores
    u32 unk_10C;  // 0 loads, 1 stores
    u32 unk_110;  // 2 loads, 2 stores
    u32 unk_114;  // 0 loads, 1 stores
    u32 unk_118;  // 0 loads, 1 stores
    u32 unk_11C;  // 0 loads, 1 stores
    u32 unk_120;  // 0 loads, 2 stores
    u32 unk_124;  // 1 loads, 2 stores
    u8 unk_128;  // 0 loads, 1 stores
    u8 unk_129;  // 1 loads, 2 stores
    u8 pad_12A[0x2];
    s16 unk_12C;  // 4 loads, 0 stores
    s16 unk_12E;  // 1 loads, 0 stores
    s16 unk_130;  // 1 loads, 0 stores
    s16 unk_132;  // 1 loads, 0 stores
    s16 unk_134;  // 1 loads, 0 stores
    s16 unk_136;  // 1 loads, 0 stores
    s16 unk_138;  // 1 loads, 0 stores
    s16 unk_13A;  // 1 loads, 0 stores
    s16 unk_13C;  // 1 loads, 0 stores
    u8 pad_13E[0x2];
    u32 unk_140;  // 3 loads, 0 stores
    u8 pad_144[0x2];
    s16 unk_146;  // 4 loads, 0 stores
    s16 unk_148;  // 2 loads, 0 stores
    u8 pad_14A[0x2];
} Obj_1_bss_8B3A0;
extern Obj_1_bss_8B3A0 lbl_1_bss_8B3A0;
#endif  // REL_MAIN_REL_GLOBALS_H
#ifndef FZGX_TYPES_LBL_1_DATA_1E5C0
#define FZGX_TYPES_LBL_1_DATA_1E5C0
typedef struct {
    u32 unk_0;  // 1 loads, 0 stores
    u32 unk_4;  // 1 loads, 0 stores
    u32 unk_8;  // 1 loads, 0 stores
    u32 unk_C;  // 1 loads, 0 stores
    u32 unk_10;  // 1 loads, 0 stores
    u32 unk_14;  // 1 loads, 0 stores
    u32 unk_18;  // 1 loads, 0 stores
    u32 unk_1C;  // 1 loads, 0 stores
    u32 unk_20;  // 1 loads, 0 stores
    u32 unk_24;  // 1 loads, 0 stores
    u32 unk_28;  // 1 loads, 0 stores
    u32 unk_2C;  // 1 loads, 0 stores
    u32 unk_30;  // 1 loads, 0 stores
} Obj_1_data_1E5C0;
#endif
extern Obj_1_data_1E5C0 lbl_1_data_1E5C0;
#ifdef __MWERKS__
extern s16 lbl_1_bss_962;
#endif
#endif  // REL_MAIN_REL_CUSTOM_MEMCARD_H
#ifndef GAME_MAIN_REL_SHADOWMAP_TYPES_H
#define GAME_MAIN_REL_SHADOWMAP_TYPES_H
#ifndef REL_MAIN_REL_SHADOWMAP_H
#define REL_MAIN_REL_SHADOWMAP_H
#endif  // REL_MAIN_REL_SHADOWMAP_H
extern void fn_1_870BC(Car *, s8, Car *, s32, u8, f32);
#endif  // GAME_MAIN_REL_SHADOWMAP_TYPES_H
struct fn_1_131C08_lbl_1_bss_8B3A0_0_E32 {
    u8 pad_0[0xE];
    s16 unk_E;
    u8 pad_10[4];
    u8 unk_14;
    u8 pad_15[0xB];
};
typedef GameLink fn_1_131C08_Arg0_t;
typedef struct {
    u8 unk_0[0x40F0];
    uptr unk_40F0;  /* a pointer (the texture descriptor), 8 bytes on LP64 */
    u8 pad_40F4[0x4100 - 0x40F0 - sizeof(uptr)];
} Sig_fn_1_FCFA4_CasEntry;
typedef struct Sig_fn_1_FCFA4_CasObj {
    Car *unk_0;
    u8 unk_4;
    u8 pad_5[7];
    u32 unk_C;
    u8 pad_10[0x10 - (sizeof(Car *) - 4)];
    Sig_fn_1_FCFA4_CasEntry entries[4];
#if !FZGX_RETAIL_LAYOUT
    u8 pad_10420[8];  /* CustomizeMachineSlot's callbacks follow its 4-byte-aligned pad on LP64 */
#endif
    s32 (*unk_10420)(void);
    s32 (*unk_10424)(struct Sig_fn_1_FCFA4_CasObj *);
    void *pad_10428;
    void (*unk_1042C)(struct Sig_fn_1_FCFA4_CasObj *, Sig_fn_1_FCFA4_CasEntry *);
} Sig_fn_1_FCFA4_CasObj;
extern int fn_1_D6698(void);
extern int fn_1_D66B0(void);
extern u32 lbl_801A66A0;
extern u8 lbl_1_bss_8E3C8[8];
#ifdef __MWERKS__
extern s16 lbl_1_bss_96A;
#endif
extern void *lbl_801A6D00;
extern const f32 lbl_1_rodata_8620;
extern const f64 lbl_1_rodata_8628;
extern const f32 lbl_1_rodata_8630;
extern const f32 lbl_1_rodata_8634;
extern const f32 lbl_1_rodata_8638;
extern const f32 lbl_1_rodata_863C;
extern void fn_1_D66F8(u8, u8 *, s8 *);
extern void lbl_8006D758(void);
extern void mathutil_mtxA_rotate_x(u32);
extern void mathutil_mtxA_rotate_y(u32);
extern void lbl_8006E14C(f32);
extern void fn_80072558(void);
extern void *fn_1_12F118(void);
extern u8 *fn_1_36AD0(void);
extern u8 fn_1_D66B8(u8);
extern void fn_1_151BDC(void *);
extern void fn_1_14E2DC(void *, s16, f32);
extern Sig_fn_1_FCFA4_CasObj *fn_1_13F8B0(u8);
extern void *fn_1_7F428(u32 arg0);
extern void fn_1_FCFA4(Sig_fn_1_FCFA4_CasObj *);
extern void fn_1_FD27C(Sig_fn_1_FCFA4_CasObj *, Sig_fn_1_FCFA4_CasEntry *);
extern void fn_1_FDD7C(Sig_fn_1_FCFA4_CasObj *, Sig_fn_1_FCFA4_CasEntry *);
#ifndef __MWERKS__
static /* the definition below is static: GCC and clang refuse the non-static forward declaration */
#endif
inline void fn_1_131C08_update(u32 index, s32 active);
s32 fn_1_131C08(fn_1_131C08_Arg0_t *arg0);
void fn_1_132488(void *arg0);
struct fn_1_1324C4_f32 {
    f32 unk_0;
};
extern const f32 lbl_1_rodata_85F0;
extern const f32 lbl_1_rodata_861C;
extern const f32 lbl_1_rodata_863C;
extern const f32 lbl_1_rodata_8644;
extern const f32 lbl_1_rodata_864C;
extern const f32 lbl_1_rodata_8650;
extern const struct fn_1_1324C4_f32 lbl_1_rodata_8640;
extern const struct fn_1_1324C4_f32 lbl_1_rodata_8648;
extern s32 lbl_801A66B4;
extern int fn_1_8623C(void);
extern void fn_1_134AD4(void);
extern void fn_1_136174(s32, s32, s32, s16, s16, s16, s32, f32, f32);
extern void fn_1_1363F0(s32, s32, s32);
extern void fn_1_13DDB8(void);
extern void fn_1_13EA9C(void *);
extern void *fn_1_13F7F8(s32, s32);
extern void fn_1_132FB4(void);
extern void fn_1_133DBC(s32);
extern void fn_1_134A4C(void);
extern void fn_1_134EE4(s32, s32, s32, f32);
extern void fn_1_135894(s16 x, s16 y, u32 format, s16 index, f32 scale_x, f32 scale_y, s16 lang, s16 slot, int arg6);
extern void fn_1_1368A0(s16, s32, s32, f32, f32, f32, f32, f32);
extern void fn_1_13750C(s32 x, s32 y, u32 card, s32 slot);
extern void fn_1_1380F0(void *);
extern void fn_1_139AEC(void *);
extern void fn_1_139D60(void *);
extern void fn_1_139F18(void *);
extern void fn_1_13A848(s32, s32, s32, s16, s32, f32, f32);
extern void fn_1_13A994(s32, s32, s32, s16, s16, s32, f32, f32);
extern void fn_1_13B328(u32, s32);
extern void fn_1_13D02C(void);
extern void fn_1_13DA0C(void);
extern void fn_1_13DC54(void);
extern void fn_1_13E054(s32, s32);
extern void fn_1_13EDDC(s32, s32, s32, s32, s32);
extern void fn_1_49410(void);
void fn_1_1324C4(void *arg0);
#include "font.h"
extern u32 lbl_801A6410;
extern void OSReport(const char* format, ...);
#ifdef __MWERKS__
extern u32 lbl_1_bss_8CA6C[1605];
#endif
extern u32 lbl_801A6410;
extern void OSReport(const char* format, ...);
extern const FontDrawPacket lbl_1_rodata_26F8;
extern const f32 lbl_1_rodata_85F0;
extern const f32 lbl_1_rodata_861C;
extern const f32 lbl_1_rodata_863C;
extern const f32 lbl_1_rodata_8644;
extern const f32 lbl_1_rodata_864C;
extern const f32 lbl_1_rodata_8650;
extern const u32 lbl_1_rodata_8654;
extern const f32 lbl_1_rodata_8658;
typedef struct {
    f32 unk_0;
} F32Box;
extern const F32Box lbl_1_rodata_865C;
extern const F32Box lbl_1_rodata_8660;
extern const f32 lbl_1_rodata_8664;
extern const f32 lbl_1_rodata_8668;
extern const f32 lbl_1_rodata_866C;
extern const f32 lbl_1_rodata_8670;
extern const f32 lbl_1_rodata_8674;
extern const f32 lbl_1_rodata_8678;
extern const f32 lbl_1_rodata_867C;
extern const f32 lbl_1_rodata_8680;
extern const f32 lbl_1_rodata_8684;
extern const f32 lbl_1_rodata_8688;
extern const f32 lbl_1_rodata_868C;
extern const f32 lbl_1_rodata_8690;
extern void fn_1_13A460(s16 *);
extern void fn_1_13A038(s16 *);
extern void fn_1_13A654(s16 *);
extern void fn_1_13A21C(s16 *);
extern void fn_1_496FC(f32, f32);
extern void fn_1_13ABA8(u32);
extern u16 fn_1_48690(u32);
extern u16 fn_1_486C4(u32);
extern void fn_1_1332FC(s32, s32, s32);
extern void fn_1_133748(s32, s32);
extern void fn_1_13354C(s32, s32, s32);
extern void fn_1_133968(void);
extern void fn_1_133A8C(void);
extern void fn_1_138A04(s32, s32, s32);
extern void fn_1_137548(s32 x, s32 y, u32 card, s32 slot);
extern void fn_1_133BD8(void);
extern u8 fn_1_141F94(u8);
extern void fn_1_138E44(s32, s32, s32);
extern void fn_1_137584(s32 x, s32 y, u32 card, s32 slot);
extern void fn_1_13923C(s32, s32);
extern void fn_1_13FB8C(s32, s32, s32, s32, s32, f32);
extern void fn_1_14083C(s32, s32, s32, s32, s32, f32, f32);
typedef struct {
    u8 pad_0[0xE];
    s16 unk_E;
    u8 pad_10[0x4];
    u8 unk_14;
    u8 pad_15[0xB];
} CardSlot;
typedef struct {
    u8 pad_0[0x14];
    s16 unk_14;
    u8 pad_16[0xE];
    GameLinkSlot slots[4];
} Rec94;
void fn_1_132774(void *arg0);
#include "font.h"
extern u8 *const lbl_1_rodata_8694[4]; /* string pointer tables (data/lbl_1_rodata_83C0.c) */
extern u8 *const lbl_1_rodata_86A4[4];
extern const f32 lbl_1_rodata_85F0;
extern const f32 lbl_1_rodata_8658;
extern const f32 lbl_1_rodata_86B4;
extern const f32 lbl_1_rodata_86B8;
extern const f32 lbl_1_rodata_86BC;
extern const f32 lbl_1_rodata_86C0;
extern const f32 lbl_1_rodata_86C4;
extern const f32 lbl_1_rodata_86C8;
extern const f32 lbl_1_rodata_86CC;
extern const f32 lbl_1_rodata_86D0;
extern const f32 lbl_1_rodata_86D4;
extern u8 fn_1_D6740(u8);
extern void fn_1_51564(u16, u16, u16, u16, u16, u16);
extern void fn_1_5158C(FontDrawPacket *, u32, s16, s16);
extern int fn_1_4F734(FontDrawPacket *);
extern char *strncpy(char *, const char *, size_t);
extern void fn_1_50164(void *packet, f32 width, f32 height, f32 a, f32 b);
extern void fn_1_495C8(s32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_49590(f32);
extern void fn_1_4965C(s32);
extern void fn_1_495B0(s32);
extern void fn_1_4CE48(f32 limit, const char *text);
void fn_1_132FB4(void);

/* fzgx:begin fn_1_1312F0 */
void fn_1_1312F0(void) {
    MemcardTask* state = &MEMCARD_TASK;
    void* memcard;

    if (fn_1_B7C00() == 0) {
        if (fn_1_B7CD4() == 0) {
            OSReport((const char*)lbl_1_data_40EF8, fn_1_B7C5C());
        }

        memcard = (void*)state->unk_18;
        state->unk_0 = -1;
        state->unk_8 = -1;
        state->unk_C = 0;
        if (memcard != 0) {
            fn_1_46B4(lbl_801A6410, memcard, lbl_1_data_40EA4, 0x136);
            state->unk_18 = 0;
        }
    }
}
/* fzgx:end fn_1_1312F0 */

/* fzgx:begin fn_1_131390 */
#include "dolphin/os/OSTime.h"
void fn_1_131390(void) {
    MemcardTask* state = &MEMCARD_TASK;
    OSCalendarTime cal;
    MemcardRequest request;
    u8* buf;

    if (state->unk_10 == 0) {
        OSPanic((const char*)lbl_1_data_40EA4, 0x147, (const char*)lbl_1_data_40F0C);
        state->unk_0 = -1;
        state->unk_8 = -1;
        state->unk_10 = 0;
    } else if (state->unk_8 == -1) {
        state->unk_0 = -1;
    } else {
        buf = (u8*)fn_1_4630(lbl_801A6410, 0x20700, lbl_1_data_40EA4, 0x154);
        state->unk_18 = (uptr)buf;
        fn_80008BEC(buf, 0, 0x20700);
        OSTicksToCalendarTime(OSGetTime(), &cal);
        fn_80008BEC(&request, 0, sizeof(request));
        request.unk_4 = 0x104;
        request.unk_0 = 3;
        request.unk_C = (void *)state->unk_18;
        request.unk_8 = 0;
        fn_1_AA6D8(2, state->unk_8, &request);
        state->unk_4 = 5;
    }
}
/* fzgx:end fn_1_131390 */

/* fzgx:begin fn_1_1314A4 */
void fn_1_1314A4(void) {
    MemcardTask* state = &MEMCARD_TASK;
    void* card;

    if (fn_1_B7C00() == 0) {
        if (fn_1_B7CD4() == 0) {
            OSReport((const char*)lbl_1_data_40EF8, fn_1_B7C5C());
        }

        fn_80008BA8((void*)state->unk_10,
                    (void*)state->unk_18,
                    0x20700);

        card = (void*)state->unk_18;
        state->unk_0 = -1;
        state->unk_8 = -1;
        state->unk_10 = 0;

        if (card != 0) {
            fn_1_46B4(lbl_801A6410, card, lbl_1_data_40EA4, 0x188);
            state->unk_18 = 0;
        }
    }
}
/* fzgx:end fn_1_1314A4 */

/* fzgx:begin fn_1_131558 */
void fn_1_131558(void) {
    MemcardTask* state = &MEMCARD_TASK;
    MemcardRequest request;

    if (state->unk_14 == 0) {
        OSPanic((const char*)lbl_1_data_40EA4, 0x197, (const char*)lbl_1_data_40F30);
        state->unk_0 = -1;
        state->unk_8 = -1;
    } else if (state->unk_8 == -1) {
        state->unk_0 = -1;
    } else {
        fn_80008BEC(state->unk_140, 0, sizeof(state->unk_140));
        fn_80008BEC(&request, 0, sizeof(request));
        request.unk_0 = 3;
        request.unk_C = state->unk_140;
        fn_1_AA6D8(4, state->unk_8, &request);
        state->unk_4 = 7;
    }
}
/* fzgx:end fn_1_131558 */

/* fzgx:begin fn_1_1317B4 */
u32 fn_1_1317B4(void) {
    return lbl_1_bss_8CA6C[0];
}
/* fzgx:end fn_1_1317B4 */

/* fzgx:begin fn_1_1317C4 */
void fn_1_1317C4(void) {
    MemcardRequest request;

    lbl_1_bss_8E384.unk_0 = (uptr)fn_1_4630(
        lbl_801A6410, 0x20700, lbl_1_data_40EA4, 0x1f3);

    fn_80008BEC(&request, 0, sizeof(request));
    request.unk_4 = 4;
    request.unk_4 |= 0x4000;
    request.unk_4 |= 0x2000;
    request.unk_0 = 3;
    request.unk_C = (void *)lbl_1_bss_8E384.unk_0;
    request.unk_8 = 0;

    if (fn_1_B7E98(0) != 0) {
        fn_1_AA6D8(2, 0, &request);
    } else if (fn_1_B7E98(1) != 0) {
        fn_1_AA6D8(2, 1, &request);
    } else {
        fn_1_AA6D8(2, 0, &request);
    }

    lbl_1_bss_8E380 = 1;
}
/* fzgx:end fn_1_1317C4 */

/* fzgx:begin fn_1_1318B8 */
u8 fn_1_1318B8(void) {
    return lbl_1_bss_8E380 != 0;
}
/* fzgx:end fn_1_1318B8 */

/* fzgx:begin fn_1_1318D4 */
s32 fn_1_1318D4(void) {
    s32 error;

    if (lbl_1_bss_8E380 == 0) {
        return 0;
    }

    if (fn_1_B7C00() != 0) {
        return 1;
    }

    if (fn_1_B7CD4() == 0) {
        error = fn_1_B7C5C();
        OSReport((const char*)lbl_1_data_40EF8, error);
    }

    if (lbl_1_bss_8E384.unk_0 != 0) {
        fn_1_46B4(lbl_801A6410, (void*)lbl_1_bss_8E384.unk_0,
                   lbl_1_data_40EA4, 0x22b);
        lbl_1_bss_8E384.unk_0 = 0;
    }

    lbl_1_bss_8E380 = 0;
    return 1;
}
/* fzgx:end fn_1_1318D4 */

/* fzgx:begin fn_1_131B90 */
s32 fn_1_131B90(Obj* obj) {
    Vec3 local_a;
    Vec3 local_b;
    s16 index;

    local_b = *(Vec3 *)&obj->link.unk_44;
    local_a = *(Vec3 *)&obj->link.unk_38;
    index = obj->link.unk_0;
    fn_1_13198C(index, &local_a, &local_b, (void *)obj->link.unk_4, (void *)obj->link.unk_8,
                obj->link.unk_50[index]);
    return 0;
}
/* fzgx:end fn_1_131B90 */

/* fzgx:begin fn_1_131C08 */
#include "psvec.h"
#include "rel/main_rel/game_mode.h"
#ifndef REL_MAIN_REL_CUSTOM_MEMCARD_H
#define REL_MAIN_REL_CUSTOM_MEMCARD_H
#ifndef REL_MAIN_REL_GLOBALS_H
#define REL_MAIN_REL_GLOBALS_H
#ifdef __MWERKS__
#endif
#endif  // REL_MAIN_REL_GLOBALS_H
#ifndef FZGX_TYPES_LBL_1_DATA_1E5C0
#define FZGX_TYPES_LBL_1_DATA_1E5C0
#endif
#ifdef __MWERKS__
#endif
#endif  // REL_MAIN_REL_CUSTOM_MEMCARD_H
#ifndef GAME_MAIN_REL_SHADOWMAP_TYPES_H
#define GAME_MAIN_REL_SHADOWMAP_TYPES_H
#ifndef REL_MAIN_REL_SHADOWMAP_H
#define REL_MAIN_REL_SHADOWMAP_H
#endif  // REL_MAIN_REL_SHADOWMAP_H
#endif  // GAME_MAIN_REL_SHADOWMAP_TYPES_H
#ifdef __MWERKS__
#endif
static inline void fn_1_131C08_update(u32 index, s32 active)
{
    if (active == 0) {
        ((u16 *)lbl_1_bss_8E3C8)[index] = (lbl_1_rodata_8620 * (lbl_801A66A0 % 360));
    } else {
        u16 *angles = (u16 *)lbl_1_bss_8E3C8;
        s32 angle = angles[index];
        if (angle < 0x7555) {
            angles[index] = ((u32)angle + lbl_1_rodata_8628 * (lbl_1_rodata_8630 - (u32)angle));
        } else {
            angles[index] = ((u32)angle + lbl_1_rodata_8628 * (lbl_1_rodata_8634 - (u32)angle));
        }
    }
}
s32 fn_1_131C08(fn_1_131C08_Arg0_t *arg0)
{
    Obj_1_bss_8B3A0 *p_lbl_1_bss_8B3A0;
    s16 v0;
    s16 v7;
    s32 v2;
    u8 v6;
    u32 v12;
    s32 v13;
    u8 loc_9;
    s8 loc_8;
    f32 matrix[3][4];
    Car *model;
    u8 *pool;
    u8 *entry;
    s16 index;
    s16 selected;
    Sig_fn_1_FCFA4_CasObj *object;
    Car *target;
    u8 oldMode;
    u32 flags;
    u32 bit = 1;
    u8 bits;

    v0 = arg0->unk_0;
    v7 = ((struct fn_1_131C08_lbl_1_bss_8B3A0_0_E32 *)&lbl_1_bss_8B3A0)[v0].unk_E;
    v2 = arg0->unk_50[v0];
    v6 = 0;
    while (v6 < 8) {
        bits = ((struct fn_1_131C08_lbl_1_bss_8B3A0_0_E32 *)&lbl_1_bss_8B3A0)[v0].unk_14;
        if (bits & (bit << v6)) {
            break;
        }
        v6++;
    }
    p_lbl_1_bss_8B3A0 = (Obj_1_bss_8B3A0 *)&lbl_1_bss_8B3A0;
    if ((p_lbl_1_bss_8B3A0->unk_94 & 0x40000000) && !(u8)fn_1_D6698()) {
        if (arg0->unk_64 != (u8)fn_1_D66B0()) {
            fn_1_D66F8(arg0->unk_64, &loc_9, &loc_8);
            if ((s8)loc_9 != -1) {
                v6 = loc_8;
                v7 = (s8)loc_9;
            }
        }
    }
    if (p_lbl_1_bss_8B3A0->unk_94 & 0x80000000) return 0;
    if (v7 == -1) return 0;
    fn_8006F038(&arg0->unk_38, &arg0->unk_44, 0);
    lbl_8006DCDC();
    fn_1_F7870(&lbl_1_data_1E5C0);
    if ((p_lbl_1_bss_8B3A0->unk_94 & 0x40000000) && !(u8)fn_1_D6698()) {
        v12 = arg0->unk_64;
        v13 = 0;
        if (v12 == (u8)fn_1_D66B0()) {
            s16 active;
            if (*(s16 *)&lbl_1_bss_960 == 1) {
                s32 activeOffset = lbl_1_bss_962 * GAME_LINK_REC_SIZE;
                u8 *activeData = (u8 *)lbl_1_bss_8B3A0.unk_A4;
                activeData += activeOffset;
                active = *(s16 *)(activeData - (14 * GAME_LINK_REC_SIZE - GAME_LINK_SLOT_OFF));
            } else {
                active = *(s16 *)arg0->unk_1C;
            }
            if (active) v13 = 1;
        }
#ifndef __MWERKS__
        /* host: lbl_1_bss_8E3C8 holds four angles; unk_64 is a player index */
        if (v12 > 3) v12 = 0;
#endif
        fn_1_131C08_update(v12, v13);
    } else {
        s16 active;
        v12 = v0;
        if (*(s16 *)&lbl_1_bss_960 == 1) {
            s32 activeOffset = lbl_1_bss_962 * GAME_LINK_REC_SIZE;
            u8 *activeData = (u8 *)lbl_1_bss_8B3A0.unk_A4;
            u8 *activeAddress = activeData + activeOffset;
            activeAddress += v0 * GAME_LINK_SLOT_SIZE;
            active = *(s16 *)(activeAddress - (14 * GAME_LINK_REC_SIZE - GAME_LINK_SLOT_OFF));
        } else {
            active = *(s16 *)((u8 *)arg0->unk_1C + v0 * GAME_LINK_SLOT_SIZE);
        }
        fn_1_131C08_update(v12, active);
    }
    lbl_8006D758();
    mathutil_mtxA_rotate_x(0xEAAA);
    mathutil_mtxA_rotate_y((s16)((u16 *)lbl_1_bss_8E3C8)[v12]);
    lbl_8006E14C(lbl_1_rodata_8638);
    lbl_8006DB74((u8 *)lbl_801A6D00 + 0x60);
    lbl_8006DB74(matrix);
    if (v7 < 0x29) {
        model = (Car *)((u8 *)arg0->unk_C + v7 * sizeof(Car));
        if (!model) return 0;
        lbl_8006DFE8((u8 *)lbl_801A6D00 + 0x60);
        fn_80072558();
        if (v2 == 1) fn_1_13C134();
        fn_1_870BC(model, arg0->unk_14, model, 0, v6, lbl_1_rodata_863C);
        if (v2 == 1) fn_1_13C16C();
    } else if (lbl_1_bss_962 != 0x14 && lbl_1_bss_96A != 0x14) {
        index = v7 - 0x29;
        entry = fn_1_12F118();
#ifndef __MWERKS__
        if (entry == NULL) {
            return 0; /* no garage records loaded: retail reads the arena at index * 0x81C0 */
        }
#endif
        if (entry == fn_1_36AD0()) {
            if ((p_lbl_1_bss_8B3A0->unk_94 & 0x40000000)) {
                if ((u8)fn_1_D6698()) index = v0;
                else index = fn_1_D66B8(arg0->unk_64);
            } else index = v0;
        }
        entry += index * 0x81C0;
        if (!(*(u32 *)entry & 0x80000000)) return 0;
        lbl_8006DFE8((u8 *)lbl_801A6D00 + 0x60);
        fn_80072558();
        if (*(u32 *)entry & 0x40000000) {
            fn_1_151BDC(entry);
            fn_1_14E2DC((u8 *)arg0->unk_10 + index * (3 * sizeof(CarPart)), arg0->unk_14, lbl_1_rodata_863C);
        } else {
            model = (Car *)((u8 *)arg0->unk_C + entry[0x81A0] * sizeof(Car));
            fn_1_870BC(model, arg0->unk_14, model, 0, v6, lbl_1_rodata_863C);
        }
    }
    if (lbl_1_bss_962 != 0x14 && lbl_1_bss_96A != 0x14) {
        pool = fn_1_12F118();
        selected = v0;
        if (lbl_1_bss_962 == 0x10) {
            if (v7 < 0x29) return 0;
            v0 = v7 - 0x29;
            selected = v0;
        }
        if (!pool) return 0;
        entry = pool + v0 * 0x81C0;
        if (!(*(u32 *)entry & 0x80000000)) return 0;
        if (lbl_1_bss_962 == 0x10 || lbl_1_bss_962 == 0x12) {
            if (lbl_1_bss_962 == 0x10 && lbl_1_bss_8B3A0.unk_0 == 0) return 0;
            if (selected >= 8) return 0;
            if (entry[7] == 0) return 0;
            lbl_8006DFE8(matrix);
            fn_80072558();
            if (fn_1_13F8B0(selected)) {
                fn_1_FCFA4(fn_1_13F8B0(selected));
            }
        } else if (lbl_1_bss_962 == 0x24) {
            object = fn_1_7F428((u8)selected);
            if (!object) return 0;
            target = object->unk_0;
            if (selected >= 4) return 0;
            if (entry[7] == 0) return 0;
            if (!target) return 0;
            if (object) {
                oldMode = target->lod;
                flags = object->unk_C;
                lbl_8006DFE8(matrix);
                fn_80072558();
                if (lbl_1_bss_8B3A0.unk_0 == 0) {
                    target->lod = 1;
                } else {
                    target->unk_390 &= ~0x200000;
                    target->lod = 0;
                }
                object->unk_1042C = fn_1_FD27C;
                object->unk_C = 0x20000000;
                fn_1_FCFA4(object);
                object->unk_1042C = fn_1_FDD7C;
                object->unk_C = flags;
                target->lod = oldMode;
            }
        }
    }
    return 0;
}
/* fzgx:end fn_1_131C08 */

/* fzgx:begin fn_1_132488 */
void fn_1_132488(void *arg0) {
    if ((lbl_1_bss_8B3A0.unk_94 & 0x40000000) != 0) {
        fn_1_1324C4(arg0);
    } else {
        fn_1_132774(arg0);
    }
}
/* fzgx:end fn_1_132488 */
