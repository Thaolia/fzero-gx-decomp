/* PAL (GFZP01) regional fragments of rel/main_rel/ghost.c: the USA blocks with the values the PAL retail object carries (data layout offsets,
   source line numbers of assert calls, symbol names of PAL's own data). USA does not build this file. */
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
u8 fn_1_E9680__fzgx_pool_gap_3E3F0[0x13C + 0xDC] = {1};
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
    fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_8 = (void *)fn_1_4630(lbl_801A6410[0], 0x119400, "ghost.c", 0x229);
    fn_1_E9680__lbl_1_bss_7C85C__fzgx_offset_C = (void *)fn_1_4630(lbl_801A6410[0], 0x1C200, "ghost.c", 0x22A);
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
        fn_1_E9680__lbl_1_bss_7C584__fzgx_offset_2B0[0] = (void *)fn_1_4630(lbl_801A6410[0], 0x3EA8, "ghost.c", 0x25E);
        sprintf(path1, "story_ghost/%s", fn_1_E9680__fzgx_pool_data_3E3E4[fn_1_E9680__fzgx_obj_lbl_1_bss_7C848]);
        OSReport("StoryGhost : %s  %d\n", path1, DVDConvertPathToEntrynum(path1));
        if (fn_1_45730(path1, &file1) != 0) {
            fn_1_E9680__fzgx_obj_lbl_1_bss_7C8CE++;
            size = (fn_1_45B2C(&file1) + 0x1F) & ~0x1F;
            fn_1_E9680__lbl_1_bss_7C8CE__fzgx_offset_2 = (void *)fn_1_4630(lbl_801A6410[0], (u32)size, "ghost.c", 0x264);
            DCFlushRange(fn_1_E9680__lbl_1_bss_7C8CE__fzgx_offset_2, size + 0x20);
            fn_1_458A0(&file1, fn_1_E9680__lbl_1_bss_7C8CE__fzgx_offset_2, size, 0);
            fn_1_45850(&file1);
            fn_1_F0508();
        }
    }
    if (fn_1_E9680__lbl_1_bss_7C848__fzgx_offset_4 != 0xFF) {
        fn_1_E9680__lbl_1_bss_7C584__fzgx_offset_2B0[fn_1_E9680__fzgx_obj_lbl_1_bss_7C8CE - 1] =
            (void *)fn_1_4630(lbl_801A6410[0], 0x3EA8, "ghost.c", 0x27A);
        sprintf(path2, "./staff_ghost/ghost%d.dat", fn_1_E9680__lbl_1_bss_7C848__fzgx_offset_4);
        if (fn_1_45730(path2, &file2) != 0) {
            size = (fn_1_45B2C(&file2) + 0x1F) & ~0x1F;
            fn_1_E9680__lbl_1_bss_7C8CE__fzgx_offset_2 = (void *)fn_1_4630(lbl_801A6410[0], (u32)size, "ghost.c", 0x27E);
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
static struct { void *p_0[17]; u32 w_44[11]; void *p_70[6]; u32 w_88[8]; void *p_A8[6]; u32 w_C0[8]; void *p_E0[6]; } fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_gap_DC = {  /* fzgx-allow: A1 measured pool bytes and bindings */
    {fn_1_ECE00__fzgx_offset_0, fn_1_ECF68__fzgx_offset_0, fn_1_ED540__fzgx_offset_0, fn_1_EE530__fzgx_offset_0, fn_1_EF0A0__fzgx_offset_0, fn_1_EF5E0__fzgx_offset_0, fn_1_EF768__fzgx_offset_0, fn_1_EF860__fzgx_offset_0, fn_1_EF924__fzgx_offset_0, fn_1_EF97C__fzgx_offset_0, fn_1_EFA1C__fzgx_offset_0, fn_1_EF0A8__fzgx_offset_0, fn_1_EF488__fzgx_offset_0, fn_1_EF4F8__fzgx_offset_0, fn_1_EFA8C__fzgx_offset_0, ghost_reset__fzgx_offset_0, fn_1_F0168__fzgx_offset_0},
    {0x4F726967, 0x696E616C, 0x204D6163, 0x68696E65, 0x00000000, 0x00000000, 0x8349838A, 0x83578369, 0x838B837D, 0x83568393, 0x00000000},
    {lbl_1_data_3E478__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E490__fzgx_offset_0},
    {0x53746166, 0x66204768, 0x6F737400, 0x8358835E, 0x83628374, 0x8353815B, 0x83588367, 0x00000000},
    {lbl_1_data_3E4BC__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E4C8__fzgx_offset_0},
    {0x53454C45, 0x43542047, 0x484F5354, 0x00000000, 0x47484F53, 0x54205345, 0x4C454354, 0x00000000},
    {lbl_1_data_3E4F4__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E48C__fzgx_offset_0, lbl_1_data_3E504__fzgx_offset_0}
};
#ifdef __MWERKS__
static u8 fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_pal_pad[0xDC] = {1};
static s32 fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_current = 0xFFFFFFFF; /* fzgx-allow: A1 measured pool bytes and bindings */
static s32 fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_pending[2] = {0xFFFFFFFF, 0xFFFF0000}; /* fzgx-allow: A1 measured pool bytes and bindings */
#else
/* the mode state the handlers and fn_1_EB080 write: lbl_1_data_3E52C (current) and lbl_1_data_3E530 */
#define fn_1_E9BA8__fzgx_pool_native_lbl_1_data_3E358_current (*(s32 *)&lbl_1_data_3E52C)
FZGX_OWNER(lbl_1_data_3E530);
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
