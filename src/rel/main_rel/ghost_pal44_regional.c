/* PAL (GFZP01) code-only regional fragments of rel/main_rel/ghost.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
#include "rel/main_rel/memcard_card.h"
#include "fzgx_interior.h"
#include "fzgx_endian.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/ghost.h"
#include "rel/main_rel/ghost_state.h"
#include "rel/main_rel/card_request.h"
#include "rel/main_rel/loadfile.h"
#include "game/pad.h"
#include "rel/main_rel/phys.h"
#include "font.h"
#include "dolphin/ar.h"
#include "dolphin/arq.h"
#include "game/vec3.h"
#include "game/main_rel/car_types.h"
#include "fzgx_ppcfp_expr.h"
#ifndef __MWERKS__
/* ghost_state.h: ghost.c's .bss block is one object, lbl_1_bss_7B180 */
#include "rel/main_rel/ghost_state.h"
#define lbl_1_bss_7B188 (*(u32 *)&GHOST_BSS.unk_8)
#define lbl_1_bss_7B1A4 (*(u32 *)&GHOST_BSS.unk_24)
#define lbl_1_bss_7B1AC (*(Obj_1_bss_7B1AC *)&GHOST_BSS.arr_2C)
#define lbl_1_bss_7C584 (*(Obj_1_bss_7C584 *)&GHOST_BSS.unk_1404[0])
#define lbl_1_bss_7C85C (*(Obj_1_bss_7C85C *)&GHOST_BSS.unk_16DC)
#define lbl_1_bss_7E9E8 (*(Obj_1_bss_7E9E8 *)&GHOST_BSS.arr_3868)
#define lbl_1_bss_7ECB4 (GHOST_BSS.unk_3B34)
#define lbl_1_bss_7ECFC (*(Obj_1_bss_7ECFC *)&GHOST_BSS.unk_3B7C)
#endif
/* ghost.c's .data (lbl_1_data_3E358 onward: the mode state lbl_1_data_3E52C..3E53B, the file names
 * and formats from lbl_1_data_3E62C) is addressed in retail off one base, a view of lbl_1_data_3E358
 * at a byte offset. The retail objects are separate definitions, so outside MWCC GHOST_DATA takes the
 * object the offset lands on (`port`) instead of the view past lbl_1_data_3E358 (`retail`). */
#ifdef __MWERKS__
#define GHOST_DATA(retail, port) (retail)
#else
#define GHOST_DATA(retail, port) (port)
#endif
/* noprologue blocks are also compiled alone; compiled with this prologue they use its declarations */
#define GHOST_C_PROLOGUE
/* the ghost .bss run from 0x7B180 as one view (ghost_state.h) */
typedef GhostBssState GhostBss7B180;
typedef float f32;
typedef unsigned char u8;
typedef signed short s16;
typedef struct {
    u32 field_0;
    s16 field_4;
    s16 field_6;
    u8 _pad8[0x74];
    Vec3 field_7c;
    u8 _pad88[0x64];
    u8 _pad_ec[0x60];
    u8 field_14c[0xb4];
    f32 field_200;
    u8 _pad204[0x20];
    f32 field_224;
    u8 _pad228[0x24d];
    u8 field_475;
} FnObject;
typedef unsigned short u16;
typedef struct GhostHeader {
    u8 unk_0;
    u8 pad_1[0x17];
    u16 unk_18;
    u8 pad_1A[0xA];
    u8 unk_24;
    u8 unk_25;
    u16 unk_26;
} GhostHeader;
typedef struct GhostRec {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    s16 unk_4;
    u16 unk_6;
    u32 unk_8[2];
} GhostRec;
typedef struct {
    u32 unk_0;
    u8 unk_4;
    u8 pad_5[3];
    CardRequestBuf buf;
    u8 unk_14;
    u8 pad_15[0x33];
} fn_1_EF4F8_Obj_1_bss_7ECB4;
typedef struct {
    u8 pad_0[LAYOUT_OFFSETOF(CarProgress, unk_1D8.min)]; /* 0x1E0 on retail, past two pointers on LP64 */
    u8 unk_1E0;
    u8 unk_1E1;
    u16 unk_1E2;
} Rec3F0;
typedef struct {
    s16 unk_0[3];
    u8 pad_6[0x2];
    u32 unk_8;
    u8 pad_C[0x4];
} Source;
typedef struct {
    u16 index;    /* 0x0 */
    s16 id;       /* 0x2 */
    u32 kind;     /* 0x4 */
    u8 pad[0x18];
} fn_1_F0168_GhostEntry;
typedef struct {
    u8 unk_00[0x328];
    s8 unk_328;
    u8 unk_329[0x03];
    void *unk_32C;  /* Car::body, Car::parts: pointers keep the host layout of Car */
    void *unk_330;
    void ***unk_334;
} fn_1_F23E8_GhostEntry;
typedef struct { f32 x, y, z; } V3;
typedef struct { f32 x, y, z; } GVec;
typedef struct { u8 r, g, b, a; } GColor;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} GhostVec;
typedef struct {
    u16 r;        /* 0x0 */
    u16 g;        /* 0x2 */
    u16 b;        /* 0x4 */
    u16 pad;
    u32 flags;    /* 0x8 */
    u32 pad2;
} GhostDisplayState;
typedef struct GhostVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} GhostVec4;
typedef struct {
    f32 x, y, z, w;
} GhostQuat;
typedef struct { f32 x, y, z, w; } Quat;
extern const volatile f64 lbl_1_rodata_6CA8; /* volatile preserves retail constant reload */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_F143C_Vec3;
typedef struct {
    u32 field_0;
    s16 field_4;
    s16 field_6;
    u8 _pad8[0x74];
    fn_1_F143C_Vec3 field_7c;
    u8 _pad88[0x64];
    u8 _pad_ec[0x60];
    u8 field_14c[0xb4];
    f32 field_200;
    u8 _pad204[0x20];
    f32 field_224;
    u8 _pad228[0x24d];
    u8 field_475;
} fn_1_F143C_FnObject;
extern void lbl_8006DCA4(void);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern u32 fn_1_3F8C0(void);
extern int fn_80008E84(int heap);
extern void fn_1_EE530(void);
extern void fn_1_B9C0C(void);
extern void fn_1_1596DC(int index);
extern void fn_1_484CC(s32 index);
extern void fn_1_12EF80(s16 value, s16 *row, s16 *column);
extern u32 lbl_801A6410[];
extern void *fn_1_4630(int heap, s32 size, const char *file, int line);
extern uptr fn_1_435C(uptr value);
extern s32 fn_1_3F8C(char *name, void *func, void *arg, u32 priority);
extern void fn_1_E9BA8(void);
extern void fn_1_E9C68(void);
extern int sprintf(char *s, const char *format, ...);
extern s32 DVDConvertPathToEntrynum(const char *pathPtr);
extern void OSReport(const char *msg, ...);
extern void DCFlushRange(void *addr, u32 size);
extern void fn_1_F0508(void);
extern void fn_1_F1D8C(s32 index);
extern void fn_1_F1A24(void);
extern uptr lbl_1_bss_6D82C;
extern void fn_1_46B4(u32 arg0, void *arg1, const char *arg2, int arg3);
extern void fn_1_14DBCC(void *);
extern void fn_1_12A734(s32 idx);
extern void fn_1_7F934(void *arg0);
extern void fn_80071718(void *);
extern void fn_1_426C(u32 arg0);
extern void fzgx_touch(void *);
extern u8 *fn_1_3F0D8(u32, f32 *, u8 *);
extern void fn_1_F18C0(const u32 *in, u32 *x, u32 *y, u32 *z);
extern f32 fn_1_F1650(const u32 *value);
extern u8 *fn_1_36AD0(void);
extern void fn_1_F0168(void);
extern void DCInvalidateRange(void *, u32);
extern void fn_80006E10(const char *path);
extern void fn_1_14D728(Source *, void *);
extern void fn_1_80058(s8 arg0, u8 *arg1);
extern void fn_1_80130(s16 arg0, u8 *arg1);
extern void fn_1_800C4(s16 arg0, u8 *arg1);
extern void* fn_1_7F518(s16 car_type, void* car, s32 initialize);
extern u32 fn_1_12A350(char *name, u32 arg1);
extern void fn_1_12A2B8(u32 value);
extern void fn_1_12A2D0(s32 value);
extern void fn_1_12AB38(void *arg0);
extern void fn_1_80294(void *, void *, s32);
extern void fn_1_984F0(void *object);
#ifdef __MWERKS__
extern u8 lbl_1_bss_7C85C__fzgx_offset_72;
#else
#define lbl_1_bss_7C85C__fzgx_offset_72 (*(u8 *)&GHOST_BSS.unk_174E)
#endif
extern f32 lbl_1_rodata_26F8[sizeof(FontDrawPacket) / 4];
extern void fn_1_4955C(f32 value1, f32 value2);
extern void fn_1_496FC(f32 value1, f32 value2);
extern int fn_1_B7E98(int index);
extern void fn_1_B9BE0(void);
extern void fn_1_AA6D8(s32, s32, void *);
extern void fn_1_F1D70(void);
extern u8 fn_1_B7C00(void);
extern int fn_1_B7CD4(void);
extern f64 __fabs(f64);
extern u32 lbl_801A66B4;
extern u32 lbl_801A66A0;
extern u32 lbl_1_rodata_6B70;
extern u32 lbl_1_rodata_6B74;
extern u32 lbl_1_rodata_6B78;
extern u32 lbl_1_rodata_6B7C;
extern u32 lbl_1_rodata_6B80;
extern u32 lbl_1_rodata_6B84;
extern u32 lbl_1_rodata_6B88;
extern u32 lbl_1_rodata_6B8C;
extern u32 lbl_1_rodata_6B90;
extern const f32 lbl_1_rodata_6B60;
extern const f32 lbl_1_rodata_6B94;
extern const f32 lbl_1_rodata_6B98;
extern const f32 lbl_1_rodata_6B9C;
extern const f32 lbl_1_rodata_6BA0;
extern const f32 lbl_1_rodata_6BA4;
extern const f32 lbl_1_rodata_6BA8;
extern const f32 lbl_1_rodata_6BAC;
extern const f32 lbl_1_rodata_6BB0;
extern const f32 lbl_1_rodata_6BB4;
extern const f32 lbl_1_rodata_6BB8;
extern const f32 lbl_1_rodata_6BBC;
extern const f32 lbl_1_rodata_6BC0;
extern const f32 lbl_1_rodata_6BC4;
extern const f32 lbl_1_rodata_6BC8;
extern const f32 lbl_1_rodata_6BCC;
extern const f32 lbl_1_rodata_6BD0;
extern const f32 lbl_1_rodata_6BD4;
extern const f32 lbl_1_rodata_6BD8;
extern const f32 lbl_1_rodata_6BDC;
extern const f32 lbl_1_rodata_6BE0;
extern const f64 lbl_1_rodata_6BE8;
extern const f64 lbl_1_rodata_6BF0;
extern const f64 lbl_1_rodata_6BF8;
extern const f64 lbl_1_rodata_6C00;
extern const f32 lbl_1_rodata_6C08;
extern const f32 lbl_1_rodata_6C0C;
extern const f32 lbl_1_rodata_6C10;
extern const f32 lbl_1_rodata_6C14;
extern const f32 lbl_1_rodata_6C18;
extern const f64 lbl_1_rodata_6C20;
extern const f64 lbl_1_rodata_6C28;
extern const f32 lbl_1_rodata_6C30;
extern const f32 lbl_1_rodata_6C34;
extern const f32 lbl_1_rodata_6C38;
extern const f32 lbl_1_rodata_6C3C;
extern const f32 lbl_1_rodata_6C40;
extern const f32 lbl_1_rodata_6C44;
extern const f32 lbl_1_rodata_6C48;
extern const f32 lbl_1_rodata_6C4C;
extern const f64 lbl_1_rodata_6C50;
extern const f64 lbl_1_rodata_6C58;
extern const f64 lbl_1_rodata_6C60;
extern const f32 lbl_1_rodata_6C68;
extern const f64 lbl_1_rodata_6C70;
extern const f64 lbl_1_rodata_6C78;
extern const f32 lbl_1_rodata_6C80;
extern void fn_1_EC910(void);
extern s32 fn_1_F21B8(s32 arg);
extern void fn_1_53B14(u8 *color, f32 a, f32 b, f32 c, f32 d, f32 e);
extern void fn_1_53C9C(u8 *color, const char *id, f32 x, f32 y, f32 z, f32 s, f32 t);
extern void fn_1_BFE20(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
extern u32 ghost_test_flag(s32 index);
extern void fn_1_A2D84(u32 arg0);
extern void fn_1_F1E30(s32 index);
extern void fn_1_F1ED0(s32 index);
extern void fn_1_49410(void);
extern void fn_1_49614(void);
extern void fn_1_4966C(f32 value1, f32 value2);
extern void fn_1_4954C(f32 value);
extern void fn_1_495B0(u32 value);
extern void fn_1_49590(f32 value);
#include "font_color.h"
#include "rel/main_rel/game_mode.h"
extern s32 fn_1_F2280(s32 arg);
extern void *fn_1_7F49C(s16 arg0, s16 arg1, void *arg2);
extern f32 lbl_8006D188(s16);
extern void ghost_reset(void);
extern void fn_1_ECE00(void);
extern void fn_1_ECF68(void);
extern void fn_1_ED540(void);
extern void fn_1_EF0A0(void);
extern void fn_1_EF5E0(void);
extern void fn_1_EF768(void);
extern void fn_1_EF860(void);
extern void fn_1_EF924(void);
extern void fn_1_EF97C(void);
extern void fn_1_EFA1C(void);
extern void fn_1_EF0A8(void);
extern void fn_1_EF488(void);
extern void fn_1_EF4F8(void);
extern void fn_1_EFA8C(void);
#ifdef __MWERKS__
extern u8 fn_1_ECDFC__fzgx_offset_0[];
extern u8 fn_1_ECE00__fzgx_offset_0[];
extern u8 fn_1_ECE04__fzgx_offset_0[];
extern u8 fn_1_ECF68__fzgx_offset_0[];
extern u8 fn_1_ECF88__fzgx_offset_0[];
extern u8 fn_1_ED540__fzgx_offset_0[];
extern u8 fn_1_EE3F4__fzgx_offset_0[];
extern u8 fn_1_EE530__fzgx_offset_0[];
extern u8 fn_1_EEB44__fzgx_offset_0[];
extern u8 fn_1_EF0A0__fzgx_offset_0[];
extern u8 fn_1_EF0A4__fzgx_offset_0[];
extern u8 fn_1_EF0A8__fzgx_offset_0[];
extern u8 fn_1_EF484__fzgx_offset_0[];
extern u8 fn_1_EF488__fzgx_offset_0[];
extern u8 fn_1_EF4F4__fzgx_offset_0[];
extern u8 fn_1_EF4F8__fzgx_offset_0[];
extern u8 fn_1_EF5DC__fzgx_offset_0[];
extern u8 fn_1_EF5E0__fzgx_offset_0[];
extern u8 fn_1_EF764__fzgx_offset_0[];
extern u8 fn_1_EF768__fzgx_offset_0[];
extern u8 fn_1_EF85C__fzgx_offset_0[];
extern u8 fn_1_EF860__fzgx_offset_0[];
extern u8 fn_1_EF920__fzgx_offset_0[];
extern u8 fn_1_EF924__fzgx_offset_0[];
extern u8 fn_1_EF978__fzgx_offset_0[];
extern u8 fn_1_EF97C__fzgx_offset_0[];
extern u8 fn_1_EFA18__fzgx_offset_0[];
extern u8 fn_1_EFA1C__fzgx_offset_0[];
extern u8 fn_1_EFA4C__fzgx_offset_0[];
extern u8 fn_1_EFA88__fzgx_offset_0[];
extern u8 fn_1_EFA8C__fzgx_offset_0[];
extern u8 fn_1_F0164__fzgx_offset_0[];
extern u8 fn_1_F0168__fzgx_offset_0[];
extern u8 ghost_reset__fzgx_offset_0[];
extern u8 lbl_1_data_3E358__fzgx_offset_0[];
extern u8 lbl_1_data_3E364__fzgx_offset_0[];
extern u8 lbl_1_data_3E36C__fzgx_offset_0[];
extern u8 lbl_1_data_3E378__fzgx_offset_0[];
extern u8 lbl_1_data_3E380__fzgx_offset_0[];
extern u8 lbl_1_data_3E38C__fzgx_offset_0[];
extern u8 lbl_1_data_3E394__fzgx_offset_0[];
extern u8 lbl_1_data_3E39C__fzgx_offset_0[];
extern u8 lbl_1_data_3E3C0__fzgx_offset_0[];
extern u8 lbl_1_data_3E3CC__fzgx_offset_0[];
extern u8 lbl_1_data_3E3D8__fzgx_offset_0[];
extern u8 lbl_1_data_3E478__fzgx_offset_0[];
extern u8 lbl_1_data_3E48C__fzgx_offset_0[];
extern u8 lbl_1_data_3E490__fzgx_offset_0[];
extern u8 lbl_1_data_3E4BC__fzgx_offset_0[];
extern u8 lbl_1_data_3E4C8__fzgx_offset_0[];
extern u8 lbl_1_data_3E4F4__fzgx_offset_0[];
extern u8 lbl_1_data_3E504__fzgx_offset_0[];
#else
extern u8 fn_1_ECDFC__fzgx_offset_0[] __asm__("fn_1_ECDFC");
extern u8 fn_1_ECE00__fzgx_offset_0[] __asm__("fn_1_ECE00");
extern u8 fn_1_ECE04__fzgx_offset_0[] __asm__("fn_1_ECE04");
extern u8 fn_1_ECF68__fzgx_offset_0[] __asm__("fn_1_ECF68");
extern u8 fn_1_ECF88__fzgx_offset_0[] __asm__("fn_1_ECF88");
extern u8 fn_1_ED540__fzgx_offset_0[] __asm__("fn_1_ED540");
extern u8 fn_1_EE3F4__fzgx_offset_0[] __asm__("fn_1_EE3F4");
extern u8 fn_1_EE530__fzgx_offset_0[] __asm__("fn_1_EE530");
extern u8 fn_1_EEB44__fzgx_offset_0[] __asm__("fn_1_EEB44");
extern u8 fn_1_EF0A0__fzgx_offset_0[] __asm__("fn_1_EF0A0");
extern u8 fn_1_EF0A4__fzgx_offset_0[] __asm__("fn_1_EF0A4");
extern u8 fn_1_EF0A8__fzgx_offset_0[] __asm__("fn_1_EF0A8");
extern u8 fn_1_EF484__fzgx_offset_0[] __asm__("fn_1_EF484");
extern u8 fn_1_EF488__fzgx_offset_0[] __asm__("fn_1_EF488");
extern u8 fn_1_EF4F4__fzgx_offset_0[] __asm__("fn_1_EF4F4");
extern u8 fn_1_EF4F8__fzgx_offset_0[] __asm__("fn_1_EF4F8");
extern u8 fn_1_EF5DC__fzgx_offset_0[] __asm__("fn_1_EF5DC");
extern u8 fn_1_EF5E0__fzgx_offset_0[] __asm__("fn_1_EF5E0");
extern u8 fn_1_EF764__fzgx_offset_0[] __asm__("fn_1_EF764");
extern u8 fn_1_EF768__fzgx_offset_0[] __asm__("fn_1_EF768");
extern u8 fn_1_EF85C__fzgx_offset_0[] __asm__("fn_1_EF85C");
extern u8 fn_1_EF860__fzgx_offset_0[] __asm__("fn_1_EF860");
extern u8 fn_1_EF920__fzgx_offset_0[] __asm__("fn_1_EF920");
extern u8 fn_1_EF924__fzgx_offset_0[] __asm__("fn_1_EF924");
extern u8 fn_1_EF978__fzgx_offset_0[] __asm__("fn_1_EF978");
extern u8 fn_1_EF97C__fzgx_offset_0[] __asm__("fn_1_EF97C");
extern u8 fn_1_EFA18__fzgx_offset_0[] __asm__("fn_1_EFA18");
extern u8 fn_1_EFA1C__fzgx_offset_0[] __asm__("fn_1_EFA1C");
extern u8 fn_1_EFA4C__fzgx_offset_0[] __asm__("fn_1_EFA4C");
extern u8 fn_1_EFA88__fzgx_offset_0[] __asm__("fn_1_EFA88");
extern u8 fn_1_EFA8C__fzgx_offset_0[] __asm__("fn_1_EFA8C");
extern u8 fn_1_F0164__fzgx_offset_0[] __asm__("fn_1_F0164");
extern u8 fn_1_F0168__fzgx_offset_0[] __asm__("fn_1_F0168");
extern u8 ghost_reset__fzgx_offset_0[] __asm__("ghost_reset");
extern u8 lbl_1_data_3E358__fzgx_offset_0[] __asm__("lbl_1_data_3E358");
extern u8 lbl_1_data_3E364__fzgx_offset_0[] __asm__("lbl_1_data_3E364");
extern u8 lbl_1_data_3E36C__fzgx_offset_0[] __asm__("lbl_1_data_3E36C");
extern u8 lbl_1_data_3E378__fzgx_offset_0[] __asm__("lbl_1_data_3E378");
extern u8 lbl_1_data_3E380__fzgx_offset_0[] __asm__("lbl_1_data_3E380");
extern u8 lbl_1_data_3E38C__fzgx_offset_0[] __asm__("lbl_1_data_3E38C");
extern u8 lbl_1_data_3E394__fzgx_offset_0[] __asm__("lbl_1_data_3E394");
extern u8 lbl_1_data_3E39C__fzgx_offset_0[] __asm__("lbl_1_data_3E39C");
extern u8 lbl_1_data_3E3C0__fzgx_offset_0[] __asm__("lbl_1_data_3E3C0");
extern u8 lbl_1_data_3E3CC__fzgx_offset_0[] __asm__("lbl_1_data_3E3CC");
extern u8 lbl_1_data_3E3D8__fzgx_offset_0[] __asm__("lbl_1_data_3E3D8");
extern u8 lbl_1_data_3E478__fzgx_offset_0[] __asm__("lbl_1_data_3E478");
extern u8 lbl_1_data_3E48C__fzgx_offset_0[] __asm__("lbl_1_data_3E48C");
extern u8 lbl_1_data_3E490__fzgx_offset_0[] __asm__("lbl_1_data_3E490");
extern u8 lbl_1_data_3E4BC__fzgx_offset_0[] __asm__("lbl_1_data_3E4BC");
extern u8 lbl_1_data_3E4C8__fzgx_offset_0[] __asm__("lbl_1_data_3E4C8");
extern u8 lbl_1_data_3E4F4__fzgx_offset_0[] __asm__("lbl_1_data_3E4F4");
extern u8 lbl_1_data_3E504__fzgx_offset_0[] __asm__("lbl_1_data_3E504");
#endif
extern void fn_1_F1960(u32 arg0, void *arg1, u32 arg2);
extern uptr fn_1_8627C(s32 index);
extern const f32 lbl_1_rodata_6C90;
extern u32 fn_1_F2F34(void);
extern void fn_1_ECF88(void);
extern void fn_1_98634(f32 value);
extern void fn_1_983CC(void *, void *);
extern void fn_1_F143C(fn_1_F143C_FnObject *obj, s32 index, const f32 *a, const f32 *b, void *arg5);
extern const f32 lbl_1_rodata_6C94;
extern const f64 lbl_1_rodata_6C98;
extern const f64 lbl_1_rodata_6CA0;
extern const f64 lbl_1_rodata_6CB0;
extern const f32 lbl_1_rodata_6CB8;
extern f32 lbl_8006D0B4(f32 x);
extern f32 __fmadds(f32, f32, f32);
extern s32 fn_1_3F164(void);
extern s32 fn_1_F17B4(const void *value);
extern u32 fn_1_F1588(void);
extern void *fn_1_86254(int index);
extern void fn_1_8645C(int index, void *arg);
extern s32 fn_1_F0B5C(s32 i, V3 *out);
extern s32 fn_1_F0D10(s32 i, void *mtx);
extern s32 fn_1_F0E00(s32 idx, s32 *out);
extern void fn_8006F5C4(s16 *arg0, s16 *arg1, s16 *arg2);
extern void ghost_pack_bits(u32 *out, const u32 *x, const u32 *y, const u32 *z);
extern void lbl_8006DBAC(Vec3 *);
extern const GVec lbl_1_rodata_6CBC;
extern const f32 lbl_1_rodata_6CF4;
extern const f32 lbl_1_rodata_6CEC;
extern const f32 lbl_1_rodata_6CF0;
extern const f32 lbl_1_rodata_6CF8;
extern const f32 lbl_1_rodata_6CFC;
extern const f32 lbl_1_rodata_6D00;
extern const f64 lbl_1_rodata_6D08;
extern const f32 lbl_1_rodata_6D10;
extern const GColor lbl_1_rodata_6CC8;
extern const GColor lbl_1_rodata_6CCC;
extern const GColor lbl_1_rodata_6CD0;
extern const GColor lbl_1_rodata_6CD4;
extern const GColor lbl_1_rodata_6CD8;
extern const GColor lbl_1_rodata_6CDC;
extern const f32 lbl_1_rodata_6D14;
extern const f32 lbl_1_rodata_6D1C;
extern const f32 lbl_1_rodata_6D18;
extern const GColor lbl_1_rodata_6CE0;
extern const GColor lbl_1_rodata_6CE4;
extern const GColor lbl_1_rodata_6CE8;
extern const f32 lbl_1_rodata_6D24;
extern const f32 lbl_1_rodata_6D20;
extern int fn_1_4C10(void);
extern void fn_1_F23E8(void);
extern void fn_1_56298(f32 r, f32 g, f32 b, f32 a);
extern void fn_1_5621C(f32 r, f32 g, f32 b, f32 a);
extern u32 fn_1_5910(void);
extern void fn_1_681C(u32 index, u32 *output);
extern void fn_1_56000(u8 compareEnable, u8 compareFunc, u8 updateEnable);
extern void fn_1_55FF0(f32 scale);
extern void fn_1_14E5E4(void *arg0, s16 arg1, f32 arg2);
extern void fn_1_556B8(void *value);
extern void fn_1_87610(void *, void *);
extern void fn_1_875B4(void *, void *, s8, f32);
extern void fn_1_875EC(void *, void *, s8, f32);
extern void fn_1_495FC(void);
extern void fn_1_495C8(u8 value);
extern void fn_1_494DC(s16 index);
extern u8 fn_1_58C4(void);
extern f32 fn_1_51AC0(f32 value);
extern f32 fn_1_519FC(f32 value);
extern void fn_1_495A0(f32 value);
extern void lbl_8006DD14(void *a, void *b);
extern void lbl_8006D758(void);
extern void lbl_8006DB74(void *a);
extern f32 lbl_8006D668(void *);
extern void lbl_8006E0A4(void *);
extern void lbl_8006DFC4(void *a);
extern void lbl_8006E14C(f32);
extern void fn_80072558(void);
extern u32 lbl_8006DAEC(void);
extern void lbl_8006DC20(void);
extern void fn_80074A60(u32 arg0, u32 arg1);
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void fn_80074A6C(void);
extern int __abs(int);
extern u8 fn_1_3F114(void);
extern void fn_1_C0510(void *);
extern void fn_1_B9DE8(fn_1_EF4F8_Obj_1_bss_7ECB4 *obj);
extern u32 fn_1_B7C5C(void);
extern void fn_1_C1394(void *state);
extern const f32 lbl_1_rodata_6D44;
extern void fn_1_F1950(void);
#ifdef __MWERKS__
extern u8 lbl_1_bss_7C85C__fzgx_offset_71;
#else
#define lbl_1_bss_7C85C__fzgx_offset_71 (*(u8 *)&GHOST_BSS.unk_174D)
#endif
extern const f32 lbl_1_rodata_6D38;
extern const f32 lbl_1_rodata_6D3C;
extern const f32 lbl_1_rodata_6D40;
extern void lbl_8006D7DC(void *a);
extern const f64 lbl_1_rodata_6D48;
extern const f32 lbl_1_rodata_6D50;
extern f64 fn_80088598(f64 x, f64 y);
extern s32 fn_1_465D0(char *path, s32 arg1);
extern void fn_1_14F46C(GhostDisplayState *, void *);
extern void fn_1_F4F08(u32 count, f32 *x, f32 *z, f32 *y);
extern void fn_1_F1300(u32 count, GhostVec4 *records, const u8 *xbytes, const s16 *values, const u8 *zbytes);
extern V3 lbl_1_rodata_6D28;
extern f32 fn_1_F4E3C(s32 count, f32 *x, f32 *z, f32 *y, f32 value);
extern const f32 lbl_1_rodata_6D34;
extern void mathutil_mtxA_rotate_z(s16 value);
extern void mathutil_mtxA_rotate_y(s16 value);
extern void mathutil_mtxA_rotate_x(s16 value);
extern void fn_8006E5FC(f32 *arg0);
extern void fn_1_F5458(void *arg0, u32 count, f32 value, f32 *samples, void *table);
extern void lbl_8006E0B4(f32, f32, f32);
extern void mathutil_mtxA_from_quat(Quat *q);
extern void fn_1_F190C(s32 unused);
extern void fn_1_48418(int index);
extern void fn_1_159440(int index, int flag);
extern s32 fn_1_BA144(fn_1_EF4F8_Obj_1_bss_7ECB4 *arg0);
extern void fn_1_BC310(fn_1_EF4F8_Obj_1_bss_7ECB4 *);

void fn_1_E9680(void);
#ifdef __MWERKS__
extern u32 fn_1_E9680__fzgx_obj_lbl_1_bss_7B180[2];
extern u32 fn_1_E9680__fzgx_obj_lbl_1_bss_7B188;
extern u32 fn_1_E9680__lbl_1_bss_7B188__fzgx_offset_4;
extern u32 fn_1_E9680__fzgx_obj_lbl_1_bss_7B190;
#else
#define fn_1_E9680__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#define fn_1_E9680__fzgx_obj_lbl_1_bss_7B188 (*(u32 *)&GHOST_BSS.unk_8)
#define fn_1_E9680__lbl_1_bss_7B188__fzgx_offset_4 (*(u32 *)&GHOST_BSS.unk_C)
#define fn_1_E9680__fzgx_obj_lbl_1_bss_7B190 (*(u32 *)&GHOST_BSS.unk_10)
#endif
extern u8 fn_1_E9680__fzgx_pool_gap_7B194[0x8];
#ifdef __MWERKS__
extern u32 fn_1_E9680__fzgx_obj_lbl_1_bss_7B19C;
#else
#define fn_1_E9680__fzgx_obj_lbl_1_bss_7B19C (*(uptr *)&GHOST_BSS.unk_1C)
#endif
#ifdef __MWERKS__
extern u32 fn_1_E9680__lbl_1_bss_7B19C__fzgx_offset_4;
#else
#define fn_1_E9680__lbl_1_bss_7B19C__fzgx_offset_4 (*(u32 *)&GHOST_BSS.unk_20)
#endif
extern u8 fn_1_E9680__fzgx_pool_gap_7B1A4[0x13E0];
#ifdef __MWERKS__
extern u32 fn_1_E9680__fzgx_obj_lbl_1_bss_7C584;
#else
#define fn_1_E9680__fzgx_obj_lbl_1_bss_7C584 (*(uptr *)&GHOST_BSS.unk_1404[0])
#endif
extern u8 fn_1_E9680__fzgx_pool_gap_7C588[0x2AC];
#ifdef __MWERKS__
extern void *fn_1_E9680__lbl_1_bss_7C584__fzgx_offset_2B0[5];
#else
#define fn_1_E9680__lbl_1_bss_7C584__fzgx_offset_2B0 (*(void * (*)[5])&GHOST_BSS.unk_16B4)
#endif
#ifdef __MWERKS__
extern s32 fn_1_E9680__fzgx_obj_lbl_1_bss_7C848;
extern u8 fn_1_E9680__lbl_1_bss_7C848__fzgx_offset_4;
#else
#define fn_1_E9680__fzgx_obj_lbl_1_bss_7C848 (*(s32 *)&GHOST_BSS.unk_16C8)
#define fn_1_E9680__lbl_1_bss_7C848__fzgx_offset_4 (*(u8 *)&GHOST_BSS.unk_16CC)
#endif
extern u8 fn_1_E9680__fzgx_pool_gap_7C84D;
extern u8 fn_1_E9680__fzgx_pool_gap_7C84E;
extern u8 fn_1_E9680__fzgx_pool_gap_7C84F;
#ifdef __MWERKS__
extern u32 fn_1_E9680__fzgx_obj_lbl_1_bss_7C850;
extern u32 fn_1_E9680__lbl_1_bss_7C850__fzgx_offset_4;
extern u32 fn_1_E9680__lbl_1_bss_7C850__fzgx_offset_8;
extern u32 fn_1_E9680__fzgx_obj_lbl_1_bss_7C85C;
extern u8 fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_4;
#else
#define fn_1_E9680__fzgx_obj_lbl_1_bss_7C850 (*(u32 *)&GHOST_BSS.unk_16D0)
#define fn_1_E9680__lbl_1_bss_7C850__fzgx_offset_4 (*(u32 *)&GHOST_BSS.unk_16D4)
#define fn_1_E9680__lbl_1_bss_7C850__fzgx_offset_8 (*(u32 *)&GHOST_BSS.unk_16D8)
#define fn_1_E9680__fzgx_obj_lbl_1_bss_7C85C (*(u32 *)&GHOST_BSS.unk_16DC)
#define fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_4 (*(u8 *)&GHOST_BSS.unk_16E0)
#endif
extern u8 fn_1_E9680__fzgx_pool_gap_7C861;
extern u8 fn_1_E9680__fzgx_pool_gap_7C862;
extern u8 fn_1_E9680__fzgx_pool_gap_7C863;
#ifdef __MWERKS__
extern void *fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_8;
#else
#define fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_8 (*(void * *)&GHOST_BSS.unk_16E4)
#endif
#ifdef __MWERKS__
extern void *fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_C;
#else
#define fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_C (*(void * *)&GHOST_BSS.unk_16E8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_10[5];
extern u32 fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_24[5];
extern u32 fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_38[5];
extern u32 fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_4C[5];
extern s32 fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_60;
extern s32 fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_64;
extern uptr fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_68;
extern uptr fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_6C;
extern u8 fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_70;
extern u8 fn_1_E9680__fzgx_obj_lbl_1_bss_7C8CD;
extern u8 fn_1_E9680__fzgx_obj_lbl_1_bss_7C8CE;
#else
#define fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_10 (*(uptr (*)[5])&GHOST_BSS.unk_16EC[0])
#define fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_24 (*(uptr (*)[5])&GHOST_BSS.unk_1700[0])
#define fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_38 (*(uptr (*)[5])&GHOST_BSS.unk_1714[0])
#define fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_4C (*(uptr (*)[5])&GHOST_BSS.unk_1728[0])
#define fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_60 (*(s32 *)&GHOST_BSS.unk_173C)
#define fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_64 (*(s32 *)&GHOST_BSS.unk_1740)
#define fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_68 (*(uptr *)&GHOST_BSS.unk_1744)
#define fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_6C (*(uptr *)&GHOST_BSS.unk_1748)
#define fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_70 (*(u8 *)&GHOST_BSS.unk_174C)
#define fn_1_E9680__fzgx_obj_lbl_1_bss_7C8CD (*(u8 *)&GHOST_BSS.unk_174D)
#define fn_1_E9680__fzgx_obj_lbl_1_bss_7C8CE (*(u8 *)&GHOST_BSS.unk_174E)
#endif
extern u8 fn_1_E9680__fzgx_pool_gap_7C8CF;
#ifdef __MWERKS__
extern void *fn_1_E9680__lbl_1_bss_7C8CE__fzgx_offset_2;
#else
#define fn_1_E9680__lbl_1_bss_7C8CE__fzgx_offset_2 (GHOST_BSS.unk_1750)
#endif
#ifdef __MWERKS__
extern u8 fn_1_E9680__lbl_1_bss_7C8CE__fzgx_offset_6;
#else
#define fn_1_E9680__lbl_1_bss_7C8CE__fzgx_offset_6 (*(u8 *)&GHOST_BSS.unk_1754)
#endif
extern u8 fn_1_E9680__fzgx_pool_gap_7C8D5;
extern u8 fn_1_E9680__fzgx_pool_gap_7C8D6;
extern u8 fn_1_E9680__fzgx_pool_gap_7C8D7;
#ifdef __MWERKS__
extern u8 fn_1_E9680__lbl_1_bss_7C8CE__fzgx_offset_A[0x3C];
#else
#define fn_1_E9680__lbl_1_bss_7C8CE__fzgx_offset_A (*(u8 (*)[60])&GHOST_BSS.unk_1758)
#endif
#ifdef __MWERKS__
extern u8 fn_1_E9680__fzgx_obj_lbl_1_bss_7C914[0x14];
#else
#define fn_1_E9680__fzgx_obj_lbl_1_bss_7C914 (*(u8 (*)[sizeof(GHOST_BSS.unk_1794)])&GHOST_BSS.unk_1794)
#endif
#ifdef __MWERKS__
extern u8 fn_1_E9680__lbl_1_bss_7C914__fzgx_offset_14[0x14];
#else
#define fn_1_E9680__lbl_1_bss_7C914__fzgx_offset_14 (*(u8 (*)[sizeof(GHOST_BSS.unk_17A8)])&GHOST_BSS.unk_17A8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_E9680__lbl_1_bss_7C914__fzgx_offset_28;
#else
#define fn_1_E9680__lbl_1_bss_7C914__fzgx_offset_28 (*(u32 *)&GHOST_BSS.unk_17BC)
#endif
#ifdef __MWERKS__
extern u32 fn_1_E9680__lbl_1_bss_7C914__fzgx_offset_2C;
#else
#define fn_1_E9680__lbl_1_bss_7C914__fzgx_offset_2C (*(u32 *)&GHOST_BSS.unk_17C0)
#endif
#ifdef __MWERKS__
extern u32 fn_1_E9680__lbl_1_bss_7C914__fzgx_offset_30;
#else
#define fn_1_E9680__lbl_1_bss_7C914__fzgx_offset_30 (*(u32 *)&GHOST_BSS.unk_17C4)
#endif
#ifdef __MWERKS__
extern u32 fn_1_E9680__fzgx_obj_lbl_1_bss_7C948;
extern u32 fn_1_E9680__fzgx_obj_lbl_1_bss_7C94C;
#else
#define fn_1_E9680__fzgx_obj_lbl_1_bss_7C948 (*(u32 *)&GHOST_BSS.unk_17C8)
#define fn_1_E9680__fzgx_obj_lbl_1_bss_7C94C (*(u32 *)&GHOST_BSS.unk_17CC)
#endif
#ifdef __MWERKS__
extern u8 fn_1_E9680__fzgx_obj_lbl_1_data_3E358[0xC];
#else
FZGX_OWNER(lbl_1_data_3E358);
#define fn_1_E9680__fzgx_obj_lbl_1_data_3E358 (*(u8 (*)[12])(lbl_1_data_3E358__fzgx_owner + 0x0))
#endif
extern u8 fn_1_E9680__fzgx_pool_gap_3E364[0x5C];
extern char fn_1_E9680__fzgx_pool_data_3E3C0[0xC];
extern char fn_1_E9680__fzgx_pool_data_3E3CC[0xC];
extern char fn_1_E9680__fzgx_pool_data_3E3D8[0xC];
extern char *fn_1_E9680__fzgx_pool_data_3E3E4[3];
extern u8 fn_1_E9680__fzgx_pool_gap_3E3F0[0x13C];
#ifdef __MWERKS__
extern s32 fn_1_E9680__fzgx_obj_lbl_1_data_3E52C;
extern s32 fn_1_E9680__fzgx_obj_lbl_1_data_3E530;
extern s16 fn_1_E9680__lbl_1_data_3E530__fzgx_offset_4;
#else
FZGX_OWNER(lbl_1_data_3E52C);
#define fn_1_E9680__fzgx_obj_lbl_1_data_3E52C (*(s32 *)(lbl_1_data_3E52C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_data_3E530);
#define fn_1_E9680__fzgx_obj_lbl_1_data_3E530 (*(s32 *)(lbl_1_data_3E530__fzgx_owner + 0x0))
#define fn_1_E9680__lbl_1_data_3E530__fzgx_offset_4 (*(s16 *)(lbl_1_data_3E530__fzgx_owner + 0x4))
#endif
extern s16 fn_1_E9680__fzgx_pool_gap_3E536;
extern u8 fn_1_E9680__fzgx_pool_gap_3E538[0xF4];
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_1_E9770_fzgx_bss_prime(void);
#pragma section code_type ".text"
void fn_1_E9770(uptr a, uptr b, u8 race_type, u8 course);
typedef void (*GhostHandler)(void);
extern struct { u32 w_0[18]; void *p_48[8]; u32 w_68[9]; void *p_8C[3]; } fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_gap_0;
#ifdef __MWERKS__
extern GhostHandler fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_handlers[17]; /* fzgx-allow: A1 measured pool bytes and bindings */
#else
#include "rel/main_rel/data/lbl_1_data_3E3E4.h"
#define fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_handlers ((GhostHandler *)((u8 *)&lbl_1_data_3E3E4 + 3 * sizeof(void *)))
#endif
extern struct { void *p_0[17]; u32 w_44[11]; void *p_70[6]; u32 w_88[8]; void *p_A8[6]; u32 w_C0[8]; void *p_E0[6]; } fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_gap_DC;
#ifdef __MWERKS__
extern s32 fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_current; /* fzgx-allow: A1 measured pool bytes and bindings */
extern s32 fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_pending[2]; /* fzgx-allow: A1 measured pool bytes and bindings */
#else
#define fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_current (*(s32 *)&lbl_1_data_3E52C)
#define fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_pending (*(s32 (*)[2])lbl_1_data_3E530__fzgx_owner)
#endif
void fn_1_E9BA8(void);
void fn_1_E9C68(void);
#ifdef __MWERKS__
extern u32 fn_1_E9CFC__fzgx_obj_lbl_1_bss_7B180[2];
extern s32 fn_1_E9CFC__fzgx_obj_lbl_1_bss_7B188;
extern u32 fn_1_E9CFC__lbl_1_bss_7B188__fzgx_offset_4;
extern u32 fn_1_E9CFC__fzgx_obj_lbl_1_bss_7B190;
#else
#define fn_1_E9CFC__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#define fn_1_E9CFC__fzgx_obj_lbl_1_bss_7B188 (*(s32 *)&GHOST_BSS.unk_8)
#define fn_1_E9CFC__lbl_1_bss_7B188__fzgx_offset_4 (*(u32 *)&GHOST_BSS.unk_C)
#define fn_1_E9CFC__fzgx_obj_lbl_1_bss_7B190 (*(u32 *)&GHOST_BSS.unk_10)
#endif
extern u8 fn_1_E9CFC__fzgx_pool_gap_7B194[0x18];
#ifdef __MWERKS__
extern u8 fn_1_E9CFC__fzgx_obj_lbl_1_bss_7B1AC[0x7F][0x28];
extern u32 fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C584;
#else
#define fn_1_E9CFC__fzgx_obj_lbl_1_bss_7B1AC (*(u8 (*)[127][40])&GHOST_BSS.arr_2C)
#define fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C584 (*(uptr *)&GHOST_BSS.unk_1404[0])
#endif
extern u8 fn_1_E9CFC__fzgx_pool_gap_7C588[0x1F8];
#ifdef __MWERKS__
extern void *fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_1FC[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_1FC (*(void * (*)[5])&GHOST_BSS.unk_1600[0])
#endif
#ifdef __MWERKS__
extern void *fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_210[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_210 (*(void * (*)[5])&GHOST_BSS.unk_1614[0])
#endif
#ifdef __MWERKS__
extern void *fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_224[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_224 (*(void * (*)[5])&GHOST_BSS.unk_1628[0])
#endif
#ifdef __MWERKS__
extern void *fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_238[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_238 (*(void * (*)[5])&GHOST_BSS.unk_163C[0])
#endif
#ifdef __MWERKS__
extern void *fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_24C[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_24C (*(void * (*)[5])&GHOST_BSS.unk_1650[0])
#endif
#ifdef __MWERKS__
extern void *fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_260[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_260 (*(void * (*)[5])&GHOST_BSS.unk_1664[0])
#endif
#ifdef __MWERKS__
extern void *fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_274[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_274 (*(void * (*)[5])&GHOST_BSS.unk_1678[0])
#endif
#ifdef __MWERKS__
extern void *fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_288[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_288 (*(void * (*)[5])&GHOST_BSS.unk_168C[0])
#endif
#ifdef __MWERKS__
extern void *fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_29C[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_29C (*(void * (*)[5])&GHOST_BSS.unk_16A0[0])
#endif
#ifdef __MWERKS__
extern void *fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_2B0[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_2B0 (*(void * (*)[5])&GHOST_BSS.unk_16B4)
#endif
#ifdef __MWERKS__
extern s32 fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C848;
extern u8 fn_1_E9CFC__lbl_1_bss_7C848__fzgx_offset_4;
#else
#define fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C848 (*(s32 *)&GHOST_BSS.unk_16C8)
#define fn_1_E9CFC__lbl_1_bss_7C848__fzgx_offset_4 (*(u8 *)&GHOST_BSS.unk_16CC)
#endif
extern u8 fn_1_E9CFC__fzgx_pool_gap_7C84D;
extern u8 fn_1_E9CFC__fzgx_pool_gap_7C84E;
extern u8 fn_1_E9CFC__fzgx_pool_gap_7C84F;
#ifdef __MWERKS__
extern u8 fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C850[0xC];
extern u32 fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C85C;
extern u32 fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_4;
#else
#define fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C850 (*(u8 (*)[12])&GHOST_BSS.unk_16D0)
#define fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C85C (*(u32 *)&GHOST_BSS.unk_16DC)
#define fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_4 (*(u32 *)&GHOST_BSS.unk_16E0)
#endif
#ifdef __MWERKS__
extern void *fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_8;
#else
#define fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_8 (*(void * *)&GHOST_BSS.unk_16E4)
#endif
#ifdef __MWERKS__
extern void *fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_C;
#else
#define fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_C (*(void * *)&GHOST_BSS.unk_16E8)
#endif
#ifdef __MWERKS__
extern void *fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_10[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_10 (*(void * (*)[5])&GHOST_BSS.unk_16EC[0])
#endif
#ifdef __MWERKS__
extern void *fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_24[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_24 (*(void * (*)[5])&GHOST_BSS.unk_1700[0])
#endif
#ifdef __MWERKS__
extern void *fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_38[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_38 (*(void * (*)[5])&GHOST_BSS.unk_1714[0])
#endif
#ifdef __MWERKS__
extern void *fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_4C[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_4C (*(void * (*)[5])&GHOST_BSS.unk_1728[0])
#endif
#ifdef __MWERKS__
extern s32 fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_60;
extern s32 fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_64;
extern uptr fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_68;
extern uptr fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_6C;
extern u8 fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_70;
extern u8 fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C8CD;
extern u8 fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C8CE;
#else
#define fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_60 (*(s32 *)&GHOST_BSS.unk_173C)
#define fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_64 (*(s32 *)&GHOST_BSS.unk_1740)
#define fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_68 (*(uptr *)&GHOST_BSS.unk_1744)
#define fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_6C (*(uptr *)&GHOST_BSS.unk_1748)
#define fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_70 (*(u8 *)&GHOST_BSS.unk_174C)
#define fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C8CD (*(u8 *)&GHOST_BSS.unk_174D)
#define fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C8CE (*(u8 *)&GHOST_BSS.unk_174E)
#endif
extern u8 fn_1_E9CFC__fzgx_pool_gap_7C8CF;
extern u8 fn_1_E9CFC__fzgx_pool_gap_7C8D0[4];
#ifdef __MWERKS__
extern u8 fn_1_E9CFC__lbl_1_bss_7C8CE__fzgx_offset_6;
#else
#define fn_1_E9CFC__lbl_1_bss_7C8CE__fzgx_offset_6 (*(u8 *)&GHOST_BSS.unk_1754)
#endif
extern u8 fn_1_E9CFC__fzgx_pool_gap_7C8D5;
extern u8 fn_1_E9CFC__fzgx_pool_gap_7C8D6;
extern u8 fn_1_E9CFC__fzgx_pool_gap_7C8D7;
extern u8 fn_1_E9CFC__fzgx_pool_gap_7C8D8[0x3C];
#ifdef __MWERKS__
extern Car *fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C914[5];
#else
#define fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C914 (*(Car * (*)[5])&GHOST_BSS.unk_1794[0])
#endif
#ifdef __MWERKS__
extern void *fn_1_E9CFC__lbl_1_bss_7C914__fzgx_offset_14[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C914__fzgx_offset_14 (*(void * (*)[5])&GHOST_BSS.unk_17A8[0])
#endif
#ifdef __MWERKS__
extern u32 fn_1_E9CFC__lbl_1_bss_7C914__fzgx_offset_28;
#else
#define fn_1_E9CFC__lbl_1_bss_7C914__fzgx_offset_28 (*(u32 *)&GHOST_BSS.unk_17BC)
#endif
#ifdef __MWERKS__
extern u32 fn_1_E9CFC__lbl_1_bss_7C914__fzgx_offset_2C;
#else
#define fn_1_E9CFC__lbl_1_bss_7C914__fzgx_offset_2C (*(u32 *)&GHOST_BSS.unk_17C0)
#endif
#ifdef __MWERKS__
extern u32 fn_1_E9CFC__lbl_1_bss_7C914__fzgx_offset_30;
#else
#define fn_1_E9CFC__lbl_1_bss_7C914__fzgx_offset_30 (*(u32 *)&GHOST_BSS.unk_17C4)
#endif
#ifdef __MWERKS__
extern u32 fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C948;
extern u32 fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C94C;
extern s16 fn_1_E9CFC__lbl_1_bss_7C94C__fzgx_offset_4[5];
#else
#define fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C948 (*(u32 *)&GHOST_BSS.unk_17C8)
#define fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C94C (*(u32 *)&GHOST_BSS.unk_17CC)
#define fn_1_E9CFC__lbl_1_bss_7C94C__fzgx_offset_4 (*(s16 (*)[5])&GHOST_BSS.unk_17D0)
#endif
extern s16 fn_1_E9CFC__fzgx_pool_gap_7C95A;
#ifdef __MWERKS__
extern u32 fn_1_E9CFC__lbl_1_bss_7C94C__fzgx_offset_10[5];
extern u8 fn_1_E9CFC__lbl_1_bss_7C94C__fzgx_offset_24[5][3];
#else
#define fn_1_E9CFC__lbl_1_bss_7C94C__fzgx_offset_10 (*(u32 (*)[5])&GHOST_BSS.unk_17DC)
#define fn_1_E9CFC__lbl_1_bss_7C94C__fzgx_offset_24 (*(u8 (*)[5][3])&GHOST_BSS.unk_17F0)
#endif
#ifdef __MWERKS__
extern u8 fn_1_E9CFC__fzgx_obj_lbl_1_data_3E358[0xC];
#else
FZGX_OWNER(lbl_1_data_3E358);
#define fn_1_E9CFC__fzgx_obj_lbl_1_data_3E358 (*(u8 (*)[12])(lbl_1_data_3E358__fzgx_owner + 0x0))
#endif
extern u8 fn_1_E9CFC__fzgx_pool_gap_3E364[0x1C8];
#ifdef __MWERKS__
extern s32 fn_1_E9CFC__fzgx_obj_lbl_1_data_3E52C;
extern s32 fn_1_E9CFC__fzgx_obj_lbl_1_data_3E530;
extern s16 fn_1_E9CFC__lbl_1_data_3E530__fzgx_offset_4;
#else
FZGX_OWNER(lbl_1_data_3E52C);
#define fn_1_E9CFC__fzgx_obj_lbl_1_data_3E52C (*(s32 *)(lbl_1_data_3E52C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_data_3E530);
#define fn_1_E9CFC__fzgx_obj_lbl_1_data_3E530 (*(s32 *)(lbl_1_data_3E530__fzgx_owner + 0x0))
#define fn_1_E9CFC__lbl_1_data_3E530__fzgx_offset_4 (*(s16 *)(lbl_1_data_3E530__fzgx_owner + 0x4))
#endif
extern s16 fn_1_E9CFC__fzgx_pool_gap_3E536;
extern u8 fn_1_E9CFC__fzgx_pool_gap_3E538[0xF4];
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_1_E9CFC_fzgx_bss_prime(void);
__declspec(section ".fzgxpool") void fzgx_data_prime(void);
#pragma section code_type ".text"
static inline void free_entry_E9CFC(void **p, int line) {
    if (*p != NULL) {
        fn_1_46B4(lbl_801A6410[0], (void *)*p, "ghost.c", line);
        *p = NULL;
    }
}
void fn_1_E9CFC(void);
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    s16 unk_4;
    u16 unk_6;
    u32 unk_8[2];
} Rec10; /* the 0x440-byte Car allocated per slot at +0x1794 */
typedef struct {
    s16 unk_0;
    s16 unk_2;
    u32 unk_4;
} Obj1838;
#ifdef __MWERKS__
extern u32 fn_1_EA314__fzgx_obj_lbl_1_bss_7B180[2];
extern s32 fn_1_EA314__fzgx_obj_lbl_1_bss_7B188;
extern s32 fn_1_EA314__lbl_1_bss_7B188__fzgx_offset_4;
extern u32 fn_1_EA314__fzgx_obj_lbl_1_bss_7B190;
#else
#define fn_1_EA314__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#define fn_1_EA314__fzgx_obj_lbl_1_bss_7B188 (*(s32 *)&GHOST_BSS.unk_8)
#define fn_1_EA314__lbl_1_bss_7B188__fzgx_offset_4 (*(s32 *)&GHOST_BSS.unk_C)
#define fn_1_EA314__fzgx_obj_lbl_1_bss_7B190 (*(u32 *)&GHOST_BSS.unk_10)
#endif
extern u32 fn_1_EA314__fzgx_pool_gap_7B194;
extern u32 fn_1_EA314__fzgx_pool_gap_7B198;
#ifdef __MWERKS__
extern u32 fn_1_EA314__fzgx_obj_lbl_1_bss_7B19C;
#else
#define fn_1_EA314__fzgx_obj_lbl_1_bss_7B19C (*(uptr *)&GHOST_BSS.unk_1C)
#endif
#ifdef __MWERKS__
extern s32 fn_1_EA314__lbl_1_bss_7B19C__fzgx_offset_4;
#else
#define fn_1_EA314__lbl_1_bss_7B19C__fzgx_offset_4 (*(s32 *)&GHOST_BSS.unk_20)
#endif
extern u8 fn_1_EA314__fzgx_pool_gap_7B1A4[0x13E0];
#ifdef __MWERKS__
extern u8 fn_1_EA314__fzgx_obj_lbl_1_bss_7C584[0x1FC];
#else
#define fn_1_EA314__fzgx_obj_lbl_1_bss_7C584 (*(u8 (*)[508])&GHOST_BSS.unk_1404[0])
#endif
#ifdef __MWERKS__
extern f32 *fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_1FC[5];
#else
#define fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_1FC (*(f32 * (*)[5])&GHOST_BSS.unk_1600[0])
#endif
#ifdef __MWERKS__
extern f32 *fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_210[5];
#else
#define fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_210 (*(f32 * (*)[5])&GHOST_BSS.unk_1614[0])
#endif
#ifdef __MWERKS__
extern f32 *fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_224[5];
#else
#define fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_224 (*(f32 * (*)[5])&GHOST_BSS.unk_1628[0])
#endif
#ifdef __MWERKS__
extern f32 *fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_238[5];
#else
#define fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_238 (*(f32 * (*)[5])&GHOST_BSS.unk_163C[0])
#endif
#ifdef __MWERKS__
extern u8 *fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_24C[5];
#else
#define fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_24C (*(u8 * (*)[5])&GHOST_BSS.unk_1650[0])
#endif
#ifdef __MWERKS__
extern s16 *fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_260[5];
#else
#define fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_260 (*(s16 * (*)[5])&GHOST_BSS.unk_1664[0])
#endif
#ifdef __MWERKS__
extern u8 *fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_274[5];
#else
#define fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_274 (*(u8 * (*)[5])&GHOST_BSS.unk_1678[0])
#endif
#ifdef __MWERKS__
extern u8 *fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_288[5];
#else
#define fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_288 (*(u8 * (*)[5])&GHOST_BSS.unk_168C[0])
#endif
#ifdef __MWERKS__
extern u16 *fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_29C[5];
#else
#define fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_29C (*(u16 * (*)[5])&GHOST_BSS.unk_16A0[0])
#endif
#ifdef __MWERKS__
extern u8 *fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_2B0[5];
#else
#define fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_2B0 (*(u8 * (*)[5])&GHOST_BSS.unk_16B4)
#endif
extern u32 fn_1_EA314__fzgx_pool_gap_7C848[2];
#ifdef __MWERKS__
extern u32 fn_1_EA314__fzgx_obj_lbl_1_bss_7C850;
extern u32 fn_1_EA314__lbl_1_bss_7C850__fzgx_offset_4;
#else
#define fn_1_EA314__fzgx_obj_lbl_1_bss_7C850 (*(u32 *)&GHOST_BSS.unk_16D0)
#define fn_1_EA314__lbl_1_bss_7C850__fzgx_offset_4 (*(u32 *)&GHOST_BSS.unk_16D4)
#endif
extern u32 fn_1_EA314__fzgx_pool_gap_7C858;
#ifdef __MWERKS__
extern u32 fn_1_EA314__fzgx_obj_lbl_1_bss_7C85C;
#else
#define fn_1_EA314__fzgx_obj_lbl_1_bss_7C85C (*(u32 *)&GHOST_BSS.unk_16DC)
#endif
extern u32 fn_1_EA314__fzgx_pool_gap_7C860;
#ifdef __MWERKS__
extern Rec10 *fn_1_EA314__lbl_1_bss_7C85C__fzgx_offset_8;
#else
#define fn_1_EA314__lbl_1_bss_7C85C__fzgx_offset_8 (*(Rec10 * *)&GHOST_BSS.unk_16E4)
#endif
#ifdef __MWERKS__
extern u8 *fn_1_EA314__lbl_1_bss_7C85C__fzgx_offset_C;
#else
#define fn_1_EA314__lbl_1_bss_7C85C__fzgx_offset_C (*(u8 * *)&GHOST_BSS.unk_16E8)
#endif
extern u8 fn_1_EA314__fzgx_pool_gap_7C86C[0x61];
extern u8 fn_1_EA314__fzgx_pool_gap_7C8CD;
#ifdef __MWERKS__
extern u8 fn_1_EA314__fzgx_obj_lbl_1_bss_7C8CE;
#else
#define fn_1_EA314__fzgx_obj_lbl_1_bss_7C8CE (*(u8 *)&GHOST_BSS.unk_174E)
#endif
extern u8 fn_1_EA314__fzgx_pool_gap_7C8CF;
extern u8 fn_1_EA314__fzgx_pool_gap_7C8D0[0x8];
#ifdef __MWERKS__
extern u8 fn_1_EA314__lbl_1_bss_7C8CE__fzgx_offset_A[0x3C];
#else
#define fn_1_EA314__lbl_1_bss_7C8CE__fzgx_offset_A (*(u8 (*)[60])&GHOST_BSS.unk_1758)
#endif
#ifdef __MWERKS__
extern Car *fn_1_EA314__fzgx_obj_lbl_1_bss_7C914[5];
#else
#define fn_1_EA314__fzgx_obj_lbl_1_bss_7C914 (*(Car * (*)[5])&GHOST_BSS.unk_1794[0])
#endif
#ifdef __MWERKS__
extern void *fn_1_EA314__lbl_1_bss_7C914__fzgx_offset_14[5];
#else
#define fn_1_EA314__lbl_1_bss_7C914__fzgx_offset_14 (*(void * (*)[5])&GHOST_BSS.unk_17A8[0])
#endif
extern u32 fn_1_EA314__fzgx_pool_gap_7C93C;
#ifdef __MWERKS__
extern u32 fn_1_EA314__lbl_1_bss_7C914__fzgx_offset_2C;
#else
#define fn_1_EA314__lbl_1_bss_7C914__fzgx_offset_2C (*(u32 *)&GHOST_BSS.unk_17C0)
#endif
extern u32 fn_1_EA314__fzgx_pool_gap_7C944;
extern u32 fn_1_EA314__fzgx_pool_gap_7C948;
#ifdef __MWERKS__
extern s32 fn_1_EA314__fzgx_obj_lbl_1_bss_7C94C;
extern s16 fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_4[6];
extern s32 fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_10[5];
extern u8 fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_24[5][3];
#else
#define fn_1_EA314__fzgx_obj_lbl_1_bss_7C94C (*(s32 *)&GHOST_BSS.unk_17CC)
#define fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_4 (*(s16 (*)[6])&GHOST_BSS.unk_17D0)
#define fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_10 (*(s32 (*)[5])&GHOST_BSS.unk_17DC)
#define fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_24 (*(u8 (*)[5][3])&GHOST_BSS.unk_17F0)
#endif
extern u8 fn_1_EA314__fzgx_pool_gap_7C97F;
#ifdef __MWERKS__
extern u8 fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_34[0xC];
extern u32 fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_40[5];
extern u32 fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_54;
extern u32 fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_58[5];
extern Obj1838 fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_6C;
#else
#define fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_34 (*(u8 (*)[12])&GHOST_BSS.unk_1800)
#define fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_40 (*(u32 (*)[5])&GHOST_BSS.arr_180C)
#define fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_54 (*(u32 *)&GHOST_BSS.unk_1820)
#define fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_58 (*(u32 (*)[5])&GHOST_BSS.unk_1824)
#define fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_6C (*(Obj1838 *)&GHOST_BSS.unk_1838)
#endif
extern u8 fn_1_EA314__fzgx_pool_gap_7C9C0[0x98];
#ifdef __MWERKS__
extern u8 fn_1_EA314__fzgx_obj_lbl_1_bss_7CA58[5][0x30];
extern u8 fn_1_EA314__lbl_1_bss_7CA58__fzgx_offset_F0[5][0x620];
#else
#define fn_1_EA314__fzgx_obj_lbl_1_bss_7CA58 (*(u8 (*)[5][48])&GHOST_BSS.arr_18D8)
#define fn_1_EA314__lbl_1_bss_7CA58__fzgx_offset_F0 (*(u8 (*)[5][1568])&GHOST_BSS.arr_19C8)
#endif
#ifdef __MWERKS__
extern u8 fn_1_EA314__fzgx_obj_lbl_1_data_3E358[0xC];
#else
FZGX_OWNER(lbl_1_data_3E358);
#define fn_1_EA314__fzgx_obj_lbl_1_data_3E358 (*(u8 (*)[12])(lbl_1_data_3E358__fzgx_owner + 0x0))
#endif
extern u8 fn_1_EA314__fzgx_pool_gap_3E364[0x1C8];
#ifdef __MWERKS__
extern u32 fn_1_EA314__fzgx_obj_lbl_1_data_3E52C;
extern u32 fn_1_EA314__fzgx_obj_lbl_1_data_3E530;
extern s16 fn_1_EA314__lbl_1_data_3E530__fzgx_offset_4;
#else
FZGX_OWNER(lbl_1_data_3E52C);
#define fn_1_EA314__fzgx_obj_lbl_1_data_3E52C (*(u32 *)(lbl_1_data_3E52C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_data_3E530);
#define fn_1_EA314__fzgx_obj_lbl_1_data_3E530 (*(u32 *)(lbl_1_data_3E530__fzgx_owner + 0x0))
#define fn_1_EA314__lbl_1_data_3E530__fzgx_offset_4 (*(s16 *)(lbl_1_data_3E530__fzgx_owner + 0x4))
#endif
extern s16 fn_1_EA314__fzgx_pool_gap_3E536;
extern u8 fn_1_EA314__fzgx_pool_gap_3E538[0xF4];
#pragma section code_type ".fzgxpool"
void fn_1_EA314_fzgx_bss_layout(void);
#pragma section code_type ".text"
void fn_1_EA314(s32 arg);
#ifdef __MWERKS__
extern u32 lbl_1_bss_7C94C[67];
#else
#define lbl_1_bss_7C94C (*(u32 (*)[67])&GHOST_BSS.unk_17CC)
#endif
void fn_1_EB074(u32 value);
void fn_1_EB080(int mode);
int fn_1_EB0B0(void);
#ifdef __MWERKS__
#define fn_1_EB0D8_LAST(values, lengths, i, off) ((*(f32 **)((u8 *)(values) + (off)))[*(u32 *)((u8 *)(lengths) + (off)) - 1])
#else
#define fn_1_EB0D8_LAST(values, lengths, i, off) ((values)[i][(lengths)[i] - 1])
#endif
void *fn_1_EB0D8(u32 i);
int fn_1_EB200(void);
int fn_1_EB248(void);
#ifdef __MWERKS__
extern u32 fn_1_EB200__fzgx_obj_lbl_1_bss_7B180[2];
extern u32 fn_1_EB200__fzgx_obj_lbl_1_bss_7B188[2];
#else
#define fn_1_EB200__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#define fn_1_EB200__fzgx_obj_lbl_1_bss_7B188 (*(u32 (*)[2])&GHOST_BSS.unk_8)
#endif
#ifdef __MWERKS__
extern u32 lbl_1_bss_7B190[2];
#else
#define lbl_1_bss_7B190 (*(u32 (*)[2])&GHOST_BSS.unk_10)
#endif
#ifdef __MWERKS__
extern s32 lbl_1_bss_7B198;
#else
#define lbl_1_bss_7B198 (*(s32 *)&GHOST_BSS.unk_18)
#endif
#ifdef __MWERKS__
extern uptr lbl_1_bss_7B19C[2];
#else
#define lbl_1_bss_7B19C (*(uptr (*)[2])&GHOST_BSS.unk_1C)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB200__fzgx_obj_lbl_1_bss_7B1A4[2];
extern u32 fn_1_EB200__fzgx_obj_lbl_1_bss_7B1AC[1270];
extern u32 fn_1_EB200__fzgx_obj_lbl_1_bss_7C584[177];
extern u32 fn_1_EB200__lbl_1_bss_7C848__fzgx_offset_0;
extern u8 fn_1_EB200__lbl_1_bss_7C848__fzgx_offset_4;
extern u8 fn_1_EB200__lbl_1_bss_7C848__fzgx_offset_5;
extern u16 fn_1_EB200__lbl_1_bss_7C848__fzgx_offset_6;
#else
#define fn_1_EB200__fzgx_obj_lbl_1_bss_7B1A4 (*(u32 (*)[2])&GHOST_BSS.unk_24)
#define fn_1_EB200__fzgx_obj_lbl_1_bss_7B1AC (*(u32 (*)[1270])&GHOST_BSS.arr_2C)
#define fn_1_EB200__fzgx_obj_lbl_1_bss_7C584 (*(uptr (*)[177])&GHOST_BSS.unk_1404[0])
#define fn_1_EB200__lbl_1_bss_7C848__fzgx_offset_0 (*(u32 *)&GHOST_BSS.unk_16C8)
#define fn_1_EB200__lbl_1_bss_7C848__fzgx_offset_4 (*(u8 *)&GHOST_BSS.unk_16CC)
#define fn_1_EB200__lbl_1_bss_7C848__fzgx_offset_5 (*(u8 *)&GHOST_BSS.pad_16CD)
#define fn_1_EB200__lbl_1_bss_7C848__fzgx_offset_6 (*(u16 *)((u8 *)&GHOST_BSS.pad_16CD + 0x1))
#endif
#ifdef __MWERKS__
extern u32 lbl_1_bss_7C850[3];
#else
#define lbl_1_bss_7C850 (*(u32 (*)[3])&GHOST_BSS.unk_16D0)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB200__fzgx_obj_lbl_1_bss_7C85C[28];
extern u8 fn_1_EB200__lbl_1_bss_7C85C__fzgx_offset_70;
extern u8 fn_1_EB200__lbl_1_bss_7C85C__fzgx_offset_71;
extern u8 fn_1_EB200__lbl_1_bss_7C85C__fzgx_offset_72;
extern u8 fn_1_EB200__lbl_1_bss_7C8CE__fzgx_offset_1;
extern u32 fn_1_EB200__lbl_1_bss_7C8CE__fzgx_offset_2;
extern u8 fn_1_EB200__lbl_1_bss_7C8CE__fzgx_offset_6;
extern u8 fn_1_EB200__lbl_1_bss_7C8CE__fzgx_offset_7;
extern u16 fn_1_EB200__lbl_1_bss_7C8CE__fzgx_offset_8;
extern u32 fn_1_EB200__lbl_1_bss_7C8CE__fzgx_offset_A[15];
#else
#define fn_1_EB200__fzgx_obj_lbl_1_bss_7C85C (*(u32 (*)[28])&GHOST_BSS.unk_16DC)
#define fn_1_EB200__lbl_1_bss_7C85C__fzgx_offset_70 (*(u8 *)&GHOST_BSS.unk_174C)
#define fn_1_EB200__lbl_1_bss_7C85C__fzgx_offset_71 (*(u8 *)&GHOST_BSS.unk_174D)
#define fn_1_EB200__lbl_1_bss_7C85C__fzgx_offset_72 (*(u8 *)&GHOST_BSS.unk_174E)
#define fn_1_EB200__lbl_1_bss_7C8CE__fzgx_offset_1 (*(u8 *)&GHOST_BSS.pad_174F)
#define fn_1_EB200__lbl_1_bss_7C8CE__fzgx_offset_2 (*(uptr *)&GHOST_BSS.unk_1750)
#define fn_1_EB200__lbl_1_bss_7C8CE__fzgx_offset_6 (*(u8 *)&GHOST_BSS.unk_1754)
#define fn_1_EB200__lbl_1_bss_7C8CE__fzgx_offset_7 (*(u8 *)&GHOST_BSS.pad_1755)
#define fn_1_EB200__lbl_1_bss_7C8CE__fzgx_offset_8 (*(u16 *)((u8 *)&GHOST_BSS.pad_1755 + 0x1))
#define fn_1_EB200__lbl_1_bss_7C8CE__fzgx_offset_A (*(u32 (*)[15])&GHOST_BSS.unk_1758)
#endif
#ifdef __MWERKS__
extern uptr lbl_1_bss_7C914[13];
#else
#define lbl_1_bss_7C914 (*(uptr (*)[13])&GHOST_BSS.unk_1794[0])
#endif
#ifdef __MWERKS__
extern u32 lbl_1_bss_7C948;
#else
#define lbl_1_bss_7C948 (*(u32 *)&GHOST_BSS.unk_17C8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_0;
extern s16 fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_4[5];
extern u16 fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_E;
extern u32 fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_10[5];
extern u8 fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_24[15];
extern u8 fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_33;
extern u32 fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_34[54];
#else
#define fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_0 (*(u32 *)&GHOST_BSS.unk_17CC)
#define fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_4 (*(s16 (*)[5])&GHOST_BSS.unk_17D0)
#define fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_E (*(u16 *)&GHOST_BSS.pad_17DA)
#define fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_10 (*(u32 (*)[5])&GHOST_BSS.unk_17DC)
#define fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_24 (*(u8 (*)[15])&GHOST_BSS.unk_17F0)
#define fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_33 (*(u8 *)&GHOST_BSS.pad_17FF)
#define fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_34 (*(u32 (*)[54])&GHOST_BSS.unk_1800)
#endif
#pragma section code_type ".fzgxpool"
void fn_1_EB29C_fzgx_bss_layout(void);
#pragma section code_type ".text"
void fn_1_EB29C(void);
#ifdef __MWERKS__
extern u32 fn_1_EB330__fzgx_obj_lbl_1_bss_7B180[2];
extern u32 fn_1_EB330__fzgx_obj_lbl_1_bss_7B188[2];
#else
#define fn_1_EB330__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#define fn_1_EB330__fzgx_obj_lbl_1_bss_7B188 (*(u32 (*)[2])&GHOST_BSS.unk_8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB330__lbl_1_bss_7B190[2];
#else
#define fn_1_EB330__lbl_1_bss_7B190 (*(u32 (*)[2])&GHOST_BSS.unk_10)
#endif
#ifdef __MWERKS__
extern s32 fn_1_EB330__lbl_1_bss_7B198;
#else
#define fn_1_EB330__lbl_1_bss_7B198 (*(s32 *)&GHOST_BSS.unk_18)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB330__lbl_1_bss_7B19C[2];
#else
#define fn_1_EB330__lbl_1_bss_7B19C (*(uptr (*)[2])&GHOST_BSS.unk_1C)
#endif
#ifdef __MWERKS__
extern s32 fn_1_EB330__fzgx_obj_lbl_1_bss_7B1A4;
extern u32 fn_1_EB330__lbl_1_bss_7B1A4__fzgx_offset_4;
extern u8 fn_1_EB330__fzgx_obj_lbl_1_bss_7B1AC;
extern u8 fn_1_EB330__lbl_1_bss_7B1AC__fzgx_offset_1;
extern u16 fn_1_EB330__lbl_1_bss_7B1AC__fzgx_offset_2;
extern u32 fn_1_EB330__lbl_1_bss_7B1AC__fzgx_offset_4[1269];
extern u8 fn_1_EB330__fzgx_obj_lbl_1_bss_7C584;
extern u8 fn_1_EB330__lbl_1_bss_7C584__fzgx_offset_1;
extern u16 fn_1_EB330__lbl_1_bss_7C584__fzgx_offset_2;
extern u32 fn_1_EB330__lbl_1_bss_7C584__fzgx_offset_4[176];
#else
#define fn_1_EB330__fzgx_obj_lbl_1_bss_7B1A4 (*(s32 *)&GHOST_BSS.unk_24)
#define fn_1_EB330__lbl_1_bss_7B1A4__fzgx_offset_4 (*(u32 *)&GHOST_BSS.pad_28)
#define fn_1_EB330__fzgx_obj_lbl_1_bss_7B1AC (*(u8 *)&GHOST_BSS.arr_2C)
#define fn_1_EB330__lbl_1_bss_7B1AC__fzgx_offset_1 (*(u8 *)&GHOST_BSS.unk_2D)
#define fn_1_EB330__lbl_1_bss_7B1AC__fzgx_offset_2 (*(u16 *)&GHOST_BSS.unk_2E)
#define fn_1_EB330__lbl_1_bss_7B1AC__fzgx_offset_4 (*(u32 (*)[1269])&GHOST_BSS.arr_30)
#define fn_1_EB330__fzgx_obj_lbl_1_bss_7C584 (*(u8 *)&GHOST_BSS.unk_1404[0])
#define fn_1_EB330__lbl_1_bss_7C584__fzgx_offset_1 (*(u8 *)((u8 *)&GHOST_BSS.unk_1404 + 0x1))
#define fn_1_EB330__lbl_1_bss_7C584__fzgx_offset_2 (*(u16 *)((u8 *)&GHOST_BSS.unk_1404 + 0x2))
#define fn_1_EB330__lbl_1_bss_7C584__fzgx_offset_4 (*(uptr (*)[176])&GHOST_BSS.unk_1404[1])
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB330__lbl_1_bss_7C848[2];
#else
#define fn_1_EB330__lbl_1_bss_7C848 (*(u32 (*)[2])&GHOST_BSS.unk_16C8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB330__lbl_1_bss_7C850[3];
#else
#define fn_1_EB330__lbl_1_bss_7C850 (*(u32 (*)[3])&GHOST_BSS.unk_16D0)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB330__fzgx_obj_lbl_1_bss_7C85C[28];
extern u8 fn_1_EB330__lbl_1_bss_7C85C__fzgx_offset_70;
extern u8 fn_1_EB330__lbl_1_bss_7C85C__fzgx_offset_71;
extern u8 fn_1_EB330__lbl_1_bss_7C85C__fzgx_offset_72;
extern u32 fn_1_EB330__lbl_1_bss_7C8CE__fzgx_offset_2[17];
#else
#define fn_1_EB330__fzgx_obj_lbl_1_bss_7C85C (*(u32 (*)[28])&GHOST_BSS.unk_16DC)
#define fn_1_EB330__lbl_1_bss_7C85C__fzgx_offset_70 (*(u8 *)&GHOST_BSS.unk_174C)
#define fn_1_EB330__lbl_1_bss_7C85C__fzgx_offset_71 (*(u8 *)&GHOST_BSS.unk_174D)
#define fn_1_EB330__lbl_1_bss_7C85C__fzgx_offset_72 (*(u8 *)&GHOST_BSS.unk_174E)
#define fn_1_EB330__lbl_1_bss_7C8CE__fzgx_offset_2 (*(uptr (*)[17])&GHOST_BSS.unk_1750)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB330__lbl_1_bss_7C914[13];
#else
#define fn_1_EB330__lbl_1_bss_7C914 (*(uptr (*)[13])&GHOST_BSS.unk_1794[0])
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB330__lbl_1_bss_7C948;
#else
#define fn_1_EB330__lbl_1_bss_7C948 (*(u32 *)&GHOST_BSS.unk_17C8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB330__lbl_1_bss_7C94C[67];
#else
#define fn_1_EB330__lbl_1_bss_7C94C (*(u32 (*)[67])&GHOST_BSS.unk_17CC)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB330__lbl_1_bss_7CA58[2020];
#else
#define fn_1_EB330__lbl_1_bss_7CA58 (*(u32 (*)[2020])&GHOST_BSS.arr_18D8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB330__lbl_1_bss_7E9E8__fzgx_offset_0[4];
extern s32 fn_1_EB330__lbl_1_bss_7E9E8__fzgx_offset_10;
extern s32 fn_1_EB330__lbl_1_bss_7E9E8__fzgx_offset_14;
#else
#define fn_1_EB330__lbl_1_bss_7E9E8__fzgx_offset_0 (*(u32 (*)[4])&GHOST_BSS.arr_3868)
#define fn_1_EB330__lbl_1_bss_7E9E8__fzgx_offset_10 (*(s32 *)&GHOST_BSS.unk_3878)
#define fn_1_EB330__lbl_1_bss_7E9E8__fzgx_offset_14 (*(s32 *)&GHOST_BSS.unk_387C)
#endif
#ifdef __MWERKS__
extern u8 fn_1_EB330__lbl_1_bss_7EA00;
#else
#define fn_1_EB330__lbl_1_bss_7EA00 (*(u8 *)&GHOST_BSS.unk_3880)
#endif
#ifdef __MWERKS__
extern u8 fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_1;
extern u16 fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_2;
extern s32 fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_4;
extern s32 fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_8;
extern u8 fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_C;
extern u8 fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_D;
extern u16 fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_E;
extern s32 fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_10;
extern u32 fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_14[9];
#else
#define fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_1 (*(u8 *)&GHOST_BSS.pad_3881)
#define fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_2 (*(u16 *)((u8 *)&GHOST_BSS.pad_3881 + 0x1))
#define fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_4 (*(s32 *)&GHOST_BSS.unk_3884)
#define fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_8 (*(s32 *)&GHOST_BSS.unk_3888)
#define fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_C (*(u8 *)&GHOST_BSS.unk_388C)
#define fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_D (*(u8 *)&GHOST_BSS.pad_388D)
#define fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_E (*(u16 *)((u8 *)&GHOST_BSS.pad_388D + 0x1))
#define fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_10 (*(s32 *)&GHOST_BSS.unk_3890)
#define fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_14 (*(u32 (*)[9])&GHOST_BSS.unk_3894)
#endif
#pragma section code_type ".fzgxpool"
void fn_1_EB330_fzgx_bss_layout(void);
#pragma section code_type ".text"
void fn_1_EB330(void);
typedef struct {
	u32 unk_0[9];
	u8 unk_24;
	u8 unk_25;
	u16 unk_26;
} Entry_28; /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
extern u32 fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B180[2];
extern u32 fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B188[2];
#else
#define fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#define fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B188 (*(u32 (*)[2])&GHOST_BSS.unk_8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB4BC__lbl_1_bss_7B190[2];
#else
#define fn_1_EB4BC__lbl_1_bss_7B190 (*(u32 (*)[2])&GHOST_BSS.unk_10)
#endif
#ifdef __MWERKS__
extern s32 fn_1_EB4BC__lbl_1_bss_7B198;
#else
#define fn_1_EB4BC__lbl_1_bss_7B198 (*(s32 *)&GHOST_BSS.unk_18)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB4BC__lbl_1_bss_7B19C[2];
#else
#define fn_1_EB4BC__lbl_1_bss_7B19C (*(uptr (*)[2])&GHOST_BSS.unk_1C)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B1A4[2];
extern Entry_28 fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B1AC[127];
#else
#define fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B1A4 (*(u32 (*)[2])&GHOST_BSS.unk_24)
#define fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B1AC (*(Entry_28 (*)[127])&GHOST_BSS.arr_2C)
#endif
#ifdef __MWERKS__
extern void* fn_1_EB4BC__fzgx_obj_lbl_1_bss_7C584[127];
#else
#define fn_1_EB4BC__fzgx_obj_lbl_1_bss_7C584 (*(void* (*)[127])&GHOST_BSS.unk_1404[0])
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB4BC__lbl_1_bss_7C584__fzgx_offset_1FC[50];
#else
#define fn_1_EB4BC__lbl_1_bss_7C584__fzgx_offset_1FC (*(uptr (*)[50])&GHOST_BSS.unk_1600[0])
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB4BC__lbl_1_bss_7C848[2];
#else
#define fn_1_EB4BC__lbl_1_bss_7C848 (*(u32 (*)[2])&GHOST_BSS.unk_16C8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB4BC__lbl_1_bss_7C850[3];
#else
#define fn_1_EB4BC__lbl_1_bss_7C850 (*(u32 (*)[3])&GHOST_BSS.unk_16D0)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB4BC__fzgx_obj_lbl_1_bss_7C85C[28];
extern u8 fn_1_EB4BC__lbl_1_bss_7C85C__fzgx_offset_70;
extern u8 fn_1_EB4BC__lbl_1_bss_7C85C__fzgx_offset_71;
extern u8 fn_1_EB4BC__lbl_1_bss_7C85C__fzgx_offset_72;
extern u32 fn_1_EB4BC__lbl_1_bss_7C8CE__fzgx_offset_2[17];
#else
#define fn_1_EB4BC__fzgx_obj_lbl_1_bss_7C85C (*(u32 (*)[28])&GHOST_BSS.unk_16DC)
#define fn_1_EB4BC__lbl_1_bss_7C85C__fzgx_offset_70 (*(u8 *)&GHOST_BSS.unk_174C)
#define fn_1_EB4BC__lbl_1_bss_7C85C__fzgx_offset_71 (*(u8 *)&GHOST_BSS.unk_174D)
#define fn_1_EB4BC__lbl_1_bss_7C85C__fzgx_offset_72 (*(u8 *)&GHOST_BSS.unk_174E)
#define fn_1_EB4BC__lbl_1_bss_7C8CE__fzgx_offset_2 (*(uptr (*)[17])&GHOST_BSS.unk_1750)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB4BC__lbl_1_bss_7C914[13];
#else
#define fn_1_EB4BC__lbl_1_bss_7C914 (*(uptr (*)[13])&GHOST_BSS.unk_1794[0])
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB4BC__lbl_1_bss_7C948;
#else
#define fn_1_EB4BC__lbl_1_bss_7C948 (*(u32 *)&GHOST_BSS.unk_17C8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB4BC__lbl_1_bss_7C94C[67];
#else
#define fn_1_EB4BC__lbl_1_bss_7C94C (*(u32 (*)[67])&GHOST_BSS.unk_17CC)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB4BC__lbl_1_bss_7CA58[2020];
#else
#define fn_1_EB4BC__lbl_1_bss_7CA58 (*(u32 (*)[2020])&GHOST_BSS.arr_18D8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB4BC__lbl_1_bss_7E9E8__fzgx_offset_0[5];
extern s32 fn_1_EB4BC__lbl_1_bss_7E9E8__fzgx_offset_14;
#else
#define fn_1_EB4BC__lbl_1_bss_7E9E8__fzgx_offset_0 (*(u32 (*)[5])&GHOST_BSS.arr_3868)
#define fn_1_EB4BC__lbl_1_bss_7E9E8__fzgx_offset_14 (*(s32 *)&GHOST_BSS.unk_387C)
#endif
#pragma section code_type ".fzgxpool"
void fn_1_EB4BC_fzgx_bss_layout(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
void fn_1_EB4BC_fzgx_string_layout(void);
#pragma section code_type ".text"
s32 fn_1_EB4BC(void);
typedef struct {
    u8 pad_0[0x1];
    u8 unk_1;
    u8 pad_2[0x26];
} fn_1_EB85C_GhostEntry;
int fn_1_EB85C(void);
#include "dolphin/types.h"
#include "rel/main_rel/ghost.h"
#include "font.h"
extern f64 __fabs(f64);
extern u32 lbl_801A66B4;
extern u32 lbl_801A66A0;
typedef union { struct { u8 r, g, b, a; }; u32 word; } PanelColor;
extern u32 lbl_1_rodata_6B70;
extern u32 lbl_1_rodata_6B74;
extern u32 lbl_1_rodata_6B78;
extern u32 lbl_1_rodata_6B7C;
extern u32 lbl_1_rodata_6B80;
extern u32 lbl_1_rodata_6B84;
extern u32 lbl_1_rodata_6B88;
extern u32 lbl_1_rodata_6B8C;
extern u32 lbl_1_rodata_6B90;
#define PANEL_COLOR(x) (*(const PanelColor *)&(x))
extern f32 lbl_1_rodata_26F8[sizeof(FontDrawPacket) / 4];
extern const f32 lbl_1_rodata_6B60;
extern const f32 lbl_1_rodata_6B94;
extern const f32 lbl_1_rodata_6B98;
extern const f32 lbl_1_rodata_6B9C;
extern const f32 lbl_1_rodata_6BA0;
extern const f32 lbl_1_rodata_6BA4;
extern const f32 lbl_1_rodata_6BA8;
extern const f32 lbl_1_rodata_6BAC;
extern const f32 lbl_1_rodata_6BB0;
extern const f32 lbl_1_rodata_6BB4;
extern const f32 lbl_1_rodata_6BB8;
extern const f32 lbl_1_rodata_6BBC;
extern const f32 lbl_1_rodata_6BC0;
extern const f32 lbl_1_rodata_6BC4;
extern const f32 lbl_1_rodata_6BC8;
extern const f32 lbl_1_rodata_6BCC;
extern const f32 lbl_1_rodata_6BD0;
extern const f32 lbl_1_rodata_6BD4;
extern const f32 lbl_1_rodata_6BD8;
extern const f32 lbl_1_rodata_6BDC;
extern const f32 lbl_1_rodata_6BE0;
extern const f64 lbl_1_rodata_6BE8;
extern const f64 lbl_1_rodata_6BF0;
extern const f64 lbl_1_rodata_6BF8;
extern const f64 lbl_1_rodata_6C00;
extern const f32 lbl_1_rodata_6C08;
extern const f32 lbl_1_rodata_6C0C;
extern const f32 lbl_1_rodata_6C10;
extern const f32 lbl_1_rodata_6C14;
extern const f32 lbl_1_rodata_6C18;
extern const f64 lbl_1_rodata_6C20;
extern const f64 lbl_1_rodata_6C28;
extern const f32 lbl_1_rodata_6C30;
extern const f32 lbl_1_rodata_6C34;
extern const f32 lbl_1_rodata_6C38;
extern const f32 lbl_1_rodata_6C3C;
extern const f32 lbl_1_rodata_6C40;
extern const f32 lbl_1_rodata_6C44;
extern const f32 lbl_1_rodata_6C48;
extern const f32 lbl_1_rodata_6C4C;
extern const f64 lbl_1_rodata_6C50;
extern const f64 lbl_1_rodata_6C58;
extern const f64 lbl_1_rodata_6C60;
extern const f32 lbl_1_rodata_6C68;
extern const f64 lbl_1_rodata_6C70;
extern const f64 lbl_1_rodata_6C78;
extern const f32 lbl_1_rodata_6C80;
extern u8 fn_1_B7C00(void);
extern int fn_1_B7E98(int);
extern void fn_1_EC910(void);
extern void fn_1_F1D70(void);
extern s32 fn_1_F21B8(s32);
extern void fn_1_53B14(u8 *, f32, f32, f32, f32, f32);
#ifdef GHOST_C_PROLOGUE
#define fn_1_EB8F4_text(color, x, y, z, s, t, id) fn_1_53C9C(color, id, x, y, z, s, t)
#else
extern void fn_1_53C9C(u8 *, f32, f32, f32, f32, f32, const char *);
#define fn_1_EB8F4_text fn_1_53C9C
#endif
extern void fn_1_BFE20(s32, s32, f32, f32, f32, f32, f32);
extern u32 ghost_test_flag(s32);
extern void fn_1_A2D84(u32);
extern void fn_1_F1E30(s32);
extern void fn_1_F1ED0(s32);
extern int fn_1_4F734(FontDrawPacket *);
extern void fn_1_49410(void);
extern void fn_1_49614(void);
extern void fn_1_4955C(f32, f32);
extern void fn_1_4966C(f32, f32);
extern void fn_1_4954C(f32);
extern void fn_1_495B0(u32);
extern void fn_1_49590(f32);
extern void fn_1_12EF80(s16, s16 *, s16 *);
#include "font_color.h"
#ifdef __MWERKS__
#endif
extern void fn_1_496FC(f32, f32);
extern void fn_1_4AE0C(const char *, ...);
extern s32 fn_1_F2280(s32);
extern void *fn_1_7F49C(s16, s16, void *);
extern f32 lbl_8006D188(s16);
extern void ghost_reset(void);
extern void fn_1_ECE00(void);
extern void fn_1_ECF68(void);
extern void fn_1_ED540(void);
extern void fn_1_EE530(void);
extern void fn_1_EF0A0(void);
extern void fn_1_EF5E0(void);
extern void fn_1_EF768(void);
extern void fn_1_EF860(void);
extern void fn_1_EF924(void);
extern void fn_1_EF97C(void);
extern void fn_1_EFA1C(void);
extern void fn_1_EF0A8(void);
extern void fn_1_EF488(void);
extern void fn_1_EF4F8(void);
extern void fn_1_EFA8C(void);
extern void fn_1_F0168(void);
#ifdef __MWERKS__
extern u8 fn_1_EB8F4__lbl_1_data_3E358[12];
#else
#include "fzgx_interior.h"
FZGX_OWNER(lbl_1_data_3E358);
#define fn_1_EB8F4__lbl_1_data_3E358 (*(u8 (*)[12])(lbl_1_data_3E358__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
extern u8 fn_1_ECDFC__fzgx_offset_0[];
extern u8 fn_1_ECE00__fzgx_offset_0[];
extern u8 fn_1_ECE04__fzgx_offset_0[];
extern u8 fn_1_ECF68__fzgx_offset_0[];
extern u8 fn_1_ECF88__fzgx_offset_0[];
extern u8 fn_1_ED540__fzgx_offset_0[];
extern u8 fn_1_EE3F4__fzgx_offset_0[];
extern u8 fn_1_EE530__fzgx_offset_0[];
extern u8 fn_1_EEB44__fzgx_offset_0[];
extern u8 fn_1_EF0A0__fzgx_offset_0[];
extern u8 fn_1_EF0A4__fzgx_offset_0[];
extern u8 fn_1_EF0A8__fzgx_offset_0[];
extern u8 fn_1_EF484__fzgx_offset_0[];
extern u8 fn_1_EF488__fzgx_offset_0[];
extern u8 fn_1_EF4F4__fzgx_offset_0[];
extern u8 fn_1_EF4F8__fzgx_offset_0[];
extern u8 fn_1_EF5DC__fzgx_offset_0[];
extern u8 fn_1_EF5E0__fzgx_offset_0[];
extern u8 fn_1_EF764__fzgx_offset_0[];
extern u8 fn_1_EF768__fzgx_offset_0[];
extern u8 fn_1_EF85C__fzgx_offset_0[];
extern u8 fn_1_EF860__fzgx_offset_0[];
extern u8 fn_1_EF920__fzgx_offset_0[];
extern u8 fn_1_EF924__fzgx_offset_0[];
extern u8 fn_1_EF978__fzgx_offset_0[];
extern u8 fn_1_EF97C__fzgx_offset_0[];
extern u8 fn_1_EFA18__fzgx_offset_0[];
extern u8 fn_1_EFA1C__fzgx_offset_0[];
extern u8 fn_1_EFA4C__fzgx_offset_0[];
extern u8 fn_1_EFA88__fzgx_offset_0[];
extern u8 fn_1_EFA8C__fzgx_offset_0[];
extern u8 fn_1_F0164__fzgx_offset_0[];
extern u8 fn_1_F0168__fzgx_offset_0[];
extern u8 ghost_reset__fzgx_offset_0[];
extern u8 lbl_1_data_3E358__fzgx_offset_0[];
extern u8 lbl_1_data_3E364__fzgx_offset_0[];
extern u8 lbl_1_data_3E36C__fzgx_offset_0[];
extern u8 lbl_1_data_3E378__fzgx_offset_0[];
extern u8 lbl_1_data_3E380__fzgx_offset_0[];
extern u8 lbl_1_data_3E38C__fzgx_offset_0[];
extern u8 lbl_1_data_3E394__fzgx_offset_0[];
extern u8 lbl_1_data_3E39C__fzgx_offset_0[];
extern u8 lbl_1_data_3E3C0__fzgx_offset_0[];
extern u8 lbl_1_data_3E3CC__fzgx_offset_0[];
extern u8 lbl_1_data_3E3D8__fzgx_offset_0[];
extern u8 lbl_1_data_3E478__fzgx_offset_0[];
extern u8 lbl_1_data_3E48C__fzgx_offset_0[];
extern u8 lbl_1_data_3E490__fzgx_offset_0[];
extern u8 lbl_1_data_3E4BC__fzgx_offset_0[];
extern u8 lbl_1_data_3E4C8__fzgx_offset_0[];
extern u8 lbl_1_data_3E4F4__fzgx_offset_0[];
extern u8 lbl_1_data_3E504__fzgx_offset_0[];
#else
extern u8 fn_1_ECDFC__fzgx_offset_0[] __asm__("fn_1_ECDFC");
extern u8 fn_1_ECE00__fzgx_offset_0[] __asm__("fn_1_ECE00");
extern u8 fn_1_ECE04__fzgx_offset_0[] __asm__("fn_1_ECE04");
extern u8 fn_1_ECF68__fzgx_offset_0[] __asm__("fn_1_ECF68");
extern u8 fn_1_ECF88__fzgx_offset_0[] __asm__("fn_1_ECF88");
extern u8 fn_1_ED540__fzgx_offset_0[] __asm__("fn_1_ED540");
extern u8 fn_1_EE3F4__fzgx_offset_0[] __asm__("fn_1_EE3F4");
extern u8 fn_1_EE530__fzgx_offset_0[] __asm__("fn_1_EE530");
extern u8 fn_1_EEB44__fzgx_offset_0[] __asm__("fn_1_EEB44");
extern u8 fn_1_EF0A0__fzgx_offset_0[] __asm__("fn_1_EF0A0");
extern u8 fn_1_EF0A4__fzgx_offset_0[] __asm__("fn_1_EF0A4");
extern u8 fn_1_EF0A8__fzgx_offset_0[] __asm__("fn_1_EF0A8");
extern u8 fn_1_EF484__fzgx_offset_0[] __asm__("fn_1_EF484");
extern u8 fn_1_EF488__fzgx_offset_0[] __asm__("fn_1_EF488");
extern u8 fn_1_EF4F4__fzgx_offset_0[] __asm__("fn_1_EF4F4");
extern u8 fn_1_EF4F8__fzgx_offset_0[] __asm__("fn_1_EF4F8");
extern u8 fn_1_EF5DC__fzgx_offset_0[] __asm__("fn_1_EF5DC");
extern u8 fn_1_EF5E0__fzgx_offset_0[] __asm__("fn_1_EF5E0");
extern u8 fn_1_EF764__fzgx_offset_0[] __asm__("fn_1_EF764");
extern u8 fn_1_EF768__fzgx_offset_0[] __asm__("fn_1_EF768");
extern u8 fn_1_EF85C__fzgx_offset_0[] __asm__("fn_1_EF85C");
extern u8 fn_1_EF860__fzgx_offset_0[] __asm__("fn_1_EF860");
extern u8 fn_1_EF920__fzgx_offset_0[] __asm__("fn_1_EF920");
extern u8 fn_1_EF924__fzgx_offset_0[] __asm__("fn_1_EF924");
extern u8 fn_1_EF978__fzgx_offset_0[] __asm__("fn_1_EF978");
extern u8 fn_1_EF97C__fzgx_offset_0[] __asm__("fn_1_EF97C");
extern u8 fn_1_EFA18__fzgx_offset_0[] __asm__("fn_1_EFA18");
extern u8 fn_1_EFA1C__fzgx_offset_0[] __asm__("fn_1_EFA1C");
extern u8 fn_1_EFA4C__fzgx_offset_0[] __asm__("fn_1_EFA4C");
extern u8 fn_1_EFA88__fzgx_offset_0[] __asm__("fn_1_EFA88");
extern u8 fn_1_EFA8C__fzgx_offset_0[] __asm__("fn_1_EFA8C");
extern u8 fn_1_F0164__fzgx_offset_0[] __asm__("fn_1_F0164");
extern u8 fn_1_F0168__fzgx_offset_0[] __asm__("fn_1_F0168");
extern u8 ghost_reset__fzgx_offset_0[] __asm__("ghost_reset");
extern u8 lbl_1_data_3E358__fzgx_offset_0[] __asm__("lbl_1_data_3E358");
extern u8 lbl_1_data_3E364__fzgx_offset_0[] __asm__("lbl_1_data_3E364");
extern u8 lbl_1_data_3E36C__fzgx_offset_0[] __asm__("lbl_1_data_3E36C");
extern u8 lbl_1_data_3E378__fzgx_offset_0[] __asm__("lbl_1_data_3E378");
extern u8 lbl_1_data_3E380__fzgx_offset_0[] __asm__("lbl_1_data_3E380");
extern u8 lbl_1_data_3E38C__fzgx_offset_0[] __asm__("lbl_1_data_3E38C");
extern u8 lbl_1_data_3E394__fzgx_offset_0[] __asm__("lbl_1_data_3E394");
extern u8 lbl_1_data_3E39C__fzgx_offset_0[] __asm__("lbl_1_data_3E39C");
extern u8 lbl_1_data_3E3C0__fzgx_offset_0[] __asm__("lbl_1_data_3E3C0");
extern u8 lbl_1_data_3E3CC__fzgx_offset_0[] __asm__("lbl_1_data_3E3CC");
extern u8 lbl_1_data_3E3D8__fzgx_offset_0[] __asm__("lbl_1_data_3E3D8");
extern u8 lbl_1_data_3E478__fzgx_offset_0[] __asm__("lbl_1_data_3E478");
extern u8 lbl_1_data_3E48C__fzgx_offset_0[] __asm__("lbl_1_data_3E48C");
extern u8 lbl_1_data_3E490__fzgx_offset_0[] __asm__("lbl_1_data_3E490");
extern u8 lbl_1_data_3E4BC__fzgx_offset_0[] __asm__("lbl_1_data_3E4BC");
extern u8 lbl_1_data_3E4C8__fzgx_offset_0[] __asm__("lbl_1_data_3E4C8");
extern u8 lbl_1_data_3E4F4__fzgx_offset_0[] __asm__("lbl_1_data_3E4F4");
extern u8 lbl_1_data_3E504__fzgx_offset_0[] __asm__("lbl_1_data_3E504");
#endif
extern struct { u32 w_0[15]; void *p_3C[8]; u32 w_5C[9]; void *p_80[20]; } fzgx_pool_init_lbl_1_data_3E358__fzgx_offset_C;
extern union { void (*v[17])(void); u32 w[17]; } fzgx_pool_init_lbl_1_data_3E434;
extern char fn_1_EB8F4__fzgx_pool_lbl_1_data_3E478[20];
#ifdef __MWERKS__
extern u32 fn_1_EB8F4__lbl_1_data_3E48C[1];
#else
#include "fzgx_interior.h"
FZGX_OWNER(lbl_1_data_3E48C);
#define fn_1_EB8F4__lbl_1_data_3E48C (*(u32 (*)[1])(lbl_1_data_3E48C__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB8F4__lbl_1_data_3E490[5];
#else
#include "fzgx_interior.h"
FZGX_OWNER(lbl_1_data_3E490);
#define fn_1_EB8F4__lbl_1_data_3E490 (*(u32 (*)[5])(lbl_1_data_3E490__fzgx_owner + 0x0))
#endif
extern union { char *v[6]; u32 w[6]; } fzgx_pool_init_lbl_1_data_3E4A4;
#ifdef __MWERKS__
extern char fn_1_EB8F4__lbl_1_data_3E4BC[12];
#else
#include "fzgx_interior.h"
FZGX_OWNER(lbl_1_data_3E4BC);
#define fn_1_EB8F4__lbl_1_data_3E4BC (*(char (*)[12])(lbl_1_data_3E4BC__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB8F4__lbl_1_data_3E4C8[5];
#else
#include "fzgx_interior.h"
FZGX_OWNER(lbl_1_data_3E4C8);
#define fn_1_EB8F4__lbl_1_data_3E4C8 (*(u32 (*)[5])(lbl_1_data_3E4C8__fzgx_owner + 0x0))
#endif
extern union { char *v[6]; u32 w[6]; } fzgx_pool_init_lbl_1_data_3E4DC;
extern char fn_1_EB8F4__fzgx_pool_lbl_1_data_3E4F4[16];
extern char fn_1_EB8F4__fzgx_pool_lbl_1_data_3E504[16];
extern char *fn_1_EB8F4__fzgx_pool_init_lbl_1_data_3E514[6];
#ifdef __MWERKS__
extern u32 fn_1_EB8F4__lbl_1_data_3E52C;
#else
#include "fzgx_interior.h"
FZGX_OWNER(lbl_1_data_3E52C);
#define fn_1_EB8F4__lbl_1_data_3E52C (*(u32 *)(lbl_1_data_3E52C__fzgx_owner + 0x0))
#endif
extern union { u32 w[33]; u32 v[33]; } fzgx_pool_init_lbl_1_data_3E358__fzgx_offset_1D8;
#ifdef __MWERKS__
extern u32 fn_1_EB8F4__lbl_1_data_3E5B4[30];
#else
FZGX_OWNER(lbl_1_data_3E5B4);
#define fn_1_EB8F4__lbl_1_data_3E5B4 (*(u32 (*)[30])(lbl_1_data_3E5B4__fzgx_owner + 0x0))
#endif
extern union { u32 w[59]; u32 v[59]; } fzgx_pool_init_lbl_1_data_3E358__fzgx_offset_2D4;
extern union { char v[16]; u32 w[4]; } fzgx_pool_init_lbl_1_data_3E718; /* fzgx-allow: A1 retail data bytes and bindings */
extern union { char v[4]; u32 w[1]; } fzgx_pool_init_lbl_1_data_3E728; /* fzgx-allow: A1 retail data bytes and bindings */
typedef union {
    FontDrawPacket packet;
    f32 floats[22];
    u32 words[22];
    s16 shorts[44];
    PanelColor colors[22];
} DrawPacket;
typedef struct { f32 w[22]; } DrawTemplate;
#include "fzgx_layout.h"
#if FZGX_RETAIL_LAYOUT
#define DRAW_PACKET_FROM_TEMPLATE(p) (p) = *(DrawPacket *)lbl_1_rodata_26F8
#else
#define DRAW_PACKET_FROM_TEMPLATE(p) \
    (*(DrawTemplate *)&(p) = *(DrawTemplate *)lbl_1_rodata_26F8, (p).packet.pixels = 0, \
     (p).packet.secondary = 0, (p).packet.vertex_callback = 0, (p).packet.unk_54 = 0)
#endif
typedef struct {
    u8 car;
    u8 course;
    u8 rest[38];
} GhostRow;
extern Obj_1_bss_8B3A0 lbl_1_bss_8B3A0;
extern Obj_1_bss_9F8 lbl_1_bss_9F8[4];
#define PF(p,o) ((p).floats[(o)/4])
#define PW(p,o) ((p).words[(o)/4])
#define PH(p,o) ((p).shorts[(o)/2])
#define PC(p,o) ((p).colors[(o)/4])
#define PB(p,o) (*((u8 *)&(p)+(o)))
#ifdef __MWERKS__
extern u32 fn_1_EB8F4__fzgx_obj_lbl_1_bss_7B180[2];
extern u32 fn_1_EB8F4__fzgx_obj_lbl_1_bss_7B188[2];
#else
#include "fzgx_interior.h"
#define fn_1_EB8F4__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#define fn_1_EB8F4__fzgx_obj_lbl_1_bss_7B188 (*(u32 (*)[2])&GHOST_BSS.unk_8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB8F4__lbl_1_bss_7B190[2];
#else
#define fn_1_EB8F4__lbl_1_bss_7B190 (*(u32 (*)[2])&GHOST_BSS.unk_10)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB8F4__lbl_1_bss_7B198;
#else
#define fn_1_EB8F4__lbl_1_bss_7B198 (*(u32 *)&GHOST_BSS.unk_18)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB8F4__lbl_1_bss_7B19C[2];
#else
#define fn_1_EB8F4__lbl_1_bss_7B19C (*(uptr (*)[2])&GHOST_BSS.unk_1C)
#endif
#ifdef __MWERKS__
extern s32 fn_1_EB8F4__fzgx_obj_lbl_1_bss_7B1A4;
extern u32 fn_1_EB8F4__lbl_1_bss_7B1A4__fzgx_offset_4;
extern u8 fn_1_EB8F4__fzgx_obj_lbl_1_bss_7B1AC;
extern u8 fn_1_EB8F4__lbl_1_bss_7B1AC__fzgx_offset_1;
extern u16 fn_1_EB8F4__lbl_1_bss_7B1AC__fzgx_offset_2;
extern u32 fn_1_EB8F4__lbl_1_bss_7B1AC__fzgx_offset_4[1269];
extern u8 fn_1_EB8F4__fzgx_obj_lbl_1_bss_7C584;
extern u8 fn_1_EB8F4__lbl_1_bss_7C584__fzgx_offset_1;
extern u16 fn_1_EB8F4__lbl_1_bss_7C584__fzgx_offset_2;
extern u32 fn_1_EB8F4__lbl_1_bss_7C584__fzgx_offset_4[176];
#else
#include "fzgx_interior.h"
#define fn_1_EB8F4__fzgx_obj_lbl_1_bss_7B1A4 (*(s32 *)&GHOST_BSS.unk_24)
#define fn_1_EB8F4__lbl_1_bss_7B1A4__fzgx_offset_4 (*(u32 *)&GHOST_BSS.pad_28)
#define fn_1_EB8F4__fzgx_obj_lbl_1_bss_7B1AC (*(u8 *)&GHOST_BSS.arr_2C)
#define fn_1_EB8F4__lbl_1_bss_7B1AC__fzgx_offset_1 (*(u8 *)&GHOST_BSS.unk_2D)
#define fn_1_EB8F4__lbl_1_bss_7B1AC__fzgx_offset_2 (*(u16 *)&GHOST_BSS.unk_2E)
#define fn_1_EB8F4__lbl_1_bss_7B1AC__fzgx_offset_4 (*(u32 (*)[1269])&GHOST_BSS.arr_30)
#define fn_1_EB8F4__fzgx_obj_lbl_1_bss_7C584 (*(u8 *)&GHOST_BSS.unk_1404[0])
#define fn_1_EB8F4__lbl_1_bss_7C584__fzgx_offset_1 (*(u8 *)((u8 *)&GHOST_BSS.unk_1404 + 0x1))
#define fn_1_EB8F4__lbl_1_bss_7C584__fzgx_offset_2 (*(u16 *)((u8 *)&GHOST_BSS.unk_1404 + 0x2))
#define fn_1_EB8F4__lbl_1_bss_7C584__fzgx_offset_4 (*(uptr (*)[176])&GHOST_BSS.unk_1404[1])
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB8F4__lbl_1_bss_7C848[2];
#else
#define fn_1_EB8F4__lbl_1_bss_7C848 (*(u32 (*)[2])&GHOST_BSS.unk_16C8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB8F4__lbl_1_bss_7C850[3];
#else
#define fn_1_EB8F4__lbl_1_bss_7C850 (*(u32 (*)[3])&GHOST_BSS.unk_16D0)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB8F4__fzgx_obj_lbl_1_bss_7C85C[28];
extern u8 fn_1_EB8F4__lbl_1_bss_7C85C__fzgx_offset_70;
extern u8 fn_1_EB8F4__lbl_1_bss_7C85C__fzgx_offset_71;
extern u16 fn_1_EB8F4__lbl_1_bss_7C85C__fzgx_offset_72;
extern u32 fn_1_EB8F4__lbl_1_bss_7C8CE__fzgx_offset_2[17];
#else
#include "fzgx_interior.h"
#define fn_1_EB8F4__fzgx_obj_lbl_1_bss_7C85C (*(u32 (*)[28])&GHOST_BSS.unk_16DC)
#define fn_1_EB8F4__lbl_1_bss_7C85C__fzgx_offset_70 (*(u8 *)&GHOST_BSS.unk_174C)
#define fn_1_EB8F4__lbl_1_bss_7C85C__fzgx_offset_71 (*(u8 *)&GHOST_BSS.unk_174D)
#define fn_1_EB8F4__lbl_1_bss_7C85C__fzgx_offset_72 (*(u16 *)&GHOST_BSS.unk_174E)
#define fn_1_EB8F4__lbl_1_bss_7C8CE__fzgx_offset_2 (*(uptr (*)[17])&GHOST_BSS.unk_1750)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB8F4__lbl_1_bss_7C914[13];
#else
#define fn_1_EB8F4__lbl_1_bss_7C914 (*(uptr (*)[13])&GHOST_BSS.unk_1794[0])
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB8F4__lbl_1_bss_7C948;
#else
#define fn_1_EB8F4__lbl_1_bss_7C948 (*(u32 *)&GHOST_BSS.unk_17C8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB8F4__lbl_1_bss_7C94C[67];
#else
#define fn_1_EB8F4__lbl_1_bss_7C94C (*(u32 (*)[67])&GHOST_BSS.unk_17CC)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB8F4__lbl_1_bss_7CA58[2020];
#else
#define fn_1_EB8F4__lbl_1_bss_7CA58 (*(u32 (*)[2020])&GHOST_BSS.arr_18D8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EB8F4__lbl_1_bss_7E9E8__fzgx_offset_0[4];
extern s32 fn_1_EB8F4__lbl_1_bss_7E9E8__fzgx_offset_10;
extern s32 fn_1_EB8F4__lbl_1_bss_7E9E8__fzgx_offset_14;
#else
#include "fzgx_interior.h"
#define fn_1_EB8F4__lbl_1_bss_7E9E8__fzgx_offset_0 (*(u32 (*)[4])&GHOST_BSS.arr_3868)
#define fn_1_EB8F4__lbl_1_bss_7E9E8__fzgx_offset_10 (*(s32 *)&GHOST_BSS.unk_3878)
#define fn_1_EB8F4__lbl_1_bss_7E9E8__fzgx_offset_14 (*(s32 *)&GHOST_BSS.unk_387C)
#endif
#ifdef __MWERKS__
extern u8 fn_1_EB8F4__lbl_1_bss_7EA00;
#else
#define fn_1_EB8F4__lbl_1_bss_7EA00 (*(u8 *)&GHOST_BSS.unk_3880)
#endif
#ifdef __MWERKS__
extern u8 fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_1;
extern u16 fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_2;
extern s32 fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_4;
extern s32 fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_8;
extern u8 fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_C;
extern u8 fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_D;
extern u16 fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_E;
extern s32 fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_10;
extern u32 fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_14[9];
#else
#include "fzgx_interior.h"
#define fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_1 (*(u8 *)&GHOST_BSS.pad_3881)
#define fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_2 (*(u16 *)((u8 *)&GHOST_BSS.pad_3881 + 0x1))
#define fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_4 (*(s32 *)&GHOST_BSS.unk_3884)
#define fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_8 (*(s32 *)&GHOST_BSS.unk_3888)
#define fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_C (*(u8 *)&GHOST_BSS.unk_388C)
#define fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_D (*(u8 *)&GHOST_BSS.pad_388D)
#define fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_E (*(u16 *)((u8 *)&GHOST_BSS.pad_388D + 0x1))
#define fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_10 (*(s32 *)&GHOST_BSS.unk_3890)
#define fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_14 (*(u32 (*)[9])&GHOST_BSS.unk_3894)
#endif
#pragma section code_type ".fzgxpool"
void fn_1_EB8F4_fzgx_bss_layout(void);
#pragma section code_type ".text"
typedef struct {
    u32 unk_0;
    u32 unk_4;
} fn_1_EB8F4_Bss7B180;
#undef PANEL_COLOR
#undef PF
#undef PW
#undef PH
#undef PC
#undef PB
#undef lbl_1_bss_7B180
u32 fn_1_EC900(void);
typedef struct {
    u8 kind;          /* 0x00 */
    u8 pad_1[0x3];
    u8 b4;            /* 0x04 */
    u8 b5;            /* 0x05 */
    u8 b6;            /* 0x06 */
    u8 b7;            /* 0x07 */
    u32 w8[4];        /* 0x08 */
    u16 count;        /* 0x18 */
    u16 pad_1A;
    u32 w1C[3];       /* 0x1C */
} fn_1_EC910_GhostRecord; /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
extern u32 fn_1_EC910__fzgx_obj_lbl_1_bss_7B180[2];
extern u32 fn_1_EC910__lbl_1_bss_7B188__fzgx_offset_0[2];
extern u32 fn_1_EC910__lbl_1_bss_7B190__fzgx_offset_0[2];
extern u32 fn_1_EC910__lbl_1_bss_7B198__fzgx_offset_0[1];
#else
#define fn_1_EC910__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#define fn_1_EC910__lbl_1_bss_7B188__fzgx_offset_0 (*(u32 (*)[2])&GHOST_BSS.unk_8)
#define fn_1_EC910__lbl_1_bss_7B190__fzgx_offset_0 (*(u32 (*)[2])&GHOST_BSS.unk_10)
#define fn_1_EC910__lbl_1_bss_7B198__fzgx_offset_0 (*(u32 (*)[1])&GHOST_BSS.unk_18)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EC910__lbl_1_bss_7B19C__fzgx_offset_0[2];
#else
#define fn_1_EC910__lbl_1_bss_7B19C__fzgx_offset_0 (*(uptr (*)[2])&GHOST_BSS.unk_1C)
#endif
#ifdef __MWERKS__
extern s32 fn_1_EC910__lbl_1_bss_7B1A4__fzgx_offset_0; /* load pending */
extern u32 fn_1_EC910__lbl_1_bss_7B1A4__fzgx_offset_4;
extern fn_1_EC910_GhostRecord fn_1_EC910__lbl_1_bss_7B1AC__fzgx_offset_0[127]; /* ghost headers */
#else
#define fn_1_EC910__lbl_1_bss_7B1A4__fzgx_offset_0 (*(s32 *)&GHOST_BSS.unk_24)
#define fn_1_EC910__lbl_1_bss_7B1A4__fzgx_offset_4 (*(u32 *)&GHOST_BSS.pad_28)
#define fn_1_EC910__lbl_1_bss_7B1AC__fzgx_offset_0 (*(fn_1_EC910_GhostRecord (*)[127])&GHOST_BSS.arr_2C)
#endif
#ifdef __MWERKS__
extern void *fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_0[127]; /* ghost data buffers */
#else
#define fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_0 (GHOST_BSS.unk_1404)
#endif
#ifdef __MWERKS__
extern void *fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_1FC[5];
#else
#define fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_1FC (*(void * (*)[5])&GHOST_BSS.unk_1600[0])
#endif
#ifdef __MWERKS__
extern void *fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_210[5];
#else
#define fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_210 (*(void * (*)[5])&GHOST_BSS.unk_1614[0])
#endif
#ifdef __MWERKS__
extern void *fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_224[5];
#else
#define fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_224 (*(void * (*)[5])&GHOST_BSS.unk_1628[0])
#endif
#ifdef __MWERKS__
extern void *fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_238[5];
#else
#define fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_238 (*(void * (*)[5])&GHOST_BSS.unk_163C[0])
#endif
#ifdef __MWERKS__
extern void *fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_24C[5];
#else
#define fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_24C (*(void * (*)[5])&GHOST_BSS.unk_1650[0])
#endif
#ifdef __MWERKS__
extern void *fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_260[5];
#else
#define fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_260 (*(void * (*)[5])&GHOST_BSS.unk_1664[0])
#endif
#ifdef __MWERKS__
extern void *fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_274[5];
#else
#define fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_274 (*(void * (*)[5])&GHOST_BSS.unk_1678[0])
#endif
#ifdef __MWERKS__
extern void *fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_288[5];
#else
#define fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_288 (*(void * (*)[5])&GHOST_BSS.unk_168C[0])
#endif
#ifdef __MWERKS__
extern void *fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_29C[5];
#else
#define fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_29C (*(void * (*)[5])&GHOST_BSS.unk_16A0[0])
#endif
#ifdef __MWERKS__
extern u32 fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_2B0[5];
extern u32 fn_1_EC910__lbl_1_bss_7C848__fzgx_offset_0[1];
extern u8 fn_1_EC910__lbl_1_bss_7C848__fzgx_offset_4;
extern u8 fn_1_EC910__lbl_1_bss_7C848__fzgx_offset_5;
extern u16 fn_1_EC910__lbl_1_bss_7C848__fzgx_offset_6;
extern u32 fn_1_EC910__lbl_1_bss_7C850__fzgx_offset_0[3];
extern u32 fn_1_EC910__lbl_1_bss_7C85C__fzgx_offset_0[28];
extern u8 fn_1_EC910__lbl_1_bss_7C85C__fzgx_offset_70;
extern u8 fn_1_EC910__lbl_1_bss_7C8CD__fzgx_offset_0;
extern u8 fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_0; /* loaded ghost count */
extern u8 fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_1;
extern u32 fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_2;
extern u8 fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_6;
extern u8 fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_7;
extern u16 fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_8;
extern u32 fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_A[15];
#else
#define fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_2B0 (*(uptr (*)[5])&GHOST_BSS.unk_16B4)
#define fn_1_EC910__lbl_1_bss_7C848__fzgx_offset_0 (*(u32 (*)[1])&GHOST_BSS.unk_16C8)
#define fn_1_EC910__lbl_1_bss_7C848__fzgx_offset_4 (*(u8 *)&GHOST_BSS.unk_16CC)
#define fn_1_EC910__lbl_1_bss_7C848__fzgx_offset_5 (*(u8 *)&GHOST_BSS.pad_16CD)
#define fn_1_EC910__lbl_1_bss_7C848__fzgx_offset_6 (*(u16 *)((u8 *)&GHOST_BSS.pad_16CD + 0x1))
#define fn_1_EC910__lbl_1_bss_7C850__fzgx_offset_0 (*(u32 (*)[3])&GHOST_BSS.unk_16D0)
#define fn_1_EC910__lbl_1_bss_7C85C__fzgx_offset_0 (*(u32 (*)[28])&GHOST_BSS.unk_16DC)
#define fn_1_EC910__lbl_1_bss_7C85C__fzgx_offset_70 (*(u8 *)&GHOST_BSS.unk_174C)
#define fn_1_EC910__lbl_1_bss_7C8CD__fzgx_offset_0 (*(u8 *)&GHOST_BSS.unk_174D)
#define fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_0 (*(u8 *)&GHOST_BSS.unk_174E)
#define fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_1 (*(u8 *)&GHOST_BSS.pad_174F)
#define fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_2 (*(uptr *)&GHOST_BSS.unk_1750)
#define fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_6 (*(u8 *)&GHOST_BSS.unk_1754)
#define fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_7 (*(u8 *)&GHOST_BSS.pad_1755)
#define fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_8 (*(u16 *)((u8 *)&GHOST_BSS.pad_1755 + 0x1))
#define fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_A (*(u32 (*)[15])&GHOST_BSS.unk_1758)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EC910__lbl_1_bss_7C914__fzgx_offset_0[13];
#else
#define fn_1_EC910__lbl_1_bss_7C914__fzgx_offset_0 (*(uptr (*)[13])&GHOST_BSS.unk_1794[0])
#endif
#ifdef __MWERKS__
extern u32 fn_1_EC910__lbl_1_bss_7C948__fzgx_offset_0[1];
extern u32 fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_0[1];
#else
#define fn_1_EC910__lbl_1_bss_7C948__fzgx_offset_0 (*(u32 (*)[1])&GHOST_BSS.unk_17C8)
#define fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_0 (*(u32 (*)[1])&GHOST_BSS.unk_17CC)
#endif
#ifdef __MWERKS__
extern struct { s16 value[5]; } fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_4;
#else
#define fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_4 (*(struct { s16 value[5]; } *)&GHOST_BSS.unk_17D0)
#endif
#ifdef __MWERKS__
extern u16 fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_E;
#else
#define fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_E (*(u16 *)&GHOST_BSS.pad_17DA)
#endif
#ifdef __MWERKS__
extern struct { u32 value[5]; } fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_10;
extern struct { u8 value[5][3]; } fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_24;
#else
#define fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_10 (*(struct { u32 value[5]; } *)&GHOST_BSS.unk_17DC)
#define fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_24 (*(struct { u8 value[5][3]; } *)&GHOST_BSS.unk_17F0)
#endif
#include "fzgx_endian.h"
extern u32 fn_1_EC910__fzgx_pool_table_0[55];
extern u32 fn_1_EC910__fzgx_pool_funcs_DC[17];
extern u32 fn_1_EC910__fzgx_pool_table_120[5];
extern u32 fn_1_EC910__fzgx_pool_table_134[1];
extern u32 fn_1_EC910__fzgx_pool_table_138[5];
extern u32 fn_1_EC910__fzgx_pool_ptrs_14C[6];
extern u32 fn_1_EC910__fzgx_pool_table_164[3];
extern u32 fn_1_EC910__fzgx_pool_table_170[5];
extern u32 fn_1_EC910__fzgx_pool_ptrs_184[6];
extern u32 fn_1_EC910__fzgx_pool_table_19C[78];
extern char fn_1_EC910__fzgx_pool_str_2D4[8];
extern char fn_1_EC910__fzgx_pool_str_2DC[12];
extern char fn_1_EC910__fzgx_pool_str_2E8[12];
extern char fn_1_EC910__fzgx_pool_str_2F4[16];
extern char fn_1_EC910__fzgx_pool_str_304[24];
extern char fn_1_EC910__fzgx_pool_str_31C[28];
extern char fn_1_EC910__fzgx_pool_str_338[16];
extern char fn_1_EC910__fzgx_pool_str_348[12];
extern char fn_1_EC910__fzgx_pool_str_354[16];
extern char fn_1_EC910__fzgx_pool_str_364[16];
extern char fn_1_EC910__fzgx_pool_str_374[4];
extern char fn_1_EC910__fzgx_pool_str_378[20];
extern char fn_1_EC910__fzgx_pool_str_38C[20];
extern char fn_1_EC910__fzgx_pool_str_3A0[12];
extern char fn_1_EC910__fzgx_pool_str_3AC[20];
extern char fn_1_EC910__fzgx_pool_str_3C0[16];
extern char fn_1_EC910__fzgx_pool_str_3D0[4];
extern char fn_1_EC910__fzgx_pool_str_3D4[16];
#pragma section code_type ".fzgxpool"
void fn_1_EC910_fzgx_bss_layout(void);
#pragma section code_type ".text"
#define ghostFile    fn_1_EC910__fzgx_pool_str_2D4
#define ghostPending fn_1_EC910__lbl_1_bss_7B1A4__fzgx_offset_0
#define ghostRecords fn_1_EC910__lbl_1_bss_7B1AC__fzgx_offset_0
#define ghostData    fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_0
#define ghostId      fn_1_EC910__lbl_1_bss_7C848__fzgx_offset_4
#define ghostCount   fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_0
#define ghostLoaded  fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_6
#define ghostKinds   fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_4.value
#define ghostVals    fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_10.value
#define ghostAttrs   fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_24.value
#define FREE_BUF(arr, line)                                         \
    if (arr[i] != NULL) {                                           \
        fn_1_46B4(lbl_801A6410[0], (void *)arr[i], ghostFile, line);          \
        arr[i] = NULL;                                              \
    }
void fn_1_EC910(void);
#undef ghostFile
#undef ghostPending
#undef ghostRecords
#undef ghostData
#undef ghostId
#undef ghostCount
#undef ghostLoaded
#undef ghostKinds
#undef ghostVals
#undef ghostAttrs
#undef FREE_BUF
void fn_1_ECDFC(void);
void fn_1_ECE00(void);
#ifdef __MWERKS__
extern u32 fn_1_ECE04__fzgx_obj_lbl_1_bss_7B180;
extern u32 fn_1_ECE04__lbl_1_bss_7B180__fzgx_offset_4;
extern u32 fn_1_ECE04__fzgx_obj_lbl_1_bss_7B188;
extern u32 fn_1_ECE04__lbl_1_bss_7B188__fzgx_offset_4;
#else
#define fn_1_ECE04__fzgx_obj_lbl_1_bss_7B180 (*(u32 *)&GHOST_BSS.unk_0)
#define fn_1_ECE04__lbl_1_bss_7B180__fzgx_offset_4 (*(u32 *)&GHOST_BSS.unk_4)
#define fn_1_ECE04__fzgx_obj_lbl_1_bss_7B188 (*(u32 *)&GHOST_BSS.unk_8)
#define fn_1_ECE04__lbl_1_bss_7B188__fzgx_offset_4 (*(u32 *)&GHOST_BSS.unk_C)
#endif
#ifdef __MWERKS__
extern u32 fn_1_ECE04__lbl_1_bss_7B190;
#else
#define fn_1_ECE04__lbl_1_bss_7B190 (*(u32 *)&GHOST_BSS.unk_10)
#endif
#ifdef __MWERKS__
extern u32 fn_1_ECE04__lbl_1_bss_7B190__fzgx_offset_4;
#else
#define fn_1_ECE04__lbl_1_bss_7B190__fzgx_offset_4 (*(u32 *)&GHOST_BSS.unk_14)
#endif
#ifdef __MWERKS__
extern s32 fn_1_ECE04__lbl_1_bss_7B198;
#else
#define fn_1_ECE04__lbl_1_bss_7B198 (*(s32 *)&GHOST_BSS.unk_18)
#endif
#ifdef __MWERKS__
extern u32 fn_1_ECE04__lbl_1_bss_7B19C[2];
#else
#define fn_1_ECE04__lbl_1_bss_7B19C (*(uptr (*)[2])&GHOST_BSS.unk_1C)
#endif
#ifdef __MWERKS__
extern u32 fn_1_ECE04__fzgx_obj_lbl_1_bss_7B1A4[2];
extern u32 fn_1_ECE04__fzgx_obj_lbl_1_bss_7B1AC[1270];
extern u32 fn_1_ECE04__fzgx_obj_lbl_1_bss_7C584[177];
#else
#define fn_1_ECE04__fzgx_obj_lbl_1_bss_7B1A4 (*(u32 (*)[2])&GHOST_BSS.unk_24)
#define fn_1_ECE04__fzgx_obj_lbl_1_bss_7B1AC (*(u32 (*)[1270])&GHOST_BSS.arr_2C)
#define fn_1_ECE04__fzgx_obj_lbl_1_bss_7C584 (*(uptr (*)[177])&GHOST_BSS.unk_1404[0])
#endif
#ifdef __MWERKS__
extern u32 fn_1_ECE04__lbl_1_bss_7C848[2];
#else
#define fn_1_ECE04__lbl_1_bss_7C848 (*(u32 (*)[2])&GHOST_BSS.unk_16C8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_ECE04__lbl_1_bss_7C850[3];
#else
#define fn_1_ECE04__lbl_1_bss_7C850 (*(u32 (*)[3])&GHOST_BSS.unk_16D0)
#endif
#ifdef __MWERKS__
extern u32 fn_1_ECE04__fzgx_obj_lbl_1_bss_7C85C[2];
extern u32 fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_8;
extern u32 fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_C;
extern u32 fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_10[24];
extern u8 fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_70;
extern u8 fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_71;
extern u8 fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_72;
extern u8 fn_1_ECE04__lbl_1_bss_7C8CE__fzgx_offset_1;
extern u32 fn_1_ECE04__lbl_1_bss_7C8CE__fzgx_offset_2[17];
#else
#define fn_1_ECE04__fzgx_obj_lbl_1_bss_7C85C (*(u32 (*)[2])&GHOST_BSS.unk_16DC)
#define fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_8 (*(uptr *)&GHOST_BSS.unk_16E4)
#define fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_C (*(uptr *)&GHOST_BSS.unk_16E8)
#define fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_10 (*(uptr (*)[24])&GHOST_BSS.unk_16EC[0])
#define fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_70 (*(u8 *)&GHOST_BSS.unk_174C)
#define fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_71 (*(u8 *)&GHOST_BSS.unk_174D)
#define fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_72 (*(u8 *)&GHOST_BSS.unk_174E)
#define fn_1_ECE04__lbl_1_bss_7C8CE__fzgx_offset_1 (*(u8 *)&GHOST_BSS.pad_174F)
#define fn_1_ECE04__lbl_1_bss_7C8CE__fzgx_offset_2 (*(uptr (*)[17])&GHOST_BSS.unk_1750)
#endif
#ifdef __MWERKS__
extern void *fn_1_ECE04__lbl_1_bss_7C914[5];
#else
#define fn_1_ECE04__lbl_1_bss_7C914 (*(void * (*)[5])&GHOST_BSS.unk_1794[0])
#endif
#ifdef __MWERKS__
extern u8 fn_1_ECE04__lbl_1_bss_7C914__fzgx_offset_14;
#else
#define fn_1_ECE04__lbl_1_bss_7C914__fzgx_offset_14 (*(u8 *)&GHOST_BSS.unk_17A8[0])
#endif
#ifdef __MWERKS__
extern u8 fn_1_ECE04__lbl_1_bss_7C914__fzgx_offset_15;
#else
#define fn_1_ECE04__lbl_1_bss_7C914__fzgx_offset_15 (*(u8 *)((u8 *)&GHOST_BSS.unk_17A8 + 0x1))
#endif
#ifdef __MWERKS__
extern u16 fn_1_ECE04__lbl_1_bss_7C914__fzgx_offset_16;
#else
#define fn_1_ECE04__lbl_1_bss_7C914__fzgx_offset_16 (*(u16 *)((u8 *)&GHOST_BSS.unk_17A8 + 0x2))
#endif
#ifdef __MWERKS__
extern u32 fn_1_ECE04__lbl_1_bss_7C914__fzgx_offset_18[7];
#else
#define fn_1_ECE04__lbl_1_bss_7C914__fzgx_offset_18 (*(uptr (*)[7])&GHOST_BSS.unk_17A8[1])
#endif
#ifdef __MWERKS__
extern u32 fn_1_ECE04__lbl_1_bss_7C948;
#else
#define fn_1_ECE04__lbl_1_bss_7C948 (*(u32 *)&GHOST_BSS.unk_17C8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_ECE04__lbl_1_bss_7C94C[4];
#else
#define fn_1_ECE04__lbl_1_bss_7C94C (*(u32 (*)[4])&GHOST_BSS.unk_17CC)
#endif
#ifdef __MWERKS__
extern s32 fn_1_ECE04__lbl_1_bss_7C94C__fzgx_offset_10[8];
extern u32 fn_1_ECE04__lbl_1_bss_7C94C__fzgx_offset_30[9];
extern u32 fn_1_ECE04__lbl_1_bss_7C94C__fzgx_offset_54;
extern u32 fn_1_ECE04__lbl_1_bss_7C94C__fzgx_offset_58[45];
#else
#define fn_1_ECE04__lbl_1_bss_7C94C__fzgx_offset_10 (*(s32 (*)[8])&GHOST_BSS.unk_17DC)
#define fn_1_ECE04__lbl_1_bss_7C94C__fzgx_offset_30 (*(u32 (*)[9])&GHOST_BSS.unk_17FC)
#define fn_1_ECE04__lbl_1_bss_7C94C__fzgx_offset_54 (*(u32 *)&GHOST_BSS.unk_1820)
#define fn_1_ECE04__lbl_1_bss_7C94C__fzgx_offset_58 (*(u32 (*)[45])&GHOST_BSS.unk_1824)
#endif
#ifdef __MWERKS__
extern u32 fn_1_ECE04__lbl_1_bss_7CA58[60];
#else
#define fn_1_ECE04__lbl_1_bss_7CA58 (*(u32 (*)[60])&GHOST_BSS.arr_18D8)
#endif
#ifdef __MWERKS__
extern u8 fn_1_ECE04__lbl_1_bss_7CA58__fzgx_offset_F0[0x620];
extern u32 fn_1_ECE04__lbl_1_bss_7CA58__fzgx_offset_710[1568];
extern u32 fn_1_ECE04__fzgx_obj_lbl_1_bss_7E9E8[6];
#else
#define fn_1_ECE04__lbl_1_bss_7CA58__fzgx_offset_F0 (*(u8 (*)[1568])&GHOST_BSS.arr_19C8)
#define fn_1_ECE04__lbl_1_bss_7CA58__fzgx_offset_710 (*(u32 (*)[1568])&GHOST_BSS.unk_1FE8)
#define fn_1_ECE04__fzgx_obj_lbl_1_bss_7E9E8 (*(u32 (*)[6])&GHOST_BSS.arr_3868)
#endif
#ifdef __MWERKS__
extern u32 fn_1_ECE04__lbl_1_bss_7EA00[5];
#else
#define fn_1_ECE04__lbl_1_bss_7EA00 (*(u32 (*)[5])&GHOST_BSS.unk_3880)
#endif
#ifdef __MWERKS__
extern u32 fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_14;
#else
#define fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_14 (*(u32 *)&GHOST_BSS.unk_3894)
#endif
#ifdef __MWERKS__
extern void *fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_18;
#else
#define fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_18 (*(void * *)&GHOST_BSS.unk_3898)
#endif
#ifdef __MWERKS__
extern f32 fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_1C;
extern f32 fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_20;
extern u8 fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_24;
extern u8 fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_25;
extern u8 fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_26;
extern u8 fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_27;
extern u32 fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_28;
extern u32 fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_2C;
extern u32 fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_30;
extern u32 fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_34;
#else
#define fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_1C (*(f32 *)&GHOST_BSS.unk_389C)
#define fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_20 (*(f32 *)&GHOST_BSS.unk_38A0)
#define fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_24 (*(u8 *)&GHOST_BSS.unk_38A4)
#define fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_25 (*(u8 *)&GHOST_BSS.unk_38A5)
#define fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_26 (*(u8 *)&GHOST_BSS.unk_38A6)
#define fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_27 (*(u8 *)&GHOST_BSS.pad_38A7)
#define fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_28 (*(u32 *)&GHOST_BSS.unk_38A8)
#define fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_2C (*(uptr *)&GHOST_BSS.unk_38AC)
#define fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_30 (*(uptr *)&GHOST_BSS.unk_38B0)
#define fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_34 (*(u32 *)&GHOST_BSS.unk_38B4)
#endif
#ifdef __MWERKS__
extern u32 fn_1_ECE04__lbl_1_bss_7EA38;
#else
#define fn_1_ECE04__lbl_1_bss_7EA38 (*(u32 *)&GHOST_BSS.unk_38B8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_ECE04__lbl_1_bss_7EA38__fzgx_offset_4[158];
#else
#define fn_1_ECE04__lbl_1_bss_7EA38__fzgx_offset_4 (*(u32 (*)[158])&GHOST_BSS.unk_38BC)
#endif
#pragma section code_type ".fzgxpool"
void fn_1_ECE04_fzgx_bss_layout(void);
#pragma section code_type ".text"
void fn_1_ECE04(void);
void fn_1_ECF68(void);
void fn_1_ECF88(void);
#include "types.h"
#include "game/main_rel/car_types.h"
#include "psvec.h"
#include "fzgx_ppcfp_expr.h"
#ifndef GHOST_C_PROLOGUE
typedef struct { f32 x, y, z; } GVec;
typedef struct { u8 r, g, b, a; } GColor;
#endif
typedef struct { f32 m[3][4]; } GMtx;
typedef Car GCar;
typedef struct { u8 data[0x620]; } GObj;
#ifdef __MWERKS__
extern u32 fn_1_ED540__lbl_1_bss_7B180[2];
#else
#define fn_1_ED540__lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#endif
#ifdef __MWERKS__
extern s32 ghostActive;
#else
#define ghostActive (*(s32 *)&GHOST_BSS.unk_8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_ED540__lbl_1_bss_7B188__fzgx_offset_4;
#else
#include "fzgx_interior.h"
#define fn_1_ED540__lbl_1_bss_7B188__fzgx_offset_4 (*(u32 *)&GHOST_BSS.unk_C)
#endif
#ifdef __MWERKS__
extern u32 fn_1_ED540__lbl_1_bss_7B190[2];
#else
#define fn_1_ED540__lbl_1_bss_7B190 (*(u32 (*)[2])&GHOST_BSS.unk_10)
#endif
#ifdef __MWERKS__
extern u32 fn_1_ED540__lbl_1_bss_7B198;
#else
#define fn_1_ED540__lbl_1_bss_7B198 (*(u32 *)&GHOST_BSS.unk_18)
#endif
#ifdef __MWERKS__
extern u32 fn_1_ED540__lbl_1_bss_7B19C;
#else
#define fn_1_ED540__lbl_1_bss_7B19C (*(uptr *)&GHOST_BSS.unk_1C)
#endif
#ifdef __MWERKS__
extern s32 ghostLastFlag;
#else
#define ghostLastFlag (*(s32 *)&GHOST_BSS.unk_20)
#endif
#ifdef __MWERKS__
extern u32 fn_1_ED540__lbl_1_bss_7B1A4[2];
#else
#define fn_1_ED540__lbl_1_bss_7B1A4 (*(u32 (*)[2])&GHOST_BSS.unk_24)
#endif
#ifdef __MWERKS__
extern u8 fn_1_ED540__lbl_1_bss_7B1AC[0x13D8];
#else
#define fn_1_ED540__lbl_1_bss_7B1AC (*(u8 (*)[0x13D8])&GHOST_BSS.arr_2C)
#endif
#ifdef __MWERKS__
extern u8 fn_1_ED540__lbl_1_bss_7C584[0x1FC];
#else
#define fn_1_ED540__lbl_1_bss_7C584 (*(u8 (*)[0x1FC])&GHOST_BSS.unk_1404[0])
#endif
#ifdef __MWERKS__
extern f32 * ghostKeyTable[5];
#else
#define ghostKeyTable (GHOST_BSS.unk_1600)
#endif
#ifdef __MWERKS__
extern u32 fn_1_ED540__lbl_1_bss_7C584__fzgx_offset_210[45];
#else
#include "fzgx_interior.h"
#define fn_1_ED540__lbl_1_bss_7C584__fzgx_offset_210 (*(uptr (*)[45])&GHOST_BSS.unk_1614[0])
#endif
#ifdef __MWERKS__
extern s32 ghostMode;
#else
#define ghostMode (*(s32 *)&GHOST_BSS.unk_16C8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_ED540__lbl_1_bss_7C848__fzgx_offset_4;
#else
#include "fzgx_interior.h"
#define fn_1_ED540__lbl_1_bss_7C848__fzgx_offset_4 (*(u32 *)&GHOST_BSS.unk_16CC)
#endif
#ifdef __MWERKS__
extern u32 fn_1_ED540__lbl_1_bss_7C850;
#else
#define fn_1_ED540__lbl_1_bss_7C850 (*(u32 *)&GHOST_BSS.unk_16D0)
#endif
#ifdef __MWERKS__
extern s32 ghostBonus;
#else
#define ghostBonus (*(s32 *)&GHOST_BSS.unk_16D4)
#endif
#ifdef __MWERKS__
extern u32 fn_1_ED540__lbl_1_bss_7C850__fzgx_offset_8;
#else
#include "fzgx_interior.h"
#define fn_1_ED540__lbl_1_bss_7C850__fzgx_offset_8 (*(u32 *)&GHOST_BSS.unk_16D8)
#endif
#ifdef __MWERKS__
extern u8 fn_1_ED540__lbl_1_bss_7C85C[0x71];
#else
#define fn_1_ED540__lbl_1_bss_7C85C (*(u8 (*)[0x71])&GHOST_BSS.unk_16DC)
#endif
#ifdef __MWERKS__
extern u8 fn_1_ED540__lbl_1_bss_7C85C__fzgx_offset_71;
#else
#include "fzgx_interior.h"
#define fn_1_ED540__lbl_1_bss_7C85C__fzgx_offset_71 (*(u8 *)&GHOST_BSS.unk_174D)
#endif
#ifdef __MWERKS__
extern u8 ghostCount;
#else
#define ghostCount (*(u8 *)&GHOST_BSS.unk_174E)
#endif
#ifdef __MWERKS__
extern u8 fn_1_ED540__lbl_1_bss_7C8CE__fzgx_offset_1;
extern u32 fn_1_ED540__lbl_1_bss_7C8CE__fzgx_offset_2[2];
#else
#include "fzgx_interior.h"
#define fn_1_ED540__lbl_1_bss_7C8CE__fzgx_offset_1 (*(u8 *)&GHOST_BSS.pad_174F)
#define fn_1_ED540__lbl_1_bss_7C8CE__fzgx_offset_2 (*(uptr (*)[2])&GHOST_BSS.unk_1750)
#endif
#ifdef __MWERKS__
extern GVec ghostPos[5];
#else
#define ghostPos (*(GVec (*)[5])&GHOST_BSS.unk_1758)
#endif
#ifdef __MWERKS__
extern GCar * ghostCar[5];
#else
#define ghostCar (*(GCar * (*)[5])&GHOST_BSS.unk_1794[0])
#endif
#ifdef __MWERKS__
extern void * ghostAlt[5];
#else
#define ghostAlt (*(void * (*)[5])&GHOST_BSS.unk_17A8[0])
#endif
#ifdef __MWERKS__
extern s32 ghostTime;
#else
#define ghostTime (*(s32 *)&GHOST_BSS.unk_17BC)
#endif
#ifdef __MWERKS__
extern u32 fn_1_ED540__lbl_1_bss_7C914__fzgx_offset_2C[2];
#else
#define fn_1_ED540__lbl_1_bss_7C914__fzgx_offset_2C (*(u32 (*)[2])&GHOST_BSS.unk_17C0)
#endif
#ifdef __MWERKS__
extern s32 ghostShowTime;
#else
#define ghostShowTime (*(s32 *)&GHOST_BSS.unk_17C8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_ED540__lbl_1_bss_7C94C[13];
#else
#define fn_1_ED540__lbl_1_bss_7C94C (*(u32 (*)[13])&GHOST_BSS.unk_17CC)
#endif
#ifdef __MWERKS__
extern u16 ghostFrame[5];
#else
#define ghostFrame (*(u16 (*)[5])&GHOST_BSS.unk_1800)
#endif
#ifdef __MWERKS__
extern u16 fn_1_ED540__lbl_1_bss_7C94C__fzgx_offset_3E;
extern u32 fn_1_ED540__lbl_1_bss_7C94C__fzgx_offset_40[6];
#else
#include "fzgx_interior.h"
#define fn_1_ED540__lbl_1_bss_7C94C__fzgx_offset_3E (*(u16 *)((u8 *)&GHOST_BSS.arr_1802 + 0x8))
#define fn_1_ED540__lbl_1_bss_7C94C__fzgx_offset_40 (*(u32 (*)[6])&GHOST_BSS.arr_180C)
#endif
#ifdef __MWERKS__
extern u32 ghostKeyCount[5];
#else
#define ghostKeyCount (*(u32 (*)[5])&GHOST_BSS.unk_1824)
#endif
#ifdef __MWERKS__
extern u32 fn_1_ED540__lbl_1_bss_7C94C__fzgx_offset_EC[40];
#else
#define fn_1_ED540__lbl_1_bss_7C94C__fzgx_offset_EC (*(u32 (*)[40])((u8 *)&GHOST_BSS.arr_1858 + 0x60))
#endif
#ifdef __MWERKS__
extern GMtx ghostShadowMtx[5];
#else
#define ghostShadowMtx (*(GMtx (*)[5])&GHOST_BSS.arr_18D8)
#endif
#ifdef __MWERKS__
extern GObj ghostObj[5];
#else
#define ghostObj (*(GObj (*)[5])&GHOST_BSS.arr_19C8)
#endif
#ifdef __MWERKS__
extern u8 fn_1_ED540__lbl_1_bss_7E9E8[0x18];
#else
#define fn_1_ED540__lbl_1_bss_7E9E8 (*(u8 (*)[0x18])&GHOST_BSS.arr_3868)
#endif
#ifdef __MWERKS__
extern u8 fn_1_ED540__lbl_1_bss_7EA00[0x28];
#else
#define fn_1_ED540__lbl_1_bss_7EA00 (*(u8 (*)[0x28])&GHOST_BSS.unk_3880)
#endif
#ifdef __MWERKS__
extern u32 ghostTimer;
#else
#define ghostTimer (*(u32 *)&GHOST_BSS.unk_38A8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_ED540__lbl_1_bss_7EA00__fzgx_offset_2C[3];
#else
#include "fzgx_interior.h"
#define fn_1_ED540__lbl_1_bss_7EA00__fzgx_offset_2C (*(uptr (*)[3])&GHOST_BSS.unk_38AC)
#endif
#ifdef __MWERKS__
extern u32 fn_1_ED540__lbl_1_bss_7EA38[3];
#else
#define fn_1_ED540__lbl_1_bss_7EA38 (*(u32 (*)[3])&GHOST_BSS.unk_38B8)
#endif
#ifdef __MWERKS__
extern GMtx ghostMtx[5];
#else
#define ghostMtx (*(GMtx (*)[5])&GHOST_BSS.arr_38C4)
#endif
#ifdef __MWERKS__
extern GVec ghostPos2[5];
#else
#define ghostPos2 (*(GVec (*)[5])&GHOST_BSS.unk_39B4)
#endif
#ifdef __MWERKS__
extern s32 ghostTimes[5];
#else
#define ghostTimes (*(s32 (*)[5])&GHOST_BSS.unk_39F0)
#endif
#ifdef __MWERKS__
extern u8 fn_1_ED540__lbl_1_bss_7EA38__fzgx_offset_14C[0x12C];
#else
#include "fzgx_interior.h"
#define fn_1_ED540__lbl_1_bss_7EA38__fzgx_offset_14C (*(u8 (*)[300])&GHOST_BSS.arr_3A04)
#endif
#ifdef __MWERKS__
extern s32 ghostDiff; /* the retail TU .data ahead of the string literals */
#else
#define ghostDiff (*(s32 *)&GHOST_BSS.unk_3B30)
#endif
#include "fzgx_endian.h"
extern u32 fn_1_ED540__fzgx_pool_table_0[55];
extern u32 fn_1_ED540__fzgx_pool_funcs_DC[17];
extern u32 fn_1_ED540__fzgx_pool_table_120[5];
extern u32 fn_1_ED540__fzgx_pool_table_134[1];
extern u32 fn_1_ED540__fzgx_pool_table_138[5];
extern u32 fn_1_ED540__fzgx_pool_ptrs_14C[6];
extern u32 fn_1_ED540__fzgx_pool_table_164[3];
extern u32 fn_1_ED540__fzgx_pool_table_170[5];
extern u32 fn_1_ED540__fzgx_pool_ptrs_184[6];
extern u32 fn_1_ED540__fzgx_pool_table_19C[78];
#pragma section code_type ".fzgxpool"
void fn_1_ED540_fzgx_bss_layout(void); /* string literals in TU first-use order (-str reuse shares them with the body) */
void fzgx_str_layout(void);
#pragma section code_type ".text"
extern u8 lbl_1_data_3E358[];
#ifdef __MWERKS__
extern s16 lbl_1_bss_960;
#endif
extern u32 lbl_801A66A0;
#ifndef GHOST_C_PROLOGUE
extern const GVec lbl_1_rodata_6CBC;
#endif
extern const f32 lbl_1_rodata_6C90;
extern const f32 lbl_1_rodata_6B60;
extern const f32 lbl_1_rodata_6BD0;
extern const f32 lbl_1_rodata_6CF4;
extern const f32 lbl_1_rodata_6CEC;
extern const f32 lbl_1_rodata_6CF0;
extern const f32 lbl_1_rodata_6CF8;
extern const f32 lbl_1_rodata_6BBC;
extern const f32 lbl_1_rodata_6CFC;
extern const f32 lbl_1_rodata_6D00;
extern const f32 lbl_1_rodata_6C18;
extern const f64 lbl_1_rodata_6D08;
extern const f32 lbl_1_rodata_6D10;
#ifndef GHOST_C_PROLOGUE
extern const GColor lbl_1_rodata_6CC8;
extern const GColor lbl_1_rodata_6CCC;
extern const GColor lbl_1_rodata_6CD0;
extern const GColor lbl_1_rodata_6CD4;
extern const GColor lbl_1_rodata_6CD8;
extern const GColor lbl_1_rodata_6CDC;
extern const f32 lbl_1_rodata_6D14;
extern const f32 lbl_1_rodata_6D1C;
extern const f32 lbl_1_rodata_6D18;
extern const GColor lbl_1_rodata_6CE0;
extern const GColor lbl_1_rodata_6CE4;
extern const GColor lbl_1_rodata_6CE8;
#endif
extern const f32 lbl_1_rodata_6D24;
extern const f32 lbl_1_rodata_6D20;
extern int fn_1_4C10(void);
extern void fn_1_984F0(void *);
#ifndef GHOST_C_PROLOGUE
extern void fn_1_F143C(void *, s32, const void *, const void *, void *);
#endif
extern void fn_1_F23E8(void);
extern void fn_1_98634(f32);
extern void fn_1_983CC(void *, void *);
extern void fn_1_56298(f32, f32, f32, f32);
extern void fn_1_5621C(f32, f32, f32, f32);
extern u32 fn_1_5910(void);
extern void fn_1_681C(u32, u32 *);
extern void fn_1_56000(u8, u8, u8);
extern void fn_1_55FF0(f32);
extern void fn_1_14E5E4(void *, s16, f32);
extern void fn_1_556B8(void *);
extern void fn_1_87610(void *, void *);
extern void fn_1_875B4(void *, void *, s8, f32);
extern void fn_1_875EC(void *, void *, s8, f32);
extern s32 fn_1_3F164(void);
extern void fn_1_49410(void);
extern void fn_1_495FC(void);
extern void fn_1_495C8(u8);
extern void fn_1_494DC(s16);
extern void fn_1_495B0(u32);
#include "font_color.h"
#ifdef __MWERKS__
#endif
#ifndef GHOST_C_PROLOGUE
extern u32 fn_1_58C4(void);
#endif
extern void fn_1_4955C(f32, f32);
extern f32 fn_1_51AC0(f32);
extern f32 fn_1_519FC(f32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4AE0C(const char *, ...);
extern void fn_1_495A0(f32);
extern void fn_80008BEC(void *, int, u32);
extern void lbl_8006DD14(void *, void *);
extern void lbl_8006D758(void);
extern void lbl_8006DB74(void *);
extern f32 lbl_8006D0B4(f32);
extern f32 lbl_8006D668(void *);
extern void lbl_8006DCA4(void);
extern void lbl_8006E0A4(void *);
extern void lbl_8006DFC4(void *);
extern void lbl_8006E14C(f32);
extern void fn_80072558(void);
extern u32 lbl_8006DAEC(void);
extern void lbl_8006DC20(void);
extern void fn_80074A60(u32, u32);
extern void OSPanic(const char *, int, const char *, ...);
extern void fn_80074A6C(void);
extern f64 __fabs(f64);
extern int __abs(int);
#define gclamp(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))
#define gfade(d) (lbl_1_rodata_6CEC * (gclamp((d) - lbl_1_rodata_6CF4, lbl_1_rodata_6B60, lbl_1_rodata_6CF0) / lbl_1_rodata_6CF8))
#define SCREEN_SCALE (fn_1_58C4() == 1 ? lbl_1_rodata_6BD0 : lbl_1_rodata_6D14)
#define SIGN_CHAR(t) ((t) > 0 ? ':' : ((t) < 0 ? ';' : ' '))
#undef gclamp
#undef gfade
#undef SCREEN_SCALE
#undef SIGN_CHAR
void fn_1_EE3F4(void);
#include "types.h"
#include "types.h"
#include "types.h"
#include "psvec.h"
#include "fzgx_ppcfp_expr.h"
#include "rel/main_rel/ghost_state.h"
typedef GhostBssState fn_1_EE530_Bss7B180;
#ifndef GHOST_C_PROLOGUE
extern fn_1_EE530_Bss7B180 lbl_1_bss_7B180;
#endif
extern u8 lbl_1_data_3E62C[0x80];
extern u8 lbl_1_data_3E73C[0x158];
extern const f32 lbl_1_rodata_6B60, lbl_1_rodata_6BBC, lbl_1_rodata_6BD0, lbl_1_rodata_6C18;
extern const f32 lbl_1_rodata_6CEC, lbl_1_rodata_6CF0, lbl_1_rodata_6CF4, lbl_1_rodata_6CF8, lbl_1_rodata_6CFC, lbl_1_rodata_6D00;
extern f32 lbl_8006D0B4(f32);
extern f32 lbl_8006D668(void *);
extern u32 fn_1_5910(void);
extern void OSPanic(const char *, int, const char *, ...);
extern void fn_1_14E5E4(void *, s16, f32);
extern void fn_1_556B8(void *);
extern void fn_1_55FF0(f32);
extern void fn_1_56000(u8,u8,u8);
extern void fn_1_5621C(f32,f32,f32,f32);
extern void fn_1_56298(f32,f32,f32,f32);
extern void fn_1_681C(u32,u32 *);
#ifndef GHOST_C_PROLOGUE
extern void fn_1_875B4(void *,void *,s32,f32);
extern void fn_1_875EC(void *,void *,s32,f32);
#endif
extern void fn_1_87610(void *,void *);
extern void fn_80072558(void);
extern void fn_80074A60(u32,u32);
extern void fn_80074A6C(void);
extern void lbl_8006DB74(void *);
extern void lbl_8006DC20(void);
extern void lbl_8006DD14(void *,void *);
extern void lbl_8006DFC4(void *);
extern void lbl_8006E14C(f32);
extern u32 lbl_8006DAEC(void);
extern void lbl_8006DCA4(void);
extern void lbl_8006E0A4(void *);
typedef struct { f32 x,y,z; } EEVec;
#include "game/main_rel/car_types.h"
#define EE_CAR_OFS(member) ((s32)LAYOUT_OFFSETOF(Car, member))
#define eeclamp(x,lo,hi) ((x)<(lo)?(lo):((x)>(hi)?(hi):(x)))
static inline f32 eefade(f32 value) { return lbl_1_rodata_6CEC*(eeclamp(value-lbl_1_rodata_6CF4,lbl_1_rodata_6B60,lbl_1_rodata_6CF0)/lbl_1_rodata_6CF8); }
void fn_1_EE530(void);
#undef eeclamp
#undef EE_CAR_OFS
#ifndef __MWERKS__
FZGX_OWNER(lbl_1_data_3E530);
#endif
typedef struct {
u8 pad0[0x24];
u8 min;
u8 sec;
u16 ms;
} GhostRecord;
typedef struct {
u8 pad0[LAYOUT_OFFSETOF(CarProgress, unk_1D8.min)];
u8 min;
u8 sec;
u16 ms;
} fn_1_EEB44_GhostPlayer;
typedef struct {
u8 pad0[0x324];
s32 handle;
} fn_1_EEB44_GhostObject;
typedef struct {
u8 lapDelta;
u8 flags;
u8 angleY;
u8 angleX;
s16 angleZ;
u16 pad;
u32 packed;
u32 unused;
} GhostFrame;
typedef struct {
u8 pad0[0x1d8];
u32 busy;
u16 course;
u8 pad1[0x2d4 - 0x1de];
char file[0x338 - 0x2d4];
char fmtItem[0x10];
char fmtObj[0x10];
} GhostStrings;
void fn_1_EEB44(void);
void fn_1_EF0A0(void);
void fn_1_EF0A4(void);
typedef struct {
    u8 unk_0;
    u8 pad_1[0x3];
    u32 pad_4[0x3];
} Fn1EF0A8Record; /* local view of lbl_1_bss_7ECB4 */
typedef struct {
    u8 pad_0[0x16];
    s16 unk_16;
    u8 pad_18[0x30];
} Fn1EF0A8Obj;
#ifdef __MWERKS__
extern u32 fn_1_EF0A0__fzgx_obj_lbl_1_bss_7B180[2];
#else
#define fn_1_EF0A0__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#endif
extern u8 fn_1_EF0A0__fzgx_pool_gap_7B188[0x8];
#ifdef __MWERKS__
extern s32 fn_1_EF0A0__fzgx_obj_lbl_1_bss_7B190;
#else
#define fn_1_EF0A0__fzgx_obj_lbl_1_bss_7B190 (*(s32 *)&GHOST_BSS.unk_10)
#endif
extern u32 fn_1_EF0A0__fzgx_pool_gap_7B194;
#ifdef __MWERKS__
extern u32 fn_1_EF0A0__fzgx_obj_lbl_1_bss_7B198;
#else
#define fn_1_EF0A0__fzgx_obj_lbl_1_bss_7B198 (*(u32 *)&GHOST_BSS.unk_18)
#endif
extern u8 fn_1_EF0A0__fzgx_pool_gap_7B19C[0x13E8];
#ifdef __MWERKS__
extern u32 fn_1_EF0A0__fzgx_obj_lbl_1_bss_7C584;
#else
#define fn_1_EF0A0__fzgx_obj_lbl_1_bss_7C584 (*(uptr *)&GHOST_BSS.unk_1404[0])
#endif
extern u8 fn_1_EF0A0__fzgx_pool_gap_7C588[0x1F8];
#ifdef __MWERKS__
extern f32 *fn_1_EF0A0__lbl_1_bss_7C584__fzgx_offset_1FC[5];
#else
#define fn_1_EF0A0__lbl_1_bss_7C584__fzgx_offset_1FC (*(f32 * (*)[5])&GHOST_BSS.unk_1600[0])
#endif
extern u8 fn_1_EF0A0__fzgx_pool_gap_7C794[0xC8];
#ifdef __MWERKS__
extern u32 fn_1_EF0A0__fzgx_obj_lbl_1_bss_7C85C;
#else
#define fn_1_EF0A0__fzgx_obj_lbl_1_bss_7C85C (*(u32 *)&GHOST_BSS.unk_16DC)
#endif
extern u32 fn_1_EF0A0__fzgx_pool_gap_7C860;
#ifdef __MWERKS__
extern Fn1EF0A8Record *fn_1_EF0A0__lbl_1_bss_7C85C__fzgx_offset_8;
#else
#define fn_1_EF0A0__lbl_1_bss_7C85C__fzgx_offset_8 (*(Fn1EF0A8Record * *)&GHOST_BSS.unk_16E4)
#endif
#ifdef __MWERKS__
extern u8 *fn_1_EF0A0__lbl_1_bss_7C85C__fzgx_offset_C;
#else
#define fn_1_EF0A0__lbl_1_bss_7C85C__fzgx_offset_C (*(u8 * *)&GHOST_BSS.unk_16E8)
#endif
extern u8 fn_1_EF0A0__fzgx_pool_gap_7C86C[0x62];
#ifdef __MWERKS__
extern u8 fn_1_EF0A0__fzgx_obj_lbl_1_bss_7C8CE;
#else
#define fn_1_EF0A0__fzgx_obj_lbl_1_bss_7C8CE (*(u8 *)&GHOST_BSS.unk_174E)
#endif
extern u8 fn_1_EF0A0__fzgx_pool_gap_7C8CF;
extern u8 fn_1_EF0A0__fzgx_pool_gap_7C8D0[0x7C];
#ifdef __MWERKS__
extern u32 fn_1_EF0A0__fzgx_obj_lbl_1_bss_7C94C;
#else
#define fn_1_EF0A0__fzgx_obj_lbl_1_bss_7C94C (*(u32 *)&GHOST_BSS.unk_17CC)
#endif
extern u8 fn_1_EF0A0__fzgx_pool_gap_7C950[0x30];
#ifdef __MWERKS__
extern u16 fn_1_EF0A0__lbl_1_bss_7C94C__fzgx_offset_34[5];
#else
#define fn_1_EF0A0__lbl_1_bss_7C94C__fzgx_offset_34 (*(u16 (*)[5])&GHOST_BSS.unk_1800)
#endif
extern u16 fn_1_EF0A0__fzgx_pool_gap_7C98A;
extern u8 fn_1_EF0A0__fzgx_pool_gap_7C98C[0x14];
#ifdef __MWERKS__
extern u32 fn_1_EF0A0__lbl_1_bss_7C94C__fzgx_offset_54;
extern u32 fn_1_EF0A0__lbl_1_bss_7C94C__fzgx_offset_58[5];
#else
#define fn_1_EF0A0__lbl_1_bss_7C94C__fzgx_offset_54 (*(u32 *)&GHOST_BSS.unk_1820)
#define fn_1_EF0A0__lbl_1_bss_7C94C__fzgx_offset_58 (*(u32 (*)[5])&GHOST_BSS.unk_1824)
#endif
extern u8 fn_1_EF0A0__fzgx_pool_gap_7C9B8[0xA0];
#ifdef __MWERKS__
extern u32 fn_1_EF0A0__fzgx_obj_lbl_1_bss_7CA58;
#else
#define fn_1_EF0A0__fzgx_obj_lbl_1_bss_7CA58 (*(u32 *)&GHOST_BSS.arr_18D8)
#endif
extern u8 fn_1_EF0A0__fzgx_pool_gap_7CA5C[0xEC];
#ifdef __MWERKS__
extern u8 fn_1_EF0A0__lbl_1_bss_7CA58__fzgx_offset_F0[5][0x620];
#else
#define fn_1_EF0A0__lbl_1_bss_7CA58__fzgx_offset_F0 (*(u8 (*)[5][1568])&GHOST_BSS.arr_19C8)
#endif
extern u8 fn_1_EF0A0__fzgx_pool_gap_7E9E8[0x50];
#ifdef __MWERKS__
extern u32 fn_1_EF0A0__fzgx_obj_lbl_1_bss_7EA38;
#else
#define fn_1_EF0A0__fzgx_obj_lbl_1_bss_7EA38 (*(u32 *)&GHOST_BSS.unk_38B8)
#endif
extern u8 fn_1_EF0A0__fzgx_pool_gap_7EA3C[0x8];
#ifdef __MWERKS__
extern u8 fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_C[5][0x30];
extern u8 fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_FC[5][0xC];
extern u32 fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_138[5];
extern u8 fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_14C[5][0x30];
extern u8 fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_23C[5][0xC];
#else
#define fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_C (*(u8 (*)[5][48])&GHOST_BSS.arr_38C4)
#define fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_FC (*(u8 (*)[5][12])&GHOST_BSS.unk_39B4)
#define fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_138 (*(u32 (*)[5])&GHOST_BSS.unk_39F0)
#define fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_14C (*(u8 (*)[5][48])&GHOST_BSS.arr_3A04)
#define fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_23C (*(u8 (*)[5][12])&GHOST_BSS.arr_3AF4)
#endif
extern u32 fn_1_EF0A0__fzgx_pool_gap_7ECB0;
#ifdef __MWERKS__
extern Fn1EF0A8Obj fn_1_EF0A0__fzgx_obj_lbl_1_bss_7ECB4;
#else
#define fn_1_EF0A0__fzgx_obj_lbl_1_bss_7ECB4 (GHOST_BSS.unk_3B34)
#endif
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_1_EF0A8_fzgx_bss_prime(void);
#pragma section code_type ".text"
void fn_1_EF0A8(void);
void fn_1_EF484(void);
#ifdef __MWERKS__
extern u8 lbl_1_bss_7EA00[56];
#else
#define lbl_1_bss_7EA00 (*(u8 (*)[56])&GHOST_BSS.unk_3880)
#endif
void fn_1_EF488(void);
void fn_1_EF4F4(void);
typedef struct {
    u8 pad_000[0x1D4];
    s32 state;
    u8 pad_1D8[0x08];
    s32 saved_state;
    u8 work[0x100];
} MainRelData;
typedef struct {
    u32 unk_0;
    u8 pad_4[0x2C0];
} fn_1_EF4F8_Obj_1_bss_7C584;
void fn_1_EF5DC(void);
typedef struct {
    u32 unk_0[3];
} Fn1EF5E0Words; /* local view of a lbl_1_bss_7B1AC entry */
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u8 unk_4;
    u8 unk_5;
    u8 unk_6;
    u8 unk_7;
    u8 unk_8;
    u8 unk_9;
    u8 unk_A;
    u8 pad_B[0xD];
    s16 unk_18;
    u8 pad_1A[0x2];
    Fn1EF5E0Words unk_1C;
} Fn1EF5E0Entry;
#ifdef __MWERKS__
extern u8 fn_1_EF5E0__fzgx_obj_lbl_1_data_3E358[0xC];
#else
FZGX_OWNER(lbl_1_data_3E358);
#define fn_1_EF5E0__fzgx_obj_lbl_1_data_3E358 (*(u8 (*)[12])(lbl_1_data_3E358__fzgx_owner + 0x0))
#endif
extern u8 fn_1_EF5E0__fzgx_pool_gap_3E364[0x1D4 - 0xC];
#ifdef __MWERKS__
extern s32 fn_1_EF5E0__fzgx_obj_lbl_1_data_3E52C;
extern u32 fn_1_EF5E0__fzgx_obj_lbl_1_data_3E530;
extern s16 fn_1_EF5E0__lbl_1_data_3E530__fzgx_offset_4;
#else
FZGX_OWNER(lbl_1_data_3E52C);
#define fn_1_EF5E0__fzgx_obj_lbl_1_data_3E52C (*(s32 *)(lbl_1_data_3E52C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_data_3E530);
#define fn_1_EF5E0__fzgx_obj_lbl_1_data_3E530 (*(u32 *)(lbl_1_data_3E530__fzgx_owner + 0x0))
#define fn_1_EF5E0__lbl_1_data_3E530__fzgx_offset_4 (*(s16 *)(lbl_1_data_3E530__fzgx_owner + 0x4))
#endif
extern s16 fn_1_EF5E0__fzgx_pool_gap_3E536;
extern u8 fn_1_EF5E0__fzgx_pool_gap_3E538[0x2D4 - 0x1E0];
extern char fn_1_EF5E0__fzgx_pool_data_3E62C[8];
#ifdef __MWERKS__
extern u32 fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B180[2];
extern s32 fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B188;
extern s32 fn_1_EF5E0__lbl_1_bss_7B188__fzgx_offset_4;
#else
#define fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#define fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B188 (*(s32 *)&GHOST_BSS.unk_8)
#define fn_1_EF5E0__lbl_1_bss_7B188__fzgx_offset_4 (*(s32 *)&GHOST_BSS.unk_C)
#endif
extern u8 fn_1_EF5E0__fzgx_pool_gap_7B190[0x1C];
#ifdef __MWERKS__
extern Fn1EF5E0Entry fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B1AC[127];
#else
#define fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B1AC (*(Fn1EF5E0Entry (*)[127])&GHOST_BSS.arr_2C)
#endif
#ifdef __MWERKS__
extern void *fn_1_EF5E0__fzgx_obj_lbl_1_bss_7C584[177];
#else
#define fn_1_EF5E0__fzgx_obj_lbl_1_bss_7C584 (*(void * (*)[177])&GHOST_BSS.unk_1404[0])
#endif
extern u8 fn_1_EF5E0__fzgx_pool_gap_7C848[0x14];
#ifdef __MWERKS__
extern u32 fn_1_EF5E0__fzgx_obj_lbl_1_bss_7C85C;
extern u8 fn_1_EF5E0__lbl_1_bss_7C85C__fzgx_offset_4;
#else
#define fn_1_EF5E0__fzgx_obj_lbl_1_bss_7C85C (*(u32 *)&GHOST_BSS.unk_16DC)
#define fn_1_EF5E0__lbl_1_bss_7C85C__fzgx_offset_4 (*(u8 *)&GHOST_BSS.unk_16E0)
#endif
extern u8 fn_1_EF5E0__fzgx_pool_gap_7C861;
extern u8 fn_1_EF5E0__fzgx_pool_gap_7C862;
extern u8 fn_1_EF5E0__fzgx_pool_gap_7C863;
#ifdef __MWERKS__
extern void *fn_1_EF5E0__lbl_1_bss_7C85C__fzgx_offset_8;
#else
#define fn_1_EF5E0__lbl_1_bss_7C85C__fzgx_offset_8 (*(void * *)&GHOST_BSS.unk_16E4)
#endif
extern u8 fn_1_EF5E0__fzgx_pool_gap_7C868[0xE4];
#ifdef __MWERKS__
extern u32 fn_1_EF5E0__fzgx_obj_lbl_1_bss_7C94C[21];
extern s32 fn_1_EF5E0__lbl_1_bss_7C94C__fzgx_offset_54;
#else
#define fn_1_EF5E0__fzgx_obj_lbl_1_bss_7C94C (*(u32 (*)[21])&GHOST_BSS.unk_17CC)
#define fn_1_EF5E0__lbl_1_bss_7C94C__fzgx_offset_54 (*(s32 *)&GHOST_BSS.unk_1820)
#endif
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_1_EF5E0_fzgx_bss_prime(void);
#pragma section code_type ".text"
void fn_1_EF5E0(void);
void fn_1_EF764(void);
typedef struct {
    u8 pad_0[8];
    uptr unk_8;
    u32 unk_c;
    u32 unk_10;
} Obj_3B34;
typedef struct lbl_1_bss_7B1AC_t {
    u8 unk_2c[0x28];
    u8 pad_28[0x13b0];
} lbl_1_bss_7B1AC_t;
typedef struct lbl_1_bss_7C584_t {
    uptr unk_1404[0x7f];
    u8 pad_1FC[0xc8];
} lbl_1_bss_7C584_t;
typedef struct lbl_1_bss_7ECB4_t {
    Obj_3B34 unk_3b34;
    u8 pad_14[0x34];
} lbl_1_bss_7ECB4_t; /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
extern u32 fn_1_EF768__fzgx_obj_lbl_1_bss_7B180[2];
extern u32 fn_1_EF768__fzgx_obj_lbl_1_bss_7B188[2];
#else
#define fn_1_EF768__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#define fn_1_EF768__fzgx_obj_lbl_1_bss_7B188 (*(u32 (*)[2])&GHOST_BSS.unk_8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EF768__lbl_1_bss_7B190[2];
#else
#define fn_1_EF768__lbl_1_bss_7B190 (*(u32 (*)[2])&GHOST_BSS.unk_10)
#endif
#ifdef __MWERKS__
extern s32 fn_1_EF768__lbl_1_bss_7B198;
#else
#define fn_1_EF768__lbl_1_bss_7B198 (*(s32 *)&GHOST_BSS.unk_18)
#endif
#ifdef __MWERKS__
extern uptr lbl_1_bss_7B19C[2];
#else
#define lbl_1_bss_7B19C (*(uptr (*)[2])&GHOST_BSS.unk_1C)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EF768__fzgx_obj_lbl_1_bss_7B1A4[2];
extern lbl_1_bss_7B1AC_t fn_1_EF768__fzgx_obj_lbl_1_bss_7B1AC;
#else
#define fn_1_EF768__fzgx_obj_lbl_1_bss_7B1A4 (*(u32 (*)[2])&GHOST_BSS.unk_24)
#define fn_1_EF768__fzgx_obj_lbl_1_bss_7B1AC (*(lbl_1_bss_7B1AC_t *)&GHOST_BSS.arr_2C)
#endif
#ifdef __MWERKS__
extern lbl_1_bss_7C584_t fn_1_EF768__fzgx_obj_lbl_1_bss_7C584;
#else
#define fn_1_EF768__fzgx_obj_lbl_1_bss_7C584 (*(lbl_1_bss_7C584_t *)&GHOST_BSS.unk_1404[0])
#endif
#ifdef __MWERKS__
extern u32 fn_1_EF768__lbl_1_bss_7C848[2];
#else
#define fn_1_EF768__lbl_1_bss_7C848 (*(u32 (*)[2])&GHOST_BSS.unk_16C8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EF768__lbl_1_bss_7C850[3];
#else
#define fn_1_EF768__lbl_1_bss_7C850 (*(u32 (*)[3])&GHOST_BSS.unk_16D0)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EF768__fzgx_obj_lbl_1_bss_7C85C[28];
extern u8 fn_1_EF768__lbl_1_bss_7C85C__fzgx_offset_70;
extern u8 fn_1_EF768__lbl_1_bss_7C85C__fzgx_offset_71;
extern u8 fn_1_EF768__lbl_1_bss_7C85C__fzgx_offset_72;
extern u32 fn_1_EF768__lbl_1_bss_7C8CE__fzgx_offset_2[17];
#else
#define fn_1_EF768__fzgx_obj_lbl_1_bss_7C85C (*(u32 (*)[28])&GHOST_BSS.unk_16DC)
#define fn_1_EF768__lbl_1_bss_7C85C__fzgx_offset_70 (*(u8 *)&GHOST_BSS.unk_174C)
#define fn_1_EF768__lbl_1_bss_7C85C__fzgx_offset_71 (*(u8 *)&GHOST_BSS.unk_174D)
#define fn_1_EF768__lbl_1_bss_7C85C__fzgx_offset_72 (*(u8 *)&GHOST_BSS.unk_174E)
#define fn_1_EF768__lbl_1_bss_7C8CE__fzgx_offset_2 (*(uptr (*)[17])&GHOST_BSS.unk_1750)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EF768__lbl_1_bss_7C914[13];
#else
#define fn_1_EF768__lbl_1_bss_7C914 (*(uptr (*)[13])&GHOST_BSS.unk_1794[0])
#endif
#ifdef __MWERKS__
extern u32 fn_1_EF768__lbl_1_bss_7C948;
#else
#define fn_1_EF768__lbl_1_bss_7C948 (*(u32 *)&GHOST_BSS.unk_17C8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EF768__lbl_1_bss_7C94C[67];
#else
#define fn_1_EF768__lbl_1_bss_7C94C (*(u32 (*)[67])&GHOST_BSS.unk_17CC)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EF768__lbl_1_bss_7CA58[2020];
#else
#define fn_1_EF768__lbl_1_bss_7CA58 (*(u32 (*)[2020])&GHOST_BSS.arr_18D8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EF768__fzgx_obj_lbl_1_bss_7E9E8[6];
#else
#define fn_1_EF768__fzgx_obj_lbl_1_bss_7E9E8 (*(u32 (*)[6])&GHOST_BSS.arr_3868)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EF768__lbl_1_bss_7EA00[14];
#else
#define fn_1_EF768__lbl_1_bss_7EA00 (*(u32 (*)[14])&GHOST_BSS.unk_3880)
#endif
#ifdef __MWERKS__
extern u32 fn_1_EF768__lbl_1_bss_7EA38[159];
#else
#define fn_1_EF768__lbl_1_bss_7EA38 (*(u32 (*)[159])&GHOST_BSS.unk_38B8)
#endif
#ifdef __MWERKS__
extern lbl_1_bss_7ECB4_t fn_1_EF768__fzgx_obj_lbl_1_bss_7ECB4;
#else
#define fn_1_EF768__fzgx_obj_lbl_1_bss_7ECB4 (*(lbl_1_bss_7ECB4_t *)&GHOST_BSS.unk_3B34)
#endif
#pragma section code_type ".fzgxpool"
void fn_1_EF768_fzgx_bss_layout(void);
#pragma section code_type ".text"
void fn_1_EF768(void);
void fn_1_EF85C(void);
#ifdef __MWERKS__
extern uptr lbl_1_bss_7B19C[2];
#else
#define lbl_1_bss_7B19C (*(uptr (*)[2])&GHOST_BSS.unk_1C)
#endif
void fn_1_EF860(void);
void fn_1_EF920(void);

void fn_1_EF978(void);
#ifdef __MWERKS__
extern s32 lbl_1_bss_7B198;
#else
#define lbl_1_bss_7B198 (*(s32 *)&GHOST_BSS.unk_18)
#endif
void fn_1_EF97C(void);
void fn_1_EFA18(void);
void fn_1_EFA1C(void);
void fn_1_EFA4C(void);
void ghost_reset(void);
void fn_1_EFA88(void);
#ifdef __MWERKS__
extern u32 fn_1_EFA8C__fzgx_obj_lbl_1_bss_7B180[2];
#else
#define fn_1_EFA8C__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#endif
extern u8 fn_1_EFA8C__fzgx_pool_gap_7B188[0x13FC];
#ifdef __MWERKS__
extern u32 fn_1_EFA8C__fzgx_obj_lbl_1_bss_7C584[127];
#else
#define fn_1_EFA8C__fzgx_obj_lbl_1_bss_7C584 (*(uptr (*)[127])&GHOST_BSS.unk_1404[0])
#endif
#ifdef __MWERKS__
extern f32 *fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_1FC[5];
#else
#define fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_1FC (*(f32 * (*)[5])&GHOST_BSS.unk_1600[0])
#endif
#ifdef __MWERKS__
extern f32 *fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_210[5];
#else
#define fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_210 (*(f32 * (*)[5])&GHOST_BSS.unk_1614[0])
#endif
#ifdef __MWERKS__
extern f32 *fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_224[5];
#else
#define fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_224 (*(f32 * (*)[5])&GHOST_BSS.unk_1628[0])
#endif
#ifdef __MWERKS__
extern f32 *fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_238[5];
#else
#define fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_238 (*(f32 * (*)[5])&GHOST_BSS.unk_163C[0])
#endif
#ifdef __MWERKS__
extern u8 *fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_24C[5];
#else
#define fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_24C (*(u8 * (*)[5])&GHOST_BSS.unk_1650[0])
#endif
#ifdef __MWERKS__
extern s16 *fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_260[5];
#else
#define fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_260 (*(s16 * (*)[5])&GHOST_BSS.unk_1664[0])
#endif
#ifdef __MWERKS__
extern u8 *fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_274[5];
#else
#define fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_274 (*(u8 * (*)[5])&GHOST_BSS.unk_1678[0])
#endif
#ifdef __MWERKS__
extern u8 *fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_288[5];
#else
#define fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_288 (*(u8 * (*)[5])&GHOST_BSS.unk_168C[0])
#endif
#ifdef __MWERKS__
extern u16 *fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_29C[5];
#else
#define fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_29C (*(u16 * (*)[5])&GHOST_BSS.unk_16A0[0])
#endif
#ifdef __MWERKS__
extern GhostHeader *fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_2B0[5];
#else
#define fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_2B0 (*(GhostHeader * (*)[5])&GHOST_BSS.unk_16B4)
#endif
extern u32 fn_1_EFA8C__fzgx_pool_gap_7C848[0x21];
extern u8 fn_1_EFA8C__fzgx_pool_gap_7C8CC;
extern u8 fn_1_EFA8C__fzgx_pool_gap_7C8CD;
#ifdef __MWERKS__
extern u8 fn_1_EFA8C__fzgx_obj_lbl_1_bss_7C8CE;
#else
#define fn_1_EFA8C__fzgx_obj_lbl_1_bss_7C8CE (*(u8 *)&GHOST_BSS.unk_174E)
#endif
extern u8 fn_1_EFA8C__fzgx_pool_gap_7C8CF;
extern u32 fn_1_EFA8C__fzgx_pool_gap_7C8D0;
#ifdef __MWERKS__
extern u8 fn_1_EFA8C__lbl_1_bss_7C8CE__fzgx_offset_6;
#else
#define fn_1_EFA8C__lbl_1_bss_7C8CE__fzgx_offset_6 (*(u8 *)&GHOST_BSS.unk_1754)
#endif
extern u8 fn_1_EFA8C__fzgx_pool_gap_7C8D5;
extern u8 fn_1_EFA8C__fzgx_pool_gap_7C8D6;
extern u8 fn_1_EFA8C__fzgx_pool_gap_7C8D7;
extern u32 fn_1_EFA8C__fzgx_pool_gap_7C8D8[0x1D];
#ifdef __MWERKS__
extern u32 fn_1_EFA8C__fzgx_obj_lbl_1_bss_7C94C;
#else
#define fn_1_EFA8C__fzgx_obj_lbl_1_bss_7C94C (*(u32 *)&GHOST_BSS.unk_17CC)
#endif
extern u32 fn_1_EFA8C__fzgx_pool_gap_7C950[0xF];
#ifdef __MWERKS__
extern u32 fn_1_EFA8C__lbl_1_bss_7C94C__fzgx_offset_40[5];
#else
#define fn_1_EFA8C__lbl_1_bss_7C94C__fzgx_offset_40 (*(u32 (*)[5])&GHOST_BSS.arr_180C)
#endif
extern u32 fn_1_EFA8C__fzgx_pool_gap_7C9A0;
#ifdef __MWERKS__
extern u32 fn_1_EFA8C__lbl_1_bss_7C94C__fzgx_offset_58[5];
#else
#define fn_1_EFA8C__lbl_1_bss_7C94C__fzgx_offset_58 (*(u32 (*)[5])&GHOST_BSS.unk_1824)
#endif
#ifdef __MWERKS__
extern u8 fn_1_EFA8C__fzgx_obj_lbl_1_data_3E358[0xC];
#else
FZGX_OWNER(lbl_1_data_3E358);
#define fn_1_EFA8C__fzgx_obj_lbl_1_data_3E358 (*(u8 (*)[12])(lbl_1_data_3E358__fzgx_owner + 0x0))
#endif
extern u8 fn_1_EFA8C__fzgx_pool_gap_3E364[0x1D4 - 0xC];
#ifdef __MWERKS__
extern s32 fn_1_EFA8C__fzgx_obj_lbl_1_data_3E52C;
#else
FZGX_OWNER(lbl_1_data_3E52C);
#define fn_1_EFA8C__fzgx_obj_lbl_1_data_3E52C (*(s32 *)(lbl_1_data_3E52C__fzgx_owner + 0x0))
#endif
extern u8 fn_1_EFA8C__fzgx_pool_gap_3E530[0x2D4 - 0x1D8];
extern char fn_1_EFA8C__fzgx_pool_data_3E62C[8];
extern u8 fn_1_EFA8C__fzgx_pool_gap_3E634[0x78];
extern char fn_1_EFA8C__fzgx_pool_data_3E6AC[16];
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_1_EFA8C_fzgx_bss_prime(void);
#pragma section code_type ".text"
static inline void fn_1_EFA8C_store_record(u32 idx, u32 i, GhostRec *rec, u32 *x, u32 *y, u32 *z) {
    fn_1_F18C0(rec->unk_8, x, y, z);
    fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_210[idx][i] = fn_1_F1650(x);
    fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_224[idx][i] = fn_1_F1650(y);
    fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_238[idx][i] = fn_1_F1650(z);
    fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_24C[idx][i] = rec->unk_2;
    fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_260[idx][i] = rec->unk_4;
    fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_274[idx][i] = rec->unk_3;
    fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_288[idx][i] = rec->unk_1;
    fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_29C[idx][i] = rec->unk_6;
}
void fn_1_EFA8C(void);
void fn_1_F0164(void);
#ifdef __MWERKS__
extern u32 fn_1_F0168__fzgx_obj_lbl_1_bss_7B180[2];
extern u32 fn_1_F0168__fzgx_obj_lbl_1_bss_7B188[2];
#else
#define fn_1_F0168__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#define fn_1_F0168__fzgx_obj_lbl_1_bss_7B188 (*(u32 (*)[2])&GHOST_BSS.unk_8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_F0168__lbl_1_bss_7B190[2];
#else
#define fn_1_F0168__lbl_1_bss_7B190 (*(u32 (*)[2])&GHOST_BSS.unk_10)
#endif
#ifdef __MWERKS__
extern s32 fn_1_F0168__lbl_1_bss_7B198;
#else
#define fn_1_F0168__lbl_1_bss_7B198 (*(s32 *)&GHOST_BSS.unk_18)
#endif
#ifdef __MWERKS__
extern u32 fn_1_F0168__lbl_1_bss_7B19C[2];
#else
#define fn_1_F0168__lbl_1_bss_7B19C (*(uptr (*)[2])&GHOST_BSS.unk_1C)
#endif
#ifdef __MWERKS__
extern u32 fn_1_F0168__fzgx_obj_lbl_1_bss_7B1A4[2];
extern u32 fn_1_F0168__fzgx_obj_lbl_1_bss_7B1AC[1270];
#else
#define fn_1_F0168__fzgx_obj_lbl_1_bss_7B1A4 (*(u32 (*)[2])&GHOST_BSS.unk_24)
#define fn_1_F0168__fzgx_obj_lbl_1_bss_7B1AC (*(u32 (*)[1270])&GHOST_BSS.arr_2C)
#endif
#ifdef __MWERKS__
extern uptr fn_1_F0168__fzgx_obj_lbl_1_bss_7C584[127];
#else
#define fn_1_F0168__fzgx_obj_lbl_1_bss_7C584 (*(uptr (*)[127])&GHOST_BSS.unk_1404[0])
#endif
#ifdef __MWERKS__
extern uptr fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_1FC;
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_1FC (*(uptr *)&GHOST_BSS.unk_1600[0])
#endif
#ifdef __MWERKS__
extern uptr fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_200[4];
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_200 (*(uptr (*)[4])&GHOST_BSS.unk_1600[1])
#endif
#ifdef __MWERKS__
extern uptr fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_210;
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_210 (*(uptr *)&GHOST_BSS.unk_1614[0])
#endif
#ifdef __MWERKS__
extern uptr fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_214[4];
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_214 (*(uptr (*)[4])&GHOST_BSS.unk_1614[1])
#endif
#ifdef __MWERKS__
extern uptr fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_224;
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_224 (*(uptr *)&GHOST_BSS.unk_1628[0])
#endif
#ifdef __MWERKS__
extern uptr fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_228[4];
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_228 (*(uptr (*)[4])&GHOST_BSS.unk_1628[1])
#endif
#ifdef __MWERKS__
extern uptr fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_238;
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_238 (*(uptr *)&GHOST_BSS.unk_163C[0])
#endif
#ifdef __MWERKS__
extern uptr fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_23C[4];
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_23C (*(uptr (*)[4])&GHOST_BSS.unk_163C[1])
#endif
#ifdef __MWERKS__
extern uptr fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_24C;
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_24C (*(uptr *)&GHOST_BSS.unk_1650[0])
#endif
#ifdef __MWERKS__
extern uptr fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_250[4];
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_250 (*(uptr (*)[4])&GHOST_BSS.unk_1650[1])
#endif
#ifdef __MWERKS__
extern uptr fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_260;
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_260 (*(uptr *)&GHOST_BSS.unk_1664[0])
#endif
#ifdef __MWERKS__
extern uptr fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_264[4];
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_264 (*(uptr (*)[4])&GHOST_BSS.unk_1664[1])
#endif
#ifdef __MWERKS__
extern uptr fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_274;
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_274 (*(uptr *)&GHOST_BSS.unk_1678[0])
#endif
#ifdef __MWERKS__
extern u32 fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_278[19];
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_278 (*(uptr (*)[19])&GHOST_BSS.unk_1678[1])
#endif
#ifdef __MWERKS__
extern u32 fn_1_F0168__lbl_1_bss_7C848[2];
#else
#define fn_1_F0168__lbl_1_bss_7C848 (*(u32 (*)[2])&GHOST_BSS.unk_16C8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_F0168__lbl_1_bss_7C850[3];
#else
#define fn_1_F0168__lbl_1_bss_7C850 (*(u32 (*)[3])&GHOST_BSS.unk_16D0)
#endif
#ifdef __MWERKS__
extern u32 fn_1_F0168__fzgx_obj_lbl_1_bss_7C85C[4];
#else
#define fn_1_F0168__fzgx_obj_lbl_1_bss_7C85C (*(u32 (*)[4])&GHOST_BSS.unk_16DC)
#endif
#ifdef __MWERKS__
extern uptr fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_10;
#else
#define fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_10 (*(uptr *)&GHOST_BSS.unk_16EC[0])
#endif
#ifdef __MWERKS__
extern uptr fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_14[4];
#else
#define fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_14 (*(uptr (*)[4])&GHOST_BSS.unk_16EC[1])
#endif
#ifdef __MWERKS__
extern uptr fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_24;
#else
#define fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_24 (*(uptr *)&GHOST_BSS.unk_1700[0])
#endif
#ifdef __MWERKS__
extern uptr fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_28[4];
#else
#define fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_28 (*(uptr (*)[4])&GHOST_BSS.unk_1700[1])
#endif
#ifdef __MWERKS__
extern uptr fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_38;
#else
#define fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_38 (*(uptr *)&GHOST_BSS.unk_1714[0])
#endif
#ifdef __MWERKS__
extern uptr fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_3C[4];
#else
#define fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_3C (*(uptr (*)[4])&GHOST_BSS.unk_1714[1])
#endif
#ifdef __MWERKS__
extern uptr fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_4C;
#else
#define fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_4C (*(uptr *)&GHOST_BSS.unk_1728[0])
#endif
#ifdef __MWERKS__
extern u32 fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_50[8];
extern u8 fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_70;
extern u8 fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_71;
extern u8 fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_72;
extern u8 fn_1_F0168__lbl_1_bss_7C8CE__fzgx_offset_1;
extern u32 fn_1_F0168__lbl_1_bss_7C8CE__fzgx_offset_2[17];
#else
#define fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_50 (*(uptr (*)[8])&GHOST_BSS.unk_1728[1])
#define fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_70 (*(u8 *)&GHOST_BSS.unk_174C)
#define fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_71 (*(u8 *)&GHOST_BSS.unk_174D)
#define fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_72 (*(u8 *)&GHOST_BSS.unk_174E)
#define fn_1_F0168__lbl_1_bss_7C8CE__fzgx_offset_1 (*(u8 *)&GHOST_BSS.pad_174F)
#define fn_1_F0168__lbl_1_bss_7C8CE__fzgx_offset_2 (*(uptr (*)[17])&GHOST_BSS.unk_1750)
#endif
#ifdef __MWERKS__
extern u32 fn_1_F0168__lbl_1_bss_7C914[11];
#else
#define fn_1_F0168__lbl_1_bss_7C914 (*(uptr (*)[11])&GHOST_BSS.unk_1794[0])
#endif
#ifdef __MWERKS__
extern u32 fn_1_F0168__lbl_1_bss_7C914__fzgx_offset_2C;
#else
#define fn_1_F0168__lbl_1_bss_7C914__fzgx_offset_2C (*(u32 *)&GHOST_BSS.unk_17C0)
#endif
#ifdef __MWERKS__
extern u32 fn_1_F0168__lbl_1_bss_7C914__fzgx_offset_30;
#else
#define fn_1_F0168__lbl_1_bss_7C914__fzgx_offset_30 (*(u32 *)&GHOST_BSS.unk_17C4)
#endif
#ifdef __MWERKS__
extern u32 fn_1_F0168__lbl_1_bss_7C948;
#else
#define fn_1_F0168__lbl_1_bss_7C948 (*(u32 *)&GHOST_BSS.unk_17C8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_F0168__lbl_1_bss_7C94C;
#else
#define fn_1_F0168__lbl_1_bss_7C94C (*(u32 *)&GHOST_BSS.unk_17CC)
#endif
#ifdef __MWERKS__
extern u16 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_4;
extern u16 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_6;
extern u32 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_8[2];
extern u32 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_10;
extern u32 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_14[4];
extern u8 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_24;
extern u8 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_25;
extern u16 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_26;
extern u32 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_28[3];
extern u16 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_34;
extern u16 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_36;
extern u32 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_38[8];
extern u32 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_58;
extern u32 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_5C[4];
extern u8 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_6C;
extern u16 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_6E;
extern u32 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_70[39];
#else
#define fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_4 (*(u16 *)&GHOST_BSS.unk_17D0)
#define fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_6 (*(u16 *)&GHOST_BSS.unk_17D2)
#define fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_8 (*(u32 (*)[2])&GHOST_BSS.unk_17D4)
#define fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_10 (*(u32 *)&GHOST_BSS.unk_17DC)
#define fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_14 (*(u32 (*)[4])&GHOST_BSS.unk_17E0)
#define fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_24 (*(u8 *)&GHOST_BSS.unk_17F0)
#define fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_25 (*(u8 *)&GHOST_BSS.unk_17F1)
#define fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_26 (*(u16 *)&GHOST_BSS.unk_17F2)
#define fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_28 (*(u32 (*)[3])&GHOST_BSS.unk_17F4)
#define fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_34 (*(u16 *)&GHOST_BSS.unk_1800)
#define fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_36 (*(u16 *)&GHOST_BSS.arr_1802)
#define fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_38 (*(u32 (*)[8])((u8 *)&GHOST_BSS.arr_1802 + 0x2))
#define fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_58 (*(u32 *)&GHOST_BSS.unk_1824)
#define fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_5C (*(u32 (*)[4])&GHOST_BSS.arr_1828)
#define fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_6C (*(u8 *)&GHOST_BSS.unk_1838)
#define fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_6E (*(u16 *)&GHOST_BSS.unk_183A)
#define fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_70 (*(u32 (*)[39])&GHOST_BSS.unk_183C)
#endif
#pragma section code_type ".fzgxpool"
void fn_1_F0168_fzgx_bss_layout(void);
#pragma section code_type ".text"
extern struct { u32 w_0[18]; void *p_48[8]; u32 w_68[9]; void *p_8C[37]; u32 w_120[11]; void *p_14C[6]; u32 w_164[8]; void *p_184[6]; u32 w_19C[8]; void *p_1BC[6]; } fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358;
#ifdef __MWERKS__
extern u32 fn_1_F0168__fzgx_pool_data_lbl_1_data_3E52C[1];
#else
FZGX_OWNER(lbl_1_data_3E52C); /* the mode state the other handlers read */
#define fn_1_F0168__fzgx_pool_data_lbl_1_data_3E52C ((u32 *)lbl_1_data_3E52C__fzgx_owner)
#endif
extern u32 fn_1_F0168__fzgx_pool_data_lbl_1_data_3E530[63];
#ifdef __MWERKS__
extern u32 fn_1_F0168__fzgx_pool_data_lbl_1_data_3E62C[32];
#else
FZGX_OWNER(lbl_1_data_3E62C);
#define fn_1_F0168__fzgx_pool_data_lbl_1_data_3E62C ((u32 *)(lbl_1_data_3E62C__fzgx_owner + 0x0))
#endif
extern u32 fn_1_F0168__fzgx_pool_data_lbl_1_data_3E6AC[4];
#ifdef __MWERKS__
extern u32 fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358_364[4];
#else
FZGX_OWNER(lbl_1_data_3E6AC);
#define fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358_364 ((u32 *)(lbl_1_data_3E6AC__fzgx_owner + 0x10))
#endif
#ifdef __MWERKS__
extern u32 fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358_374[1];
#else
FZGX_OWNER(lbl_1_data_3E6AC);
#define fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358_374 ((u32 *)(lbl_1_data_3E6AC__fzgx_owner + 0x20))
#endif
#ifdef __MWERKS__
extern u32 fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358_378[5];
#else
FZGX_OWNER(lbl_1_data_3E6AC);
#define fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358_378 ((u32 *)(lbl_1_data_3E6AC__fzgx_owner + 0x24))
#endif
#ifdef __MWERKS__
extern u32 fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358_38C[8];
#else
FZGX_OWNER(lbl_1_data_3E6AC);
#define fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358_38C ((u32 *)(lbl_1_data_3E6AC__fzgx_owner + 0x38))
#endif
#pragma section code_type ".fzgxpool"
void fzgx_data_layout_lbl_1_data_3E358(void);
#pragma section code_type ".text"
void fn_1_F0168(void);
#ifdef __MWERKS__
extern u32 fn_1_F0508__fzgx_obj_lbl_1_bss_7B180[2];
#else
#define fn_1_F0508__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#endif
extern u8 fn_1_F0508__fzgx_pool_gap_7B188[0x13FC];
#ifdef __MWERKS__
extern u32 fn_1_F0508__fzgx_obj_lbl_1_bss_7C584[127];
#else
#define fn_1_F0508__fzgx_obj_lbl_1_bss_7C584 (*(uptr (*)[127])&GHOST_BSS.unk_1404[0])
#endif
#ifdef __MWERKS__
extern f32 *fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_1FC[5];
#else
#define fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_1FC (*(f32 * (*)[5])&GHOST_BSS.unk_1600[0])
#endif
#ifdef __MWERKS__
extern f32 *fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_210[5];
#else
#define fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_210 (*(f32 * (*)[5])&GHOST_BSS.unk_1614[0])
#endif
#ifdef __MWERKS__
extern f32 *fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_224[5];
#else
#define fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_224 (*(f32 * (*)[5])&GHOST_BSS.unk_1628[0])
#endif
#ifdef __MWERKS__
extern f32 *fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_238[5];
#else
#define fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_238 (*(f32 * (*)[5])&GHOST_BSS.unk_163C[0])
#endif
#ifdef __MWERKS__
extern u8 *fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_24C[5];
#else
#define fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_24C (*(u8 * (*)[5])&GHOST_BSS.unk_1650[0])
#endif
#ifdef __MWERKS__
extern s16 *fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_260[5];
#else
#define fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_260 (*(s16 * (*)[5])&GHOST_BSS.unk_1664[0])
#endif
#ifdef __MWERKS__
extern u8 *fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_274[5];
#else
#define fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_274 (*(u8 * (*)[5])&GHOST_BSS.unk_1678[0])
#endif
#ifdef __MWERKS__
extern u8 *fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_288[5];
#else
#define fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_288 (*(u8 * (*)[5])&GHOST_BSS.unk_168C[0])
#endif
#ifdef __MWERKS__
extern u16 *fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_29C[5];
#else
#define fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_29C (*(u16 * (*)[5])&GHOST_BSS.unk_16A0[0])
#endif
#ifdef __MWERKS__
extern GhostHeader *fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_2B0[5];
#else
#define fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_2B0 (*(GhostHeader * (*)[5])&GHOST_BSS.unk_16B4)
#endif
extern u32 fn_1_F0508__fzgx_pool_gap_7C848[0x21];
extern u8 fn_1_F0508__fzgx_pool_gap_7C8CC;
extern u8 fn_1_F0508__fzgx_pool_gap_7C8CD;
#ifdef __MWERKS__
extern u8 fn_1_F0508__fzgx_obj_lbl_1_bss_7C8CE;
#else
#define fn_1_F0508__fzgx_obj_lbl_1_bss_7C8CE (*(u8 *)&GHOST_BSS.unk_174E)
#endif
extern u8 fn_1_F0508__fzgx_pool_gap_7C8CF;
#ifdef __MWERKS__
extern u8 *fn_1_F0508__lbl_1_bss_7C8CE__fzgx_offset_2;
#else
#define fn_1_F0508__lbl_1_bss_7C8CE__fzgx_offset_2 (*(u8 **)&GHOST_BSS.unk_1750)
#endif
extern u32 fn_1_F0508__fzgx_pool_gap_7C8D4[0x1E];
#ifdef __MWERKS__
extern u32 fn_1_F0508__fzgx_obj_lbl_1_bss_7C94C;
extern u16 fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_4[5];
#else
#define fn_1_F0508__fzgx_obj_lbl_1_bss_7C94C (*(u32 *)&GHOST_BSS.unk_17CC)
#define fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_4 (*(u16 (*)[5])&GHOST_BSS.unk_17D0)
#endif
extern u16 fn_1_F0508__fzgx_pool_gap_7C95A;
extern u32 fn_1_F0508__fzgx_pool_gap_7C95C[0xC];
#ifdef __MWERKS__
extern u32 fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_40[5];
#else
#define fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_40 (*(u32 (*)[5])&GHOST_BSS.arr_180C)
#endif
extern u32 fn_1_F0508__fzgx_pool_gap_7C9A0;
#ifdef __MWERKS__
extern u32 fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_58[5];
#else
#define fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_58 (*(u32 (*)[5])&GHOST_BSS.unk_1824)
#endif
#pragma section code_type ".fzgxpool"
void fn_1_F0508_fzgx_bss_layout(void);
#pragma section code_type ".text"
#ifndef __MWERKS__
void fn_1_F0508_host_order(GhostHeader *hdr, GhostRec *rec);
#endif
static inline void fn_1_F0508_store_record(u32 idx, u32 i, GhostRec *rec) {
    u32 z;
    u32 y;
    u32 x;

    fn_1_F18C0(rec->unk_8, &x, &y, &z);
    fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_210[idx][i] = fn_1_F1650(&x);
    fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_224[idx][i] = fn_1_F1650(&y);
    fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_238[idx][i] = fn_1_F1650(&z);
    fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_24C[idx][i] = rec->unk_2;
    fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_260[idx][i] = rec->unk_4;
    fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_274[idx][i] = rec->unk_3;
    fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_288[idx][i] = rec->unk_1;
    fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_29C[idx][i] = rec->unk_6;
}
void fn_1_F0508(void);
#ifdef __MWERKS__
extern u32 fn_1_F0B5C__fzgx_obj_lbl_1_bss_7B180[2];
extern u32 fn_1_F0B5C__fzgx_obj_lbl_1_bss_7B188[2];
#else
#define fn_1_F0B5C__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#define fn_1_F0B5C__fzgx_obj_lbl_1_bss_7B188 (*(u32 (*)[2])&GHOST_BSS.unk_8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_F0B5C__lbl_1_bss_7B190[2];
#else
#define fn_1_F0B5C__lbl_1_bss_7B190 (*(u32 (*)[2])&GHOST_BSS.unk_10)
#endif
#ifdef __MWERKS__
extern s32 fn_1_F0B5C__lbl_1_bss_7B198;
#else
#define fn_1_F0B5C__lbl_1_bss_7B198 (*(s32 *)&GHOST_BSS.unk_18)
#endif
#ifdef __MWERKS__
extern u32 fn_1_F0B5C__lbl_1_bss_7B19C[2];
#else
#define fn_1_F0B5C__lbl_1_bss_7B19C (*(uptr (*)[2])&GHOST_BSS.unk_1C)
#endif
#ifdef __MWERKS__
extern u32 fn_1_F0B5C__fzgx_obj_lbl_1_bss_7B1A4[2];
extern u32 fn_1_F0B5C__fzgx_obj_lbl_1_bss_7B1AC[1270];
extern u32 fn_1_F0B5C__fzgx_obj_lbl_1_bss_7C584[127];
#else
#define fn_1_F0B5C__fzgx_obj_lbl_1_bss_7B1A4 (*(u32 (*)[2])&GHOST_BSS.unk_24)
#define fn_1_F0B5C__fzgx_obj_lbl_1_bss_7B1AC (*(u32 (*)[1270])&GHOST_BSS.arr_2C)
#define fn_1_F0B5C__fzgx_obj_lbl_1_bss_7C584 (*(uptr (*)[127])&GHOST_BSS.unk_1404[0])
#endif
#ifdef __MWERKS__
extern f32 *fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_1FC[5];
#else
#define fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_1FC (*(f32 * (*)[5])&GHOST_BSS.unk_1600[0])
#endif
#ifdef __MWERKS__
extern f32 *fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_210[5];
#else
#define fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_210 (*(f32 * (*)[5])&GHOST_BSS.unk_1614[0])
#endif
#ifdef __MWERKS__
extern f32 *fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_224[5];
#else
#define fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_224 (*(f32 * (*)[5])&GHOST_BSS.unk_1628[0])
#endif
#ifdef __MWERKS__
extern f32 *fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_238[5];
#else
#define fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_238 (*(f32 * (*)[5])&GHOST_BSS.unk_163C[0])
#endif
#ifdef __MWERKS__
extern u32 fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_24C[30];
#else
#define fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_24C (*(uptr (*)[30])&GHOST_BSS.unk_1650[0])
#endif
#ifdef __MWERKS__
extern u32 fn_1_F0B5C__lbl_1_bss_7C848[2];
#else
#define fn_1_F0B5C__lbl_1_bss_7C848 (*(u32 (*)[2])&GHOST_BSS.unk_16C8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_F0B5C__lbl_1_bss_7C850[3];
#else
#define fn_1_F0B5C__lbl_1_bss_7C850 (*(u32 (*)[3])&GHOST_BSS.unk_16D0)
#endif
#ifdef __MWERKS__
extern u32 fn_1_F0B5C__fzgx_obj_lbl_1_bss_7C85C[4];
#else
#define fn_1_F0B5C__fzgx_obj_lbl_1_bss_7C85C (*(u32 (*)[4])&GHOST_BSS.unk_16DC)
#endif
#ifdef __MWERKS__
extern f32 *fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_10[5];
#else
#define fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_10 (*(f32 * (*)[5])&GHOST_BSS.unk_16EC[0])
#endif
#ifdef __MWERKS__
extern f32 *fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_24[5];
#else
#define fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_24 (*(f32 * (*)[5])&GHOST_BSS.unk_1700[0])
#endif
#ifdef __MWERKS__
extern f32 *fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_38[5];
#else
#define fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_38 (*(f32 * (*)[5])&GHOST_BSS.unk_1714[0])
#endif
#ifdef __MWERKS__
extern u32 fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_4C[9];
extern u8 fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_70;
extern u8 fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_71;
extern u8 fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_72;
extern u32 fn_1_F0B5C__lbl_1_bss_7C8CE__fzgx_offset_2[2];
extern u8 fn_1_F0B5C__lbl_1_bss_7C8CE__fzgx_offset_A;
extern u8 fn_1_F0B5C__lbl_1_bss_7C8CE__fzgx_offset_B;
extern u16 fn_1_F0B5C__lbl_1_bss_7C8CE__fzgx_offset_C;
extern u32 fn_1_F0B5C__lbl_1_bss_7C8CE__fzgx_offset_E[14];
#else
#define fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_4C (*(uptr (*)[9])&GHOST_BSS.unk_1728[0])
#define fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_70 (*(u8 *)&GHOST_BSS.unk_174C)
#define fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_71 (*(u8 *)&GHOST_BSS.unk_174D)
#define fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_72 (*(u8 *)&GHOST_BSS.unk_174E)
#define fn_1_F0B5C__lbl_1_bss_7C8CE__fzgx_offset_2 (*(uptr (*)[2])&GHOST_BSS.unk_1750)
#define fn_1_F0B5C__lbl_1_bss_7C8CE__fzgx_offset_A (*(u8 *)&GHOST_BSS.unk_1758)
#define fn_1_F0B5C__lbl_1_bss_7C8CE__fzgx_offset_B (*(u8 *)((u8 *)&GHOST_BSS.unk_1758 + 0x1))
#define fn_1_F0B5C__lbl_1_bss_7C8CE__fzgx_offset_C (*(u16 *)((u8 *)&GHOST_BSS.unk_1758 + 0x2))
#define fn_1_F0B5C__lbl_1_bss_7C8CE__fzgx_offset_E (*(u32 (*)[14])&GHOST_BSS.unk_175C)
#endif
#ifdef __MWERKS__
extern u32 fn_1_F0B5C__lbl_1_bss_7C914[13];
#else
#define fn_1_F0B5C__lbl_1_bss_7C914 (*(uptr (*)[13])&GHOST_BSS.unk_1794[0])
#endif
#ifdef __MWERKS__
extern u32 fn_1_F0B5C__lbl_1_bss_7C948;
#else
#define fn_1_F0B5C__lbl_1_bss_7C948 (*(u32 *)&GHOST_BSS.unk_17C8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_F0B5C__lbl_1_bss_7C94C[13];
#else
#define fn_1_F0B5C__lbl_1_bss_7C94C (*(u32 (*)[13])&GHOST_BSS.unk_17CC)
#endif
#ifdef __MWERKS__
extern u16 fn_1_F0B5C__lbl_1_bss_7C94C__fzgx_offset_34[18];
extern s32 fn_1_F0B5C__lbl_1_bss_7C94C__fzgx_offset_58[5];
extern u32 fn_1_F0B5C__lbl_1_bss_7C94C__fzgx_offset_6C[40];
#else
#define fn_1_F0B5C__lbl_1_bss_7C94C__fzgx_offset_34 (*(u16 (*)[18])&GHOST_BSS.unk_1800)
#define fn_1_F0B5C__lbl_1_bss_7C94C__fzgx_offset_58 (*(s32 (*)[5])&GHOST_BSS.unk_1824)
#define fn_1_F0B5C__lbl_1_bss_7C94C__fzgx_offset_6C (*(u32 (*)[40])&GHOST_BSS.unk_1838)
#endif
#pragma section code_type ".fzgxpool"
void fn_1_F0B5C_fzgx_bss_layout(void);
#pragma section code_type ".text"
s32 fn_1_F0B5C(s32 i, V3 *out);
#ifdef __MWERKS__
extern u32 fn_1_F0D10__fzgx_obj_lbl_1_bss_7B180[2];
#else
#define fn_1_F0D10__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#endif
extern u8 fn_1_F0D10__fzgx_pool_gap_7B188[0x13FC];
#ifdef __MWERKS__
extern u32 fn_1_F0D10__fzgx_obj_lbl_1_bss_7C584[127];
#else
#define fn_1_F0D10__fzgx_obj_lbl_1_bss_7C584 (*(uptr (*)[127])&GHOST_BSS.unk_1404[0])
#endif
#ifdef __MWERKS__
extern f32 *fn_1_F0D10__lbl_1_bss_7C584__fzgx_offset_1FC[5];
#else
#define fn_1_F0D10__lbl_1_bss_7C584__fzgx_offset_1FC (*(f32 * (*)[5])&GHOST_BSS.unk_1600[0])
#endif
extern u8 fn_1_F0D10__fzgx_pool_gap_7C794[0xC8];
#ifdef __MWERKS__
extern u32 fn_1_F0D10__fzgx_obj_lbl_1_bss_7C85C[19];
#else
#define fn_1_F0D10__fzgx_obj_lbl_1_bss_7C85C (*(u32 (*)[19])&GHOST_BSS.unk_16DC)
#endif
#ifdef __MWERKS__
extern void *fn_1_F0D10__lbl_1_bss_7C85C__fzgx_offset_4C[5];
#else
#define fn_1_F0D10__lbl_1_bss_7C85C__fzgx_offset_4C (*(void * (*)[5])&GHOST_BSS.unk_1728[0])
#endif
extern u8 fn_1_F0D10__fzgx_pool_gap_7C8BC[0x90];
#ifdef __MWERKS__
extern u32 fn_1_F0D10__fzgx_obj_lbl_1_bss_7C94C[13];
extern u16 fn_1_F0D10__lbl_1_bss_7C94C__fzgx_offset_34[18];
extern s32 fn_1_F0D10__lbl_1_bss_7C94C__fzgx_offset_58[5];
#else
#define fn_1_F0D10__fzgx_obj_lbl_1_bss_7C94C (*(u32 (*)[13])&GHOST_BSS.unk_17CC)
#define fn_1_F0D10__lbl_1_bss_7C94C__fzgx_offset_34 (*(u16 (*)[18])&GHOST_BSS.unk_1800)
#define fn_1_F0D10__lbl_1_bss_7C94C__fzgx_offset_58 (*(s32 (*)[5])&GHOST_BSS.unk_1824)
#endif
#pragma section code_type ".fzgxpool"
void fn_1_F0D10_fzgx_bss_layout(void);
#pragma section code_type ".text"
s32 fn_1_F0D10(s32 i, void *mtx);
#include "dolphin/types.h"
extern u8 fn_1_3F114(void);
extern const f32 lbl_1_rodata_6BD0;
extern const f32 lbl_1_rodata_6CB8;
extern const f32 lbl_1_rodata_6B60;
extern const f32 lbl_1_rodata_6D34;
extern const f32 lbl_1_rodata_6D10;
typedef struct {
    u8 b0;
    s8 b1;
    u8 pad2[4];
    u16 h6;
    u8 pad8[8];
} GhostKey; /* File-scope objects in retail order. */
#ifdef __MWERKS__
extern u8 fn_1_F0E00__lbl_1_bss_7B180[0x8];
#else
#define fn_1_F0E00__lbl_1_bss_7B180 (*(u8 (*)[0x8])&GHOST_BSS.unk_0)
#endif
extern u8 fn_1_F0E00__fzgx_pool_lbl_1_bss_7B188[0x24];
#ifdef __MWERKS__
extern u8 fn_1_F0E00__lbl_1_bss_7B1AC[0x13D8];
#else
#define fn_1_F0E00__lbl_1_bss_7B1AC (*(u8 (*)[0x13D8])&GHOST_BSS.arr_2C)
#endif
#ifdef __MWERKS__
extern void *fn_1_F0E00__lbl_1_bss_7C584[127];
#else
#define fn_1_F0E00__lbl_1_bss_7C584 (*(void * (*)[127])&GHOST_BSS.unk_1404[0])
#endif
#ifdef __MWERKS__
extern f32 *fn_1_F0E00__lbl_1_bss_7C584__fzgx_offset_1FC[5];
#else
#define fn_1_F0E00__lbl_1_bss_7C584__fzgx_offset_1FC (*(f32 * (*)[5])&GHOST_BSS.unk_1600[0])
#endif
#ifdef __MWERKS__
extern u8 fn_1_F0E00__lbl_1_bss_7C584__fzgx_offset_210[0x78];
#else
#include "fzgx_interior.h"
#define fn_1_F0E00__lbl_1_bss_7C584__fzgx_offset_210 (*(u8 (*)[120])&GHOST_BSS.unk_1614[0])
#endif
#ifdef __MWERKS__
extern s8 *fn_1_F0E00__lbl_1_bss_7C584__fzgx_offset_288[5];
#else
#define fn_1_F0E00__lbl_1_bss_7C584__fzgx_offset_288 (*(s8 * (*)[5])&GHOST_BSS.unk_168C[0])
#endif
#ifdef __MWERKS__
extern u16 *fn_1_F0E00__lbl_1_bss_7C584__fzgx_offset_29C[5];
#else
#define fn_1_F0E00__lbl_1_bss_7C584__fzgx_offset_29C (*(u16 * (*)[5])&GHOST_BSS.unk_16A0[0])
#endif
extern u8 fn_1_F0E00__fzgx_pool_lbl_1_bss_7C584__fzgx_offset_2B0[0x30];
#ifdef __MWERKS__
extern GhostKey *fn_1_F0E00__lbl_1_bss_7C85C__fzgx_offset_8;
#else
#define fn_1_F0E00__lbl_1_bss_7C85C__fzgx_offset_8 (*(GhostKey * *)&GHOST_BSS.unk_16E4)
#endif
extern u8 fn_1_F0E00__fzgx_pool_lbl_1_bss_7C85C__fzgx_offset_C[0x118];
#ifdef __MWERKS__
extern u16 fn_1_F0E00__lbl_1_bss_7C94C__fzgx_offset_34[16];
extern u32 fn_1_F0E00__lbl_1_bss_7C94C__fzgx_offset_54;
extern u32 fn_1_F0E00__lbl_1_bss_7C94C__fzgx_offset_58[5];
#else
#include "fzgx_interior.h"
#define fn_1_F0E00__lbl_1_bss_7C94C__fzgx_offset_34 (*(u16 (*)[16])&GHOST_BSS.unk_1800)
#define fn_1_F0E00__lbl_1_bss_7C94C__fzgx_offset_54 (*(u32 *)&GHOST_BSS.unk_1820)
#define fn_1_F0E00__lbl_1_bss_7C94C__fzgx_offset_58 (*(u32 (*)[5])&GHOST_BSS.unk_1824)
#endif
extern u8 fn_1_F0E00__fzgx_pool_lbl_1_bss_7C94C__fzgx_offset_6C[0x2060];
#ifdef __MWERKS__
extern u32 fn_1_F0E00__lbl_1_bss_7EA00__fzgx_offset_18;
extern f32 fn_1_F0E00__lbl_1_bss_7EA00__fzgx_offset_1C;
extern f32 fn_1_F0E00__lbl_1_bss_7EA00__fzgx_offset_20;
extern s8 fn_1_F0E00__lbl_1_bss_7EA00__fzgx_offset_24;
#else
#include "fzgx_interior.h"
#define fn_1_F0E00__lbl_1_bss_7EA00__fzgx_offset_18 (*(uptr *)&GHOST_BSS.unk_3898)
#define fn_1_F0E00__lbl_1_bss_7EA00__fzgx_offset_1C (*(f32 *)&GHOST_BSS.unk_389C)
#define fn_1_F0E00__lbl_1_bss_7EA00__fzgx_offset_20 (*(f32 *)&GHOST_BSS.unk_38A0)
#define fn_1_F0E00__lbl_1_bss_7EA00__fzgx_offset_24 (*(s8 *)&GHOST_BSS.unk_38A4)
#endif
#pragma section code_type ".fzgxpool"
void fn_1_F0E00_fzgx_bss_layout(void);
#pragma section code_type ".text"
s32 fn_1_F0E00(s32 idx, s32 *out);
#undef tbl
#ifdef __MWERKS__
extern u32 lbl_1_bss_7EA38[159];
#else
#define lbl_1_bss_7EA38 (*(u32 (*)[159])&GHOST_BSS.unk_38B8)
#endif
#ifdef __MWERKS__
extern uptr lbl_1_bss_7C914[13];
#else
#define lbl_1_bss_7C914 (*(uptr (*)[13])&GHOST_BSS.unk_1794[0])
#endif
void fn_1_F1300(u32 count, GhostVec4 *records, const u8 *xbytes,
                const s16 *values, const u8 *zbytes);
void fn_1_F143C(fn_1_F143C_FnObject *obj, s32 index, const f32 *a, const f32 *b, void *arg5);
u32 fn_1_F1588(void);
f32 fn_1_F1650(const u32 *value);
s32 fn_1_F17B4(const void *value);
void ghost_pack_bits(u32 *out, const u32 *x, const u32 *y, const u32 *z);
void fn_1_F18C0(const u32 *in, u32 *x, u32 *y, u32 *z);
void fn_1_F190C(s32 unused);
void fn_1_F1950(void);
void fn_1_F1960(u32 arg0, void *arg1, u32 arg2);
static inline void fn_1_F1A24_read(u8 *bss, void *buf, u32 addr, u32 len) {
    ARQRequest work;
    u32 old;

    old = ARQGetChunkSize();
    ARQSetChunkSize(len);
    *(u32 *)(bss + GHOST_OFS(unk_3B7C)) = 0;
    while (ARGetDMAStatus() != 0) {
    }
    DCInvalidateRange(buf, len);
    ARQPostRequest(&work, 1, 1, 1, addr, (uptr)buf, len, (ARQCallback)fn_1_F1950);
    // The completion flag is set asynchronously by fn_1_F1950.
    while (*(volatile s32 *)(bss + GHOST_OFS(unk_3B7C)) == 0) {
    }
    ARQSetChunkSize(old);
}
void fn_1_F1A24(void);
#ifdef __MWERKS__
extern u32 lbl_1_bss_7C848[2];
#else
#define lbl_1_bss_7C848 (*(u32 (*)[2])&GHOST_BSS.unk_16C8)
#endif
void fn_1_F1B78(u32 value);
u8 fn_1_F1B84(void);
u32 fn_1_F1B94(void);
#ifdef __MWERKS__
extern u32 fn_1_F1C54__fzgx_obj_lbl_1_bss_7B180[2];
extern u32 fn_1_F1C54__fzgx_obj_lbl_1_bss_7B188[2];
#else
#define fn_1_F1C54__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#define fn_1_F1C54__fzgx_obj_lbl_1_bss_7B188 (*(u32 (*)[2])&GHOST_BSS.unk_8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_F1C54__lbl_1_bss_7B190[2];
#else
#define fn_1_F1C54__lbl_1_bss_7B190 (*(u32 (*)[2])&GHOST_BSS.unk_10)
#endif
#ifdef __MWERKS__
extern s32 fn_1_F1C54__lbl_1_bss_7B198;
#else
#define fn_1_F1C54__lbl_1_bss_7B198 (*(s32 *)&GHOST_BSS.unk_18)
#endif
#ifdef __MWERKS__
extern u32 fn_1_F1C54__lbl_1_bss_7B19C__fzgx_offset_0;
#else
#define fn_1_F1C54__lbl_1_bss_7B19C__fzgx_offset_0 (*(uptr *)&GHOST_BSS.unk_1C)
#endif
#ifdef __MWERKS__
extern s32 fn_1_F1C54__lbl_1_bss_7B19C__fzgx_offset_4;
#else
#define fn_1_F1C54__lbl_1_bss_7B19C__fzgx_offset_4 (*(s32 *)&GHOST_BSS.unk_20)
#endif
#ifdef __MWERKS__
extern u32 fn_1_F1C54__fzgx_obj_lbl_1_bss_7B1A4[2];
extern u32 fn_1_F1C54__fzgx_obj_lbl_1_bss_7B1AC[1270];
extern u32 fn_1_F1C54__fzgx_obj_lbl_1_bss_7C584[177];
extern u32 fn_1_F1C54__lbl_1_bss_7C848__fzgx_offset_0;
extern u8 fn_1_F1C54__lbl_1_bss_7C848__fzgx_offset_4;
extern u8 fn_1_F1C54__lbl_1_bss_7C848__fzgx_offset_5;
extern u16 fn_1_F1C54__lbl_1_bss_7C848__fzgx_offset_6;
#else
#define fn_1_F1C54__fzgx_obj_lbl_1_bss_7B1A4 (*(u32 (*)[2])&GHOST_BSS.unk_24)
#define fn_1_F1C54__fzgx_obj_lbl_1_bss_7B1AC (*(u32 (*)[1270])&GHOST_BSS.arr_2C)
#define fn_1_F1C54__fzgx_obj_lbl_1_bss_7C584 (*(uptr (*)[177])&GHOST_BSS.unk_1404[0])
#define fn_1_F1C54__lbl_1_bss_7C848__fzgx_offset_0 (*(u32 *)&GHOST_BSS.unk_16C8)
#define fn_1_F1C54__lbl_1_bss_7C848__fzgx_offset_4 (*(u8 *)&GHOST_BSS.unk_16CC)
#define fn_1_F1C54__lbl_1_bss_7C848__fzgx_offset_5 (*(u8 *)&GHOST_BSS.pad_16CD)
#define fn_1_F1C54__lbl_1_bss_7C848__fzgx_offset_6 (*(u16 *)((u8 *)&GHOST_BSS.pad_16CD + 0x1))
#endif
#ifdef __MWERKS__
extern u32 fn_1_F1C54__lbl_1_bss_7C850[3];
#else
#define fn_1_F1C54__lbl_1_bss_7C850 (*(u32 (*)[3])&GHOST_BSS.unk_16D0)
#endif
#ifdef __MWERKS__
extern u32 fn_1_F1C54__fzgx_obj_lbl_1_bss_7C85C[28];
extern u8 fn_1_F1C54__lbl_1_bss_7C85C__fzgx_offset_70;
extern u8 fn_1_F1C54__lbl_1_bss_7C85C__fzgx_offset_71;
extern u8 fn_1_F1C54__lbl_1_bss_7C85C__fzgx_offset_72;
extern u8 fn_1_F1C54__lbl_1_bss_7C8CE__fzgx_offset_1;
extern u32 fn_1_F1C54__lbl_1_bss_7C8CE__fzgx_offset_2[17];
#else
#define fn_1_F1C54__fzgx_obj_lbl_1_bss_7C85C (*(u32 (*)[28])&GHOST_BSS.unk_16DC)
#define fn_1_F1C54__lbl_1_bss_7C85C__fzgx_offset_70 (*(u8 *)&GHOST_BSS.unk_174C)
#define fn_1_F1C54__lbl_1_bss_7C85C__fzgx_offset_71 (*(u8 *)&GHOST_BSS.unk_174D)
#define fn_1_F1C54__lbl_1_bss_7C85C__fzgx_offset_72 (*(u8 *)&GHOST_BSS.unk_174E)
#define fn_1_F1C54__lbl_1_bss_7C8CE__fzgx_offset_1 (*(u8 *)&GHOST_BSS.pad_174F)
#define fn_1_F1C54__lbl_1_bss_7C8CE__fzgx_offset_2 (*(uptr (*)[17])&GHOST_BSS.unk_1750)
#endif
#ifdef __MWERKS__
extern u32 fn_1_F1C54__lbl_1_bss_7C914[13];
#else
#define fn_1_F1C54__lbl_1_bss_7C914 (*(uptr (*)[13])&GHOST_BSS.unk_1794[0])
#endif
#ifdef __MWERKS__
extern u32 fn_1_F1C54__lbl_1_bss_7C948;
#else
#define fn_1_F1C54__lbl_1_bss_7C948 (*(u32 *)&GHOST_BSS.unk_17C8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_F1C54__lbl_1_bss_7C94C[67];
#else
#define fn_1_F1C54__lbl_1_bss_7C94C (*(u32 (*)[67])&GHOST_BSS.unk_17CC)
#endif
#ifdef __MWERKS__
extern u32 fn_1_F1C54__lbl_1_bss_7CA58[2020];
#else
#define fn_1_F1C54__lbl_1_bss_7CA58 (*(u32 (*)[2020])&GHOST_BSS.arr_18D8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_F1C54__fzgx_obj_lbl_1_bss_7E9E8[6];
#else
#define fn_1_F1C54__fzgx_obj_lbl_1_bss_7E9E8 (*(u32 (*)[6])&GHOST_BSS.arr_3868)
#endif
#ifdef __MWERKS__
extern u32 fn_1_F1C54__lbl_1_bss_7EA00[14];
#else
#define fn_1_F1C54__lbl_1_bss_7EA00 (*(u32 (*)[14])&GHOST_BSS.unk_3880)
#endif
#ifdef __MWERKS__
extern u32 fn_1_F1C54__lbl_1_bss_7EA38[159];
#else
#define fn_1_F1C54__lbl_1_bss_7EA38 (*(u32 (*)[159])&GHOST_BSS.unk_38B8)
#endif
#ifdef __MWERKS__
extern u32 fn_1_F1C54__fzgx_obj_lbl_1_bss_7ECB4[18];
extern u32 fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_0;
extern u8 fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_4[1][0x11];
extern u8 fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_15;
extern u16 fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_16;
extern u32 fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_18[17];
#else
#define fn_1_F1C54__fzgx_obj_lbl_1_bss_7ECB4 (*(u32 (*)[18])&GHOST_BSS.unk_3B34)
#define fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_0 (*(u32 *)&GHOST_BSS.unk_3B7C)
#define fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_4 (*(u8 (*)[1][17])&GHOST_BSS.arr_3B80)
#define fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_15 (*(u8 *)((u8 *)&GHOST_BSS.arr_3B80 + 0x11))
#define fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_16 (*(u16 *)((u8 *)&GHOST_BSS.arr_3B80 + 0x12))
#define fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_18 (*(u32 (*)[17])((u8 *)&GHOST_BSS.arr_3B80 + 0x14))
#endif
#pragma section code_type ".fzgxpool"
void fn_1_F1C54_fzgx_bss_layout(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
void fn_1_F1C54_fzgx_string_layout(void);
#pragma section code_type ".text"
u8 *fn_1_F1C54(s32 index);
#ifdef __MWERKS__
extern u32 lbl_1_bss_7C948;
#else
#define lbl_1_bss_7C948 (*(u32 *)&GHOST_BSS.unk_17C8)
#endif
u32 fn_1_F1D60(void);
void fn_1_F1D70(void);
void fn_1_F1D8C(s32 index);
void fn_1_F1E30(s32 index);
void fn_1_F1ED0(s32 index);
u32 ghost_test_flag(s32 index);
void fn_1_F2008(s32 arg);
u32 ghost_test_record_flag0(s32 arg);
void ghost_set_record_flag1(s32 arg);
u32 fn_1_F210C(s32 arg);
void ghost_set_record_flag2(s32 arg);
s32 fn_1_F21B8(s32 arg);
void fn_1_F220C(s32 arg);
s32 fn_1_F2280(s32 arg);
#ifdef __MWERKS__
extern u32 lbl_1_bss_7B190[2];
#else
#define lbl_1_bss_7B190 (*(u32 (*)[2])&GHOST_BSS.unk_10)
#endif
u32 fn_1_F22D4(void);
s16 fn_1_F22E4(s32 arg);
u32 fn_1_F2338(s32 value, u32 target);
#ifdef __MWERKS__
extern u32 lbl_1_bss_7ED58[158];
#else
#define lbl_1_bss_7ED58 (*(u32 (*)[158])&GHOST_BSS.unk_3BD8)
#endif
void fn_1_F23D8(void);
typedef struct {
    u32 unk_0;
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[0x7C - 0x8];
    GhostVec unk_7C;
    u8 pad_88[0xEC - 0x88];
    u8 unk_EC[0x14C - 0xEC];
    u8 unk_14C[0x200 - 0x14C];
    f32 unk_200;
    u8 pad_204[0x224 - 0x204];
    f32 unk_224;
    u8 pad_228[0x475 - 0x228];
    u8 unk_475;
    u8 pad_476[0x620 - 0x476];
} GhostCamera;
typedef struct {
    f32 m[3][4];
} GhostMtx; /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
extern u32 fn_1_F23E8__fzgx_obj_lbl_1_bss_7B180[2];
#else
#define fn_1_F23E8__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#endif
extern u8 fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_8[0x1600 - 0x8];
#ifdef __MWERKS__
extern uptr fn_1_F23E8__lbl_1_bss_7C584__fzgx_offset_1FC;
#else
#define fn_1_F23E8__lbl_1_bss_7C584__fzgx_offset_1FC (*(uptr *)&GHOST_BSS.unk_1600[0])
#endif
extern u8 fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1604[0x10];
#ifdef __MWERKS__
extern uptr fn_1_F23E8__lbl_1_bss_7C584__fzgx_offset_210;
#else
#define fn_1_F23E8__lbl_1_bss_7C584__fzgx_offset_210 (*(uptr *)&GHOST_BSS.unk_1614[0])
#endif
extern u8 fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1618[0x10];
#ifdef __MWERKS__
extern uptr fn_1_F23E8__lbl_1_bss_7C584__fzgx_offset_224;
#else
#define fn_1_F23E8__lbl_1_bss_7C584__fzgx_offset_224 (*(uptr *)&GHOST_BSS.unk_1628[0])
#endif
extern u8 fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_162C[0x10];
#ifdef __MWERKS__
extern uptr fn_1_F23E8__lbl_1_bss_7C584__fzgx_offset_238;
#else
#define fn_1_F23E8__lbl_1_bss_7C584__fzgx_offset_238 (*(uptr *)&GHOST_BSS.unk_163C[0])
#endif
extern u8 fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1640[0x88];
#ifdef __MWERKS__
extern s32 fn_1_F23E8__lbl_1_bss_7C848__fzgx_offset_0;
#else
#define fn_1_F23E8__lbl_1_bss_7C848__fzgx_offset_0 (*(s32 *)&GHOST_BSS.unk_16C8)
#endif
extern u8 fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_16CC[0x20];
#ifdef __MWERKS__
extern uptr fn_1_F23E8__lbl_1_bss_7C85C__fzgx_offset_10;
#else
#define fn_1_F23E8__lbl_1_bss_7C85C__fzgx_offset_10 (*(uptr *)&GHOST_BSS.unk_16EC[0])
#endif
extern u8 fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_16F0[0x10];
#ifdef __MWERKS__
extern uptr fn_1_F23E8__lbl_1_bss_7C85C__fzgx_offset_24;
#else
#define fn_1_F23E8__lbl_1_bss_7C85C__fzgx_offset_24 (*(uptr *)&GHOST_BSS.unk_1700[0])
#endif
extern u8 fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1704[0x10];
#ifdef __MWERKS__
extern uptr fn_1_F23E8__lbl_1_bss_7C85C__fzgx_offset_38;
#else
#define fn_1_F23E8__lbl_1_bss_7C85C__fzgx_offset_38 (*(uptr *)&GHOST_BSS.unk_1714[0])
#endif
extern u8 fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1718[0x10];
#ifdef __MWERKS__
extern uptr fn_1_F23E8__lbl_1_bss_7C85C__fzgx_offset_4C;
#else
#define fn_1_F23E8__lbl_1_bss_7C85C__fzgx_offset_4C (*(uptr *)&GHOST_BSS.unk_1728[0])
#endif
extern u8 fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_172C[0x68];
#ifdef __MWERKS__
extern fn_1_F23E8_GhostEntry *fn_1_F23E8__lbl_1_bss_7C914__fzgx_offset_0;
#else
#define fn_1_F23E8__lbl_1_bss_7C914__fzgx_offset_0 (*(fn_1_F23E8_GhostEntry * *)&GHOST_BSS.unk_1794[0])
#endif
extern u8 fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1798[0x8C];
#ifdef __MWERKS__
extern s32 fn_1_F23E8__lbl_1_bss_7C94C__fzgx_offset_58;
#else
#define fn_1_F23E8__lbl_1_bss_7C94C__fzgx_offset_58 (*(s32 *)&GHOST_BSS.unk_1824)
#endif
extern u8 fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1828[0x19C8 - 0x1828];
#ifdef __MWERKS__
extern GhostCamera fn_1_F23E8__lbl_1_bss_7CA58__fzgx_offset_F0[4];
#else
#define fn_1_F23E8__lbl_1_bss_7CA58__fzgx_offset_F0 (*(GhostCamera (*)[4])&GHOST_BSS.arr_19C8)
#endif
extern u8 fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_3248[0x3BD8 - 0x3248];
#ifdef __MWERKS__
extern s32 fn_1_F23E8__lbl_1_bss_7ED58__fzgx_offset_0;
#else
#define fn_1_F23E8__lbl_1_bss_7ED58__fzgx_offset_0 (*(s32 *)&GHOST_BSS.unk_3BD8)
#endif
#pragma section code_type ".fzgxpool"
void fn_1_F23E8_fzgx_bss_layout(void);
#pragma section code_type ".text"
#define ghostCameras fn_1_F23E8__lbl_1_bss_7CA58__fzgx_offset_F0
#define ghostEntry fn_1_F23E8__lbl_1_bss_7C914__fzgx_offset_0
#undef ghostFrame  /* the reader block's host macro (ghostFrame, ghostTimer) is not this block's object */
#undef ghostTimer
#define ghostFrame fn_1_F23E8__lbl_1_bss_7C94C__fzgx_offset_58
#define ghostTimer fn_1_F23E8__lbl_1_bss_7ED58__fzgx_offset_0
extern const f32 lbl_1_rodata_6D54; /* 120.0f */
extern const f32 lbl_1_rodata_6D58; /* 0.34f */
void fn_1_F23E8(void);
#undef ghostCameras
#undef ghostEntry
#undef ghostFrame
#undef ghostTimer
u32 fn_1_F2740(u32 a, u32 b);

/* fzgx:begin fn_1_EF0A0 */
void fn_1_EF0A0(void) {
}
/* fzgx:end fn_1_EF0A0 */

/* fzgx:begin fn_1_EF0A4 */
void fn_1_EF0A4(void) {
}
/* fzgx:end fn_1_EF0A4 */

/* fzgx:begin fn_1_EF484 */
void fn_1_EF484(void) {
}
/* fzgx:end fn_1_EF484 */

/* fzgx:begin fn_1_EF488 */
#ifdef __MWERKS__
#else
#define lbl_1_bss_7EA00 (*(u8 (*)[56])&GHOST_BSS.unk_3880)
#endif
void fn_1_EF488(void) {
    fn_1_EE530();
    if (!fn_1_B7C00()) {
        fn_1_B9BE0();
        fn_1_B9DE8((fn_1_EF4F8_Obj_1_bss_7ECB4 *)&lbl_1_bss_7ECB4);
        lbl_1_bss_7ECB4.unk_0 = 4;
        lbl_1_bss_7ECB4.unk_4 = 9;
        lbl_1_bss_7EA00[0] = 0;
        lbl_1_data_3E52C = 13;
    }
}
/* fzgx:end fn_1_EF488 */

/* fzgx:begin fn_1_EF4F4 */
void fn_1_EF4F4(void) {
}
/* fzgx:end fn_1_EF4F4 */

/* fzgx:begin fn_1_EF5DC */
void fn_1_EF5DC(void) {
}
/* fzgx:end fn_1_EF5DC */

/* fzgx:begin fn_1_EF764 */
void fn_1_EF764(void) {
}
/* fzgx:end fn_1_EF764 */

/* fzgx:begin fn_1_EF85C */
void fn_1_EF85C(void) {
}
/* fzgx:end fn_1_EF85C */

/* fzgx:begin fn_1_EF920 */
void fn_1_EF920(void) {
}
/* fzgx:end fn_1_EF920 */

/* fzgx:begin fn_1_EF978 */
void fn_1_EF978(void) {
}
/* fzgx:end fn_1_EF978 */

/* fzgx:begin fn_1_EFA18 */
void fn_1_EFA18(void) {
}
/* fzgx:end fn_1_EFA18 */

/* fzgx:begin fn_1_EFA1C */
void fn_1_EFA1C(void) {
    fn_1_EE530();
    lbl_1_data_3E52C = lbl_1_data_3E538;
}
/* fzgx:end fn_1_EFA1C */

/* fzgx:begin fn_1_EFA4C */
void fn_1_EFA4C(void) {
}
/* fzgx:end fn_1_EFA4C */

/* fzgx:begin ghost_reset */
void ghost_reset(void) {
    lbl_1_bss_7C85C__fzgx_offset_72 = 0;
    lbl_1_data_3E52C = -1;
    fn_1_F1D70();
}
/* fzgx:end ghost_reset */

/* fzgx:begin fn_1_EFA88 */
void fn_1_EFA88(void) {
}
/* fzgx:end fn_1_EFA88 */

/* fzgx:begin fn_1_F0164 */
void fn_1_F0164(void) {
}
/* fzgx:end fn_1_F0164 */

/* fzgx:begin fn_1_EB074 */
#ifdef __MWERKS__
#else
#define lbl_1_bss_7C94C (*(u32 (*)[67])&GHOST_BSS.unk_17CC)
#endif
void fn_1_EB074(u32 value) {
    lbl_1_bss_7C94C[0] = value;
}
/* fzgx:end fn_1_EB074 */
