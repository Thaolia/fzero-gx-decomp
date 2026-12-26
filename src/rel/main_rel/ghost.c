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
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: retail loads lbl_1_bss_7ECB4 into r3 for these calls, but
 * the definition takes no parameter */
extern void fn_1_BC29C(void *unused);
#define GHOST_BC29C_CALL(arg) fn_1_BC29C(arg)
#else
extern void fn_1_BC29C(void);
#define GHOST_BC29C_CALL(arg) fn_1_BC29C()
#endif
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
#include "version.h"
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: see font_color.h */
extern void fn_1_49514(u32 *);
#endif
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

/* fzgx:begin fn_1_E9680 */
void fn_1_E9680(void) {
    u8* base = (u8*)&lbl_1_bss_7B180;
    uptr* p0;
    uptr* p1;
    uptr* p2;
    uptr* p3;
    uptr* p4;
    uptr* p5;
    uptr* p6;
    uptr* p7;
    uptr* p8;
    uptr* p9;
    int i;

    fn_80008BEC(base + GHOST_OFS(arr_2C), 0, 0x13d8);
    fn_80008BEC(base + GHOST_OFS(unk_1404[0]), 0, GHOST_SIZE(unk_1404));

    p0 = (uptr*)(base + GHOST_OFS(unk_1600[0]));
    p1 = (uptr*)(base + GHOST_OFS(unk_1614[0]));
    p2 = (uptr*)(base + GHOST_OFS(unk_1628[0]));
    p3 = (uptr*)(base + GHOST_OFS(unk_163C[0]));
    p4 = (uptr*)(base + GHOST_OFS(unk_1650[0]));
    p5 = (uptr*)(base + GHOST_OFS(unk_1664[0]));
    p6 = (uptr*)(base + GHOST_OFS(unk_1678[0]));
    p7 = (uptr*)(base + GHOST_OFS(unk_168C[0]));
    p8 = (uptr*)(base + GHOST_OFS(unk_16A0[0]));
    p9 = (uptr*)(base + GHOST_OFS(unk_16B4));

    for (i = 5; i != 0; i--) {
        *p0++ = 0;
        *p1++ = 0;
        *p2++ = 0;
        *p3++ = 0;
        *p4++ = 0;
        *p5++ = 0;
        *p6++ = 0;
        *p7++ = 0;
        *p8++ = 0;
        *p9++ = 0;
    }

    *(s32*)(base + GHOST_OFS(unk_16C8)) = -1;
    *(u8*)(base + GHOST_OFS(unk_16CC)) = 0xff;
    *(u32*)(base + GHOST_OFS(unk_16D0)) = 0;
}
/* fzgx:end fn_1_E9680 */

/* fzgx:begin fn_1_E9770 */
/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; the fzgx_pool_gap_ objects span the retail objects in between, which this function does not touch */
#ifdef __MWERKS__
u32 fn_1_E9680__fzgx_obj_lbl_1_bss_7B180[2];
u32 fn_1_E9680__fzgx_obj_lbl_1_bss_7B188;
u32 fn_1_E9680__lbl_1_bss_7B188__fzgx_offset_4;
u32 fn_1_E9680__fzgx_obj_lbl_1_bss_7B190;
#else
#define fn_1_E9680__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#define fn_1_E9680__fzgx_obj_lbl_1_bss_7B188 (*(u32 *)&GHOST_BSS.unk_8)
#define fn_1_E9680__lbl_1_bss_7B188__fzgx_offset_4 (*(u32 *)&GHOST_BSS.unk_C)
#define fn_1_E9680__fzgx_obj_lbl_1_bss_7B190 (*(u32 *)&GHOST_BSS.unk_10)
#endif
u8 fn_1_E9680__fzgx_pool_gap_7B194[0x8];
#ifdef __MWERKS__
u32 fn_1_E9680__fzgx_obj_lbl_1_bss_7B19C;
#else
#define fn_1_E9680__fzgx_obj_lbl_1_bss_7B19C (*(uptr *)&GHOST_BSS.unk_1C)
#endif
#ifdef __MWERKS__
u32 fn_1_E9680__lbl_1_bss_7B19C__fzgx_offset_4;
#else
#define fn_1_E9680__lbl_1_bss_7B19C__fzgx_offset_4 (*(u32 *)&GHOST_BSS.unk_20)
#endif
u8 fn_1_E9680__fzgx_pool_gap_7B1A4[0x13E0];
#ifdef __MWERKS__
u32 fn_1_E9680__fzgx_obj_lbl_1_bss_7C584;
#else
#define fn_1_E9680__fzgx_obj_lbl_1_bss_7C584 (*(uptr *)&GHOST_BSS.unk_1404[0])
#endif
u8 fn_1_E9680__fzgx_pool_gap_7C588[0x2AC];
#ifdef __MWERKS__
void *fn_1_E9680__lbl_1_bss_7C584__fzgx_offset_2B0[5];
#else
#define fn_1_E9680__lbl_1_bss_7C584__fzgx_offset_2B0 (*(void * (*)[5])&GHOST_BSS.unk_16B4)
#endif
#ifdef __MWERKS__
s32 fn_1_E9680__fzgx_obj_lbl_1_bss_7C848;
u8 fn_1_E9680__lbl_1_bss_7C848__fzgx_offset_4;
#else
#define fn_1_E9680__fzgx_obj_lbl_1_bss_7C848 (*(s32 *)&GHOST_BSS.unk_16C8)
#define fn_1_E9680__lbl_1_bss_7C848__fzgx_offset_4 (*(u8 *)&GHOST_BSS.unk_16CC)
#endif
u8 fn_1_E9680__fzgx_pool_gap_7C84D;
u8 fn_1_E9680__fzgx_pool_gap_7C84E;
u8 fn_1_E9680__fzgx_pool_gap_7C84F;
#ifdef __MWERKS__
u32 fn_1_E9680__fzgx_obj_lbl_1_bss_7C850;
u32 fn_1_E9680__lbl_1_bss_7C850__fzgx_offset_4;
u32 fn_1_E9680__lbl_1_bss_7C850__fzgx_offset_8;
u32 fn_1_E9680__fzgx_obj_lbl_1_bss_7C85C;
u8 fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_4;
#else
#define fn_1_E9680__fzgx_obj_lbl_1_bss_7C850 (*(u32 *)&GHOST_BSS.unk_16D0)
#define fn_1_E9680__lbl_1_bss_7C850__fzgx_offset_4 (*(u32 *)&GHOST_BSS.unk_16D4)
#define fn_1_E9680__lbl_1_bss_7C850__fzgx_offset_8 (*(u32 *)&GHOST_BSS.unk_16D8)
#define fn_1_E9680__fzgx_obj_lbl_1_bss_7C85C (*(u32 *)&GHOST_BSS.unk_16DC)
#define fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_4 (*(u8 *)&GHOST_BSS.unk_16E0)
#endif
u8 fn_1_E9680__fzgx_pool_gap_7C861;
u8 fn_1_E9680__fzgx_pool_gap_7C862;
u8 fn_1_E9680__fzgx_pool_gap_7C863;
#ifdef __MWERKS__
void *fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_8;
#else
#define fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_8 (*(void * *)&GHOST_BSS.unk_16E4)
#endif
#ifdef __MWERKS__
void *fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_C;
#else
#define fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_C (*(void * *)&GHOST_BSS.unk_16E8)
#endif
#ifdef __MWERKS__
u32 fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_10[5];
u32 fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_24[5];
u32 fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_38[5];
u32 fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_4C[5];
s32 fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_60;
s32 fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_64;
uptr fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_68;
uptr fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_6C;
u8 fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_70;
u8 fn_1_E9680__fzgx_obj_lbl_1_bss_7C8CD;
u8 fn_1_E9680__fzgx_obj_lbl_1_bss_7C8CE;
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
u8 fn_1_E9680__fzgx_pool_gap_7C8CF;
#ifdef __MWERKS__
void *fn_1_E9680__lbl_1_bss_7C8CE__fzgx_offset_2;
#else
#define fn_1_E9680__lbl_1_bss_7C8CE__fzgx_offset_2 (GHOST_BSS.unk_1750)
#endif
#ifdef __MWERKS__
u8 fn_1_E9680__lbl_1_bss_7C8CE__fzgx_offset_6;
#else
#define fn_1_E9680__lbl_1_bss_7C8CE__fzgx_offset_6 (*(u8 *)&GHOST_BSS.unk_1754)
#endif
u8 fn_1_E9680__fzgx_pool_gap_7C8D5;
u8 fn_1_E9680__fzgx_pool_gap_7C8D6;
u8 fn_1_E9680__fzgx_pool_gap_7C8D7;
#ifdef __MWERKS__
u8 fn_1_E9680__lbl_1_bss_7C8CE__fzgx_offset_A[0x3C];
#else
#define fn_1_E9680__lbl_1_bss_7C8CE__fzgx_offset_A (*(u8 (*)[60])&GHOST_BSS.unk_1758)
#endif
#ifdef __MWERKS__
u8 fn_1_E9680__fzgx_obj_lbl_1_bss_7C914[0x14];
#else
#define fn_1_E9680__fzgx_obj_lbl_1_bss_7C914 (*(u8 (*)[sizeof(GHOST_BSS.unk_1794)])&GHOST_BSS.unk_1794)
#endif
#ifdef __MWERKS__
u8 fn_1_E9680__lbl_1_bss_7C914__fzgx_offset_14[0x14];
#else
#define fn_1_E9680__lbl_1_bss_7C914__fzgx_offset_14 (*(u8 (*)[sizeof(GHOST_BSS.unk_17A8)])&GHOST_BSS.unk_17A8)
#endif
#ifdef __MWERKS__
u32 fn_1_E9680__lbl_1_bss_7C914__fzgx_offset_28;
#else
#define fn_1_E9680__lbl_1_bss_7C914__fzgx_offset_28 (*(u32 *)&GHOST_BSS.unk_17BC)
#endif
#ifdef __MWERKS__
u32 fn_1_E9680__lbl_1_bss_7C914__fzgx_offset_2C;
#else
#define fn_1_E9680__lbl_1_bss_7C914__fzgx_offset_2C (*(u32 *)&GHOST_BSS.unk_17C0)
#endif
#ifdef __MWERKS__
u32 fn_1_E9680__lbl_1_bss_7C914__fzgx_offset_30;
#else
#define fn_1_E9680__lbl_1_bss_7C914__fzgx_offset_30 (*(u32 *)&GHOST_BSS.unk_17C4)
#endif
#ifdef __MWERKS__
u32 fn_1_E9680__fzgx_obj_lbl_1_bss_7C948;
u32 fn_1_E9680__fzgx_obj_lbl_1_bss_7C94C;
#else
#define fn_1_E9680__fzgx_obj_lbl_1_bss_7C948 (*(u32 *)&GHOST_BSS.unk_17C8)
#define fn_1_E9680__fzgx_obj_lbl_1_bss_7C94C (*(u32 *)&GHOST_BSS.unk_17CC)
#endif

/* the retail TU's .data objects this function uses, at their retail offsets; its strings follow at 0x3E62C */
#ifdef __MWERKS__
u8 fn_1_E9680__fzgx_obj_lbl_1_data_3E358[0xC] = {1};
#else
FZGX_OWNER(lbl_1_data_3E358);
#define fn_1_E9680__fzgx_obj_lbl_1_data_3E358 (*(u8 (*)[12])(lbl_1_data_3E358__fzgx_owner + 0x0))
#endif
u8 fn_1_E9680__fzgx_pool_gap_3E364[0x5C] = {1};
char fn_1_E9680__fzgx_pool_data_3E3C0[0xC] = "ghost00.bin";
char fn_1_E9680__fzgx_pool_data_3E3CC[0xC] = "ghost01.bin";
char fn_1_E9680__fzgx_pool_data_3E3D8[0xC] = "ghost02.bin";
char *fn_1_E9680__fzgx_pool_data_3E3E4[3] = {fn_1_E9680__fzgx_pool_data_3E3C0, fn_1_E9680__fzgx_pool_data_3E3CC, fn_1_E9680__fzgx_pool_data_3E3D8};
u8 fn_1_E9680__fzgx_pool_gap_3E3F0[VERSION_SELECT(0x13C, 0x13C, 0x110)] = {1};
#ifdef __MWERKS__
s32 fn_1_E9680__fzgx_obj_lbl_1_data_3E52C = 1;
s32 fn_1_E9680__fzgx_obj_lbl_1_data_3E530 = 1;
s16 fn_1_E9680__lbl_1_data_3E530__fzgx_offset_4 = 1;
#else
FZGX_OWNER(lbl_1_data_3E52C);
#define fn_1_E9680__fzgx_obj_lbl_1_data_3E52C (*(s32 *)(lbl_1_data_3E52C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_data_3E530);
#define fn_1_E9680__fzgx_obj_lbl_1_data_3E530 (*(s32 *)(lbl_1_data_3E530__fzgx_owner + 0x0))
#define fn_1_E9680__lbl_1_data_3E530__fzgx_offset_4 (*(s16 *)(lbl_1_data_3E530__fzgx_owner + 0x4))
#endif
s16 fn_1_E9680__fzgx_pool_gap_3E536 = 1;
u8 fn_1_E9680__fzgx_pool_gap_3E538[0xF4] = {1};

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_E9770_fzgx_bss_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fn_1_E9680__fzgx_obj_lbl_1_bss_7B180[0];
    s = fn_1_E9680__fzgx_obj_lbl_1_bss_7B188;
    s = fn_1_E9680__lbl_1_bss_7B188__fzgx_offset_4;
    s = fn_1_E9680__fzgx_obj_lbl_1_bss_7B190;
    s = fn_1_E9680__fzgx_pool_gap_7B194[0];
    s = fn_1_E9680__fzgx_obj_lbl_1_bss_7B19C;
    s = fn_1_E9680__lbl_1_bss_7B19C__fzgx_offset_4;
    s = fn_1_E9680__fzgx_pool_gap_7B1A4[0];
    s = fn_1_E9680__fzgx_obj_lbl_1_bss_7C584;
    s = fn_1_E9680__fzgx_pool_gap_7C588[0];
    s = (uptr)fn_1_E9680__lbl_1_bss_7C584__fzgx_offset_2B0[0];
    s = fn_1_E9680__fzgx_obj_lbl_1_bss_7C848;
    s = fn_1_E9680__lbl_1_bss_7C848__fzgx_offset_4;
    s = fn_1_E9680__fzgx_pool_gap_7C84D;
    s = fn_1_E9680__fzgx_pool_gap_7C84E;
    s = fn_1_E9680__fzgx_pool_gap_7C84F;
    s = fn_1_E9680__fzgx_obj_lbl_1_bss_7C850;
    s = fn_1_E9680__lbl_1_bss_7C850__fzgx_offset_4;
    s = fn_1_E9680__lbl_1_bss_7C850__fzgx_offset_8;
    s = fn_1_E9680__fzgx_obj_lbl_1_bss_7C85C;
    s = fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_4;
    s = fn_1_E9680__fzgx_pool_gap_7C861;
    s = fn_1_E9680__fzgx_pool_gap_7C862;
    s = fn_1_E9680__fzgx_pool_gap_7C863;
    s = (uptr)fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_8;
    s = (uptr)fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_C;
    s = fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_10[0];
    s = fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_24[0];
    s = fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_38[0];
    s = fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_4C[0];
    s = fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_60;
    s = fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_64;
    s = fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_68;
    s = fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_6C;
    s = fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_70;
    s = fn_1_E9680__fzgx_obj_lbl_1_bss_7C8CD;
    s = fn_1_E9680__fzgx_obj_lbl_1_bss_7C8CE;
    s = fn_1_E9680__fzgx_pool_gap_7C8CF;
    s = (uptr)fn_1_E9680__lbl_1_bss_7C8CE__fzgx_offset_2;
    s = fn_1_E9680__lbl_1_bss_7C8CE__fzgx_offset_6;
    s = fn_1_E9680__fzgx_pool_gap_7C8D5;
    s = fn_1_E9680__fzgx_pool_gap_7C8D6;
    s = fn_1_E9680__fzgx_pool_gap_7C8D7;
    s = fn_1_E9680__lbl_1_bss_7C8CE__fzgx_offset_A[0];
    s = fn_1_E9680__fzgx_obj_lbl_1_bss_7C914[0];
    s = fn_1_E9680__lbl_1_bss_7C914__fzgx_offset_14[0];
    s = fn_1_E9680__lbl_1_bss_7C914__fzgx_offset_28;
    s = fn_1_E9680__lbl_1_bss_7C914__fzgx_offset_2C;
    s = fn_1_E9680__lbl_1_bss_7C914__fzgx_offset_30;
    s = fn_1_E9680__fzgx_obj_lbl_1_bss_7C948;
    s = fn_1_E9680__fzgx_obj_lbl_1_bss_7C94C;
    s = fn_1_E9680__fzgx_obj_lbl_1_data_3E358[0];
    s = fn_1_E9680__fzgx_pool_gap_3E364[0];
    s = fn_1_E9680__fzgx_pool_data_3E3C0[0];
    s = fn_1_E9680__fzgx_pool_data_3E3CC[0];
    s = fn_1_E9680__fzgx_pool_data_3E3D8[0];
    s = (uptr)fn_1_E9680__fzgx_pool_data_3E3E4[0];
    s = fn_1_E9680__fzgx_pool_gap_3E3F0[0];
    s = fn_1_E9680__fzgx_obj_lbl_1_data_3E52C;
    s = fn_1_E9680__fzgx_obj_lbl_1_data_3E530;
    s = fn_1_E9680__lbl_1_data_3E530__fzgx_offset_4;
    s = fn_1_E9680__fzgx_pool_gap_3E536;
    s = fn_1_E9680__fzgx_pool_gap_3E538[0];
}
#pragma section code_type ".text"

void fn_1_E9770(uptr a, uptr b, u8 race_type, u8 course) {
    LoadFile file1;
    LoadFile file2;
    char path1[0x100];
    char path2[0x100];
    s32 size;
    int i;
    s16 mode;

    mode = lbl_1_bss_960;
    fn_1_E9680__lbl_1_bss_7C850__fzgx_offset_4 = 0;
    fn_1_E9680__lbl_1_bss_7C850__fzgx_offset_8 = 0;
    if ((mode != 9 || fn_1_E9680__fzgx_obj_lbl_1_bss_7C848 == -1) && race_type != 2 && race_type != 10) {
        fn_1_E9680__fzgx_obj_lbl_1_bss_7B188 = 0;
        return;
    }
    if (mode == 9) {
        fn_1_E9680__fzgx_obj_lbl_1_bss_7C85C = fn_80008E84(fn_1_3F8C0());
    }
    fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_4 = course;
    fn_1_E9680__fzgx_obj_lbl_1_bss_7B188 = 1;
    fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_8 = (void *)fn_1_4630(lbl_801A6410[0], 0x119400, "ghost.c", VERSION_SELECT(0x229, 0x229, 0x22A));
    fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_C = (void *)fn_1_4630(lbl_801A6410[0], 0x1C200, "ghost.c", VERSION_SELECT(0x22A, 0x22A, 0x22B));
    for (i = 0; i < 5; i++) {
        fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_10[i] = 0;
        fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_24[i] = 0;
        fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_38[i] = 0;
        fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_4C[i] = 0;
    }
    fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_60 = 0;
    fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_64 = 0;
    fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_68 = a;
    fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_6C = b;
    fn_1_435C(a);
    fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_60 = fn_1_3F8C("GhostCalc", (void *)fn_1_E9BA8, 0, 0x1D);
    fn_1_435C(b);
    fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_64 = fn_1_3F8C("GhostDisp", (void *)fn_1_E9C68, 0, 0x1A);
    fn_1_E9680__fzgx_obj_lbl_1_bss_7B190 = 0;
    fn_1_E9680__fzgx_obj_lbl_1_data_3E530 = -1;
    fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_70 = 0;
    fn_1_E9680__fzgx_obj_lbl_1_bss_7C8CD = 0;
    if (fn_1_E9680__fzgx_obj_lbl_1_bss_7C848 >= 0) {
        fn_1_E9680__lbl_1_bss_7C584__fzgx_offset_2B0[0] = (void *)fn_1_4630(lbl_801A6410[0], 0x3EA8, "ghost.c", VERSION_SELECT(0x25E, 0x25E, 0x25F));
        sprintf(path1, "story_ghost/%s", fn_1_E9680__fzgx_pool_data_3E3E4[fn_1_E9680__fzgx_obj_lbl_1_bss_7C848]);
        OSReport("StoryGhost : %s  %d\n", path1, DVDConvertPathToEntrynum(path1));
        if (fn_1_45730(path1, &file1) != 0) {
            fn_1_E9680__fzgx_obj_lbl_1_bss_7C8CE++;
            size = (fn_1_45B2C(&file1) + 0x1F) & ~0x1F;
            fn_1_E9680__lbl_1_bss_7C8CE__fzgx_offset_2 = (void *)fn_1_4630(lbl_801A6410[0], (u32)size, "ghost.c", VERSION_SELECT(0x264, 0x264, 0x265));
            DCFlushRange(fn_1_E9680__lbl_1_bss_7C8CE__fzgx_offset_2, size + 0x20);
            fn_1_458A0(&file1, fn_1_E9680__lbl_1_bss_7C8CE__fzgx_offset_2, size, 0);
            fn_1_45850(&file1);
            fn_1_F0508();
        }
    }
    if (fn_1_E9680__lbl_1_bss_7C848__fzgx_offset_4 != 0xFF) {
        fn_1_E9680__lbl_1_bss_7C584__fzgx_offset_2B0[fn_1_E9680__fzgx_obj_lbl_1_bss_7C8CE - 1] =
            (void *)fn_1_4630(lbl_801A6410[0], 0x3EA8, "ghost.c", VERSION_SELECT(0x27A, 0x27A, 0x27B));
        sprintf(path2, "./staff_ghost/ghost%d.dat", fn_1_E9680__lbl_1_bss_7C848__fzgx_offset_4);
        if (fn_1_45730(path2, &file2) != 0) {
            size = (fn_1_45B2C(&file2) + 0x1F) & ~0x1F;
            fn_1_E9680__lbl_1_bss_7C8CE__fzgx_offset_2 = (void *)fn_1_4630(lbl_801A6410[0], (u32)size, "ghost.c", VERSION_SELECT(0x27E, 0x27E, 0x27F));
            DCFlushRange(fn_1_E9680__lbl_1_bss_7C8CE__fzgx_offset_2, size + 0x20);
            fn_1_458A0(&file2, fn_1_E9680__lbl_1_bss_7C8CE__fzgx_offset_2, size, 0);
            fn_1_45850(&file2);
            fn_1_F0508();
        } else {
            fn_1_E9680__fzgx_obj_lbl_1_bss_7C8CE--;
            fn_1_F1D8C(0);
        }
    }
    fn_1_F1A24();
    if (fn_1_E9680__lbl_1_bss_7C8CE__fzgx_offset_6 != 0) {
        fn_1_E9680__fzgx_obj_lbl_1_data_3E52C = 0xE;
    } else if (fn_1_E9680__lbl_1_bss_7C848__fzgx_offset_4 != 0xFF || fn_1_E9680__fzgx_obj_lbl_1_bss_7C848 >= 0) {
        fn_1_E9680__fzgx_obj_lbl_1_data_3E52C = 0x10;
    }
    fn_80008BEC(fn_1_E9680__lbl_1_bss_7C8CE__fzgx_offset_A, 0, 0x3C);
    fn_80008BEC(fn_1_E9680__fzgx_obj_lbl_1_bss_7C914, 0, sizeof(fn_1_E9680__fzgx_obj_lbl_1_bss_7C914));
    fn_80008BEC(fn_1_E9680__lbl_1_bss_7C914__fzgx_offset_14, 0, sizeof(fn_1_E9680__lbl_1_bss_7C914__fzgx_offset_14));
    fn_1_E9680__lbl_1_bss_7C914__fzgx_offset_28 = 0;
    fn_1_E9680__lbl_1_bss_7B19C__fzgx_offset_4 = 0;
    fn_1_E9680__lbl_1_bss_7C914__fzgx_offset_2C = 1;
    fn_1_E9680__lbl_1_bss_7C914__fzgx_offset_30 = 0;
    fn_1_E9680__fzgx_obj_lbl_1_bss_7C948 = 1;
    if (lbl_1_bss_960 == 9) {
        fn_80008E84(fn_1_E9680__fzgx_obj_lbl_1_bss_7C85C);
    }
    fn_1_E9680__fzgx_obj_lbl_1_bss_7C94C = 1;
    fn_1_E9680__lbl_1_bss_7B188__fzgx_offset_4 = 0;
    fn_1_E9680__lbl_1_data_3E530__fzgx_offset_4 = -1;
}
/* fzgx:end fn_1_E9770 */

/* fzgx:begin fn_1_E9BA8 */
typedef void (*GhostHandler)(void);

static struct { u32 w_0[18]; void *p_48[8]; u32 w_68[9]; void *p_8C[3]; } fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_gap_0 = {  /* fzgx-allow: A1 measured pool bytes and bindings */
    {0x4F564552, 0x54414B45, 0x00000000, 0x4A554D50, 0x00000000, 0x454E454D, 0x59484954, 0x00000000, 0x57414C4C, 0x48495400, 0x53494445, 0x42595349, 0x44450000, 0x53544152, 0x54000000, 0x474F414C, 0x00000000, 0x4C415000},
    {lbl_1_data_3E358__fzgx_offset_0, lbl_1_data_3E364__fzgx_offset_0, lbl_1_data_3E36C__fzgx_offset_0, lbl_1_data_3E378__fzgx_offset_0, lbl_1_data_3E380__fzgx_offset_0, lbl_1_data_3E38C__fzgx_offset_0, lbl_1_data_3E394__fzgx_offset_0, lbl_1_data_3E39C__fzgx_offset_0},
    {0x67686F73, 0x7430302E, 0x62696E00, 0x67686F73, 0x7430312E, 0x62696E00, 0x67686F73, 0x7430322E, 0x62696E00},
    {lbl_1_data_3E3C0__fzgx_offset_0, lbl_1_data_3E3CC__fzgx_offset_0, lbl_1_data_3E3D8__fzgx_offset_0}
};
#ifdef __MWERKS__
static GhostHandler fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_handlers[17] = {(GhostHandler)fn_1_ECDFC__fzgx_offset_0, (GhostHandler)fn_1_ECE04__fzgx_offset_0, (GhostHandler)fn_1_ECF88__fzgx_offset_0, (GhostHandler)fn_1_EE3F4__fzgx_offset_0, (GhostHandler)fn_1_EEB44__fzgx_offset_0, (GhostHandler)fn_1_EF5DC__fzgx_offset_0, (GhostHandler)fn_1_EF764__fzgx_offset_0, (GhostHandler)fn_1_EF85C__fzgx_offset_0, (GhostHandler)fn_1_EF920__fzgx_offset_0, (GhostHandler)fn_1_EF978__fzgx_offset_0, (GhostHandler)fn_1_EFA18__fzgx_offset_0, (GhostHandler)fn_1_EF0A4__fzgx_offset_0, (GhostHandler)fn_1_EF484__fzgx_offset_0, (GhostHandler)fn_1_EF4F4__fzgx_offset_0, (GhostHandler)fn_1_EFA88__fzgx_offset_0, (GhostHandler)fn_1_EFA4C__fzgx_offset_0, (GhostHandler)fn_1_F0164__fzgx_offset_0}; /* fzgx-allow: A1 measured pool bytes and bindings */
#else
/* table A of retail (lbl_1_data_3E358 + 0x98): the 17 per-frame logic handlers (ECDFC, ECE04, ..., EEB44 at 4, ...), the last 17
 * of the 20 pointers of lbl_1_data_3E3E4. Table B (lbl_1_data_3E434) is the display table fn_1_E9C68 indexes. */
#include "rel/main_rel/data/lbl_1_data_3E3E4.h"
#define fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_handlers ((GhostHandler *)((u8 *)&lbl_1_data_3E3E4 + 3 * sizeof(void *)))
#endif
#if VERSION != VERSION_JPN
static struct { void *p_0[17]; u32 w_44[11]; void *p_70[6]; u32 w_88[8]; void *p_A8[6]; u32 w_C0[8]; void *p_E0[6]; } fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_gap_DC = {  /* fzgx-allow: A1 measured pool bytes and bindings */
    {fn_1_ECE00__fzgx_offset_0, fn_1_ECF68__fzgx_offset_0, fn_1_ED540__fzgx_offset_0, fn_1_EE530__fzgx_offset_0, fn_1_EF0A0__fzgx_offset_0, fn_1_EF5E0__fzgx_offset_0, fn_1_EF768__fzgx_offset_0, fn_1_EF860__fzgx_offset_0, fn_1_EF924__fzgx_offset_0, fn_1_EF97C__fzgx_offset_0, fn_1_EFA1C__fzgx_offset_0, fn_1_EF0A8__fzgx_offset_0, fn_1_EF488__fzgx_offset_0, fn_1_EF4F8__fzgx_offset_0, fn_1_EFA8C__fzgx_offset_0, ghost_reset__fzgx_offset_0, fn_1_F0168__fzgx_offset_0},
    {0x4F726967, 0x696E616C, 0x204D6163, 0x68696E65, 0x00000000, 0x00000000, 0x8349838A, 0x83578369, 0x838B837D, 0x83568393, 0x00000000},
    {lbl_1_data_3E478__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E490__fzgx_offset_0},
    {0x53746166, 0x66204768, 0x6F737400, 0x8358835E, 0x83628374, 0x8353815B, 0x83588367, 0x00000000},
    {lbl_1_data_3E4BC__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E4C8__fzgx_offset_0},
    {0x53454C45, 0x43542047, 0x484F5354, 0x00000000, 0x47484F53, 0x54205345, 0x4C454354, 0x00000000},
    {lbl_1_data_3E4F4__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E504__fzgx_offset_0}
};
#else
static u32 fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_gap_1_jp[0xF8 / 4 - 11] = { 1 };  /* GFZJ01: 0x2C fewer bytes */
#endif
#ifdef __MWERKS__
static s32 fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_current = 0xFFFFFFFF; /* fzgx-allow: A1 measured pool bytes and bindings */
static s32 fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_pending[2] = {0xFFFFFFFF, 0xFFFF0000}; /* fzgx-allow: A1 measured pool bytes and bindings */
#else
/* the mode state the handlers and fn_1_EB080 write: lbl_1_data_3E52C (current) and lbl_1_data_3E530 */
#define fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_current (*(s32 *)&lbl_1_data_3E52C)
#define fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_pending (*(s32 (*)[2])lbl_1_data_3E530__fzgx_owner)
#endif

void fn_1_E9BA8(void) {
    
    s32 next;
    if ((s32)lbl_1_bss_7B188 == 0) return;
    if (fn_1_4C10() != 0) return;
    if (lbl_1_bss_960 == 9) {
        lbl_1_bss_7C85C.unk_0 = ((u32)fn_80008E84(fn_1_3F8C0()));
    }
    next = fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_pending[0];
    if (next >= 0) {
        fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_current = next;
        fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_pending[0] = -1;
    }
    if (fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_current >= 0) {
        fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_handlers[fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_current]();
    }
    if (lbl_1_bss_960 == 9) {
        fn_80008E84(lbl_1_bss_7C85C.unk_0);
    }
}
/* fzgx:end fn_1_E9BA8 */

/* fzgx:begin fn_1_E9C68 */
// Updates the active physics callback and refreshes its associated state.
void fn_1_E9C68(void) {
    u32 value;

    if ((s32)lbl_1_bss_7B188 == 0) {
        return;
    }

    if (lbl_1_bss_960 == 9) {
        value = ((u32)fn_80008E84(fn_1_3F8C0()));
        lbl_1_bss_7C85C.unk_0 = value;
    }

    if ((s32)lbl_1_data_3E52C >= 0) {
        ((void (**)(void))lbl_1_data_3E434)[lbl_1_data_3E52C]();
    }

    if (lbl_1_bss_960 == 9) {
        fn_80008E84(lbl_1_bss_7C85C.unk_0);
    }
}
/* fzgx:end fn_1_E9C68 */

/* fzgx:begin fn_1_E9CFC */
/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; the fzgx_pool_gap_ objects span the retail objects in between, which this function does not touch */
#ifdef __MWERKS__
u32 fn_1_E9CFC__fzgx_obj_lbl_1_bss_7B180[2];
s32 fn_1_E9CFC__fzgx_obj_lbl_1_bss_7B188;
u32 fn_1_E9CFC__lbl_1_bss_7B188__fzgx_offset_4;
u32 fn_1_E9CFC__fzgx_obj_lbl_1_bss_7B190;
#else
#define fn_1_E9CFC__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#define fn_1_E9CFC__fzgx_obj_lbl_1_bss_7B188 (*(s32 *)&GHOST_BSS.unk_8)
#define fn_1_E9CFC__lbl_1_bss_7B188__fzgx_offset_4 (*(u32 *)&GHOST_BSS.unk_C)
#define fn_1_E9CFC__fzgx_obj_lbl_1_bss_7B190 (*(u32 *)&GHOST_BSS.unk_10)
#endif
u8 fn_1_E9CFC__fzgx_pool_gap_7B194[0x18];
#ifdef __MWERKS__
u8 fn_1_E9CFC__fzgx_obj_lbl_1_bss_7B1AC[0x7F][0x28];
u32 fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C584;
#else
#define fn_1_E9CFC__fzgx_obj_lbl_1_bss_7B1AC (*(u8 (*)[127][40])&GHOST_BSS.arr_2C)
#define fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C584 (*(uptr *)&GHOST_BSS.unk_1404[0])
#endif
u8 fn_1_E9CFC__fzgx_pool_gap_7C588[0x1F8];
#ifdef __MWERKS__
void *fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_1FC[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_1FC (*(void * (*)[5])&GHOST_BSS.unk_1600[0])
#endif
#ifdef __MWERKS__
void *fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_210[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_210 (*(void * (*)[5])&GHOST_BSS.unk_1614[0])
#endif
#ifdef __MWERKS__
void *fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_224[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_224 (*(void * (*)[5])&GHOST_BSS.unk_1628[0])
#endif
#ifdef __MWERKS__
void *fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_238[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_238 (*(void * (*)[5])&GHOST_BSS.unk_163C[0])
#endif
#ifdef __MWERKS__
void *fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_24C[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_24C (*(void * (*)[5])&GHOST_BSS.unk_1650[0])
#endif
#ifdef __MWERKS__
void *fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_260[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_260 (*(void * (*)[5])&GHOST_BSS.unk_1664[0])
#endif
#ifdef __MWERKS__
void *fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_274[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_274 (*(void * (*)[5])&GHOST_BSS.unk_1678[0])
#endif
#ifdef __MWERKS__
void *fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_288[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_288 (*(void * (*)[5])&GHOST_BSS.unk_168C[0])
#endif
#ifdef __MWERKS__
void *fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_29C[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_29C (*(void * (*)[5])&GHOST_BSS.unk_16A0[0])
#endif
#ifdef __MWERKS__
void *fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_2B0[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_2B0 (*(void * (*)[5])&GHOST_BSS.unk_16B4)
#endif
#ifdef __MWERKS__
s32 fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C848;
u8 fn_1_E9CFC__lbl_1_bss_7C848__fzgx_offset_4;
#else
#define fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C848 (*(s32 *)&GHOST_BSS.unk_16C8)
#define fn_1_E9CFC__lbl_1_bss_7C848__fzgx_offset_4 (*(u8 *)&GHOST_BSS.unk_16CC)
#endif
u8 fn_1_E9CFC__fzgx_pool_gap_7C84D;
u8 fn_1_E9CFC__fzgx_pool_gap_7C84E;
u8 fn_1_E9CFC__fzgx_pool_gap_7C84F;
#ifdef __MWERKS__
u8 fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C850[0xC];
u32 fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C85C;
u32 fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_4;
#else
#define fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C850 (*(u8 (*)[12])&GHOST_BSS.unk_16D0)
#define fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C85C (*(u32 *)&GHOST_BSS.unk_16DC)
#define fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_4 (*(u32 *)&GHOST_BSS.unk_16E0)
#endif
#ifdef __MWERKS__
void *fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_8;
#else
#define fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_8 (*(void * *)&GHOST_BSS.unk_16E4)
#endif
#ifdef __MWERKS__
void *fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_C;
#else
#define fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_C (*(void * *)&GHOST_BSS.unk_16E8)
#endif
#ifdef __MWERKS__
void *fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_10[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_10 (*(void * (*)[5])&GHOST_BSS.unk_16EC[0])
#endif
#ifdef __MWERKS__
void *fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_24[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_24 (*(void * (*)[5])&GHOST_BSS.unk_1700[0])
#endif
#ifdef __MWERKS__
void *fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_38[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_38 (*(void * (*)[5])&GHOST_BSS.unk_1714[0])
#endif
#ifdef __MWERKS__
void *fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_4C[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_4C (*(void * (*)[5])&GHOST_BSS.unk_1728[0])
#endif
#ifdef __MWERKS__
s32 fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_60;
s32 fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_64;
uptr fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_68;
uptr fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_6C;
u8 fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_70;
u8 fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C8CD;
u8 fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C8CE;
#else
#define fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_60 (*(s32 *)&GHOST_BSS.unk_173C)
#define fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_64 (*(s32 *)&GHOST_BSS.unk_1740)
#define fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_68 (*(uptr *)&GHOST_BSS.unk_1744)
#define fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_6C (*(uptr *)&GHOST_BSS.unk_1748)
#define fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_70 (*(u8 *)&GHOST_BSS.unk_174C)
#define fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C8CD (*(u8 *)&GHOST_BSS.unk_174D)
#define fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C8CE (*(u8 *)&GHOST_BSS.unk_174E)
#endif
u8 fn_1_E9CFC__fzgx_pool_gap_7C8CF;
u8 fn_1_E9CFC__fzgx_pool_gap_7C8D0[4];
#ifdef __MWERKS__
u8 fn_1_E9CFC__lbl_1_bss_7C8CE__fzgx_offset_6;
#else
#define fn_1_E9CFC__lbl_1_bss_7C8CE__fzgx_offset_6 (*(u8 *)&GHOST_BSS.unk_1754)
#endif
u8 fn_1_E9CFC__fzgx_pool_gap_7C8D5;
u8 fn_1_E9CFC__fzgx_pool_gap_7C8D6;
u8 fn_1_E9CFC__fzgx_pool_gap_7C8D7;
u8 fn_1_E9CFC__fzgx_pool_gap_7C8D8[0x3C];
#ifdef __MWERKS__
Car *fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C914[5];
#else
#define fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C914 (*(Car * (*)[5])&GHOST_BSS.unk_1794[0])
#endif
#ifdef __MWERKS__
void *fn_1_E9CFC__lbl_1_bss_7C914__fzgx_offset_14[5];
#else
#define fn_1_E9CFC__lbl_1_bss_7C914__fzgx_offset_14 (*(void * (*)[5])&GHOST_BSS.unk_17A8[0])
#endif
#ifdef __MWERKS__
u32 fn_1_E9CFC__lbl_1_bss_7C914__fzgx_offset_28;
#else
#define fn_1_E9CFC__lbl_1_bss_7C914__fzgx_offset_28 (*(u32 *)&GHOST_BSS.unk_17BC)
#endif
#ifdef __MWERKS__
u32 fn_1_E9CFC__lbl_1_bss_7C914__fzgx_offset_2C;
#else
#define fn_1_E9CFC__lbl_1_bss_7C914__fzgx_offset_2C (*(u32 *)&GHOST_BSS.unk_17C0)
#endif
#ifdef __MWERKS__
u32 fn_1_E9CFC__lbl_1_bss_7C914__fzgx_offset_30;
#else
#define fn_1_E9CFC__lbl_1_bss_7C914__fzgx_offset_30 (*(u32 *)&GHOST_BSS.unk_17C4)
#endif
#ifdef __MWERKS__
u32 fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C948;
u32 fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C94C;
s16 fn_1_E9CFC__lbl_1_bss_7C94C__fzgx_offset_4[5];
#else
#define fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C948 (*(u32 *)&GHOST_BSS.unk_17C8)
#define fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C94C (*(u32 *)&GHOST_BSS.unk_17CC)
#define fn_1_E9CFC__lbl_1_bss_7C94C__fzgx_offset_4 (*(s16 (*)[5])&GHOST_BSS.unk_17D0)
#endif
s16 fn_1_E9CFC__fzgx_pool_gap_7C95A;
#ifdef __MWERKS__
u32 fn_1_E9CFC__lbl_1_bss_7C94C__fzgx_offset_10[5];
u8 fn_1_E9CFC__lbl_1_bss_7C94C__fzgx_offset_24[5][3];
#else
#define fn_1_E9CFC__lbl_1_bss_7C94C__fzgx_offset_10 (*(u32 (*)[5])&GHOST_BSS.unk_17DC)
#define fn_1_E9CFC__lbl_1_bss_7C94C__fzgx_offset_24 (*(u8 (*)[5][3])&GHOST_BSS.unk_17F0)
#endif

/* the retail TU's .data objects this function uses, at their retail offsets; its strings follow at 0x3E62C */
#ifdef __MWERKS__
u8 fn_1_E9CFC__fzgx_obj_lbl_1_data_3E358[0xC] = {1};
#else
FZGX_OWNER(lbl_1_data_3E358);
#define fn_1_E9CFC__fzgx_obj_lbl_1_data_3E358 (*(u8 (*)[12])(lbl_1_data_3E358__fzgx_owner + 0x0))
#endif
u8 fn_1_E9CFC__fzgx_pool_gap_3E364[VERSION_SELECT(0x1C8, 0x1C8, 0x19C)] = {1};
#ifdef __MWERKS__
s32 fn_1_E9CFC__fzgx_obj_lbl_1_data_3E52C = 1;
s32 fn_1_E9CFC__fzgx_obj_lbl_1_data_3E530 = 1;
s16 fn_1_E9CFC__lbl_1_data_3E530__fzgx_offset_4 = 1;
#else
FZGX_OWNER(lbl_1_data_3E52C);
#define fn_1_E9CFC__fzgx_obj_lbl_1_data_3E52C (*(s32 *)(lbl_1_data_3E52C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_data_3E530);
#define fn_1_E9CFC__fzgx_obj_lbl_1_data_3E530 (*(s32 *)(lbl_1_data_3E530__fzgx_owner + 0x0))
#define fn_1_E9CFC__lbl_1_data_3E530__fzgx_offset_4 (*(s16 *)(lbl_1_data_3E530__fzgx_owner + 0x4))
#endif
s16 fn_1_E9CFC__fzgx_pool_gap_3E536 = 1;
u8 fn_1_E9CFC__fzgx_pool_gap_3E538[0xF4] = {1};

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_E9CFC_fzgx_bss_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fn_1_E9CFC__fzgx_obj_lbl_1_bss_7B180[0];
    s = fn_1_E9CFC__fzgx_obj_lbl_1_bss_7B188;
    s = fn_1_E9CFC__lbl_1_bss_7B188__fzgx_offset_4;
    s = fn_1_E9CFC__fzgx_obj_lbl_1_bss_7B190;
    s = fn_1_E9CFC__fzgx_pool_gap_7B194[0];
    s = fn_1_E9CFC__fzgx_obj_lbl_1_bss_7B1AC[0][0];
    s = fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C584;
    s = fn_1_E9CFC__fzgx_pool_gap_7C588[0];
    s = (uptr)fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_1FC[0];
    s = (uptr)fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_210[0];
    s = (uptr)fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_224[0];
    s = (uptr)fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_238[0];
    s = (uptr)fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_24C[0];
    s = (uptr)fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_260[0];
    s = (uptr)fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_274[0];
    s = (uptr)fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_288[0];
    s = (uptr)fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_29C[0];
    s = (uptr)fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_2B0[0];
    s = fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C848;
    s = fn_1_E9CFC__lbl_1_bss_7C848__fzgx_offset_4;
    s = fn_1_E9CFC__fzgx_pool_gap_7C84D;
    s = fn_1_E9CFC__fzgx_pool_gap_7C84E;
    s = fn_1_E9CFC__fzgx_pool_gap_7C84F;
    s = fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C850[0];
    s = fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C85C;
    s = fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_4;
    s = (uptr)fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_8;
    s = (uptr)fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_C;
    s = (uptr)fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_10[0];
    s = (uptr)fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_24[0];
    s = (uptr)fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_38[0];
    s = (uptr)fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_4C[0];
    s = fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_60;
    s = fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_64;
    s = fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_68;
    s = fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_6C;
    s = fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_70;
    s = fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C8CD;
    s = fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C8CE;
    s = fn_1_E9CFC__fzgx_pool_gap_7C8CF;
    s = fn_1_E9CFC__fzgx_pool_gap_7C8D0[0];
    s = fn_1_E9CFC__lbl_1_bss_7C8CE__fzgx_offset_6;
    s = fn_1_E9CFC__fzgx_pool_gap_7C8D5;
    s = fn_1_E9CFC__fzgx_pool_gap_7C8D6;
    s = fn_1_E9CFC__fzgx_pool_gap_7C8D7;
    s = fn_1_E9CFC__fzgx_pool_gap_7C8D8[0];
    s = (uptr)fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C914[0];
    s = (uptr)fn_1_E9CFC__lbl_1_bss_7C914__fzgx_offset_14[0];
    s = fn_1_E9CFC__lbl_1_bss_7C914__fzgx_offset_28;
    s = fn_1_E9CFC__lbl_1_bss_7C914__fzgx_offset_2C;
    s = fn_1_E9CFC__lbl_1_bss_7C914__fzgx_offset_30;
    s = fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C948;
    s = fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C94C;
    s = fn_1_E9CFC__lbl_1_bss_7C94C__fzgx_offset_4[0];
    s = fn_1_E9CFC__fzgx_pool_gap_7C95A;
    s = fn_1_E9CFC__lbl_1_bss_7C94C__fzgx_offset_10[0];
    s = fn_1_E9CFC__lbl_1_bss_7C94C__fzgx_offset_24[0][0];
}
__declspec(section ".fzgxpool") static void fzgx_data_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fn_1_E9CFC__fzgx_obj_lbl_1_data_3E358[0];
    s = fn_1_E9CFC__fzgx_pool_gap_3E364[0];
    s = fn_1_E9CFC__fzgx_obj_lbl_1_data_3E52C;
    s = fn_1_E9CFC__fzgx_obj_lbl_1_data_3E530;
    s = fn_1_E9CFC__lbl_1_data_3E530__fzgx_offset_4;
    s = fn_1_E9CFC__fzgx_pool_gap_3E536;
    s = fn_1_E9CFC__fzgx_pool_gap_3E538[0];
    /* the TU's strings before this function's own, in retail order */
    fzgx_touch("ghost.c");
    fzgx_touch("GhostCalc");
    fzgx_touch("GhostDisp");
    fzgx_touch("story_ghost/%s");
    fzgx_touch("StoryGhost : %s  %d\n");
    fzgx_touch("./staff_ghost/ghost%d.dat");
}
#pragma section code_type ".text"

/* frees one ghost.c allocation from the game heap (fn_1_46B4) and clears its slot */
static inline void free_entry_E9CFC(void **p, int line) {
    if (*p != NULL) {
        fn_1_46B4(lbl_801A6410[0], (void *)*p, "ghost.c", line);
        *p = NULL;
    }
}

/* Undoes fn_1_E9770 when the ghost state is active: frees the ghost.c heap allocations and the five slots'
 * car objects, passes the "GhostCalc"/"GhostDisp" handles from fn_1_E9770 to fn_1_426C, zeroes the 127 entries
 * at .bss 0x7B1AC and resets the state words. */
void fn_1_E9CFC(void) {
    char pcarobj_name[0x100];
    char carobj_name[0x100];
    char save_name[0x100];
    u32 i;
    u32 tick;

    if (fn_1_E9CFC__fzgx_obj_lbl_1_bss_7B188 == 0) {
        return;
    }
    if (lbl_1_bss_960 == 9) {
        fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C85C = fn_80008E84(fn_1_3F8C0());
    }
    fn_1_E9CFC__fzgx_obj_lbl_1_bss_7B188 = 0;
    free_entry_E9CFC(&fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_8, VERSION_SELECT(0x353, 0x353, 0x354));
    free_entry_E9CFC(&fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_C, VERSION_SELECT(0x358, 0x358, 0x359));
#if VERSION != VERSION_JPN
    for (i = 0; i < 5; i++) {
        fn_1_E9CFC__lbl_1_bss_7C94C__fzgx_offset_4[i] = -1;
        fn_1_E9CFC__lbl_1_bss_7C94C__fzgx_offset_10[i] = 0;
        fn_1_E9CFC__lbl_1_bss_7C94C__fzgx_offset_24[i][0] = 0;
        fn_1_E9CFC__lbl_1_bss_7C94C__fzgx_offset_24[i][1] = 0;
        fn_1_E9CFC__lbl_1_bss_7C94C__fzgx_offset_24[i][2] = 0;
    }
#endif
    for (i = 0; i < 5; i++) {
        if (fn_1_E9CFC__lbl_1_bss_7C914__fzgx_offset_14[i] != NULL) {
            fn_1_14DBCC(fn_1_E9CFC__lbl_1_bss_7C914__fzgx_offset_14[i]);
            fn_1_46B4(lbl_801A6410[0], (void *)fn_1_E9CFC__lbl_1_bss_7C914__fzgx_offset_14[i], "ghost.c", VERSION_SELECT(0x369, 0x369, 0x362));
            sprintf(pcarobj_name, "pcarobj[%d]\n", i);
            fn_1_E9CFC__lbl_1_bss_7C914__fzgx_offset_14[i] = NULL;
        }
        if (fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C914[i] != NULL) {
            if (fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C914[i]->unk_324 != -1) {
                fn_1_12A734(fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C914[i]->unk_324);
                fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C914[i]->unk_324 = -1;
            }
            fn_1_7F934(fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C914[i]);
            fn_1_46B4(lbl_801A6410[0], (void *)fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C914[i], "ghost.c", VERSION_SELECT(0x378, 0x378, 0x371));
            sprintf(carobj_name, "carobj[%d]\n", i);
            fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C914[i] = NULL;
        }
        free_entry_E9CFC(&fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_10[i], VERSION_SELECT(0x381, 0x381, 0x37A));
        free_entry_E9CFC(&fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_24[i], VERSION_SELECT(0x382, 0x382, 0x37B));
        free_entry_E9CFC(&fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_38[i], VERSION_SELECT(0x383, 0x383, 0x37C));
        free_entry_E9CFC(&fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_4C[i], VERSION_SELECT(0x384, 0x384, 0x37D));
        free_entry_E9CFC(&fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_1FC[i], VERSION_SELECT(0x385, 0x385, 0x37E));
        free_entry_E9CFC(&fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_210[i], VERSION_SELECT(0x386, 0x386, 0x37F));
        free_entry_E9CFC(&fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_224[i], VERSION_SELECT(0x387, 0x387, 0x380));
        free_entry_E9CFC(&fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_238[i], VERSION_SELECT(0x388, 0x388, 0x381));
        free_entry_E9CFC(&fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_24C[i], VERSION_SELECT(0x389, 0x389, 0x382));
        free_entry_E9CFC(&fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_260[i], VERSION_SELECT(0x38A, 0x38A, 0x383));
        free_entry_E9CFC(&fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_274[i], VERSION_SELECT(0x38B, 0x38B, 0x384));
        free_entry_E9CFC(&fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_288[i], VERSION_SELECT(0x38C, 0x38C, 0x385));
        free_entry_E9CFC(&fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_29C[i], VERSION_SELECT(0x38D, 0x38D, 0x386));
        sprintf(save_name, "save_???[%d]\n", i);
        free_entry_E9CFC(&fn_1_E9CFC__lbl_1_bss_7C584__fzgx_offset_2B0[i], VERSION_SELECT(0x395, 0x395, 0x38E));
    }
    if (lbl_1_bss_6D82C != 0) {
        tick = fn_80008E84(fn_1_3F8C0());
        fn_80071718((void *)lbl_1_bss_6D82C);
        lbl_1_bss_6D82C = 0;
        fn_80008E84(tick);
    }
    fn_1_E9CFC__fzgx_obj_lbl_1_data_3E530 = -1;
    fn_1_E9CFC__fzgx_obj_lbl_1_data_3E52C = -1;
    fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C848 = -1;
    fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C8CE = 0;
    fn_1_E9CFC__lbl_1_bss_7C8CE__fzgx_offset_6 = 0;
    fn_1_E9CFC__lbl_1_bss_7C914__fzgx_offset_30 = 0;
    fn_1_E9CFC__fzgx_obj_lbl_1_bss_7B190 = 0;
    fn_1_E9CFC__lbl_1_bss_7C848__fzgx_offset_4 = 0xFF;
    if (lbl_1_bss_960 == 9) {
        fn_80008E84(fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C85C);
    }
    fn_1_435C(fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_68);
    if (fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_60 != 0) {
        fn_1_426C(fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_60);
    }
    fn_1_435C(fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_6C);
    if (fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_64 != 0) {
        fn_1_426C(fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_64);
    }
    fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_68 = 0;
    fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_6C = 0;
    fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_60 = 0;
    fn_1_E9CFC__lbl_1_bss_7C85C__fzgx_offset_64 = 0;
    for (i = 0; i < 0x7F; i++) {
        fn_80008BEC(fn_1_E9CFC__fzgx_obj_lbl_1_bss_7B1AC[i], 0, 0x28);
    }
    fn_1_E9CFC__fzgx_obj_lbl_1_bss_7C94C = 1;
    fn_1_E9CFC__lbl_1_bss_7B188__fzgx_offset_4 = 0;
    fn_1_E9CFC__lbl_1_data_3E530__fzgx_offset_4 = -1;
}
/* fzgx:end fn_1_E9CFC */

/* fzgx:begin fn_1_EA314 */
/* a 16-byte record of the list at .bss 0x7B180+0x16E4 */
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    s16 unk_4;
    u16 unk_6;
    u32 unk_8[2];
} Rec10;

/* the 0x440-byte Car allocated per slot at +0x1794 */

typedef struct {
    s16 unk_0;
    s16 unk_2;
    u32 unk_4;
} Obj1838;

/* the retail TU's .bss objects from 0x7B180 that this function uses, at their retail offsets, so MWCC
 * addresses them off one section base; the fzgx_pool_gap_ objects span the objects it does not touch */
#ifdef __MWERKS__
u32 fn_1_EA314__fzgx_obj_lbl_1_bss_7B180[2];
s32 fn_1_EA314__fzgx_obj_lbl_1_bss_7B188;
s32 fn_1_EA314__lbl_1_bss_7B188__fzgx_offset_4;
u32 fn_1_EA314__fzgx_obj_lbl_1_bss_7B190;
#else
#define fn_1_EA314__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#define fn_1_EA314__fzgx_obj_lbl_1_bss_7B188 (*(s32 *)&GHOST_BSS.unk_8)
#define fn_1_EA314__lbl_1_bss_7B188__fzgx_offset_4 (*(s32 *)&GHOST_BSS.unk_C)
#define fn_1_EA314__fzgx_obj_lbl_1_bss_7B190 (*(u32 *)&GHOST_BSS.unk_10)
#endif
u32 fn_1_EA314__fzgx_pool_gap_7B194;
u32 fn_1_EA314__fzgx_pool_gap_7B198;
#ifdef __MWERKS__
u32 fn_1_EA314__fzgx_obj_lbl_1_bss_7B19C;
#else
#define fn_1_EA314__fzgx_obj_lbl_1_bss_7B19C (*(uptr *)&GHOST_BSS.unk_1C)
#endif
#ifdef __MWERKS__
s32 fn_1_EA314__lbl_1_bss_7B19C__fzgx_offset_4;
#else
#define fn_1_EA314__lbl_1_bss_7B19C__fzgx_offset_4 (*(s32 *)&GHOST_BSS.unk_20)
#endif
u8 fn_1_EA314__fzgx_pool_gap_7B1A4[0x13E0];
#ifdef __MWERKS__
u8 fn_1_EA314__fzgx_obj_lbl_1_bss_7C584[0x1FC];
#else
#define fn_1_EA314__fzgx_obj_lbl_1_bss_7C584 (*(u8 (*)[508])&GHOST_BSS.unk_1404[0])
#endif
#ifdef __MWERKS__
f32 *fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_1FC[5];
#else
#define fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_1FC (*(f32 * (*)[5])&GHOST_BSS.unk_1600[0])
#endif
#ifdef __MWERKS__
f32 *fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_210[5];
#else
#define fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_210 (*(f32 * (*)[5])&GHOST_BSS.unk_1614[0])
#endif
#ifdef __MWERKS__
f32 *fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_224[5];
#else
#define fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_224 (*(f32 * (*)[5])&GHOST_BSS.unk_1628[0])
#endif
#ifdef __MWERKS__
f32 *fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_238[5];
#else
#define fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_238 (*(f32 * (*)[5])&GHOST_BSS.unk_163C[0])
#endif
#ifdef __MWERKS__
u8 *fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_24C[5];
#else
#define fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_24C (*(u8 * (*)[5])&GHOST_BSS.unk_1650[0])
#endif
#ifdef __MWERKS__
s16 *fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_260[5];
#else
#define fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_260 (*(s16 * (*)[5])&GHOST_BSS.unk_1664[0])
#endif
#ifdef __MWERKS__
u8 *fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_274[5];
#else
#define fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_274 (*(u8 * (*)[5])&GHOST_BSS.unk_1678[0])
#endif
#ifdef __MWERKS__
u8 *fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_288[5];
#else
#define fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_288 (*(u8 * (*)[5])&GHOST_BSS.unk_168C[0])
#endif
#ifdef __MWERKS__
u16 *fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_29C[5];
#else
#define fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_29C (*(u16 * (*)[5])&GHOST_BSS.unk_16A0[0])
#endif
#ifdef __MWERKS__
u8 *fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_2B0[5];
#else
#define fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_2B0 (*(u8 * (*)[5])&GHOST_BSS.unk_16B4)
#endif
u32 fn_1_EA314__fzgx_pool_gap_7C848[2];
#ifdef __MWERKS__
u32 fn_1_EA314__fzgx_obj_lbl_1_bss_7C850;
u32 fn_1_EA314__lbl_1_bss_7C850__fzgx_offset_4;
#else
#define fn_1_EA314__fzgx_obj_lbl_1_bss_7C850 (*(u32 *)&GHOST_BSS.unk_16D0)
#define fn_1_EA314__lbl_1_bss_7C850__fzgx_offset_4 (*(u32 *)&GHOST_BSS.unk_16D4)
#endif
u32 fn_1_EA314__fzgx_pool_gap_7C858;
#ifdef __MWERKS__
u32 fn_1_EA314__fzgx_obj_lbl_1_bss_7C85C;
#else
#define fn_1_EA314__fzgx_obj_lbl_1_bss_7C85C (*(u32 *)&GHOST_BSS.unk_16DC)
#endif
u32 fn_1_EA314__fzgx_pool_gap_7C860;
#ifdef __MWERKS__
Rec10 *fn_1_EA314__lbl_1_bss_7C85C__fzgx_offset_8;
#else
#define fn_1_EA314__lbl_1_bss_7C85C__fzgx_offset_8 (*(Rec10 * *)&GHOST_BSS.unk_16E4)
#endif
#ifdef __MWERKS__
u8 *fn_1_EA314__lbl_1_bss_7C85C__fzgx_offset_C;
#else
#define fn_1_EA314__lbl_1_bss_7C85C__fzgx_offset_C (*(u8 * *)&GHOST_BSS.unk_16E8)
#endif
u8 fn_1_EA314__fzgx_pool_gap_7C86C[0x61];
u8 fn_1_EA314__fzgx_pool_gap_7C8CD;
#ifdef __MWERKS__
u8 fn_1_EA314__fzgx_obj_lbl_1_bss_7C8CE;
#else
#define fn_1_EA314__fzgx_obj_lbl_1_bss_7C8CE (*(u8 *)&GHOST_BSS.unk_174E)
#endif
u8 fn_1_EA314__fzgx_pool_gap_7C8CF;
u8 fn_1_EA314__fzgx_pool_gap_7C8D0[0x8];
#ifdef __MWERKS__
u8 fn_1_EA314__lbl_1_bss_7C8CE__fzgx_offset_A[0x3C];
#else
#define fn_1_EA314__lbl_1_bss_7C8CE__fzgx_offset_A (*(u8 (*)[60])&GHOST_BSS.unk_1758)
#endif
#ifdef __MWERKS__
Car *fn_1_EA314__fzgx_obj_lbl_1_bss_7C914[5];
#else
#define fn_1_EA314__fzgx_obj_lbl_1_bss_7C914 (*(Car * (*)[5])&GHOST_BSS.unk_1794[0])
#endif
#ifdef __MWERKS__
void *fn_1_EA314__lbl_1_bss_7C914__fzgx_offset_14[5];
#else
#define fn_1_EA314__lbl_1_bss_7C914__fzgx_offset_14 (*(void * (*)[5])&GHOST_BSS.unk_17A8[0])
#endif
u32 fn_1_EA314__fzgx_pool_gap_7C93C;
#ifdef __MWERKS__
u32 fn_1_EA314__lbl_1_bss_7C914__fzgx_offset_2C;
#else
#define fn_1_EA314__lbl_1_bss_7C914__fzgx_offset_2C (*(u32 *)&GHOST_BSS.unk_17C0)
#endif
u32 fn_1_EA314__fzgx_pool_gap_7C944;
u32 fn_1_EA314__fzgx_pool_gap_7C948;
#if defined(__MWERKS__) && VERSION == VERSION_JPN
/* GFZJ01 places the 0x30-byte run after lbl_1_bss_7C94C's first word at 0x1808 */
s32 fn_1_EA314__fzgx_obj_lbl_1_bss_7C94C;
u8 fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_34[0xC];
u32 fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_40[5];
u32 fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_54;
u32 fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_58[5];
s16 fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_4[6];
s32 fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_10[5];
u8 fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_24[5][3];
u8 fn_1_EA314__fzgx_pool_gap_7C97F;
Obj1838 fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_6C;
#else
#ifdef __MWERKS__
s32 fn_1_EA314__fzgx_obj_lbl_1_bss_7C94C;
s16 fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_4[6];
s32 fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_10[5];
u8 fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_24[5][3];
#else
#define fn_1_EA314__fzgx_obj_lbl_1_bss_7C94C (*(s32 *)&GHOST_BSS.unk_17CC)
#define fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_4 (*(s16 (*)[6])&GHOST_BSS.unk_17D0)
#define fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_10 (*(s32 (*)[5])&GHOST_BSS.unk_17DC)
#define fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_24 (*(u8 (*)[5][3])&GHOST_BSS.unk_17F0)
#endif
u8 fn_1_EA314__fzgx_pool_gap_7C97F;
#ifdef __MWERKS__
u8 fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_34[0xC];
u32 fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_40[5];
u32 fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_54;
u32 fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_58[5];
Obj1838 fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_6C;
#else
#define fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_34 (*(u8 (*)[12])&GHOST_BSS.unk_1800)
#define fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_40 (*(u32 (*)[5])&GHOST_BSS.arr_180C)
#define fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_54 (*(u32 *)&GHOST_BSS.unk_1820)
#define fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_58 (*(u32 (*)[5])&GHOST_BSS.unk_1824)
#define fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_6C (*(Obj1838 *)&GHOST_BSS.unk_1838)
#endif
#endif
u8 fn_1_EA314__fzgx_pool_gap_7C9C0[0x98];
#ifdef __MWERKS__
u8 fn_1_EA314__fzgx_obj_lbl_1_bss_7CA58[5][0x30];
u8 fn_1_EA314__lbl_1_bss_7CA58__fzgx_offset_F0[5][0x620];
#else
#define fn_1_EA314__fzgx_obj_lbl_1_bss_7CA58 (*(u8 (*)[5][48])&GHOST_BSS.arr_18D8)
#define fn_1_EA314__lbl_1_bss_7CA58__fzgx_offset_F0 (*(u8 (*)[5][1568])&GHOST_BSS.arr_19C8)
#endif

/* the retail TU's .data objects this function uses, at their retail offsets; its strings follow at 0x3E62C */
#ifdef __MWERKS__
u8 fn_1_EA314__fzgx_obj_lbl_1_data_3E358[0xC] = {1};
#else
FZGX_OWNER(lbl_1_data_3E358);
#define fn_1_EA314__fzgx_obj_lbl_1_data_3E358 (*(u8 (*)[12])(lbl_1_data_3E358__fzgx_owner + 0x0))
#endif
u8 fn_1_EA314__fzgx_pool_gap_3E364[VERSION_SELECT(0x1C8, 0x1C8, 0x19C)] = {1};
#ifdef __MWERKS__
u32 fn_1_EA314__fzgx_obj_lbl_1_data_3E52C = 1;
u32 fn_1_EA314__fzgx_obj_lbl_1_data_3E530 = 1;
s16 fn_1_EA314__lbl_1_data_3E530__fzgx_offset_4 = 1;
#else
FZGX_OWNER(lbl_1_data_3E52C);
#define fn_1_EA314__fzgx_obj_lbl_1_data_3E52C (*(u32 *)(lbl_1_data_3E52C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_data_3E530);
#define fn_1_EA314__fzgx_obj_lbl_1_data_3E530 (*(u32 *)(lbl_1_data_3E530__fzgx_owner + 0x0))
#define fn_1_EA314__lbl_1_data_3E530__fzgx_offset_4 (*(s16 *)(lbl_1_data_3E530__fzgx_owner + 0x4))
#endif
s16 fn_1_EA314__fzgx_pool_gap_3E536 = 1;
u8 fn_1_EA314__fzgx_pool_gap_3E538[0xF4] = {1};

#pragma section code_type ".fzgxpool"
static void fn_1_EA314_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_EA314__fzgx_obj_lbl_1_bss_7B180;
    s = *(u8 *)&fn_1_EA314__fzgx_obj_lbl_1_bss_7B188;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7B188__fzgx_offset_4;
    s = *(u8 *)&fn_1_EA314__fzgx_obj_lbl_1_bss_7B190;
    s = *(u8 *)&fn_1_EA314__fzgx_pool_gap_7B194;
    s = *(u8 *)&fn_1_EA314__fzgx_pool_gap_7B198;
    s = *(u8 *)&fn_1_EA314__fzgx_obj_lbl_1_bss_7B19C;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7B19C__fzgx_offset_4;
    s = *(u8 *)&fn_1_EA314__fzgx_pool_gap_7B1A4;
    s = *(u8 *)&fn_1_EA314__fzgx_obj_lbl_1_bss_7C584;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_1FC;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_210;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_224;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_238;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_24C;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_260;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_274;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_288;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_29C;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_2B0;
    s = *(u8 *)&fn_1_EA314__fzgx_pool_gap_7C848;
    s = *(u8 *)&fn_1_EA314__fzgx_obj_lbl_1_bss_7C850;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C850__fzgx_offset_4;
    s = *(u8 *)&fn_1_EA314__fzgx_pool_gap_7C858;
    s = *(u8 *)&fn_1_EA314__fzgx_obj_lbl_1_bss_7C85C;
    s = *(u8 *)&fn_1_EA314__fzgx_pool_gap_7C860;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C85C__fzgx_offset_8;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C85C__fzgx_offset_C;
    s = *(u8 *)&fn_1_EA314__fzgx_pool_gap_7C86C;
    s = *(u8 *)&fn_1_EA314__fzgx_pool_gap_7C8CD;
    s = fn_1_EA314__fzgx_obj_lbl_1_bss_7C8CE;
    s = *(u8 *)&fn_1_EA314__fzgx_pool_gap_7C8CF;
    s = *(u8 *)&fn_1_EA314__fzgx_pool_gap_7C8D0;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C8CE__fzgx_offset_A;
    s = *(u8 *)&fn_1_EA314__fzgx_obj_lbl_1_bss_7C914;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C914__fzgx_offset_14;
    s = *(u8 *)&fn_1_EA314__fzgx_pool_gap_7C93C;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C914__fzgx_offset_2C;
    s = *(u8 *)&fn_1_EA314__fzgx_pool_gap_7C944;
    s = *(u8 *)&fn_1_EA314__fzgx_pool_gap_7C948;
#if VERSION == VERSION_JPN && defined(__MWERKS__)
    s = *(u8 *)&fn_1_EA314__fzgx_obj_lbl_1_bss_7C94C;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_34;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_40;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_54;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_58;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_4;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_10;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_24;
    s = *(u8 *)&fn_1_EA314__fzgx_pool_gap_7C97F;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_6C;
#else
    s = *(u8 *)&fn_1_EA314__fzgx_obj_lbl_1_bss_7C94C;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_4;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_10;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_24;
    s = *(u8 *)&fn_1_EA314__fzgx_pool_gap_7C97F;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_34;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_40;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_54;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_58;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_6C;
#endif
    s = *(u8 *)&fn_1_EA314__fzgx_pool_gap_7C9C0;
    s = *(u8 *)&fn_1_EA314__fzgx_obj_lbl_1_bss_7CA58;
    s = *(u8 *)&fn_1_EA314__lbl_1_bss_7CA58__fzgx_offset_F0;
    s = *(u8 *)&fn_1_EA314__fzgx_obj_lbl_1_data_3E358;
    s = *(u8 *)&fn_1_EA314__fzgx_pool_gap_3E364;
    s = *(u8 *)&fn_1_EA314__fzgx_obj_lbl_1_data_3E52C;
    s = *(u8 *)&fn_1_EA314__fzgx_obj_lbl_1_data_3E530;
    s = *(u8 *)&fn_1_EA314__lbl_1_data_3E530__fzgx_offset_4;
    s = *(u8 *)&fn_1_EA314__fzgx_pool_gap_3E536;
    s = *(u8 *)&fn_1_EA314__fzgx_pool_gap_3E538;
    /* the TU's strings before this function's own, in retail order */
    fzgx_touch("ghost.c");
    fzgx_touch("GhostCalc");
    fzgx_touch("GhostDisp");
    fzgx_touch("story_ghost/%s");
    fzgx_touch("StoryGhost : %s  %d\n");
    fzgx_touch("./staff_ghost/ghost%d.dat");
    fzgx_touch("pcarobj[%d]\n");
    fzgx_touch("carobj[%d]\n");
}
#pragma section code_type ".text"

void fn_1_EA314(s32 arg) {
    char save1[0x100];
    char save2[0x100];
    char pcarobj[0x100];
    char carobj[0x100];
    char path[0x20];
    char name[0x20];
    Source parts;
    f32 value;
    u32 a;
    u32 b;
    u32 c;
    u32 a2;
    u32 b2;
    u32 c2;
    u8 flag;
    Rec3F0 *rec;
    u8 slot;
    u32 idx;
    u32 time;
    s32 ok;
    u8 *marks;
    u32 marked;
    u32 i;
    u32 step;
    u32 total;
    Rec10 *dst;
    u8 acc8;
    u32 kept;
    u32 slot2;
    Rec10 *recs;
    f32 acc;
    u32 last;
    u8 *p;

    if (fn_1_EA314__fzgx_obj_lbl_1_bss_7B188 != 0) {
        if (lbl_1_bss_960 == 9) {
            fn_1_EA314__fzgx_obj_lbl_1_bss_7C85C = fn_80008E84(fn_1_3F8C0());
        }
        fn_1_EA314__lbl_1_bss_7C850__fzgx_offset_4 = 0;
        fn_1_EA314__fzgx_obj_lbl_1_bss_7B190 = 0;
        fn_80008BEC(fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_34, 0, 10);
        fn_80008BEC(fn_1_EA314__lbl_1_bss_7C8CE__fzgx_offset_A, 0, 0x3C);
        if (arg == 0 && fn_1_EA314__lbl_1_bss_7B188__fzgx_offset_4 != 0 && fn_1_EA314__fzgx_obj_lbl_1_bss_7C94C == 0 && lbl_1_bss_960 != 9) {
            rec = (Rec3F0 *)fn_1_3F0D8(0, &value, &flag);
            slot = fn_1_EA314__fzgx_obj_lbl_1_bss_7C8CE;
            time = rec->unk_1E1 * 1000 + rec->unk_1E0 * 60000 + rec->unk_1E2;
            ok = 0;
            if (slot >= 5 && fn_1_EA314__lbl_1_bss_7B19C__fzgx_offset_4 == 0) {
                ok = 0;
            } else if (fn_1_EA314__lbl_1_bss_7B19C__fzgx_offset_4 == 0) {
                ok = 1;
            } else if (time < fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_40[slot - 1] && fn_1_EA314__lbl_1_bss_7B19C__fzgx_offset_4 != 0) {
                ok = 1;
            }
            if (ok) {
                marked = 0;
                marks = fn_1_EA314__lbl_1_bss_7C85C__fzgx_offset_C;
                for (i = 0; i < fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_54; i++) {
                    if (marks[i] != 0) {
                        marked++;
                    }
                }
                total = fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_54 + 1;
                for (step = 1; step <= 40; total++, step++) {
                    if ((1 + marked + total / step) * 16 < 16000) {
                        break;
                    }
                }
                if (step <= 40) {
                    if (step != 1) {
                        dst = fn_1_EA314__lbl_1_bss_7C85C__fzgx_offset_8;
                        acc8 = 0;
                        kept = 0;
                        for (i = 0; i < fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_54; i++) {
                            if (i % step == 0 || fn_1_EA314__lbl_1_bss_7C85C__fzgx_offset_C[i] != 0) {
                                kept++;
                                *dst = fn_1_EA314__lbl_1_bss_7C85C__fzgx_offset_8[i];
                                dst->unk_0 = acc8;
                                acc8 = 0;
                                dst++;
                            }
                            acc8 += fn_1_EA314__lbl_1_bss_7C85C__fzgx_offset_8[i].unk_0;
                        }
                        for (i = 0; i < fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_54; i++) {
                            fn_1_EA314__lbl_1_bss_7C85C__fzgx_offset_C[i] = 0;
                        }
                        fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_54 = kept;
                    }
                    if (fn_1_EA314__lbl_1_bss_7B19C__fzgx_offset_4 != 0) {
                        fn_1_EA314__fzgx_obj_lbl_1_bss_7C8CE--;
                    }
                    idx = fn_1_EA314__fzgx_obj_lbl_1_bss_7C8CE;
                    if (fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_1FC[idx] != NULL) {
                        fn_1_46B4(lbl_801A6410[0], (void *)fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_1FC[idx], "ghost.c", VERSION_SELECT(1089, 1089, 1082));
                        fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_1FC[idx] = NULL;
                    }
                    if (fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_210[idx] != NULL) {
                        fn_1_46B4(lbl_801A6410[0], (void *)fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_210[idx], "ghost.c", VERSION_SELECT(1090, 1090, 1083));
                        fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_210[idx] = NULL;
                    }
                    if (fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_224[idx] != NULL) {
                        fn_1_46B4(lbl_801A6410[0], (void *)fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_224[idx], "ghost.c", VERSION_SELECT(1091, 1091, 1084));
                        fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_224[idx] = NULL;
                    }
                    if (fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_238[idx] != NULL) {
                        fn_1_46B4(lbl_801A6410[0], (void *)fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_238[idx], "ghost.c", VERSION_SELECT(1092, 1092, 1085));
                        fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_238[idx] = NULL;
                    }
                    if (fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_24C[idx] != NULL) {
                        fn_1_46B4(lbl_801A6410[0], (void *)fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_24C[idx], "ghost.c", VERSION_SELECT(1093, 1093, 1086));
                        fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_24C[idx] = NULL;
                    }
                    if (fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_260[idx] != NULL) {
                        fn_1_46B4(lbl_801A6410[0], (void *)fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_260[idx], "ghost.c", VERSION_SELECT(1094, 1094, 1087));
                        fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_260[idx] = NULL;
                    }
                    if (fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_274[idx] != NULL) {
                        fn_1_46B4(lbl_801A6410[0], (void *)fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_274[idx], "ghost.c", VERSION_SELECT(1095, 1095, 1088));
                        fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_274[idx] = NULL;
                    }
                    if (fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_288[idx] != NULL) {
                        fn_1_46B4(lbl_801A6410[0], (void *)fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_288[idx], "ghost.c", VERSION_SELECT(1096, 1096, 1089));
                        fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_288[idx] = NULL;
                    }
                    if (fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_29C[idx] != NULL) {
                        fn_1_46B4(lbl_801A6410[0], (void *)fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_29C[idx], "ghost.c", VERSION_SELECT(1097, 1097, 1090));
                        fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_29C[idx] = NULL;
                    }
                    sprintf(save1, "save_???[%d]\n", idx);
                    fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_58[idx] = fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_54;
                    fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_210[idx] = (void *)fn_1_4630(lbl_801A6410[0], fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_58[idx] * 4, "ghost.c", VERSION_SELECT(1105, 1105, 1098));
                    fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_224[idx] = (void *)fn_1_4630(lbl_801A6410[0], fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_58[idx] * 4, "ghost.c", VERSION_SELECT(1106, 1106, 1099));
                    fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_238[idx] = (void *)fn_1_4630(lbl_801A6410[0], fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_58[idx] * 4, "ghost.c", VERSION_SELECT(1107, 1107, 1100));
                    fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_1FC[idx] = (void *)fn_1_4630(lbl_801A6410[0], fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_58[idx] * 4, "ghost.c", VERSION_SELECT(1108, 1108, 1101));
                    fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_24C[idx] = (void *)fn_1_4630(lbl_801A6410[0], fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_58[idx], "ghost.c", VERSION_SELECT(1109, 1109, 1102));
                    fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_260[idx] = (void *)fn_1_4630(lbl_801A6410[0], fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_58[idx] * 2, "ghost.c", VERSION_SELECT(1110, 1110, 1103));
                    fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_274[idx] = (void *)fn_1_4630(lbl_801A6410[0], fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_58[idx], "ghost.c", VERSION_SELECT(1111, 1111, 1104));
                    fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_288[idx] = (void *)fn_1_4630(lbl_801A6410[0], fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_58[idx], "ghost.c", VERSION_SELECT(1112, 1112, 1105));
                    fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_29C[idx] = (void *)fn_1_4630(lbl_801A6410[0], fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_58[idx] * 2, "ghost.c", VERSION_SELECT(1113, 1113, 1106));
                    sprintf(save2, "save_???[%d]\n", idx);

                    slot2 = fn_1_EA314__fzgx_obj_lbl_1_bss_7C8CE;
                    recs = fn_1_EA314__lbl_1_bss_7C85C__fzgx_offset_8;
                    acc = 0.0f;
                    for (i = 0; i < fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_58[slot2] - 1; i++) {
                        fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_1FC[slot2][i] = acc;
                        fn_1_F18C0(recs[i].unk_8, &a, &b, &c);
                        fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_210[slot2][i] = fn_1_F1650(&a);
                        fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_224[slot2][i] = fn_1_F1650(&b);
                        fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_238[slot2][i] = fn_1_F1650(&c);
                        fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_24C[slot2][i] = recs[i].unk_2;
                        fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_260[slot2][i] = recs[i].unk_4;
                        fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_274[slot2][i] = recs[i].unk_3;
                        fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_288[slot2][i] = recs[i].unk_1;
                        fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_29C[slot2][i] = recs[i].unk_6;
                        acc += recs[i + 1].unk_0;
                    }
                    last = fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_58[slot2] - 1;
                    fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_1FC[slot2][last] = acc;
                    fn_1_F18C0(recs[last].unk_8, &a2, &b2, &c2);
                    fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_210[slot2][last] = fn_1_F1650(&a2);
                    fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_224[slot2][last] = fn_1_F1650(&b2);
                    fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_238[slot2][last] = fn_1_F1650(&c2);
                    fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_24C[slot2][last] = recs[last].unk_2;
                    fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_260[slot2][last] = recs[last].unk_4;
                    fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_274[slot2][last] = recs[last].unk_3;
                    fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_288[slot2][last] = recs[last].unk_1;
                    fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_29C[slot2][last] = recs[last].unk_6;
                    fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_40[slot2] = rec->unk_1E1 * 1000 + rec->unk_1E0 * 60000 + rec->unk_1E2;
                    fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_4[slot2] = fn_1_EA314__lbl_1_data_3E530__fzgx_offset_4;
                    if (fn_1_EA314__lbl_1_data_3E530__fzgx_offset_4 >= 41 && fn_1_EA314__lbl_1_data_3E530__fzgx_offset_4 < 58) {
                        p = fn_1_36AD0();
                        fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_10[slot2] = 1;
                        fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_24[slot2][0] = p[0x81A4];
                        fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_24[slot2][1] = p[0x81AC];
                        fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_24[slot2][2] = p[0x81B4];
                    } else {
                        fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_10[slot2] = 0;
                    }
                    if (fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_2B0[slot2] == NULL) {
                        fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_2B0[slot2] = (void *)fn_1_4630(lbl_801A6410[0], 16040, "ghost.c", VERSION_SELECT(1189, 1189, 1182));
                    }
                    fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_2B0[slot2][0x24] = rec->unk_1E0;
                    fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_2B0[slot2][0x25] = rec->unk_1E1;
                    *(u16 *)(fn_1_EA314__lbl_1_bss_7C584__fzgx_offset_2B0[slot2] + 0x26) = rec->unk_1E2;
                    fn_1_EA314__lbl_1_bss_7B19C__fzgx_offset_4 = 1;
                    fn_1_EA314__fzgx_obj_lbl_1_bss_7C8CE++;
                    fn_1_F0168();
                }
            }
        }
        for (i = 0; i < fn_1_EA314__fzgx_obj_lbl_1_bss_7C8CE; i++) {
            if (fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_10[i] != 0) {
                if (fn_1_EA314__lbl_1_bss_7C914__fzgx_offset_14[i] != NULL) {
                    continue;
                }
                fn_1_EA314__lbl_1_bss_7C914__fzgx_offset_14[i] = (void *)fn_1_4630(lbl_801A6410[0], 3 * sizeof(CarPart), "ghost.c", VERSION_SELECT(1245, 1245, 1237));
                DCInvalidateRange(fn_1_EA314__lbl_1_bss_7C914__fzgx_offset_14[i], 3 * sizeof(CarPart));
                sprintf(pcarobj, "pcarobj[%d]\n", i);
                if (fn_1_EA314__fzgx_obj_lbl_1_bss_7C8CE <= 1) {
                    parts.unk_8 = 1;
                } else if (fn_1_EA314__fzgx_obj_lbl_1_bss_7C8CE <= 3) {
                    parts.unk_8 = 2;
                } else {
                    parts.unk_8 = 4;
                }
                parts.unk_0[0] = fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_24[i][0];
                parts.unk_0[1] = fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_24[i][1];
                parts.unk_0[2] = fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_24[i][2];
                fn_80006E10("vehicle_parts/");
                fn_1_14D728(&parts, fn_1_EA314__lbl_1_bss_7C914__fzgx_offset_14[i]);
                fn_80006E10("..");
                fn_1_EA314__fzgx_obj_lbl_1_bss_7C914[i] = (void *)fn_1_4630(lbl_801A6410[0], sizeof(Car), "ghost.c", VERSION_SELECT(1268, 1268, 1260));
                if (fn_1_EA314__fzgx_obj_lbl_1_bss_7C8CE <= 1) {
                    fn_1_EA314__fzgx_obj_lbl_1_bss_7C914[i]->lod = 0;
                } else if (fn_1_EA314__fzgx_obj_lbl_1_bss_7C8CE <= 3) {
                    fn_1_EA314__fzgx_obj_lbl_1_bss_7C914[i]->lod = 1;
                } else {
                    fn_1_EA314__fzgx_obj_lbl_1_bss_7C914[i]->lod = 2;
                }
                fn_1_EA314__fzgx_obj_lbl_1_bss_7C914[i]->unk_3A0 = fn_1_EA314__lbl_1_bss_7C914__fzgx_offset_14[i];
                fn_1_EA314__fzgx_obj_lbl_1_bss_7C914[i]->unk_390 = 0x4000000;
                fn_1_EA314__fzgx_obj_lbl_1_bss_7C914[i]->unk_324 = -1;
            } else {
                if (fn_1_EA314__fzgx_obj_lbl_1_bss_7C914[i] != NULL) {
                    continue;
                }
                fn_1_EA314__fzgx_obj_lbl_1_bss_7C914[i] = (void *)fn_1_4630(lbl_801A6410[0], sizeof(Car), "ghost.c", VERSION_SELECT(1284, 1284, 1276));
                DCInvalidateRange(fn_1_EA314__fzgx_obj_lbl_1_bss_7C914[i], sizeof(Car));
                sprintf(carobj, "carobj[%d]\n", i);
                fn_1_80058(fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_4[i], (u8 *)&fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_6C);
                if (fn_1_EA314__fzgx_obj_lbl_1_bss_7C8CE <= 1) {
                    fn_1_EA314__fzgx_obj_lbl_1_bss_7C914[i]->lod = 0;
                    fn_1_80130(fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_4[i], (u8 *)&fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_6C);
                    fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_6C.unk_4 = 1;
                } else if (fn_1_EA314__fzgx_obj_lbl_1_bss_7C8CE <= 3) {
                    fn_1_EA314__fzgx_obj_lbl_1_bss_7C914[i]->lod = 1;
                    fn_1_800C4(fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_4[i], (u8 *)&fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_6C);
                    fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_6C.unk_4 = 2;
                } else {
                    fn_1_EA314__fzgx_obj_lbl_1_bss_7C914[i]->lod = 2;
                    fn_1_80130(fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_4[i], (u8 *)&fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_6C);
                    fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_6C.unk_4 = 4;
                }
                fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_6C.unk_0 = i;
                DCFlushRange(fn_1_EA314__fzgx_obj_lbl_1_bss_7C914[i], 0x460);
                fn_1_7F518(fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_6C.unk_2, name, 0);
                if (fn_1_EA314__fzgx_obj_lbl_1_bss_7C914[i]->lod == 1) {
                    sprintf(path, "vehicle/%s_e.arc.lz", name);
                } else {
                    sprintf(path, "vehicle/%s_p.arc.lz", name);
                }
                fn_1_EA314__fzgx_obj_lbl_1_bss_7C914[i]->unk_324 = fn_1_12A350(path, 1);
                fn_1_12A2B8(1);
                fn_1_12A2D0(fn_1_EA314__fzgx_obj_lbl_1_bss_7C914[i]->unk_324);
                fn_1_12AB38("vehicle/");
                fn_1_80294(&fn_1_EA314__lbl_1_bss_7C94C__fzgx_offset_6C, fn_1_EA314__fzgx_obj_lbl_1_bss_7C914[i], 1);
                fn_1_12AB38("..");
                fn_1_12A2B8(0);
                if (fn_1_EA314__fzgx_obj_lbl_1_bss_7C914[i]->unk_324 != -1) {
                    fn_1_12A734(fn_1_EA314__fzgx_obj_lbl_1_bss_7C914[i]->unk_324);
                    fn_1_EA314__fzgx_obj_lbl_1_bss_7C914[i]->unk_324 = -1;
                }
                fn_1_EA314__lbl_1_bss_7C914__fzgx_offset_2C = 1;
                fn_1_EA314__fzgx_obj_lbl_1_bss_7C914[i]->unk_3A0 = NULL;
                fn_1_EA314__fzgx_obj_lbl_1_bss_7C914[i]->unk_390 = 0;
            }
            fn_1_EA314__fzgx_obj_lbl_1_bss_7C914[i]->unk_3A4 = 0;
        }
        for (i = 0; i < 5; i++) {
            fn_80008BEC(fn_1_EA314__fzgx_obj_lbl_1_bss_7CA58[i], 0, 0x30);
        }
        for (i = 0; i < fn_1_EA314__fzgx_obj_lbl_1_bss_7C8CE; i++) {
            fn_1_984F0(fn_1_EA314__lbl_1_bss_7CA58__fzgx_offset_F0[i]);
        }
        fn_1_EA314__fzgx_obj_lbl_1_data_3E530 = 0;
        fn_1_EA314__fzgx_obj_lbl_1_data_3E52C = 0;
        if (lbl_1_bss_960 == 9) {
            fn_80008E84(fn_1_EA314__fzgx_obj_lbl_1_bss_7C85C);
        }
    }
}
/* fzgx:end fn_1_EA314 */

/* fzgx:begin fn_1_EB074 */
#ifdef __MWERKS__
extern u32 lbl_1_bss_7C94C[67];
#else
#define lbl_1_bss_7C94C (*(u32 (*)[67])&GHOST_BSS.unk_17CC)
#endif

void fn_1_EB074(u32 value) {
    lbl_1_bss_7C94C[0] = value;
}
/* fzgx:end fn_1_EB074 */

/* fzgx:begin fn_1_EB080 */
// Preserve the previous mode when switching to mode 11, then update the active mode.
void fn_1_EB080(int mode) {
    u32* state = (u32*)lbl_1_data_3E358;

    if ((int)lbl_1_bss_7B188 == 0) {
        return;
    }

    if (mode == 11) {
        GHOST_DATA(state[VERSION_SELECT(0x1e0, 0x1e0, 0x1b4) / 4], lbl_1_data_3E538) = GHOST_DATA(state[VERSION_SELECT(0x1d4, 0x1d4, 0x1a8) / 4], lbl_1_data_3E52C);
    }

    GHOST_DATA(state[VERSION_SELECT(0x1d8, 0x1d8, 0x1ac) / 4], lbl_1_data_3E530) = mode;
}
/* fzgx:end fn_1_EB080 */

/* fzgx:begin fn_1_EB0B0 */




int fn_1_EB0B0(void) {
    return (lbl_1_bss_7B188 != 0) ? lbl_1_bss_7C85C__fzgx_offset_72 : 0;
}
/* fzgx:end fn_1_EB0B0 */

/* fzgx:begin fn_1_EB0D8 */

/* the last frame time of ghost i: retail indexes the pointer table and the counts by one byte offset */
#ifdef __MWERKS__
#define fn_1_EB0D8_LAST(values, lengths, i, off) ((*(f32 **)((u8 *)(values) + (off)))[*(u32 *)((u8 *)(lengths) + (off)) - 1])
#else
#define fn_1_EB0D8_LAST(values, lengths, i, off) ((values)[i][(lengths)[i] - 1])
#endif
#pragma opt_propagation off
void *fn_1_EB0D8(u32 i) {
    u32 *lengths;
    f32 **values;
    u32 n;
    GhostBss7B180 *base = (GhostBss7B180 *)&lbl_1_bss_7B180;
    u32 off;
    if ((sptr)base->unk_8 == 0) {
        return 0;
    }
    off = i << 2;
    {
#ifdef __MWERKS__
        u32 *a = (u32 *)base->unk_1794;
        if (*(u32 *)((u8 *)a + off) == 0) {
            u32 *b = (u32 *)base->unk_17A8;
            if (*(u32 *)((u8 *)b + off) == 0) {
                return 0;
            }
        }
#else
        if (base->unk_1794[i] == 0 && base->unk_17A8[i] == 0) {
            return 0;
        }
#endif
    }
    {
        u32 off = i << 1;
        u16 *counts = &base->unk_1800;
        n = *(u16 *)((u8 *)counts + off);
    }
    if (n <= 1) {
        goto fail; /* Keep the verified branch to fail. */
    }
    {
        lengths = &base->unk_1824;
        values = base->unk_1600;
        if (fn_1_EB0D8_LAST(values, lengths, i, off) <= n) {
fail:
            return 0;
        }
    }
    if ((sptr)base->unk_20 != 0 && base->unk_16CC != 255) {
        u32 c = base->unk_174E;
        u32 d = c - 2;
        if (i == d) {
            u32 j = c - 1;
            u8 *result = (u8 *)&base->unk_1758;
            return result + j * 12;
        }
#ifdef __MWERKS__
        if (i == c - 1) {
#else
        /* c == 1: `d * 12` is 0xFFFFFFF4 (retail: slot -1, LP64: 4 GiB past it); one ghost has nothing to swap with (a staff ghost was selected, its file was missing and fn_1_E9770 took the slot back, and a ghost was recorded). */
        if (c >= 2 && i == c - 1) {
#endif
            u32 off = d * 12;
            u8 *result = (u8 *)&base->unk_1758;
            return result + off;
        }
        {
            u32 off = i * 12;
            u8 *result = (u8 *)&base->unk_1758;
            return result + off;
        }
    }
    {
        u32 off = i * 12;
        u8 *result = (u8 *)&base->unk_1758;
        return result + off;
    }
}
#pragma opt_propagation reset
/* fzgx:end fn_1_EB0D8 */

/* fzgx:begin fn_1_EB200 */
// Return whether the active state is one of the physics states.
int fn_1_EB200(void) {
    if ((s32)lbl_1_bss_7B188 == 0) {
        return 0;
    }

    if ((s32)lbl_1_data_3E52C == 14 ||
        (s32)lbl_1_data_3E52C == 16 ||
        (s32)lbl_1_data_3E52C == 15) {
        return 1;
    }

    return 0;
}
/* fzgx:end fn_1_EB200 */

/* fzgx:begin fn_1_EB248 */
// Return whether the current state is one of the supported race states.
int fn_1_EB248(void) {
    if ((s32)lbl_1_bss_7B188 == 0) {
        return 0;
    }

    {
        s32 state = lbl_1_data_3E52C;

        if ((u32)(state - 9) <= 4 ||
            (u32)(state - 5) <= 2 ||
            state == 8) {
            return 1;
        }
    }

    return 0;
}
/* fzgx:end fn_1_EB248 */

/* fzgx:begin fn_1_EB29C */

// Reset the per-track physics state table.
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_EB200__fzgx_obj_lbl_1_bss_7B180[2];
u32 fn_1_EB200__fzgx_obj_lbl_1_bss_7B188[2];
#else
#define fn_1_EB200__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#define fn_1_EB200__fzgx_obj_lbl_1_bss_7B188 (*(u32 (*)[2])&GHOST_BSS.unk_8)
#endif
#ifdef __MWERKS__
u32 lbl_1_bss_7B190[2];
#else
#define lbl_1_bss_7B190 (*(u32 (*)[2])&GHOST_BSS.unk_10)
#endif
#ifdef __MWERKS__
s32 lbl_1_bss_7B198;
#else
#define lbl_1_bss_7B198 (*(s32 *)&GHOST_BSS.unk_18)
#endif
#ifdef __MWERKS__
uptr lbl_1_bss_7B19C[2];
#else
#define lbl_1_bss_7B19C (*(uptr (*)[2])&GHOST_BSS.unk_1C)
#endif
#ifdef __MWERKS__
u32 fn_1_EB200__fzgx_obj_lbl_1_bss_7B1A4[2];
u32 fn_1_EB200__fzgx_obj_lbl_1_bss_7B1AC[1270];
u32 fn_1_EB200__fzgx_obj_lbl_1_bss_7C584[177];
u32 fn_1_EB200__lbl_1_bss_7C848__fzgx_offset_0;
u8 fn_1_EB200__lbl_1_bss_7C848__fzgx_offset_4;
u8 fn_1_EB200__lbl_1_bss_7C848__fzgx_offset_5;
u16 fn_1_EB200__lbl_1_bss_7C848__fzgx_offset_6;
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
u32 lbl_1_bss_7C850[3];
#else
#define lbl_1_bss_7C850 (*(u32 (*)[3])&GHOST_BSS.unk_16D0)
#endif
#ifdef __MWERKS__
u32 fn_1_EB200__fzgx_obj_lbl_1_bss_7C85C[28];
u8 fn_1_EB200__lbl_1_bss_7C85C__fzgx_offset_70;
u8 fn_1_EB200__lbl_1_bss_7C85C__fzgx_offset_71;
u8 fn_1_EB200__lbl_1_bss_7C85C__fzgx_offset_72;
u8 fn_1_EB200__lbl_1_bss_7C8CE__fzgx_offset_1;
u32 fn_1_EB200__lbl_1_bss_7C8CE__fzgx_offset_2;
u8 fn_1_EB200__lbl_1_bss_7C8CE__fzgx_offset_6;
u8 fn_1_EB200__lbl_1_bss_7C8CE__fzgx_offset_7;
u16 fn_1_EB200__lbl_1_bss_7C8CE__fzgx_offset_8;
u32 fn_1_EB200__lbl_1_bss_7C8CE__fzgx_offset_A[15];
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
uptr lbl_1_bss_7C914[13];
#else
#define lbl_1_bss_7C914 (*(uptr (*)[13])&GHOST_BSS.unk_1794[0])
#endif
#ifdef __MWERKS__
u32 lbl_1_bss_7C948;
#else
#define lbl_1_bss_7C948 (*(u32 *)&GHOST_BSS.unk_17C8)
#endif
#ifdef __MWERKS__
u32 fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_0;
s16 fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_4[5];
u16 fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_E;
u32 fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_10[5];
u8 fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_24[15];
u8 fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_33;
u32 fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_34[54];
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
static void fn_1_EB29C_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_EB200__fzgx_obj_lbl_1_bss_7B180;
    s = *(u8 *)&fn_1_EB200__fzgx_obj_lbl_1_bss_7B188;
    s = *(u8 *)&lbl_1_bss_7B190;
    s = *(u8 *)&lbl_1_bss_7B198;
    s = *(u8 *)&lbl_1_bss_7B19C;
    s = *(u8 *)&fn_1_EB200__fzgx_obj_lbl_1_bss_7B1A4;
    s = *(u8 *)&fn_1_EB200__fzgx_obj_lbl_1_bss_7B1AC;
    s = *(u8 *)&fn_1_EB200__fzgx_obj_lbl_1_bss_7C584;
    s = *(u8 *)&fn_1_EB200__lbl_1_bss_7C848__fzgx_offset_0;
    s = fn_1_EB200__lbl_1_bss_7C848__fzgx_offset_4;
    s = fn_1_EB200__lbl_1_bss_7C848__fzgx_offset_5;
    s = *(u8 *)&fn_1_EB200__lbl_1_bss_7C848__fzgx_offset_6;
    s = *(u8 *)&lbl_1_bss_7C850;
    s = *(u8 *)&fn_1_EB200__fzgx_obj_lbl_1_bss_7C85C;
    s = fn_1_EB200__lbl_1_bss_7C85C__fzgx_offset_70;
    s = fn_1_EB200__lbl_1_bss_7C85C__fzgx_offset_71;
    s = fn_1_EB200__lbl_1_bss_7C85C__fzgx_offset_72;
    s = fn_1_EB200__lbl_1_bss_7C8CE__fzgx_offset_1;
    s = *(u8 *)&fn_1_EB200__lbl_1_bss_7C8CE__fzgx_offset_2;
    s = fn_1_EB200__lbl_1_bss_7C8CE__fzgx_offset_6;
    s = fn_1_EB200__lbl_1_bss_7C8CE__fzgx_offset_7;
    s = *(u8 *)&fn_1_EB200__lbl_1_bss_7C8CE__fzgx_offset_8;
    s = *(u8 *)&fn_1_EB200__lbl_1_bss_7C8CE__fzgx_offset_A;
    s = *(u8 *)&lbl_1_bss_7C914;
    s = *(u8 *)&lbl_1_bss_7C948;
    s = *(u8 *)&fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_0;
    s = *(u8 *)&fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_4;
    s = *(u8 *)&fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_E;
    s = *(u8 *)&fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_10;
    s = *(u8 *)&fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_24;
    s = fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_33;
    s = *(u8 *)&fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_34;
}
#pragma section code_type ".text"

void fn_1_EB29C(void) {
    

    fn_1_EB200__lbl_1_bss_7C848__fzgx_offset_4 = 0xFF;
    fn_1_EB200__lbl_1_bss_7C85C__fzgx_offset_72 = 0;
    fn_1_EB200__lbl_1_bss_7C8CE__fzgx_offset_6 = 0;
    fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_4[0] = -1;
    fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_10[0] = 0;
    fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_24[0] = 0;
    fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_24[1] = 0;
    fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_24[2] = 0;
    fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_4[1] = -1;
    fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_10[1] = 0;
    fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_24[3] = 0;
    fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_24[4] = 0;
    fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_24[5] = 0;
    fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_4[2] = -1;
    fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_10[2] = 0;
    fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_24[6] = 0;
    fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_24[7] = 0;
    fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_24[8] = 0;
    fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_4[3] = -1;
    fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_10[3] = 0;
    fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_24[9] = 0;
    fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_24[10] = 0;
    fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_24[11] = 0;
    fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_4[4] = -1;
    fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_10[4] = 0;
    fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_24[12] = 0;
    fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_24[13] = 0;
    fn_1_EB200__lbl_1_bss_7C94C__fzgx_offset_24[14] = 0;
}
/* fzgx:end fn_1_EB29C */

/* fzgx:begin fn_1_EB330 */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_EB330__fzgx_obj_lbl_1_bss_7B180[2];
u32 fn_1_EB330__fzgx_obj_lbl_1_bss_7B188[2];
#else
#define fn_1_EB330__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#define fn_1_EB330__fzgx_obj_lbl_1_bss_7B188 (*(u32 (*)[2])&GHOST_BSS.unk_8)
#endif
#ifdef __MWERKS__
u32 fn_1_EB330__lbl_1_bss_7B190[2];
#else
#define fn_1_EB330__lbl_1_bss_7B190 (*(u32 (*)[2])&GHOST_BSS.unk_10)
#endif
#ifdef __MWERKS__
s32 fn_1_EB330__lbl_1_bss_7B198;
#else
#define fn_1_EB330__lbl_1_bss_7B198 (*(s32 *)&GHOST_BSS.unk_18)
#endif
#ifdef __MWERKS__
u32 fn_1_EB330__lbl_1_bss_7B19C[2];
#else
#define fn_1_EB330__lbl_1_bss_7B19C (*(uptr (*)[2])&GHOST_BSS.unk_1C)
#endif
#ifdef __MWERKS__
s32 fn_1_EB330__fzgx_obj_lbl_1_bss_7B1A4;
u32 fn_1_EB330__lbl_1_bss_7B1A4__fzgx_offset_4;
u8 fn_1_EB330__fzgx_obj_lbl_1_bss_7B1AC;
u8 fn_1_EB330__lbl_1_bss_7B1AC__fzgx_offset_1;
u16 fn_1_EB330__lbl_1_bss_7B1AC__fzgx_offset_2;
u32 fn_1_EB330__lbl_1_bss_7B1AC__fzgx_offset_4[1269];
u8 fn_1_EB330__fzgx_obj_lbl_1_bss_7C584;
u8 fn_1_EB330__lbl_1_bss_7C584__fzgx_offset_1;
u16 fn_1_EB330__lbl_1_bss_7C584__fzgx_offset_2;
u32 fn_1_EB330__lbl_1_bss_7C584__fzgx_offset_4[176];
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
u32 fn_1_EB330__lbl_1_bss_7C848[2];
#else
#define fn_1_EB330__lbl_1_bss_7C848 (*(u32 (*)[2])&GHOST_BSS.unk_16C8)
#endif
#ifdef __MWERKS__
u32 fn_1_EB330__lbl_1_bss_7C850[3];
#else
#define fn_1_EB330__lbl_1_bss_7C850 (*(u32 (*)[3])&GHOST_BSS.unk_16D0)
#endif
#ifdef __MWERKS__
u32 fn_1_EB330__fzgx_obj_lbl_1_bss_7C85C[28];
u8 fn_1_EB330__lbl_1_bss_7C85C__fzgx_offset_70;
u8 fn_1_EB330__lbl_1_bss_7C85C__fzgx_offset_71;
u8 fn_1_EB330__lbl_1_bss_7C85C__fzgx_offset_72;
u32 fn_1_EB330__lbl_1_bss_7C8CE__fzgx_offset_2[17];
#else
#define fn_1_EB330__fzgx_obj_lbl_1_bss_7C85C (*(u32 (*)[28])&GHOST_BSS.unk_16DC)
#define fn_1_EB330__lbl_1_bss_7C85C__fzgx_offset_70 (*(u8 *)&GHOST_BSS.unk_174C)
#define fn_1_EB330__lbl_1_bss_7C85C__fzgx_offset_71 (*(u8 *)&GHOST_BSS.unk_174D)
#define fn_1_EB330__lbl_1_bss_7C85C__fzgx_offset_72 (*(u8 *)&GHOST_BSS.unk_174E)
#define fn_1_EB330__lbl_1_bss_7C8CE__fzgx_offset_2 (*(uptr (*)[17])&GHOST_BSS.unk_1750)
#endif
#ifdef __MWERKS__
u32 fn_1_EB330__lbl_1_bss_7C914[13];
#else
#define fn_1_EB330__lbl_1_bss_7C914 (*(uptr (*)[13])&GHOST_BSS.unk_1794[0])
#endif
#ifdef __MWERKS__
u32 fn_1_EB330__lbl_1_bss_7C948;
#else
#define fn_1_EB330__lbl_1_bss_7C948 (*(u32 *)&GHOST_BSS.unk_17C8)
#endif
#ifdef __MWERKS__
u32 fn_1_EB330__lbl_1_bss_7C94C[67];
#else
#define fn_1_EB330__lbl_1_bss_7C94C (*(u32 (*)[67])&GHOST_BSS.unk_17CC)
#endif
#ifdef __MWERKS__
u32 fn_1_EB330__lbl_1_bss_7CA58[2020];
#else
#define fn_1_EB330__lbl_1_bss_7CA58 (*(u32 (*)[2020])&GHOST_BSS.arr_18D8)
#endif
#ifdef __MWERKS__
u32 fn_1_EB330__lbl_1_bss_7E9E8__fzgx_offset_0[4];
s32 fn_1_EB330__lbl_1_bss_7E9E8__fzgx_offset_10;
s32 fn_1_EB330__lbl_1_bss_7E9E8__fzgx_offset_14;
#else
#define fn_1_EB330__lbl_1_bss_7E9E8__fzgx_offset_0 (*(u32 (*)[4])&GHOST_BSS.arr_3868)
#define fn_1_EB330__lbl_1_bss_7E9E8__fzgx_offset_10 (*(s32 *)&GHOST_BSS.unk_3878)
#define fn_1_EB330__lbl_1_bss_7E9E8__fzgx_offset_14 (*(s32 *)&GHOST_BSS.unk_387C)
#endif
#ifdef __MWERKS__
u8 fn_1_EB330__lbl_1_bss_7EA00;
#else
#define fn_1_EB330__lbl_1_bss_7EA00 (*(u8 *)&GHOST_BSS.unk_3880)
#endif
#ifdef __MWERKS__
u8 fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_1;
u16 fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_2;
s32 fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_4;
s32 fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_8;
u8 fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_C;
u8 fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_D;
u16 fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_E;
s32 fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_10;
u32 fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_14[9];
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
static void fn_1_EB330_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_EB330__fzgx_obj_lbl_1_bss_7B180;
    s = *(u8 *)&fn_1_EB330__fzgx_obj_lbl_1_bss_7B188;
    s = *(u8 *)&fn_1_EB330__lbl_1_bss_7B190;
    s = *(u8 *)&fn_1_EB330__lbl_1_bss_7B198;
    s = *(u8 *)&fn_1_EB330__lbl_1_bss_7B19C;
    s = *(u8 *)&fn_1_EB330__fzgx_obj_lbl_1_bss_7B1A4;
    s = *(u8 *)&fn_1_EB330__lbl_1_bss_7B1A4__fzgx_offset_4;
    s = fn_1_EB330__fzgx_obj_lbl_1_bss_7B1AC;
    s = fn_1_EB330__lbl_1_bss_7B1AC__fzgx_offset_1;
    s = *(u8 *)&fn_1_EB330__lbl_1_bss_7B1AC__fzgx_offset_2;
    s = *(u8 *)&fn_1_EB330__lbl_1_bss_7B1AC__fzgx_offset_4;
    s = fn_1_EB330__fzgx_obj_lbl_1_bss_7C584;
    s = fn_1_EB330__lbl_1_bss_7C584__fzgx_offset_1;
    s = *(u8 *)&fn_1_EB330__lbl_1_bss_7C584__fzgx_offset_2;
    s = *(u8 *)&fn_1_EB330__lbl_1_bss_7C584__fzgx_offset_4;
    s = *(u8 *)&fn_1_EB330__lbl_1_bss_7C848;
    s = *(u8 *)&fn_1_EB330__lbl_1_bss_7C850;
    s = *(u8 *)&fn_1_EB330__fzgx_obj_lbl_1_bss_7C85C;
    s = fn_1_EB330__lbl_1_bss_7C85C__fzgx_offset_70;
    s = fn_1_EB330__lbl_1_bss_7C85C__fzgx_offset_71;
    s = *(u8 *)&fn_1_EB330__lbl_1_bss_7C85C__fzgx_offset_72;
    s = *(u8 *)&fn_1_EB330__lbl_1_bss_7C8CE__fzgx_offset_2;
    s = *(u8 *)&fn_1_EB330__lbl_1_bss_7C914;
    s = *(u8 *)&fn_1_EB330__lbl_1_bss_7C948;
    s = *(u8 *)&fn_1_EB330__lbl_1_bss_7C94C;
    s = *(u8 *)&fn_1_EB330__lbl_1_bss_7CA58;
    s = *(u8 *)&fn_1_EB330__lbl_1_bss_7E9E8__fzgx_offset_0;
    s = *(u8 *)&fn_1_EB330__lbl_1_bss_7E9E8__fzgx_offset_10;
    s = *(u8 *)&fn_1_EB330__lbl_1_bss_7E9E8__fzgx_offset_14;
    s = fn_1_EB330__lbl_1_bss_7EA00;
    s = fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_1;
    s = *(u8 *)&fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_2;
    s = *(u8 *)&fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_4;
    s = *(u8 *)&fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_8;
    s = fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_C;
    s = fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_D;
    s = *(u8 *)&fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_E;
    s = *(u8 *)&fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_10;
    s = *(u8 *)&fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_14;
}
#pragma section code_type ".text"

void fn_1_EB330(void) {
    
    uptr *entry = (uptr *)&fn_1_EB330__fzgx_obj_lbl_1_bss_7C584;
    s32 i;
    MemcardRequest local;

    for (i = 0; i < 0x7f; i++, entry++) {
        if (*entry != 0) {
            fn_1_46B4(lbl_801A6410[0], (void *)*entry, (const char *)lbl_1_data_3E62C, VERSION_SELECT(0x626, 0x626, 0x60b));
        }
    }

    fn_1_EB330__lbl_1_bss_7E9E8__fzgx_offset_10 = -1;
    fn_1_EB330__fzgx_obj_lbl_1_bss_7B1A4 = 1;
    fn_80008BEC(&fn_1_EB330__fzgx_obj_lbl_1_bss_7B1AC, 0, 0x13d8);
    fn_80008BEC(&fn_1_EB330__fzgx_obj_lbl_1_bss_7C584, 0, GHOST_SIZE(unk_1404));

    if (fn_1_B7E98(0) == 0 && fn_1_B7E98(1) == 0) {
        fn_1_EB330__lbl_1_bss_7E9E8__fzgx_offset_14 = 0;
        return;
    }

    fn_1_B9C0C();
    fn_1_B9BE0();
    fn_80008BEC(&local, 0, sizeof(local));
    fn_80008BEC(&lbl_1_bss_77380, 0, sizeof(McFile));
    local.unk_0 = 2;
    local.unk_C = &lbl_1_bss_77380;
    local.unk_20 = 4;

    if (fn_1_B7E98(0) != 0 && fn_1_B7E98(1) != 0) {
        fn_1_AA6D8(4, 2, &local);
    } else {
        fn_1_AA6D8(4, 4, &local);
    }

    fn_1_EB330__lbl_1_bss_7E9E8__fzgx_offset_14 = 1;
    fn_1_EB330__lbl_1_bss_7EA00 = 0;
    fn_1_F1D70();
    fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_4 = 0x14;
    fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_8 = 0;
    fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_C = 0;
    fn_1_EB330__lbl_1_bss_7EA00__fzgx_offset_10 = 0;
}
/* fzgx:end fn_1_EB330 */

/* fzgx:begin fn_1_EB4BC */
typedef struct {
	u32 unk_0[9];
	u8 unk_24;
	u8 unk_25;
	u16 unk_26;
} Entry_28;

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B180[2];
u32 fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B188[2];
#else
#define fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#define fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B188 (*(u32 (*)[2])&GHOST_BSS.unk_8)
#endif
#ifdef __MWERKS__
u32 fn_1_EB4BC__lbl_1_bss_7B190[2];
#else
#define fn_1_EB4BC__lbl_1_bss_7B190 (*(u32 (*)[2])&GHOST_BSS.unk_10)
#endif
#ifdef __MWERKS__
s32 fn_1_EB4BC__lbl_1_bss_7B198;
#else
#define fn_1_EB4BC__lbl_1_bss_7B198 (*(s32 *)&GHOST_BSS.unk_18)
#endif
#ifdef __MWERKS__
u32 fn_1_EB4BC__lbl_1_bss_7B19C[2];
#else
#define fn_1_EB4BC__lbl_1_bss_7B19C (*(uptr (*)[2])&GHOST_BSS.unk_1C)
#endif
#ifdef __MWERKS__
u32 fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B1A4[2];
Entry_28 fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B1AC[127];
#else
#define fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B1A4 (*(u32 (*)[2])&GHOST_BSS.unk_24)
#define fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B1AC (*(Entry_28 (*)[127])&GHOST_BSS.arr_2C)
#endif
#ifdef __MWERKS__
void* fn_1_EB4BC__fzgx_obj_lbl_1_bss_7C584[127];
#else
#define fn_1_EB4BC__fzgx_obj_lbl_1_bss_7C584 (*(void* (*)[127])&GHOST_BSS.unk_1404[0])
#endif
#ifdef __MWERKS__
u32 fn_1_EB4BC__lbl_1_bss_7C584__fzgx_offset_1FC[50];
#else
#define fn_1_EB4BC__lbl_1_bss_7C584__fzgx_offset_1FC (*(uptr (*)[50])&GHOST_BSS.unk_1600[0])
#endif
#ifdef __MWERKS__
u32 fn_1_EB4BC__lbl_1_bss_7C848[2];
#else
#define fn_1_EB4BC__lbl_1_bss_7C848 (*(u32 (*)[2])&GHOST_BSS.unk_16C8)
#endif
#ifdef __MWERKS__
u32 fn_1_EB4BC__lbl_1_bss_7C850[3];
#else
#define fn_1_EB4BC__lbl_1_bss_7C850 (*(u32 (*)[3])&GHOST_BSS.unk_16D0)
#endif
#ifdef __MWERKS__
u32 fn_1_EB4BC__fzgx_obj_lbl_1_bss_7C85C[28];
u8 fn_1_EB4BC__lbl_1_bss_7C85C__fzgx_offset_70;
u8 fn_1_EB4BC__lbl_1_bss_7C85C__fzgx_offset_71;
u8 fn_1_EB4BC__lbl_1_bss_7C85C__fzgx_offset_72;
u32 fn_1_EB4BC__lbl_1_bss_7C8CE__fzgx_offset_2[17];
#else
#define fn_1_EB4BC__fzgx_obj_lbl_1_bss_7C85C (*(u32 (*)[28])&GHOST_BSS.unk_16DC)
#define fn_1_EB4BC__lbl_1_bss_7C85C__fzgx_offset_70 (*(u8 *)&GHOST_BSS.unk_174C)
#define fn_1_EB4BC__lbl_1_bss_7C85C__fzgx_offset_71 (*(u8 *)&GHOST_BSS.unk_174D)
#define fn_1_EB4BC__lbl_1_bss_7C85C__fzgx_offset_72 (*(u8 *)&GHOST_BSS.unk_174E)
#define fn_1_EB4BC__lbl_1_bss_7C8CE__fzgx_offset_2 (*(uptr (*)[17])&GHOST_BSS.unk_1750)
#endif
#ifdef __MWERKS__
u32 fn_1_EB4BC__lbl_1_bss_7C914[13];
#else
#define fn_1_EB4BC__lbl_1_bss_7C914 (*(uptr (*)[13])&GHOST_BSS.unk_1794[0])
#endif
#ifdef __MWERKS__
u32 fn_1_EB4BC__lbl_1_bss_7C948;
#else
#define fn_1_EB4BC__lbl_1_bss_7C948 (*(u32 *)&GHOST_BSS.unk_17C8)
#endif
#ifdef __MWERKS__
u32 fn_1_EB4BC__lbl_1_bss_7C94C[67];
#else
#define fn_1_EB4BC__lbl_1_bss_7C94C (*(u32 (*)[67])&GHOST_BSS.unk_17CC)
#endif
#ifdef __MWERKS__
u32 fn_1_EB4BC__lbl_1_bss_7CA58[2020];
#else
#define fn_1_EB4BC__lbl_1_bss_7CA58 (*(u32 (*)[2020])&GHOST_BSS.arr_18D8)
#endif
#ifdef __MWERKS__
u32 fn_1_EB4BC__lbl_1_bss_7E9E8__fzgx_offset_0[5];
s32 fn_1_EB4BC__lbl_1_bss_7E9E8__fzgx_offset_14;
#else
#define fn_1_EB4BC__lbl_1_bss_7E9E8__fzgx_offset_0 (*(u32 (*)[5])&GHOST_BSS.arr_3868)
#define fn_1_EB4BC__lbl_1_bss_7E9E8__fzgx_offset_14 (*(s32 *)&GHOST_BSS.unk_387C)
#endif

#pragma section code_type ".fzgxpool"
static void fn_1_EB4BC_fzgx_bss_layout(void) {
	volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
	s = *(u8 *)&fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B180;
	s = *(u8 *)&fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B188;
	s = *(u8 *)&fn_1_EB4BC__lbl_1_bss_7B190;
	s = *(u8 *)&fn_1_EB4BC__lbl_1_bss_7B198;
	s = *(u8 *)&fn_1_EB4BC__lbl_1_bss_7B19C;
	s = *(u8 *)&fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B1A4;
	s = *(u8 *)&fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B1AC;
	s = *(u8 *)&fn_1_EB4BC__fzgx_obj_lbl_1_bss_7C584;
	s = *(u8 *)&fn_1_EB4BC__lbl_1_bss_7C584__fzgx_offset_1FC;
	s = *(u8 *)&fn_1_EB4BC__lbl_1_bss_7C848;
	s = *(u8 *)&fn_1_EB4BC__lbl_1_bss_7C850;
	s = *(u8 *)&fn_1_EB4BC__fzgx_obj_lbl_1_bss_7C85C;
	s = fn_1_EB4BC__lbl_1_bss_7C85C__fzgx_offset_70;
	s = fn_1_EB4BC__lbl_1_bss_7C85C__fzgx_offset_71;
	s = *(u8 *)&fn_1_EB4BC__lbl_1_bss_7C85C__fzgx_offset_72;
	s = *(u8 *)&fn_1_EB4BC__lbl_1_bss_7C8CE__fzgx_offset_2;
	s = *(u8 *)&fn_1_EB4BC__lbl_1_bss_7C914;
	s = *(u8 *)&fn_1_EB4BC__lbl_1_bss_7C948;
	s = *(u8 *)&fn_1_EB4BC__lbl_1_bss_7C94C;
	s = *(u8 *)&fn_1_EB4BC__lbl_1_bss_7CA58;
	s = *(u8 *)&fn_1_EB4BC__lbl_1_bss_7E9E8__fzgx_offset_0;
	s = *(u8 *)&fn_1_EB4BC__lbl_1_bss_7E9E8__fzgx_offset_14;
}
#pragma section code_type ".text"

#pragma section code_type ".fzgxpool"
static void fn_1_EB4BC_fzgx_string_layout(void) {
    /* fzgx-allow: S2 layout primer: MWCC emits string literals in first-use order; the section is dropped at integration */
    OSReport("ghost.c");
    OSReport("GhostCalc");
    OSReport("GhostDisp");
    OSReport("story_ghost/%s");
    OSReport("StoryGhost : %s  %d\n");
    OSReport("./staff_ghost/ghost%d.dat");
    OSReport("pcarobj[%d]\n");
    OSReport("carobj[%d]\n");
    OSReport("save_???[%d]\n");
    OSReport("vehicle_parts/");
    OSReport("..");
    OSReport("vehicle/%s_e.arc.lz");
    OSReport("vehicle/%s_p.arc.lz");
    OSReport("vehicle/");
    OSReport("result_code: %d\n");
}
#pragma section code_type ".text"

s32 fn_1_EB4BC(void) {
	s32 j;
	s32 count;
	Entry_28 tmp;
	void* tmpbuf;
	s32 i;

	if (fn_1_B7C00() != 0) {
		return 1;
	}

	if (fn_1_EB4BC__lbl_1_bss_7E9E8__fzgx_offset_14 == 0) {
		return 0;
	}

	if (fn_1_B7CD4() == 0) {
		OSReport((const char*)(u8 *)"result_code: %d\n", fn_1_B7C5C());
		fn_1_EB4BC__lbl_1_bss_7E9E8__fzgx_offset_14 = 0;
		return 1;
	}

	for (i = 0; i < 127; i++) {
		if (lbl_1_bss_77380[0][i].size != 0 && lbl_1_bss_77380[0][i].info != 0) {
			void* src = lbl_1_bss_77380[0][i].info;
			void* buf;

			fn_80008BA8(&fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B1AC[i], src, 0x28);

			if ((*((i) + fn_1_EB4BC__fzgx_obj_lbl_1_bss_7C584)) != 0) {
				fn_1_46B4(lbl_801A6410[0], (void *)(*((i) + fn_1_EB4BC__fzgx_obj_lbl_1_bss_7C584)), "ghost.c", VERSION_SELECT(0x67c, 0x67c, 0x661));
			}

			buf = (void *)fn_1_4630(lbl_801A6410[0], 0x3e80, "ghost.c", VERSION_SELECT(0x67e, 0x67e, 0x663));
			fn_80008BA8(buf, (u8*)src + 0x28, 0x3e80);
			fn_1_46B4(lbl_801A6410[0], (void *)lbl_1_bss_77380[0][i].info, "ghost.c", VERSION_SELECT(0x682, 0x682, 0x667));
			lbl_1_bss_77380[0][i].info = 0;

			fn_1_EB4BC__fzgx_obj_lbl_1_bss_7C584[i] = (void *)fn_1_4630(lbl_801A6410[0], 0x3e80, "ghost.c", VERSION_SELECT(0x685, 0x685, 0x66a));
			fn_80008BA8((*((i) + fn_1_EB4BC__fzgx_obj_lbl_1_bss_7C584)), buf, 0x3e80);
			fn_1_46B4(lbl_801A6410[0], (void *)buf, "ghost.c", VERSION_SELECT(0x689, 0x689, 0x66e));
		} else {
			fn_80008BEC(&fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B1AC[i], 0, 0x28);
			fn_1_EB4BC__fzgx_obj_lbl_1_bss_7C584[i] = 0;
		}
	}

	count = 0;
	for (i = 0; i < 127; i++) {
		if ((*((i) + fn_1_EB4BC__fzgx_obj_lbl_1_bss_7C584)) != 0) {
			count++;
		}
	}

	for (i = 0; i < count - 1; i++) {
		for (j = i; j < count; j++) {
			if ((((*((i) + fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B1AC)).unk_26) + (((*((i) + fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B1AC)).unk_25 * 1000) + ((*((i) + fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B1AC)).unk_24 * 60000))) >
				((((*((j) + fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B1AC)).unk_25 * 1000) + (60000 * (*((j) + fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B1AC)).unk_24)) + ((*((j) + fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B1AC)).unk_26))) {
				tmp = (*((i) + fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B1AC));
				fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B1AC[i] = (*((j) + fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B1AC));
				fn_1_EB4BC__fzgx_obj_lbl_1_bss_7B1AC[j] = tmp;

				tmpbuf = (*((i) + fn_1_EB4BC__fzgx_obj_lbl_1_bss_7C584));
				fn_1_EB4BC__fzgx_obj_lbl_1_bss_7C584[i] = (*((j) + fn_1_EB4BC__fzgx_obj_lbl_1_bss_7C584));
				fn_1_EB4BC__fzgx_obj_lbl_1_bss_7C584[j] = tmpbuf;
			}
		}
	}

	fn_1_EB4BC__lbl_1_bss_7E9E8__fzgx_offset_14 = 0;
	return 1;
}
/* fzgx:end fn_1_EB4BC */

/* fzgx:begin fn_1_EB85C */
typedef struct {
    u8 pad_0[0x1];
    u8 unk_1;
    u8 pad_2[0x26];
} fn_1_EB85C_GhostEntry;

int fn_1_EB85C(void) {
    int result;
    fn_1_EB85C_GhostEntry *entry;
    int i;

    if (fn_1_B7C00() != 0) {
        return 0;
    }

    if ((s32)lbl_1_bss_7B1A4 == 0) {
        return 0;
    }

    result = fn_1_F21B8(lbl_1_bss_8B3A0.unk_90) != 0;
    entry = (fn_1_EB85C_GhostEntry *)&lbl_1_bss_7B1AC;
    for (i = 0; i < 0x7f; i++) {
        if (lbl_1_bss_8B3A0.unk_90 == entry[i].unk_1) {
            result++;
        }
    }

    return result;
}
/* fzgx:end fn_1_EB85C */

/* fzgx:begin fn_1_EB8F4 noprologue */
#include "dolphin/types.h"
#include "version.h"
#ifndef __MWERKS__
#include "rel/main_rel/ghost_state.h" /* GHOST_BSS: the block is also compiled alone (GFZJ01) */
extern u8 lbl_1_data_3E53C[]; /* rel/main_rel/phys.h: the words below lbl_1_data_3E5B4 */
#endif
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
/* Retail evaluates the string after the five floats: this block declares the string last. Compiled
 * with the prologue, sprite.c's order applies (same registers: the string in r4, the floats in f1-f5). */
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
/* WARNING: compiler-diff device, not original code: see font_color.h */
extern void fn_1_49514(u32 *);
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
u8 fn_1_EB8F4__lbl_1_data_3E358[12] = "OVERTAKE";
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
static struct { u32 w_0[15]; void *p_3C[8]; u32 w_5C[9]; void *p_80[20]; } fzgx_pool_init_lbl_1_data_3E358__fzgx_offset_C = {  /* fzgx-allow: A1 retail data bytes and bindings */
    {0x4A554D50, 0x0, 0x454E454D, 0x59484954, 0x0, 0x57414C4C, 0x48495400, 0x53494445, 0x42595349, 0x44450000, 0x53544152, 0x54000000, 0x474F414C, 0x0, 0x4C415000},
    {lbl_1_data_3E358__fzgx_offset_0, lbl_1_data_3E364__fzgx_offset_0, lbl_1_data_3E36C__fzgx_offset_0, lbl_1_data_3E378__fzgx_offset_0, lbl_1_data_3E380__fzgx_offset_0, lbl_1_data_3E38C__fzgx_offset_0, lbl_1_data_3E394__fzgx_offset_0, lbl_1_data_3E39C__fzgx_offset_0},
    {0x67686F73, 0x7430302E, 0x62696E00, 0x67686F73, 0x7430312E, 0x62696E00, 0x67686F73, 0x7430322E, 0x62696E00},
    {lbl_1_data_3E3C0__fzgx_offset_0, lbl_1_data_3E3CC__fzgx_offset_0, lbl_1_data_3E3D8__fzgx_offset_0, fn_1_ECDFC__fzgx_offset_0, fn_1_ECE04__fzgx_offset_0, fn_1_ECF88__fzgx_offset_0, fn_1_EE3F4__fzgx_offset_0, fn_1_EEB44__fzgx_offset_0, fn_1_EF5DC__fzgx_offset_0, fn_1_EF764__fzgx_offset_0, fn_1_EF85C__fzgx_offset_0, fn_1_EF920__fzgx_offset_0, fn_1_EF978__fzgx_offset_0, fn_1_EFA18__fzgx_offset_0, fn_1_EF0A4__fzgx_offset_0, fn_1_EF484__fzgx_offset_0, fn_1_EF4F4__fzgx_offset_0, fn_1_EFA88__fzgx_offset_0, fn_1_EFA4C__fzgx_offset_0, fn_1_F0164__fzgx_offset_0}
};
static union { void (*v[17])(void); u32 w[17]; } fzgx_pool_init_lbl_1_data_3E434 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    (void (*)(void))fn_1_ECE00__fzgx_offset_0, (void (*)(void))fn_1_ECF68__fzgx_offset_0, (void (*)(void))fn_1_ED540__fzgx_offset_0, (void (*)(void))fn_1_EE530__fzgx_offset_0,
    (void (*)(void))fn_1_EF0A0__fzgx_offset_0, (void (*)(void))fn_1_EF5E0__fzgx_offset_0, (void (*)(void))fn_1_EF768__fzgx_offset_0, (void (*)(void))fn_1_EF860__fzgx_offset_0,
    (void (*)(void))fn_1_EF924__fzgx_offset_0, (void (*)(void))fn_1_EF97C__fzgx_offset_0, (void (*)(void))fn_1_EFA1C__fzgx_offset_0, (void (*)(void))fn_1_EF0A8__fzgx_offset_0,
    (void (*)(void))fn_1_EF488__fzgx_offset_0, (void (*)(void))fn_1_EF4F8__fzgx_offset_0, (void (*)(void))fn_1_EFA8C__fzgx_offset_0, (void (*)(void))ghost_reset__fzgx_offset_0,
    (void (*)(void))fn_1_F0168__fzgx_offset_0
}};
#if VERSION == VERSION_JPN
/* GFZJ01: "", three 0x14-byte texts, each followed by its table by language; no SELECT GHOST texts */
u32 fn_1_EB8F4__lbl_1_data_3E48C[1] = {0};
u32 fn_1_EB8F4__lbl_1_data_3E490[5] = {1};
static union { char *v[6]; u32 w[6]; } fzgx_pool_init_lbl_1_data_3E4A4 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    (char *)lbl_1_data_3E478__fzgx_offset_0, (char *)lbl_1_data_3E48C__fzgx_offset_0, (char *)lbl_1_data_3E48C__fzgx_offset_0, (char *)lbl_1_data_3E48C__fzgx_offset_0,
    (char *)lbl_1_data_3E48C__fzgx_offset_0, (char *)lbl_1_data_3E490__fzgx_offset_0
}};
u32 fn_1_EB8F4__fzgx_pool_jp_no_data[5] = {1};
u32 fn_1_EB8F4__fzgx_pool_jp_table[6] = {1};
u32 fn_1_EB8F4__lbl_1_data_3E4C8[5] = {1};
static union { char *v[6]; u32 w[6]; } fzgx_pool_init_lbl_1_data_3E4DC = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    (char *)lbl_1_data_3E4BC__fzgx_offset_0, (char *)lbl_1_data_3E48C__fzgx_offset_0, (char *)lbl_1_data_3E48C__fzgx_offset_0, (char *)lbl_1_data_3E48C__fzgx_offset_0,
    (char *)lbl_1_data_3E48C__fzgx_offset_0, (char *)lbl_1_data_3E4C8__fzgx_offset_0
}};
#else
char fn_1_EB8F4__fzgx_pool_lbl_1_data_3E478[20] = "Original Machine";
#ifdef __MWERKS__
u32 fn_1_EB8F4__lbl_1_data_3E48C[1] = {0};
#else
#include "fzgx_interior.h"
FZGX_OWNER(lbl_1_data_3E48C);
#define fn_1_EB8F4__lbl_1_data_3E48C (*(u32 (*)[1])(lbl_1_data_3E48C__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_1_EB8F4__lbl_1_data_3E490[5] = {0x8349838A, 0x83578369, 0x838B837D, 0x83568393, 0x00000000};
#else
#include "fzgx_interior.h"
FZGX_OWNER(lbl_1_data_3E490);
#define fn_1_EB8F4__lbl_1_data_3E490 (*(u32 (*)[5])(lbl_1_data_3E490__fzgx_owner + 0x0))
#endif
static union { char *v[6]; u32 w[6]; } fzgx_pool_init_lbl_1_data_3E4A4 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    (char *)lbl_1_data_3E478__fzgx_offset_0, (char *)lbl_1_data_3E48C__fzgx_offset_0, (char *)lbl_1_data_3E48C__fzgx_offset_0, (char *)lbl_1_data_3E48C__fzgx_offset_0,
    (char *)lbl_1_data_3E48C__fzgx_offset_0, (char *)lbl_1_data_3E490__fzgx_offset_0
}};
#ifdef __MWERKS__
char fn_1_EB8F4__lbl_1_data_3E4BC[12] = "Staff Ghost";
#else
#include "fzgx_interior.h"
FZGX_OWNER(lbl_1_data_3E4BC);
#define fn_1_EB8F4__lbl_1_data_3E4BC (*(char (*)[12])(lbl_1_data_3E4BC__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_1_EB8F4__lbl_1_data_3E4C8[5] = {0x8358835E, 0x83628374, 0x8353815B, 0x83588367, 0x00000000};
#else
#include "fzgx_interior.h"
FZGX_OWNER(lbl_1_data_3E4C8);
#define fn_1_EB8F4__lbl_1_data_3E4C8 (*(u32 (*)[5])(lbl_1_data_3E4C8__fzgx_owner + 0x0))
#endif
static union { char *v[6]; u32 w[6]; } fzgx_pool_init_lbl_1_data_3E4DC = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    (char *)lbl_1_data_3E4BC__fzgx_offset_0, (char *)lbl_1_data_3E48C__fzgx_offset_0, (char *)lbl_1_data_3E48C__fzgx_offset_0, (char *)lbl_1_data_3E48C__fzgx_offset_0,
    (char *)lbl_1_data_3E48C__fzgx_offset_0, (char *)lbl_1_data_3E4C8__fzgx_offset_0
}};
char fn_1_EB8F4__fzgx_pool_lbl_1_data_3E4F4[16] = "SELECT GHOST";
char fn_1_EB8F4__fzgx_pool_lbl_1_data_3E504[16] = "GHOST SELECT";
static char *fn_1_EB8F4__fzgx_pool_init_lbl_1_data_3E514[6] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    (char *)lbl_1_data_3E4F4__fzgx_offset_0, (char *)lbl_1_data_3E48C__fzgx_offset_0, (char *)lbl_1_data_3E48C__fzgx_offset_0, (char *)lbl_1_data_3E48C__fzgx_offset_0, (char *)lbl_1_data_3E48C__fzgx_offset_0, (char *)lbl_1_data_3E504__fzgx_offset_0
};
#endif
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* PAL indexes the three name tables by language (lbl_801A66B4): entries 1..4 are the German / French / Spanish / Italian
 * texts of the PAL data fragments (lbl_1_data_3E490 / 3E4C8 hold their table at +0x14, lbl_1_data_3E514 is the table).
 * The static copies above carry USA's pointers (entries 1..4 the empty string lbl_1_data_3E48C, which PAL has no object for). */
#include "rel/main_rel/data/lbl_1_data_3E490.h"
#include "rel/main_rel/data/lbl_1_data_3E4C8.h"
#include "rel/main_rel/data/lbl_1_data_3E514.h"
#define EB8F4_NAMES_3E4A4 ((char **)&lbl_1_data_3E490.at_14)
#define EB8F4_NAMES_3E4DC ((char **)&lbl_1_data_3E4C8.at_14)
#define EB8F4_NAMES_3E514 ((char **)&lbl_1_data_3E514.at_0)
#else
#define EB8F4_NAMES_3E4A4 fzgx_pool_init_lbl_1_data_3E4A4.v
#define EB8F4_NAMES_3E4DC fzgx_pool_init_lbl_1_data_3E4DC.v
#define EB8F4_NAMES_3E514 fn_1_EB8F4__fzgx_pool_init_lbl_1_data_3E514
#endif
#ifdef __MWERKS__
u32 fn_1_EB8F4__lbl_1_data_3E52C = 0xFFFFFFFF;
#else
#include "fzgx_interior.h"
FZGX_OWNER(lbl_1_data_3E52C);
#define fn_1_EB8F4__lbl_1_data_3E52C (*(u32 *)(lbl_1_data_3E52C__fzgx_owner + 0x0))
#endif
static union { u32 w[33]; u32 v[33]; } fzgx_pool_init_lbl_1_data_3E358__fzgx_offset_1D8 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0xFFFFFFFF, 0xFFFF0000, 0xFFFFFFFF, 0xC, 0x1D, 0xE, 0x17, 0x4,
    0x0, 0x16, 0x1D, 0xC, 0x17, 0x16, 0x0, 0x1D,
    0x1B, 0x4, 0xF, 0x4, 0x0, 0x1D, 0x11, 0x15,
    0xC, 0x14, 0x0, 0x27, 0x5, 0x1F, 0x4, 0x28,
    0x1F
}};
#ifdef __MWERKS__
u32 fn_1_EB8F4__lbl_1_data_3E5B4[30] = {0x0003B3C4, 0x000382B3, 0x001382E7, 0x0013B38B, 0x0020F129, 0x00000000, 0x0010714B, 0x002192B1, 0x001230A9, 0x0021A322, 0x0011A225, 0x00000000, 0x0022838D, 0x00218381, 0x0023B075, 0x00232128, 0x00232328, 0x00000000, 0x0023A28A, 0x00209351, 0x00206394, 0x0023B04C, 0x0020310C, 0x00000000, 0x001062B2, 0x001260B2, 0x00206345, 0x00312110, 0x003322E4, 0x0002E37D};
#else
FZGX_OWNER(lbl_1_data_3E5B4);
#define fn_1_EB8F4__lbl_1_data_3E5B4 (*(u32 (*)[30])(lbl_1_data_3E5B4__fzgx_owner + 0x0))
#endif
static union { u32 w[59]; u32 v[59]; } fzgx_pool_init_lbl_1_data_3E358__fzgx_offset_2D4 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x67686F73, 0x742E6300, 0x47686F73, 0x7443616C, 0x63000000, 0x47686F73, 0x74446973, 0x70000000,
    0x73746F72, 0x795F6768, 0x6F73742F, 0x25730000, 0x53746F72, 0x7947686F, 0x7374203A, 0x20257320,
    0x2025640A, 0x0, 0x2E2F7374, 0x6166665F, 0x67686F73, 0x742F6768, 0x6F737425, 0x642E6461,
    0x74000000, 0x70636172, 0x6F626A5B, 0x25645D0A, 0x0, 0x6361726F, 0x626A5B25, 0x645D0A00,
    0x73617665, 0x5F3F3F3F, 0x5B25645D, 0xA000000, 0x76656869, 0x636C655F, 0x70617274, 0x732F0000,
    0x2E2E0000, 0x76656869, 0x636C652F, 0x25735F65, 0x2E617263, 0x2E6C7A00, 0x76656869, 0x636C652F,
    0x25735F70, 0x2E617263, 0x2E6C7A00, 0x76656869, 0x636C652F, 0x0, 0x72657375, 0x6C745F63,
    0x6F64653A, 0x2025640A, 0x0
}};
#if VERSION == VERSION_JPN
static union { char v[16]; u32 w[4]; } fzgx_pool_jp_ghost_select = {"GHOST SELECT"};  /* fzgx-allow: A1 retail data bytes and bindings */
#define EB8F4_TITLE fzgx_pool_jp_ghost_select.v
#else
#define EB8F4_TITLE EB8F4_NAMES_3E514[lbl_801A66B4]
#endif
static union { char v[16]; u32 w[4]; } fzgx_pool_init_lbl_1_data_3E718 = {"%02d:%02d:%03d"};  /* fzgx-allow: A1 retail data bytes and bindings */
static union { char v[4]; u32 w[1]; } fzgx_pool_init_lbl_1_data_3E728 = {"%s"};  /* fzgx-allow: A1 retail data bytes and bindings */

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
/* retail's 0x58-byte template ends before the pointers FontDrawPacket has on LP64 */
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

#pragma fp_contract off
/* file-scope objects of the retail TU (from a matched sibling), in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_EB8F4__fzgx_obj_lbl_1_bss_7B180[2];
u32 fn_1_EB8F4__fzgx_obj_lbl_1_bss_7B188[2];
#else
#include "fzgx_interior.h"
#define fn_1_EB8F4__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#define fn_1_EB8F4__fzgx_obj_lbl_1_bss_7B188 (*(u32 (*)[2])&GHOST_BSS.unk_8)
#endif
#ifdef __MWERKS__
u32 fn_1_EB8F4__lbl_1_bss_7B190[2];
#else
#define fn_1_EB8F4__lbl_1_bss_7B190 (*(u32 (*)[2])&GHOST_BSS.unk_10)
#endif
#ifdef __MWERKS__
u32 fn_1_EB8F4__lbl_1_bss_7B198;
#else
#define fn_1_EB8F4__lbl_1_bss_7B198 (*(u32 *)&GHOST_BSS.unk_18)
#endif
#ifdef __MWERKS__
u32 fn_1_EB8F4__lbl_1_bss_7B19C[2];
#else
#define fn_1_EB8F4__lbl_1_bss_7B19C (*(uptr (*)[2])&GHOST_BSS.unk_1C)
#endif
#ifdef __MWERKS__
s32 fn_1_EB8F4__fzgx_obj_lbl_1_bss_7B1A4;
u32 fn_1_EB8F4__lbl_1_bss_7B1A4__fzgx_offset_4;
u8 fn_1_EB8F4__fzgx_obj_lbl_1_bss_7B1AC;
u8 fn_1_EB8F4__lbl_1_bss_7B1AC__fzgx_offset_1;
u16 fn_1_EB8F4__lbl_1_bss_7B1AC__fzgx_offset_2;
u32 fn_1_EB8F4__lbl_1_bss_7B1AC__fzgx_offset_4[1269];
u8 fn_1_EB8F4__fzgx_obj_lbl_1_bss_7C584;
u8 fn_1_EB8F4__lbl_1_bss_7C584__fzgx_offset_1;
u16 fn_1_EB8F4__lbl_1_bss_7C584__fzgx_offset_2;
u32 fn_1_EB8F4__lbl_1_bss_7C584__fzgx_offset_4[176];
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
u32 fn_1_EB8F4__lbl_1_bss_7C848[2];
#else
#define fn_1_EB8F4__lbl_1_bss_7C848 (*(u32 (*)[2])&GHOST_BSS.unk_16C8)
#endif
#ifdef __MWERKS__
u32 fn_1_EB8F4__lbl_1_bss_7C850[3];
#else
#define fn_1_EB8F4__lbl_1_bss_7C850 (*(u32 (*)[3])&GHOST_BSS.unk_16D0)
#endif
#ifdef __MWERKS__
u32 fn_1_EB8F4__fzgx_obj_lbl_1_bss_7C85C[28];
u8 fn_1_EB8F4__lbl_1_bss_7C85C__fzgx_offset_70;
u8 fn_1_EB8F4__lbl_1_bss_7C85C__fzgx_offset_71;
u16 fn_1_EB8F4__lbl_1_bss_7C85C__fzgx_offset_72;
u32 fn_1_EB8F4__lbl_1_bss_7C8CE__fzgx_offset_2[17];
#else
#include "fzgx_interior.h"
#define fn_1_EB8F4__fzgx_obj_lbl_1_bss_7C85C (*(u32 (*)[28])&GHOST_BSS.unk_16DC)
#define fn_1_EB8F4__lbl_1_bss_7C85C__fzgx_offset_70 (*(u8 *)&GHOST_BSS.unk_174C)
#define fn_1_EB8F4__lbl_1_bss_7C85C__fzgx_offset_71 (*(u8 *)&GHOST_BSS.unk_174D)
#define fn_1_EB8F4__lbl_1_bss_7C85C__fzgx_offset_72 (*(u16 *)&GHOST_BSS.unk_174E)
#define fn_1_EB8F4__lbl_1_bss_7C8CE__fzgx_offset_2 (*(uptr (*)[17])&GHOST_BSS.unk_1750)
#endif
#ifdef __MWERKS__
u32 fn_1_EB8F4__lbl_1_bss_7C914[13];
#else
#define fn_1_EB8F4__lbl_1_bss_7C914 (*(uptr (*)[13])&GHOST_BSS.unk_1794[0])
#endif
#ifdef __MWERKS__
u32 fn_1_EB8F4__lbl_1_bss_7C948;
#else
#define fn_1_EB8F4__lbl_1_bss_7C948 (*(u32 *)&GHOST_BSS.unk_17C8)
#endif
#ifdef __MWERKS__
u32 fn_1_EB8F4__lbl_1_bss_7C94C[67];
#else
#define fn_1_EB8F4__lbl_1_bss_7C94C (*(u32 (*)[67])&GHOST_BSS.unk_17CC)
#endif
#ifdef __MWERKS__
u32 fn_1_EB8F4__lbl_1_bss_7CA58[2020];
#else
#define fn_1_EB8F4__lbl_1_bss_7CA58 (*(u32 (*)[2020])&GHOST_BSS.arr_18D8)
#endif
#ifdef __MWERKS__
u32 fn_1_EB8F4__lbl_1_bss_7E9E8__fzgx_offset_0[4];
s32 fn_1_EB8F4__lbl_1_bss_7E9E8__fzgx_offset_10;
s32 fn_1_EB8F4__lbl_1_bss_7E9E8__fzgx_offset_14;
#else
#include "fzgx_interior.h"
#define fn_1_EB8F4__lbl_1_bss_7E9E8__fzgx_offset_0 (*(u32 (*)[4])&GHOST_BSS.arr_3868)
#define fn_1_EB8F4__lbl_1_bss_7E9E8__fzgx_offset_10 (*(s32 *)&GHOST_BSS.unk_3878)
#define fn_1_EB8F4__lbl_1_bss_7E9E8__fzgx_offset_14 (*(s32 *)&GHOST_BSS.unk_387C)
#endif
#ifdef __MWERKS__
u8 fn_1_EB8F4__lbl_1_bss_7EA00;
#else
#define fn_1_EB8F4__lbl_1_bss_7EA00 (*(u8 *)&GHOST_BSS.unk_3880)
#endif
#ifdef __MWERKS__
u8 fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_1;
u16 fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_2;
s32 fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_4;
s32 fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_8;
u8 fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_C;
u8 fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_D;
u16 fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_E;
s32 fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_10;
u32 fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_14[9];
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
static void fn_1_EB8F4_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_EB8F4__fzgx_obj_lbl_1_bss_7B180;
    s = *(u8 *)&fn_1_EB8F4__fzgx_obj_lbl_1_bss_7B188;
    s = *(u8 *)&fn_1_EB8F4__lbl_1_bss_7B190;
    s = *(u8 *)&fn_1_EB8F4__lbl_1_bss_7B198;
    s = *(u8 *)&fn_1_EB8F4__lbl_1_bss_7B19C;
    s = *(u8 *)&fn_1_EB8F4__fzgx_obj_lbl_1_bss_7B1A4;
    s = *(u8 *)&fn_1_EB8F4__lbl_1_bss_7B1A4__fzgx_offset_4;
    s = fn_1_EB8F4__fzgx_obj_lbl_1_bss_7B1AC;
    s = fn_1_EB8F4__lbl_1_bss_7B1AC__fzgx_offset_1;
    s = *(u8 *)&fn_1_EB8F4__lbl_1_bss_7B1AC__fzgx_offset_2;
    s = *(u8 *)&fn_1_EB8F4__lbl_1_bss_7B1AC__fzgx_offset_4;
    s = fn_1_EB8F4__fzgx_obj_lbl_1_bss_7C584;
    s = fn_1_EB8F4__lbl_1_bss_7C584__fzgx_offset_1;
    s = *(u8 *)&fn_1_EB8F4__lbl_1_bss_7C584__fzgx_offset_2;
    s = *(u8 *)&fn_1_EB8F4__lbl_1_bss_7C584__fzgx_offset_4;
    s = *(u8 *)&fn_1_EB8F4__lbl_1_bss_7C848;
    s = *(u8 *)&fn_1_EB8F4__lbl_1_bss_7C850;
    s = *(u8 *)&fn_1_EB8F4__fzgx_obj_lbl_1_bss_7C85C;
    s = fn_1_EB8F4__lbl_1_bss_7C85C__fzgx_offset_70;
    s = fn_1_EB8F4__lbl_1_bss_7C85C__fzgx_offset_71;
    s = *(u8 *)&fn_1_EB8F4__lbl_1_bss_7C85C__fzgx_offset_72;
    s = *(u8 *)&fn_1_EB8F4__lbl_1_bss_7C8CE__fzgx_offset_2;
    s = *(u8 *)&fn_1_EB8F4__lbl_1_bss_7C914;
    s = *(u8 *)&fn_1_EB8F4__lbl_1_bss_7C948;
    s = *(u8 *)&fn_1_EB8F4__lbl_1_bss_7C94C;
    s = *(u8 *)&fn_1_EB8F4__lbl_1_bss_7CA58;
    s = *(u8 *)&fn_1_EB8F4__lbl_1_bss_7E9E8__fzgx_offset_0;
    s = *(u8 *)&fn_1_EB8F4__lbl_1_bss_7E9E8__fzgx_offset_10;
    s = *(u8 *)&fn_1_EB8F4__lbl_1_bss_7E9E8__fzgx_offset_14;
    s = fn_1_EB8F4__lbl_1_bss_7EA00;
    s = fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_1;
    s = *(u8 *)&fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_2;
    s = *(u8 *)&fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_4;
    s = *(u8 *)&fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_8;
    s = fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_C;
    s = fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_D;
    s = *(u8 *)&fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_E;
    s = *(u8 *)&fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_10;
    s = *(u8 *)&fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_14;
}
#pragma section code_type ".text"


typedef struct {
    u32 unk_0;
    u32 unk_4;
} fn_1_EB8F4_Bss7B180;

void fn_1_EB8F4(void)
{
    fn_1_EB8F4_Bss7B180 *bssBase = ((void *)&fn_1_EB8F4__fzgx_obj_lbl_1_bss_7B180);
#define lbl_1_bss_7B180 (*bssBase)
    DrawPacket arrow;
    DrawPacket selection;
    DrawPacket badge;
    char name[32];
    u32 panelColor;
    u32 selectionColor;
    u32 staffOnColor;
    u32 staffOffColor;
    u32 badgeColor;
    u32 ghostOnColor;
    u32 ghostOffColor;
    s16 courseA;
    s16 courseB;
    u32 count;
    u32 current;
    u32 shown;
    u8 hasStaff;
    u32 row;
    u32 i;
    u32 matches;
    u32 index;
    u32 marked;
    u32 courseIndex;
    u32 height;
    s32 oldTimer;
    s32 cursor;
    f32 t;
    f64 pulse;
    u8 *entry;

    panelColor = lbl_1_rodata_6B70;
    if (fn_1_B7C00()) return;
    if ((fn_1_EB8F4__fzgx_obj_lbl_1_bss_7B1A4) == 0) return;
    if (fn_1_B7E98(0) == 0 && fn_1_B7E98(1) == 0) {
        fn_1_EC910();
        return;
    }
    if (lbl_1_bss_8B3A0.unk_90 != (fn_1_EB8F4__lbl_1_bss_7E9E8__fzgx_offset_10)) {
        fn_1_EB8F4__lbl_1_bss_7E9E8__fzgx_offset_10 = lbl_1_bss_8B3A0.unk_90;
        fn_1_EB8F4__lbl_1_bss_7EA00 = 0;
        fn_1_F1D70();
        fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_10 = 0;
    }
    {
        u32 padB, padA;
        if (((padA = lbl_1_bss_9F8[0].unk_10) & 1) || ((padB = lbl_1_bss_9F8[0].unk_12) & 1) ||
            ((padA >> 1) & 1) || ((padB >> 1) & 1) || ((lbl_1_bss_9F8[0].unk_8 >> 9) & 1)) {
            fn_1_EB8F4__lbl_1_bss_7EA00 = 0;
            fn_1_F1D70();
            fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_10 = 0;
        }
    }
    if (fn_1_F21B8(lbl_1_bss_8B3A0.unk_90)) {
        hasStaff = 1;
        count = 1;
    } else {
        hasStaff = 0;
        count = 0;
    }
    if ((fn_1_EB8F4__fzgx_obj_lbl_1_bss_7B1A4) != 0) {
        for (i = 0; i < 127; i++) {
            if (lbl_1_bss_8B3A0.unk_90 == ((GhostRow *)(&fn_1_EB8F4__fzgx_obj_lbl_1_bss_7B1AC))[i].course) count++;
        }
    }
    if (count == 0) return;
    oldTimer = (*(u32 *)&fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_4);
    fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_4 = oldTimer - 1;
    if (oldTimer > 0) {
        t = (20 - (fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_4)) / lbl_1_rodata_6B94;
        if (count < 7) {
            height = count * 244 / 7;
            fn_1_53B14((u8 *)&panelColor, lbl_1_rodata_6B98,
                (210 - ((244 - height) >> 1)),
                lbl_1_rodata_6B9C * t, t * (height + 10), lbl_1_rodata_6BA0);
        } else {
            fn_1_53B14((u8 *)&panelColor, lbl_1_rodata_6B98, lbl_1_rodata_6BA4,
                lbl_1_rodata_6B9C * t, lbl_1_rodata_6BA8 * t, lbl_1_rodata_6BA0);
        }
        return;
    }
    {
        fn_1_EB8F4_text((u8 *)&panelColor,
            lbl_1_rodata_6BAC, lbl_1_rodata_6BB0, lbl_1_rodata_6BB4, lbl_1_rodata_6BB8, lbl_1_rodata_6BBC,
            EB8F4_TITLE);
    }
    if (count < 7) {
        height = count * 244 / 7;
        fn_1_53B14((u8 *)&panelColor, lbl_1_rodata_6BC0,
            (210 - ((244 - height) >> 1)), lbl_1_rodata_6BC4,
            (height + 10), lbl_1_rodata_6BA0);
        fn_1_BFE20(0x265, 0x58, lbl_1_rodata_6BC8, lbl_1_rodata_6BCC,
            height, lbl_1_rodata_6B60, lbl_1_rodata_6BD0);
    } else {
        fn_1_53B14((u8 *)&panelColor, lbl_1_rodata_6BC0, lbl_1_rodata_6BA4,
            lbl_1_rodata_6BC4, lbl_1_rodata_6BA8, lbl_1_rodata_6BA0);
        fn_1_BFE20(0x265, 0x58, lbl_1_rodata_6BC8, lbl_1_rodata_6BCC,
            lbl_1_rodata_6BD4, (fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_10) / (f32)count, lbl_1_rodata_6BD8 / count);
    }
    if ((lbl_1_bss_9F8[0].unk_8 >> 10) & 1) {
        if (fn_1_EB8F4__lbl_1_bss_7EA00 == 0 && hasStaff) {
            index = 0;
        } else {
            matches = 0;
            for (index = 0; index < 127; index++) {
                if (lbl_1_bss_8B3A0.unk_90 == ((GhostRow *)(&fn_1_EB8F4__fzgx_obj_lbl_1_bss_7B1AC))[index].course) {
                    if (hasStaff) {
                        if (matches == (uptr)fn_1_EB8F4__lbl_1_bss_7EA00 - 1) { index++; break; }
                    } else {
                        if (matches == fn_1_EB8F4__lbl_1_bss_7EA00) { index++; break; }
                    }
                    matches++;
                }
            }
        }
        marked = index;
        if ((s32)ghost_test_flag(index) == 0) fn_1_A2D84(0xA9011100);
        else fn_1_A2D84(0xA9011000);
        if ((s32)ghost_test_flag(marked) == 0) {
            int activeCount = 0;
            for (i = 0; i < 127; i++) {
                if ((u32)activeCount >= 4) fn_1_F1E30(i);
                if ((s32)ghost_test_flag(i) != 0) activeCount++;
            }
        }
        fn_1_F1ED0(marked);
    }
    if (((lbl_1_bss_9F8[0].unk_10 >> 3) & 1) || ((lbl_1_bss_9F8[0].unk_12 >> 3) & 1)) {
        fn_1_A2D84(0xA9011300);
        fn_1_EB8F4__lbl_1_bss_7EA00 = (fn_1_EB8F4__lbl_1_bss_7EA00 + count - 1) % count;
    } else if (((lbl_1_bss_9F8[0].unk_10 >> 2) & 1) || ((lbl_1_bss_9F8[0].unk_12 >> 2) & 1)) {
        fn_1_A2D84(0xA9011300);
        fn_1_EB8F4__lbl_1_bss_7EA00 = (fn_1_EB8F4__lbl_1_bss_7EA00 + count + 1) % count;
    }
    cursor = fn_1_EB8F4__lbl_1_bss_7EA00;
    if (cursor < (s32)(*(u32 *)&fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_10)) (*(u32 *)&fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_10) = cursor;
    if (cursor - (s32)(*(u32 *)&fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_10) > 6) (*(u32 *)&fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_10) = cursor - 6;
    if ((fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_10) < 0) (fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_10) = 0;
    if (fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_10 > count - 7) (fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_10) = count - 7;
    if (count > 7) {
        if ((fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_10) > 0) {
            DRAW_PACKET_FROM_TEMPLATE(arrow);
            PW(arrow,0) = 0x9A00;
            PF(arrow,4) = lbl_1_rodata_6BDC;
            PF(arrow,8) = lbl_1_rodata_6BE0;
            PW(arrow,0x30) = 10;
            PW(arrow,0x38) = lbl_1_rodata_6B74;
            PH(arrow,0x28) = 0x4000;
            PF(arrow,0x10) *= lbl_1_rodata_6BE8 + lbl_1_rodata_6BF0 * __fabs(lbl_8006D188((lbl_801A66A0 << 9)));
            PF(arrow,0x14) *= lbl_1_rodata_6BE8 + lbl_1_rodata_6BF0 * __fabs(lbl_8006D188((lbl_801A66A0 << 9)));
            PF(arrow,0x2C) = lbl_1_rodata_6BF8 - lbl_1_rodata_6C00 * __fabs(lbl_8006D188((lbl_801A66A0 << 9)));
            fn_1_4F734(&arrow.packet);
        }
        if (fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_10 < count - 7) {
            DRAW_PACKET_FROM_TEMPLATE(arrow);
            PW(arrow,0) = 0x9A00;
            PF(arrow,4) = lbl_1_rodata_6BDC;
            PF(arrow,8) = lbl_1_rodata_6C08;
            PW(arrow,0x30) = 10;
            PW(arrow,0x38) = lbl_1_rodata_6B78;
            PH(arrow,0x28) = -0x4000;
            PF(arrow,0x10) *= lbl_1_rodata_6BE8 + lbl_1_rodata_6BF0 * __fabs(lbl_8006D188((lbl_801A66A0 << 9)));
            PF(arrow,0x14) *= lbl_1_rodata_6BE8 + lbl_1_rodata_6BF0 * __fabs(lbl_8006D188((lbl_801A66A0 << 9)));
            PF(arrow,0x2C) = lbl_1_rodata_6BF8 - lbl_1_rodata_6C00 * __fabs(lbl_8006D188((lbl_801A66A0 << 9)));
            fn_1_4F734(&arrow.packet);
        }
    }
    DRAW_PACKET_FROM_TEMPLATE(selection);
    PW(selection,0) = 18;
    PF(selection,0x10) = lbl_1_rodata_6C0C;
    PF(selection,0x14) = lbl_1_rodata_6C10;
    PF(selection,4) = lbl_1_rodata_6C14;
    PF(selection,8) = (88 + (fn_1_EB8F4__lbl_1_bss_7EA00 - (fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_10)) * 35);
    PF(selection,0x2C) = lbl_1_rodata_6C18;
    selectionColor = lbl_1_rodata_6B7C;
    ((u8 *)&selectionColor)[2] = lbl_1_rodata_6C20 + lbl_1_rodata_6C28 * __fabs(lbl_8006D188((lbl_801A66A0 << 9)));
    PF(selection,0xc) = lbl_1_rodata_6C30;
    PW(selection,0x38) = selectionColor;
    fn_1_4F734(&selection.packet);
    fn_1_49410();
    fn_1_49614();
    fn_1_4955C(lbl_1_rodata_6C34, lbl_1_rodata_6C34);
    fn_1_4966C(lbl_1_rodata_6C38, lbl_1_rodata_6B60);
    fn_1_4954C(lbl_1_rodata_6C3C);
#if VERSION != VERSION_JPN
    if ((s32)lbl_801A66B4 != 5) {
        fn_1_495B0(0x80000000);
        fn_1_49590(lbl_1_rodata_6BBC);
        fn_1_4966C(lbl_1_rodata_6B60, lbl_1_rodata_6B60);
    }
#endif
    if (count != 0) {
        current = fn_1_EB8F4__lbl_1_bss_7EA00__fzgx_offset_10;
        shown = 0;
        row = 0;
        while (current < 127) {
            if (shown <= 6) {
                if (current == 0 && hasStaff) {
                    fn_1_12EF80(lbl_1_bss_8B3A0.unk_90, &courseA, &courseB);
                    courseIndex = courseB + (courseA - 1) * 6;
#if VERSION != VERSION_JPN
                    if ((s32)lbl_801A66B4 != 5) fn_1_4966C(lbl_1_rodata_6B60, lbl_1_rodata_6B60);
#endif
                    if ((s32)ghost_test_flag(0) != 0) {
                        staffOnColor = lbl_1_rodata_6B80;
                        fn_1_49514(FONT_COLOR_BYTES_AT(&staffOnColor));
                    } else {
                        staffOffColor = lbl_1_rodata_6B84;
                        fn_1_49514(FONT_COLOR_BYTES_AT(&staffOffColor));
                    }
                    fn_1_496FC(lbl_1_rodata_6C40, (row + 92));
                    fn_1_4AE0C(EB8F4_NAMES_3E4DC[lbl_801A66B4]);
                    fn_1_496FC(lbl_1_rodata_6C44, (row + 105));
#if VERSION != VERSION_JPN
                    fn_1_4966C(lbl_1_rodata_6C38, lbl_1_rodata_6B60);
#endif
#ifndef __MWERKS__
                    /* courseA == 0 (value -1 of fn_1_12EF80's table) indexes below the table, as in fn_1_F2740 (M-058): retail reads
                       the last words of lbl_1_data_3E53C, which is not adjacent here */
                    if ((s32)courseIndex < 0 && (s32)courseIndex >= -30)
                        courseIndex = ((u32 *)lbl_1_data_3E53C)[30 + (s32)courseIndex];
                    else
#endif
                    courseIndex = fn_1_EB8F4__lbl_1_data_3E5B4[courseIndex];
                    fn_1_4AE0C(fzgx_pool_init_lbl_1_data_3E718.v, (courseIndex >> 20) & 255, (courseIndex >> 12) & 255, courseIndex & 4095);
                    if (fn_1_F2280(lbl_1_bss_8B3A0.unk_90)) {
                        DRAW_PACKET_FROM_TEMPLATE(badge);
                        PW(badge,0) = 0xA107;
                        PW(badge,0x30) = 10;
                        PF(badge,0x18) = lbl_1_rodata_6BBC;
                        PF(badge,0x20) = lbl_1_rodata_6C48;
                        PF(badge,4) = lbl_1_rodata_6C4C;
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
                        PF(badge,8) = (row + 112);
#else
                        PF(badge,8) = (row + 99);
#endif
                        if (__fabs(lbl_8006D188((lbl_801A66A0 << 9))) < lbl_1_rodata_6C50) {
                            pulse = lbl_1_rodata_6C50;
                        } else if (__fabs(lbl_8006D188((lbl_801A66A0 << 9))) > lbl_1_rodata_6BF8) {
                            pulse = lbl_1_rodata_6BF8;
                        } else {
                            pulse = __fabs(lbl_8006D188((lbl_801A66A0 << 9)));
                        }
                        PF(badge,0x10) = lbl_1_rodata_6C58 * (lbl_1_rodata_6C60 * pulse);
                        PF(badge,0x14) = lbl_1_rodata_6C68;
                        badgeColor = lbl_1_rodata_6B88;
                        ((u8 *)&badgeColor)[0] = lbl_1_rodata_6C70 + lbl_1_rodata_6C78 * __fabs(lbl_8006D188((lbl_801A66A0 << 9)));
                        ((u8 *)&badgeColor)[1] = lbl_1_rodata_6C70 + lbl_1_rodata_6C78 * __fabs(lbl_8006D188((lbl_801A66A0 << 9)));
                        ((u8 *)&badgeColor)[2] = lbl_1_rodata_6C70 + lbl_1_rodata_6C78 * __fabs(lbl_8006D188((lbl_801A66A0 << 9)));
                        PF(badge,0xc) = lbl_1_rodata_6C80;
                        PW(badge,0x38) = badgeColor;
                        fn_1_4F734(&badge.packet);
                    }
                    shown++;
                    row += 35;
                } else {
#if VERSION != VERSION_JPN
                    if ((s32)lbl_801A66B4 != 5) fn_1_4966C(lbl_1_rodata_6B60, lbl_1_rodata_6B60);
#endif
                    matches = 0;
                    for (index = 0; index < 127; index++) {
                        if (lbl_1_bss_8B3A0.unk_90 == ((GhostRow *)(&fn_1_EB8F4__fzgx_obj_lbl_1_bss_7B1AC))[index].course) {
                            if (hasStaff) {
                                if (matches == current - 1) { index++; break; }
                            } else {
                                if (matches == current) { index++; break; }
                            }
                            matches++;
                        }
                    }
                    if (index < 127) {
                        if ((s32)ghost_test_flag(index) != 0) {
                            ghostOnColor = lbl_1_rodata_6B8C;
                            fn_1_49514(FONT_COLOR_BYTES_AT(&ghostOnColor));
                        } else {
                            ghostOffColor = lbl_1_rodata_6B90;
                            fn_1_49514(FONT_COLOR_BYTES_AT(&ghostOffColor));
                        }
                        entry = (u8 *)&((GhostRow *)(&fn_1_EB8F4__fzgx_obj_lbl_1_bss_7B1AC))[index];
                        if (entry[-0x25]) {
                            fn_1_496FC(lbl_1_rodata_6C40, (row + 92));
                            if (entry[-0x28] >= 0x29 && entry[-0x28] < 0x3a)
                                fn_1_4AE0C(fzgx_pool_init_lbl_1_data_3E728.v, EB8F4_NAMES_3E4A4[lbl_801A66B4]);
                            else
                                fn_1_4AE0C(fzgx_pool_init_lbl_1_data_3E728.v, fn_1_7F49C(entry[-0x28], (s16)lbl_801A66B4, name));
#if VERSION != VERSION_JPN
                            fn_1_4966C(lbl_1_rodata_6C38, lbl_1_rodata_6B60);
#endif
                            fn_1_496FC(lbl_1_rodata_6C44, (row + 105));
                            fn_1_4AE0C(fzgx_pool_init_lbl_1_data_3E718.v, entry[-4], entry[-3], *(u16 *)(entry-2));
                            shown++;
                            row += 35;
                        }
                    }
                }
            }
            current++;
        }
    }
    fn_1_49410();
    fn_1_49614();
}
#undef PANEL_COLOR
#undef PF
#undef PW
#undef PH
#undef PC
#undef PB
#undef lbl_1_bss_7B180
#pragma fp_contract reset
/* fzgx:end fn_1_EB8F4 */

/* fzgx:begin fn_1_EC900 */
// Return the current ghost state value.
u32 fn_1_EC900(void) {
    return lbl_1_bss_7B1A4;
}
/* fzgx:end fn_1_EC900 */

/* fzgx:begin fn_1_EC910 */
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
} fn_1_EC910_GhostRecord;

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_EC910__fzgx_obj_lbl_1_bss_7B180[2];
u32 fn_1_EC910__lbl_1_bss_7B188__fzgx_offset_0[2];
u32 fn_1_EC910__lbl_1_bss_7B190__fzgx_offset_0[2];
u32 fn_1_EC910__lbl_1_bss_7B198__fzgx_offset_0[1];
#else
#define fn_1_EC910__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#define fn_1_EC910__lbl_1_bss_7B188__fzgx_offset_0 (*(u32 (*)[2])&GHOST_BSS.unk_8)
#define fn_1_EC910__lbl_1_bss_7B190__fzgx_offset_0 (*(u32 (*)[2])&GHOST_BSS.unk_10)
#define fn_1_EC910__lbl_1_bss_7B198__fzgx_offset_0 (*(u32 (*)[1])&GHOST_BSS.unk_18)
#endif
#ifdef __MWERKS__
u32 fn_1_EC910__lbl_1_bss_7B19C__fzgx_offset_0[2];
#else
#define fn_1_EC910__lbl_1_bss_7B19C__fzgx_offset_0 (*(uptr (*)[2])&GHOST_BSS.unk_1C)
#endif
#ifdef __MWERKS__
s32 fn_1_EC910__lbl_1_bss_7B1A4__fzgx_offset_0;            /* load pending */
u32 fn_1_EC910__lbl_1_bss_7B1A4__fzgx_offset_4;
fn_1_EC910_GhostRecord fn_1_EC910__lbl_1_bss_7B1AC__fzgx_offset_0[127];  /* ghost headers */
#else
#define fn_1_EC910__lbl_1_bss_7B1A4__fzgx_offset_0 (*(s32 *)&GHOST_BSS.unk_24)
#define fn_1_EC910__lbl_1_bss_7B1A4__fzgx_offset_4 (*(u32 *)&GHOST_BSS.pad_28)
#define fn_1_EC910__lbl_1_bss_7B1AC__fzgx_offset_0 (*(fn_1_EC910_GhostRecord (*)[127])&GHOST_BSS.arr_2C)
#endif
#ifdef __MWERKS__
void *fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_0[127];      /* ghost data buffers */
#else
#define fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_0 (GHOST_BSS.unk_1404)
#endif
#ifdef __MWERKS__
void *fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_1FC[5];
#else
#define fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_1FC (*(void * (*)[5])&GHOST_BSS.unk_1600[0])
#endif
#ifdef __MWERKS__
void *fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_210[5];
#else
#define fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_210 (*(void * (*)[5])&GHOST_BSS.unk_1614[0])
#endif
#ifdef __MWERKS__
void *fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_224[5];
#else
#define fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_224 (*(void * (*)[5])&GHOST_BSS.unk_1628[0])
#endif
#ifdef __MWERKS__
void *fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_238[5];
#else
#define fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_238 (*(void * (*)[5])&GHOST_BSS.unk_163C[0])
#endif
#ifdef __MWERKS__
void *fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_24C[5];
#else
#define fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_24C (*(void * (*)[5])&GHOST_BSS.unk_1650[0])
#endif
#ifdef __MWERKS__
void *fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_260[5];
#else
#define fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_260 (*(void * (*)[5])&GHOST_BSS.unk_1664[0])
#endif
#ifdef __MWERKS__
void *fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_274[5];
#else
#define fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_274 (*(void * (*)[5])&GHOST_BSS.unk_1678[0])
#endif
#ifdef __MWERKS__
void *fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_288[5];
#else
#define fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_288 (*(void * (*)[5])&GHOST_BSS.unk_168C[0])
#endif
#ifdef __MWERKS__
void *fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_29C[5];
#else
#define fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_29C (*(void * (*)[5])&GHOST_BSS.unk_16A0[0])
#endif
#ifdef __MWERKS__
u32 fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_2B0[5];
u32 fn_1_EC910__lbl_1_bss_7C848__fzgx_offset_0[1];
u8 fn_1_EC910__lbl_1_bss_7C848__fzgx_offset_4;
u8 fn_1_EC910__lbl_1_bss_7C848__fzgx_offset_5;
u16 fn_1_EC910__lbl_1_bss_7C848__fzgx_offset_6;
u32 fn_1_EC910__lbl_1_bss_7C850__fzgx_offset_0[3];
u32 fn_1_EC910__lbl_1_bss_7C85C__fzgx_offset_0[28];
u8 fn_1_EC910__lbl_1_bss_7C85C__fzgx_offset_70;
u8 fn_1_EC910__lbl_1_bss_7C8CD__fzgx_offset_0;
u8 fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_0;           /* loaded ghost count */
u8 fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_1;
u32 fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_2;
u8 fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_6;
u8 fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_7;
u16 fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_8;
u32 fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_A[15];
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
u32 fn_1_EC910__lbl_1_bss_7C914__fzgx_offset_0[13];
#else
#define fn_1_EC910__lbl_1_bss_7C914__fzgx_offset_0 (*(uptr (*)[13])&GHOST_BSS.unk_1794[0])
#endif
#ifdef __MWERKS__
u32 fn_1_EC910__lbl_1_bss_7C948__fzgx_offset_0[1];
u32 fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_0[1];
#else
#define fn_1_EC910__lbl_1_bss_7C948__fzgx_offset_0 (*(u32 (*)[1])&GHOST_BSS.unk_17C8)
#define fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_0 (*(u32 (*)[1])&GHOST_BSS.unk_17CC)
#endif
#if VERSION == VERSION_JPN
u8 fn_1_EC910__fzgx_pool_gap_jp_run[0x38];
#endif
#ifdef __MWERKS__
struct { s16 value[5]; } fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_4;
#else
#define fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_4 (*(struct { s16 value[5]; } *)&GHOST_BSS.unk_17D0)
#endif
#ifdef __MWERKS__
u16 fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_E;
#else
#define fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_E (*(u16 *)&GHOST_BSS.pad_17DA)
#endif
#ifdef __MWERKS__
struct { u32 value[5]; } fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_10;
struct { u8 value[5][3]; } fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_24;
#else
#define fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_10 (*(struct { u32 value[5]; } *)&GHOST_BSS.unk_17DC)
#define fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_24 (*(struct { u8 value[5][3]; } *)&GHOST_BSS.unk_17F0)
#endif

/* the retail TU's .data up to this function's last string: MWCC addresses it off one section base */
#include "fzgx_endian.h"
u32 fn_1_EC910__fzgx_pool_table_0[55] = {
    FZGX_BE32_WORD(0x4F564552), FZGX_BE32_WORD(0x54414B45), 0x00000000, FZGX_BE32_WORD(0x4A554D50),
    0x00000000, FZGX_BE32_WORD(0x454E454D), FZGX_BE32_WORD(0x59484954), 0x00000000,
    FZGX_BE32_WORD(0x57414C4C), FZGX_BE32_WORD(0x48495400), FZGX_BE32_WORD(0x53494445), FZGX_BE32_WORD(0x42595349),
    FZGX_BE32_WORD(0x44450000), FZGX_BE32_WORD(0x53544152), FZGX_BE32_WORD(0x54000000), FZGX_BE32_WORD(0x474F414C),
    0x00000000, FZGX_BE32_WORD(0x4C415000), 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, FZGX_BE32_WORD(0x67686F73), FZGX_BE32_WORD(0x7430302E),
    FZGX_BE32_WORD(0x62696E00), FZGX_BE32_WORD(0x67686F73), FZGX_BE32_WORD(0x7430312E), FZGX_BE32_WORD(0x62696E00),
    FZGX_BE32_WORD(0x67686F73), FZGX_BE32_WORD(0x7430322E), FZGX_BE32_WORD(0x62696E00), 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000,
};
u32 fn_1_EC910__fzgx_pool_funcs_DC[17] = { 0 };
u32 fn_1_EC910__fzgx_pool_table_120[5] = { FZGX_BE32_WORD(0x4F726967), FZGX_BE32_WORD(0x696E616C), FZGX_BE32_WORD(0x204D6163), FZGX_BE32_WORD(0x68696E65), 0x00000000 };
u32 fn_1_EC910__fzgx_pool_table_134[1] = { 0x00000000 };
u32 fn_1_EC910__fzgx_pool_table_138[5] = { FZGX_BE32_WORD(0x8349838A), FZGX_BE32_WORD(0x83578369), FZGX_BE32_WORD(0x838B837D), FZGX_BE32_WORD(0x83568393), 0x00000000 };
u32 fn_1_EC910__fzgx_pool_ptrs_14C[6] = { 0 };
u32 fn_1_EC910__fzgx_pool_table_164[3] = { FZGX_BE32_WORD(0x53746166), FZGX_BE32_WORD(0x66204768), FZGX_BE32_WORD(0x6F737400) };
u32 fn_1_EC910__fzgx_pool_table_170[5] = { FZGX_BE32_WORD(0x8358835E), FZGX_BE32_WORD(0x83628374), FZGX_BE32_WORD(0x8353815B), FZGX_BE32_WORD(0x83588367), 0x00000000 };
u32 fn_1_EC910__fzgx_pool_ptrs_184[6] = { 0 };
#if VERSION != VERSION_JPN
u32 fn_1_EC910__fzgx_pool_table_19C[78] = {
    FZGX_BE32_WORD(0x53454C45), FZGX_BE32_WORD(0x43542047), FZGX_BE32_WORD(0x484F5354), 0x00000000,
    FZGX_BE32_WORD(0x47484F53), FZGX_BE32_WORD(0x54205345), FZGX_BE32_WORD(0x4C454354), 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0xFFFFFFFF, 0xFFFFFFFF,
    0xFFFF0000, 0xFFFFFFFF, 0x0000000C, 0x0000001D,
    0x0000000E, 0x00000017, 0x00000004, 0x00000000,
    0x00000016, 0x0000001D, 0x0000000C, 0x00000017,
    0x00000016, 0x00000000, 0x0000001D, 0x0000001B,
    0x00000004, 0x0000000F, 0x00000004, 0x00000000,
    0x0000001D, 0x00000011, 0x00000015, 0x0000000C,
    0x00000014, 0x00000000, 0x00000027, 0x00000005,
    0x0000001F, 0x00000004, 0x00000028, 0x0000001F,
    0x0003B3C4, 0x000382B3, 0x001382E7, 0x0013B38B,
    0x0020F129, 0x00000000, 0x0010714B, 0x002192B1,
    0x001230A9, 0x0021A322, 0x0011A225, 0x00000000,
    0x0022838D, 0x00218381, 0x0023B075, 0x00232128,
    0x00232328, 0x00000000, 0x0023A28A, 0x00209351,
    0x00206394, 0x0023B04C, 0x0020310C, 0x00000000,
    0x001062B2, 0x001260B2, 0x00206345, 0x00312110,
    0x003322E4, 0x0002E37D,
};
#else
u32 fn_1_EC910__fzgx_pool_table_19C[67] = { 1 };  /* GFZJ01 has 0x2C fewer bytes here */
#endif
char fn_1_EC910__fzgx_pool_str_2D4[8] = "ghost.c";
char fn_1_EC910__fzgx_pool_str_2DC[12] = "GhostCalc";
char fn_1_EC910__fzgx_pool_str_2E8[12] = "GhostDisp";
char fn_1_EC910__fzgx_pool_str_2F4[16] = "story_ghost/%s";
char fn_1_EC910__fzgx_pool_str_304[24] = "StoryGhost : %s  %d\n";
char fn_1_EC910__fzgx_pool_str_31C[28] = "./staff_ghost/ghost%d.dat";
char fn_1_EC910__fzgx_pool_str_338[16] = "pcarobj[%d]\n";
char fn_1_EC910__fzgx_pool_str_348[12] = "carobj[%d]\n";
char fn_1_EC910__fzgx_pool_str_354[16] = "save_\?\?\?[%d]\n";
char fn_1_EC910__fzgx_pool_str_364[16] = "vehicle_parts/";
char fn_1_EC910__fzgx_pool_str_374[4] = "..";
char fn_1_EC910__fzgx_pool_str_378[20] = "vehicle/%s_e.arc.lz";
char fn_1_EC910__fzgx_pool_str_38C[20] = "vehicle/%s_p.arc.lz";
char fn_1_EC910__fzgx_pool_str_3A0[12] = "vehicle/";
char fn_1_EC910__fzgx_pool_str_3AC[20] = "result_code: %d\n";
#if VERSION == VERSION_JPN
char fn_1_EC910__fzgx_pool_str_ghost_select[16] = "GHOST SELECT";
#endif
char fn_1_EC910__fzgx_pool_str_3C0[16] = "%02d:%02d:%03d";
char fn_1_EC910__fzgx_pool_str_3D0[4] = "%s";
char fn_1_EC910__fzgx_pool_str_3D4[16] = "ghost_data[%d]\n";

#pragma section code_type ".fzgxpool"
static void fn_1_EC910_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_EC910__fzgx_obj_lbl_1_bss_7B180;
    s = *(u8 *)&fn_1_EC910__lbl_1_bss_7B188__fzgx_offset_0;
    /* Native section-order primer. */ (void)*(volatile u8 *)&fn_1_EC910__lbl_1_bss_7B190__fzgx_offset_0;
    /* Native section-order primer. */ (void)*(volatile u8 *)&fn_1_EC910__lbl_1_bss_7B198__fzgx_offset_0;
    /* Native section-order primer. */ (void)*(volatile u8 *)&fn_1_EC910__lbl_1_bss_7B19C__fzgx_offset_0;
    s = *(u8 *)&fn_1_EC910__lbl_1_bss_7B1A4__fzgx_offset_0;
    s = *(u8 *)&fn_1_EC910__lbl_1_bss_7B1A4__fzgx_offset_4;
    s = *(u8 *)&fn_1_EC910__lbl_1_bss_7B1AC__fzgx_offset_0;
    s = *(u8 *)&fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_0;
    s = *(u8 *)&fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_1FC;
    s = *(u8 *)&fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_210;
    s = *(u8 *)&fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_224;
    s = *(u8 *)&fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_238;
    s = *(u8 *)&fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_24C;
    s = *(u8 *)&fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_260;
    s = *(u8 *)&fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_274;
    s = *(u8 *)&fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_288;
    s = *(u8 *)&fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_29C;
    s = *(u8 *)&fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_2B0;
    /* Native section-order primer. */ (void)*(volatile u8 *)&fn_1_EC910__lbl_1_bss_7C848__fzgx_offset_0;
    s = fn_1_EC910__lbl_1_bss_7C848__fzgx_offset_4;
    s = fn_1_EC910__lbl_1_bss_7C848__fzgx_offset_5;
    s = *(u8 *)&fn_1_EC910__lbl_1_bss_7C848__fzgx_offset_6;
    s = *(u8 *)&fn_1_EC910__lbl_1_bss_7C850__fzgx_offset_0;
    /* Native section-order primer. */ (void)*(volatile u8 *)&fn_1_EC910__lbl_1_bss_7C85C__fzgx_offset_0;
    s = fn_1_EC910__lbl_1_bss_7C85C__fzgx_offset_70;
    s = fn_1_EC910__lbl_1_bss_7C8CD__fzgx_offset_0;
    s = fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_0;
    s = fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_1;
    s = *(u8 *)&fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_2;
    s = fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_6;
    s = fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_7;
    s = *(u8 *)&fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_8;
    s = *(u8 *)&fn_1_EC910__lbl_1_bss_7C8CE__fzgx_offset_A;
    /* Native section-order primer. */ (void)*(volatile u8 *)&fn_1_EC910__lbl_1_bss_7C914__fzgx_offset_0;
    /* Native section-order primer. */ (void)*(volatile u8 *)&fn_1_EC910__lbl_1_bss_7C948__fzgx_offset_0;
    /* Native section-order primer. */ (void)*(volatile u8 *)&fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_0;
#if VERSION == VERSION_JPN
    s = fn_1_EC910__fzgx_pool_gap_jp_run[0];
#endif
    s = *(u8 *)&fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_4;
    s = *(u8 *)&fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_E;
    s = *(u8 *)&fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_10;
    s = *(u8 *)&fn_1_EC910__lbl_1_bss_7C94C__fzgx_offset_24;
}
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

void fn_1_EC910(void)
{
    char textA[256];
    char textB[256];
    char textC[256];
    Obj_1_bss_8B3A0 *state;
    fn_1_EC910_GhostRecord *rec;
    u8 *p;
    u32 i;
    u32 n;

    if (ghostPending == 0) {
        return;
    }
    state = &lbl_1_bss_8B3A0;
    ghostCount = 0;
    n = state->unk_90;
    ghostPending = 0;
    ghostId = 0xff;
    if (fn_1_F21B8(n) != 0 && (s32)ghost_test_flag(0) != 0) {
        sprintf(textA, fn_1_EC910__fzgx_pool_str_31C, ghostId = state->unk_90);
    }

    for (i = 0; i < 5; i++) {
        FREE_BUF(fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_1FC, VERSION_SELECT(0x85a, 0x85a, 0x82f))
        FREE_BUF(fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_210, VERSION_SELECT(0x85b, 0x85b, 0x830))
        FREE_BUF(fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_224, VERSION_SELECT(0x85c, 0x85c, 0x831))
        FREE_BUF(fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_238, VERSION_SELECT(0x85d, 0x85d, 0x832))
        FREE_BUF(fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_24C, VERSION_SELECT(0x85e, 0x85e, 0x833))
        FREE_BUF(fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_260, VERSION_SELECT(0x85f, 0x85f, 0x834))
        FREE_BUF(fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_274, VERSION_SELECT(0x860, 0x860, 0x835))
        FREE_BUF(fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_288, VERSION_SELECT(0x861, 0x861, 0x836))
        FREE_BUF(fn_1_EC910__lbl_1_bss_7C584__fzgx_offset_29C, VERSION_SELECT(0x862, 0x862, 0x837))
        sprintf(textB, fn_1_EC910__fzgx_pool_str_354, i);
    }

    ghostCount = 0;
    for (i = 0; i < 5; i++) {
        ghostKinds[i] = -1;
        ghostVals[i] = 0;
        ghostAttrs[i][0] = 0;
        ghostAttrs[i][1] = 0;
        ghostAttrs[i][2] = 0;
    }

    for (i = 0; i < 127; i++) {
        if ((s32)ghost_test_flag(i + 1) != 0) {
            rec = &ghostRecords[i];
            n = ghostCount;
            ghostAttrs[n][0] = rec->b5;
            ghostAttrs[n][1] = rec->b6;
            ghostKinds[n] = rec->kind;
            ghostVals[n] = rec->b4;
            ghostAttrs[n][2] = rec->b7;
            p = (u8 *)fn_1_4630(lbl_801A6410[0], 0x3ec0, ghostFile, VERSION_SELECT(0x87f, 0x87f, 0x854));
            fn_80008BEC(p, 0, 0x3ea8);
            *(fn_1_EC910_GhostRecord *)p = *rec;
            fn_80008BA8(p + 0x28, ghostData[i], rec->count << 4);
            fn_1_F1960(0xf24000 + ghostCount * 0x3ec0, p, 0x3ec0);
            fn_1_46B4(lbl_801A6410[0], (void *)p, ghostFile, VERSION_SELECT(0x895, 0x895, 0x86A));
            ghostCount++;
        }
    }

    ghostLoaded = ghostCount;
    if (fn_1_F21B8(state->unk_90) != 0 && (s32)ghost_test_flag(0) != 0) {
        ghostCount++;
    }

    for (i = 0; i < 127; i++) {
        if (ghostData[i] != NULL) {
            fn_1_46B4(lbl_801A6410[0], (void *)ghostData[i], ghostFile, VERSION_SELECT(0x8b0, 0x8b0, 0x885));
            sprintf(textC, fn_1_EC910__fzgx_pool_str_3D4, i);
            ghostData[i] = NULL;
        }
    }
    fn_1_F1D70();
}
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
/* fzgx:end fn_1_EC910 */

/* fzgx:begin fn_1_ECDFC */
// fn_1_ECDFC: empty in retail (single blr).
void fn_1_ECDFC(void) {
}
/* fzgx:end fn_1_ECDFC */

/* fzgx:begin fn_1_ECE00 */
// fn_1_ECE00: empty in retail (single blr).
void fn_1_ECE00(void) {
}
/* fzgx:end fn_1_ECE00 */

/* fzgx:begin fn_1_ECE04 */

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_ECE04__fzgx_obj_lbl_1_bss_7B180;
u32 fn_1_ECE04__lbl_1_bss_7B180__fzgx_offset_4;
u32 fn_1_ECE04__fzgx_obj_lbl_1_bss_7B188;
u32 fn_1_ECE04__lbl_1_bss_7B188__fzgx_offset_4;
#else
#define fn_1_ECE04__fzgx_obj_lbl_1_bss_7B180 (*(u32 *)&GHOST_BSS.unk_0)
#define fn_1_ECE04__lbl_1_bss_7B180__fzgx_offset_4 (*(u32 *)&GHOST_BSS.unk_4)
#define fn_1_ECE04__fzgx_obj_lbl_1_bss_7B188 (*(u32 *)&GHOST_BSS.unk_8)
#define fn_1_ECE04__lbl_1_bss_7B188__fzgx_offset_4 (*(u32 *)&GHOST_BSS.unk_C)
#endif
#ifdef __MWERKS__
u32 fn_1_ECE04__lbl_1_bss_7B190;
#else
#define fn_1_ECE04__lbl_1_bss_7B190 (*(u32 *)&GHOST_BSS.unk_10)
#endif
#ifdef __MWERKS__
u32 fn_1_ECE04__lbl_1_bss_7B190__fzgx_offset_4;
#else
#define fn_1_ECE04__lbl_1_bss_7B190__fzgx_offset_4 (*(u32 *)&GHOST_BSS.unk_14)
#endif
#ifdef __MWERKS__
s32 fn_1_ECE04__lbl_1_bss_7B198;
#else
#define fn_1_ECE04__lbl_1_bss_7B198 (*(s32 *)&GHOST_BSS.unk_18)
#endif
#ifdef __MWERKS__
u32 fn_1_ECE04__lbl_1_bss_7B19C[2];
#else
#define fn_1_ECE04__lbl_1_bss_7B19C (*(uptr (*)[2])&GHOST_BSS.unk_1C)
#endif
#ifdef __MWERKS__
u32 fn_1_ECE04__fzgx_obj_lbl_1_bss_7B1A4[2];
u32 fn_1_ECE04__fzgx_obj_lbl_1_bss_7B1AC[1270];
u32 fn_1_ECE04__fzgx_obj_lbl_1_bss_7C584[177];
#else
#define fn_1_ECE04__fzgx_obj_lbl_1_bss_7B1A4 (*(u32 (*)[2])&GHOST_BSS.unk_24)
#define fn_1_ECE04__fzgx_obj_lbl_1_bss_7B1AC (*(u32 (*)[1270])&GHOST_BSS.arr_2C)
#define fn_1_ECE04__fzgx_obj_lbl_1_bss_7C584 (*(uptr (*)[177])&GHOST_BSS.unk_1404[0])
#endif
#ifdef __MWERKS__
u32 fn_1_ECE04__lbl_1_bss_7C848[2];
#else
#define fn_1_ECE04__lbl_1_bss_7C848 (*(u32 (*)[2])&GHOST_BSS.unk_16C8)
#endif
#ifdef __MWERKS__
u32 fn_1_ECE04__lbl_1_bss_7C850[3];
#else
#define fn_1_ECE04__lbl_1_bss_7C850 (*(u32 (*)[3])&GHOST_BSS.unk_16D0)
#endif
#ifdef __MWERKS__
u32 fn_1_ECE04__fzgx_obj_lbl_1_bss_7C85C[2];
u32 fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_8;
u32 fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_C;
u32 fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_10[24];
u8 fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_70;
u8 fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_71;
u8 fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_72;
u8 fn_1_ECE04__lbl_1_bss_7C8CE__fzgx_offset_1;
u32 fn_1_ECE04__lbl_1_bss_7C8CE__fzgx_offset_2[17];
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
void *fn_1_ECE04__lbl_1_bss_7C914[5];
#else
#define fn_1_ECE04__lbl_1_bss_7C914 (*(void * (*)[5])&GHOST_BSS.unk_1794[0])
#endif
#ifdef __MWERKS__
u8 fn_1_ECE04__lbl_1_bss_7C914__fzgx_offset_14;
#else
#define fn_1_ECE04__lbl_1_bss_7C914__fzgx_offset_14 (*(u8 *)&GHOST_BSS.unk_17A8[0])
#endif
#ifdef __MWERKS__
u8 fn_1_ECE04__lbl_1_bss_7C914__fzgx_offset_15;
#else
#define fn_1_ECE04__lbl_1_bss_7C914__fzgx_offset_15 (*(u8 *)((u8 *)&GHOST_BSS.unk_17A8 + 0x1))
#endif
#ifdef __MWERKS__
u16 fn_1_ECE04__lbl_1_bss_7C914__fzgx_offset_16;
#else
#define fn_1_ECE04__lbl_1_bss_7C914__fzgx_offset_16 (*(u16 *)((u8 *)&GHOST_BSS.unk_17A8 + 0x2))
#endif
#ifdef __MWERKS__
u32 fn_1_ECE04__lbl_1_bss_7C914__fzgx_offset_18[7];
#else
#define fn_1_ECE04__lbl_1_bss_7C914__fzgx_offset_18 (*(uptr (*)[7])&GHOST_BSS.unk_17A8[1])
#endif
#ifdef __MWERKS__
u32 fn_1_ECE04__lbl_1_bss_7C948;
#else
#define fn_1_ECE04__lbl_1_bss_7C948 (*(u32 *)&GHOST_BSS.unk_17C8)
#endif
#ifdef __MWERKS__
#if VERSION != VERSION_JPN
u32 fn_1_ECE04__lbl_1_bss_7C94C[4];
#else
u32 fn_1_ECE04__lbl_1_bss_7C94C[1];
#endif
#else
#define fn_1_ECE04__lbl_1_bss_7C94C (*(u32 (*)[4])&GHOST_BSS.unk_17CC)
#endif
#ifdef __MWERKS__
#if VERSION != VERSION_JPN
s32 fn_1_ECE04__lbl_1_bss_7C94C__fzgx_offset_10[8];
u32 fn_1_ECE04__lbl_1_bss_7C94C__fzgx_offset_30[9];
u32 fn_1_ECE04__lbl_1_bss_7C94C__fzgx_offset_54;
u32 fn_1_ECE04__lbl_1_bss_7C94C__fzgx_offset_58[45];
#else
/* GFZJ01 places the 0x30-byte run of 7C94C (offset_10 ends it) after offset_58[0..4] */
u32 fn_1_ECE04__lbl_1_bss_7C94C__fzgx_offset_30[8];
u32 fn_1_ECE04__lbl_1_bss_7C94C__fzgx_offset_54;
u32 fn_1_ECE04__lbl_1_bss_7C94C__fzgx_offset_58[5];
u8 fn_1_ECE04__fzgx_pool_gap_jp_run_head[0xC];
s32 fn_1_ECE04__lbl_1_bss_7C94C__fzgx_offset_10[8];
u32 fn_1_ECE04__fzgx_pool_gap_jp_run_tail[41];
#endif
#else
#define fn_1_ECE04__lbl_1_bss_7C94C__fzgx_offset_10 (*(s32 (*)[8])&GHOST_BSS.unk_17DC)
#define fn_1_ECE04__lbl_1_bss_7C94C__fzgx_offset_30 (*(u32 (*)[9])&GHOST_BSS.unk_17FC)
#define fn_1_ECE04__lbl_1_bss_7C94C__fzgx_offset_54 (*(u32 *)&GHOST_BSS.unk_1820)
#define fn_1_ECE04__lbl_1_bss_7C94C__fzgx_offset_58 (*(u32 (*)[45])&GHOST_BSS.unk_1824)
#endif
#ifdef __MWERKS__
u32 fn_1_ECE04__lbl_1_bss_7CA58[60];
#else
#define fn_1_ECE04__lbl_1_bss_7CA58 (*(u32 (*)[60])&GHOST_BSS.arr_18D8)
#endif
#ifdef __MWERKS__
u8 fn_1_ECE04__lbl_1_bss_7CA58__fzgx_offset_F0[0x620];
u32 fn_1_ECE04__lbl_1_bss_7CA58__fzgx_offset_710[1568];
u32 fn_1_ECE04__fzgx_obj_lbl_1_bss_7E9E8[6];
#else
#define fn_1_ECE04__lbl_1_bss_7CA58__fzgx_offset_F0 (*(u8 (*)[1568])&GHOST_BSS.arr_19C8)
#define fn_1_ECE04__lbl_1_bss_7CA58__fzgx_offset_710 (*(u32 (*)[1568])&GHOST_BSS.unk_1FE8)
#define fn_1_ECE04__fzgx_obj_lbl_1_bss_7E9E8 (*(u32 (*)[6])&GHOST_BSS.arr_3868)
#endif
#ifdef __MWERKS__
u32 fn_1_ECE04__lbl_1_bss_7EA00[5];
#else
#define fn_1_ECE04__lbl_1_bss_7EA00 (*(u32 (*)[5])&GHOST_BSS.unk_3880)
#endif
#ifdef __MWERKS__
u32 fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_14;
#else
#define fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_14 (*(u32 *)&GHOST_BSS.unk_3894)
#endif
#ifdef __MWERKS__
void *fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_18;
#else
#define fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_18 (*(void * *)&GHOST_BSS.unk_3898)
#endif
#ifdef __MWERKS__
f32 fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_1C;
f32 fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_20;
u8 fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_24;
u8 fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_25;
u8 fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_26;
u8 fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_27;
u32 fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_28;
u32 fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_2C;
u32 fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_30;
u32 fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_34;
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
u32 fn_1_ECE04__lbl_1_bss_7EA38;
#else
#define fn_1_ECE04__lbl_1_bss_7EA38 (*(u32 *)&GHOST_BSS.unk_38B8)
#endif
#ifdef __MWERKS__
u32 fn_1_ECE04__lbl_1_bss_7EA38__fzgx_offset_4[158];
#else
#define fn_1_ECE04__lbl_1_bss_7EA38__fzgx_offset_4 (*(u32 (*)[158])&GHOST_BSS.unk_38BC)
#endif

#pragma section code_type ".fzgxpool"
static void fn_1_ECE04_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_ECE04__fzgx_obj_lbl_1_bss_7B180;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7B180__fzgx_offset_4;
    s = *(u8 *)&fn_1_ECE04__fzgx_obj_lbl_1_bss_7B188;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7B188__fzgx_offset_4;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7B190;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7B190__fzgx_offset_4;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7B198;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7B19C;
    s = *(u8 *)&fn_1_ECE04__fzgx_obj_lbl_1_bss_7B1A4;
    s = *(u8 *)&fn_1_ECE04__fzgx_obj_lbl_1_bss_7B1AC;
    s = *(u8 *)&fn_1_ECE04__fzgx_obj_lbl_1_bss_7C584;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7C848;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7C850;
    s = *(u8 *)&fn_1_ECE04__fzgx_obj_lbl_1_bss_7C85C;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_8;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_C;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_10;
    s = fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_70;
    s = fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_71;
    s = fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_72;
    s = fn_1_ECE04__lbl_1_bss_7C8CE__fzgx_offset_1;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7C8CE__fzgx_offset_2;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7C914;
    s = fn_1_ECE04__lbl_1_bss_7C914__fzgx_offset_14;
    s = fn_1_ECE04__lbl_1_bss_7C914__fzgx_offset_15;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7C914__fzgx_offset_16;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7C914__fzgx_offset_18;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7C948;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7C94C;
#if VERSION != VERSION_JPN
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7C94C__fzgx_offset_10;
#endif
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7C94C__fzgx_offset_30;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7C94C__fzgx_offset_54;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7C94C__fzgx_offset_58;
#if VERSION == VERSION_JPN
#ifdef __MWERKS__
    s = fn_1_ECE04__fzgx_pool_gap_jp_run_head[0];
#endif
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7C94C__fzgx_offset_10;
#ifdef __MWERKS__
    s = *(u8 *)&fn_1_ECE04__fzgx_pool_gap_jp_run_tail;
#endif
#endif
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7CA58;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7CA58__fzgx_offset_F0;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7CA58__fzgx_offset_710;
    s = *(u8 *)&fn_1_ECE04__fzgx_obj_lbl_1_bss_7E9E8;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7EA00;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_14;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_18;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_1C;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_20;
    s = fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_24;
    s = fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_25;
    s = fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_26;
    s = fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_27;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_28;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_2C;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_30;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_34;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7EA38;
    s = *(u8 *)&fn_1_ECE04__lbl_1_bss_7EA38__fzgx_offset_4;
}
#pragma section code_type ".text"

void fn_1_ECE04(void)
{
    

    fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_14 = 0;
    fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_70 = 0;
    fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_71 = 0;
    fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_18 = (void *)fn_1_8627C(0);
    fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_24 = 0;
    fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_1C = lbl_1_rodata_6B60;
    fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_20 = lbl_1_rodata_6B60;
    fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_25 = 0;
    fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_26 = 0;
    fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_28 = 0;
    if ((s32)fn_1_F2F34() == 0) {
        fn_1_ECE04__lbl_1_bss_7C94C__fzgx_offset_54 = 0;
        fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_2C = fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_8;
        fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_30 = fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_C;
        fn_1_ECE04__lbl_1_bss_7B188__fzgx_offset_4 = 0;
        fn_1_ECE04__fzgx_obj_lbl_1_bss_7B180 = 0;
        fn_1_ECE04__lbl_1_bss_7B190__fzgx_offset_4 = 0;
        fn_1_ECF88();
        lbl_1_data_3E530 = 2;
        fn_1_ECE04__lbl_1_bss_7EA00__fzgx_offset_34 = 0;
        fn_1_ECE04__lbl_1_bss_7EA38 = 0;
    } else {
        lbl_1_data_3E530 = 3;
    }
    {
        s32 *pd = fn_1_ECE04__lbl_1_bss_7C94C__fzgx_offset_10;
        void **pa = fn_1_ECE04__lbl_1_bss_7C914;
        u8 *pe = fn_1_ECE04__lbl_1_bss_7CA58__fzgx_offset_F0;
        void **pc = (*(void * (*)[13])&fn_1_ECE04__lbl_1_bss_7C914__fzgx_offset_14);
        u32 i;
        for (i = 0; i < fn_1_ECE04__lbl_1_bss_7C85C__fzgx_offset_72; i++) {
            if (*pd == 0) {
                fn_1_98634(lbl_1_rodata_6C90);
                fn_1_983CC(pe, *pa);
                fn_1_98634(lbl_1_rodata_6B60);
            } else {
                fn_1_98634(lbl_1_rodata_6C90);
                fn_1_983CC(pe, (u8 *)*pc + 2 * sizeof(CarPart) + 0x20);
                fn_1_98634(lbl_1_rodata_6B60);
            }
            pd++;
            pa++;
            pe += 0x620;
            pc++;
        }
    }
}
/* fzgx:end fn_1_ECE04 */

/* fzgx:begin fn_1_ECF68 */
void fn_1_ECF68(void) {
    fn_1_F23E8();
}
/* fzgx:end fn_1_ECF68 */

/* fzgx:begin fn_1_ECF88 */
void fn_1_ECF88(void) {
    GhostBss7B180 *p_lbl_1_bss_7B180;
    u32 v0;
    u32 v1;
    void *v3;
    u32 v8;
    f32 v9;
    f32 v14;
    void *v37;
    void *v36;
    u32 *v35;
    f32 **v34;
    u32 *v33;
    u16 *v32;
    void *v31;
    void *v30;
    void *v29;
    s32 v28;
    void *v19;
    u16 v39;
    u8 v42;
    s32 v46;
    u32 v44;
    f32 loc_1C[3][4];
    u32 loc_18;
    u32 loc_14;
    u32 loc_10;
    s16 loc_C;
    s16 loc_A;
    s16 loc_8;

    p_lbl_1_bss_7B180 = (GhostBss7B180 *)&lbl_1_bss_7B180;
    v0 = p_lbl_1_bss_7B180->unk_1820;
    v1 = ((v0 / 40 + p_lbl_1_bss_7B180->unk_38B4) << 4) + 40;
    if (v0 >= 28800 || v1 > 16000) {
        p_lbl_1_bss_7B180->unk_10 = 1;
    } else {
        p_lbl_1_bss_7B180->unk_38BC = lbl_1_rodata_6BD0 - v1 / lbl_1_rodata_6C94;
        v3 = fn_1_86254(0);
#ifndef __MWERKS__
        if (v3 == NULL) {
            return;
        }
#endif
        {
            /* These flag reads are separate snapshots in the retail code. */
            u32 mask = -((*(volatile u32 *)v3 >> 2) & 1);
            p_lbl_1_bss_7B180->unk_38C0 = (p_lbl_1_bss_7B180->unk_38C0 + 1) & mask;
        }
        /* Volatile: this flag read is a separate snapshot after the counter update. */
        if ((*(u32 *)v3 & 8) != 0) {
            p_lbl_1_bss_7B180->unk_38B8++;
        } else if (p_lbl_1_bss_7B180->unk_38B8 != 0) {
            p_lbl_1_bss_7B180->unk_38B8 = 0;
        }
        if ((s32)fn_1_F1588() != 0) {
            *(u8 *)p_lbl_1_bss_7B180->unk_38B0 = 1;
        } else {
            v1 = *(u32 *)v3;
            if ((v1 & 4) != 0 && (sptr)p_lbl_1_bss_7B180->unk_38C0 < 3) {
                for (v8 = p_lbl_1_bss_7B180->unk_0 - 14; v8 < p_lbl_1_bss_7B180->unk_0 - 10; v8++) {
                    if ((s32)v8 > 0) {
                        *(u8 *)(p_lbl_1_bss_7B180->unk_16E8 + v8) = 1;
                    }
                }
                p_lbl_1_bss_7B180->unk_14 = 1;
                *(u8 *)p_lbl_1_bss_7B180->unk_38B0 = 1;
            } else {
                if ((v1 & 0x800000) != 0 || (v1 & 0x10) != 0) {
                    f32 y = *(f32 *)((u8 *)v3 + 152);
                    v9 = *(f32 *)((u8 *)v3 + 148) * *(f32 *)((u8 *)v3 + 148);
                    v9 = __fmadds(y, y, v9);
                    v9 = __fmadds(*(f32 *)((u8 *)v3 + 156), *(f32 *)((u8 *)v3 + 156), v9);
                    v9 = lbl_8006D0B4(v9);
                    {
                    f64 speed = v9 / *(f32 *)((u8 *)v3 + 8);
                    if (lbl_1_rodata_6C98 * speed > lbl_1_rodata_6CA0) {
                        p_lbl_1_bss_7B180->unk_14 = 1;
                        *(u8 *)p_lbl_1_bss_7B180->unk_38B0 = 1;
                        /* Goto: this successful speed test skips the remaining flag tests. */
                        goto packed_flag;
                    }
                    }
                }
                if (*(u16 *)((u8 *)v3 + 532) == 60) {
                    p_lbl_1_bss_7B180->unk_14 = 1;
                    *(u8 *)p_lbl_1_bss_7B180->unk_38B0 = 1;
                } else if ((sptr)p_lbl_1_bss_7B180->unk_14 != 0) {
                    p_lbl_1_bss_7B180->unk_14 = 0;
                    *(u8 *)p_lbl_1_bss_7B180->unk_38B0 = 1;
                } else {
                    *(u8 *)p_lbl_1_bss_7B180->unk_38B0 = 0;
                }
            }
        }
packed_flag:
        if (*(u8 *)p_lbl_1_bss_7B180->unk_38B0 != 0) {
            p_lbl_1_bss_7B180->unk_38B4++;
        }
        fn_1_8645C(0, loc_1C);
        lbl_8006DBAC((Vec3 *)loc_1C);
        fn_8006F5C4(&loc_8, &loc_A, &loc_C);
        *(u8 *)(p_lbl_1_bss_7B180->unk_38AC + 2) = loc_C >> 8;
        *(u16 *)(p_lbl_1_bss_7B180->unk_38AC + 4) = loc_A;
        *(u8 *)(p_lbl_1_bss_7B180->unk_38AC + 3) = loc_8 >> 8;
        *(u8 *)p_lbl_1_bss_7B180->unk_38AC = p_lbl_1_bss_7B180->unk_0 - p_lbl_1_bss_7B180->unk_4;
        loc_18 = fn_1_F17B4(&loc_1C[0][3]);
        loc_14 = fn_1_F17B4(&loc_1C[1][3]);
        loc_10 = fn_1_F17B4(&loc_1C[2][3]);
        ghost_pack_bits((u32 *)(p_lbl_1_bss_7B180->unk_38AC + 8), &loc_18, &loc_14, &loc_10);

        v14 = ((CarProgress *)p_lbl_1_bss_7B180->unk_3898)->unk_100 / ((CarProgress *)p_lbl_1_bss_7B180->unk_3898)->unk_FC;
        p_lbl_1_bss_7B180->unk_38A0 = v14;
        if (lbl_1_rodata_6CA8 < v14 && p_lbl_1_bss_7B180->unk_389C < lbl_1_rodata_6CB0) {
            p_lbl_1_bss_7B180->unk_38A4--;
        } else if (lbl_1_rodata_6CA8 < p_lbl_1_bss_7B180->unk_389C && v14 < lbl_1_rodata_6CB0) {
            p_lbl_1_bss_7B180->unk_38A4++;
        }
        p_lbl_1_bss_7B180->unk_389C = v14;
        *(u8 *)(p_lbl_1_bss_7B180->unk_38AC + 1) = p_lbl_1_bss_7B180->unk_38A4;
        *(u16 *)(p_lbl_1_bss_7B180->unk_38AC + 6) = (s32)(lbl_1_rodata_6CB8 * p_lbl_1_bss_7B180->unk_38A0);
        p_lbl_1_bss_7B180->unk_38AC += 16;
        p_lbl_1_bss_7B180->unk_38B0++;
        p_lbl_1_bss_7B180->unk_1820++;
        p_lbl_1_bss_7B180->unk_4 = p_lbl_1_bss_7B180->unk_0;
        p_lbl_1_bss_7B180->unk_0++;

        if ((s32)lbl_1_data_3E52C == 2) {
            v19 = &p_lbl_1_bss_7B180->unk_39F0;
            v37 = p_lbl_1_bss_7B180->arr_38C4;
            v36 = &p_lbl_1_bss_7B180->unk_39B4;
            v35 = v19;
            v34 = p_lbl_1_bss_7B180->unk_1600;
            v33 = &p_lbl_1_bss_7B180->unk_1824;
            v32 = &p_lbl_1_bss_7B180->unk_1800;
            v31 = p_lbl_1_bss_7B180->arr_3A04;
            v30 = p_lbl_1_bss_7B180->arr_3AF4;
            v29 = p_lbl_1_bss_7B180->arr_19C8;
            for (v28 = 0; (u32)v28 < p_lbl_1_bss_7B180->unk_174E; v28++) {
                fn_1_F0D10(v28, v37);
                fn_1_F0B5C(v28, (V3 *)v36);
                fn_1_F0E00(v28, (s32 *)v35);
                if (fn_1_3F164() == 0) {
                    v39 = *v32;
                    if (v39 < ((f32 *)*v34)[*v33 - 1]) {
                        *v32 = v39 + 1;
                    }
                }
                fn_1_F0D10(v28, v31);
                fn_1_F0B5C(v28, (V3 *)v30);
                if ((sptr)p_lbl_1_bss_7B180->unk_17C8 != 0) {
                    fn_1_F143C((fn_1_F143C_FnObject *)v29, v28, (const f32 *)v30, (const f32 *)v36, v31);
                } else {
                    fn_80008BEC(v29, 0, 1568);
                }
                v37 = (u8 *)v37 + 48;
                v36 = (u8 *)v36 + 12;
                v35++;
                v34++;
                v33++;
                v32++;
                v31 = (u8 *)v31 + 48;
                v30 = (u8 *)v30 + 12;
                v29 = (u8 *)v29 + 1568;
            }
            if ((*(u32 *)v3 & 0x40000) != 0) {
                /* Keep the current-lap snapshot for the following comparisons. */
                s32 currentLap;
                /* Volatile: retain this lap snapshot for both comparisons below. */
                if ((s8)p_lbl_1_bss_7B180->unk_38A5 != (currentLap = *(s8 *)&p_lbl_1_bss_7B180->unk_38A4)) {
                    v42 = p_lbl_1_bss_7B180->unk_38A6;
                    if (currentLap > (s8)v42 && (s8)v42 < 3) {
                        p_lbl_1_bss_7B180->unk_38A6 = v42 + 1;
                        p_lbl_1_bss_7B180->unk_38A8 = 120;
                        v46 = 0xF0000001;
                        p_lbl_1_bss_7B180->unk_3B30 = v46;
                        for (v44 = 0; v44 < p_lbl_1_bss_7B180->unk_174E; v44++) {
                            if (v46 < *(s32 *)v19) {
                                v46 = *(s32 *)v19;
                            }
                            v19 = (u8 *)v19 + 4;
                        }
                        p_lbl_1_bss_7B180->unk_3B30 = v46;
                        if ((sptr)p_lbl_1_bss_7B180->unk_16D4 != 0) {
                            p_lbl_1_bss_7B180->unk_3B30 = v46 + p_lbl_1_bss_7B180->unk_16D4;
                        }
                    }
                }
            }
            p_lbl_1_bss_7B180->unk_38A5 = p_lbl_1_bss_7B180->unk_38A4;
        }
    }
}
/* fzgx:end fn_1_ECF88 */

/* fzgx:begin fn_1_ED540 noprologue */
#include "types.h"
#include "version.h"
#ifndef __MWERKS__
#include "rel/main_rel/ghost_state.h" /* GHOST_BSS: the block is also compiled alone (GFZJ01) */
#ifndef lbl_1_bss_960 /* rel/main_rel/game_mode.h names it in the whole file */
extern s16 lbl_1_bss_960; /* rel/main_rel/globals.h */
#endif
#endif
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
u32 fn_1_ED540__lbl_1_bss_7B180[2];
#else
#define fn_1_ED540__lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#endif
#ifdef __MWERKS__
s32 ghostActive;
#else
#define ghostActive (*(s32 *)&GHOST_BSS.unk_8)
#endif
#ifdef __MWERKS__
u32 fn_1_ED540__lbl_1_bss_7B188__fzgx_offset_4;
#else
#include "fzgx_interior.h"
#define fn_1_ED540__lbl_1_bss_7B188__fzgx_offset_4 (*(u32 *)&GHOST_BSS.unk_C)
#endif
#ifdef __MWERKS__
u32 fn_1_ED540__lbl_1_bss_7B190[2];
#else
#define fn_1_ED540__lbl_1_bss_7B190 (*(u32 (*)[2])&GHOST_BSS.unk_10)
#endif
#ifdef __MWERKS__
u32 fn_1_ED540__lbl_1_bss_7B198;
#else
#define fn_1_ED540__lbl_1_bss_7B198 (*(u32 *)&GHOST_BSS.unk_18)
#endif
#ifdef __MWERKS__
u32 fn_1_ED540__lbl_1_bss_7B19C;
#else
#define fn_1_ED540__lbl_1_bss_7B19C (*(uptr *)&GHOST_BSS.unk_1C)
#endif
#ifdef __MWERKS__
s32 ghostLastFlag;
#else
#define ghostLastFlag (*(s32 *)&GHOST_BSS.unk_20)
#endif
#ifdef __MWERKS__
u32 fn_1_ED540__lbl_1_bss_7B1A4[2];
#else
#define fn_1_ED540__lbl_1_bss_7B1A4 (*(u32 (*)[2])&GHOST_BSS.unk_24)
#endif
#ifdef __MWERKS__
u8 fn_1_ED540__lbl_1_bss_7B1AC[0x13D8];
#else
#define fn_1_ED540__lbl_1_bss_7B1AC (*(u8 (*)[0x13D8])&GHOST_BSS.arr_2C)
#endif
#ifdef __MWERKS__
u8 fn_1_ED540__lbl_1_bss_7C584[0x1FC];
#else
#define fn_1_ED540__lbl_1_bss_7C584 (*(u8 (*)[0x1FC])&GHOST_BSS.unk_1404[0])
#endif
#ifdef __MWERKS__
f32 * ghostKeyTable[5];
#else
#define ghostKeyTable (GHOST_BSS.unk_1600)
#endif
#ifdef __MWERKS__
u32 fn_1_ED540__lbl_1_bss_7C584__fzgx_offset_210[45];
#else
#include "fzgx_interior.h"
#define fn_1_ED540__lbl_1_bss_7C584__fzgx_offset_210 (*(uptr (*)[45])&GHOST_BSS.unk_1614[0])
#endif
#ifdef __MWERKS__
s32 ghostMode;
#else
#define ghostMode (*(s32 *)&GHOST_BSS.unk_16C8)
#endif
#ifdef __MWERKS__
u32 fn_1_ED540__lbl_1_bss_7C848__fzgx_offset_4;
#else
#include "fzgx_interior.h"
#define fn_1_ED540__lbl_1_bss_7C848__fzgx_offset_4 (*(u32 *)&GHOST_BSS.unk_16CC)
#endif
#ifdef __MWERKS__
u32 fn_1_ED540__lbl_1_bss_7C850;
#else
#define fn_1_ED540__lbl_1_bss_7C850 (*(u32 *)&GHOST_BSS.unk_16D0)
#endif
#ifdef __MWERKS__
s32 ghostBonus;
#else
#define ghostBonus (*(s32 *)&GHOST_BSS.unk_16D4)
#endif
#ifdef __MWERKS__
u32 fn_1_ED540__lbl_1_bss_7C850__fzgx_offset_8;
#else
#include "fzgx_interior.h"
#define fn_1_ED540__lbl_1_bss_7C850__fzgx_offset_8 (*(u32 *)&GHOST_BSS.unk_16D8)
#endif
#ifdef __MWERKS__
u8 fn_1_ED540__lbl_1_bss_7C85C[0x71];
#else
#define fn_1_ED540__lbl_1_bss_7C85C (*(u8 (*)[0x71])&GHOST_BSS.unk_16DC)
#endif
#ifdef __MWERKS__
u8 fn_1_ED540__lbl_1_bss_7C85C__fzgx_offset_71;
#else
#include "fzgx_interior.h"
#define fn_1_ED540__lbl_1_bss_7C85C__fzgx_offset_71 (*(u8 *)&GHOST_BSS.unk_174D)
#endif
#ifdef __MWERKS__
u8 ghostCount;
#else
#define ghostCount (*(u8 *)&GHOST_BSS.unk_174E)
#endif
#ifdef __MWERKS__
u8 fn_1_ED540__lbl_1_bss_7C8CE__fzgx_offset_1;
u32 fn_1_ED540__lbl_1_bss_7C8CE__fzgx_offset_2[2];
#else
#include "fzgx_interior.h"
#define fn_1_ED540__lbl_1_bss_7C8CE__fzgx_offset_1 (*(u8 *)&GHOST_BSS.pad_174F)
#define fn_1_ED540__lbl_1_bss_7C8CE__fzgx_offset_2 (*(uptr (*)[2])&GHOST_BSS.unk_1750)
#endif
#ifdef __MWERKS__
GVec ghostPos[5];
#else
#define ghostPos (*(GVec (*)[5])&GHOST_BSS.unk_1758)
#endif
#ifdef __MWERKS__
GCar * ghostCar[5];
#else
#define ghostCar (*(GCar * (*)[5])&GHOST_BSS.unk_1794[0])
#endif
#ifdef __MWERKS__
void * ghostAlt[5];
#else
#define ghostAlt (*(void * (*)[5])&GHOST_BSS.unk_17A8[0])
#endif
#ifdef __MWERKS__
s32 ghostTime;
#else
#define ghostTime (*(s32 *)&GHOST_BSS.unk_17BC)
#endif
#ifdef __MWERKS__
u32 fn_1_ED540__lbl_1_bss_7C914__fzgx_offset_2C[2];
#else
#define fn_1_ED540__lbl_1_bss_7C914__fzgx_offset_2C (*(u32 (*)[2])&GHOST_BSS.unk_17C0)
#endif
#ifdef __MWERKS__
s32 ghostShowTime;
#else
#define ghostShowTime (*(s32 *)&GHOST_BSS.unk_17C8)
#endif
#ifdef __MWERKS__
u32 fn_1_ED540__lbl_1_bss_7C94C[VERSION_SELECT(13, 13, 1)];
#else
#define fn_1_ED540__lbl_1_bss_7C94C (*(u32 (*)[13])&GHOST_BSS.unk_17CC)
#endif
#ifdef __MWERKS__
u16 ghostFrame[5];
#else
#define ghostFrame (*(u16 (*)[5])&GHOST_BSS.unk_1800)
#endif
#ifdef __MWERKS__
u16 fn_1_ED540__lbl_1_bss_7C94C__fzgx_offset_3E;
u32 fn_1_ED540__lbl_1_bss_7C94C__fzgx_offset_40[6];
#else
#include "fzgx_interior.h"
#define fn_1_ED540__lbl_1_bss_7C94C__fzgx_offset_3E (*(u16 *)((u8 *)&GHOST_BSS.arr_1802 + 0x8))
#define fn_1_ED540__lbl_1_bss_7C94C__fzgx_offset_40 (*(u32 (*)[6])&GHOST_BSS.arr_180C)
#endif
#ifdef __MWERKS__
u32 ghostKeyCount[5];
#else
#define ghostKeyCount (*(u32 (*)[5])&GHOST_BSS.unk_1824)
#endif
#if VERSION == VERSION_JPN
u8 fn_1_ED540__fzgx_pool_gap_jp_run[0x30];
#endif
#ifdef __MWERKS__
u32 fn_1_ED540__lbl_1_bss_7C94C__fzgx_offset_EC[40];
#else
#define fn_1_ED540__lbl_1_bss_7C94C__fzgx_offset_EC (*(u32 (*)[40])((u8 *)&GHOST_BSS.arr_1858 + 0x60))
#endif
#ifdef __MWERKS__
GMtx ghostShadowMtx[5];
#else
#define ghostShadowMtx (*(GMtx (*)[5])&GHOST_BSS.arr_18D8)
#endif
#ifdef __MWERKS__
GObj ghostObj[5];
#else
#define ghostObj (*(GObj (*)[5])&GHOST_BSS.arr_19C8)
#endif
#ifdef __MWERKS__
u8 fn_1_ED540__lbl_1_bss_7E9E8[0x18];
#else
#define fn_1_ED540__lbl_1_bss_7E9E8 (*(u8 (*)[0x18])&GHOST_BSS.arr_3868)
#endif
#ifdef __MWERKS__
u8 fn_1_ED540__lbl_1_bss_7EA00[0x28];
#else
#define fn_1_ED540__lbl_1_bss_7EA00 (*(u8 (*)[0x28])&GHOST_BSS.unk_3880)
#endif
#ifdef __MWERKS__
u32 ghostTimer;
#else
#define ghostTimer (*(u32 *)&GHOST_BSS.unk_38A8)
#endif
#ifdef __MWERKS__
u32 fn_1_ED540__lbl_1_bss_7EA00__fzgx_offset_2C[3];
#else
#include "fzgx_interior.h"
#define fn_1_ED540__lbl_1_bss_7EA00__fzgx_offset_2C (*(uptr (*)[3])&GHOST_BSS.unk_38AC)
#endif
#ifdef __MWERKS__
u32 fn_1_ED540__lbl_1_bss_7EA38[3];
#else
#define fn_1_ED540__lbl_1_bss_7EA38 (*(u32 (*)[3])&GHOST_BSS.unk_38B8)
#endif
#ifdef __MWERKS__
GMtx ghostMtx[5];
#else
#define ghostMtx (*(GMtx (*)[5])&GHOST_BSS.arr_38C4)
#endif
#ifdef __MWERKS__
GVec ghostPos2[5];
#else
#define ghostPos2 (*(GVec (*)[5])&GHOST_BSS.unk_39B4)
#endif
#ifdef __MWERKS__
s32 ghostTimes[5];
#else
#define ghostTimes (*(s32 (*)[5])&GHOST_BSS.unk_39F0)
#endif
#ifdef __MWERKS__
u8 fn_1_ED540__lbl_1_bss_7EA38__fzgx_offset_14C[0x12C];
#else
#include "fzgx_interior.h"
#define fn_1_ED540__lbl_1_bss_7EA38__fzgx_offset_14C (*(u8 (*)[300])&GHOST_BSS.arr_3A04)
#endif
#ifdef __MWERKS__
s32 ghostDiff;
#else
#define ghostDiff (*(s32 *)&GHOST_BSS.unk_3B30)
#endif

/* the retail TU .data ahead of the string literals */
#include "fzgx_endian.h"
u32 fn_1_ED540__fzgx_pool_table_0[55] = {
    FZGX_BE32_WORD(0x4F564552), FZGX_BE32_WORD(0x54414B45), 0x00000000, FZGX_BE32_WORD(0x4A554D50),
    0x00000000, FZGX_BE32_WORD(0x454E454D), FZGX_BE32_WORD(0x59484954), 0x00000000,
    FZGX_BE32_WORD(0x57414C4C), FZGX_BE32_WORD(0x48495400), FZGX_BE32_WORD(0x53494445), FZGX_BE32_WORD(0x42595349),
    FZGX_BE32_WORD(0x44450000), FZGX_BE32_WORD(0x53544152), FZGX_BE32_WORD(0x54000000), FZGX_BE32_WORD(0x474F414C),
    0x00000000, FZGX_BE32_WORD(0x4C415000), 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, FZGX_BE32_WORD(0x67686F73), FZGX_BE32_WORD(0x7430302E),
    FZGX_BE32_WORD(0x62696E00), FZGX_BE32_WORD(0x67686F73), FZGX_BE32_WORD(0x7430312E), FZGX_BE32_WORD(0x62696E00),
    FZGX_BE32_WORD(0x67686F73), FZGX_BE32_WORD(0x7430322E), FZGX_BE32_WORD(0x62696E00), 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000,
};
u32 fn_1_ED540__fzgx_pool_funcs_DC[17] = { 0 };
u32 fn_1_ED540__fzgx_pool_table_120[5] = { FZGX_BE32_WORD(0x4F726967), FZGX_BE32_WORD(0x696E616C), FZGX_BE32_WORD(0x204D6163), FZGX_BE32_WORD(0x68696E65), 0x00000000 };
u32 fn_1_ED540__fzgx_pool_table_134[1] = { 0x00000000 };
u32 fn_1_ED540__fzgx_pool_table_138[5] = { FZGX_BE32_WORD(0x8349838A), FZGX_BE32_WORD(0x83578369), FZGX_BE32_WORD(0x838B837D), FZGX_BE32_WORD(0x83568393), 0x00000000 };
u32 fn_1_ED540__fzgx_pool_ptrs_14C[6] = { 0 };
u32 fn_1_ED540__fzgx_pool_table_164[3] = { FZGX_BE32_WORD(0x53746166), FZGX_BE32_WORD(0x66204768), FZGX_BE32_WORD(0x6F737400) };
u32 fn_1_ED540__fzgx_pool_table_170[5] = { FZGX_BE32_WORD(0x8358835E), FZGX_BE32_WORD(0x83628374), FZGX_BE32_WORD(0x8353815B), FZGX_BE32_WORD(0x83588367), 0x00000000 };
u32 fn_1_ED540__fzgx_pool_ptrs_184[6] = { 0 };
#if VERSION != VERSION_JPN
u32 fn_1_ED540__fzgx_pool_table_19C[78] = {
    FZGX_BE32_WORD(0x53454C45), FZGX_BE32_WORD(0x43542047), FZGX_BE32_WORD(0x484F5354), 0x00000000,
    FZGX_BE32_WORD(0x47484F53), FZGX_BE32_WORD(0x54205345), FZGX_BE32_WORD(0x4C454354), 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0xFFFFFFFF, 0xFFFFFFFF,
    0xFFFF0000, 0xFFFFFFFF, 0x0000000C, 0x0000001D,
    0x0000000E, 0x00000017, 0x00000004, 0x00000000,
    0x00000016, 0x0000001D, 0x0000000C, 0x00000017,
    0x00000016, 0x00000000, 0x0000001D, 0x0000001B,
    0x00000004, 0x0000000F, 0x00000004, 0x00000000,
    0x0000001D, 0x00000011, 0x00000015, 0x0000000C,
    0x00000014, 0x00000000, 0x00000027, 0x00000005,
    0x0000001F, 0x00000004, 0x00000028, 0x0000001F,
    0x0003B3C4, 0x000382B3, 0x001382E7, 0x0013B38B,
    0x0020F129, 0x00000000, 0x0010714B, 0x002192B1,
    0x001230A9, 0x0021A322, 0x0011A225, 0x00000000,
    0x0022838D, 0x00218381, 0x0023B075, 0x00232128,
    0x00232328, 0x00000000, 0x0023A28A, 0x00209351,
    0x00206394, 0x0023B04C, 0x0020310C, 0x00000000,
    0x001062B2, 0x001260B2, 0x00206345, 0x00312110,
    0x003322E4, 0x0002E37D,
};
#else
u32 fn_1_ED540__fzgx_pool_table_19C[67] = { 1 };  /* GFZJ01 has 0x2C fewer bytes here */
#endif
#pragma section code_type ".fzgxpool"
static void fn_1_ED540_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink */
    s = *(u8 *)&fn_1_ED540__lbl_1_bss_7B180;
    s = *(u8 *)&ghostActive;
    s = *(u8 *)&fn_1_ED540__lbl_1_bss_7B188__fzgx_offset_4;
    s = *(u8 *)&fn_1_ED540__lbl_1_bss_7B190;
    s = *(u8 *)&fn_1_ED540__lbl_1_bss_7B198;
    s = *(u8 *)&fn_1_ED540__lbl_1_bss_7B19C;
    s = *(u8 *)&ghostLastFlag;
    s = *(u8 *)&fn_1_ED540__lbl_1_bss_7B1A4;
    s = *(u8 *)&fn_1_ED540__lbl_1_bss_7B1AC;
    s = *(u8 *)&fn_1_ED540__lbl_1_bss_7C584;
    s = *(u8 *)&ghostKeyTable;
    s = *(u8 *)&fn_1_ED540__lbl_1_bss_7C584__fzgx_offset_210;
    s = *(u8 *)&ghostMode;
    s = *(u8 *)&fn_1_ED540__lbl_1_bss_7C848__fzgx_offset_4;
    s = *(u8 *)&fn_1_ED540__lbl_1_bss_7C850;
    s = *(u8 *)&ghostBonus;
    s = *(u8 *)&fn_1_ED540__lbl_1_bss_7C850__fzgx_offset_8;
    s = *(u8 *)&fn_1_ED540__lbl_1_bss_7C85C;
    s = fn_1_ED540__lbl_1_bss_7C85C__fzgx_offset_71;
    s = ghostCount;
    s = fn_1_ED540__lbl_1_bss_7C8CE__fzgx_offset_1;
    s = *(u8 *)&fn_1_ED540__lbl_1_bss_7C8CE__fzgx_offset_2;
    s = *(u8 *)&ghostPos;
    s = *(u8 *)&ghostCar;
    s = *(u8 *)&ghostAlt;
    s = *(u8 *)&ghostTime;
    s = *(u8 *)&fn_1_ED540__lbl_1_bss_7C914__fzgx_offset_2C;
    s = *(u8 *)&ghostShowTime;
    s = *(u8 *)&fn_1_ED540__lbl_1_bss_7C94C;
    s = *(u8 *)&ghostFrame;
    s = *(u8 *)&fn_1_ED540__lbl_1_bss_7C94C__fzgx_offset_3E;
    s = *(u8 *)&fn_1_ED540__lbl_1_bss_7C94C__fzgx_offset_40;
    s = *(u8 *)&ghostKeyCount;
#if VERSION == VERSION_JPN
    s = fn_1_ED540__fzgx_pool_gap_jp_run[0];
#endif
    s = *(u8 *)&fn_1_ED540__lbl_1_bss_7C94C__fzgx_offset_EC;
    s = *(u8 *)&ghostShadowMtx;
    s = *(u8 *)&ghostObj;
    s = *(u8 *)&fn_1_ED540__lbl_1_bss_7E9E8;
    s = *(u8 *)&fn_1_ED540__lbl_1_bss_7EA00;
    s = *(u8 *)&ghostTimer;
    s = *(u8 *)&fn_1_ED540__lbl_1_bss_7EA00__fzgx_offset_2C;
    s = *(u8 *)&fn_1_ED540__lbl_1_bss_7EA38;
    s = *(u8 *)&ghostMtx;
    s = *(u8 *)&ghostPos2;
    s = *(u8 *)&ghostTimes;
    s = *(u8 *)&fn_1_ED540__lbl_1_bss_7EA38__fzgx_offset_14C;
    s = *(u8 *)&ghostDiff;
}
/* string literals in TU first-use order (-str reuse shares them with the body) */
static void fzgx_str_layout(void) {
    char *volatile s;  /* fzgx-allow: S2 layout primer sink */
    s = "ghost.c";
    s = "GhostCalc";
    s = "GhostDisp";
    s = "story_ghost/%s";
    s = "StoryGhost : %s  %d\n";
    s = "./staff_ghost/ghost%d.dat";
    s = "pcarobj[%d]\n";
    s = "carobj[%d]\n";
    s = "save_\?\?\?[%d]\n";
    s = "vehicle_parts/";
    s = "..";
    s = "vehicle/%s_e.arc.lz";
    s = "vehicle/%s_p.arc.lz";
    s = "vehicle/";
    s = "result_code: %d\n";
#if VERSION == VERSION_JPN
    s = "GHOST SELECT";
#endif
    s = "%02d:%02d:%03d";
    s = "%s";
    s = "ghost_data[%d]\n";
}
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
/* WARNING: compiler-diff device, not original code: see font_color.h */
extern void fn_1_49514(u32 *);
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

#pragma opt_common_subs off
#pragma opt_lifetimes off
/* Dead-store elimination off, as fn_1_F23E8 in this file: retail keeps the fade reset
 * before the ghost loop until register allocation. */
#pragma opt_dead_assignments off
void fn_1_ED540(void) {
    GVec *posTable;
    GMtx *shadow;
    s32 i;
    s32 best;
    s32 lod;
    f32 d;
    f32 fade;
    f32 len;
    f32 alpha;
    u16 frames;
    GMtx mtx;
    GMtx mtx2;
    GVec pos;
    GVec cam;

    if (ghostActive == 0) {
        return;
    }
    if (fn_1_4C10() != 0) {
        s32 n;
        for (n = 0; n < ghostCount; n++) {
            fn_1_984F0(&ghostObj[n]);
        }
        return;
    }
    if (ghostCount <= 1) {
        lod = 0;
    } else if (ghostCount <= 3) {
        lod = 1;
    } else {
        lod = 2;
    }
    posTable = ghostPos;
    shadow = ghostShadowMtx;
    best = 0x80000001;  /* fzgx-allow: A1 sentinel (INT_MIN + 1), not an address */
    fade = 0.0f;  /* reset before the loop; every path sets fade again before reading it */
    for (i = 0; i < ghostCount; i++) {
        fn_80008BEC(shadow, 0, sizeof(GMtx));
        lbl_8006DD14(&ghostMtx[i], &mtx);
        pos = ghostPos2[i];
        {
            s32 t = ghostTimes[i];
            if (best < t) {
                best = t;
            }
        }
        if (ghostMode >= 0) {
            if (i == 0 && ghostFrame[0] <= 1) {
                GVec up = lbl_1_rodata_6CBC;
                lbl_8006D758();
                lbl_8006DB74(&mtx2);
                fn_1_F143C((void *)&ghostObj[1], 0, (const void *)&up, (const void *)&up, &mtx2);
                fn_1_F23E8();
                fn_1_98634(lbl_1_rodata_6C90);
                fn_1_983CC(&ghostObj[1], ghostCar[0]);
                fn_1_98634(lbl_1_rodata_6B60);
            } else {
                fn_1_984F0(&ghostObj[1]);
            }
        }
        frames = ghostFrame[i];
        if (frames > 1 && !(ghostKeyTable[i][ghostKeyCount[i] - 1] <= frames)) {
            if (ghostKeyTable[i][ghostKeyCount[i] - 1] <= (frames + 1) && ghostBonus == 0) {
                ghostBonus = 1;
            }
            d = lbl_1_rodata_6B60;
            fn_1_56298(d, d, d, d);
            d = lbl_1_rodata_6BD0;
            fn_1_5621C(d, d, d, d);
            fn_1_681C((u8)fn_1_5910(), (u32 *)&cam);
            {
                f32 dz;
                f32 dy;
                f32 dist;
                f32 dx;
                dx = cam.x;
                dx -= pos.x;
                dy = cam.y;
                dy -= pos.y;
                dz = cam.z;
                dz -= pos.z;
                dist = dx * dx;
                FZGX_MADD_EQ(dist, dy, dy);
                FZGX_MADD_EQ(dist, dz, dz);
                fade = gclamp(gfade(dist), lbl_1_rodata_6B60, lbl_1_rodata_6BBC);
            }
            if (fade < lbl_1_rodata_6CFC) {
                goto next; /* skip the draw; the loop tail still advances the shadow pointer */
            }
            fn_1_681C((u8)fn_1_5910(), (u32 *)&cam);
            psvec_sub(&pos, &cam, &cam);
            d = cam.x * cam.x;
            d = FZGX_FMADDS(cam.y, cam.y, d);
            d = FZGX_FMADDS(cam.z, cam.z, d);
            len = lbl_8006D0B4(d);
            lbl_8006D668(&cam);
            psvec_scale(&cam, lbl_1_rodata_6CFC, &cam);
            psvec_add(&pos, &cam, &cam);
            fn_1_56000(1, 3, 1);
            lbl_8006DCA4();
            lbl_8006E0A4(&cam);
            lbl_8006DFC4(&mtx);
            lbl_8006E14C((lbl_1_rodata_6CFC + len) / len);
            fn_80072558();
            fn_1_55FF0(lbl_1_rodata_6D00);
            if (ghostLastFlag != 0 && i == ghostCount - 1) {
                d = lbl_1_rodata_6C18;
                fn_1_5621C(d, d, lbl_1_rodata_6BD0, lbl_1_rodata_6BD0);
            } else {
                d = lbl_1_rodata_6BD0;
                fn_1_5621C(d, d, lbl_1_rodata_6C18, d);
            }
            if (ghostAlt[i] != NULL) {
                fn_1_14E5E4(ghostAlt[i], ghostCar[i]->lod, lbl_1_rodata_6D00);
            } else if (ghostCar[i] != NULL) {
#ifndef __MWERKS__
                /* host only: fn_1_EA314 keeps a loaded car when ghostCount grows, so it may hold only its old LOD (retail reads *NULL) */
                {
                    s32 held = ghostCar[i]->lods[lod].models != NULL ? lod : ghostCar[i]->lod;
                    if (ghostCar[i]->lods[held].models != NULL) { /* a model the host could not load */
                        fn_1_556B8(*ghostCar[i]->lods[held].models);
                    }
                }
#else
                fn_1_556B8(*ghostCar[i]->lods[lod].models);
#endif
                lbl_8006DAEC();
                fn_1_87610(ghostCar[i], ghostCar[i]);
                { GCar *car = ghostCar[i]; fn_1_875B4(car, car, car->lod, lbl_1_rodata_6D00); }
                lbl_8006DC20();
            }
            d = lbl_1_rodata_6BD0;
            fn_1_5621C(d, d, d, d);
            fn_1_56000(1, 3, 1);
            fn_1_681C((u8)fn_1_5910(), (u32 *)&cam);
            {
                f32 dz;
                f32 dy;
                f32 dist;
                f32 dx;
                dx = cam.x;
                dx -= pos.x;
                dy = cam.y;
                dy -= pos.y;
                dz = cam.z;
                dz -= pos.z;
                dist = dx * dx;
                FZGX_MADD_EQ(dist, dy, dy);
                FZGX_MADD_EQ(dist, dz, dz);
                fade = gclamp(gfade(dist), lbl_1_rodata_6B60, lbl_1_rodata_6BBC);
            }
            lbl_8006DCA4();
            lbl_8006E0A4(&pos);
            lbl_8006DFC4(&mtx);
            lbl_8006DB74(shadow);
            fn_80072558();
            {
                s32 j;
                for (j = 0; j < i; j++) {
                    if (__fabs(ghostPos[i].x - posTable[j].x) < lbl_1_rodata_6D08 &&
                        __fabs(ghostPos[i].y - posTable[j].y) < lbl_1_rodata_6D08 &&
                        __fabs(ghostPos[i].z - posTable[j].z) < lbl_1_rodata_6D08) {
                        if (lbl_801A66A0 / 60 % 5 == i) {
                            fn_80008BEC(&ghostShadowMtx[j], 0, sizeof(GMtx));
                        } else {
                            fn_80008BEC(shadow, 0, sizeof(GMtx));
                        }
                    }
                    break;
                }
            }
            if (ghostFrame[i] < 60) {
                fade *= ghostFrame[i] / lbl_1_rodata_6D10;
            }
            fn_1_55FF0(fade);
            fn_80074A60(4, 1);
            if (ghostLastFlag != 0 && i == ghostCount - 1) {
                d = lbl_1_rodata_6C18;
                fn_1_5621C(d, d, lbl_1_rodata_6BD0, lbl_1_rodata_6BD0);
            } else {
                d = lbl_1_rodata_6BD0;
                fn_1_5621C(d, d, lbl_1_rodata_6C18, d);
            }
            if (ghostCar[i] != NULL) {
                lbl_8006DB74(&mtx);
                if (ghostCar[i]->unk_390 & 0x4000000) {
                    if (ghostCar[i]->unk_3A0 == NULL) {
                        return;
                    }
                    fn_1_14E5E4(ghostCar[i]->unk_3A0, lod, fade);
                } else {
                    if (ghostCar[i]->kind >= 41) {
                        OSPanic("ghost.c", VERSION_SELECT(2845, 2845, 2802), "type is invalid\n");
                    }
                    fn_1_556B8(*ghostCar[i]->lods[lod].models);
                    lbl_8006DAEC();
                    fn_1_87610(ghostCar[i], ghostCar[i]);
                    fn_1_875EC(ghostCar[i], ghostCar[i], ghostCar[i]->lod, fade);
                    lbl_8006DC20();
                }
            }
            fn_80074A6C();
            d = lbl_1_rodata_6BD0;
            fn_1_5621C(d, d, d, d);
            fn_1_56000(1, 3, 1);
        }
next:
        shadow++;
    }

    if (ghostShowTime != 0 && (lbl_1_bss_960 == 2 || lbl_1_bss_960 == 9)) {
        if (ghostBonus != 0) {
            ghostTime = ghostBonus + best;
            if (fn_1_3F164() == 0) {
                ghostBonus += 16;
            }
        } else {
            ghostTime = best;
        }
        if (ghostCount != 0) {
            fn_1_49410();
            fn_1_495FC();
            fn_1_495C8(2);
            fn_1_494DC(10);
            fn_1_495B0(0x80000000);
            if (ghostBonus != 0) {
                if (ghostTime > 0) {
                    GColor color = lbl_1_rodata_6CC8;
                    fn_1_49514(FONT_COLOR_BYTES_AT((u32 *)&color));
                } else if (ghostTime == 0) {
                    GColor color = lbl_1_rodata_6CCC;
                    fn_1_49514(FONT_COLOR_BYTES_AT((u32 *)&color));
                } else {
                    GColor color = lbl_1_rodata_6CD0;
                    fn_1_49514(FONT_COLOR_BYTES_AT((u32 *)&color));
                }
            } else {
                if (ghostTime > 0) {
                    GColor color = lbl_1_rodata_6CD4;
                    fn_1_49514(FONT_COLOR_BYTES_AT((u32 *)&color));
                } else if (ghostTime == 0) {
                    GColor color = lbl_1_rodata_6CD8;
                    fn_1_49514(FONT_COLOR_BYTES_AT((u32 *)&color));
                } else {
                    GColor color = lbl_1_rodata_6CDC;
                    fn_1_49514(FONT_COLOR_BYTES_AT((u32 *)&color));
                }
            }
            fn_1_4955C(lbl_1_rodata_6BBC * SCREEN_SCALE, lbl_1_rodata_6BBC * SCREEN_SCALE);
            fn_1_496FC(fn_1_519FC(lbl_1_rodata_6D18), fn_1_51AC0(lbl_1_rodata_6D1C));
            fn_1_4AE0C("%c%02d<%02d=%03d", SIGN_CHAR(ghostTime),
                       __abs(ghostTime) / 60000, __abs(ghostTime) % 60000 / 1000, __abs(ghostTime) % 1000);
        }
    }
    if (ghostCount != 0 && ghostTimer != 0) {
        if (ghostTimer % 20 > 7) {
            fn_1_49410();
            fn_1_495FC();
            fn_1_495C8(9);
            if (ghostTimer > 165) {
                alpha = (180 - ghostTimer) / lbl_1_rodata_6CF4;
            } else if (ghostTimer < 15) {
                alpha = ghostTimer / lbl_1_rodata_6CF4;
            } else {
                alpha = lbl_1_rodata_6BD0;
            }
            fn_1_494DC(10);
            fn_1_495B0(0x80000000);
            if (ghostDiff > 0) {
                GColor color = lbl_1_rodata_6CE0;
                fn_1_49514(FONT_COLOR_BYTES_AT((u32 *)&color));
            } else if (ghostDiff == 0) {
                GColor color = lbl_1_rodata_6CE4;
                fn_1_49514(FONT_COLOR_BYTES_AT((u32 *)&color));
            } else {
                GColor color = lbl_1_rodata_6CE8;
                fn_1_49514(FONT_COLOR_BYTES_AT((u32 *)&color));
            }
            fn_1_4955C(alpha * SCREEN_SCALE, SCREEN_SCALE);
            fn_1_495A0(lbl_1_rodata_6BBC * alpha);
            fn_1_496FC(fn_1_519FC(lbl_1_rodata_6D20), fn_1_51AC0(lbl_1_rodata_6D24));
            fn_1_4AE0C("%c%02d<%02d=%03d", SIGN_CHAR(ghostDiff),
                       __abs(ghostDiff) / 60000, __abs(ghostDiff) % 60000 / 1000, __abs(ghostDiff) % 1000);
        }
        if (fn_1_3F164() == 0) {
            ghostTimer--;
        }
    }
}
#pragma opt_dead_assignments reset
#undef gclamp
#undef gfade
#undef SCREEN_SCALE
#undef SIGN_CHAR
#pragma opt_common_subs reset
#pragma opt_lifetimes reset
/* fzgx:end fn_1_ED540 */

/* fzgx:begin fn_1_EE3F4 */
void fn_1_EE3F4(void) {
    u8 *base;
    void *unk_38c4;
    void *unk_39b4;
    void *unk_39f0;
    f32 **unk_1600;
    u32 *unk_1824;
    u16 *unk_1800;
    void *unk_3a04;
    void *unk_3af4;
    void *unk_19c8;
    s32 i;
    u16 value;
    f32 converted;
    base = (u8 *)&lbl_1_bss_7B180;
    i = 0;
    unk_38c4 = base + GHOST_OFS(arr_38C4);
    unk_39b4 = base + GHOST_OFS(unk_39B4);
    unk_39f0 = base + GHOST_OFS(unk_39F0);
    unk_1600 = (f32 **)(base + GHOST_OFS(unk_1600[0]));
    unk_1824 = (u32 *)(base + GHOST_OFS(unk_1824));
    unk_1800 = (u16 *)(base + GHOST_OFS(unk_1800));
    unk_3a04 = base + GHOST_OFS(arr_3A04);
    unk_3af4 = base + GHOST_OFS(arr_3AF4);
    unk_19c8 = base + GHOST_OFS(arr_19C8);

    while ((u32)i < base[GHOST_OFS(unk_174E)]) {
        fn_1_F0D10(i, unk_38c4);
        fn_1_F0B5C(i, (V3 *)(void *)(unk_39b4));
        fn_1_F0E00(i, (s32 *)(void *)(unk_39f0));
        if (!fn_1_3F164()) {
            value = *unk_1800;
            converted = value;
            if (converted < (*unk_1600)[*unk_1824 - 1]) {
                *unk_1800 = value + 1;
            }
        }
        fn_1_F0D10(i, unk_3a04);
        fn_1_F0B5C(i, (V3 *)(void *)(unk_3af4));
        fn_1_F143C( (fn_1_F143C_FnObject *)((FnObject *)(void *)(unk_19c8)), i, (const f32 *)(void *)(unk_3af4), (const f32 *)(void *)(unk_39b4), unk_3a04);
        unk_38c4 = (u8 *)unk_38c4 + 0x30;
        unk_39b4 = (u8 *)unk_39b4 + 0xc;
        unk_39f0 = (u8 *)unk_39f0 + 4;
        unk_1600++;
        unk_1824++;
        unk_1800++;
        unk_3a04 = (u8 *)unk_3a04 + 0x30;
        unk_3af4 = (u8 *)unk_3af4 + 0xc;
        unk_19c8 = (u8 *)unk_19c8 + 0x620;
        i++;
    }
}
/* fzgx:end fn_1_EE3F4 */

/* fzgx:begin fn_1_EE530 noprologue */
#include "types.h"
#include "types.h"
#include "types.h"
#include "psvec.h"
#include "fzgx_ppcfp_expr.h"

/* the ghost .bss run from 0x7B180 as one view (ghost_state.h) */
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
/* car.c takes s8; retail passes the (s8) value without a second extsb, as an s32 prototype does */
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
#pragma opt_common_subs off
#pragma opt_lifetimes off
void fn_1_EE530(void) {
 fn_1_EE530_Bss7B180 *p_lbl_1_bss_7B180;
 uptr v2;
 f32 **v5;
 u32 *v6;
 uptr v7; uptr v8; u32 v10; uptr v4, v3, v1;
 u32 v0;
 s32 v9;
 uptr v11;
 s32 v13;
 f32 v12;
 f32 v21;
 f32 v30,v29,v31,v32,v33,v34,v35;
 f32 dx;
 s8 v37;
 f32 loc_50[12];
 f32 loc_20[12];
 f32 loc_14[3];
 f32 loc_8[3];
 p_lbl_1_bss_7B180 = (fn_1_EE530_Bss7B180 *)&lbl_1_bss_7B180;
 if ((sptr)p_lbl_1_bss_7B180->unk_8 != 0) {
 if (p_lbl_1_bss_7B180->unk_174E <= 1) v0=0;
 else if (p_lbl_1_bss_7B180->unk_174E <= 3) v0=1;
 else v0=2;

 v1=(uptr)p_lbl_1_bss_7B180->arr_38C4;
 v2=(uptr)&p_lbl_1_bss_7B180->unk_39B4;
 v3=(uptr)&p_lbl_1_bss_7B180->unk_39F0;
 v4=(uptr)&p_lbl_1_bss_7B180->unk_1800;
 v5=(f32 **)&p_lbl_1_bss_7B180->unk_1600;
 v6=&p_lbl_1_bss_7B180->unk_1824;
 v7=(uptr)&p_lbl_1_bss_7B180->unk_17A8;
 v8=(uptr)&p_lbl_1_bss_7B180->unk_1794;
 v9=-32767;
 for(v10=0;v10<p_lbl_1_bss_7B180->unk_174E;v10++) {
 lbl_8006DD14((void *)v1,loc_50);
 v13=*(s32 *)v3;
 *(EEVec *)loc_14=*(EEVec *)v2;
 if(v9<v13) v9=v13;
 if (*(u16 *)v4>1 &&
 !((*(f32 **)v5)[*v6-1] <= (f32)*(u16 *)v4)) {
 v12=lbl_1_rodata_6B60;
 fn_1_56298(v12,v12,v12,v12);
 v12=lbl_1_rodata_6BD0;
 fn_1_5621C(v12,v12,v12,v12);
 fn_1_681C((u8)fn_1_5910(),(u32 *)loc_8);
 psvec_sub(loc_14,loc_8,loc_8);
 v12=loc_8[0]*loc_8[0];
 v12=FZGX_FMADDS(loc_8[1],loc_8[1],v12);
 v12=FZGX_FMADDS(loc_8[2],loc_8[2],v12);
 v21=lbl_8006D0B4(v12);
 lbl_8006D668(loc_8);
 psvec_scale(loc_8,lbl_1_rodata_6CFC,loc_8);
 psvec_add(loc_14,loc_8,loc_8);
 fn_1_56000(1,3,1);
 lbl_8006DCA4();
 lbl_8006E0A4(loc_8);
 lbl_8006DFC4(loc_50);
 lbl_8006E14C((lbl_1_rodata_6CFC+v21)/v21);
 fn_80072558();
 fn_1_55FF0(lbl_1_rodata_6D00);
 if ((sptr)p_lbl_1_bss_7B180->unk_20 != 0 && v10==p_lbl_1_bss_7B180->unk_174E-1) {
 v12=lbl_1_rodata_6C18; fn_1_5621C(v12,v12,lbl_1_rodata_6BD0,lbl_1_rodata_6BD0);
 } else {v12=lbl_1_rodata_6BD0; fn_1_5621C(v12,v12,lbl_1_rodata_6C18,v12);}
 v11=*(uptr *)v7;
 if(v11) {
 fn_1_14E5E4((void *)v11,*(s16 *)((u8 *)*(uptr *)v8+EE_CAR_OFS(lod)),lbl_1_rodata_6D00);
 } else {
 v11=*(uptr *)v8;
 if(v11) {
 fn_1_556B8((void *)*((Car *)v11)->lods[v0].models);
 lbl_8006DAEC();
 v11=*(uptr *)v8;
 fn_1_87610((void *)v11,(void *)v11);
 v11=*(uptr *)v8;
 fn_1_875B4((void *)v11,(void *)v11,(s8)*(s16 *)(v11+EE_CAR_OFS(lod)),lbl_1_rodata_6D00);
 lbl_8006DC20();
 }}
 v12=lbl_1_rodata_6B60; fn_1_5621C(v12,v12,v12,v12);
 fn_1_56000(1,3,1);
 fn_1_681C((u8)fn_1_5910(),(u32 *)loc_8);
 dx=loc_8[0];
 dx-=loc_14[0];
 v29=loc_8[1];
 v29-=loc_14[1];
 v30=loc_8[2];
 v30-=loc_14[2];
 v31=dx*dx;
 v31=FZGX_FMADDS(v29,v29,v31);
 v31=FZGX_FMADDS(v30,v30,v31);
 v33=eeclamp(eefade(v31),lbl_1_rodata_6B60,lbl_1_rodata_6BBC);
 lbl_8006DCA4();lbl_8006E0A4(loc_14);lbl_8006DFC4(loc_50);fn_80072558();fn_80074A60(4,1);
 if((sptr)p_lbl_1_bss_7B180->unk_20!=0 && v10==p_lbl_1_bss_7B180->unk_174E-1) {
 v12=lbl_1_rodata_6C18;fn_1_5621C(v12,v12,lbl_1_rodata_6BD0,lbl_1_rodata_6BD0);
 }else {v12=lbl_1_rodata_6BD0;fn_1_5621C(v12,v12,lbl_1_rodata_6C18,v12);}
 v11=*(uptr *)v8;
 if(v11) {
 v37=(s8)*(s16 *)(v11+EE_CAR_OFS(lod));
 lbl_8006DB74(loc_20);
 v11=*(uptr *)v8;
 if((*(u32 *)(v11+EE_CAR_OFS(unk_390))&0x4000000)!=0) {
 v11=*(uptr *)(v11+EE_CAR_OFS(unk_3A0));
 if(!v11) return;
 fn_1_14E5E4((void *)v11,v37,v33);
 } else {
 if((s8)*(u8 *)(v11+EE_CAR_OFS(kind))>=41) OSPanic((char *)lbl_1_data_3E62C,VERSION_SELECT(3173, 3173, 3130),(char *)lbl_1_data_3E73C);
 {
 uptr object;
 v11=v37*(s32)sizeof(CarLod);
 object=*(uptr *)v8;
 fn_1_556B8(**(void ***)(object+(sptr)(s32)v11+EE_CAR_OFS(lods)));
 }
 lbl_8006DAEC();
 v11=*(uptr *)v8;
 fn_1_87610((void *)v11,(void *)v11);
 v11=*(uptr *)v8;
 fn_1_875EC((void *)v11,(void *)v11,(s8)*(s16 *)(v11+EE_CAR_OFS(lod)),v33);
 lbl_8006DC20();
 }}
 fn_80074A6C();
 v12=lbl_1_rodata_6BD0;fn_1_5621C(v12,v12,v12,v12);fn_1_56000(1,3,1);
 }
 v1+=48; v2+=12; v3+=4; v4+=2; v5++; v6++; v7+=sizeof(uptr); v8+=sizeof(uptr);
 }
 }
}
#undef eeclamp
#undef EE_CAR_OFS
#pragma opt_common_subs reset
#pragma opt_lifetimes reset
/* fzgx:end fn_1_EE530 */

/* fzgx:begin fn_1_EEB44 */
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
u8 pad0[VERSION_SELECT(0x1d8, 0x1d8, 0x1ac)];
u32 busy;
u16 course;
u8 pad1[0x2d4 - 0x1de];
char file[0x338 - 0x2d4];
char fmtItem[0x10];
char fmtObj[0x10];
} GhostStrings;
void fn_1_EEB44(void)
{
GhostStrings * str;
GhostBss7B180 * work;
char objName[0x100];
char itemName[0x100];
f32 mtx[3][4];
f32 speed;
u32 packed0;
u32 packed1;
u32 packed2;
s16 angZ;
s16 angY;
s16 angX;
u8 misc;
fn_1_EEB44_GhostPlayer *player;
GhostRecord *rec;
GhostRecord **recs;
s16 *course;
u32 ptime;
u32 rtime;
u32 i;
struct { u32 value; } ghostCounter;
union { u8 *slot; fn_1_EEB44_GhostObject **objs; } cursor;
union { void **items; u8 *ghost; } otherCursor;
s32 j;
s32 count;
s32 f;
u8 *lapFlags;
u32 ghostIndex;
str = (GhostStrings *)lbl_1_data_3E358;
work = (GhostBss7B180 *)&lbl_1_bss_7B180;
if ((sptr)work->unk_8 != 0 && work->unk_38AC != 0 ) {
if ((sptr)work->unk_3894 != 0) {
GHOST_DATA(str->busy, lbl_1_data_3E530) = 0;
} else {
i = 0;
cursor.slot = work->arr_18D8;
for (; i < 5; i++) {
fn_80008BEC(cursor.slot, 0, 0x30);
cursor.slot += 0x30;
}
if (lbl_1_bss_960 == 9) {
/* unk_16C8 is -1 when empty: (sptr) widens the u32 to a positive value on LP64 */
if ((s32)work->unk_16C8 >= 0 && (sptr)work->unk_17CC == 0) {
player = (fn_1_EEB44_GhostPlayer *)fn_1_3F0D8(0, &speed, &misc);
ptime = ((player)->min * 60000 + (player)->sec * 1000 + (player)->ms) ;
rec = (GhostRecord *)work->unk_16B4;
if (ptime >= ((rec)->min * 60000 + (rec)->sec * 1000 + (rec)->ms) ) {
work->unk_174C = 3;
} else {
work->unk_174C = 1;
}
} else if ((sptr)work->unk_17CC != 0) {
work->unk_174C = 0;
} else if (work->unk_174E == 0) {
work->unk_174C = 0;
}
} else {
if (work->unk_174E != 0 && (sptr)work->unk_17CC == 0) {
player = (fn_1_EEB44_GhostPlayer *)fn_1_3F0D8(0, &speed, &misc);
ptime = ((player)->min * 60000 + (player)->sec * 1000 + (player)->ms) ;
count = work->unk_174E;
work->unk_174C = 1;
recs = (GhostRecord **)&work->unk_16B4;
for (j = 0; j < count; j++) {
rec = recs[j];
if (ptime >= ((rec)->min * 60000 + (rec)->sec * 1000 + (rec)->ms) ) {
work->unk_174C = 3;
}
}
} else if ((sptr)work->unk_17CC != 0) {
work->unk_174C = 0;
} else if (work->unk_174E == 0) {
work->unk_174C = 0;
}
}
if (work->unk_16CC != 0xff) {
player = (fn_1_EEB44_GhostPlayer *)fn_1_3F0D8(0, &speed, &misc);
ptime = ((player)->min * 60000 + (player)->sec * 1000 + (player)->ms) ;
if ((sptr)work->unk_20 != 0) {
recs = (GhostRecord **)&work->unk_16B4;
recs += work->unk_174E;
rec = recs[-2];
rtime = ((rec)->min * 60000 + (rec)->sec * 1000 + (rec)->ms) ;
} else {
recs = (GhostRecord **)&work->unk_16B4;
recs += work->unk_174E;
rec = recs[-1];
rtime = ((rec)->min * 60000 + (rec)->sec * 1000 + (rec)->ms) ;
}
if (rtime > ptime) {
work->unk_174D = 1;
} else {
work->unk_174D = 3;
}
} else {
work->unk_174D = 0;
}
work->unk_3894 = 1;
fn_1_8645C(0, mtx);
for (f = work->unk_0 - 3; f < work->unk_0; f++) {
if (f > 0 && f < 0x7080) {
lapFlags = (u8 *)work->unk_16E8;
lapFlags[f] = 1;
}
}
lbl_8006DBAC((Vec3 *)mtx);
fn_8006F5C4(&angX, &angY, &angZ);
((GhostFrame *)work->unk_38AC)->angleY = angZ >> 8;
((GhostFrame *)work->unk_38AC)->angleZ = angY;
((GhostFrame *)work->unk_38AC)->angleX = angX >> 8;
((GhostFrame *)work->unk_38AC)->lapDelta = work->unk_0 - work->unk_4;
packed0 = fn_1_F17B4(&mtx[0][3]);
packed1 = fn_1_F17B4(&mtx[1][3]);
packed2 = fn_1_F17B4(&mtx[2][3]);
ghost_pack_bits(&((GhostFrame *)work->unk_38AC)->packed, &packed0, &packed1, &packed2);
((GhostFrame *)work->unk_38AC)->flags = fn_1_3F114();
((GhostFrame *)work->unk_38AC)->pad = 0;
*(u8 *)work->unk_38B0 = 1;
work->unk_38AC += sizeof(GhostFrame);
work->unk_38B0++;
work->unk_1820++;
work->unk_4 = work->unk_0;
work->unk_0++;
work->unk_C = 1;
GHOST_DATA(str->course, *(u16 *)(lbl_1_data_3E530__fzgx_owner + 4)) = 0;
course = fn_1_86254(0);
if (course != ((void *)0) ) {
GHOST_DATA(str->course, *(u16 *)(lbl_1_data_3E530__fzgx_owner + 4)) = course[3];
}
cursor.objs = (fn_1_EEB44_GhostObject **)&work->unk_1794;
otherCursor.items = (void **)&work->unk_17A8;
{
for (i = 0; i < 5; i++) {
if (cursor.objs[i] != ((void *)0) ) {
if (cursor.objs[i]->handle != -1) {
fn_1_12A734(cursor.objs[i]->handle);
cursor.objs[i]->handle = -1;
}
fn_1_7F934(cursor.objs[i]);
fn_1_46B4(lbl_801A6410[0], (void *)cursor.objs[i], GHOST_DATA(str->file, (char *)lbl_1_data_3E62C), VERSION_SELECT(0xd89, 0xd89, 0xd5e));
sprintf(objName, GHOST_DATA(str->fmtObj, (char *)lbl_1_data_3E62C + 0x74), i);
cursor.objs[i] = ((void *)0) ;
}
if (otherCursor.items[i] != ((void *)0) ) {
fn_1_14DBCC(otherCursor.items[i]);
fn_1_46B4(lbl_801A6410[0], (void *)otherCursor.items[i], GHOST_DATA(str->file, (char *)lbl_1_data_3E62C), VERSION_SELECT(0xd93, 0xd93, 0xd68));
sprintf(itemName, GHOST_DATA(str->fmtItem, (char *)lbl_1_data_3E62C + 0x64), i);
otherCursor.items[i] = ((void *)0) ;
}
}
}
otherCursor.ghost = work->arr_19C8;
for (ghostCounter.value = 0; ghostCounter.value < work->unk_174E; ghostCounter.value++) {
fn_1_984F0(otherCursor.ghost + ghostCounter.value * 0x620);
}
GHOST_DATA(str->busy, lbl_1_data_3E530) = 0;
}
}
return;
}
/* fzgx:end fn_1_EEB44 */

/* fzgx:begin fn_1_EF0A0 */
// fn_1_EF0A0: empty in retail (single blr).
void fn_1_EF0A0(void) {
}
/* fzgx:end fn_1_EF0A0 */

/* fzgx:begin fn_1_EF0A4 */
// fn_1_EF0A4: empty in retail (single blr).
void fn_1_EF0A4(void) {
}
/* fzgx:end fn_1_EF0A4 */

/* fzgx:begin fn_1_EF0A8 */
/* a 16-byte record of the buffer at lbl_1_bss_7C85C+0x8 */
typedef struct {
    u8 unk_0;
    u8 pad_1[0x3];
    u32 pad_4[0x3];
} Fn1EF0A8Record;

/* local view of lbl_1_bss_7ECB4 */
typedef struct {
    u8 pad_0[0x16];
    s16 unk_16;
    u8 pad_18[0x30];
} Fn1EF0A8Obj;

/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; the fzgx_pool_gap_ objects span the retail objects in between, which this function does not touch */
#ifdef __MWERKS__
u32 fn_1_EF0A0__fzgx_obj_lbl_1_bss_7B180[2];
#else
#define fn_1_EF0A0__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#endif
u8 fn_1_EF0A0__fzgx_pool_gap_7B188[0x8];
#ifdef __MWERKS__
s32 fn_1_EF0A0__fzgx_obj_lbl_1_bss_7B190;
#else
#define fn_1_EF0A0__fzgx_obj_lbl_1_bss_7B190 (*(s32 *)&GHOST_BSS.unk_10)
#endif
u32 fn_1_EF0A0__fzgx_pool_gap_7B194;
#ifdef __MWERKS__
u32 fn_1_EF0A0__fzgx_obj_lbl_1_bss_7B198;
#else
#define fn_1_EF0A0__fzgx_obj_lbl_1_bss_7B198 (*(u32 *)&GHOST_BSS.unk_18)
#endif
u8 fn_1_EF0A0__fzgx_pool_gap_7B19C[0x13E8];
#ifdef __MWERKS__
u32 fn_1_EF0A0__fzgx_obj_lbl_1_bss_7C584;
#else
#define fn_1_EF0A0__fzgx_obj_lbl_1_bss_7C584 (*(uptr *)&GHOST_BSS.unk_1404[0])
#endif
u8 fn_1_EF0A0__fzgx_pool_gap_7C588[0x1F8];
#ifdef __MWERKS__
f32 *fn_1_EF0A0__lbl_1_bss_7C584__fzgx_offset_1FC[5];
#else
#define fn_1_EF0A0__lbl_1_bss_7C584__fzgx_offset_1FC (*(f32 * (*)[5])&GHOST_BSS.unk_1600[0])
#endif
u8 fn_1_EF0A0__fzgx_pool_gap_7C794[0xC8];
#ifdef __MWERKS__
u32 fn_1_EF0A0__fzgx_obj_lbl_1_bss_7C85C;
#else
#define fn_1_EF0A0__fzgx_obj_lbl_1_bss_7C85C (*(u32 *)&GHOST_BSS.unk_16DC)
#endif
u32 fn_1_EF0A0__fzgx_pool_gap_7C860;
#ifdef __MWERKS__
Fn1EF0A8Record *fn_1_EF0A0__lbl_1_bss_7C85C__fzgx_offset_8;
#else
#define fn_1_EF0A0__lbl_1_bss_7C85C__fzgx_offset_8 (*(Fn1EF0A8Record * *)&GHOST_BSS.unk_16E4)
#endif
#ifdef __MWERKS__
u8 *fn_1_EF0A0__lbl_1_bss_7C85C__fzgx_offset_C;
#else
#define fn_1_EF0A0__lbl_1_bss_7C85C__fzgx_offset_C (*(u8 * *)&GHOST_BSS.unk_16E8)
#endif
u8 fn_1_EF0A0__fzgx_pool_gap_7C86C[0x62];
#ifdef __MWERKS__
u8 fn_1_EF0A0__fzgx_obj_lbl_1_bss_7C8CE;
#else
#define fn_1_EF0A0__fzgx_obj_lbl_1_bss_7C8CE (*(u8 *)&GHOST_BSS.unk_174E)
#endif
u8 fn_1_EF0A0__fzgx_pool_gap_7C8CF;
u8 fn_1_EF0A0__fzgx_pool_gap_7C8D0[0x7C];
#ifdef __MWERKS__
u32 fn_1_EF0A0__fzgx_obj_lbl_1_bss_7C94C;
#else
#define fn_1_EF0A0__fzgx_obj_lbl_1_bss_7C94C (*(u32 *)&GHOST_BSS.unk_17CC)
#endif
#if VERSION != VERSION_JPN
u8 fn_1_EF0A0__fzgx_pool_gap_7C950[0x30];
#endif
#ifdef __MWERKS__
u16 fn_1_EF0A0__lbl_1_bss_7C94C__fzgx_offset_34[5];
#else
#define fn_1_EF0A0__lbl_1_bss_7C94C__fzgx_offset_34 (*(u16 (*)[5])&GHOST_BSS.unk_1800)
#endif
u16 fn_1_EF0A0__fzgx_pool_gap_7C98A;
u8 fn_1_EF0A0__fzgx_pool_gap_7C98C[0x14];
#ifdef __MWERKS__
u32 fn_1_EF0A0__lbl_1_bss_7C94C__fzgx_offset_54;
u32 fn_1_EF0A0__lbl_1_bss_7C94C__fzgx_offset_58[5];
#else
#define fn_1_EF0A0__lbl_1_bss_7C94C__fzgx_offset_54 (*(u32 *)&GHOST_BSS.unk_1820)
#define fn_1_EF0A0__lbl_1_bss_7C94C__fzgx_offset_58 (*(u32 (*)[5])&GHOST_BSS.unk_1824)
#endif
u8 fn_1_EF0A0__fzgx_pool_gap_7C9B8[VERSION_SELECT(0xA0, 0xA0, 0xD0)];
#ifdef __MWERKS__
u32 fn_1_EF0A0__fzgx_obj_lbl_1_bss_7CA58;
#else
#define fn_1_EF0A0__fzgx_obj_lbl_1_bss_7CA58 (*(u32 *)&GHOST_BSS.arr_18D8)
#endif
u8 fn_1_EF0A0__fzgx_pool_gap_7CA5C[0xEC];
#ifdef __MWERKS__
u8 fn_1_EF0A0__lbl_1_bss_7CA58__fzgx_offset_F0[5][0x620];
#else
#define fn_1_EF0A0__lbl_1_bss_7CA58__fzgx_offset_F0 (*(u8 (*)[5][1568])&GHOST_BSS.arr_19C8)
#endif
u8 fn_1_EF0A0__fzgx_pool_gap_7E9E8[0x50];
#ifdef __MWERKS__
u32 fn_1_EF0A0__fzgx_obj_lbl_1_bss_7EA38;
#else
#define fn_1_EF0A0__fzgx_obj_lbl_1_bss_7EA38 (*(u32 *)&GHOST_BSS.unk_38B8)
#endif
u8 fn_1_EF0A0__fzgx_pool_gap_7EA3C[0x8];
#ifdef __MWERKS__
u8 fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_C[5][0x30];
u8 fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_FC[5][0xC];
u32 fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_138[5];
u8 fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_14C[5][0x30];
u8 fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_23C[5][0xC];
#else
#define fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_C (*(u8 (*)[5][48])&GHOST_BSS.arr_38C4)
#define fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_FC (*(u8 (*)[5][12])&GHOST_BSS.unk_39B4)
#define fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_138 (*(u32 (*)[5])&GHOST_BSS.unk_39F0)
#define fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_14C (*(u8 (*)[5][48])&GHOST_BSS.arr_3A04)
#define fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_23C (*(u8 (*)[5][12])&GHOST_BSS.arr_3AF4)
#endif
u32 fn_1_EF0A0__fzgx_pool_gap_7ECB0;
#ifdef __MWERKS__
Fn1EF0A8Obj fn_1_EF0A0__fzgx_obj_lbl_1_bss_7ECB4;
#else
#define fn_1_EF0A0__fzgx_obj_lbl_1_bss_7ECB4 (GHOST_BSS.unk_3B34)
#endif

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_EF0A8_fzgx_bss_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fn_1_EF0A0__fzgx_obj_lbl_1_bss_7B180[0];
    s = fn_1_EF0A0__fzgx_pool_gap_7B188[0];
    s = fn_1_EF0A0__fzgx_obj_lbl_1_bss_7B190;
    s = fn_1_EF0A0__fzgx_pool_gap_7B194;
    s = fn_1_EF0A0__fzgx_obj_lbl_1_bss_7B198;
    s = fn_1_EF0A0__fzgx_pool_gap_7B19C[0];
    s = fn_1_EF0A0__fzgx_obj_lbl_1_bss_7C584;
    s = fn_1_EF0A0__fzgx_pool_gap_7C588[0];
    s = (uptr)fn_1_EF0A0__lbl_1_bss_7C584__fzgx_offset_1FC[0];
    s = fn_1_EF0A0__fzgx_pool_gap_7C794[0];
    s = fn_1_EF0A0__fzgx_obj_lbl_1_bss_7C85C;
    s = fn_1_EF0A0__fzgx_pool_gap_7C860;
    s = (uptr)fn_1_EF0A0__lbl_1_bss_7C85C__fzgx_offset_8;
    s = (uptr)fn_1_EF0A0__lbl_1_bss_7C85C__fzgx_offset_C;
    s = fn_1_EF0A0__fzgx_pool_gap_7C86C[0];
    s = fn_1_EF0A0__fzgx_obj_lbl_1_bss_7C8CE;
    s = fn_1_EF0A0__fzgx_pool_gap_7C8CF;
    s = fn_1_EF0A0__fzgx_pool_gap_7C8D0[0];
    s = fn_1_EF0A0__fzgx_obj_lbl_1_bss_7C94C;
#if VERSION != VERSION_JPN
    s = fn_1_EF0A0__fzgx_pool_gap_7C950[0];
#endif
    s = fn_1_EF0A0__lbl_1_bss_7C94C__fzgx_offset_34[0];
    s = fn_1_EF0A0__fzgx_pool_gap_7C98A;
    s = fn_1_EF0A0__fzgx_pool_gap_7C98C[0];
    s = fn_1_EF0A0__lbl_1_bss_7C94C__fzgx_offset_54;
    s = fn_1_EF0A0__lbl_1_bss_7C94C__fzgx_offset_58[0];
    s = fn_1_EF0A0__fzgx_pool_gap_7C9B8[0];
    s = fn_1_EF0A0__fzgx_obj_lbl_1_bss_7CA58;
    s = fn_1_EF0A0__fzgx_pool_gap_7CA5C[0];
    s = fn_1_EF0A0__lbl_1_bss_7CA58__fzgx_offset_F0[0][0];
    s = fn_1_EF0A0__fzgx_pool_gap_7E9E8[0];
    s = fn_1_EF0A0__fzgx_obj_lbl_1_bss_7EA38;
    s = fn_1_EF0A0__fzgx_pool_gap_7EA3C[0];
    s = fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_C[0][0];
    s = fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_FC[0][0];
    s = fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_138[0];
    s = fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_14C[0][0];
    s = fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_23C[0][0];
    s = fn_1_EF0A0__fzgx_pool_gap_7ECB0;
    s = *(u8 *)&fn_1_EF0A0__fzgx_obj_lbl_1_bss_7ECB4;
}
#pragma section code_type ".text"

void fn_1_EF0A8(void) {
    u8 *flags;
    u32 step;
    Fn1EF0A8Record *dst;
    u32 sum;
    u32 kept;
    u32 count;
    u32 used;
    u32 total;
    u32 i;

    for (i = 0; i < fn_1_EF0A0__fzgx_obj_lbl_1_bss_7C8CE; i++) {
        fn_1_F0D10(i, fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_C[i]);
        fn_1_F0B5C(i, (V3 *)(void *)(fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_FC[i]));
        fn_1_F0E00(i, (s32 *)(void *)(&fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_138[i]));
        if (fn_1_3F164() == 0) {
            if (fn_1_EF0A0__lbl_1_bss_7C94C__fzgx_offset_34[i] <
                fn_1_EF0A0__lbl_1_bss_7C584__fzgx_offset_1FC[i][fn_1_EF0A0__lbl_1_bss_7C94C__fzgx_offset_58[i] - 1]) {
                fn_1_EF0A0__lbl_1_bss_7C94C__fzgx_offset_34[i]++;
            }
        }
        fn_1_F0D10(i, fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_14C[i]);
        fn_1_F0B5C(i, (V3 *)(void *)(fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_23C[i]));
        fn_1_F143C( (fn_1_F143C_FnObject *)((FnObject *)(void *)(fn_1_EF0A0__lbl_1_bss_7CA58__fzgx_offset_F0[i])), i, (const f32 *)(void *)(fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_23C[i]), (const f32 *)(void *)(fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_FC[i]), fn_1_EF0A0__lbl_1_bss_7EA38__fzgx_offset_14C[i]);
    }
    fn_1_EE530();

    count = fn_1_EF0A0__lbl_1_bss_7C94C__fzgx_offset_54;
    flags = fn_1_EF0A0__lbl_1_bss_7C85C__fzgx_offset_C;
    used = 0;
    for (i = 0; i < count; i++) {
        if (flags[i] != 0) {
            used++;
        }
    }
    for (total = count + 1, step = 1; step <= 40; total++, step++) {
        if ((used + 1 + total / step) * 16 < 0x3E80) {
            break;
        }
    }

    if (step > 40) {
        fn_1_EF0A0__fzgx_obj_lbl_1_bss_7B190 = 1;
    } else if (step != 1) {
        dst = fn_1_EF0A0__lbl_1_bss_7C85C__fzgx_offset_8;
        sum = 0;
        kept = 0;
        for (i = 0; i < fn_1_EF0A0__lbl_1_bss_7C94C__fzgx_offset_54; i++) {
            if (i % step == 0 || fn_1_EF0A0__lbl_1_bss_7C85C__fzgx_offset_C[i] != 0) {
                kept++;
                *dst = fn_1_EF0A0__lbl_1_bss_7C85C__fzgx_offset_8[i];
                dst->unk_0 = sum;
                sum = 0;
                dst++;
            }
            sum += fn_1_EF0A0__lbl_1_bss_7C85C__fzgx_offset_8[i].unk_0;
        }
        for (i = 0; i < fn_1_EF0A0__lbl_1_bss_7C94C__fzgx_offset_54; i++) {
            fn_1_EF0A0__lbl_1_bss_7C85C__fzgx_offset_C[i] = 0;
        }
        fn_1_EF0A0__lbl_1_bss_7C94C__fzgx_offset_54 = kept;
    }

    fn_1_EF0A0__fzgx_obj_lbl_1_bss_7B198 = 0;
    if (fn_1_EF0A0__fzgx_obj_lbl_1_bss_7B190 != 0) {
        lbl_1_data_3E52C = 9;
    } else {
        fn_80008BEC(&fn_1_EF0A0__fzgx_obj_lbl_1_bss_7ECB4, 0, sizeof(fn_1_EF0A0__fzgx_obj_lbl_1_bss_7ECB4));
        fn_1_F190C(0);
        fn_1_F190C(1);
        fn_1_EF0A0__fzgx_obj_lbl_1_bss_7ECB4.unk_16 = 0;
        lbl_1_data_3E52C = 0xC;
        if (lbl_1_bss_960 != 2) {
            fn_1_48418(2);
            fn_1_159440(2, 0);
        }
    }
}
/* fzgx:end fn_1_EF0A8 */

/* fzgx:begin fn_1_EF484 */
// fn_1_EF484: empty in retail (single blr).
void fn_1_EF484(void) {
}
/* fzgx:end fn_1_EF484 */

/* fzgx:begin fn_1_EF488 */
#ifdef __MWERKS__
extern u8 lbl_1_bss_7EA00[56];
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
// fn_1_EF4F4: empty in retail (single blr).
void fn_1_EF4F4(void) {
}
/* fzgx:end fn_1_EF4F4 */

/* fzgx:begin fn_1_EF4F8 */
typedef struct {
    u8 pad_000[VERSION_SELECT(0x1D4, 0x1D4, 0x1A8)];
    s32 state;
    u8 pad_1D8[0x08];
    s32 saved_state;
    u8 work[0x100];
} MainRelData;

typedef struct {
    u32 unk_0;
    u8 pad_4[0x2C0];
} fn_1_EF4F8_Obj_1_bss_7C584;



void fn_1_EF4F8(void) {
    struct { uptr * value; } entries;
    s32 i;
    MainRelData *data;
    u32 *global;
    s32 zero;
    s32 status;

    data = &(*(MainRelData *)&lbl_1_data_3E358);
    fn_1_EE530();
    status = (s8)fn_1_BA144(&(*(fn_1_EF4F8_Obj_1_bss_7ECB4 *)&lbl_1_bss_7ECB4));
    if (status == 2) {
        fn_1_BC310(&(*(fn_1_EF4F8_Obj_1_bss_7ECB4 *)&lbl_1_bss_7ECB4));
        return;
    }
    if (status == 0) {
        GHOST_DATA(data->state, *(s32 *)&lbl_1_data_3E52C) = 5;
        return;
    }

    GHOST_BC29C_CALL(&(*(fn_1_EF4F8_Obj_1_bss_7ECB4 *)&lbl_1_bss_7ECB4));
    fn_1_B9C0C();
    entries.value = (uptr *)&(*(fn_1_EF4F8_Obj_1_bss_7C584 *)&lbl_1_bss_7C584);
    global = &(*(u32 *)&lbl_801A6410);
    i = 0;
    zero = 0;
    for (; i < 0x7F; i++) {
        if (*entries.value != 0) {
            fn_1_46B4(*global, (void *)*entries.value, GHOST_DATA((const char *)(void *)(&data->work[0xF0]), (const char *)lbl_1_data_3E62C), VERSION_SELECT(0xEBA, 0xEBA, 0xE8F));
            *entries.value = zero;
        }
        entries.value++;
    }
    GHOST_DATA(data->state, *(s32 *)&lbl_1_data_3E52C) = GHOST_DATA(data->saved_state, *(s32 *)&lbl_1_data_3E538);
    fn_1_1596DC(2);
    fn_1_484CC(2);
}
/* fzgx:end fn_1_EF4F8 */

/* fzgx:begin fn_1_EF5DC */
// fn_1_EF5DC: empty in retail (single blr).
void fn_1_EF5DC(void) {
}
/* fzgx:end fn_1_EF5DC */

/* fzgx:begin fn_1_EF5E0 */
/* three words copied as one (retail loads two before storing them, MWCC's struct-copy order) */
typedef struct {
    u32 unk_0[3];
} Fn1EF5E0Words;

/* local view of a lbl_1_bss_7B1AC entry */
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

/* the retail TU's .data objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; its .bss primer comes first, which gives the .bss base r30 and the .data base r29 as in retail */
#ifdef __MWERKS__
u8 fn_1_EF5E0__fzgx_obj_lbl_1_data_3E358[0xC] = {1};
#else
FZGX_OWNER(lbl_1_data_3E358);
#define fn_1_EF5E0__fzgx_obj_lbl_1_data_3E358 (*(u8 (*)[12])(lbl_1_data_3E358__fzgx_owner + 0x0))
#endif
u8 fn_1_EF5E0__fzgx_pool_gap_3E364[VERSION_SELECT(0x1D4 - 0xC, 0x1D4 - 0xC, 0x1A8 - 0xC)] = {1};
#ifdef __MWERKS__
s32 fn_1_EF5E0__fzgx_obj_lbl_1_data_3E52C = 1;
u32 fn_1_EF5E0__fzgx_obj_lbl_1_data_3E530 = 1;
s16 fn_1_EF5E0__lbl_1_data_3E530__fzgx_offset_4 = 1;
#else
FZGX_OWNER(lbl_1_data_3E52C);
#define fn_1_EF5E0__fzgx_obj_lbl_1_data_3E52C (*(s32 *)(lbl_1_data_3E52C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_data_3E530);
#define fn_1_EF5E0__fzgx_obj_lbl_1_data_3E530 (*(u32 *)(lbl_1_data_3E530__fzgx_owner + 0x0))
#define fn_1_EF5E0__lbl_1_data_3E530__fzgx_offset_4 (*(s16 *)(lbl_1_data_3E530__fzgx_owner + 0x4))
#endif
s16 fn_1_EF5E0__fzgx_pool_gap_3E536 = 1;
u8 fn_1_EF5E0__fzgx_pool_gap_3E538[0x2D4 - 0x1E0] = {1};
char fn_1_EF5E0__fzgx_pool_data_3E62C[8] = "ghost.c";

/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base */
#ifdef __MWERKS__
u32 fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B180[2];
s32 fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B188;
s32 fn_1_EF5E0__lbl_1_bss_7B188__fzgx_offset_4;
#else
#define fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#define fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B188 (*(s32 *)&GHOST_BSS.unk_8)
#define fn_1_EF5E0__lbl_1_bss_7B188__fzgx_offset_4 (*(s32 *)&GHOST_BSS.unk_C)
#endif
u8 fn_1_EF5E0__fzgx_pool_gap_7B190[0x1C];
#ifdef __MWERKS__
Fn1EF5E0Entry fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B1AC[127];
#else
#define fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B1AC (*(Fn1EF5E0Entry (*)[127])&GHOST_BSS.arr_2C)
#endif
#ifdef __MWERKS__
void *fn_1_EF5E0__fzgx_obj_lbl_1_bss_7C584[177];
#else
#define fn_1_EF5E0__fzgx_obj_lbl_1_bss_7C584 (*(void * (*)[177])&GHOST_BSS.unk_1404[0])
#endif
u8 fn_1_EF5E0__fzgx_pool_gap_7C848[0x14];
#ifdef __MWERKS__
u32 fn_1_EF5E0__fzgx_obj_lbl_1_bss_7C85C;
u8 fn_1_EF5E0__lbl_1_bss_7C85C__fzgx_offset_4;
#else
#define fn_1_EF5E0__fzgx_obj_lbl_1_bss_7C85C (*(u32 *)&GHOST_BSS.unk_16DC)
#define fn_1_EF5E0__lbl_1_bss_7C85C__fzgx_offset_4 (*(u8 *)&GHOST_BSS.unk_16E0)
#endif
u8 fn_1_EF5E0__fzgx_pool_gap_7C861;
u8 fn_1_EF5E0__fzgx_pool_gap_7C862;
u8 fn_1_EF5E0__fzgx_pool_gap_7C863;
#ifdef __MWERKS__
void *fn_1_EF5E0__lbl_1_bss_7C85C__fzgx_offset_8;
#else
#define fn_1_EF5E0__lbl_1_bss_7C85C__fzgx_offset_8 (*(void * *)&GHOST_BSS.unk_16E4)
#endif
u8 fn_1_EF5E0__fzgx_pool_gap_7C868[0xE4];
#ifdef __MWERKS__
u32 fn_1_EF5E0__fzgx_obj_lbl_1_bss_7C94C[VERSION_SELECT(21, 21, 9)];
s32 fn_1_EF5E0__lbl_1_bss_7C94C__fzgx_offset_54;
#else
#define fn_1_EF5E0__fzgx_obj_lbl_1_bss_7C94C (*(u32 (*)[21])&GHOST_BSS.unk_17CC)
#define fn_1_EF5E0__lbl_1_bss_7C94C__fzgx_offset_54 (*(s32 *)&GHOST_BSS.unk_1820)
#endif

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_EF5E0_fzgx_bss_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B180[0];
    s = fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B188;
    s = fn_1_EF5E0__lbl_1_bss_7B188__fzgx_offset_4;
    s = fn_1_EF5E0__fzgx_pool_gap_7B190[0];
    s = fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B1AC[0].unk_0;
    s = (uptr)fn_1_EF5E0__fzgx_obj_lbl_1_bss_7C584[0];
    s = fn_1_EF5E0__fzgx_pool_gap_7C848[0];
    s = fn_1_EF5E0__fzgx_obj_lbl_1_bss_7C85C;
    s = fn_1_EF5E0__lbl_1_bss_7C85C__fzgx_offset_4;
    s = fn_1_EF5E0__fzgx_pool_gap_7C861;
    s = fn_1_EF5E0__fzgx_pool_gap_7C862;
    s = fn_1_EF5E0__fzgx_pool_gap_7C863;
    s = (uptr)fn_1_EF5E0__lbl_1_bss_7C85C__fzgx_offset_8;
    s = fn_1_EF5E0__fzgx_pool_gap_7C868[0];
    s = fn_1_EF5E0__fzgx_obj_lbl_1_bss_7C94C[0];
    s = fn_1_EF5E0__lbl_1_bss_7C94C__fzgx_offset_54;
    s = fn_1_EF5E0__fzgx_obj_lbl_1_data_3E358[0];
    s = fn_1_EF5E0__fzgx_pool_gap_3E364[0];
    s = fn_1_EF5E0__fzgx_obj_lbl_1_data_3E52C;
    s = fn_1_EF5E0__fzgx_obj_lbl_1_data_3E530;
    s = fn_1_EF5E0__lbl_1_data_3E530__fzgx_offset_4;
    s = fn_1_EF5E0__fzgx_pool_gap_3E536;
    s = fn_1_EF5E0__fzgx_pool_gap_3E538[0];
    s = fn_1_EF5E0__fzgx_pool_data_3E62C[0];
}
#pragma section code_type ".text"

void fn_1_EF5E0(void) {
    f32 a;
    u8 b;
    s16 value;
    u8 *record;
    u8 *records;
    void *buffer;

    if (fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B188 != 0 && fn_1_EF5E0__lbl_1_bss_7B188__fzgx_offset_4 != 0) {
        fn_1_EE530();
        if (fn_1_EF5E0__fzgx_obj_lbl_1_bss_7C584[0] != NULL) {
            fn_1_46B4(lbl_801A6410[0], (void *)(fn_1_EF5E0__fzgx_obj_lbl_1_bss_7C584[0]), fn_1_EF5E0__fzgx_pool_data_3E62C, VERSION_SELECT(0xEDD, 0xEDD, 0xEB2));
        }
        buffer = ((void *)fn_1_4630(lbl_801A6410[0], 0x3E80, fn_1_EF5E0__fzgx_pool_data_3E62C, VERSION_SELECT(0xEE0, 0xEE0, 0xEB5)));
        fn_80008BA8(buffer, fn_1_EF5E0__lbl_1_bss_7C85C__fzgx_offset_8, 0x3E80);
        record = fn_1_3F0D8(0, &a, &b);
        value = fn_1_EF5E0__lbl_1_data_3E530__fzgx_offset_4;
        fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B1AC[0].unk_0 = value;
        fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B1AC[0].unk_1 = fn_1_EF5E0__lbl_1_bss_7C85C__fzgx_offset_4;
        fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B1AC[0].unk_18 = fn_1_EF5E0__lbl_1_bss_7C94C__fzgx_offset_54;
        fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B1AC[0].unk_1C = *(Fn1EF5E0Words *)(record + LAYOUT_OFFSETOF(CarProgress, unk_1D8));
        fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B1AC[0].unk_8 = 0x46;
        fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B1AC[0].unk_9 = 0x5A;
        fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B1AC[0].unk_A = 0;
        fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B1AC[0].unk_3 = 1;
        if (value >= 0x29 && value < 0x3A) {
            records = fn_1_36AD0();
            fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B1AC[0].unk_4 = 1;
            fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B1AC[0].unk_5 = records[0x81A4];
            fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B1AC[0].unk_6 = records[0x81AC];
            fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B1AC[0].unk_7 = records[0x81B4];
        } else {
            fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B1AC[0].unk_4 = 0;
        }
        fn_1_EF5E0__fzgx_obj_lbl_1_bss_7B1AC[0].unk_2 = lbl_1_bss_8B3A0.unk_9F << 8;
        fn_1_EF5E0__fzgx_obj_lbl_1_bss_7C584[0] = buffer;
        fn_1_EF5E0__fzgx_obj_lbl_1_data_3E52C = 6;
    }
}
/* fzgx:end fn_1_EF5E0 */

/* fzgx:begin fn_1_EF764 */
// fn_1_EF764: empty in retail (single blr).
void fn_1_EF764(void) {
}
/* fzgx:end fn_1_EF764 */

/* fzgx:begin fn_1_EF768 */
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
} lbl_1_bss_7ECB4_t;

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_EF768__fzgx_obj_lbl_1_bss_7B180[2];
u32 fn_1_EF768__fzgx_obj_lbl_1_bss_7B188[2];
#else
#define fn_1_EF768__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#define fn_1_EF768__fzgx_obj_lbl_1_bss_7B188 (*(u32 (*)[2])&GHOST_BSS.unk_8)
#endif
#ifdef __MWERKS__
u32 fn_1_EF768__lbl_1_bss_7B190[2];
#else
#define fn_1_EF768__lbl_1_bss_7B190 (*(u32 (*)[2])&GHOST_BSS.unk_10)
#endif
#ifdef __MWERKS__
s32 fn_1_EF768__lbl_1_bss_7B198;
#else
#define fn_1_EF768__lbl_1_bss_7B198 (*(s32 *)&GHOST_BSS.unk_18)
#endif
#ifdef __MWERKS__
uptr lbl_1_bss_7B19C[2];
#else
#define lbl_1_bss_7B19C (*(uptr (*)[2])&GHOST_BSS.unk_1C)
#endif
#ifdef __MWERKS__
u32 fn_1_EF768__fzgx_obj_lbl_1_bss_7B1A4[2];
lbl_1_bss_7B1AC_t fn_1_EF768__fzgx_obj_lbl_1_bss_7B1AC;
#else
#define fn_1_EF768__fzgx_obj_lbl_1_bss_7B1A4 (*(u32 (*)[2])&GHOST_BSS.unk_24)
#define fn_1_EF768__fzgx_obj_lbl_1_bss_7B1AC (*(lbl_1_bss_7B1AC_t *)&GHOST_BSS.arr_2C)
#endif
#ifdef __MWERKS__
lbl_1_bss_7C584_t fn_1_EF768__fzgx_obj_lbl_1_bss_7C584;
#else
#define fn_1_EF768__fzgx_obj_lbl_1_bss_7C584 (*(lbl_1_bss_7C584_t *)&GHOST_BSS.unk_1404[0])
#endif
#ifdef __MWERKS__
u32 fn_1_EF768__lbl_1_bss_7C848[2];
#else
#define fn_1_EF768__lbl_1_bss_7C848 (*(u32 (*)[2])&GHOST_BSS.unk_16C8)
#endif
#ifdef __MWERKS__
u32 fn_1_EF768__lbl_1_bss_7C850[3];
#else
#define fn_1_EF768__lbl_1_bss_7C850 (*(u32 (*)[3])&GHOST_BSS.unk_16D0)
#endif
#ifdef __MWERKS__
u32 fn_1_EF768__fzgx_obj_lbl_1_bss_7C85C[28];
u8 fn_1_EF768__lbl_1_bss_7C85C__fzgx_offset_70;
u8 fn_1_EF768__lbl_1_bss_7C85C__fzgx_offset_71;
u8 fn_1_EF768__lbl_1_bss_7C85C__fzgx_offset_72;
u32 fn_1_EF768__lbl_1_bss_7C8CE__fzgx_offset_2[17];
#else
#define fn_1_EF768__fzgx_obj_lbl_1_bss_7C85C (*(u32 (*)[28])&GHOST_BSS.unk_16DC)
#define fn_1_EF768__lbl_1_bss_7C85C__fzgx_offset_70 (*(u8 *)&GHOST_BSS.unk_174C)
#define fn_1_EF768__lbl_1_bss_7C85C__fzgx_offset_71 (*(u8 *)&GHOST_BSS.unk_174D)
#define fn_1_EF768__lbl_1_bss_7C85C__fzgx_offset_72 (*(u8 *)&GHOST_BSS.unk_174E)
#define fn_1_EF768__lbl_1_bss_7C8CE__fzgx_offset_2 (*(uptr (*)[17])&GHOST_BSS.unk_1750)
#endif
#ifdef __MWERKS__
u32 fn_1_EF768__lbl_1_bss_7C914[13];
#else
#define fn_1_EF768__lbl_1_bss_7C914 (*(uptr (*)[13])&GHOST_BSS.unk_1794[0])
#endif
#ifdef __MWERKS__
u32 fn_1_EF768__lbl_1_bss_7C948;
#else
#define fn_1_EF768__lbl_1_bss_7C948 (*(u32 *)&GHOST_BSS.unk_17C8)
#endif
#ifdef __MWERKS__
u32 fn_1_EF768__lbl_1_bss_7C94C[67];
#else
#define fn_1_EF768__lbl_1_bss_7C94C (*(u32 (*)[67])&GHOST_BSS.unk_17CC)
#endif
#ifdef __MWERKS__
u32 fn_1_EF768__lbl_1_bss_7CA58[2020];
#else
#define fn_1_EF768__lbl_1_bss_7CA58 (*(u32 (*)[2020])&GHOST_BSS.arr_18D8)
#endif
#ifdef __MWERKS__
u32 fn_1_EF768__fzgx_obj_lbl_1_bss_7E9E8[6];
#else
#define fn_1_EF768__fzgx_obj_lbl_1_bss_7E9E8 (*(u32 (*)[6])&GHOST_BSS.arr_3868)
#endif
#ifdef __MWERKS__
u32 fn_1_EF768__lbl_1_bss_7EA00[14];
#else
#define fn_1_EF768__lbl_1_bss_7EA00 (*(u32 (*)[14])&GHOST_BSS.unk_3880)
#endif
#ifdef __MWERKS__
u32 fn_1_EF768__lbl_1_bss_7EA38[159];
#else
#define fn_1_EF768__lbl_1_bss_7EA38 (*(u32 (*)[159])&GHOST_BSS.unk_38B8)
#endif
#ifdef __MWERKS__
lbl_1_bss_7ECB4_t fn_1_EF768__fzgx_obj_lbl_1_bss_7ECB4;
#else
#define fn_1_EF768__fzgx_obj_lbl_1_bss_7ECB4 (*(lbl_1_bss_7ECB4_t *)&GHOST_BSS.unk_3B34)
#endif

#pragma section code_type ".fzgxpool"
static void fn_1_EF768_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_EF768__fzgx_obj_lbl_1_bss_7B180;
    s = *(u8 *)&fn_1_EF768__fzgx_obj_lbl_1_bss_7B188;
    s = *(u8 *)&fn_1_EF768__lbl_1_bss_7B190;
    s = *(u8 *)&fn_1_EF768__lbl_1_bss_7B198;
    s = *(u8 *)&lbl_1_bss_7B19C;
    s = *(u8 *)&fn_1_EF768__fzgx_obj_lbl_1_bss_7B1A4;
    s = *(u8 *)&fn_1_EF768__fzgx_obj_lbl_1_bss_7B1AC;
    s = *(u8 *)&fn_1_EF768__fzgx_obj_lbl_1_bss_7C584;
    s = *(u8 *)&fn_1_EF768__lbl_1_bss_7C848;
    s = *(u8 *)&fn_1_EF768__lbl_1_bss_7C850;
    s = *(u8 *)&fn_1_EF768__fzgx_obj_lbl_1_bss_7C85C;
    s = fn_1_EF768__lbl_1_bss_7C85C__fzgx_offset_70;
    s = fn_1_EF768__lbl_1_bss_7C85C__fzgx_offset_71;
    s = *(u8 *)&fn_1_EF768__lbl_1_bss_7C85C__fzgx_offset_72;
    s = *(u8 *)&fn_1_EF768__lbl_1_bss_7C8CE__fzgx_offset_2;
    s = *(u8 *)&fn_1_EF768__lbl_1_bss_7C914;
    s = *(u8 *)&fn_1_EF768__lbl_1_bss_7C948;
    s = *(u8 *)&fn_1_EF768__lbl_1_bss_7C94C;
    s = *(u8 *)&fn_1_EF768__lbl_1_bss_7CA58;
    s = *(u8 *)&fn_1_EF768__fzgx_obj_lbl_1_bss_7E9E8;
    s = *(u8 *)&fn_1_EF768__lbl_1_bss_7EA00;
    s = *(u8 *)&fn_1_EF768__lbl_1_bss_7EA38;
    s = *(u8 *)&fn_1_EF768__fzgx_obj_lbl_1_bss_7ECB4;
}
#pragma section code_type ".text"

void fn_1_EF768(void) {
    uptr *p;
    u32 i;
    uptr v;
    uptr h;
    Obj_3B34 *o;

    
    fn_1_EE530();
    h = (uptr)fn_1_4630(lbl_801A6410[0], 0x3ea8, (const char *)lbl_1_data_3E62C, VERSION_SELECT(0xf14, 0xf14, 0xee9));
    lbl_1_bss_7B19C[0] = h;
    fn_80008BA8((void *)h, fn_1_EF768__fzgx_obj_lbl_1_bss_7B1AC.unk_2c, 0x28);
    fn_80008BA8((void *)(lbl_1_bss_7B19C[0] + 0x28), (void *)fn_1_EF768__fzgx_obj_lbl_1_bss_7C584.unk_1404[0], 0x3e80);
    o = &fn_1_EF768__fzgx_obj_lbl_1_bss_7ECB4.unk_3b34;
    o->unk_8 = lbl_1_bss_7B19C[0];
    o->unk_c = 0x3ea8;
    o->unk_10 = 2;
    fn_1_C0510(o);
    p = fn_1_EF768__fzgx_obj_lbl_1_bss_7C584.unk_1404;
    for (i = 0; i < 0x7f; i++) {
        v = p[i];
        if (v != 0) {
            fn_1_46B4(lbl_801A6410[0], (void *)v, (const char *)lbl_1_data_3E62C, VERSION_SELECT(0xf28, 0xf28, 0xefd));
            p[i] = 0;
        }
    }
    lbl_1_data_3E52C = 7;
}
/* fzgx:end fn_1_EF768 */

/* fzgx:begin fn_1_EF85C */





// fn_1_EF85C: empty in retail (single blr).
void fn_1_EF85C(void) {
}
/* fzgx:end fn_1_EF85C */

/* fzgx:begin fn_1_EF860 */
#ifdef __MWERKS__
extern uptr lbl_1_bss_7B19C[2];
#else
#define lbl_1_bss_7B19C (*(uptr (*)[2])&GHOST_BSS.unk_1C)
#endif

void fn_1_EF860(void) {
    u8 *base = lbl_1_data_3E358;
    u32 value;

    fn_1_EE530();
    if (!fn_1_B7C00()) {
        if (!fn_1_B7CD4()) {
            value = ((int)fn_1_B7C5C());
            OSReport(GHOST_DATA((const char *)(base + VERSION_SELECT(0x3ac, 0x3ac, 0x380)), (const char *)lbl_1_data_3E704), value);
        }
        if (lbl_1_bss_7B19C[0] != 0) {
            fn_1_46B4(lbl_801A6410[0], (void *)lbl_1_bss_7B19C[0], GHOST_DATA((const char *)(void *)((base + VERSION_SELECT(0x2d4, 0x2d4, 0x2a8))), (const char *)lbl_1_data_3E62C), VERSION_SELECT(0xf44, 0xf44, 0xf19));
            lbl_1_bss_7B19C[0] = 0;
        }
        if (lbl_1_bss_7ECB4.unk_14 == (s8)8) {
            fn_1_C1394(&lbl_1_bss_7ECB4);
            GHOST_DATA(*((u32 *)(base + VERSION_SELECT(0x1d4, 0x1d4, 0x1a8))), lbl_1_data_3E52C) = 0xd;
        } else {
            GHOST_DATA(*((u32 *)(base + VERSION_SELECT(0x1d4, 0x1d4, 0x1a8))), lbl_1_data_3E52C) = 8;
        }
    }
}
/* fzgx:end fn_1_EF860 */

/* fzgx:begin fn_1_EF920 */
// fn_1_EF920: empty in retail (single blr).
void fn_1_EF920(void) {
}
/* fzgx:end fn_1_EF920 */

/* fzgx:begin fn_1_EF924 */
void fn_1_EF924(void) {
    fn_1_EE530();
    lbl_1_data_3E52C = lbl_1_data_3E538;
    GHOST_BC29C_CALL((((u8 *)&lbl_1_bss_7ECB4)));
    fn_1_B9C0C();
    fn_1_1596DC(2);
    fn_1_484CC(2);
}
/* fzgx:end fn_1_EF924 */

/* fzgx:begin fn_1_EF978 */
// fn_1_EF978: empty in retail (single blr).
void fn_1_EF978(void) {
}
/* fzgx:end fn_1_EF978 */

/* fzgx:begin fn_1_EF97C */
#ifdef __MWERKS__
extern s32 lbl_1_bss_7B198;
#else
#define lbl_1_bss_7B198 (*(s32 *)&GHOST_BSS.unk_18)
#endif

void fn_1_EF97C(void) {
    u8 *base = lbl_1_data_3E358;

    fn_1_EE530();

    if ((lbl_1_bss_9F8[0].unk_8 >> 8) & 1) {
        GHOST_DATA(*(s32 *)(base + VERSION_SELECT(0x1D4, 0x1D4, 0x1A8)), *(s32 *)&lbl_1_data_3E52C) = 10;
    }

    fn_1_49410();
    fn_1_495FC();
    fn_1_496FC(lbl_1_rodata_6D20, lbl_1_rodata_6D24);
    fn_1_495C8(9);

    if (lbl_1_bss_7B198) {
        fn_1_4AE0C(GHOST_DATA((const char *)(base + VERSION_SELECT(0x40C, 0x40C, 0x3F0)), (const char *)lbl_1_data_3E73C + 0x28));
    } else {
        fn_1_4AE0C(GHOST_DATA((const char *)(base + VERSION_SELECT(0x458, 0x458, 0x43c)), (const char *)lbl_1_data_3E73C + 0x74));
    }
}
/* fzgx:end fn_1_EF97C */

/* fzgx:begin fn_1_EFA18 */
// fn_1_EFA18: empty in retail (single blr).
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
// fn_1_EFA4C: empty in retail (single blr).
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
// fn_1_EFA88: empty in retail (single blr).
void fn_1_EFA88(void) {
}
/* fzgx:end fn_1_EFA88 */

/* fzgx:begin fn_1_EFA8C */
/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; the fzgx_pool_gap_ objects span the retail objects in between, which this function does not touch */
#ifdef __MWERKS__
u32 fn_1_EFA8C__fzgx_obj_lbl_1_bss_7B180[2];
#else
#define fn_1_EFA8C__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#endif
u8 fn_1_EFA8C__fzgx_pool_gap_7B188[0x13FC];
#ifdef __MWERKS__
u32 fn_1_EFA8C__fzgx_obj_lbl_1_bss_7C584[127];
#else
#define fn_1_EFA8C__fzgx_obj_lbl_1_bss_7C584 (*(uptr (*)[127])&GHOST_BSS.unk_1404[0])
#endif
#ifdef __MWERKS__
f32 *fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_1FC[5];
#else
#define fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_1FC (*(f32 * (*)[5])&GHOST_BSS.unk_1600[0])
#endif
#ifdef __MWERKS__
f32 *fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_210[5];
#else
#define fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_210 (*(f32 * (*)[5])&GHOST_BSS.unk_1614[0])
#endif
#ifdef __MWERKS__
f32 *fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_224[5];
#else
#define fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_224 (*(f32 * (*)[5])&GHOST_BSS.unk_1628[0])
#endif
#ifdef __MWERKS__
f32 *fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_238[5];
#else
#define fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_238 (*(f32 * (*)[5])&GHOST_BSS.unk_163C[0])
#endif
#ifdef __MWERKS__
u8 *fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_24C[5];
#else
#define fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_24C (*(u8 * (*)[5])&GHOST_BSS.unk_1650[0])
#endif
#ifdef __MWERKS__
s16 *fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_260[5];
#else
#define fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_260 (*(s16 * (*)[5])&GHOST_BSS.unk_1664[0])
#endif
#ifdef __MWERKS__
u8 *fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_274[5];
#else
#define fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_274 (*(u8 * (*)[5])&GHOST_BSS.unk_1678[0])
#endif
#ifdef __MWERKS__
u8 *fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_288[5];
#else
#define fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_288 (*(u8 * (*)[5])&GHOST_BSS.unk_168C[0])
#endif
#ifdef __MWERKS__
u16 *fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_29C[5];
#else
#define fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_29C (*(u16 * (*)[5])&GHOST_BSS.unk_16A0[0])
#endif
#ifdef __MWERKS__
GhostHeader *fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_2B0[5];
#else
#define fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_2B0 (*(GhostHeader * (*)[5])&GHOST_BSS.unk_16B4)
#endif
u32 fn_1_EFA8C__fzgx_pool_gap_7C848[0x21];
u8 fn_1_EFA8C__fzgx_pool_gap_7C8CC;
u8 fn_1_EFA8C__fzgx_pool_gap_7C8CD;
#ifdef __MWERKS__
u8 fn_1_EFA8C__fzgx_obj_lbl_1_bss_7C8CE;
#else
#define fn_1_EFA8C__fzgx_obj_lbl_1_bss_7C8CE (*(u8 *)&GHOST_BSS.unk_174E)
#endif
u8 fn_1_EFA8C__fzgx_pool_gap_7C8CF;
u32 fn_1_EFA8C__fzgx_pool_gap_7C8D0;
#ifdef __MWERKS__
u8 fn_1_EFA8C__lbl_1_bss_7C8CE__fzgx_offset_6;
#else
#define fn_1_EFA8C__lbl_1_bss_7C8CE__fzgx_offset_6 (*(u8 *)&GHOST_BSS.unk_1754)
#endif
u8 fn_1_EFA8C__fzgx_pool_gap_7C8D5;
u8 fn_1_EFA8C__fzgx_pool_gap_7C8D6;
u8 fn_1_EFA8C__fzgx_pool_gap_7C8D7;
u32 fn_1_EFA8C__fzgx_pool_gap_7C8D8[0x1D];
#ifdef __MWERKS__
u32 fn_1_EFA8C__fzgx_obj_lbl_1_bss_7C94C;
#else
#define fn_1_EFA8C__fzgx_obj_lbl_1_bss_7C94C (*(u32 *)&GHOST_BSS.unk_17CC)
#endif
u32 fn_1_EFA8C__fzgx_pool_gap_7C950[VERSION_SELECT(0xF, 0xF, 3)];
#ifdef __MWERKS__
u32 fn_1_EFA8C__lbl_1_bss_7C94C__fzgx_offset_40[5];
#else
#define fn_1_EFA8C__lbl_1_bss_7C94C__fzgx_offset_40 (*(u32 (*)[5])&GHOST_BSS.arr_180C)
#endif
u32 fn_1_EFA8C__fzgx_pool_gap_7C9A0;
#ifdef __MWERKS__
u32 fn_1_EFA8C__lbl_1_bss_7C94C__fzgx_offset_58[5];
#else
#define fn_1_EFA8C__lbl_1_bss_7C94C__fzgx_offset_58 (*(u32 (*)[5])&GHOST_BSS.unk_1824)
#endif

/* the retail TU's .data objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base */
#ifdef __MWERKS__
u8 fn_1_EFA8C__fzgx_obj_lbl_1_data_3E358[0xC] = {1};
#else
FZGX_OWNER(lbl_1_data_3E358);
#define fn_1_EFA8C__fzgx_obj_lbl_1_data_3E358 (*(u8 (*)[12])(lbl_1_data_3E358__fzgx_owner + 0x0))
#endif
u8 fn_1_EFA8C__fzgx_pool_gap_3E364[VERSION_SELECT(0x1D4 - 0xC, 0x1D4 - 0xC, 0x1A8 - 0xC)] = {1};
#ifdef __MWERKS__
s32 fn_1_EFA8C__fzgx_obj_lbl_1_data_3E52C = 1;
#else
FZGX_OWNER(lbl_1_data_3E52C);
#define fn_1_EFA8C__fzgx_obj_lbl_1_data_3E52C (*(s32 *)(lbl_1_data_3E52C__fzgx_owner + 0x0))
#endif
u8 fn_1_EFA8C__fzgx_pool_gap_3E530[0x2D4 - 0x1D8] = {1};
char fn_1_EFA8C__fzgx_pool_data_3E62C[8] = "ghost.c";
u8 fn_1_EFA8C__fzgx_pool_gap_3E634[0x78] = {1};
char fn_1_EFA8C__fzgx_pool_data_3E6AC[16] = "save_???[%d]\n";

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_EFA8C_fzgx_bss_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fn_1_EFA8C__fzgx_obj_lbl_1_bss_7B180[0];
    s = fn_1_EFA8C__fzgx_pool_gap_7B188[0];
    s = fn_1_EFA8C__fzgx_obj_lbl_1_bss_7C584[0];
    s = (uptr)fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_1FC[0];
    s = (uptr)fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_210[0];
    s = (uptr)fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_224[0];
    s = (uptr)fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_238[0];
    s = (uptr)fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_24C[0];
    s = (uptr)fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_260[0];
    s = (uptr)fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_274[0];
    s = (uptr)fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_288[0];
    s = (uptr)fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_29C[0];
    s = (uptr)fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_2B0[0];
    s = fn_1_EFA8C__fzgx_pool_gap_7C848[0];
    s = fn_1_EFA8C__fzgx_pool_gap_7C8CC;
    s = fn_1_EFA8C__fzgx_pool_gap_7C8CD;
    s = fn_1_EFA8C__fzgx_obj_lbl_1_bss_7C8CE;
    s = fn_1_EFA8C__fzgx_pool_gap_7C8CF;
    s = fn_1_EFA8C__fzgx_pool_gap_7C8D0;
    s = fn_1_EFA8C__lbl_1_bss_7C8CE__fzgx_offset_6;
    s = fn_1_EFA8C__fzgx_pool_gap_7C8D5;
    s = fn_1_EFA8C__fzgx_pool_gap_7C8D6;
    s = fn_1_EFA8C__fzgx_pool_gap_7C8D7;
    s = fn_1_EFA8C__fzgx_pool_gap_7C8D8[0];
    s = fn_1_EFA8C__fzgx_obj_lbl_1_bss_7C94C;
    s = fn_1_EFA8C__fzgx_pool_gap_7C950[0];
    s = fn_1_EFA8C__lbl_1_bss_7C94C__fzgx_offset_40[0];
    s = fn_1_EFA8C__fzgx_pool_gap_7C9A0;
    s = fn_1_EFA8C__lbl_1_bss_7C94C__fzgx_offset_58[0];
    s = fn_1_EFA8C__fzgx_obj_lbl_1_data_3E358[0];
    s = fn_1_EFA8C__fzgx_pool_gap_3E364[0];
    s = fn_1_EFA8C__fzgx_obj_lbl_1_data_3E52C;
    s = fn_1_EFA8C__fzgx_pool_gap_3E530[0];
    s = fn_1_EFA8C__fzgx_pool_data_3E62C[0];
    s = fn_1_EFA8C__fzgx_pool_gap_3E634[0];
    s = fn_1_EFA8C__fzgx_pool_data_3E6AC[0];
}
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

void fn_1_EFA8C(void) {
    u32 idx;
    GhostRec *buf;
    GhostHeader *hdr;
    u32 i;
    u32 last;
    f32 t;
    u32 x;
    u32 y;
    u32 z;
    char msg[0x100];
    char msg2[0x100];

    for (i = 0; i < fn_1_EFA8C__lbl_1_bss_7C8CE__fzgx_offset_6; i++) {
        if (fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_1FC[i] != NULL) {
            fn_1_46B4( lbl_801A6410[0], (void *)(fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_1FC[i]), fn_1_EFA8C__fzgx_pool_data_3E62C, VERSION_SELECT(0xFA4, 0xFA4, 0xF79));
            fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_1FC[i] = NULL;
        }
        if (fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_210[i] != NULL) {
            fn_1_46B4( lbl_801A6410[0], (void *)(fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_210[i]), fn_1_EFA8C__fzgx_pool_data_3E62C, VERSION_SELECT(0xFA5, 0xFA5, 0xF7A));
            fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_210[i] = NULL;
        }
        if (fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_224[i] != NULL) {
            fn_1_46B4( lbl_801A6410[0], (void *)(fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_224[i]), fn_1_EFA8C__fzgx_pool_data_3E62C, VERSION_SELECT(0xFA6, 0xFA6, 0xF7B));
            fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_224[i] = NULL;
        }
        if (fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_238[i] != NULL) {
            fn_1_46B4( lbl_801A6410[0], (void *)(fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_238[i]), fn_1_EFA8C__fzgx_pool_data_3E62C, VERSION_SELECT(0xFA7, 0xFA7, 0xF7C));
            fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_238[i] = NULL;
        }
        if (fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_24C[i] != NULL) {
            fn_1_46B4( lbl_801A6410[0], (void *)(fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_24C[i]), fn_1_EFA8C__fzgx_pool_data_3E62C, VERSION_SELECT(0xFA8, 0xFA8, 0xF7D));
            fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_24C[i] = NULL;
        }
        if (fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_260[i] != NULL) {
            fn_1_46B4( lbl_801A6410[0], (void *)(fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_260[i]), fn_1_EFA8C__fzgx_pool_data_3E62C, VERSION_SELECT(0xFA9, 0xFA9, 0xF7E));
            fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_260[i] = NULL;
        }
        if (fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_274[i] != NULL) {
            fn_1_46B4( lbl_801A6410[0], (void *)(fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_274[i]), fn_1_EFA8C__fzgx_pool_data_3E62C, VERSION_SELECT(0xFAA, 0xFAA, 0xF7F));
            fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_274[i] = NULL;
        }
        if (fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_288[i] != NULL) {
            fn_1_46B4( lbl_801A6410[0], (void *)(fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_288[i]), fn_1_EFA8C__fzgx_pool_data_3E62C, VERSION_SELECT(0xFAB, 0xFAB, 0xF80));
            fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_288[i] = NULL;
        }
        if (fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_29C[i] != NULL) {
            fn_1_46B4( lbl_801A6410[0], (void *)(fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_29C[i]), fn_1_EFA8C__fzgx_pool_data_3E62C, VERSION_SELECT(0xFAC, 0xFAC, 0xF81));
            fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_29C[i] = NULL;
        }
        sprintf(msg, fn_1_EFA8C__fzgx_pool_data_3E6AC, i);
    }

    for (idx = 0; idx < fn_1_EFA8C__lbl_1_bss_7C8CE__fzgx_offset_6; idx++) {
        fn_1_EFA8C__lbl_1_bss_7C94C__fzgx_offset_58[idx] = fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_2B0[idx]->unk_18;
#ifndef __MWERKS__
        /* a header with no key (damaged file): `count - 1` below wraps and the loops run 2^32 steps, on retail as well; one key is the least they can read (M-163 class, not seen on a console) */
        if (fn_1_EFA8C__lbl_1_bss_7C94C__fzgx_offset_58[idx] == 0) {
            fn_1_EFA8C__lbl_1_bss_7C94C__fzgx_offset_58[idx] = 1;
        }
#endif
        fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_210[idx] = ((void *)fn_1_4630((*((s32 *)&lbl_801A6410)), fn_1_EFA8C__lbl_1_bss_7C94C__fzgx_offset_58[idx] * 4, fn_1_EFA8C__fzgx_pool_data_3E62C, VERSION_SELECT(0xFB8, 0xFB8, 0xF8D)));
        fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_224[idx] = ((void *)fn_1_4630((*((s32 *)&lbl_801A6410)), fn_1_EFA8C__lbl_1_bss_7C94C__fzgx_offset_58[idx] * 4, fn_1_EFA8C__fzgx_pool_data_3E62C, VERSION_SELECT(0xFB9, 0xFB9, 0xF8E)));
        fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_238[idx] = ((void *)fn_1_4630((*((s32 *)&lbl_801A6410)), fn_1_EFA8C__lbl_1_bss_7C94C__fzgx_offset_58[idx] * 4, fn_1_EFA8C__fzgx_pool_data_3E62C, VERSION_SELECT(0xFBA, 0xFBA, 0xF8F)));
        fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_1FC[idx] = ((void *)fn_1_4630((*((s32 *)&lbl_801A6410)), fn_1_EFA8C__lbl_1_bss_7C94C__fzgx_offset_58[idx] * 4, fn_1_EFA8C__fzgx_pool_data_3E62C, VERSION_SELECT(0xFBB, 0xFBB, 0xF90)));
        fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_24C[idx] = ((void *)fn_1_4630((*((s32 *)&lbl_801A6410)), fn_1_EFA8C__lbl_1_bss_7C94C__fzgx_offset_58[idx], fn_1_EFA8C__fzgx_pool_data_3E62C, VERSION_SELECT(0xFBC, 0xFBC, 0xF91)));
        fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_260[idx] = ((void *)fn_1_4630((*((s32 *)&lbl_801A6410)), fn_1_EFA8C__lbl_1_bss_7C94C__fzgx_offset_58[idx] * 2, fn_1_EFA8C__fzgx_pool_data_3E62C, VERSION_SELECT(0xFBD, 0xFBD, 0xF92)));
        fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_274[idx] = ((void *)fn_1_4630((*((s32 *)&lbl_801A6410)), fn_1_EFA8C__lbl_1_bss_7C94C__fzgx_offset_58[idx], fn_1_EFA8C__fzgx_pool_data_3E62C, VERSION_SELECT(0xFBE, 0xFBE, 0xF93)));
        fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_288[idx] = ((void *)fn_1_4630((*((s32 *)&lbl_801A6410)), fn_1_EFA8C__lbl_1_bss_7C94C__fzgx_offset_58[idx], fn_1_EFA8C__fzgx_pool_data_3E62C, VERSION_SELECT(0xFBF, 0xFBF, 0xF94)));
        fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_29C[idx] = ((void *)fn_1_4630((*((s32 *)&lbl_801A6410)), fn_1_EFA8C__lbl_1_bss_7C94C__fzgx_offset_58[idx] * 2, fn_1_EFA8C__fzgx_pool_data_3E62C, VERSION_SELECT(0xFC0, 0xFC0, 0xF95)));
        sprintf(msg2, fn_1_EFA8C__fzgx_pool_data_3E6AC, idx);
    }

    for (idx = 0; idx < fn_1_EFA8C__lbl_1_bss_7C8CE__fzgx_offset_6; idx++) {
        buf = (GhostRec *)(fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_2B0[idx] + 1);
        t = 0.0f;
        for (i = 0; i < fn_1_EFA8C__lbl_1_bss_7C94C__fzgx_offset_58[idx] - 1; i++) {
            fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_1FC[idx][i] = t;
            fn_1_EFA8C_store_record(idx, i, &buf[i], &x, &y, &z);
            t += buf[i + 1].unk_0;
        }

        last = fn_1_EFA8C__lbl_1_bss_7C94C__fzgx_offset_58[idx] - 1;
        fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_1FC[idx][last] = t;
        fn_1_EFA8C_store_record(idx, last, &buf[last], &x, &y, &z);

        hdr = fn_1_EFA8C__lbl_1_bss_7C584__fzgx_offset_2B0[idx];
        fn_1_EFA8C__lbl_1_bss_7C94C__fzgx_offset_40[idx] = hdr->unk_25 * 1000 + hdr->unk_24 * 60000 + hdr->unk_26;
    }
    fn_1_EFA8C__fzgx_obj_lbl_1_data_3E52C = 0x10;
}
/* fzgx:end fn_1_EFA8C */

/* fzgx:begin fn_1_F0164 */
// fn_1_F0164: empty in retail (single blr).
void fn_1_F0164(void) {
}
/* fzgx:end fn_1_F0164 */

/* fzgx:begin fn_1_F0168 */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_F0168__fzgx_obj_lbl_1_bss_7B180[2];
u32 fn_1_F0168__fzgx_obj_lbl_1_bss_7B188[2];
#else
#define fn_1_F0168__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#define fn_1_F0168__fzgx_obj_lbl_1_bss_7B188 (*(u32 (*)[2])&GHOST_BSS.unk_8)
#endif
#ifdef __MWERKS__
u32 fn_1_F0168__lbl_1_bss_7B190[2];
#else
#define fn_1_F0168__lbl_1_bss_7B190 (*(u32 (*)[2])&GHOST_BSS.unk_10)
#endif
#ifdef __MWERKS__
s32 fn_1_F0168__lbl_1_bss_7B198;
#else
#define fn_1_F0168__lbl_1_bss_7B198 (*(s32 *)&GHOST_BSS.unk_18)
#endif
#ifdef __MWERKS__
u32 fn_1_F0168__lbl_1_bss_7B19C[2];
#else
#define fn_1_F0168__lbl_1_bss_7B19C (*(uptr (*)[2])&GHOST_BSS.unk_1C)
#endif
#ifdef __MWERKS__
u32 fn_1_F0168__fzgx_obj_lbl_1_bss_7B1A4[2];
u32 fn_1_F0168__fzgx_obj_lbl_1_bss_7B1AC[1270];
#else
#define fn_1_F0168__fzgx_obj_lbl_1_bss_7B1A4 (*(u32 (*)[2])&GHOST_BSS.unk_24)
#define fn_1_F0168__fzgx_obj_lbl_1_bss_7B1AC (*(u32 (*)[1270])&GHOST_BSS.arr_2C)
#endif
#ifdef __MWERKS__
uptr fn_1_F0168__fzgx_obj_lbl_1_bss_7C584[127];
#else
#define fn_1_F0168__fzgx_obj_lbl_1_bss_7C584 (*(uptr (*)[127])&GHOST_BSS.unk_1404[0])
#endif
#ifdef __MWERKS__
uptr fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_1FC;
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_1FC (*(uptr *)&GHOST_BSS.unk_1600[0])
#endif
#ifdef __MWERKS__
uptr fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_200[4];
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_200 (*(uptr (*)[4])&GHOST_BSS.unk_1600[1])
#endif
#ifdef __MWERKS__
uptr fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_210;
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_210 (*(uptr *)&GHOST_BSS.unk_1614[0])
#endif
#ifdef __MWERKS__
uptr fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_214[4];
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_214 (*(uptr (*)[4])&GHOST_BSS.unk_1614[1])
#endif
#ifdef __MWERKS__
uptr fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_224;
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_224 (*(uptr *)&GHOST_BSS.unk_1628[0])
#endif
#ifdef __MWERKS__
uptr fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_228[4];
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_228 (*(uptr (*)[4])&GHOST_BSS.unk_1628[1])
#endif
#ifdef __MWERKS__
uptr fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_238;
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_238 (*(uptr *)&GHOST_BSS.unk_163C[0])
#endif
#ifdef __MWERKS__
uptr fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_23C[4];
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_23C (*(uptr (*)[4])&GHOST_BSS.unk_163C[1])
#endif
#ifdef __MWERKS__
uptr fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_24C;
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_24C (*(uptr *)&GHOST_BSS.unk_1650[0])
#endif
#ifdef __MWERKS__
uptr fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_250[4];
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_250 (*(uptr (*)[4])&GHOST_BSS.unk_1650[1])
#endif
#ifdef __MWERKS__
uptr fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_260;
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_260 (*(uptr *)&GHOST_BSS.unk_1664[0])
#endif
#ifdef __MWERKS__
uptr fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_264[4];
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_264 (*(uptr (*)[4])&GHOST_BSS.unk_1664[1])
#endif
#ifdef __MWERKS__
uptr fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_274;
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_274 (*(uptr *)&GHOST_BSS.unk_1678[0])
#endif
#ifdef __MWERKS__
u32 fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_278[19];
#else
#define fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_278 (*(uptr (*)[19])&GHOST_BSS.unk_1678[1])
#endif
#ifdef __MWERKS__
u32 fn_1_F0168__lbl_1_bss_7C848[2];
#else
#define fn_1_F0168__lbl_1_bss_7C848 (*(u32 (*)[2])&GHOST_BSS.unk_16C8)
#endif
#ifdef __MWERKS__
u32 fn_1_F0168__lbl_1_bss_7C850[3];
#else
#define fn_1_F0168__lbl_1_bss_7C850 (*(u32 (*)[3])&GHOST_BSS.unk_16D0)
#endif
#ifdef __MWERKS__
u32 fn_1_F0168__fzgx_obj_lbl_1_bss_7C85C[4];
#else
#define fn_1_F0168__fzgx_obj_lbl_1_bss_7C85C (*(u32 (*)[4])&GHOST_BSS.unk_16DC)
#endif
#ifdef __MWERKS__
uptr fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_10;
#else
#define fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_10 (*(uptr *)&GHOST_BSS.unk_16EC[0])
#endif
#ifdef __MWERKS__
uptr fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_14[4];
#else
#define fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_14 (*(uptr (*)[4])&GHOST_BSS.unk_16EC[1])
#endif
#ifdef __MWERKS__
uptr fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_24;
#else
#define fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_24 (*(uptr *)&GHOST_BSS.unk_1700[0])
#endif
#ifdef __MWERKS__
uptr fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_28[4];
#else
#define fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_28 (*(uptr (*)[4])&GHOST_BSS.unk_1700[1])
#endif
#ifdef __MWERKS__
uptr fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_38;
#else
#define fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_38 (*(uptr *)&GHOST_BSS.unk_1714[0])
#endif
#ifdef __MWERKS__
uptr fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_3C[4];
#else
#define fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_3C (*(uptr (*)[4])&GHOST_BSS.unk_1714[1])
#endif
#ifdef __MWERKS__
uptr fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_4C;
#else
#define fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_4C (*(uptr *)&GHOST_BSS.unk_1728[0])
#endif
#ifdef __MWERKS__
u32 fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_50[8];
u8 fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_70;
u8 fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_71;
u8 fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_72;
u8 fn_1_F0168__lbl_1_bss_7C8CE__fzgx_offset_1;
u32 fn_1_F0168__lbl_1_bss_7C8CE__fzgx_offset_2[17];
#else
#define fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_50 (*(uptr (*)[8])&GHOST_BSS.unk_1728[1])
#define fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_70 (*(u8 *)&GHOST_BSS.unk_174C)
#define fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_71 (*(u8 *)&GHOST_BSS.unk_174D)
#define fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_72 (*(u8 *)&GHOST_BSS.unk_174E)
#define fn_1_F0168__lbl_1_bss_7C8CE__fzgx_offset_1 (*(u8 *)&GHOST_BSS.pad_174F)
#define fn_1_F0168__lbl_1_bss_7C8CE__fzgx_offset_2 (*(uptr (*)[17])&GHOST_BSS.unk_1750)
#endif
#ifdef __MWERKS__
u32 fn_1_F0168__lbl_1_bss_7C914[11];
#else
#define fn_1_F0168__lbl_1_bss_7C914 (*(uptr (*)[11])&GHOST_BSS.unk_1794[0])
#endif
#ifdef __MWERKS__
u32 fn_1_F0168__lbl_1_bss_7C914__fzgx_offset_2C;
#else
#define fn_1_F0168__lbl_1_bss_7C914__fzgx_offset_2C (*(u32 *)&GHOST_BSS.unk_17C0)
#endif
#ifdef __MWERKS__
u32 fn_1_F0168__lbl_1_bss_7C914__fzgx_offset_30;
#else
#define fn_1_F0168__lbl_1_bss_7C914__fzgx_offset_30 (*(u32 *)&GHOST_BSS.unk_17C4)
#endif
#ifdef __MWERKS__
u32 fn_1_F0168__lbl_1_bss_7C948;
#else
#define fn_1_F0168__lbl_1_bss_7C948 (*(u32 *)&GHOST_BSS.unk_17C8)
#endif
#if defined(__MWERKS__) && VERSION == VERSION_JPN
/* GFZJ01 places the 0x30-byte run after lbl_1_bss_7C94C's first word at 0x1808 */
u32 fn_1_F0168__lbl_1_bss_7C94C;
u16 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_34;
u16 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_36;
u32 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_38[8];
u32 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_58;
u32 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_5C[4];
u16 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_4;
u16 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_6;
u32 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_8[2];
u32 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_10;
u32 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_14[4];
u8 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_24;
u8 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_25;
u16 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_26;
u32 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_28[3];
u8 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_6C;
u16 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_6E;
u32 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_70[39];
#else
#ifdef __MWERKS__
u32 fn_1_F0168__lbl_1_bss_7C94C;
#else
#define fn_1_F0168__lbl_1_bss_7C94C (*(u32 *)&GHOST_BSS.unk_17CC)
#endif
#ifdef __MWERKS__
u16 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_4;
u16 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_6;
u32 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_8[2];
u32 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_10;
u32 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_14[4];
u8 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_24;
u8 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_25;
u16 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_26;
u32 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_28[3];
u16 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_34;
u16 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_36;
u32 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_38[8];
u32 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_58;
u32 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_5C[4];
u8 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_6C;
u16 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_6E;
u32 fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_70[39];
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
#endif

#pragma section code_type ".fzgxpool"
static void fn_1_F0168_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_F0168__fzgx_obj_lbl_1_bss_7B180;
    s = *(u8 *)&fn_1_F0168__fzgx_obj_lbl_1_bss_7B188;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7B190;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7B198;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7B19C;
    s = *(u8 *)&fn_1_F0168__fzgx_obj_lbl_1_bss_7B1A4;
    s = *(u8 *)&fn_1_F0168__fzgx_obj_lbl_1_bss_7B1AC;
    s = *(u8 *)&fn_1_F0168__fzgx_obj_lbl_1_bss_7C584;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_1FC;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_200;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_210;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_214;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_224;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_228;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_238;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_23C;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_24C;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_250;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_260;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_264;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_274;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_278;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C848;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C850;
    s = *(u8 *)&fn_1_F0168__fzgx_obj_lbl_1_bss_7C85C;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_10;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_14;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_24;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_28;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_38;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_3C;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_4C;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_50;
    s = fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_70;
    s = fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_71;
    s = fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_72;
    s = fn_1_F0168__lbl_1_bss_7C8CE__fzgx_offset_1;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C8CE__fzgx_offset_2;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C914;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C914__fzgx_offset_2C;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C914__fzgx_offset_30;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C948;
#if VERSION == VERSION_JPN && defined(__MWERKS__)
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_34;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_36;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_38;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_58;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_5C;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_4;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_6;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_8;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_10;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_14;
    s = fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_24;
    s = fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_25;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_26;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_28;
    s = fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_6C;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_6E;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_70;
#else
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_4;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_6;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_8;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_10;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_14;
    s = fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_24;
    s = fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_25;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_26;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_28;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_34;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_36;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_38;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_58;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_5C;
    s = fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_6C;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_6E;
    s = *(u8 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_70;
#endif
}
#pragma section code_type ".text"

#if VERSION != VERSION_JPN
static struct { u32 w_0[18]; void *p_48[8]; u32 w_68[9]; void *p_8C[37]; u32 w_120[11]; void *p_14C[6]; u32 w_164[8]; void *p_184[6]; u32 w_19C[8]; void *p_1BC[6]; } fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358 = {  /* fzgx-allow: A1 retail data bytes and bindings */
    {0x4F564552, 0x54414B45, 0x0, 0x4A554D50, 0x0, 0x454E454D, 0x59484954, 0x0, 0x57414C4C, 0x48495400, 0x53494445, 0x42595349, 0x44450000, 0x53544152, 0x54000000, 0x474F414C, 0x0, 0x4C415000},
    {lbl_1_data_3E358__fzgx_offset_0, lbl_1_data_3E364__fzgx_offset_0, lbl_1_data_3E36C__fzgx_offset_0, lbl_1_data_3E378__fzgx_offset_0, lbl_1_data_3E380__fzgx_offset_0, lbl_1_data_3E38C__fzgx_offset_0, lbl_1_data_3E394__fzgx_offset_0, lbl_1_data_3E39C__fzgx_offset_0},
    {0x67686F73, 0x7430302E, 0x62696E00, 0x67686F73, 0x7430312E, 0x62696E00, 0x67686F73, 0x7430322E, 0x62696E00},
    {lbl_1_data_3E3C0__fzgx_offset_0, lbl_1_data_3E3CC__fzgx_offset_0, lbl_1_data_3E3D8__fzgx_offset_0, fn_1_ECDFC__fzgx_offset_0, fn_1_ECE04__fzgx_offset_0, fn_1_ECF88__fzgx_offset_0, fn_1_EE3F4__fzgx_offset_0, fn_1_EEB44__fzgx_offset_0, fn_1_EF5DC__fzgx_offset_0, fn_1_EF764__fzgx_offset_0, fn_1_EF85C__fzgx_offset_0, fn_1_EF920__fzgx_offset_0, fn_1_EF978__fzgx_offset_0, fn_1_EFA18__fzgx_offset_0, fn_1_EF0A4__fzgx_offset_0, fn_1_EF484__fzgx_offset_0, fn_1_EF4F4__fzgx_offset_0, fn_1_EFA88__fzgx_offset_0, fn_1_EFA4C__fzgx_offset_0, fn_1_F0164__fzgx_offset_0, fn_1_ECE00__fzgx_offset_0, fn_1_ECF68__fzgx_offset_0, fn_1_ED540__fzgx_offset_0, fn_1_EE530__fzgx_offset_0, fn_1_EF0A0__fzgx_offset_0, fn_1_EF5E0__fzgx_offset_0, fn_1_EF768__fzgx_offset_0, fn_1_EF860__fzgx_offset_0, fn_1_EF924__fzgx_offset_0, fn_1_EF97C__fzgx_offset_0, fn_1_EFA1C__fzgx_offset_0, fn_1_EF0A8__fzgx_offset_0, fn_1_EF488__fzgx_offset_0, fn_1_EF4F8__fzgx_offset_0, fn_1_EFA8C__fzgx_offset_0, ghost_reset__fzgx_offset_0, fn_1_F0168__fzgx_offset_0},
    {0x4F726967, 0x696E616C, 0x204D6163, 0x68696E65, 0x0, 0x0, 0x8349838A, 0x83578369, 0x838B837D, 0x83568393, 0x0},
    {lbl_1_data_3E478__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E490__fzgx_offset_0},
    {0x53746166, 0x66204768, 0x6F737400, 0x8358835E, 0x83628374, 0x8353815B, 0x83588367, 0x0},
    {lbl_1_data_3E4BC__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E4C8__fzgx_offset_0},
    {0x53454C45, 0x43542047, 0x484F5354, 0x0, 0x47484F53, 0x54205345, 0x4C454354, 0x0},
    {lbl_1_data_3E4F4__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E504__fzgx_offset_0}
};
#else
static u32 fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358[0x1D4 / 4 - 11] = { 1 };  /* GFZJ01: 0x2C fewer bytes */
#endif
#ifdef __MWERKS__
static u32 fn_1_F0168__fzgx_pool_data_lbl_1_data_3E52C[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0xFFFFFFFF
};
#else
FZGX_OWNER(lbl_1_data_3E52C);
/* the mode state the other handlers read */
#define fn_1_F0168__fzgx_pool_data_lbl_1_data_3E52C ((u32 *)lbl_1_data_3E52C__fzgx_owner)
#endif
static u32 fn_1_F0168__fzgx_pool_data_lbl_1_data_3E530[63] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0xFFFFFFFF, 0xFFFF0000, 0xFFFFFFFF, 0xC, 0x1D, 0xE, 0x17, 0x4,
    0x0, 0x16, 0x1D, 0xC, 0x17, 0x16, 0x0, 0x1D,
    0x1B, 0x4, 0xF, 0x4, 0x0, 0x1D, 0x11, 0x15,
    0xC, 0x14, 0x0, 0x27, 0x5, 0x1F, 0x4, 0x28,
    0x1F, 0x3B3C4, 0x382B3, 0x1382E7, 0x13B38B, 0x20F129, 0x0, 0x10714B,
    0x2192B1, 0x1230A9, 0x21A322, 0x11A225, 0x0, 0x22838D, 0x218381, 0x23B075,
    0x232128, 0x232328, 0x0, 0x23A28A, 0x209351, 0x206394, 0x23B04C, 0x20310C,
    0x0, 0x1062B2, 0x1260B2, 0x206345, 0x312110, 0x3322E4, 0x2E37D
};
#ifdef __MWERKS__
static u32 fn_1_F0168__fzgx_pool_data_lbl_1_data_3E62C[32] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x67686F73, 0x742E6300, 0x47686F73, 0x7443616C, 0x63000000, 0x47686F73, 0x74446973, 0x70000000,
    0x73746F72, 0x795F6768, 0x6F73742F, 0x25730000, 0x53746F72, 0x7947686F, 0x7374203A, 0x20257320,
    0x2025640A, 0x0, 0x2E2F7374, 0x6166665F, 0x67686F73, 0x742F6768, 0x6F737425, 0x642E6461,
    0x74000000, 0x70636172, 0x6F626A5B, 0x25645D0A, 0x0, 0x6361726F, 0x626A5B25, 0x645D0A00
};
#else
FZGX_OWNER(lbl_1_data_3E62C);
#define fn_1_F0168__fzgx_pool_data_lbl_1_data_3E62C ((u32 *)(lbl_1_data_3E62C__fzgx_owner + 0x0))
#endif
static u32 fn_1_F0168__fzgx_pool_data_lbl_1_data_3E6AC[4] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x73617665, 0x5F3F3F3F, 0x5B25645D, 0xA000000
};
#ifdef __MWERKS__
static u32 fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358_364[4] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x76656869, 0x636C655F, 0x70617274, 0x732F0000
};
#else
FZGX_OWNER(lbl_1_data_3E6AC);
#define fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358_364 ((u32 *)(lbl_1_data_3E6AC__fzgx_owner + 0x10))
#endif
#ifdef __MWERKS__
static u32 fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358_374[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x2E2E0000
};
#else
FZGX_OWNER(lbl_1_data_3E6AC);
#define fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358_374 ((u32 *)(lbl_1_data_3E6AC__fzgx_owner + 0x20))
#endif
#ifdef __MWERKS__
static u32 fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358_378[5] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x76656869, 0x636C652F, 0x25735F65, 0x2E617263, 0x2E6C7A00
};
#else
FZGX_OWNER(lbl_1_data_3E6AC);
#define fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358_378 ((u32 *)(lbl_1_data_3E6AC__fzgx_owner + 0x24))
#endif
#ifdef __MWERKS__
static u32 fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358_38C[8] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x76656869, 0x636C652F, 0x25735F70, 0x2E617263, 0x2E6C7A00, 0x76656869, 0x636C652F, 0x0
};
#else
FZGX_OWNER(lbl_1_data_3E6AC);
#define fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358_38C ((u32 *)(lbl_1_data_3E6AC__fzgx_owner + 0x38))
#endif
#pragma section code_type ".fzgxpool"
static void fzgx_data_layout_lbl_1_data_3E358(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: keeps the retail .data objects in retail order */
    s = *(u8 *)&fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358;
    s = *(u8 *)fn_1_F0168__fzgx_pool_data_lbl_1_data_3E52C;
    s = *(u8 *)fn_1_F0168__fzgx_pool_data_lbl_1_data_3E530;
    s = *(u8 *)fn_1_F0168__fzgx_pool_data_lbl_1_data_3E62C;
    s = *(u8 *)fn_1_F0168__fzgx_pool_data_lbl_1_data_3E6AC;
    s = *(u8 *)fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358_364;
    s = *(u8 *)fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358_374;
    s = *(u8 *)fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358_378;
    s = *(u8 *)fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358_38C;
}
#pragma section code_type ".text"

void fn_1_F0168(void)
{
    
    
    s32 *loaded = (s32 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_10;
    s16 *ids = (s16 *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_4;
    uptr *sizeA = &fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_210;
    uptr *sizeB;
    fn_1_F0168_GhostEntry *entry = (fn_1_F0168_GhostEntry *)&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_6C;
    u8 (*colors)[3] = (u8 (*)[3])&fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_24;
    void **outA = (void **)&fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_10;
    u32 *frames = &fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_58;
    void **bufA = (void **)&fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_1FC;
    void **outB = (void **)&fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_24;
    void **outC;
    uptr *sizeC;
    void **outD;
    uptr *sizeF;
    uptr *sizeE;
    uptr *sizeD;
    u16 *flags;
    u32 i;
    u8 count;
    GhostDisplayState state;
    char name[0x20];
    char text[0x30];
    u8 buf[3 * sizeof(CarPart)] __attribute__((aligned(32)));

    sizeB = &fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_224;
    outC = (void **)&fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_38;
    sizeC = &fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_238;
    outD = (void **)&fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_4C;
    sizeF = &fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_274;
    sizeE = &fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_260;
    sizeD = &fn_1_F0168__lbl_1_bss_7C584__fzgx_offset_24C;
    flags = &fn_1_F0168__lbl_1_bss_7C94C__fzgx_offset_34;

    for (i = 0; i < fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_72; i++) {
        if (*loaded == 0) {
            fn_1_80058((s8)*ids, (u8 *)entry);
            count = fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_72;
            entry->index = i;
            if (count <= 1) {
                entry->kind = 1;
            } else if (count <= 3) {
                entry->kind = 2;
            } else {
                entry->kind = 4;
            }
            fn_1_7F518(entry->id, name, 0);
            if (entry->kind == 2) {
                sprintf(text, ((char *)fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358_378), name);
            } else {
                sprintf(text, ((char *)fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358_38C), name);
            }
            fn_1_465D0(text, 1);
            entry++;
        } else {
            if (fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_72 <= 1) {
                state.flags = 1;
            } else if (fn_1_F0168__lbl_1_bss_7C85C__fzgx_offset_72 <= 3) {
                state.flags = 2;
            } else {
                state.flags = 4;
            }
            state.r = (*colors)[0];
            state.g = (*colors)[1];
            state.b = (*colors)[2];
            fn_80006E10(((char *)fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358_364));
            fn_1_14F46C(&state, buf);
            fn_80006E10(((char *)fn_1_F0168__fzgx_pool_data_lbl_1_data_3E358_374));
        }

        if (*outA != NULL) {
            fn_1_46B4(lbl_801A6410[0], (void *)*outA, ((char *)fn_1_F0168__fzgx_pool_data_lbl_1_data_3E62C), VERSION_SELECT(0x1039, 0x1039, 0x100E));
        }
        *outA = (void *)fn_1_4630(lbl_801A6410[0], *frames << 2, ((char *)fn_1_F0168__fzgx_pool_data_lbl_1_data_3E62C), VERSION_SELECT(0x103a, 0x103a, 0x100F));
        fn_1_F4F08(*frames, (f32 *)*bufA, (f32 *)*sizeA, (f32 *)*outA);

        if (*outB != NULL) {
            fn_1_46B4(lbl_801A6410[0], (void *)*outB, ((char *)fn_1_F0168__fzgx_pool_data_lbl_1_data_3E62C), VERSION_SELECT(0x103d, 0x103d, 0x1012));
        }
        *outB = (void *)fn_1_4630(lbl_801A6410[0], *frames << 2, ((char *)fn_1_F0168__fzgx_pool_data_lbl_1_data_3E62C), VERSION_SELECT(0x103e, 0x103e, 0x1013));
        fn_1_F4F08(*frames, (f32 *)*bufA, (f32 *)*sizeB, (f32 *)*outB);

        if (*outC != NULL) {
            fn_1_46B4(lbl_801A6410[0], (void *)*outC, ((char *)fn_1_F0168__fzgx_pool_data_lbl_1_data_3E62C), VERSION_SELECT(0x1041, 0x1041, 0x1016));
        }
        *outC = (void *)fn_1_4630(lbl_801A6410[0], *frames << 2, ((char *)fn_1_F0168__fzgx_pool_data_lbl_1_data_3E62C), VERSION_SELECT(0x1042, 0x1042, 0x1017));
        fn_1_F4F08(*frames, (f32 *)*bufA, (f32 *)*sizeC, (f32 *)*outC);

        if (*outD != NULL) {
            fn_1_46B4(lbl_801A6410[0], (void *)*outD, ((char *)fn_1_F0168__fzgx_pool_data_lbl_1_data_3E62C), VERSION_SELECT(0x1047, 0x1047, 0x101C));
        }
        *outD = (void *)fn_1_4630(lbl_801A6410[0], *frames << 4, ((char *)fn_1_F0168__fzgx_pool_data_lbl_1_data_3E62C), VERSION_SELECT(0x1048, 0x1048, 0x101D));
        fn_1_F1300(*frames, (GhostVec4 *)*outD, (const u8 *)*sizeD, (const s16 *)*sizeE, (const u8 *)*sizeF);

        *flags = 0;
        loaded++;
        ids++;
        sizeA++;
        colors++;
        outA++;
        frames++;
        bufA++;
        outB++;
        sizeB++;
        outC++;
        sizeC++;
        outD++;
        sizeF++;
        sizeE++;
        sizeD++;
        flags++;
    }
    fn_1_F0168__lbl_1_bss_7C914__fzgx_offset_2C = 0;
    *(s32 *)(((char *)fn_1_F0168__fzgx_pool_data_lbl_1_data_3E52C)) = -1;
}
/* fzgx:end fn_1_F0168 */

/* fzgx:begin fn_1_F0508 */
/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; the fzgx_pool_gap_ objects span the retail objects in between, which this function does not touch */
#ifdef __MWERKS__
u32 fn_1_F0508__fzgx_obj_lbl_1_bss_7B180[2];
#else
#define fn_1_F0508__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#endif
u8 fn_1_F0508__fzgx_pool_gap_7B188[0x13FC];
#ifdef __MWERKS__
u32 fn_1_F0508__fzgx_obj_lbl_1_bss_7C584[127];
#else
#define fn_1_F0508__fzgx_obj_lbl_1_bss_7C584 (*(uptr (*)[127])&GHOST_BSS.unk_1404[0])
#endif
#ifdef __MWERKS__
f32 *fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_1FC[5];
#else
#define fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_1FC (*(f32 * (*)[5])&GHOST_BSS.unk_1600[0])
#endif
#ifdef __MWERKS__
f32 *fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_210[5];
#else
#define fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_210 (*(f32 * (*)[5])&GHOST_BSS.unk_1614[0])
#endif
#ifdef __MWERKS__
f32 *fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_224[5];
#else
#define fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_224 (*(f32 * (*)[5])&GHOST_BSS.unk_1628[0])
#endif
#ifdef __MWERKS__
f32 *fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_238[5];
#else
#define fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_238 (*(f32 * (*)[5])&GHOST_BSS.unk_163C[0])
#endif
#ifdef __MWERKS__
u8 *fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_24C[5];
#else
#define fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_24C (*(u8 * (*)[5])&GHOST_BSS.unk_1650[0])
#endif
#ifdef __MWERKS__
s16 *fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_260[5];
#else
#define fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_260 (*(s16 * (*)[5])&GHOST_BSS.unk_1664[0])
#endif
#ifdef __MWERKS__
u8 *fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_274[5];
#else
#define fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_274 (*(u8 * (*)[5])&GHOST_BSS.unk_1678[0])
#endif
#ifdef __MWERKS__
u8 *fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_288[5];
#else
#define fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_288 (*(u8 * (*)[5])&GHOST_BSS.unk_168C[0])
#endif
#ifdef __MWERKS__
u16 *fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_29C[5];
#else
#define fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_29C (*(u16 * (*)[5])&GHOST_BSS.unk_16A0[0])
#endif
#ifdef __MWERKS__
GhostHeader *fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_2B0[5];
#else
#define fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_2B0 (*(GhostHeader * (*)[5])&GHOST_BSS.unk_16B4)
#endif
u32 fn_1_F0508__fzgx_pool_gap_7C848[0x21];
u8 fn_1_F0508__fzgx_pool_gap_7C8CC;
u8 fn_1_F0508__fzgx_pool_gap_7C8CD;
#ifdef __MWERKS__
u8 fn_1_F0508__fzgx_obj_lbl_1_bss_7C8CE;
#else
#define fn_1_F0508__fzgx_obj_lbl_1_bss_7C8CE (*(u8 *)&GHOST_BSS.unk_174E)
#endif
u8 fn_1_F0508__fzgx_pool_gap_7C8CF;
#ifdef __MWERKS__
u8 *fn_1_F0508__lbl_1_bss_7C8CE__fzgx_offset_2;
#else
#define fn_1_F0508__lbl_1_bss_7C8CE__fzgx_offset_2 (*(u8 **)&GHOST_BSS.unk_1750)
#endif
u32 fn_1_F0508__fzgx_pool_gap_7C8D4[0x1E];
#if defined(__MWERKS__) && VERSION == VERSION_JPN
/* GFZJ01 places the 0x30-byte run after lbl_1_bss_7C94C's first word at 0x1808 */
u32 fn_1_F0508__fzgx_obj_lbl_1_bss_7C94C;
u32 fn_1_F0508__fzgx_pool_gap_jp_head[3];
u32 fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_40[5];
u32 fn_1_F0508__fzgx_pool_gap_7C9A0;
u32 fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_58[5];
u16 fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_4[5];
u16 fn_1_F0508__fzgx_pool_gap_7C95A;
u32 fn_1_F0508__fzgx_pool_gap_7C95C[9];
#else
#ifdef __MWERKS__
u32 fn_1_F0508__fzgx_obj_lbl_1_bss_7C94C;
u16 fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_4[5];
#else
#define fn_1_F0508__fzgx_obj_lbl_1_bss_7C94C (*(u32 *)&GHOST_BSS.unk_17CC)
#define fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_4 (*(u16 (*)[5])&GHOST_BSS.unk_17D0)
#endif
u16 fn_1_F0508__fzgx_pool_gap_7C95A;
u32 fn_1_F0508__fzgx_pool_gap_7C95C[0xC];
#ifdef __MWERKS__
u32 fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_40[5];
#else
#define fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_40 (*(u32 (*)[5])&GHOST_BSS.arr_180C)
#endif
u32 fn_1_F0508__fzgx_pool_gap_7C9A0;
#ifdef __MWERKS__
u32 fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_58[5];
#else
#define fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_58 (*(u32 (*)[5])&GHOST_BSS.unk_1824)
#endif
#endif

#pragma section code_type ".fzgxpool"
static void fn_1_F0508_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_F0508__fzgx_obj_lbl_1_bss_7B180;
    s = *(u8 *)&fn_1_F0508__fzgx_pool_gap_7B188;
    s = *(u8 *)&fn_1_F0508__fzgx_obj_lbl_1_bss_7C584;
    s = *(u8 *)&fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_1FC;
    s = *(u8 *)&fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_210;
    s = *(u8 *)&fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_224;
    s = *(u8 *)&fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_238;
    s = *(u8 *)&fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_24C;
    s = *(u8 *)&fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_260;
    s = *(u8 *)&fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_274;
    s = *(u8 *)&fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_288;
    s = *(u8 *)&fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_29C;
    s = *(u8 *)&fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_2B0;
    s = *(u8 *)&fn_1_F0508__fzgx_pool_gap_7C848;
    s = *(u8 *)&fn_1_F0508__fzgx_pool_gap_7C8CC;
    s = *(u8 *)&fn_1_F0508__fzgx_pool_gap_7C8CD;
    s = fn_1_F0508__fzgx_obj_lbl_1_bss_7C8CE;
    s = *(u8 *)&fn_1_F0508__fzgx_pool_gap_7C8CF;
    s = *(u8 *)&fn_1_F0508__lbl_1_bss_7C8CE__fzgx_offset_2;
    s = *(u8 *)&fn_1_F0508__fzgx_pool_gap_7C8D4;
#if VERSION == VERSION_JPN && defined(__MWERKS__)
    s = *(u8 *)&fn_1_F0508__fzgx_obj_lbl_1_bss_7C94C;
    s = *(u8 *)&fn_1_F0508__fzgx_pool_gap_jp_head;
    s = *(u8 *)&fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_40;
    s = *(u8 *)&fn_1_F0508__fzgx_pool_gap_7C9A0;
    s = *(u8 *)&fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_58;
    s = *(u8 *)&fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_4;
    s = *(u8 *)&fn_1_F0508__fzgx_pool_gap_7C95A;
    s = *(u8 *)&fn_1_F0508__fzgx_pool_gap_7C95C;
#else
    s = *(u8 *)&fn_1_F0508__fzgx_obj_lbl_1_bss_7C94C;
    s = *(u8 *)&fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_4;
    s = *(u8 *)&fn_1_F0508__fzgx_pool_gap_7C95A;
    s = *(u8 *)&fn_1_F0508__fzgx_pool_gap_7C95C;
    s = *(u8 *)&fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_40;
    s = *(u8 *)&fn_1_F0508__fzgx_pool_gap_7C9A0;
    s = *(u8 *)&fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_58;
#endif
}
#pragma section code_type ".text"

#ifndef __MWERKS__
/* staff_ghost/ and story_ghost/ files are big-endian: the header halfwords (+0x18 count, +0x26 time; the
   header is shared with the in-memory ghosts, which are host order) and the 1000 records are put in host
   order once, after the copy */
static void fn_1_F0508_host_order(GhostHeader *hdr, GhostRec *rec) {
    u32 i;

    hdr->unk_18 = FZGX_BE16_FIELD(hdr->unk_18);
    hdr->unk_26 = FZGX_BE16_FIELD(hdr->unk_26);
    for (i = 0; i < 0x3E80 / sizeof(GhostRec); i++, rec++) {
        rec->unk_4 = FZGX_BE16S_FIELD(rec->unk_4);
        rec->unk_6 = FZGX_BE16_FIELD(rec->unk_6);
        rec->unk_8[0] = FZGX_BE32_FIELD(rec->unk_8[0]);
        rec->unk_8[1] = FZGX_BE32_FIELD(rec->unk_8[1]);
    }
}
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

void fn_1_F0508(void) {
    u32 idx;
    u8 *src;
    GhostRec *buf;
    GhostHeader *hdr;
    u32 i;
    u32 last;
    f32 t;
    char msg[0x100];
    char msg2[0x100];

    idx = (lbl_1_bss_960 == 9) ? 0 : fn_1_F0508__fzgx_obj_lbl_1_bss_7C8CE - 1;
    src = fn_1_F0508__lbl_1_bss_7C8CE__fzgx_offset_2;
    fn_80008BA8(fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_2B0[idx], src, 0x28);
    buf = ((void *)fn_1_4630((*((s32 *)&lbl_801A6410)), 0x3E80, (((char *)&lbl_1_data_3E62C)), VERSION_SELECT(0x106E, 0x106E, 0x1043)));
    fn_80008BA8(buf, src + 0x28, 0x3E80);
#ifndef __MWERKS__
    fn_1_F0508_host_order(fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_2B0[idx], buf);
#endif
    fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_4[idx] =fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_2B0[idx]->unk_0;

    if (fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_1FC[idx] != NULL) {
        fn_1_46B4( lbl_801A6410[0], (void *)(fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_1FC[idx]), (((char *)&lbl_1_data_3E62C)), VERSION_SELECT(0x1078, 0x1078, 0x104D));
        fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_1FC[idx] = NULL;
    }
    if (fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_210[idx] != NULL) {
        fn_1_46B4( lbl_801A6410[0], (void *)(fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_210[idx]), (((char *)&lbl_1_data_3E62C)), VERSION_SELECT(0x1079, 0x1079, 0x104E));
        fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_210[idx] = NULL;
    }
    if (fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_224[idx] != NULL) {
        fn_1_46B4( lbl_801A6410[0], (void *)(fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_224[idx]), (((char *)&lbl_1_data_3E62C)), VERSION_SELECT(0x107A, 0x107A, 0x104F));
        fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_224[idx] = NULL;
    }
    if (fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_238[idx] != NULL) {
        fn_1_46B4( lbl_801A6410[0], (void *)(fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_238[idx]), (((char *)&lbl_1_data_3E62C)), VERSION_SELECT(0x107B, 0x107B, 0x1050));
        fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_238[idx] = NULL;
    }
    if (fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_24C[idx] != NULL) {
        fn_1_46B4( lbl_801A6410[0], (void *)(fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_24C[idx]), (((char *)&lbl_1_data_3E62C)), VERSION_SELECT(0x107C, 0x107C, 0x1051));
        fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_24C[idx] = NULL;
    }
    if (fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_260[idx] != NULL) {
        fn_1_46B4( lbl_801A6410[0], (void *)(fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_260[idx]), (((char *)&lbl_1_data_3E62C)), VERSION_SELECT(0x107D, 0x107D, 0x1052));
        fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_260[idx] = NULL;
    }
    if (fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_274[idx] != NULL) {
        fn_1_46B4( lbl_801A6410[0], (void *)(fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_274[idx]), (((char *)&lbl_1_data_3E62C)), VERSION_SELECT(0x107E, 0x107E, 0x1053));
        fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_274[idx] = NULL;
    }
    if (fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_288[idx] != NULL) {
        fn_1_46B4( lbl_801A6410[0], (void *)(fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_288[idx]), (((char *)&lbl_1_data_3E62C)), VERSION_SELECT(0x107F, 0x107F, 0x1054));
        fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_288[idx] = NULL;
    }
    if (fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_29C[idx] != NULL) {
        fn_1_46B4( lbl_801A6410[0], (void *)(fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_29C[idx]), (((char *)&lbl_1_data_3E62C)), VERSION_SELECT(0x1080, 0x1080, 0x1055));
        fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_29C[idx] = NULL;
    }

    sprintf(msg, (((char *)&lbl_1_data_3E6AC)), idx);
    fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_58[idx] = fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_2B0[idx]->unk_18;
#ifndef __MWERKS__
    /* a header with no key (damaged file): `count - 1` below wraps and the loops run 2^32 steps, on retail as well; one key is the least they can read (M-163 class, not seen on a console) */
    if (fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_58[idx] == 0) {
        fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_58[idx] = 1;
    }
#endif
    fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_210[idx] = ((void *)fn_1_4630((*((s32 *)&lbl_801A6410)), fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_58[idx] * 4, (((char *)&lbl_1_data_3E62C)), VERSION_SELECT(0x108A, 0x108A, 0x105F)));
    fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_224[idx] = ((void *)fn_1_4630((*((s32 *)&lbl_801A6410)), fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_58[idx] * 4, (((char *)&lbl_1_data_3E62C)), VERSION_SELECT(0x108B, 0x108B, 0x1060)));
    fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_238[idx] = ((void *)fn_1_4630((*((s32 *)&lbl_801A6410)), fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_58[idx] * 4, (((char *)&lbl_1_data_3E62C)), VERSION_SELECT(0x108C, 0x108C, 0x1061)));
    fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_1FC[idx] = ((void *)fn_1_4630((*((s32 *)&lbl_801A6410)), fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_58[idx] * 4, (((char *)&lbl_1_data_3E62C)), VERSION_SELECT(0x108D, 0x108D, 0x1062)));
    fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_24C[idx] = ((void *)fn_1_4630((*((s32 *)&lbl_801A6410)), fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_58[idx], (((char *)&lbl_1_data_3E62C)), VERSION_SELECT(0x108E, 0x108E, 0x1063)));
    fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_260[idx] = ((void *)fn_1_4630((*((s32 *)&lbl_801A6410)), fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_58[idx] * 2, (((char *)&lbl_1_data_3E62C)), VERSION_SELECT(0x108F, 0x108F, 0x1064)));
    fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_274[idx] = ((void *)fn_1_4630((*((s32 *)&lbl_801A6410)), fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_58[idx], (((char *)&lbl_1_data_3E62C)), VERSION_SELECT(0x1090, 0x1090, 0x1065)));
    fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_288[idx] = ((void *)fn_1_4630((*((s32 *)&lbl_801A6410)), fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_58[idx], (((char *)&lbl_1_data_3E62C)), VERSION_SELECT(0x1091, 0x1091, 0x1066)));
    fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_29C[idx] = ((void *)fn_1_4630((*((s32 *)&lbl_801A6410)), fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_58[idx] * 2, (((char *)&lbl_1_data_3E62C)), VERSION_SELECT(0x1092, 0x1092, 0x1067)));
    sprintf(msg2, (((char *)&lbl_1_data_3E6AC)), idx);

    t = 0.0f;
    for (i = 0; i < fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_58[idx] - 1; i++) {
        fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_1FC[idx][i] = t;
        fn_1_F0508_store_record(idx, i, &buf[i]);
        t += buf[i + 1].unk_0;
    }

    last = fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_58[idx] - 1;
    fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_1FC[idx][last] = t;
    fn_1_F0508_store_record(idx, last, &buf[last]);

    hdr = fn_1_F0508__lbl_1_bss_7C584__fzgx_offset_2B0[idx];
    fn_1_F0508__lbl_1_bss_7C94C__fzgx_offset_40[idx] = hdr->unk_25 * 1000 + hdr->unk_24 * 60000 + hdr->unk_26;
    fn_1_46B4( lbl_801A6410[0], (void *)(buf), (((char *)&lbl_1_data_3E62C)), VERSION_SELECT(0x10D7, 0x10D7, 0x10AC));
    fn_1_46B4( lbl_801A6410[0], (void *)(fn_1_F0508__lbl_1_bss_7C8CE__fzgx_offset_2), (((char *)&lbl_1_data_3E62C)), VERSION_SELECT(0x10D8, 0x10D8, 0x10AD));
}
/* fzgx:end fn_1_F0508 */

/* fzgx:begin fn_1_F0B5C */

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_F0B5C__fzgx_obj_lbl_1_bss_7B180[2];
u32 fn_1_F0B5C__fzgx_obj_lbl_1_bss_7B188[2];
#else
#define fn_1_F0B5C__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#define fn_1_F0B5C__fzgx_obj_lbl_1_bss_7B188 (*(u32 (*)[2])&GHOST_BSS.unk_8)
#endif
#ifdef __MWERKS__
u32 fn_1_F0B5C__lbl_1_bss_7B190[2];
#else
#define fn_1_F0B5C__lbl_1_bss_7B190 (*(u32 (*)[2])&GHOST_BSS.unk_10)
#endif
#ifdef __MWERKS__
s32 fn_1_F0B5C__lbl_1_bss_7B198;
#else
#define fn_1_F0B5C__lbl_1_bss_7B198 (*(s32 *)&GHOST_BSS.unk_18)
#endif
#ifdef __MWERKS__
u32 fn_1_F0B5C__lbl_1_bss_7B19C[2];
#else
#define fn_1_F0B5C__lbl_1_bss_7B19C (*(uptr (*)[2])&GHOST_BSS.unk_1C)
#endif
#ifdef __MWERKS__
u32 fn_1_F0B5C__fzgx_obj_lbl_1_bss_7B1A4[2];
u32 fn_1_F0B5C__fzgx_obj_lbl_1_bss_7B1AC[1270];
u32 fn_1_F0B5C__fzgx_obj_lbl_1_bss_7C584[127];
#else
#define fn_1_F0B5C__fzgx_obj_lbl_1_bss_7B1A4 (*(u32 (*)[2])&GHOST_BSS.unk_24)
#define fn_1_F0B5C__fzgx_obj_lbl_1_bss_7B1AC (*(u32 (*)[1270])&GHOST_BSS.arr_2C)
#define fn_1_F0B5C__fzgx_obj_lbl_1_bss_7C584 (*(uptr (*)[127])&GHOST_BSS.unk_1404[0])
#endif
#ifdef __MWERKS__
f32 *fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_1FC[5];
#else
#define fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_1FC (*(f32 * (*)[5])&GHOST_BSS.unk_1600[0])
#endif
#ifdef __MWERKS__
f32 *fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_210[5];
#else
#define fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_210 (*(f32 * (*)[5])&GHOST_BSS.unk_1614[0])
#endif
#ifdef __MWERKS__
f32 *fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_224[5];
#else
#define fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_224 (*(f32 * (*)[5])&GHOST_BSS.unk_1628[0])
#endif
#ifdef __MWERKS__
f32 *fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_238[5];
#else
#define fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_238 (*(f32 * (*)[5])&GHOST_BSS.unk_163C[0])
#endif
#ifdef __MWERKS__
u32 fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_24C[30];
#else
#define fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_24C (*(uptr (*)[30])&GHOST_BSS.unk_1650[0])
#endif
#ifdef __MWERKS__
u32 fn_1_F0B5C__lbl_1_bss_7C848[2];
#else
#define fn_1_F0B5C__lbl_1_bss_7C848 (*(u32 (*)[2])&GHOST_BSS.unk_16C8)
#endif
#ifdef __MWERKS__
u32 fn_1_F0B5C__lbl_1_bss_7C850[3];
#else
#define fn_1_F0B5C__lbl_1_bss_7C850 (*(u32 (*)[3])&GHOST_BSS.unk_16D0)
#endif
#ifdef __MWERKS__
u32 fn_1_F0B5C__fzgx_obj_lbl_1_bss_7C85C[4];
#else
#define fn_1_F0B5C__fzgx_obj_lbl_1_bss_7C85C (*(u32 (*)[4])&GHOST_BSS.unk_16DC)
#endif
#ifdef __MWERKS__
f32 *fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_10[5];
#else
#define fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_10 (*(f32 * (*)[5])&GHOST_BSS.unk_16EC[0])
#endif
#ifdef __MWERKS__
f32 *fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_24[5];
#else
#define fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_24 (*(f32 * (*)[5])&GHOST_BSS.unk_1700[0])
#endif
#ifdef __MWERKS__
f32 *fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_38[5];
#else
#define fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_38 (*(f32 * (*)[5])&GHOST_BSS.unk_1714[0])
#endif
#ifdef __MWERKS__
u32 fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_4C[9];
u8 fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_70;
u8 fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_71;
u8 fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_72;
u32 fn_1_F0B5C__lbl_1_bss_7C8CE__fzgx_offset_2[2];
u8 fn_1_F0B5C__lbl_1_bss_7C8CE__fzgx_offset_A;
u8 fn_1_F0B5C__lbl_1_bss_7C8CE__fzgx_offset_B;
u16 fn_1_F0B5C__lbl_1_bss_7C8CE__fzgx_offset_C;
u32 fn_1_F0B5C__lbl_1_bss_7C8CE__fzgx_offset_E[14];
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
u32 fn_1_F0B5C__lbl_1_bss_7C914[13];
#else
#define fn_1_F0B5C__lbl_1_bss_7C914 (*(uptr (*)[13])&GHOST_BSS.unk_1794[0])
#endif
#ifdef __MWERKS__
u32 fn_1_F0B5C__lbl_1_bss_7C948;
#else
#define fn_1_F0B5C__lbl_1_bss_7C948 (*(u32 *)&GHOST_BSS.unk_17C8)
#endif
#ifdef __MWERKS__
u32 fn_1_F0B5C__lbl_1_bss_7C94C[VERSION_SELECT(13, 13, 1)];
#else
#define fn_1_F0B5C__lbl_1_bss_7C94C (*(u32 (*)[13])&GHOST_BSS.unk_17CC)
#endif
#ifdef __MWERKS__
u16 fn_1_F0B5C__lbl_1_bss_7C94C__fzgx_offset_34[18];
s32 fn_1_F0B5C__lbl_1_bss_7C94C__fzgx_offset_58[5];
u32 fn_1_F0B5C__lbl_1_bss_7C94C__fzgx_offset_6C[40];
#else
#define fn_1_F0B5C__lbl_1_bss_7C94C__fzgx_offset_34 (*(u16 (*)[18])&GHOST_BSS.unk_1800)
#define fn_1_F0B5C__lbl_1_bss_7C94C__fzgx_offset_58 (*(s32 (*)[5])&GHOST_BSS.unk_1824)
#define fn_1_F0B5C__lbl_1_bss_7C94C__fzgx_offset_6C (*(u32 (*)[40])&GHOST_BSS.unk_1838)
#endif

#pragma section code_type ".fzgxpool"
static void fn_1_F0B5C_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_F0B5C__fzgx_obj_lbl_1_bss_7B180;
    s = *(u8 *)&fn_1_F0B5C__fzgx_obj_lbl_1_bss_7B188;
    s = *(u8 *)&fn_1_F0B5C__lbl_1_bss_7B190;
    s = *(u8 *)&fn_1_F0B5C__lbl_1_bss_7B198;
    s = *(u8 *)&fn_1_F0B5C__lbl_1_bss_7B19C;
    s = *(u8 *)&fn_1_F0B5C__fzgx_obj_lbl_1_bss_7B1A4;
    s = *(u8 *)&fn_1_F0B5C__fzgx_obj_lbl_1_bss_7B1AC;
    s = *(u8 *)&fn_1_F0B5C__fzgx_obj_lbl_1_bss_7C584;
    s = *(u8 *)&fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_1FC;
    s = *(u8 *)&fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_210;
    s = *(u8 *)&fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_224;
    s = *(u8 *)&fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_238;
    s = *(u8 *)&fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_24C;
    s = *(u8 *)&fn_1_F0B5C__lbl_1_bss_7C848;
    s = *(u8 *)&fn_1_F0B5C__lbl_1_bss_7C850;
    s = *(u8 *)&fn_1_F0B5C__fzgx_obj_lbl_1_bss_7C85C;
    s = *(u8 *)&fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_10;
    s = *(u8 *)&fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_24;
    s = *(u8 *)&fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_38;
    s = *(u8 *)&fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_4C;
    s = fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_70;
    s = fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_71;
    s = *(u8 *)&fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_72;
    s = *(u8 *)&fn_1_F0B5C__lbl_1_bss_7C8CE__fzgx_offset_2;
    s = fn_1_F0B5C__lbl_1_bss_7C8CE__fzgx_offset_A;
    s = fn_1_F0B5C__lbl_1_bss_7C8CE__fzgx_offset_B;
    s = *(u8 *)&fn_1_F0B5C__lbl_1_bss_7C8CE__fzgx_offset_C;
    s = *(u8 *)&fn_1_F0B5C__lbl_1_bss_7C8CE__fzgx_offset_E;
    s = *(u8 *)&fn_1_F0B5C__lbl_1_bss_7C914;
    s = *(u8 *)&fn_1_F0B5C__lbl_1_bss_7C948;
    s = *(u8 *)&fn_1_F0B5C__lbl_1_bss_7C94C;
    s = *(u8 *)&fn_1_F0B5C__lbl_1_bss_7C94C__fzgx_offset_34;
    s = *(u8 *)&fn_1_F0B5C__lbl_1_bss_7C94C__fzgx_offset_58;
    s = *(u8 *)&fn_1_F0B5C__lbl_1_bss_7C94C__fzgx_offset_6C;
}
#pragma section code_type ".text"

#pragma opt_propagation off
s32 fn_1_F0B5C(s32 i, V3 *out) {
    u16 *frames;
    s32 *counts;
    V3 def = lbl_1_rodata_6D28;
    frames = fn_1_F0B5C__lbl_1_bss_7C94C__fzgx_offset_34;
    out->x = fn_1_F4E3C((counts = fn_1_F0B5C__lbl_1_bss_7C94C__fzgx_offset_58)[i], fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_1FC[i], fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_210[i], fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_10[i], frames[i]);
    out->y = fn_1_F4E3C(counts[i], fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_1FC[i], fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_224[i], fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_24[i], frames[i]);
    out->z = fn_1_F4E3C(counts[i], fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_1FC[i], fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_238[i], fn_1_F0B5C__lbl_1_bss_7C85C__fzgx_offset_38[i], frames[i]);
    if (frames[i] >= fn_1_F0B5C__lbl_1_bss_7C584__fzgx_offset_1FC[i][counts[i] - 1]) {
        *out = def;
        return 0;
    }
    (*(V3 (*)[14])&fn_1_F0B5C__lbl_1_bss_7C8CE__fzgx_offset_A)[i] = *out;
    return 1;
}
#pragma opt_propagation reset
/* fzgx:end fn_1_F0B5C */

/* fzgx:begin fn_1_F0D10 */
/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; the fzgx_pool_gap_ objects span the retail objects in between, which this function does not touch */
#ifdef __MWERKS__
u32 fn_1_F0D10__fzgx_obj_lbl_1_bss_7B180[2];
#else
#define fn_1_F0D10__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#endif
u8 fn_1_F0D10__fzgx_pool_gap_7B188[0x13FC];
#ifdef __MWERKS__
u32 fn_1_F0D10__fzgx_obj_lbl_1_bss_7C584[127];
#else
#define fn_1_F0D10__fzgx_obj_lbl_1_bss_7C584 (*(uptr (*)[127])&GHOST_BSS.unk_1404[0])
#endif
#ifdef __MWERKS__
f32 *fn_1_F0D10__lbl_1_bss_7C584__fzgx_offset_1FC[5];
#else
#define fn_1_F0D10__lbl_1_bss_7C584__fzgx_offset_1FC (*(f32 * (*)[5])&GHOST_BSS.unk_1600[0])
#endif
u8 fn_1_F0D10__fzgx_pool_gap_7C794[0xC8];
#ifdef __MWERKS__
u32 fn_1_F0D10__fzgx_obj_lbl_1_bss_7C85C[19];
#else
#define fn_1_F0D10__fzgx_obj_lbl_1_bss_7C85C (*(u32 (*)[19])&GHOST_BSS.unk_16DC)
#endif
#ifdef __MWERKS__
void *fn_1_F0D10__lbl_1_bss_7C85C__fzgx_offset_4C[5];
#else
#define fn_1_F0D10__lbl_1_bss_7C85C__fzgx_offset_4C (*(void * (*)[5])&GHOST_BSS.unk_1728[0])
#endif
u8 fn_1_F0D10__fzgx_pool_gap_7C8BC[0x90];
#ifdef __MWERKS__
u32 fn_1_F0D10__fzgx_obj_lbl_1_bss_7C94C[VERSION_SELECT(13, 13, 1)];
u16 fn_1_F0D10__lbl_1_bss_7C94C__fzgx_offset_34[18];
s32 fn_1_F0D10__lbl_1_bss_7C94C__fzgx_offset_58[5];
#else
#define fn_1_F0D10__fzgx_obj_lbl_1_bss_7C94C (*(u32 (*)[13])&GHOST_BSS.unk_17CC)
#define fn_1_F0D10__lbl_1_bss_7C94C__fzgx_offset_34 (*(u16 (*)[18])&GHOST_BSS.unk_1800)
#define fn_1_F0D10__lbl_1_bss_7C94C__fzgx_offset_58 (*(s32 (*)[5])&GHOST_BSS.unk_1824)
#endif

#pragma section code_type ".fzgxpool"
static void fn_1_F0D10_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_F0D10__fzgx_obj_lbl_1_bss_7B180;
    s = *(u8 *)&fn_1_F0D10__fzgx_pool_gap_7B188;
    s = *(u8 *)&fn_1_F0D10__fzgx_obj_lbl_1_bss_7C584;
    s = *(u8 *)&fn_1_F0D10__lbl_1_bss_7C584__fzgx_offset_1FC;
    s = *(u8 *)&fn_1_F0D10__fzgx_pool_gap_7C794;
    s = *(u8 *)&fn_1_F0D10__fzgx_obj_lbl_1_bss_7C85C;
    s = *(u8 *)&fn_1_F0D10__lbl_1_bss_7C85C__fzgx_offset_4C;
    s = *(u8 *)&fn_1_F0D10__fzgx_pool_gap_7C8BC;
    s = *(u8 *)&fn_1_F0D10__fzgx_obj_lbl_1_bss_7C94C;
    s = *(u8 *)&fn_1_F0D10__lbl_1_bss_7C94C__fzgx_offset_34;
    s = *(u8 *)&fn_1_F0D10__lbl_1_bss_7C94C__fzgx_offset_58;
}
#pragma section code_type ".text"

s32 fn_1_F0D10(s32 i, void *mtx) {
    Quat q;

    fn_1_F5458((void *)((GhostQuat *)(Quat *)(&q)), (u32)(fn_1_F0D10__lbl_1_bss_7C94C__fzgx_offset_58[i]), fn_1_F0D10__lbl_1_bss_7C94C__fzgx_offset_34[i], (f32 *)((uptr)(f32 *)(fn_1_F0D10__lbl_1_bss_7C584__fzgx_offset_1FC[i])), (void *)((uptr)(void *)(fn_1_F0D10__lbl_1_bss_7C85C__fzgx_offset_4C[i])));
    if (fn_1_F0D10__lbl_1_bss_7C94C__fzgx_offset_34[i] >=
        fn_1_F0D10__lbl_1_bss_7C584__fzgx_offset_1FC[i][fn_1_F0D10__lbl_1_bss_7C94C__fzgx_offset_58[i] - 1]) {
        fn_80008BEC(mtx, 0, 0x30);
        return 0;
    }
    mathutil_mtxA_from_quat(&q);
    lbl_8006DB74(mtx);
    return 1;
}
/* fzgx:end fn_1_F0D10 */

/* fzgx:begin fn_1_F0E00 noprologue */
#include "dolphin/types.h"
#include "version.h"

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
} GhostKey;

/* File-scope objects in retail order. */
#ifdef __MWERKS__
u8 fn_1_F0E00__lbl_1_bss_7B180[0x8];
#else
#define fn_1_F0E00__lbl_1_bss_7B180 (*(u8 (*)[0x8])&GHOST_BSS.unk_0)
#endif
u8 fn_1_F0E00__fzgx_pool_lbl_1_bss_7B188[0x24];
#ifdef __MWERKS__
u8 fn_1_F0E00__lbl_1_bss_7B1AC[0x13D8];
#else
#define fn_1_F0E00__lbl_1_bss_7B1AC (*(u8 (*)[0x13D8])&GHOST_BSS.arr_2C)
#endif
#ifdef __MWERKS__
void *fn_1_F0E00__lbl_1_bss_7C584[127];
#else
#define fn_1_F0E00__lbl_1_bss_7C584 (*(void * (*)[127])&GHOST_BSS.unk_1404[0])
#endif
#ifdef __MWERKS__
f32 *fn_1_F0E00__lbl_1_bss_7C584__fzgx_offset_1FC[5];
#else
#define fn_1_F0E00__lbl_1_bss_7C584__fzgx_offset_1FC (*(f32 * (*)[5])&GHOST_BSS.unk_1600[0])
#endif
#ifdef __MWERKS__
u8 fn_1_F0E00__lbl_1_bss_7C584__fzgx_offset_210[0x78];
#else
#include "fzgx_interior.h"
#define fn_1_F0E00__lbl_1_bss_7C584__fzgx_offset_210 (*(u8 (*)[120])&GHOST_BSS.unk_1614[0])
#endif
#ifdef __MWERKS__
s8 *fn_1_F0E00__lbl_1_bss_7C584__fzgx_offset_288[5];
#else
#define fn_1_F0E00__lbl_1_bss_7C584__fzgx_offset_288 (*(s8 * (*)[5])&GHOST_BSS.unk_168C[0])
#endif
#ifdef __MWERKS__
u16 *fn_1_F0E00__lbl_1_bss_7C584__fzgx_offset_29C[5];
#else
#define fn_1_F0E00__lbl_1_bss_7C584__fzgx_offset_29C (*(u16 * (*)[5])&GHOST_BSS.unk_16A0[0])
#endif
u8 fn_1_F0E00__fzgx_pool_lbl_1_bss_7C584__fzgx_offset_2B0[0x30];
#ifdef __MWERKS__
GhostKey *fn_1_F0E00__lbl_1_bss_7C85C__fzgx_offset_8;
#else
#define fn_1_F0E00__lbl_1_bss_7C85C__fzgx_offset_8 (*(GhostKey * *)&GHOST_BSS.unk_16E4)
#endif
u8 fn_1_F0E00__fzgx_pool_lbl_1_bss_7C85C__fzgx_offset_C[VERSION_SELECT(0x118, 0x118, 0xE8)];
#ifdef __MWERKS__
u16 fn_1_F0E00__lbl_1_bss_7C94C__fzgx_offset_34[16];
u32 fn_1_F0E00__lbl_1_bss_7C94C__fzgx_offset_54;
u32 fn_1_F0E00__lbl_1_bss_7C94C__fzgx_offset_58[5];
#else
#include "fzgx_interior.h"
#define fn_1_F0E00__lbl_1_bss_7C94C__fzgx_offset_34 (*(u16 (*)[16])&GHOST_BSS.unk_1800)
#define fn_1_F0E00__lbl_1_bss_7C94C__fzgx_offset_54 (*(u32 *)&GHOST_BSS.unk_1820)
#define fn_1_F0E00__lbl_1_bss_7C94C__fzgx_offset_58 (*(u32 (*)[5])&GHOST_BSS.unk_1824)
#endif
u8 fn_1_F0E00__fzgx_pool_lbl_1_bss_7C94C__fzgx_offset_6C[VERSION_SELECT(0x2060, 0x2060, 0x2090)];
#ifdef __MWERKS__
u32 fn_1_F0E00__lbl_1_bss_7EA00__fzgx_offset_18;
f32 fn_1_F0E00__lbl_1_bss_7EA00__fzgx_offset_1C;
f32 fn_1_F0E00__lbl_1_bss_7EA00__fzgx_offset_20;
s8 fn_1_F0E00__lbl_1_bss_7EA00__fzgx_offset_24;
#else
#include "fzgx_interior.h"
#define fn_1_F0E00__lbl_1_bss_7EA00__fzgx_offset_18 (*(uptr *)&GHOST_BSS.unk_3898)
#define fn_1_F0E00__lbl_1_bss_7EA00__fzgx_offset_1C (*(f32 *)&GHOST_BSS.unk_389C)
#define fn_1_F0E00__lbl_1_bss_7EA00__fzgx_offset_20 (*(f32 *)&GHOST_BSS.unk_38A0)
#define fn_1_F0E00__lbl_1_bss_7EA00__fzgx_offset_24 (*(s8 *)&GHOST_BSS.unk_38A4)
#endif

#pragma section code_type ".fzgxpool"
static void fn_1_F0E00_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_F0E00__lbl_1_bss_7B180;
    s = *(u8 *)&fn_1_F0E00__fzgx_pool_lbl_1_bss_7B188;
    s = *(u8 *)&fn_1_F0E00__lbl_1_bss_7B1AC;
    s = *(u8 *)&fn_1_F0E00__lbl_1_bss_7C584;
    s = *(u8 *)&fn_1_F0E00__lbl_1_bss_7C584__fzgx_offset_1FC;
    s = *(u8 *)&fn_1_F0E00__lbl_1_bss_7C584__fzgx_offset_210;
    s = *(u8 *)&fn_1_F0E00__lbl_1_bss_7C584__fzgx_offset_288;
    s = *(u8 *)&fn_1_F0E00__lbl_1_bss_7C584__fzgx_offset_29C;
    s = *(u8 *)&fn_1_F0E00__fzgx_pool_lbl_1_bss_7C584__fzgx_offset_2B0;
    s = *(u8 *)&fn_1_F0E00__lbl_1_bss_7C85C__fzgx_offset_8;
    s = *(u8 *)&fn_1_F0E00__fzgx_pool_lbl_1_bss_7C85C__fzgx_offset_C;
    s = *(u8 *)&fn_1_F0E00__lbl_1_bss_7C94C__fzgx_offset_34;
    s = *(u8 *)&fn_1_F0E00__lbl_1_bss_7C94C__fzgx_offset_54;
    s = *(u8 *)&fn_1_F0E00__lbl_1_bss_7C94C__fzgx_offset_58;
    s = *(u8 *)&fn_1_F0E00__fzgx_pool_lbl_1_bss_7C94C__fzgx_offset_6C;
    s = *(u8 *)&fn_1_F0E00__lbl_1_bss_7EA00__fzgx_offset_18;
    s = *(u8 *)&fn_1_F0E00__lbl_1_bss_7EA00__fzgx_offset_1C;
    s = *(u8 *)&fn_1_F0E00__lbl_1_bss_7EA00__fzgx_offset_20;
    s = fn_1_F0E00__lbl_1_bss_7EA00__fzgx_offset_24;
}
#pragma section code_type ".text"



s32 fn_1_F0E00(s32 idx, s32 *out) {
    u32 cur;
    u32 target;
    s32 i;
    f32 *tbl;
    u16 v;

    if (fn_1_F0E00__lbl_1_bss_7EA00__fzgx_offset_18 == 0) {
        *out = 0;
        return 0;
    }
    v = fn_1_F0E00__lbl_1_bss_7C94C__fzgx_offset_34[idx];
#define tbl fn_1_F0E00__lbl_1_bss_7C584__fzgx_offset_1FC[idx]
    if (v >= tbl[fn_1_F0E00__lbl_1_bss_7C94C__fzgx_offset_58[idx] - 1]) {
        cur = fn_1_3F114() * 0xFFFF;
    } else {
        f32 t0;
        u32 a;
        u32 b;
        u32 lo;
        u32 hi;
        u16 *vals;
        s8 *hiw;
        f32 r;

        for (i = 0; v > tbl[i]; i++) {
        }
        a = v;
        i--;
        vals = fn_1_F0E00__lbl_1_bss_7C584__fzgx_offset_29C[idx];
        t0 = tbl[i];
        lo = vals[i];
        hi = vals[i + 1];
        a = a - t0;
        hiw = fn_1_F0E00__lbl_1_bss_7C584__fzgx_offset_288[idx];
        lo += hiw[i] * 0xFFFF;
        hi += hiw[i + 1] * 0xFFFF;
        b = tbl[i + 1] - t0;
        r = (f32)a / b;
        cur = (f32)(lo * (lbl_1_rodata_6BD0 - r)) + (f32)(hi * r);
    }
    target = lbl_1_rodata_6CB8 * (fn_1_F0E00__lbl_1_bss_7EA00__fzgx_offset_20 + fn_1_F0E00__lbl_1_bss_7EA00__fzgx_offset_24);
    if (target > cur) {
        GhostKey *keys = fn_1_F0E00__lbl_1_bss_7C85C__fzgx_offset_8;
        u32 n = fn_1_F0E00__lbl_1_bss_7C94C__fzgx_offset_54;
        f32 sum = lbl_1_rodata_6B60;
        f32 key;
        s32 lo;

        do {
            n--;
            key = keys[n].h6;
            key += (keys[n].b1 * 0xFFFF);
            sum += keys[n].b0;
        } while (cur < key);
        lo = keys[n].h6 + keys[n].b1 * 0xFFFF;
        sum -= (f32)(cur - lo) /
               (u32)(keys[n + 1].h6 + keys[n + 1].b1 * 0xFFFF - lo);
        *out = lbl_1_rodata_6D34 * -sum / lbl_1_rodata_6D10;
    } else {
        s8 *h;
        u16 *p;
        s8 *hiw = fn_1_F0E00__lbl_1_bss_7C584__fzgx_offset_288[idx];
        u16 *vals = fn_1_F0E00__lbl_1_bss_7C584__fzgx_offset_29C[idx];
        s32 j;
        s32 lo;
        u32 a;
        u32 b;
        f32 key;
        f32 r;
        f32 *t;

        h = hiw;
        p = vals;
        j = 0;
        do {
            key = (*p + *h * 0xFFFF);
            h++;
            p++;
            j++;
        } while (target > key);
        j -= 2;
        a = target;
        lo = vals[j] + hiw[j] * 0xFFFF;
        a -= lo;
        b = vals[j + 1] + hiw[j + 1] * 0xFFFF - lo;
        r = (f32)a / b;
        t = fn_1_F0E00__lbl_1_bss_7C584__fzgx_offset_1FC[idx];
        r = t[j] + (f32)(r * (t[j + 1] - t[j]));
        r = fn_1_F0E00__lbl_1_bss_7C94C__fzgx_offset_34[idx] - r;
        *out = lbl_1_rodata_6D34 * r / lbl_1_rodata_6D10;
    }
    return 1;
}
#undef tbl
/* fzgx:end fn_1_F0E00 */

/* fzgx:begin fn_1_F1300 */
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
                const s16 *values, const u8 *zbytes) {
    f32 fzgx_live_;
    f32 *fzgx_value;
    f32 fzgx_live;
    u32 k;
    const u8 * bytes_b_local = zbytes;
    const s16 * values_local = values;
    s16 sample;
    GhostVec4 *current;
    GhostVec4 *next;
    u32 i;

    current = records;
    next = records + 1;
    i = 0;
    while (i < count) {
        lbl_8006D758();
        sample = (s8)*bytes_b_local << 8;
        mathutil_mtxA_rotate_z(sample);
        mathutil_mtxA_rotate_y(*values_local);
        sample = (s8)xbytes[i] << 8;
        mathutil_mtxA_rotate_x(sample);
        fn_8006E5FC((f32 *)records);
        values_local++;
        i++;
        bytes_b_local++;
        records++;
    }

    for (k = 0; k < count - 1; k++) {
        f32 a;
        f32 b;
        f32 c;
        f32 d;
        f32 dot;

        a = current->x * next->x;
        b = current->y * next->y;
        fzgx_live_ = next->z;
        c = current->z * fzgx_live_;
        fzgx_live = current->w;
        d = fzgx_live * next->w;
        dot = a + b + c + d;
        if (dot < lbl_1_rodata_6B60) {
            fzgx_value = &next->x;
            *fzgx_value = -next->x;
            next->y = -next->y;
            next->z = -next->z;
            next->w = -next->w;
        }
        current++;
        next++;
    }
}
/* fzgx:end fn_1_F1300 */

/* fzgx:begin fn_1_F143C */
#pragma opt_common_subs off
void fn_1_F143C(fn_1_F143C_FnObject *obj, s32 index, const f32 *a, const f32 *b, void *arg5) {
    u32 *entry;
    f32 dz;
    f32 dy;
    f32 dx;
    f32 d2;
    f32 t;

    obj->field_4 = -2;
    entry = (u32 *)lbl_1_bss_7C914[index];
    if (entry != 0) {
        obj->field_6 = *((s8 *)entry + 0x328);
    }

    obj->field_7c = *(const fn_1_F143C_Vec3 *)a;
    obj->field_0 = 0x400;
    lbl_8006DD14(arg5, obj->_pad_ec);
    obj->field_475 = 0;

    dx = a[0];
    dx = dx - b[0];
    dy = a[1];
    dy = dy - b[1];
    dz = a[2];
    dz = dz - b[2];
    d2 = dx * dx;
    d2 = FZGX_ADD_MUL(d2, dy, dy);
    d2 = FZGX_ADD_MUL(d2, dz, dz);

    if (d2 < lbl_1_rodata_6D38) {
        t = lbl_8006D0B4(d2 / lbl_1_rodata_6D38);
        t = lbl_8006D0B4(t);
        obj->field_224 = lbl_1_rodata_6D3C * t;
        obj->field_200 = lbl_1_rodata_6D40 * t;
    } else {
        obj->field_224 = lbl_1_rodata_6D3C;
        obj->field_200 = lbl_1_rodata_6D40;
    }

    lbl_8006D7DC((void *)a);
    lbl_8006DFC4(arg5);
    lbl_8006DB74(obj->field_14c);
}
#pragma opt_common_subs reset
/* fzgx:end fn_1_F143C */

/* fzgx:begin fn_1_F1588 */
u32 fn_1_F1588(void) {
    u32 value = lbl_1_bss_7EA38[0];

    if (value == 0) {
        return 0;
    }

    if (value < lbl_1_rodata_6D10) {
        return value % 6 == 0;
    }

    if (value < lbl_1_rodata_6D44) {
        return value % 10 == 0;
    }

    return (value & 0xf) == 0;
}
/* fzgx:end fn_1_F1588 */

/* fzgx:begin fn_1_F1650 */
#pragma opt_common_subs off
f32 fn_1_F1650(const u32 *value) {
    s32 i;
    u32 bits = value[0];
    s32 sign = ((bits >> 20) & 1);
    u32 exponent = (bits >> 15) & 0x1f;
    f32 place;
    f32 fraction;

    if ((bits >> 15) & 0x10) {
        exponent = ~(exponent - 16);
        exponent = exponent * -1;
    } else {
        exponent = exponent - 15;
    }

    {
    f32 fraction = lbl_1_rodata_6BD0;
    f32 place = lbl_1_rodata_6BBC;
    u32 mantissa = bits & 0x7fff;

    for (i = 0; i < 15; i++) {
        if (mantissa & (1 << (14 - i))) {
            fraction += place;
        }
        place *= lbl_1_rodata_6BBC;
    }

    fraction *= fn_80088598(lbl_1_rodata_6D48, (s32)exponent);

    if (sign != 0) {
        fraction *= lbl_1_rodata_6D50;
    }

    return fraction;
    }
}
#pragma opt_common_subs reset
/* fzgx:end fn_1_F1650 */

/* fzgx:begin fn_1_F17B4 */
s32 fn_1_F17B4(const void *value) {
    u32 bits;
    s32 exponent;
    s32 sign;
    s32 fraction;
    f64 converted;
    s32 magnitude;
    s32 result;

    fn_80008BA8(&bits, (void *)value, 4);

    exponent = ((bits >> 23) & 0xff) - 0x7f;
    sign = bits >> 31;
    fraction = bits & 0x7fffff;

    if (exponent >= 0) {
        exponent = (exponent << 27) >> 27;
        exponent += 0xf;
    } else {
        converted = (f32)exponent;
        converted = __fabs(converted);
        magnitude = converted;
        magnitude = (magnitude << 27) >> 27;
        exponent = ~magnitude + 0x10;
        exponent = (exponent << 27) >> 27;
    }

    result = sign << 20;
    result += exponent << 15;
    result += fraction >> 8;
    return result;
}
/* fzgx:end fn_1_F17B4 */

/* fzgx:begin ghost_pack_bits */
void ghost_pack_bits(u32 *out, const u32 *x, const u32 *y, const u32 *z) {
    out[0] = 0;
    out[1] = 0;
    out[0] += x[0] << 10;
    out[0] += y[0] >> 11;
    out[1] += y[0] << 21;
    out[1] += z[0];
}
/* fzgx:end ghost_pack_bits */

/* fzgx:begin fn_1_F18C0 */
void fn_1_F18C0(const u32 *in, u32 *x, u32 *y, u32 *z) {
    x[0] = (in[0] >> 10) & 0x1fffff;
    y[0] = 0;
    y[0] += (in[0] & 0x3ff) << 11;
    y[0] += in[1] >> 21;
    z[0] = in[1] & 0x1fffff;
}
/* fzgx:end fn_1_F18C0 */

/* fzgx:begin fn_1_F190C */
void fn_1_F190C(s32 unused) {
    fn_80008BEC(&lbl_1_bss_7B1AC, 0, 0x13d8);
    fn_80008BEC(&lbl_1_bss_7C584, 0, GHOST_SIZE(unk_1404));
}
/* fzgx:end fn_1_F190C */

/* fzgx:begin fn_1_F1950 */
// Set the transfer completion flag for the asynchronous callback.
void fn_1_F1950(void) {
    lbl_1_bss_7ECFC.unk_0 = 1;
}
/* fzgx:end fn_1_F1950 */

/* fzgx:begin fn_1_F1960 */
void fn_1_F1960(u32 arg0, void *arg1, u32 arg2) {
    u32 result;
    ARQRequest temp;
    // The completion flag is updated asynchronously by the callback.
    volatile u32 *flag;

    result = ARQGetChunkSize();
    ARQSetChunkSize(arg2);
    lbl_1_bss_7ECFC.unk_0 = 0;
    while (ARGetDMAStatus() != 0) {
    }
    DCFlushRange(arg1, arg2);
    ARQPostRequest(&temp, 1, 0, 1, (uptr)arg1, arg0, arg2, (ARQCallback)fn_1_F1950);
    flag = &lbl_1_bss_7ECFC.unk_0;
    while ((s32)*flag == 0) {
    }
    ARQSetChunkSize(result);
}
/* fzgx:end fn_1_F1960 */

/* fzgx:begin fn_1_F1A24 */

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

void fn_1_F1A24(void) {
    uptr *entry;
    u32 size;
    u8 *bss;
    u8 *buffer;
    u8 *data;
    u32 i;

    data = (((u8 *)&lbl_1_data_3E358));
    bss = (u8 *)&lbl_1_bss_7B180;
    entry = (uptr *)(((GHOST_OFS(unk_16B4)) + bss));
    size = 0xf24000;
    i = 0;
    while (i < bss[GHOST_OFS(unk_1754)]) {
        if (((0) != (*entry))) {
            fn_1_46B4((*((u32 *)&lbl_801A6410)), (void *)*entry, GHOST_DATA((const char *)(u8 *)(data + VERSION_SELECT(0x2d4, 0x2d4, 0x2a8)), (const char *)lbl_1_data_3E62C), VERSION_SELECT(0x12a7, 0x12a7, 0x127c));
        }
        *entry = (uptr)fn_1_4630((*((u32 *)&lbl_801A6410)), 0x3ec0, GHOST_DATA((const char *)(data + VERSION_SELECT(0x2d4, 0x2d4, 0x2a8)), (const char *)lbl_1_data_3E62C), VERSION_SELECT(0x12a9, 0x12a9, 0x127e));
        fn_1_F1A24_read(bss, (void *)*entry, size, 0x3ec0);
        buffer = (u8 *)(*entry);
        OSReport(GHOST_DATA((const char *)(data + VERSION_SELECT(0x4a0, 0x4a0, 0x484)), (const char *)lbl_1_data_3E73C + 0xBC), *buffer);
        OSReport(GHOST_DATA((const char *)(data + VERSION_SELECT(0x4b0, 0x4b0, 0x494)), (const char *)lbl_1_data_3E73C + 0xCC), buffer + 8);
        OSReport(GHOST_DATA((const char *)(data + VERSION_SELECT(0x4bc, 0x4bc, 0x4a0)), (const char *)lbl_1_data_3E73C + 0xD8), *(u16 *)(buffer + 0x18));
        entry++;
        size += 0x3ec0;
        i++;
    }
}
/* fzgx:end fn_1_F1A24 */

/* fzgx:begin fn_1_F1B78 */
#ifdef __MWERKS__
extern u32 lbl_1_bss_7C848[2];
#else
#define lbl_1_bss_7C848 (*(u32 (*)[2])&GHOST_BSS.unk_16C8)
#endif

void fn_1_F1B78(u32 value) {
    lbl_1_bss_7C848[0] = value;
}
/* fzgx:end fn_1_F1B78 */

/* fzgx:begin fn_1_F1B84 */
u8 fn_1_F1B84(void) {
    return lbl_1_bss_7C85C__fzgx_offset_71;
}
/* fzgx:end fn_1_F1B84 */

/* fzgx:begin fn_1_F1B94 */


u32 fn_1_F1B94(void) {
f32 a;
u8 b;
u8 *base = (u8 *)&lbl_1_bss_7B180;
u8 *rec;
u32 result;
u8 *cur;
u32 t0;
u32 t1;
if (lbl_1_bss_960 == 9) {
if (*(s32 *)(base + GHOST_OFS(unk_16C8)) >= 0) {
rec = fn_1_3F0D8(0, &a, &b);
cur = *(u8 **)(base + GHOST_OFS(unk_16B4));
result = 1;
t0 = rec[LAYOUT_OFFSETOF(CarProgress, unk_1D8.min)] * 60000 + rec[LAYOUT_OFFSETOF(CarProgress, unk_1D8.sec)] * 1000 + *(u16 *)(rec + LAYOUT_OFFSETOF(CarProgress, unk_1D8.ms));
t1 = cur[0x24] * 60000 + cur[0x25] * 1000 + *(u16 *)(cur + 0x26);
if (t0 >= t1) {
result = 3;
}
return result;
}
return 0;
}
return *(base + GHOST_OFS(unk_174C));
}
/* fzgx:end fn_1_F1B94 */

/* fzgx:begin fn_1_F1C54 */
#pragma opt_propagation off
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_F1C54__fzgx_obj_lbl_1_bss_7B180[2];
u32 fn_1_F1C54__fzgx_obj_lbl_1_bss_7B188[2];
#else
#define fn_1_F1C54__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#define fn_1_F1C54__fzgx_obj_lbl_1_bss_7B188 (*(u32 (*)[2])&GHOST_BSS.unk_8)
#endif
#ifdef __MWERKS__
u32 fn_1_F1C54__lbl_1_bss_7B190[2];
#else
#define fn_1_F1C54__lbl_1_bss_7B190 (*(u32 (*)[2])&GHOST_BSS.unk_10)
#endif
#ifdef __MWERKS__
s32 fn_1_F1C54__lbl_1_bss_7B198;
#else
#define fn_1_F1C54__lbl_1_bss_7B198 (*(s32 *)&GHOST_BSS.unk_18)
#endif
#ifdef __MWERKS__
u32 fn_1_F1C54__lbl_1_bss_7B19C__fzgx_offset_0;
#else
#define fn_1_F1C54__lbl_1_bss_7B19C__fzgx_offset_0 (*(uptr *)&GHOST_BSS.unk_1C)
#endif
#ifdef __MWERKS__
s32 fn_1_F1C54__lbl_1_bss_7B19C__fzgx_offset_4;
#else
#define fn_1_F1C54__lbl_1_bss_7B19C__fzgx_offset_4 (*(s32 *)&GHOST_BSS.unk_20)
#endif
#ifdef __MWERKS__
u32 fn_1_F1C54__fzgx_obj_lbl_1_bss_7B1A4[2];
u32 fn_1_F1C54__fzgx_obj_lbl_1_bss_7B1AC[1270];
u32 fn_1_F1C54__fzgx_obj_lbl_1_bss_7C584[177];
u32 fn_1_F1C54__lbl_1_bss_7C848__fzgx_offset_0;
u8 fn_1_F1C54__lbl_1_bss_7C848__fzgx_offset_4;
u8 fn_1_F1C54__lbl_1_bss_7C848__fzgx_offset_5;
u16 fn_1_F1C54__lbl_1_bss_7C848__fzgx_offset_6;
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
u32 fn_1_F1C54__lbl_1_bss_7C850[3];
#else
#define fn_1_F1C54__lbl_1_bss_7C850 (*(u32 (*)[3])&GHOST_BSS.unk_16D0)
#endif
#ifdef __MWERKS__
u32 fn_1_F1C54__fzgx_obj_lbl_1_bss_7C85C[28];
u8 fn_1_F1C54__lbl_1_bss_7C85C__fzgx_offset_70;
u8 fn_1_F1C54__lbl_1_bss_7C85C__fzgx_offset_71;
u8 fn_1_F1C54__lbl_1_bss_7C85C__fzgx_offset_72;
u8 fn_1_F1C54__lbl_1_bss_7C8CE__fzgx_offset_1;
u32 fn_1_F1C54__lbl_1_bss_7C8CE__fzgx_offset_2[17];
#else
#define fn_1_F1C54__fzgx_obj_lbl_1_bss_7C85C (*(u32 (*)[28])&GHOST_BSS.unk_16DC)
#define fn_1_F1C54__lbl_1_bss_7C85C__fzgx_offset_70 (*(u8 *)&GHOST_BSS.unk_174C)
#define fn_1_F1C54__lbl_1_bss_7C85C__fzgx_offset_71 (*(u8 *)&GHOST_BSS.unk_174D)
#define fn_1_F1C54__lbl_1_bss_7C85C__fzgx_offset_72 (*(u8 *)&GHOST_BSS.unk_174E)
#define fn_1_F1C54__lbl_1_bss_7C8CE__fzgx_offset_1 (*(u8 *)&GHOST_BSS.pad_174F)
#define fn_1_F1C54__lbl_1_bss_7C8CE__fzgx_offset_2 (*(uptr (*)[17])&GHOST_BSS.unk_1750)
#endif
#ifdef __MWERKS__
u32 fn_1_F1C54__lbl_1_bss_7C914[13];
#else
#define fn_1_F1C54__lbl_1_bss_7C914 (*(uptr (*)[13])&GHOST_BSS.unk_1794[0])
#endif
#ifdef __MWERKS__
u32 fn_1_F1C54__lbl_1_bss_7C948;
#else
#define fn_1_F1C54__lbl_1_bss_7C948 (*(u32 *)&GHOST_BSS.unk_17C8)
#endif
#ifdef __MWERKS__
u32 fn_1_F1C54__lbl_1_bss_7C94C[67];
#else
#define fn_1_F1C54__lbl_1_bss_7C94C (*(u32 (*)[67])&GHOST_BSS.unk_17CC)
#endif
#ifdef __MWERKS__
u32 fn_1_F1C54__lbl_1_bss_7CA58[2020];
#else
#define fn_1_F1C54__lbl_1_bss_7CA58 (*(u32 (*)[2020])&GHOST_BSS.arr_18D8)
#endif
#ifdef __MWERKS__
u32 fn_1_F1C54__fzgx_obj_lbl_1_bss_7E9E8[6];
#else
#define fn_1_F1C54__fzgx_obj_lbl_1_bss_7E9E8 (*(u32 (*)[6])&GHOST_BSS.arr_3868)
#endif
#ifdef __MWERKS__
u32 fn_1_F1C54__lbl_1_bss_7EA00[14];
#else
#define fn_1_F1C54__lbl_1_bss_7EA00 (*(u32 (*)[14])&GHOST_BSS.unk_3880)
#endif
#ifdef __MWERKS__
u32 fn_1_F1C54__lbl_1_bss_7EA38[159];
#else
#define fn_1_F1C54__lbl_1_bss_7EA38 (*(u32 (*)[159])&GHOST_BSS.unk_38B8)
#endif
#ifdef __MWERKS__
u32 fn_1_F1C54__fzgx_obj_lbl_1_bss_7ECB4[18];
u32 fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_0;
u8 fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_4[1][0x11];
u8 fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_15;
u16 fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_16;
u32 fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_18[17];
#else
#define fn_1_F1C54__fzgx_obj_lbl_1_bss_7ECB4 (*(u32 (*)[18])&GHOST_BSS.unk_3B34)
#define fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_0 (*(u32 *)&GHOST_BSS.unk_3B7C)
#define fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_4 (*(u8 (*)[1][17])&GHOST_BSS.arr_3B80)
#define fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_15 (*(u8 *)((u8 *)&GHOST_BSS.arr_3B80 + 0x11))
#define fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_16 (*(u16 *)((u8 *)&GHOST_BSS.arr_3B80 + 0x12))
#define fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_18 (*(u32 (*)[17])((u8 *)&GHOST_BSS.arr_3B80 + 0x14))
#endif

#pragma section code_type ".fzgxpool"
static void fn_1_F1C54_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_F1C54__fzgx_obj_lbl_1_bss_7B180;
    s = *(u8 *)&fn_1_F1C54__fzgx_obj_lbl_1_bss_7B188;
    s = *(u8 *)&fn_1_F1C54__lbl_1_bss_7B190;
    s = *(u8 *)&fn_1_F1C54__lbl_1_bss_7B198;
    s = *(u8 *)&fn_1_F1C54__lbl_1_bss_7B19C__fzgx_offset_0;
    s = *(u8 *)&fn_1_F1C54__lbl_1_bss_7B19C__fzgx_offset_4;
    s = *(u8 *)&fn_1_F1C54__fzgx_obj_lbl_1_bss_7B1A4;
    s = *(u8 *)&fn_1_F1C54__fzgx_obj_lbl_1_bss_7B1AC;
    s = *(u8 *)&fn_1_F1C54__fzgx_obj_lbl_1_bss_7C584;
    s = *(u8 *)&fn_1_F1C54__lbl_1_bss_7C848__fzgx_offset_0;
    s = fn_1_F1C54__lbl_1_bss_7C848__fzgx_offset_4;
    s = fn_1_F1C54__lbl_1_bss_7C848__fzgx_offset_5;
    s = *(u8 *)&fn_1_F1C54__lbl_1_bss_7C848__fzgx_offset_6;
    s = *(u8 *)&fn_1_F1C54__lbl_1_bss_7C850;
    s = *(u8 *)&fn_1_F1C54__fzgx_obj_lbl_1_bss_7C85C;
    s = fn_1_F1C54__lbl_1_bss_7C85C__fzgx_offset_70;
    s = fn_1_F1C54__lbl_1_bss_7C85C__fzgx_offset_71;
    s = fn_1_F1C54__lbl_1_bss_7C85C__fzgx_offset_72;
    s = fn_1_F1C54__lbl_1_bss_7C8CE__fzgx_offset_1;
    s = *(u8 *)&fn_1_F1C54__lbl_1_bss_7C8CE__fzgx_offset_2;
    s = *(u8 *)&fn_1_F1C54__lbl_1_bss_7C914;
    s = *(u8 *)&fn_1_F1C54__lbl_1_bss_7C948;
    s = *(u8 *)&fn_1_F1C54__lbl_1_bss_7C94C;
    s = *(u8 *)&fn_1_F1C54__lbl_1_bss_7CA58;
    s = *(u8 *)&fn_1_F1C54__fzgx_obj_lbl_1_bss_7E9E8;
    s = *(u8 *)&fn_1_F1C54__lbl_1_bss_7EA00;
    s = *(u8 *)&fn_1_F1C54__lbl_1_bss_7EA38;
    s = *(u8 *)&fn_1_F1C54__fzgx_obj_lbl_1_bss_7ECB4;
    s = *(u8 *)&fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_0;
    s = *(u8 *)&fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_4;
    s = fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_15;
    s = *(u8 *)&fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_16;
    s = *(u8 *)&fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_18;
}
#pragma section code_type ".text"

#pragma section code_type ".fzgxpool"
static void fn_1_F1C54_fzgx_string_layout(void) {
    /* fzgx-allow: S2 layout primer: MWCC emits string literals in first-use order; the section is dropped at integration */
    OSReport("STAFF");
    OSReport("G%d");
}
#pragma section code_type ".text"

u8 *fn_1_F1C54(s32 index) {
    
    u8 v = fn_1_F1C54__lbl_1_bss_7C848__fzgx_offset_4;
    const char *lab_t1;
    if (v != 0xff) {
        if ((index == fn_1_F1C54__lbl_1_bss_7C85C__fzgx_offset_72 - 1 && fn_1_F1C54__lbl_1_bss_7B19C__fzgx_offset_4 == 0) ||
            (index == fn_1_F1C54__lbl_1_bss_7C85C__fzgx_offset_72 - 2 && fn_1_F1C54__lbl_1_bss_7B19C__fzgx_offset_4 != 0)) {
            lab_t1 = (const char *)"STAFF";
            sprintf((char *)fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_4[index], lab_t1);
            goto done; /* Keep the verified branch to done. */
        }
    }
    if (v != 0xff && index == fn_1_F1C54__lbl_1_bss_7C85C__fzgx_offset_72 - 1 && fn_1_F1C54__lbl_1_bss_7B19C__fzgx_offset_4 != 0) {
        lab_t1 = (const char *)"G%d";
        sprintf((char *)fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_4[index], lab_t1, index);
    } else {
        lab_t1 = (const char *)"G%d";
        sprintf((char *)fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_4[index], lab_t1, index + 1);
    }
done:
    return fn_1_F1C54__lbl_1_bss_7ECFC__fzgx_offset_4[index];
}
#pragma opt_propagation reset
/* fzgx:end fn_1_F1C54 */

/* fzgx:begin fn_1_F1D60 */
#ifdef __MWERKS__
extern u32 lbl_1_bss_7C948;
#else
#define lbl_1_bss_7C948 (*(u32 *)&GHOST_BSS.unk_17C8)
#endif

u32 fn_1_F1D60(void) {
    return lbl_1_bss_7C948;
}
/* fzgx:end fn_1_F1D60 */

/* fzgx:begin fn_1_F1D70 */
void fn_1_F1D70(void) {
    lbl_1_bss_7E9E8.unk_0 = 0;
    lbl_1_bss_7E9E8.unk_4 = 0;
    lbl_1_bss_7E9E8.unk_8 = 0;
    lbl_1_bss_7E9E8.unk_C = 0;
}
/* fzgx:end fn_1_F1D70 */

/* fzgx:begin fn_1_F1D8C */
void fn_1_F1D8C(s32 index) {
    if (index < 0x20) {
        lbl_1_bss_7E9E8.unk_0 |= 1 << index;
        return;
    }
    if (index < 0x40) {
        lbl_1_bss_7E9E8.unk_4 |= 1 << (index - 0x20);
        return;
    }
    if (index < 0x60) {
        lbl_1_bss_7E9E8.unk_8 |= 1 << (index - 0x40);
        return;
    }
    lbl_1_bss_7E9E8.unk_C |= 1 << (index - 0x60);
}
/* fzgx:end fn_1_F1D8C */

/* fzgx:begin fn_1_F1E30 */
void fn_1_F1E30(s32 index) {
    if (index < 0x20) {
        lbl_1_bss_7E9E8.unk_0 &= ~(1 << index);
    } else if (index < 0x40) {
        lbl_1_bss_7E9E8.unk_4 &= ~(1 << (index - 0x20));
    } else if (index < 0x60) {
        lbl_1_bss_7E9E8.unk_8 &= ~(1 << (index - 0x40));
    } else {
        lbl_1_bss_7E9E8.unk_C &= ~(1 << (index - 0x60));
    }
}
/* fzgx:end fn_1_F1E30 */

/* fzgx:begin fn_1_F1ED0 */
void fn_1_F1ED0(s32 index) {
    if (index < 0x20) {
        lbl_1_bss_7E9E8.unk_0 ^= 1 << index;
        return;
    }
    if (index < 0x40) {
        lbl_1_bss_7E9E8.unk_4 ^= 1 << (index - 0x20);
        return;
    }
    if (index < 0x60) {
        lbl_1_bss_7E9E8.unk_8 ^= 1 << (index - 0x40);
        return;
    }
    lbl_1_bss_7E9E8.unk_C ^= 1 << (index - 0x60);
}
/* fzgx:end fn_1_F1ED0 */

/* fzgx:begin ghost_test_flag */
// Tests whether a ghost flag is set in the corresponding 32-bit flag word.
u32 ghost_test_flag(s32 index) {
    if (index < 0x20) {
        return lbl_1_bss_7E9E8.unk_0 & (1 << index);
    }
    if (index < 0x40) {
        return lbl_1_bss_7E9E8.unk_4 & (1 << (index - 0x20));
    }
    if (index < 0x60) {
        return lbl_1_bss_7E9E8.unk_8 & (1 << (index - 0x40));
    }
    return lbl_1_bss_7E9E8.unk_C & (1 << (index - 0x60));
}
/* fzgx:end ghost_test_flag */

/* fzgx:begin fn_1_F2008 */
// Records the flag for the ghost entry identified by the decoded pair.
void fn_1_F2008(s32 arg) {
    s16 a;
    s16 b;
    s32 index;
    u8 *ghost_data;

    fn_1_12EF80(arg, &a, &b);
    index = (a - 1) * 6 + b;
    ghost_data = (u8 *)&lbl_1_bss_7F0C0;
    ghost_data[0x4938 + index] |= 1;
}
/* fzgx:end fn_1_F2008 */

/* fzgx:begin ghost_test_record_flag0 */
// Tests the record flag selected by the supplied ghost identifier.
u32 ghost_test_record_flag0(s32 arg) {
    s16 a;
    s16 b;
    s32 index;
    u8 *record_flags;

    fn_1_12EF80(arg, &a, &b);
    index = (a - 1) * 6 + b;
    record_flags = (u8 *)&lbl_1_bss_7F0C0;
    return record_flags[0x4938 + index] & 1;
}
/* fzgx:end ghost_test_record_flag0 */

/* fzgx:begin ghost_set_record_flag1 */
// Sets the second record flag for the record associated with arg.
void ghost_set_record_flag1(s32 arg) {
    s16 a;
    s16 b;
    s32 index;
    u8 *record_flags;

    fn_1_12EF80(arg, &a, &b);
    index = (a - 1) * 6 + b;
    record_flags = (u8 *)&lbl_1_bss_7F0C0;
    record_flags[0x4938 + index] |= 2;
}
/* fzgx:end ghost_set_record_flag1 */

/* fzgx:begin fn_1_F210C */
u32 fn_1_F210C(s32 arg) {
    s16 out_a;
    s16 out_b;
    s32 index;
    u8 *flags;

    fn_1_12EF80(arg, &out_a, &out_b);
    index = (out_a - 1) * 6 + out_b;
    flags = (u8 *)&lbl_1_bss_7F0C0;
    return flags[0x4938 + index] & 2;
}
/* fzgx:end fn_1_F210C */

/* fzgx:begin ghost_set_record_flag2 */
// Set the second flag on the record selected by the argument.
void ghost_set_record_flag2(s32 arg) {
    s16 record_group;
    s16 record_index;
    s32 flag_index;
    u8 *flags;

    fn_1_12EF80(arg, &record_group, &record_index);
    flag_index = (record_group - 1) * 6 + record_index;
    flags = (u8 *)&lbl_1_bss_7F0C0;
    flags[0x4938 + flag_index] |= 4;
}
/* fzgx:end ghost_set_record_flag2 */

/* fzgx:begin fn_1_F21B8 */
// Return the selected record's second flag bit after decoding its table position.
s32 fn_1_F21B8(s32 arg) {
    s16 a;
    s16 b;
    s32 index;
    u8 *flags;

    fn_1_12EF80(arg, &a, &b);
    index = (a - 1) * 6 + b;
    flags = (u8 *)&lbl_1_bss_7F0C0;
    return flags[0x4938 + index] & 4;
}
/* fzgx:end fn_1_F21B8 */

/* fzgx:begin fn_1_F220C */
// Logs the resolved course coordinates and marks the corresponding course as visited.
void fn_1_F220C(s32 arg) {
    s16 a;
    s16 b;
    s32 index;

    fn_1_12EF80(arg, &a, &b);
    index = (a - 1) * 6 + b;
    OSReport((const char *)lbl_1_data_3E8A0, a, b, index);
    ((u8 *)&lbl_1_bss_7F0C0)[0x4938 + index] |= 8;
}
/* fzgx:end fn_1_F220C */

/* fzgx:begin fn_1_F2280 */
// Returns the flag for the state selected by the converted coordinates.
s32 fn_1_F2280(s32 arg) {
    s16 group;
    s16 entry;
    s32 index;
    u8 *state_flags;

    fn_1_12EF80(arg, &group, &entry);
    index = (group - 1) * 6 + entry;
    state_flags = (u8 *)&lbl_1_bss_7F0C0;
    return state_flags[0x4938 + index] & 8;
}
/* fzgx:end fn_1_F2280 */

/* fzgx:begin fn_1_F22D4 */
#ifdef __MWERKS__
extern u32 lbl_1_bss_7B190[2];
#else
#define lbl_1_bss_7B190 (*(u32 (*)[2])&GHOST_BSS.unk_10)
#endif

u32 fn_1_F22D4(void) {
    return lbl_1_bss_7B190[0];
}
/* fzgx:end fn_1_F22D4 */

/* fzgx:begin fn_1_F22E4 */
// Maps a course selection to its associated data value.
s16 fn_1_F22E4(s32 arg) {
    s16 group;
    s16 entry;
    s32 index;

    fn_1_12EF80(arg, &group, &entry);
    index = (group - 1) * 6 + entry;
    return ((s32 *)lbl_1_data_3E53C)[index];
}
/* fzgx:end fn_1_F22E4 */

/* fzgx:begin fn_1_F2338 */
u32 fn_1_F2338(s32 value, u32 target) {
    s16 group;
    s16 entry;
    u32 packed;
    u32 hour;
    u32 minute;
    u32 low;

    value = value;
    fn_1_12EF80(value, &group, &entry);
#ifndef __MWERKS__
    /* group == 0 indexes below the table, as in fn_1_F2740 */
    if (group == 0)
        packed = ((u32 *)lbl_1_data_3E53C)[24 + entry];
    else
#endif
    packed = (*(u32 (*)[30])&lbl_1_data_3E5B4)[(group - 1) * 6 + entry];
    minute = (packed >> 12) & 0xff;
    hour = (packed >> 20) & 0xff;
    minute += 0xa;
    low = packed & 0xfff;

    if (minute > 0x3c) {
        minute -= 0x3c;
        hour += 1;
    }

    packed = (hour << 20) | (minute << 12) | low;
    if (packed > target) {
        return 1;
    }
    return 0;
}
/* fzgx:end fn_1_F2338 */

/* fzgx:begin fn_1_F23D8 */
#ifdef __MWERKS__
extern u32 lbl_1_bss_7ED58[158];
#else
#define lbl_1_bss_7ED58 (*(u32 (*)[158])&GHOST_BSS.unk_3BD8)
#endif

void fn_1_F23D8(void) {
    lbl_1_bss_7ED58[0] = 0;
}
/* fzgx:end fn_1_F23D8 */

/* fzgx:begin fn_1_F23E8 */
/* One per-player camera record, 0x620 bytes (stride used by fn_1_EE3F4). */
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
} GhostMtx;

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_F23E8__fzgx_obj_lbl_1_bss_7B180[2];
#else
#define fn_1_F23E8__fzgx_obj_lbl_1_bss_7B180 (*(u32 (*)[2])&GHOST_BSS.unk_0)
#endif
u8 fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_8[0x1600 - 0x8];
#ifdef __MWERKS__
uptr fn_1_F23E8__lbl_1_bss_7C584__fzgx_offset_1FC;
#else
#define fn_1_F23E8__lbl_1_bss_7C584__fzgx_offset_1FC (*(uptr *)&GHOST_BSS.unk_1600[0])
#endif
u8 fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1604[0x10];
#ifdef __MWERKS__
uptr fn_1_F23E8__lbl_1_bss_7C584__fzgx_offset_210;
#else
#define fn_1_F23E8__lbl_1_bss_7C584__fzgx_offset_210 (*(uptr *)&GHOST_BSS.unk_1614[0])
#endif
u8 fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1618[0x10];
#ifdef __MWERKS__
uptr fn_1_F23E8__lbl_1_bss_7C584__fzgx_offset_224;
#else
#define fn_1_F23E8__lbl_1_bss_7C584__fzgx_offset_224 (*(uptr *)&GHOST_BSS.unk_1628[0])
#endif
u8 fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_162C[0x10];
#ifdef __MWERKS__
uptr fn_1_F23E8__lbl_1_bss_7C584__fzgx_offset_238;
#else
#define fn_1_F23E8__lbl_1_bss_7C584__fzgx_offset_238 (*(uptr *)&GHOST_BSS.unk_163C[0])
#endif
u8 fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1640[0x88];
#ifdef __MWERKS__
s32 fn_1_F23E8__lbl_1_bss_7C848__fzgx_offset_0;
#else
#define fn_1_F23E8__lbl_1_bss_7C848__fzgx_offset_0 (*(s32 *)&GHOST_BSS.unk_16C8)
#endif
u8 fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_16CC[0x20];
#ifdef __MWERKS__
uptr fn_1_F23E8__lbl_1_bss_7C85C__fzgx_offset_10;
#else
#define fn_1_F23E8__lbl_1_bss_7C85C__fzgx_offset_10 (*(uptr *)&GHOST_BSS.unk_16EC[0])
#endif
u8 fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_16F0[0x10];
#ifdef __MWERKS__
uptr fn_1_F23E8__lbl_1_bss_7C85C__fzgx_offset_24;
#else
#define fn_1_F23E8__lbl_1_bss_7C85C__fzgx_offset_24 (*(uptr *)&GHOST_BSS.unk_1700[0])
#endif
u8 fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1704[0x10];
#ifdef __MWERKS__
uptr fn_1_F23E8__lbl_1_bss_7C85C__fzgx_offset_38;
#else
#define fn_1_F23E8__lbl_1_bss_7C85C__fzgx_offset_38 (*(uptr *)&GHOST_BSS.unk_1714[0])
#endif
u8 fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1718[0x10];
#ifdef __MWERKS__
uptr fn_1_F23E8__lbl_1_bss_7C85C__fzgx_offset_4C;
#else
#define fn_1_F23E8__lbl_1_bss_7C85C__fzgx_offset_4C (*(uptr *)&GHOST_BSS.unk_1728[0])
#endif
u8 fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_172C[0x68];
#ifdef __MWERKS__
fn_1_F23E8_GhostEntry *fn_1_F23E8__lbl_1_bss_7C914__fzgx_offset_0;
#else
#define fn_1_F23E8__lbl_1_bss_7C914__fzgx_offset_0 (*(fn_1_F23E8_GhostEntry * *)&GHOST_BSS.unk_1794[0])
#endif
u8 fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1798[VERSION_SELECT(0x8C, 0x8C, 0x5C)];
#ifdef __MWERKS__
s32 fn_1_F23E8__lbl_1_bss_7C94C__fzgx_offset_58;
#else
#define fn_1_F23E8__lbl_1_bss_7C94C__fzgx_offset_58 (*(s32 *)&GHOST_BSS.unk_1824)
#endif
u8 fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1828[VERSION_SELECT(0x19C8 - 0x1828, 0x19C8 - 0x1828, 0x19C8 - 0x1828 + 0x30)];
#ifdef __MWERKS__
GhostCamera fn_1_F23E8__lbl_1_bss_7CA58__fzgx_offset_F0[4];
#else
#define fn_1_F23E8__lbl_1_bss_7CA58__fzgx_offset_F0 (*(GhostCamera (*)[4])&GHOST_BSS.arr_19C8)
#endif
u8 fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_3248[0x3BD8 - 0x3248];
#ifdef __MWERKS__
s32 fn_1_F23E8__lbl_1_bss_7ED58__fzgx_offset_0;
#else
#define fn_1_F23E8__lbl_1_bss_7ED58__fzgx_offset_0 (*(s32 *)&GHOST_BSS.unk_3BD8)
#endif

#pragma section code_type ".fzgxpool"
static void fn_1_F23E8_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_F23E8__fzgx_obj_lbl_1_bss_7B180;
    s = *(u8 *)&fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_8;
    s = *(u8 *)&fn_1_F23E8__lbl_1_bss_7C584__fzgx_offset_1FC;
    s = *(u8 *)&fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1604;
    s = *(u8 *)&fn_1_F23E8__lbl_1_bss_7C584__fzgx_offset_210;
    s = *(u8 *)&fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1618;
    s = *(u8 *)&fn_1_F23E8__lbl_1_bss_7C584__fzgx_offset_224;
    s = *(u8 *)&fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_162C;
    s = *(u8 *)&fn_1_F23E8__lbl_1_bss_7C584__fzgx_offset_238;
    s = *(u8 *)&fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1640;
    s = *(u8 *)&fn_1_F23E8__lbl_1_bss_7C848__fzgx_offset_0;
    s = *(u8 *)&fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_16CC;
    s = *(u8 *)&fn_1_F23E8__lbl_1_bss_7C85C__fzgx_offset_10;
    s = *(u8 *)&fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_16F0;
    s = *(u8 *)&fn_1_F23E8__lbl_1_bss_7C85C__fzgx_offset_24;
    s = *(u8 *)&fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1704;
    s = *(u8 *)&fn_1_F23E8__lbl_1_bss_7C85C__fzgx_offset_38;
    s = *(u8 *)&fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1718;
    s = *(u8 *)&fn_1_F23E8__lbl_1_bss_7C85C__fzgx_offset_4C;
    s = *(u8 *)&fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_172C;
    s = *(u8 *)&fn_1_F23E8__lbl_1_bss_7C914__fzgx_offset_0;
    s = *(u8 *)&fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1798;
    s = *(u8 *)&fn_1_F23E8__lbl_1_bss_7C94C__fzgx_offset_58;
    s = *(u8 *)&fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1828;
    s = *(u8 *)&fn_1_F23E8__lbl_1_bss_7CA58__fzgx_offset_F0;
    s = *(u8 *)&fn_1_F23E8__fzgx_pool_lbl_1_bss_7B180__fzgx_offset_3248;
    s = *(u8 *)&fn_1_F23E8__lbl_1_bss_7ED58__fzgx_offset_0;
}
#pragma section code_type ".text"

#define ghostCameras fn_1_F23E8__lbl_1_bss_7CA58__fzgx_offset_F0
#define ghostEntry fn_1_F23E8__lbl_1_bss_7C914__fzgx_offset_0
#undef ghostFrame  /* the reader block's host macro (ghostFrame, ghostTimer) is not this block's object */
#undef ghostTimer
#define ghostFrame fn_1_F23E8__lbl_1_bss_7C94C__fzgx_offset_58
#define ghostTimer fn_1_F23E8__lbl_1_bss_7ED58__fzgx_offset_0

extern const f32 lbl_1_rodata_6D54;  /* 120.0f */
extern const f32 lbl_1_rodata_6D58;  /* 0.34f */

#pragma opt_dead_assignments off
void fn_1_F23E8(void) {
    GhostMtx mtx;
    GhostQuat quat;
    GhostVec pos;
    f32 height;
    f32 scale;
    f32 lab_t4;
    f32 lab_t4_;

    if (lbl_1_bss_960 == 9 && fn_1_F23E8__lbl_1_bss_7C848__fzgx_offset_0 != -1) {
        lab_t4_ = lbl_1_rodata_6B60;
        fn_1_F5458(&quat, ghostFrame, lab_t4_, (f32 *)fn_1_F23E8__lbl_1_bss_7C584__fzgx_offset_1FC, (void *)fn_1_F23E8__lbl_1_bss_7C85C__fzgx_offset_4C);
        lab_t4 = lbl_1_rodata_6B60;
        pos.x = fn_1_F4E3C(ghostFrame, (f32 *)fn_1_F23E8__lbl_1_bss_7C584__fzgx_offset_1FC, (f32 *)fn_1_F23E8__lbl_1_bss_7C584__fzgx_offset_210, (f32 *)fn_1_F23E8__lbl_1_bss_7C85C__fzgx_offset_10, lab_t4);
        lab_t4 = lbl_1_rodata_6B60;
        pos.y = fn_1_F4E3C(ghostFrame, (f32 *)fn_1_F23E8__lbl_1_bss_7C584__fzgx_offset_1FC, (f32 *)fn_1_F23E8__lbl_1_bss_7C584__fzgx_offset_224, (f32 *)fn_1_F23E8__lbl_1_bss_7C85C__fzgx_offset_24, lab_t4);
        lab_t4 = lbl_1_rodata_6B60;
        pos.z = fn_1_F4E3C(ghostFrame, (f32 *)fn_1_F23E8__lbl_1_bss_7C584__fzgx_offset_1FC, (f32 *)fn_1_F23E8__lbl_1_bss_7C584__fzgx_offset_238, (f32 *)fn_1_F23E8__lbl_1_bss_7C85C__fzgx_offset_38, lab_t4);

        if (ghostTimer > 180 && ghostTimer < 300) {
            height = ghostTimer - 180;
            height /= lbl_1_rodata_6D54;
            scale = height * height;
            height = height * lbl_1_rodata_6D58;
        } else if (ghostTimer >= 300) {
            height = lbl_1_rodata_6D58;
            scale = lbl_1_rodata_6BD0;
        } else {
            height = lbl_1_rodata_6B60;
            scale = height;
        }

        fn_1_56298(lbl_1_rodata_6B60, lbl_1_rodata_6B60, lbl_1_rodata_6B60, lbl_1_rodata_6B60);
        fn_1_5621C(lbl_1_rodata_6BD0, lbl_1_rodata_6BD0, lbl_1_rodata_6BD0, lbl_1_rodata_6BD0);
        fn_80074A60(4, 1);
        mathutil_mtxA_from_quat((Quat *)&quat);
        lbl_8006DB74(&mtx);

        ghostCameras[1].unk_7C = pos;
        ghostCameras[1].unk_7C.y += height;
        lbl_8006D7DC(&ghostCameras[1].unk_7C);
        lbl_8006DB74(ghostCameras[1].unk_14C);
        ghostCameras[1].unk_224 = lbl_1_rodata_6D3C * scale;
        ghostCameras[1].unk_200 = lbl_1_rodata_6D40 * scale;
        lbl_8006DCA4();
        lbl_8006E0A4(&pos);
        lbl_8006E0B4(lbl_1_rodata_6B60, height, lbl_1_rodata_6B60);
        lbl_8006DFC4(&mtx);
        fn_80072558();
        fn_1_55FF0(lbl_1_rodata_6BBC * scale);
        fn_1_556B8(*ghostEntry->unk_334);
        fn_1_55FF0(lbl_1_rodata_6BD0);
        fn_80074A6C();

        if (ghostTimer == 0) {
            ghostCameras[1].unk_4 = -2;
            if (ghostEntry != NULL) {
                ghostCameras[1].unk_6 = ghostEntry->unk_328;
            }
            ghostCameras[1].unk_7C = pos;
            ghostCameras[1].unk_0 = 0x400;
            lbl_8006D758();
            lbl_8006DB74(ghostCameras[1].unk_EC);
            ghostCameras[1].unk_475 = 0;
            ghostCameras[1].unk_224 = lbl_1_rodata_6D3C;
            ghostCameras[1].unk_200 = lbl_1_rodata_6D40;
            lbl_8006D7DC(&pos);
            lbl_8006DB74(ghostCameras[1].unk_14C);
            fn_1_98634(lbl_1_rodata_6C90);
            fn_1_983CC(&ghostCameras[1], ghostEntry);
            fn_1_98634(lbl_1_rodata_6B60);
        }
        ghostTimer++;
    }
}
#pragma opt_dead_assignments reset
#undef ghostCameras
#undef ghostEntry
#undef ghostFrame
#undef ghostTimer
/* fzgx:end fn_1_F23E8 */

/* fzgx:begin fn_1_F2740 */
u32 fn_1_F2740(u32 a, u32 b) {
    if (a >= 6) {
        return 0;
    }
    if (b >= 6) {
        return 0;
    }
#ifndef __MWERKS__
    /* a == 0 indexes below the table: retail lands on the last six words of lbl_1_data_3E53C, which is not adjacent here */
    if (a == 0)
        return ((u32 *)lbl_1_data_3E53C)[24 + b];
#endif
    return ((u32 *)lbl_1_data_3E5B4)[((s32)a - 1) * 6 + (s32)b];
}
/* fzgx:end fn_1_F2740 */
