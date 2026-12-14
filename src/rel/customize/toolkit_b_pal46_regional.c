/* PAL (GFZP01) code-only regional fragments of rel/customize/toolkit_b.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
/* a block compiled without this prologue (noprologue) keeps its own caller-side prototypes; the whole file does not */
#define TOOLKIT_B_C_PROLOGUE
#include "fzgx_endian.h"
#include "fzgx_f64_words.h"
#include "fzgx_rgba8.h"
#include "rel/customize/globals.h"
#include "rel/main_rel/globals.h"
#include "rel/customize/customize_entry.h"
#include "rel/main_rel/static_disp_record.h"
/* retail strides as literals where pointers are 4 bytes: MWCC schedules a literal multiplier differently from a sizeof expression */
#if FZGX_RETAIL_LAYOUT
#define STATIC_DISP_SET_STRIDE 0xA20
#else
#define STATIC_DISP_SET_STRIDE ((s32)sizeof(StaticDispSet))
#endif
#include "rel/customize/toolkit.h"
#include "rel/customize/customize_slot.h"
/* the stride between lbl_3_bss_2C7C0's machine slots: retail's 0x10440, wider where the slot's pointers are */
#ifdef __MWERKS__
#define MACHINE_SLOT_STRIDE 0x10440
#else
#define MACHINE_SLOT_STRIDE ((s32)sizeof(CustomizeMachineSlot))
#endif
#include "font.h"
#include "rel/main_rel/shadowmap.h"
#include "game/vec3.h"
#include "rel/main_rel/game_mode.h"
struct fn_3_1D338_sprite {
    u32 unk0;
    f32 x;
    f32 y;
    f32 z;
    u8 pad10[0x1C];
    f32 unk2C;
    u32 unk30;
    u8 pad34[4];
    u8 color[4];
    u8 pad3C[0xC];
    void *pixels;
    void *secondary;
    void (*draw)(void *, void *);
    u8 pad54[4];
};
typedef struct {
    u32 flags;
    u8 pad[0x1c];
} fn_3_1F81C_CustomizeEntry;
typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    Vec3 pos;
    u32 unk_18[7];
} Fn3_1FF7C_Camera;
typedef struct {
    u32 flags;
    u8 pad_4[0x1C];
} Fn3_1FF7C_Entry;
typedef struct {
    u8 pad_0[0x18];
    u16 count;
    u8 pad_1A[0x26];
    Fn3_1FF7C_Entry entries[1];
} Fn3_1FF7C_Model;
typedef struct {
    u8 pad_0[0x60];
    Vec3 pos;
    f32 unk_6C;
} Fn3_1FF7C_Mtx;
struct fn_3_2BFB4_lbl_801A66B4 {
    u32 unk_0;
};
typedef struct fn_3_273F4_Pool {
    u8 pad_0[0x1c];
    f32 unk_1C;
    u8 pad_20[0x40];
    f32 unk_60;
    u8 pad_64[0x11c];
    f32 unk_180;
    u8 pad_184[0x4];
    f32 unk_188;
    u8 pad_18C[0x44];
    f32 unk_1D0;
    u8 pad_1D4[0x58];
    f32 unk_22C;
    u8 pad_230[0x14c];
    f32 unk_37C;
    u8 pad_380[0x74];
    f32 unk_3F4;
    u8 pad_3F8[0xc];
    f32 unk_404;
    u8 pad_408[0x10];
    f32 unk_418;
    u8 pad_41C[0xf8];
    f32 unk_514;
    u8 pad_518[0x4];
    f32 unk_51C;
    u8 pad_520[0x24];
    f32 unk_544;
    u8 pad_548[0x1c];
    f32 unk_564;
    u8 pad_568[0x34];
    u32 unk_59C;
    u32 unk_5A0;
    u32 unk_5A4;
    u32 unk_5A8;
    f32 unk_5AC;
    f32 unk_5B0;
    f32 unk_5B4;
    f32 unk_5B8;
    f32 unk_5BC;
    f32 unk_5C0;
    f32 unk_5C4;
    f32 unk_5C8;
    f32 unk_5CC;
} fn_3_273F4_Pool;
struct fn_3_20374_lbl_3_rodata_768 {
f32 unk_0; u8 pad_4[0x94]; f64 unk_98; u8 pad_A0[0xE8]; f32 unk_188;
u8 pad_18C[0x6C]; f64 unk_1F8; u8 pad_200[0x28]; f32 unk_228;
u8 pad_22C[0x5C]; f32 unk_288,unk_28C,unk_290,unk_294,unk_298,unk_29C,unk_2A0,unk_2A4,unk_2A8;
};
typedef struct {
    u8 r, g, b, a;
} QColor;
struct fn_3_20374_lbl_1_data_1E5C0 {
u32 unk_0,unk_4,unk_8; f32 unk_C,unk_10,unk_14; u32 unk_18,unk_1C,unk_20,unk_24,unk_28,unk_2C,unk_30;
};
struct fn_3_2BFB4_lbl_3_rodata_768 {
    u8 pad_0[0x22C];
    f32 unk_22C;
    u8 pad_230[0x1E8];
    f32 unk_418;
    u8 pad_41C[0x25C];
    f32 unk_678;
};
typedef struct { u32 id; f32 x,y,z; u32 rest[14]; void *pixels; void *secondary; void (*callback)(void); u32 unk_54; } Packet23524;
typedef struct {
    u8 r, g, b, a;
} fn_3_1C278_Fn3_1C278_Rgba;
typedef struct {
    u8 r, g, b, a;
} fn_3_1C8D0_Fn3_1C278_Rgba;
typedef struct {
    u32 image;
    f32 x, y, z;
    f32 scale_x, scale_y;
    f32 u0, v0, u1, v1;
    s16 rotation_z, rotation_y;
    f32 alpha;
    u32 flags;
    f32 depth;
    u8 color[4], color_add[4];
    u32 format;
    u16 width, height;
    void *pixels;
    void *secondary;
    void *color_ptr;
    u32 unk_54;
} fn_3_1C278_Fn3_1C278_Packet;
typedef struct {
    u32 image;
    f32 x, y, z;
    f32 scale_x, scale_y;
    f32 u0, v0, u1, v1;
    s16 rotation_z, rotation_y;
    f32 alpha;
    u32 flags;
    f32 depth;
    u8 color[4], color_add[4];
    u32 format;
    u16 width, height;
    void *pixels;
    void *secondary;
    void *color_ptr;
    u32 unk_54;
} fn_3_1C8D0_Fn3_1C278_Packet;
typedef struct {
    u8 r, g, b, a;
} fn_3_255DC_Rgba;
typedef struct {
    u32 image;
    f32 x, y, z;
    f32 scale_x, scale_y;
    f32 u0, v0, u1, v1;
    s16 rotation_z, rotation_y;
    f32 alpha;
    u32 flags;
    f32 depth;
    fn_3_255DC_Rgba color;
    u8 color_add[4];
    u32 format;
    u16 width, height;
    void *pixels;
    void *secondary;
    void *vertex_callback;
    u32 unk_54;
} fn_3_255DC_Packet;
typedef struct { f32 x, y, z; } fn_3_20B3C_Vec;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_3_2C290_Vec;
typedef struct fn_3_1EC2C_Vec3 {
    f32 x;
    f32 y;
    f32 z;
} fn_3_1EC2C_Vec3;
typedef struct fn_3_1EFE4_Sig_fn_8006F038_Vec3 {
    f32 x;
    f32 y;
    f32 z;
} fn_3_1EFE4_Sig_fn_8006F038_Vec3;
typedef struct Light1E5C0 {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    u32 unk_28;
    u32 unk_2C;
    u32 unk_30;
} Light1E5C0;
typedef struct {
    u32 unk_0[3];
    f32 x;
    f32 y;
    f32 z;
    u32 unk_18[7];
} fn_3_2C290_Light;
typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    fn_3_20B3C_Vec unk_C;
    u32 unk_18[7];
} fn_3_20B3C_Camera;
typedef struct {
    u32 flags;
    u8 pad_4[0x1C];
} fn_3_2C290_Entry;
typedef struct {
    u8 pad_0[0x18];
    u16 count;
    u8 pad_1A[0x26];
    fn_3_2C290_Entry entries[1];
} fn_3_2C290_Model;
typedef struct {
    u8 pad_0[0x8];
    u32 *model;
} fn_3_2C290_Holder;
typedef struct {
    uptr pad_0[3];
    fn_3_2C290_Holder *holder;
} fn_3_2C290_Bss38460;
struct fn_3_1EFE4_lbl_1_bss_38460 {
    uptr pad_0[3];
    uptr unk_C;
};
struct fn_3_1EFE4_lbl_1_data_1E5C0 {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    u32 unk_28;
    u32 unk_2C;
    u32 unk_30;
};
#ifndef FZGX_TYPEDEF_fn_3_2C73C_Pool
#define FZGX_TYPEDEF_fn_3_2C73C_Pool
typedef struct { u32 a, b, c; } fn_3_2C73C_Word3;
struct fn_3_2C73C_Pool {
    u8 pad_0[0x188];
    f32 one;            /* 0x188 */
    u8 pad_18C[0x1D0 - 0x18C];
    f32 zero;           /* 0x1D0 */
    u8 pad_1D4[0x22C - 0x1D4];
    f32 ten;            /* 0x22C */
    u8 pad_230[0x578 - 0x230];
    f32 fourteen;       /* 0x578 */
    u8 pad_57C[0x6B8 - 0x57C];
    fn_3_2C73C_Word3 init; /* 0x6B8 */
    f32 base_y;         /* 0x6C4 */
    f32 scale_y;        /* 0x6C8 */
};
#endif
struct fn_3_1EFE4_lbl_3_rodata_768 {
    f32 unk_0;
    u8 pad_4[0x184];
    f32 unk_188;
    f32 unk_18C;
    u8 pad_190[0x28];
    f32 unk_1B8;
    u8 pad_1BC[0x14];
    f32 unk_1D0;
    u8 pad_1D4[0xC];
    f32 unk_1E0;
    u8 pad_1E4[0x14];
    f64 unk_1F8;
    u8 pad_200[0x24];
    f32 unk_224;
    f32 unk_228;
    u8 pad_22C[0x4];
    u32 unk_230;
    u32 unk_234;
    u32 unk_238;
    u32 unk_23C;
    u32 unk_240;
    u32 unk_244;
    f32 unk_248;
    f32 unk_24C;
    f32 unk_250;
};
struct fn_3_1EFE4_lbl_801A66A0 {
    u32 unk_0;
};
typedef struct {
    u8 pad_0[0x60];
    u8 unk_60[0xC];
    f32 unk_6C;
} fn_3_2C290_Fx;
typedef struct {
    u8 pad_0[0x60];
    fn_3_20B3C_Vec unk_60;
    f32 unk_6C;
} fn_3_20B3C_Mtx;
struct fn_3_1EFE4_lbl_801A6D00 {
    uptr unk_0;
};
typedef struct {
    u32 unk_0;
    u8 pad_4[0x1C];
} fn_3_20B3C_Entry;
typedef struct {
    u8 pad_0[0x18];
    u16 unk_18;
    u8 pad_1A[0x26];
    fn_3_20B3C_Entry unk_40[1];
} fn_3_20B3C_Model;
typedef struct {
    u8 pad_00[0x1a];
    u16 count_b;
    u16 count_c;
} Sig_fn_1_55210_Fn55210Arg;
typedef struct fn_3_1F81C_CustomizeObject fn_3_1F81C_CustomizeObject;
struct fn_3_1F81C_CustomizeObject {
    u8 pad0[0x18];
    u16 count;
    u8 pad1[0x26];
    fn_3_1F81C_CustomizeEntry entries[1];
    u8 pad2[0xc];
    f32 value;
};
typedef struct {
    u8 pad_00[0x1a];
    u16 unk_1a;
    u16 unk_1c;
} Sig_fn_1_553C4_Fn1_553C4Input;
typedef struct {
    f32 m[3][4];
} fn_3_2C290_Mtx;
typedef struct fn_3_2B268_Sig_fn_1_8D210_fn_1_8D210_car {
    f32 position[6];
    f32 scale_z;
    f32 scale_y;
    f32 scale_x;
    f32 field_24;
    u16 field_28;
    u16 field_2a;
    u16 field_2c;
    u16 field_2e;
    u16 field_30;
    u16 field_32;
    u32 field_34;
    u8 field_38;
    u8 field_39;
    u8 field_3a;
    u8 pad_3b;
    u32 field_3c;
    u8 field_40;
    u8 pad_41[3];
    f32 field_44;
    f32 field_48;
    f32 field_4c;
    f32 field_50;
    s16 field_54;
    u8 pad_56[2];
    s32 field_58;
    u8 field_5c[4];
    uptr field_60;
} fn_3_2B268_Sig_fn_1_8D210_fn_1_8D210_car;
typedef s32 (*fn_3_2B268_Sig_fn_1_8D210_fn_1_8D210_callback)(u32);
typedef struct fn_3_268D0_CustomizeObject {
    u8 pad000[4];
    f32 x;
    f32 y;
    u8 pad00c[0x2c];
    u32 resource;
    u8 pad03c[0x18];
    u8 pad054[0];
} fn_3_268D0_CustomizeObject;
struct fn_3_20374_Arg0 { u32 unk_0, unk_4, unk_8; };
struct fn_3_20748_Arg0 { u32 unk_0, unk_4, unk_8; }; /* a customize entry (Car): its pointer slots before 0x390 widen on LP64 */
#include "fzgx_layout.h"
#if FZGX_RETAIL_LAYOUT
#define RACER_PAD_FLAGS 0x390
#define RACER_PAD_3A0 0xC
#else
#define RACER_PAD_FLAGS __builtin_offsetof(Car, unk_390)
#define RACER_PAD_3A0 (__builtin_offsetof(Car, unk_3A0) - __builtin_offsetof(Car, unk_390) - 4)
#endif
typedef struct {
    u8 pad_0[RACER_PAD_FLAGS];
    u32 flags;
    u8 pad_394[RACER_PAD_3A0];
    uptr unk_3A0;
} fn_3_2C290_Racer;
typedef struct {
    fn_3_2C290_Racer *racer;
} fn_3_2C290_Arg;
typedef struct Sig_fn_8006F038_Vec3 { f32 x,y,z; } Sig_fn_8006F038_Vec3;
typedef s32 (*fn_3_2B268_Sig_fn_1_8D210_fn_1_8D210_callback)(u32);
#ifdef __MWERKS__
extern const struct fn_3_2C73C_Pool lbl_3_rodata_768;
#else
extern const f32 lbl_3_rodata_768[1];
#endif
/* fn_3_2BFB4, fn_3_2C164 and fn_3_2C73C read the TU's literal pool through views based at
   lbl_3_rodata_768 (0x768..0xE34); the data unit defines the literals as separate objects, so
   outside MWCC each member names its own object instead of relying on their link order. */
#ifndef TOOLKIT_B_POOL768_DEFINED
#define TOOLKIT_B_POOL768_DEFINED
#ifdef __MWERKS__
#define TOOLKIT_B_POOL768(p, m) (p)->m
#else
extern const f32 lbl_3_rodata_994;
extern const f32 lbl_3_rodata_B80;
extern const f32 lbl_3_rodata_CE0;
extern const f32 lbl_3_rodata_DE0;
extern const u32 lbl_3_rodata_E20[3];
extern const f32 lbl_3_rodata_E2C;
extern const f32 lbl_3_rodata_E30;
#define TOOLKIT_B_POOL768(p, m) TOOLKIT_B_POOL768_##m
#define TOOLKIT_B_POOL768_one ((const f32 *)&lbl_3_rodata_8F0)[0]
#define TOOLKIT_B_POOL768_zero ((const f32 *)&lbl_3_rodata_8F0)[18]
#define TOOLKIT_B_POOL768_ten lbl_3_rodata_994
#define TOOLKIT_B_POOL768_unk_22C lbl_3_rodata_994
#define TOOLKIT_B_POOL768_unk_418 lbl_3_rodata_B80
#define TOOLKIT_B_POOL768_fourteen lbl_3_rodata_CE0
#define TOOLKIT_B_POOL768_unk_678 lbl_3_rodata_DE0
#define TOOLKIT_B_POOL768_init (*(const fn_3_2C73C_Word3 *)lbl_3_rodata_E20)
#define TOOLKIT_B_POOL768_base_y lbl_3_rodata_E2C
#define TOOLKIT_B_POOL768_scale_y lbl_3_rodata_E30
#endif
#endif
#ifdef __MWERKS__
extern s16 lbl_1_bss_962;
#endif
#include "font_color.h"
#include "fzgx_interior.h"
#include "mmu_addr.h"
#include "rel/main_rel/data/lbl_1_data_28060.h"
#ifdef __MWERKS__
extern u8 lbl_3_bss_20860[];
#else
extern CustomizeEntry lbl_3_bss_20860[];
#endif
extern struct MachineParameterTable lbl_1_data_28060;
extern s16 lbl_3_bss_7EBAC;
extern s16 lbl_3_bss_7EBB0[41];
extern s16 lbl_3_bss_7EC02;
extern void fn_1_133DBC(s32 arg0);
extern int fn_3_1F958(void);
extern void fn_3_24138(u32, u32, u32);
extern void fn_3_7A08(s16 *arg0, s16 *arg1, int arg2);
extern uptr fn_3_2B750(s16 arg0, s16 arg1);
extern void fn_1_138120(void* arg0);
extern u16 fn_1_A5DB0(void);
extern s8 fn_1_A5DC4(void);
extern s16 fn_1_F7B80(void);
extern s32 fn_1_F7BE4(s16 arg0);
extern void fn_3_24BC0(s16, u32, u32, u32, f32, f32, f32);
extern void fn_1_134AD4(void);
extern s32 fn_3_837C(s16 arg0);
extern void fn_3_23A1C(s16, u32, u32, s16, s32);
extern void fn_3_1C278(s16, s16, s16, s16, void *, f32);
extern const f32 lbl_3_rodata_7DC;
extern const f32 lbl_3_rodata_C5C;
extern const f32 lbl_3_rodata_CB0;
extern const f32 lbl_3_rodata_784;
extern const f32 lbl_3_rodata_7C8;
extern const f32 lbl_3_rodata_8E8;
extern const f32 lbl_3_rodata_AE4;
extern const f32 lbl_3_rodata_B5C;
extern const f32 lbl_3_rodata_B6C;
extern const f32 lbl_3_rodata_C7C;
extern const f32 lbl_3_rodata_C84;
extern const f32 lbl_3_rodata_CAC;
extern const f32 lbl_3_rodata_CCC;
extern const u32 lbl_3_rodata_D04;
extern const u32 lbl_3_rodata_D08;
extern const u32 lbl_3_rodata_D0C;
extern const u32 lbl_3_rodata_D10;
extern const f32 lbl_3_rodata_D14;
extern const f32 lbl_3_rodata_D18;
extern const f32 lbl_3_rodata_D1C;
extern const f32 lbl_3_rodata_D20;
extern const f32 lbl_3_rodata_D24;
extern const f32 lbl_3_rodata_D28;
extern const f32 lbl_3_rodata_D2C;
extern const f32 lbl_3_rodata_D30;
extern const f32 lbl_3_rodata_D34;
extern const FontDrawPacket lbl_1_rodata_26F8;
extern u32 fn_1_8D5F0(s16 index);
extern void fn_3_2406C(void);
extern s32 fn_3_20748(struct fn_3_20748_Arg0 *arg0);
extern u32 fn_1_8D3F8(void *, void *, void *, void *);
extern void fn_1_13ABA8(u32 arg0);
extern f32 lbl_8006D188(s16);
extern void fn_3_28EBC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, s16 arg8);
extern void fn_3_28378(s16, s16, s16, s32);
extern void fn_3_1C8D0(s16 id, void *color, f32 alpha);
extern void fn_3_2B778(s32 x, s32 y, s16 z, s16 idx, s32 selected);
extern u32 fn_80074188(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void fn_1_5233C(void *arg0, void *arg1);
extern uptr lbl_1_bss_38460[7];
extern u8 lbl_1_data_1E5C0[0x34];
extern const f32 lbl_3_rodata_8F0[28];
extern u32 lbl_801A66A0;
extern u32 lbl_801A66A8;
extern u8 lbl_801A66B4[0x4];
extern uptr lbl_801A6D00;
extern s32 lbl_1_data_416B8[][3];
extern void *fn_1_7F49C(s16 arg0, s16 arg1, void *arg2);
extern void fn_3_240A4(void);
extern s32 fn_1_F8158(s32 value);
extern s32 fn_1_F809C(s32 value);
extern u8 lbl_3_data_3D50__fzgx_offset_0[];
extern u8 lbl_3_data_3D5C__fzgx_offset_0[];
extern u8 lbl_3_data_3D60__fzgx_offset_0[];
extern u8 lbl_3_data_3D6C__fzgx_offset_0[];
extern u8 lbl_3_data_3D74__fzgx_offset_0[];
extern u8 lbl_3_data_3D7C__fzgx_offset_0[];
extern u8 lbl_3_data_3D80__fzgx_offset_0[];
extern u8 lbl_3_data_3D88__fzgx_offset_0[];
extern u8 lbl_3_data_3D98__fzgx_offset_0[];
extern u8 lbl_3_data_3DA0__fzgx_offset_0[];
extern u8 lbl_3_data_3DB0__fzgx_offset_0[];
extern u8 lbl_3_data_3DBC__fzgx_offset_0[];
extern u8 lbl_3_data_3EBC__fzgx_offset_0[];
extern u8 lbl_3_data_3ED4__fzgx_offset_0[];
extern u8 lbl_3_data_3EF0__fzgx_offset_0[];
extern u8 lbl_3_data_3F08__fzgx_offset_0[];
extern u8 lbl_3_data_3F24__fzgx_offset_0[];
extern u8 lbl_3_data_3F58__fzgx_offset_0[];
extern u8 lbl_3_data_3F84__fzgx_offset_0[];
extern u8 lbl_3_data_3FAC__fzgx_offset_0[];
extern u8 lbl_3_data_3FBC__fzgx_offset_0[];
extern u8 lbl_3_data_3FCC__fzgx_offset_0[];
extern u8 lbl_3_data_3FDC__fzgx_offset_0[];
extern u8 lbl_3_data_3FEC__fzgx_offset_0[];
extern u8 lbl_3_data_3FFC__fzgx_offset_0[];
extern u8 lbl_3_data_4010__fzgx_offset_0[];
extern u8 lbl_3_data_4024__fzgx_offset_0[];
extern u8 lbl_3_data_4030__fzgx_offset_0[];
extern u8 lbl_3_data_403C__fzgx_offset_0[];
extern u8 lbl_3_data_4050__fzgx_offset_0[];
extern u8 lbl_3_data_407C__fzgx_offset_0[];
extern u8 lbl_3_data_409C__fzgx_offset_0[];
extern u8 lbl_3_data_40C0__fzgx_offset_0[];
extern u8 lbl_3_data_40DC__fzgx_offset_0[];
extern u8 lbl_3_data_4100__fzgx_offset_0[];
extern u8 lbl_3_data_4130__fzgx_offset_0[];
extern u8 lbl_3_data_4154__fzgx_offset_0[];
extern u8 lbl_3_data_418C__fzgx_offset_0[];
extern u8 lbl_3_data_41A8__fzgx_offset_0[];
extern u8 lbl_3_data_41D8__fzgx_offset_0[];
extern u8 lbl_3_data_41E0__fzgx_offset_0[];
extern u8 lbl_3_data_41EC__fzgx_offset_0[];
extern u8 lbl_3_data_41F4__fzgx_offset_0[];
extern u8 lbl_3_data_41FC__fzgx_offset_0[];
extern u8 lbl_3_data_4208__fzgx_offset_0[];
extern u8 lbl_3_data_4218__fzgx_offset_0[];
extern u8 lbl_3_data_4228__fzgx_offset_0[];
extern u8 lbl_3_data_423C__fzgx_offset_0[];
extern u8 lbl_3_data_424C__fzgx_offset_0[];
extern u8 lbl_3_data_4260__fzgx_offset_0[];
extern u8 lbl_3_data_4268__fzgx_offset_0[];
extern u8 lbl_3_data_4270__fzgx_offset_0[];
extern u8 lbl_3_data_4278__fzgx_offset_0[];
extern u8 lbl_3_data_4284__fzgx_offset_0[];
extern u8 lbl_3_data_428C__fzgx_offset_0[];
extern u8 lbl_3_data_429C__fzgx_offset_0[];
extern u8 lbl_3_data_42A4__fzgx_offset_0[];
extern u8 lbl_3_data_42B0__fzgx_offset_0[];
extern u8 lbl_3_data_42B8__fzgx_offset_0[];
extern u8 lbl_3_data_42C0__fzgx_offset_0[];
extern u8 lbl_3_data_42CC__fzgx_offset_0[];
extern u8 lbl_3_data_42D4__fzgx_offset_0[];
extern u8 lbl_3_data_42DC__fzgx_offset_0[];
extern u8 lbl_3_data_42E8__fzgx_offset_0[];
extern u8 lbl_3_data_42F0__fzgx_offset_0[];
extern u8 lbl_3_data_42F8__fzgx_offset_0[];
extern u8 lbl_3_data_4304__fzgx_offset_0[];
extern u8 lbl_3_data_4308__fzgx_offset_0[];
extern u8 lbl_3_data_430C__fzgx_offset_0[];
extern u8 lbl_3_data_4310__fzgx_offset_0[];
extern u8 lbl_3_data_4320__fzgx_offset_0[];
extern u8 lbl_3_data_4340__fzgx_offset_0[];
extern u8 lbl_3_data_4350__fzgx_offset_0[];
extern u8 lbl_3_data_436C__fzgx_offset_0[];
extern u8 lbl_3_data_4378__fzgx_offset_0[];
extern u8 lbl_3_data_4394__fzgx_offset_0[];
extern u8 lbl_3_data_43A0__fzgx_offset_0[];
extern u8 lbl_3_data_43BC__fzgx_offset_0[];
extern u8 lbl_3_data_43E4__fzgx_offset_0[];
extern u8 lbl_3_data_4408__fzgx_offset_0[];
extern u8 lbl_3_data_4440__fzgx_offset_0[];
extern u8 lbl_3_data_4470__fzgx_offset_0[];
extern u8 lbl_3_data_4488__fzgx_offset_0[];
extern u8 lbl_3_data_44A8__fzgx_offset_0[];
extern u8 lbl_3_data_44C8__fzgx_offset_0[];
extern u8 lbl_3_data_44EC__fzgx_offset_0[];
extern u8 lbl_3_data_44F4__fzgx_offset_0[];
extern u8 lbl_3_data_4500__fzgx_offset_0[];
extern u8 lbl_3_data_4510__fzgx_offset_0[];
extern u8 lbl_3_data_4524__fzgx_offset_0[];
extern u8 lbl_3_data_4530__fzgx_offset_0[];
extern u8 lbl_3_data_4540__fzgx_offset_0[];
extern u8 lbl_3_data_4564__fzgx_offset_0[];
extern u8 lbl_3_data_4590__fzgx_offset_0[];
extern u8 lbl_3_data_45A4__fzgx_offset_0[];
extern u8 lbl_3_data_45C0__fzgx_offset_0[];
extern u8 lbl_3_data_45D0__fzgx_offset_0[];
extern u8 lbl_3_data_45DC__fzgx_offset_0[];
extern u8 lbl_3_data_45F0__fzgx_offset_0[];
extern u8 lbl_3_data_460C__fzgx_offset_0[];
extern u8 lbl_3_data_4630__fzgx_offset_0[];
extern u8 lbl_3_data_463C__fzgx_offset_0[];
extern s32 fn_1_F965C(s16 arg0);
extern s32 fn_1_F9028(s16 arg0);
extern char *fn_1_F8DC4(s16 index0, s16 index1, void *arg0);
extern char *fn_1_F8E30(s16 index, s16 category, char *buffer);
extern size_t strlen(const char *str);
extern f32 fn_1_4B040(const char *text);
extern s16 lbl_3_bss_20844;
extern void fn_1_49410(void);
extern void fn_1_495FC(void);
extern void fn_1_495B0(u32 value);
extern void fn_1_4965C(u8 value);
extern void fn_1_495C8(u8 value);
extern void fn_1_4955C(f32 value1, f32 value2);
extern void fn_1_496FC(f32 value1, f32 value2);
extern void fn_1_4954C(f32 value);
extern void fn_1_49738(void *value);
extern void fn_1_495A0(f32 value);
extern char *fn_1_14FEAC(s16 arg0, s16 arg1, s16 arg2, char *out, s16 arg4);
extern void fn_1_494DC(s16 index);
extern void fn_1_4962C(void);
extern sptr fn_1_14EE00(s16 arg0, void *arg1, s16 arg2);
extern s16 fn_1_14EF40(s16 arg0, s16 arg1, s16 arg2);
extern void *fn_1_14F6F8(s16 arg0, s16 arg1, s16 arg2, void *out);
extern void fn_1_136714(f32 arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, void* arg7);
extern void fn_1_51914(const FontDrawPacket *src);
extern void fn_1_51564(u16 first, u16 second, u16 third, u16 fourth, u16 fifth, u16 sixth);
extern void fn_1_5158C(FontDrawPacket *packet, u32 color, s16 x, s16 y);
extern void fn_1_51990(void *obj);
extern void fn_1_13EF64(u32, u32, u32, char *, u32, fn_3_1C278_Fn3_1C278_Rgba *, void *, f32);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern void fn_1_50164(FontDrawPacket *packet, f32 a, f32 b, f32 c, f32 d);
extern void fn_1_49590(f32 value);
extern void fn_1_4966C(f32 value1, f32 value2);
extern void fn_3_240DC(void *arg0, void *arg1);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_8006F038(Vec3 *arg0, Vec3 *arg1, s16 arg2);
extern void lbl_8006DCDC(void);
extern void lbl_8006DCA4(void);
extern void lbl_8006E0B4(f32 x, f32 y, f32 z);
extern void fn_1_F7870(void *value);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_y(s32);
extern void fn_3_1F81C(void);
extern void fn_1_55FF0(f32 scale);
extern s16 fn_1_14F118(s16 value, s16 table);
extern void fn_1_14DE80(void *parts, void **out1, void **out2, s16 index, f32 alpha);
extern void fn_1_14E054(void *parts, void *color, s16 index, f32 alpha);
extern void fn_1_14E198(void *parts, void *color, s16 index, f32 alpha);
extern const f32 lbl_3_rodata_990;
extern u32 fn_1_56018(s32 enable);
extern void lbl_8006D784(void *);
extern void fn_1_560F0(s32 index, void *mtx);
extern void fn_80072558(void);
extern void fn_1_55210(void *value);
extern u32 lbl_3_bss_7EC04;
extern void lbl_8006DB74(void*);
extern void fn_1_151BDC(void *data);
extern void fn_1_14DEA4(void *parts, void **out1, void **out2, s16 index, f32 alpha);
extern void lbl_8006DAEC(void);
extern void fn_1_14E078(void *parts, void *part, s16 index, f32 alpha);
extern void lbl_8006DB30(void);
extern void fn_1_14E1BC(void *parts, void *part, s16 index, f32 alpha);
extern void lbl_8006DBAC(Vec3 *);
extern void fn_1_FCFA4(void *arg0);
extern void fn_1_14E2DC(void *parts, s16 index, f32 alpha);
extern void fn_1_50190(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5);
extern s32 fn_3_1FF7C(void);
extern void fn_3_26A34(s16 x, s16 y, s16 z);
extern void fn_1_8D1EC(void *, void *, void *);
extern void fn_1_49748(f32 value);
extern void *fn_1_14EEC4(s16 index, void *obj, s16 subindex);
extern char * fn_1_14EA74(s16 arg0, char *arg1, s16 arg2);
extern f32 fn_1_A6FE8(void);
extern s32 fn_3_1EFE4(void);
extern u32 lbl_801A66C0[1];
extern void fn_3_2A2F8(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4);
extern void fn_3_225F8(s32 arg0, s32 arg1, s32 arg2);
extern void fn_1_54278(u32 arg0, u32 arg1);
extern void fn_1_5428C(f32 value);
extern void fn_1_53BD8(u8 *color, f32 a, f32 b, f32 c, f32 d, f32 e);
extern void fn_1_870BC(Car *car, s8 a, sptr b, s16 c, u8 d, f32 x);
extern void fn_1_5621C(f32 r, f32 g, f32 b, f32 a);
extern void lbl_8006D7DC(void*);
extern void lbl_8006DFE8(void *mtx);
extern void lbl_8006E14C(f32 scale);
extern s32 fn_3_1EC2C(void);
extern void fn_3_23724(s16 arg0, s16 arg1, s16 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
extern void fn_3_21300(s16 arg0, s16 arg1, s16 arg2);
extern u32 fn_1_151E20(u32 value, s16 index);
extern void fn_1_A9868(void);
extern void fn_1_AA538(void);
extern void fn_1_4E0F4(void);
extern s32 lbl_3_bss_24370;
extern int sprintf(char *s, const char *format, ...);
extern u8 fn_1_B7C00(void);
extern void lbl_8006E0A4(void *);
extern char *lbl_1_data_21078[];
extern char *lbl_1_data_212A8[];
extern s16 fn_1_12C930(s16 arg0);
extern void fn_1_151E74(u32 *value, s16 index, int byte);
extern void fn_3_268D0(fn_3_268D0_CustomizeObject *self);
extern s32 fn_1_F7EDC(s16 value);
extern s32 fn_1_F7C48(s16 arg);
extern s16 fn_1_8D640(s16 index);
extern s32 fn_3_20374(struct fn_3_20374_Arg0 *arg0);
extern void fn_3_278F8(s16 x, s16 y, s16 z, s16 value, s16 id, s16 enabled, s16 level, s16 special, u32 icon, s16 left, s16 right);
extern s32 fn_3_20B3C(s16 *arg0);
extern void fn_3_1D338(s16 kind);
extern f64 __fabs(f64);
extern void fn_1_50A90(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
extern void fn_80077B04(f32 value);
extern void fn_3_2C290(fn_3_2C290_Arg *arg0);
extern s16 fn_1_F22E4(s32 arg);
extern void fn_1_7B558(s32 arg0, sptr arg1, u32 x, u32 y, u32 w, u32 h, f32 scale);
extern void fn_1_553C4(void *value, s32 index);

typedef struct {
    s16 name;
    u8 pad_2[14];
} fn_3_1C278_Fn3_1C278_Entry;
#pragma section code_type ".fzgxpool"
void fzgx_pool_fn_3_1C278(f32 *out);
void fzgx_pool_fn_3_1C278_colors(fn_3_1C278_Fn3_1C278_Rgba *c);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_3_1C8D0_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_3_1C8D0_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_1C8D0_fzgx_pool_prime3(void);
#pragma section code_type ".text"
#define SWAP_KIND(v) \
    switch (v) { \
    case 0: kind = 1; break; \
    case 1: kind = 1; break; \
    case 2: kind = 3; break; \
    case 3: kind = 5; break; \
    case 4: kind = 7; break; \
    case 5: kind = 9; break; \
    }
#define BAR(IMG, X, Y, Z, FLAGS) \
    packet = (*(fn_3_1C8D0_Fn3_1C278_Packet *)&lbl_1_rodata_26F8); \
    packet.image = IMG; \
    packet.x = X; \
    packet.y = Y; \
    packet.z = Z; \
    packet.flags = FLAGS; \
    if (color != NULL) { \
        packet.color_ptr = color; \
        packet.flags |= 0x04000000; \
    } \
    packet.alpha = alpha; \
    fn_1_4F734((FontDrawPacket *)&packet);
#undef SWAP_KIND
#undef BAR
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_3_1D338_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_3_1D338_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_1D338_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_3_1D338_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_1D338_fzgx_pool_prime5(void);

__declspec(section ".fzgxpool") void fn_3_1D338_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_1D338_fzgx_pool_prime7(void);






__declspec(section ".fzgxpool") void fn_3_1D338_fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_1D338_fzgx_pool_prime9(void);
#pragma section code_type ".text"
#define SETUP_SPRITE(id, xv, yv, zv)                                          \
    do {                                                                      \
        sprite = *(struct fn_3_1D338_sprite *)&lbl_1_rodata_26F8;                                           \
        sprite.unk0 = id;                                                   \
        sprite.x = xv;                                                      \
        sprite.y = yv;                                                      \
        sprite.z = zv;                                                      \
        sprite.unk30 = 10;                                                    \
        if (!fn_1_A5DC4()) {                                                  \
            sprite.draw = (void (*)(void *, void *))fn_3_2406C;                                         \
            sprite.unk30 |= 0x04000000;                                       \
        }                                                                     \
    } while (0)
#define SET_COLOR()                                                           \
    do {                                                                      \
        v = lbl_8006D188((16384.0f + 65536.0f *                          \
            (lbl_801A66A8 % 60) / 60.0f));                          \
        sprite.color[0] = 40.0f + (40.0f * v);                                          \
        v = lbl_8006D188((16384.0f + 65536.0f *                          \
            (lbl_801A66A8 % 60) / 60.0f));                          \
        sprite.color[1] = 80.0f + (80.0f * v);                                          \
        v = lbl_8006D188((16384.0f + 65536.0f *                          \
            (lbl_801A66A8 % 60) / 60.0f));                          \
        sprite.color[2] = 80.0f + (80.0f * v);                                          \
    } while (0)
inline f32 fn_3_1D338_operand(f32 right, f32 left);
void fn_3_1D338(s16 kind);
#undef SETUP_SPRITE
#undef SET_COLOR
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_3_1EC2C_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_3_1EC2C_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_1EC2C_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_3_1EC2C_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_1EC2C_fzgx_pool_prime5(void);

__declspec(section ".fzgxpool") void fn_3_1EC2C_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_1EC2C_fzgx_pool_prime7(void);

__declspec(section ".fzgxpool") void fn_3_1EC2C_fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_1EC2C_fzgx_pool_prime9(void);
#pragma section code_type ".text"
typedef struct Bss20 {
    u8 pad_0[0xC2];
    s16 unk_C2;
} Bss20;
typedef struct Entry7E6F0 {
    s16 unk_0;
    s16 unk_2;
    u8 pad_4[0xC];
} Entry7E6F0;
typedef struct BssA2468 {
    u32 unk_0;
    fn_3_1EC2C_Vec3 unk_4;
    fn_3_1EC2C_Vec3 unk_10;
} BssA2468;
inline void set_eye(void);
inline void set_target(void);
s32 fn_3_1EC2C(void);
#ifndef GAME_MAIN_REL_SHADOWMAP_TYPES_H
#define GAME_MAIN_REL_SHADOWMAP_TYPES_H
#endif  // GAME_MAIN_REL_SHADOWMAP_TYPES_H
#pragma section code_type ".fzgxpool"
void fn_3_1EFE4_fzgx_pool_primer_0(volatile f32 *p, volatile f64 *d); /* volatile: prototype of a function the USA TU defines */
#pragma section code_type ".text"
const u32 fn_3_1EFE4__fzgx_pool_table_4[1] = {0xffffff00};
const u32 fn_3_1EFE4__fzgx_pool_table_8[1] = {0xffff0000};
const u32 fn_3_1EFE4__fzgx_pool_table_C[1] = {0xff000000};
const u32 fn_3_1EFE4__fzgx_pool_table_10[1] = {0x0000ff00};
const u32 fn_3_1EFE4__fzgx_pool_table_14[1] = {0xfff200ff};
const u32 fn_3_1EFE4__fzgx_pool_table_18[1] = {0xffff0000};
#pragma section code_type ".fzgxpool"
void fzgx_pool_primer_1(volatile f32 *p, volatile f64 *d); /* volatile: prototype of a function the USA TU defines */
#pragma section code_type ".text"
const u32 fn_3_1EFE4_fzgx_pool_table_A0[41] = {0x00004a00, 0x00005400, 0x00003800, 0x00003e00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003a00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002e00, 0x00003100, 0x00004f00, 0x00003900, 0x00003d00, 0x00004c00, 0x00003f00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003c00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002f00, 0x00003400, 0x00003600, 0x00004d00, 0x00004600, 0x00004100, 0x00005100, 0x00004e00, 0x00004700, 0x00003b00, 0x00004b00, 0x00004900};
const u32 fn_3_1EFE4__fzgx_pool_table_144[1] = {0xfff200ff};
const u32 fn_3_1EFE4__fzgx_pool_table_148[1] = {0xffff0000};
#pragma section code_type ".fzgxpool"
void fzgx_pool_primer_2(volatile f32 *p, volatile f64 *d); /* volatile: prototype of a function the USA TU defines */
#pragma section code_type ".text"
const u32 fn_3_1EFE4__fzgx_pool_table_158[6] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fzgx_pool_primer_3(volatile f32 *p, volatile f64 *d); /* volatile: prototype of a function the USA TU defines */
#pragma section code_type ".text"
#endif
const f32 fn_3_1EFE4_fzgx_pool_table_200[9] = {0.0f, 10.0f, -5.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
#pragma section code_type ".fzgxpool"
void fn_3_1EFE4_fzgx_pool_primer_4(volatile f32 *p, volatile f64 *d); /* volatile: prototype of a function the USA TU defines */
#pragma section code_type ".text"
s32 fn_3_1EFE4(void);
typedef struct fn_3_1F81C_CustomizeObject fn_3_1F81C_CustomizeObject;
typedef struct {
    u32 object;
} fn_3_1F81C_CustomizeSlot;
typedef struct {
    u8 pad0[8];
    fn_3_1F81C_CustomizeSlot *slot;
} fn_3_1F81C_CustomizeManager;
typedef struct {
    uptr pad0[3];
    fn_3_1F81C_CustomizeManager *manager;
} fn_3_1F81C_CustomizeRoot;
void fn_3_1F81C(void);
struct fn_3_1F958_lbl_1_data_1E5C0 {
 u32 unk_0,unk_4,unk_8; f32 unk_C,unk_10,unk_14;
 u32 unk_18,unk_1C,unk_20,unk_24,unk_28,unk_2C,unk_30;
};
struct fn_3_1F958_lbl_801A66A0 {u32 unk_0;};
struct fn_3_1F958_lbl_1_bss_38460 {uptr pad_0[3]; uptr unk_C;};
inline f32 uint_float(u32 x, f64 bias);
#pragma force_active on
#pragma section code_type ".fzgxpool"
#pragma section code_type ".text"
__declspec(section ".fzgxpool") void fn_3_1F958_fzgx_pool_primer_0(void);
__declspec(section ".fzgxpool") void fn_3_1F958_fzgx_pool_primer_4(void);
__declspec(section ".fzgxpool") void fn_3_1F958_fzgx_pool_primer_98(void);
__declspec(section ".fzgxpool") void fzgx_pool_primer_a0(void);
__declspec(section ".fzgxpool") void fn_3_1F958_fzgx_pool_primer_188(void);
__declspec(section ".fzgxpool") void fn_3_1F958_fzgx_pool_primer_18c(void);
__declspec(section ".fzgxpool") void fn_3_1F958_fzgx_pool_primer_1d0(void);
__declspec(section ".fzgxpool") void fzgx_pool_primer_1d4(void);
__declspec(section ".fzgxpool") void fn_3_1F958_fzgx_pool_primer_1f8(void);
__declspec(section ".fzgxpool") void fzgx_pool_primer_200(void);
__declspec(section ".fzgxpool") void fzgx_pool_primer_224(void);
__declspec(section ".fzgxpool") void fzgx_pool_primer_228(void);
__declspec(section ".fzgxpool") void fzgx_pool_primer_22c(void);
__declspec(section ".fzgxpool") void fzgx_pool_primer_230(void);
#pragma force_active reset
int fn_3_1F958(void);
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_3_1FF7C_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_3_1FF7C_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_1FF7C_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_3_1FF7C_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_1FF7C_fzgx_pool_prime5(void);

__declspec(section ".fzgxpool") void fn_3_1FF7C_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_1FF7C_fzgx_pool_prime7(void);

__declspec(section ".fzgxpool") void fn_3_1FF7C_fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_1FF7C_fzgx_pool_prime9(void);

__declspec(section ".fzgxpool") void fn_3_1FF7C_fzgx_pool_keep10(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_1FF7C_fzgx_pool_prime11(void);

__declspec(section ".fzgxpool") void fn_3_1FF7C_fzgx_pool_keep12(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_1FF7C_fzgx_pool_prime13(void);

__declspec(section ".fzgxpool") void fn_3_1FF7C_fzgx_pool_keep14(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_1FF7C_fzgx_pool_prime15(void);
#pragma section code_type ".text"
struct fn_3_1FF7C_Bss38460 {
    uptr pad_0[3];
    u8 *unk_C;
};
s32 fn_3_1FF7C(void);
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_3_20374_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_3_20374_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_20374_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_3_20374_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_20374_fzgx_pool_prime5(void);

__declspec(section ".fzgxpool") void fn_3_20374_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_20374_fzgx_pool_prime7(void);

__declspec(section ".fzgxpool") void fn_3_20374_fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_20374_fzgx_pool_prime9(void);

__declspec(section ".fzgxpool") void fn_3_20374_fzgx_pool_keep10(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_20374_fzgx_pool_prime11(void);

__declspec(section ".fzgxpool") void fn_3_20374_fzgx_pool_keep12(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_20374_fzgx_pool_prime13(void);

__declspec(section ".fzgxpool") void fn_3_20374_fzgx_pool_keep14(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_20374_fzgx_pool_prime15(void);

__declspec(section ".fzgxpool") void fn_3_20374_fzgx_pool_keep16(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_20374_fzgx_pool_prime17(void);
#pragma section code_type ".text"
typedef struct { s16 unk_0; u16 pad; u32 unk_4; } Entry;
s32 fn_3_20374(struct fn_3_20374_Arg0 *arg0);
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_3_20748_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_3_20748_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_20748_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_3_20748_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_20748_fzgx_pool_prime5(void);

__declspec(section ".fzgxpool") void fn_3_20748_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_20748_fzgx_pool_prime7(void);

__declspec(section ".fzgxpool") void fn_3_20748_fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_20748_fzgx_pool_prime9(void);

__declspec(section ".fzgxpool") void fn_3_20748_fzgx_pool_keep10(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_20748_fzgx_pool_prime11(void);

__declspec(section ".fzgxpool") void fn_3_20748_fzgx_pool_keep12(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_20748_fzgx_pool_prime13(void);

__declspec(section ".fzgxpool") void fn_3_20748_fzgx_pool_keep14(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_20748_fzgx_pool_prime15(void);

__declspec(section ".fzgxpool") void fn_3_20748_fzgx_pool_keep16(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_20748_fzgx_pool_prime17(void);
#pragma section code_type ".text"
typedef struct { s16 unk_0; u16 pad; u32 unk_4; } fn_3_20748_Entry;
s32 fn_3_20748(struct fn_3_20748_Arg0 *arg0);
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_3_20B3C_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep1(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime2(void);

__declspec(section ".fzgxpool") void fn_3_20B3C_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_20B3C_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep3(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime4(void);

__declspec(section ".fzgxpool") void fn_3_20B3C_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_20B3C_fzgx_pool_prime5(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep5(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime6(void);

__declspec(section ".fzgxpool") void fn_3_20B3C_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_20B3C_fzgx_pool_prime7(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep7(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime8(void);

__declspec(section ".fzgxpool") void fn_3_20B3C_fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"
struct fn_3_20B3C_Bss38460 {
    uptr pad_0[3];
    u8 *unk_C;
};
inline void fn_3_20B3C_model(void);
s32 fn_3_20B3C(s16 *arg0);
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_prime5(void);

__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_prime7(void);

__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_prime9(void);

__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_keep10(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_prime11(void);

__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_keep12(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_prime13(void);

__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_keep14(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_prime15(void);

__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_keep16(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_prime17(void);

__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_keep18(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_prime19(void);

__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_keep20(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_prime21(void);

__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_keep22(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_prime23(void);

__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_keep24(void); /* fzgx-allow: S2 pool primer sink */







__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_keep25(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_keep26(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_keep27(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_keep28(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_keep29(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_21300_fzgx_pool_keep30(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_keep31(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime32(void);
#pragma section code_type ".text"
struct fn_3_21300_Copy88 { u32 a[18]; void *pixels; void *secondary; void (*callback)(void); u32 unk_54; };
struct fn_3_21300_Entry {
    s16 unk_0;
    s16 unk_2;
    f32 unk_4;
    s16 unk_8;
    s16 unk_A;
    u8 pad_C[4];
};
#define PF(off) (*(f32 *)((u8 *)&loc_60 + (off)))
#define PC(off) (*(u8 *)((u8 *)&loc_60 + (off)))
#define DRAW() fn_1_4F734((FontDrawPacket *)&loc_60)
#define RESET() (loc_60 = *(struct fn_3_21300_Copy88 *)&lbl_1_rodata_26F8)
#define CALLBACK() (loc_60.callback = fn_3_2406C)
#define STATE() fn_1_49410(); fn_1_495B0(0x80000000); fn_1_4965C(2); fn_1_4955C(0.5f,0.5f)
#define TEXTSTATE() fn_1_4954C(10.0f); fn_1_49738(fn_3_240DC); fn_1_49748(1.0f)



#define fzgx_pool_data_lbl_3_data_3D50_E40 "%4dkg"
#pragma section code_type ".fzgxpool"
void fzgx_data_layout_lbl_3_data_3D50(void);
#pragma section code_type ".text"
#undef PF
#undef PC
#undef DRAW
#undef RESET
#undef CALLBACK
#undef STATE
#undef TEXTSTATE
#undef fzgx_pool_data_lbl_3_data_3D50_E40
#undef v40
#undef v41
#undef v42
#undef v59
struct fn_3_225F8_Copy88 { u32 a[18]; void *pixels; void *secondary; void (*callback)(void); u32 unk_54; };
struct fn_3_225F8_lbl_3_rodata_768 {
    u8 pad_0[0x28]; f32 unk_28;
    u8 pad_2C[0x20]; f32 unk_4C;
    u8 pad_50[0x24]; f32 unk_74; f32 unk_78;
    u8 pad_7C[0x10]; f32 unk_8C;
    u8 pad_90[0x8]; f64 unk_98;
    u8 pad_A0[0xD0]; f32 unk_170;
    u8 pad_174[0x14]; f32 unk_188; f32 unk_18C;
    u8 pad_190[0x8]; f32 unk_198;
    u8 pad_19C[0x10]; f32 unk_1AC; f32 unk_1B0; f32 unk_1B4;
    f32 unk_1B8; f32 unk_1BC;
    u8 pad_1C0[0x38]; f64 unk_1F8;
    u8 pad_200[0x28]; f32 unk_228; f32 unk_22C;
    u8 pad_230[0x11C]; f32 unk_34C;
    u8 pad_350[0x4]; f32 unk_354; f32 unk_358;
    u8 pad_35C[0x4]; f32 unk_360; f32 unk_364; f32 unk_368;
    f32 unk_36C; f32 unk_370; f32 unk_374; f32 unk_378; f32 unk_37C;
    u32 unk_380; u32 unk_384; u32 unk_388; u32 unk_38C;
    f32 unk_390; f32 unk_394; f32 unk_398;
};
#define PF(off) (*(f32 *)((u8 *)&loc_54 + (off)))
#define PB(off) (*((u8 *)&loc_54 + (off)))
#define PP(off) (*(void **)((u8 *)&loc_54 + (off)))
#define RESET_PACKET() (loc_54 = *(struct fn_3_225F8_Copy88 *)&lbl_1_rodata_26F8)
#define R p_lbl_3_rodata_768
const u32 fn_3_225F8__fzgx_pool_fn_3_225F8_pad0[10] = { 0x3F333333, 0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000, 0x3EEAAAAB, 0x438E0000, 0x43A48000 };
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime28(void);
#pragma section code_type ".text"
const u32 fn_3_225F8__fzgx_pool_fn_3_225F8_pad2C[8] = { 0x3F6AAAAB, 0x43B40000, 0x3F0AAAAB, 0x43DC8000, 0x43A60000, 0x43AC8000, 0x43B30000, 0x3EF99999 };
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime4C(void);
#pragma section code_type ".text"
const u32 fn_3_225F8__fzgx_pool_fn_3_225F8_pad50[9] = { 0x43A58000, 0x43B38000, 0x43A00000, 0x43B50000, 0x43480000, 0x43A18000, 0x43BE8000, 0x41500000, 0x3C008081 };
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime74(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime78(void);
#pragma section code_type ".text"
const u32 fn_3_225F8__fzgx_pool_fn_3_225F8_pad7C[4] = { 0x3E189899, 0x3E048485, 0x43040000, 0x43160000 };
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime8C(void);
#pragma section code_type ".text"
const u32 fn_3_225F8__fzgx_pool_fn_3_225F8_pad90[2] = { 0x3E99999A, 0x00000000 };
#pragma section code_type ".fzgxpool"
f64 fzgx_fn_3_225F8_prime98(void);
#pragma section code_type ".text"
const u32 fn_3_225F8__fzgx_pool_fn_3_225F8_padA0[52] = { 0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000, 0x43BE0000, 0x43A70000, 0x3ED00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000 };
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime170(void);
#pragma section code_type ".text"
const u32 fn_3_225F8__fzgx_pool_fn_3_225F8_pad174[5] = { 0x44200000, 0x42780000, 0x3FABABAC, 0x41000000, 0x3E000000 };
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime188(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime18C(void);
#pragma section code_type ".text"
const u32 fn_3_225F8__fzgx_pool_fn_3_225F8_pad190[2] = { 0x43570000, 0x40400000 };
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime198(void);
#pragma section code_type ".text"
const u32 fn_3_225F8__fzgx_pool_fn_3_225F8_pad19C[4] = { 0x42B40000, 0x43700000, 0x42300000, 0x42B3CCCD };
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime1AC(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime1B0(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime1B4(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime1B8(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime1BC(void);
#pragma section code_type ".text"
const u32 fn_3_225F8__fzgx_pool_fn_3_225F8_pad1C0[14] = { 0x43E60000, 0x3F2AAAAB, 0x3F1B9B9C, 0xC0400000, 0x00000000, 0x3F1E9E9F, 0x3F018182, 0x43580000, 0x3E4CCCCD, 0x430C0000, 0x437A0000, 0x43C80000, 0x44098000, 0x3EEEEEEF }; /* fzgx-allow: A1 retail pool bytes */
#pragma section code_type ".fzgxpool"
f64 fzgx_fn_3_225F8_prime1F8(void);
#pragma section code_type ".text"
const u32 fn_3_225F8__fzgx_pool_fn_3_225F8_pad200[10] = { 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xBF000000 }; /* fzgx-allow: A1 retail pool bytes */
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime228(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime22C(void);
#pragma section code_type ".text"
const u32 fn_3_225F8__fzgx_pool_fn_3_225F8_pad230[71] = { 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40700000, 0x40600000, 0x3D4CCCCD, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x3E800000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40612121, 0x410CB4B5, 0x4128D8D9, 0x439D8000, 0x40000000, 0x3FA66666, 0x3F19999A, 0x3F20A0A1, 0x3F40C0C1, 0x40666666, 0x41100000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00020001, 0x00000001, 0x00020003, 0x00000000, 0x40A00000, 0xC1700000, 0x00000000, 0x00000000, 0x00000000, 0x40A6C6C7, 0x00000000, 0x00000000, 0xBE58D8D9, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0xFFFF0000, 0x43850000, 0x42F00000 }; /* fzgx-allow: A1 retail pool bytes */
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime34C(void);
#pragma section code_type ".text"
const u32 fn_3_225F8__fzgx_pool_fn_3_225F8_pad350[1] = { 0x432D0000 };
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime354(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime358(void);
#pragma section code_type ".text"
const u32 fn_3_225F8__fzgx_pool_fn_3_225F8_pad35C[1] = { 0x43808000 };
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime360(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime364(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime368(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime36C(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime370(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime374(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime378(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime37C(void);
#pragma section code_type ".text"
const u32 fn_3_225F8__lbl_3_rodata_990__fzgx_offset_158[1] = { 0x00FFFF00 };
const u32 fn_3_225F8__lbl_3_rodata_990__fzgx_offset_15C[1] = { 0x00FFFF00 };
const u32 fn_3_225F8__lbl_3_rodata_990__fzgx_offset_160[1] = { 0x00FF0000 };
const u32 fn_3_225F8__lbl_3_rodata_990__fzgx_offset_164[1] = { 0x00FF0000 };
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime390(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime394(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime398(void);
#pragma section code_type ".text"
#undef PF
#undef PB
#undef PP
#undef RESET_PACKET
#undef R
#undef xHighlight
#undef xAvailable
#undef xOwned
#undef xTens
#undef xOnes
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_3_23524_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_3_23524_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_23524_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_3_23524_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_23524_fzgx_pool_prime5(void);

__declspec(section ".fzgxpool") void fn_3_23524_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_23524_fzgx_pool_prime7(void);

__declspec(section ".fzgxpool") void fn_3_23524_fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_23524_fzgx_pool_prime9(void);

__declspec(section ".fzgxpool") void fn_3_23524_fzgx_pool_keep10(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_23524_fzgx_pool_prime11(void);

__declspec(section ".fzgxpool") void fn_3_23524_fzgx_pool_keep12(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_23524_fzgx_pool_prime13(void);

__declspec(section ".fzgxpool") void fn_3_23524_fzgx_pool_keep14(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_23524_fzgx_pool_prime15(void);

__declspec(section ".fzgxpool") void fn_3_23524_fzgx_pool_keep16(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_23524_fzgx_pool_prime17(void);

__declspec(section ".fzgxpool") void fn_3_23524_fzgx_pool_keep18(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_23524_fzgx_pool_prime19(void);

__declspec(section ".fzgxpool") void fn_3_23524_fzgx_pool_keep20(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_23524_fzgx_pool_prime21(void);

__declspec(section ".fzgxpool") void fn_3_23524_fzgx_pool_keep22(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_23524_fzgx_pool_prime23(void);

__declspec(section ".fzgxpool") void fn_3_23524_fzgx_pool_keep24(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_23524_fzgx_pool_prime25(void);

__declspec(section ".fzgxpool") void fn_3_23524_fzgx_pool_keep26(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_23524_fzgx_pool_prime27(void);
#pragma section code_type ".text"
#define F(off) ((off)==0x74 ? 6.0f : (off)==0x188 ? 1.0f : (off)==0x18c ? 0.5f : (off)==0x1d0 ? 0.0f : (off)==0x22c ? 10.0f : (off)==0x37c ? 16.0f : (off)==0x39c ? -71.0f : (off)==0x3a0 ? 172.0f : 63.0f)
void fn_3_23524(void);
#undef F
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_prime5(void);

__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_prime7(void);

__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_prime9(void);

__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_keep10(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_prime11(void);

__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_keep12(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_prime13(void);

__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_keep14(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_prime15(void);

__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_keep16(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_prime17(void);

__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_keep18(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_prime19(void);

__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_keep20(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_prime21(void);

__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_keep22(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_prime23(void);

__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_keep24(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_prime25(void);

__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_keep26(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_prime27(void);

__declspec(section ".fzgxpool") void fn_3_23724_fzgx_pool_keep28(void); /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"
struct fn_3_23724_Unk88 {
    u32 field00;
    f32 field04;
    f32 field08;
    f32 field0C;
    u32 field10[14];
    void *pixels; void *secondary; void (*callback)(void); u32 unk_54;
};
void fn_3_23724(s16 arg0, s16 arg1, s16 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
#pragma pool_data on
struct fn_3_23A1C_Copy88 {
 u32 id; f32 x,y,z; u8 pad_10[0x1c]; f32 alpha; u32 count;
 u8 pad_34[4]; u8 r,g,b,a; u8 pad_3C[0xc]; void *pixels; void *secondary; void (*callback)(void); u32 unk_54;
};
struct fn_3_23A1C_lbl_3_rodata_768 {
 u8 pad_0[0x98]; f64 unk_98; u8 pad_A0[0xE8]; f32 unk_188;
 u8 pad_18C[0x224]; f32 unk_3B0; u32 unk_3B4; u32 unk_3B8;
 u32 unk_3BC,unk_3C0; f32 unk_3C4; f32 unk_3C8,unk_3CC,unk_3D0,unk_3D4;
};
const u32 fn_3_23A1C_fzgx_pool_table_0[7] = {0x3F333333,0xFFFFFF00,0xFFFF0000,0xFF000000,0x0000FF00,0xFFF200FF,0xFFFF0000};
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_1c(void);
#pragma section code_type ".text"
const u32 fn_3_23A1C__fzgx_pool_table_20[5] = {0x438E0000,0x43A48000,0x42C80000,0x3F6AAAAB,0x43B40000};
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_34(void);
#pragma section code_type ".text"
const u32 fn_3_23A1C__fzgx_pool_table_38[16] = {0x43DC8000,0x43A60000,0x43AC8000,0x43B30000,0x3EF99999,0x43C58000,0x43A58000,0x43B38000,0x43A00000,0x43B50000,0x43480000,0x43A18000,0x43BE8000,0x41500000,0x3C008081,0x40C00000};
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_78(void);
#pragma section code_type ".text"
const u32 fn_3_23A1C__fzgx_pool_table_7c[7] = {0x3E189899,0x3E048485,0x43040000,0x43160000,0x3F4CCCCD,0x3E99999A,0x00000000};
#pragma section code_type ".fzgxpool"
f64 fzgx_pool_primer_98(void);
#pragma section code_type ".text"
const u32 fn_3_23A1C_fzgx_pool_table_a0[56] = {0x00004A00,0x00005400,0x00003800,0x00003E00,0x00003700,0x00005500,0x00003000,0x00003500,0x00003A00,0x00004000,0x00004400,0x00005000,0x00003300,0x00002E00,0x00003100,0x00004F00,0x00003900,0x00003D00,0x00004C00,0x00003F00,0x00004800,0x00005200,0x00004500,0x00005300,0x00003C00,0x00005600,0x00004300,0x00004200,0x00003200,0x00002F00,0x00003400,0x00003600,0x00004D00,0x00004600,0x00004100,0x00005100,0x00004E00,0x00004700,0x00003B00,0x00004B00,0x00004900,0xFFF200FF,0xFFFF0000,0x43BE0000,0x43A70000,0x3ED00000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x43F00000,0x44200000,0x42780000,0x3FABABAC};
#pragma section code_type ".fzgxpool"
f32 fn_3_23A1C_fzgx_pool_primer_180(void);
#pragma section code_type ".text"
const u32 fn_3_23A1C_fzgx_pool_table_184[1] = {0x3E000000};
#pragma section code_type ".fzgxpool"
f32 fn_3_23A1C_fzgx_pool_primer_188(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fn_3_23A1C_fzgx_pool_primer_18c(void);
#pragma section code_type ".text"
const u32 fn_3_23A1C_fzgx_pool_table_190[7] = {0x43570000,0x40400000,0x43340000,0x42B40000,0x43700000,0x42300000,0x42B3CCCD};
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_1ac(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_1b0(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_1b4(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_1b8(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_1bc(void);
#pragma section code_type ".text"
const u32 fn_3_23A1C_fzgx_pool_table_1c0[4] = {0x43E60000,0x3F2AAAAB,0x3F1B9B9C,3225419776u /* -3.0f */};
#pragma section code_type ".fzgxpool"
f32 fn_3_23A1C_fzgx_pool_primer_1d0(void);
#pragma section code_type ".text"
const u32 fn_3_23A1C_fzgx_pool_table_1d4[3] = {0x3F1E9E9F,0x3F018182,0x43580000};
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_1e0(void);
#pragma section code_type ".text"
const u32 fn_3_23A1C__fzgx_pool_table_1e4[5] = {0x430C0000,0x437A0000,0x43C80000,0x44098000,0x3EEEEEEF};
#pragma section code_type ".fzgxpool"
f64 fn_3_23A1C_fzgx_pool_primer_1f8(void);
#pragma section code_type ".text"
const u32 fn_3_23A1C_fzgx_pool_table_200[108] = {0x00000000,0x41200000,3231711232u,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0xBF000000,0x43360B61,0x41200000,0x00000000,0x41200000,3231711232u,0x00000000,0x00000000,0x00000000,0x40700000,0x40600000,0x3D4CCCCD,0x00000000,0x41200000,3231711232u,0x00000000,0x00000000,0x00000000,0x3E800000,0x00000000,0x41200000,3231711232u,0x00000000,0x00000000,0x00000000,0x40612121,0x410CB4B5,0x4128D8D9,0x439D8000,0x40000000,0x3FA66666,0x3F19999A,0x3F20A0A1,0x3F40C0C1,0x40666666,0x41100000,0x00000000,0x41200000,3231711232u,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000003,0x00020001,0x00000001,0x00020003,0x00000000,0x40A00000,3245342720u,0x00000000,0x00000000,0x00000000,0x40A6C6C7,0x00000000,0x00000000,0xBE58D8D9,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00FFFF00,0x00FFFF00,0x00FF0000,0x00FF0000,0x00FF0000,0x00FF0000,0xFFFF0000,0x43850000,0x42F00000,0x4408C000,0x432D0000,0x41B80000,0x435F0000,0x43808000,0x41A00000,0x41400000,0x42878000,0x40200000,0x3EB33333,0x3E19999A,0x41300000,0x41800000,0x00FFFF00,0x00FFFF00,0x00FF0000,0x00FF0000,0x438F0000,0x43190000,0x438A8000,0xC28E0000,0x432C0000,0x427C0000,0x40800000,0x41C00000};
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_3b0(void);
#pragma section code_type ".text"
const volatile u32 fn_3_23A1C__fzgx_pool_table_3b4[1] = {0x00170018}; /* volatile: pool word load */
const volatile u32 fn_3_23A1C__fzgx_pool_table_3b8[1] = {0x0019001F}; /* volatile: pool word load */
const volatile u32 fn_3_23A1C__fzgx_pool_table_3bc[1] = {0xFFFFFF00}; /* volatile: pool word load */
const volatile u32 fn_3_23A1C__fzgx_pool_table_3c0[1] = {0xFFFF0000}; /* volatile: pool word load */
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_3c4(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_3c8(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_3cc(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_3d0(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_3d4(void);
#pragma section code_type ".text"
void fn_3_2406C(void);
void fn_3_240A4(void);
void fn_3_240DC(void *arg0, void *arg1);
struct fn_3_24138_Color { u8 r, g, b, a; };
struct fn_3_24138_Copy88 {
    u32 id;
    f32 x, y, z, scale_x, scale_y;
    u32 unk_18[5];
    f32 alpha;
    u32 flags;
    u32 unk_34;
    struct fn_3_24138_Color color;
    u32 unk_3C[3];
    void *pixels; void *secondary; void (*callback)(void); u32 unk_54;
};
#pragma section code_type ".fzgxpool"
#pragma section code_type ".text"
inline void fn_3_24138_print_weight(const char *format, const s32 *value);
struct fn_3_24BC0_Copy88 { u32 a[18]; void *pixels; void *secondary; void (*callback)(void); u32 unk_54; };
struct fn_3_24BC0_Copy176 { u32 a[44]; };
const u32 fn_3_24BC0__fzgx_pool_lbl_3_rodata_768[38] = {0x3F333333,0xFFFFFF00,0xFFFF0000,0xFF000000,0x0000FF00,0xFFF200FF,0xFFFF0000,0x3EEAAAAB,0x438E0000,0x43A48000,0x42C80000,0x3F6AAAAB,0x43B40000,0x3F0AAAAB,0x43DC8000,0x43A60000,0x43AC8000,0x43B30000,0x3EF99999,0x43C58000,0x43A58000,0x43B38000,0x43A00000,0x43B50000,0x43480000,0x43A18000,0x43BE8000,0x41500000,0x3C008081,0x40C00000,0x40E00000,0x3E189899,0x3E048485,0x43040000,0x43160000,0x3F4CCCCD,0x3E99999A,0x00000000};
#pragma section code_type ".fzgxpool"
f64 fzgx_pool_98(void);
const u32 fn_3_24BC0__fzgx_pool_pool_a0[58] = {0x00004A00,0x00005400,0x00003800,0x00003E00,0x00003700,0x00005500,0x00003000,0x00003500,0x00003A00,0x00004000,0x00004400,0x00005000,0x00003300,0x00002E00,0x00003100,0x00004F00,0x00003900,0x00003D00,0x00004C00,0x00003F00,0x00004800,0x00005200,0x00004500,0x00005300,0x00003C00,0x00005600,0x00004300,0x00004200,0x00003200,0x00002F00,0x00003400,0x00003600,0x00004D00,0x00004600,0x00004100,0x00005100,0x00004E00,0x00004700,0x00003B00,0x00004B00,0x00004900,0xFFF200FF,0xFFFF0000,0x43BE0000,0x43A70000,0x3ED00000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x43F00000,0x44200000,0x42780000,0x3FABABAC,0x41000000,0x3E000000};
f32 fzgx_pool_188(void);
const u32 fn_3_24BC0__fzgx_pool_pool_18c[134] = {0x3F000000,0x43570000,0x40400000,0x43340000,0x42B40000,0x43700000,0x42300000,0x42B3CCCD,0x42200000,0x46800000,0x47800000,0x42700000,0x42A00000,0x43E60000,0x3F2AAAAB,0x3F1B9B9C,3225419776U,0x00000000,0x3F1E9E9F,0x3F018182,0x43580000,0x3E4CCCCD,0x430C0000,0x437A0000,0x43C80000,0x44098000,0x3EEEEEEF,0x43300000,0x00000000,0x00000000,0x41200000,3231711232U,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0xBF000000,0x43360B61,0x41200000,0x00000000,0x41200000,3231711232U,0x00000000,0x00000000,0x00000000,0x40700000,0x40600000,0x3D4CCCCD,0x00000000,0x41200000,3231711232U,0x00000000,0x00000000,0x00000000,0x3E800000,0x00000000,0x41200000,3231711232U,0x00000000,0x00000000,0x00000000,0x40612121,0x410CB4B5,0x4128D8D9,0x439D8000,0x40000000,0x3FA66666,0x3F19999A,0x3F20A0A1,0x3F40C0C1,0x40666666,0x41100000,0x00000000,0x41200000,3231711232U,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000003,0x00020001,0x00000001,0x00020003,0x00000000,0x40A00000,3245342720U,0x00000000,0x00000000,0x00000000,0x40A6C6C7,0x00000000,0x00000000,0xBE58D8D9,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00FFFF00,0x00FFFF00,0x00FF0000,0x00FF0000,0x00FF0000,0x00FF0000,0xFFFF0000,0x43850000,0x42F00000,0x4408C000,0x432D0000,0x41B80000,0x435F0000,0x43808000,0x41A00000,0x41400000,0x42878000,0x40200000,0x3EB33333,0x3E19999A,0x41300000,0x41800000,0x00FFFF00,0x00FFFF00,0x00FF0000,0x00FF0000,0x438F0000,0x43190000,0x438A8000,0xC28E0000,0x432C0000};
f32 fzgx_pool_3a4(void);
const u32 fn_3_24BC0__fzgx_pool_pool_3a8[31] = {0x40800000,0x41C00000,0x40A00000,0x00170018,0x0019001F,0xFFFFFF00,0xFFFF0000,0x3DCCCCCD,0x42FE0000,3221225472U,0x41700000,0x3ED55555,0x19FF1900,0x19FF1900,0x19FF1900,0x00FFFF00,0x00FFFF00,0xFFFF0000,0x43210000,0x438B0000,0x43380000,0x423C0000,0x43450000,0x43868000,0x43350000,0x43180000,0x43948000,0x42090000,0x42180000,0x43460000,0x438A0000};
const u32 fn_3_24BC0__fzgx_pool_pool_424[1] = {0x00FFFF00};
const u32 fn_3_24BC0__fzgx_pool_pool_428[1] = {0x00FFFF00};
const u32 fn_3_24BC0__fzgx_pool_pool_42c[1] = {0x00FFFF00};
const u32 fn_3_24BC0__fzgx_pool_pool_430[1] = {0x00FFFF00};
const struct fn_3_24BC0_Copy176 fn_3_24BC0__fzgx_pool_pool_434 = {{0x00006500,0x00006D00,0x00008000,0x00005800,0x00006900,0x00007500,0x00006400,0x00007400,0x00006300,0x00006C00,0x00005A00,0x00006E00,0x00008200,0x00006B00,0x00007900,0x00006800,0x00006A00,0x00005900,0x00006F00,0x00005700,0x00007200,0x00007E00,0x00007300,0x00007100,0x00005B00,0x00008100,0x00006200,0x00007A00,0x00005D00,0x00007C00,0x00005C00,0x00006100,0x00006000,0x00005E00,0x00007F00,0x00005F00,0x00007700,0x00007000,0x00007600,0x00007800,0x00007D00,0x00006700,0x00007B00,0x00006600}};
const u32 fn_3_24BC0__fzgx_pool_pool_4e4[1] = {0x00FFFF00};
const u32 fn_3_24BC0__fzgx_pool_pool_4e8[1] = {0x00FFFF00};
const u32 fn_3_24BC0__fzgx_pool_pool_4ec[1] = {0x00FFFF00};
f32 fzgx_pool_4f0(void);
f32 fzgx_pool_4f4(void);
f32 fzgx_pool_4f8(void);
f32 fzgx_pool_4fc(void);
f32 fzgx_pool_500(void);
#pragma section code_type ".text"
#define PF(n) (*(f32 *)&packet.a[(n)/4])
#define PW(n) (packet.a[(n)/4])
#define RF(n) (*(f32 *)(p_lbl_3_rodata_768+(n)))
#define RW(n) (*(u32 *)(p_lbl_3_rodata_768+(n)))
inline f32 fn_3_24BC0_float(s16 value);
inline s32 fn_3_24BC0_number(s16 arg);
inline void fn_3_24BC0_digits(FontDrawPacket *packet, u32 code, s32 number, int tens);
#undef PF
#undef PW
#undef RF
#undef RW
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_prime1(fn_3_255DC_Rgba *o);

__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_prime3(fn_3_255DC_Rgba *o);

__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_prime5(fn_3_255DC_Rgba *o);

__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_prime7(fn_3_255DC_Rgba *o);

__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_prime9(fn_3_255DC_Rgba *o);

__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_keep10(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_prime11(fn_3_255DC_Rgba *o);

__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_keep12(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_prime13(fn_3_255DC_Rgba *o);

__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_keep14(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_prime15(fn_3_255DC_Rgba *o);

__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_keep16(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_prime17(fn_3_255DC_Rgba *o);

__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_keep18(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_prime19(fn_3_255DC_Rgba *o);

__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_keep20(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_prime21(fn_3_255DC_Rgba *o);

__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_keep22(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_prime23(fn_3_255DC_Rgba *o);

__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_keep24(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_prime25(fn_3_255DC_Rgba *o);

__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_keep26(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_prime27(fn_3_255DC_Rgba *o);

__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_keep28(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_prime29(fn_3_255DC_Rgba *o);

__declspec(section ".fzgxpool") void fzgx_pool_keep30(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime31(fn_3_255DC_Rgba *o);

__declspec(section ".fzgxpool") void fzgx_pool_keep32(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime33(fn_3_255DC_Rgba *o);

__declspec(section ".fzgxpool") void fzgx_pool_keep34(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime35(fn_3_255DC_Rgba *o);

__declspec(section ".fzgxpool") void fzgx_pool_keep36(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime37(fn_3_255DC_Rgba *o);

__declspec(section ".fzgxpool") void fzgx_pool_keep38(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime39(fn_3_255DC_Rgba *o);

__declspec(section ".fzgxpool") void fn_3_255DC_fzgx_pool_keep40(void); /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"
typedef struct {
    u8 id;
    u8 pad_1[3];
    u32 object[1];
} CustomizePart;
typedef struct {
    s16 count;
    s16 items[26];
} CustomizeChoices;
typedef struct {
    CustomizePart parts[3];
    s16 category;
    s16 variants[3];
    CustomizeChoices choices[3];
    s16 index;
    s16 scroll;
    u8 pad_C6[8];
    s16 machine;
} CustomizePanel;
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))
void fn_3_255DC(void);
#undef CLAMP
typedef union Color {
    u8 bytes[4];
    u32 word;
} Color;
#ifdef __MWERKS__
#define FN_3_268D0_POOL(table, i, obj) (table)[i]
#else
#define FN_3_268D0_POOL(table, i, obj) (obj)
#endif
#pragma section code_type ".fzgxpool"

__declspec(section ".fzgxpool") void fn_3_26A34_fzgx_pool_keep1(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_26A34_fzgx_pool_prime2(void);

__declspec(section ".fzgxpool") void fn_3_26A34_fzgx_pool_keep3(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_26A34_fzgx_pool_prime4(void);

__declspec(section ".fzgxpool") void fn_3_26A34_fzgx_pool_keep5(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_26A34_fzgx_pool_prime6(void);

__declspec(section ".fzgxpool") void fn_3_26A34_fzgx_pool_keep7(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_26A34_fzgx_pool_prime8(void);

__declspec(section ".fzgxpool") void fn_3_26A34_fzgx_pool_keep9(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_26A34_fzgx_pool_prime10(void);

__declspec(section ".fzgxpool") void fn_3_26A34_fzgx_pool_keep11(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_26A34_fzgx_pool_prime12(void);

__declspec(section ".fzgxpool") void fn_3_26A34_fzgx_pool_keep13(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_26A34_fzgx_pool_prime14(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep15(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime16(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep17(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime18(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep19(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime20(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep21(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime22(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep23(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime24(void);

__declspec(section ".fzgxpool") void fn_3_26A34_fzgx_pool_keep25(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime26(void);

__declspec(section ".fzgxpool") void fn_3_26A34_fzgx_pool_keep27(void); /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"
typedef struct fn_3_26A34_Rgba {
    u8 r, g, b, a;
} fn_3_26A34_Rgba;
struct Sig_fn_1_8D1EC_fn_1_8D210_car;
#ifdef __MWERKS__
#define FN_3_273F4_POOL(p, m) (p)->m
#else
extern const f32 lbl_3_rodata_994;
extern const f32 lbl_3_rodata_B80;
#define FN_3_273F4_POOL(p, m) FN_3_273F4_POOL_##m
#define FN_3_273F4_POOL_unk_1C lbl_3_rodata_784
#define FN_3_273F4_POOL_unk_60 lbl_3_rodata_7C8
#define FN_3_273F4_POOL_unk_180 lbl_3_rodata_8E8
#define FN_3_273F4_POOL_unk_188 ((const f32 *)&lbl_3_rodata_8F0)[0]
#define FN_3_273F4_POOL_unk_1D0 ((const f32 *)&lbl_3_rodata_8F0)[18]
#define FN_3_273F4_POOL_unk_22C lbl_3_rodata_994
#define FN_3_273F4_POOL_unk_37C lbl_3_rodata_AE4
#define FN_3_273F4_POOL_unk_3F4 lbl_3_rodata_B5C
#define FN_3_273F4_POOL_unk_404 lbl_3_rodata_B6C
#define FN_3_273F4_POOL_unk_418 lbl_3_rodata_B80
#define FN_3_273F4_POOL_unk_514 lbl_3_rodata_C7C
#define FN_3_273F4_POOL_unk_51C lbl_3_rodata_C84
#define FN_3_273F4_POOL_unk_544 lbl_3_rodata_CAC
#define FN_3_273F4_POOL_unk_564 lbl_3_rodata_CCC
#define FN_3_273F4_POOL_unk_59C lbl_3_rodata_D04
#define FN_3_273F4_POOL_unk_5A0 lbl_3_rodata_D08
#define FN_3_273F4_POOL_unk_5A4 lbl_3_rodata_D0C
#define FN_3_273F4_POOL_unk_5A8 lbl_3_rodata_D10
#define FN_3_273F4_POOL_unk_5AC lbl_3_rodata_D14
#define FN_3_273F4_POOL_unk_5B0 lbl_3_rodata_D18
#define FN_3_273F4_POOL_unk_5B4 lbl_3_rodata_D1C
#define FN_3_273F4_POOL_unk_5B8 lbl_3_rodata_D20
#define FN_3_273F4_POOL_unk_5BC lbl_3_rodata_D24
#define FN_3_273F4_POOL_unk_5C0 lbl_3_rodata_D28
#define FN_3_273F4_POOL_unk_5C4 lbl_3_rodata_D2C
#define FN_3_273F4_POOL_unk_5C8 lbl_3_rodata_D30
#define FN_3_273F4_POOL_unk_5CC lbl_3_rodata_D34
#endif
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_prime5(void);

__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_prime7(void);

__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_prime9(void);

__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_keep10(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_prime11(void);

__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_keep12(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_prime13(void);

__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_keep14(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_prime15(void);

__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_keep16(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_prime17(void);

__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_keep18(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_prime19(void);

__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_keep20(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_prime21(void);

__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_keep22(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_prime23(void);

__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_keep24(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_prime25(void);

__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_keep26(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_prime27(void);

__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_keep28(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_prime29(void);

__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_keep30(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_prime31(void);

__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_keep32(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_prime33(void);

__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_keep34(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_prime35(void);

__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_keep36(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_prime37(void);

__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_keep38(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_278F8_fzgx_pool_prime39(void);
#pragma section code_type ".text"
void fn_3_278F8(s16 x, s16 y, s16 z, s16 value, s16 id, s16 enabled, s16 level, s16 special, u32 icon, s16 left, s16 right);
typedef struct Packet {
    u32 unk0;
    f32 x;
    f32 y;
    f32 z;
    u8 pad10[0x1c];
    f32 unk2c;
    u32 unk30;
    u8 pad34[0x14];
    void *pixels;
    void *secondary;
    void *unk50;
    u8 pad54[4];
} Packet;
void fn_3_28378(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_prime5(void);

__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_prime7(void);

__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_prime9(void);

__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_keep10(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_prime11(void);

__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_keep12(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_prime13(void);

__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_keep14(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_prime15(void);

__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_keep16(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_prime17(void);

__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_keep18(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_prime19(void);

__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_keep20(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_prime21(void);

__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_keep22(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_prime23(void);

__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_keep24(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_prime25(void);

__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_keep26(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_prime27(void);

__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_keep28(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_prime29(void);

__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_keep30(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_prime31(void);

__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_keep32(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_prime33(void);

__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_keep34(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_prime35(void);

__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_keep36(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_prime37(void);

__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_keep38(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_286BC_fzgx_pool_prime39(void);
#pragma section code_type ".text"
typedef struct { f32 x, y, z; } fn_3_286BC_Vec;
struct fn_3_286BC_Copy88 { u32 a[18]; void *pixels; void *secondary; void (*callback)(void); u32 unk_54; };
inline void fn_3_286BC_SetViewport(s16 x, s16 y, s16 w, s16 h);
#define PACKF(p,n) (*(f32 *)&(p).a[(n)])
#define SCROLL (*(s16 *)((u8 *)&lbl_3_bss_20 + 0xC4))
void fn_3_286BC(void);
#undef PACKF
#undef SCROLL
#pragma force_active on


#pragma force_active reset
struct fn_3_28EBC_Copy88 {
    u32 id;
    f32 x, y, z, sx, sy;
    u8 pad18[0x10];
    s16 angle;
    u8 pad2a[2];
    f32 alpha;
    u32 flags;
    u8 pad34[0x14];
    void *pixels;
    void *secondary;
    void (*callback)(void);
    u32 end;
};
struct fn_3_28EBC_lbl_3_rodata_768 {
    u8 pad_0[0x98];
    f64 unk_98;
    u8 pad_a0[0xe4];
    f32 eighth;
    f32 one;
    u8 pad18c[0x6c];
    f64 unsigned_bias;
    u8 pad200[0x28];
    f32 degrees;
};
#define finish(p, cb, one) finish_impl(p, cb)
inline void finish_impl(struct fn_3_28EBC_Copy88 *p, void (*cb)(void));
void fn_3_28EBC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, s16 arg8);
#undef finish
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"
#include "font.h"
extern const FontDrawPacket lbl_1_rodata_26F8;
#include "font.h"
#pragma section code_type ".fzgxpool"

__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_keep1(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_prime2(void);

__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_keep3(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_prime4(void);

__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_keep5(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_prime5(void);

__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_prime6(void);

__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_keep7(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_prime7(void);

__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_prime8(void);

__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_keep9(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_prime9(void);

__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_keep10(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_prime10(void);

__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_keep11(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_prime11(void);

__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_keep12(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_prime12(void);

__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_keep13(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_prime13(void);

__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_keep14(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_29508_fzgx_pool_prime14(void);
#pragma section code_type ".text"
typedef struct { f32 x, y, z; } fn_3_29508_Vec;
struct fn_3_29508_Copy88 { u32 a[18]; void *pixels; void *secondary; void (*callback)(void); u32 unk_54; };
extern u16 fn_1_A5DB0(void);
extern u32 fn_1_8D5F0(s16);
extern s32 fn_1_F7BE4(s16);
extern void fn_3_2406C(void);
struct fn_3_20748_Arg0;
extern s32 fn_3_20748(struct fn_3_20748_Arg0 *arg0);
extern u32 fn_1_8D3F8(void *, void *, void *, void *);
extern void fn_1_133DBC(s32);
extern void fn_1_134AD4(void);
extern void fn_1_13ABA8(u32 arg0);
extern uptr fn_3_2B750(s16, s16);
extern void fn_1_138120(void *);
extern int fn_1_4F734(FontDrawPacket *);
extern void fn_1_51678(FontDrawPacket *, u32, s16, s16, s16, s16);
extern void fn_3_7A08(s16 *, s16 *, int);
extern f32 lbl_8006D188(s16);
#if defined(__MWERKS__) && !defined(TOOLKIT_B_C_PROLOGUE)
extern void fn_3_28EBC(s16, s16, s16, s16, s16, s16, u32, s16, s16);
#endif
extern void fn_3_28378(s16, s16, s16, s32);
extern void fn_3_1C8D0(s16 id, void *color, f32 alpha);
inline void fn_3_29508_SetViewport(s16 x, s16 y, s16 w, s16 h);
#define PACKF(p,n) (*(f32 *)&(p).a[(n)])
#define SCROLL (*(s16 *)((u8 *)&lbl_3_bss_20 + 0xC4))
void fn_3_29508(void);
#undef PACKF
#undef SCROLL
#pragma section code_type ".fzgxpool"

__declspec(section ".fzgxpool") void fn_3_29C94_fzgx_pool_keep1(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_29C94_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_3_29C94_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_29C94_fzgx_pool_prime2(void);

__declspec(section ".fzgxpool") void fn_3_29C94_fzgx_pool_keep3(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_29C94_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_3_29C94_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_29C94_fzgx_pool_prime4(void);

__declspec(section ".fzgxpool") void fn_3_29C94_fzgx_pool_keep5(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_29C94_fzgx_pool_prime5(void);

__declspec(section ".fzgxpool") void fn_3_29C94_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_29C94_fzgx_pool_prime6(void);

__declspec(section ".fzgxpool") void fn_3_29C94_fzgx_pool_keep7(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_29C94_fzgx_pool_prime7(void);

__declspec(section ".fzgxpool") void fn_3_29C94_fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_29C94_fzgx_pool_prime8(void);

__declspec(section ".fzgxpool") void fn_3_29C94_fzgx_pool_keep9(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_29C94_fzgx_pool_prime9(void);

__declspec(section ".fzgxpool") void fn_3_29C94_fzgx_pool_keep10(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_29C94_fzgx_pool_prime10(void);

__declspec(section ".fzgxpool") void fn_3_29C94_fzgx_pool_keep11(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_29C94_fzgx_pool_prime11(void);

__declspec(section ".fzgxpool") void fn_3_29C94_fzgx_pool_keep12(void); /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"
typedef struct { u8 r, g, b, a; } fn_3_29C94_Rgba; /* lbl_3_bss_140 holds 0x81C0-byte records (as in fn_3_0); retail reads these bytes as (base + field) + offset */
#define REC_BYTE(off, field) (*(u8 *)((uptr)&lbl_3_bss_140 + (field) + (off)))
inline void draw_slot(s16 idx, f32 alpha); /* retail keeps the halving multiplies apart from the subtracts (fmuls; fsubs, no fnmsubs) */
#undef REC_BYTE
void fn_3_2A2F8(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4);
struct fn_3_2AAF4_Copy88 { u32 a[18]; void *pixels; void *secondary; void (*callback)(void); u32 unk_54; };
struct fn_3_2AAF4_Color { u8 r, g, b, a; };
struct fn_3_2AAF4_lbl_3_rodata_768 {
    u8 pad_0[0x60]; f32 unk_60;
    u8 pad_64[0x34]; f64 unk_98;
    u8 pad_A0[0xE0]; f32 unk_180;
    u8 pad_184[8]; f32 unk_18C;
    u8 pad_190[8]; f32 unk_198;
    u8 pad_19C[0x10]; f32 unk_1AC;
    f32 unk_1B0, unk_1B4, unk_1B8, unk_1BC;
    u8 pad_1C0[0x10]; f32 unk_1D0;
    u8 pad_1D4[0x24]; f64 unk_1F8;
    u8 pad_200[0x2C]; f32 unk_22C;
    u8 pad_230[0x174]; f32 unk_3A4;
    u8 pad_3A8[0x24]; f32 unk_3CC;
    u8 pad_3D0[0x148]; f32 unk_518;
    u8 pad_51C[0x9C]; f32 unk_5B8;
    u8 pad_5BC[0x74]; u32 unk_630;
    f32 unk_634, unk_638;
    u32 unk_63C, unk_640, unk_644, unk_648, unk_64C, unk_650, unk_654, unk_658, unk_65C, unk_660;
    f32 unk_664, unk_668, unk_66C, unk_670, unk_674, unk_678, unk_67C, unk_680, unk_684, unk_688;
};
struct fn_3_2AAF4_lbl_1_bss_7F0C0 {
    u8 pad_0[0x48F8]; u32 unk_48F8;
};
#define FLT(p,n) (*(f32 *)((u8 *)(p) + (n)))
#define BYTE(p,n) (*(u8 *)((u8 *)(p) + (n)))
const u32 fn_3_2AAF4_fzgx_pool_table_0[24] = {0x3F333333, 0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000, 0x3EEAAAAB, 0x438E0000, 0x43A48000, 0x42C80000, 0x3F6AAAAB, 0x43B40000, 0x3F0AAAAB, 0x43DC8000, 0x43A60000, 0x43AC8000, 0x43B30000, 0x3EF99999, 0x43C58000, 0x43A58000, 0x43B38000, 0x43A00000, 0x43B50000};
#pragma section code_type ".fzgxpool"
void fzgx_pool_prime_60(f32 *out);
#pragma section code_type ".text"
const u32 fn_3_2AAF4__fzgx_pool_table_64[13] = {0x43A18000, 0x43BE8000, 0x41500000, 0x3C008081, 0x40C00000, 0x40E00000, 0x3E189899, 0x3E048485, 0x43040000, 0x43160000, 0x3F4CCCCD, 0x3E99999A, 0x00000000};
#pragma section code_type ".fzgxpool"
void fzgx_pool_prime_98(f64 *out);
#pragma section code_type ".text"
const u32 fn_3_2AAF4_fzgx_pool_table_a0[56] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000, 0x43BE0000, 0x43A70000, 0x3ED00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x43F00000, 0x44200000, 0x42780000, 0x3FABABAC};
#pragma section code_type ".fzgxpool"
void fzgx_pool_prime_180(f32 *out);
#pragma section code_type ".text"
const u32 fn_3_2AAF4_fzgx_pool_table_184[2] = {0x3E000000, 0x3F800000};
#pragma section code_type ".fzgxpool"
void fzgx_pool_prime_18c(f32 *out);
#pragma section code_type ".text"
const u32 fn_3_2AAF4_fzgx_pool_table_190[2] = {0x43570000, 0x40400000};
#pragma section code_type ".fzgxpool"
void fzgx_pool_prime_198(f32 *out);
#pragma section code_type ".text"
const u32 fn_3_2AAF4__fzgx_pool_table_19c[4] = {0x42B40000, 0x43700000, 0x42300000, 0x42B3CCCD};
#pragma section code_type ".fzgxpool"
void fzgx_pool_prime_1ac(f32 *out);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
void fzgx_pool_prime_1b0(f32 *out);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
void fzgx_pool_prime_1b4(f32 *out);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
void fzgx_pool_prime_1b8(f32 *out);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
void fzgx_pool_prime_1bc(f32 *out);
#pragma section code_type ".text"
const u32 fn_3_2AAF4_fzgx_pool_table_1c0[4] = {0x43E60000, 0x3F2AAAAB, 0x3F1B9B9C, 3225419776U};
#pragma section code_type ".fzgxpool"
void fzgx_pool_prime_1d0(f32 *out);
#pragma section code_type ".text"
const u32 fn_3_2AAF4_fzgx_pool_table_1d4[9] = {0x3F1E9E9F, 0x3F018182, 0x43580000, 0x3E4CCCCD, 0x430C0000, 0x437A0000, 0x43C80000, 0x44098000, 0x3EEEEEEF};
#pragma section code_type ".fzgxpool"
void fzgx_pool_prime_1f8(f64 *out);
#pragma section code_type ".text"
const u32 fn_3_2AAF4_fzgx_pool_table_200[11] = {0x00000000, 0x41200000, 3231711232U, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xBF000000, 0x43360B61};
#pragma section code_type ".fzgxpool"
void fzgx_pool_prime_22c(f32 *out);
#pragma section code_type ".text"
const u32 fn_3_2AAF4_fzgx_pool_table_230[93] = {0x00000000, 0x41200000, 3231711232U, 0x00000000, 0x00000000, 0x00000000, 0x40700000, 0x40600000, 0x3D4CCCCD, 0x00000000, 0x41200000, 3231711232U, 0x00000000, 0x00000000, 0x00000000, 0x3E800000, 0x00000000, 0x41200000, 3231711232U, 0x00000000, 0x00000000, 0x00000000, 0x40612121, 0x410CB4B5, 0x4128D8D9, 0x439D8000, 0x40000000, 0x3FA66666, 0x3F19999A, 0x3F20A0A1, 0x3F40C0C1, 0x40666666, 0x41100000, 0x00000000, 0x41200000, 3231711232U, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00020001, 0x00000001, 0x00020003, 0x00000000, 0x40A00000, 3245342720U, 0x00000000, 0x00000000, 0x00000000, 0x40A6C6C7, 0x00000000, 0x00000000, 0xBE58D8D9, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0xFFFF0000, 0x43850000, 0x42F00000, 0x4408C000, 0x432D0000, 0x41B80000, 0x435F0000, 0x43808000, 0x41A00000, 0x41400000, 0x42878000, 0x40200000, 0x3EB33333, 0x3E19999A, 0x41300000, 0x41800000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x438F0000, 0x43190000, 0x438A8000, 0xC28E0000, 0x432C0000};
#pragma section code_type ".fzgxpool"
void fzgx_pool_prime_3a4(f32 *out);
#pragma section code_type ".text"
const u32 fn_3_2AAF4__fzgx_pool_table_3a8[9] = {0x40800000, 0x41C00000, 0x40A00000, 0x00170018, 0x0019001F, 0xFFFFFF00, 0xFFFF0000, 0x3DCCCCCD, 0x42FE0000};
#pragma section code_type ".fzgxpool"
void fzgx_pool_prime_3cc(f32 *out);
#pragma section code_type ".text"
const u32 fn_3_2AAF4__fzgx_pool_table_3d0[82] = {0x41700000, 0x3ED55555, 0x19FF1900, 0x19FF1900, 0x19FF1900, 0x00FFFF00, 0x00FFFF00, 0xFFFF0000, 0x43210000, 0x438B0000, 0x43380000, 0x423C0000, 0x43450000, 0x43868000, 0x43350000, 0x43180000, 0x43948000, 0x42090000, 0x42180000, 0x43460000, 0x438A0000, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00006500, 0x00006D00, 0x00008000, 0x00005800, 0x00006900, 0x00007500, 0x00006400, 0x00007400, 0x00006300, 0x00006C00, 0x00005A00, 0x00006E00, 0x00008200, 0x00006B00, 0x00007900, 0x00006800, 0x00006A00, 0x00005900, 0x00006F00, 0x00005700, 0x00007200, 0x00007E00, 0x00007300, 0x00007100, 0x00005B00, 0x00008100, 0x00006200, 0x00007A00, 0x00005D00, 0x00007C00, 0x00005C00, 0x00006100, 0x00006000, 0x00005E00, 0x00007F00, 0x00005F00, 0x00007700, 0x00007000, 0x00007600, 0x00007800, 0x00007D00, 0x00006700, 0x00007B00, 0x00006600, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x3F400000, 0x42140000, 0x42940000, 0x41D00000, 0x428C0000, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x43130000};
#pragma section code_type ".fzgxpool"
void fzgx_pool_prime_518(f32 *out);
#pragma section code_type ".text"
const u32 fn_3_2AAF4__fzgx_pool_table_51c[39] = {0x42F40000, 0x431C0000, 0x43980000, 0x44160000, 0x3DCCCCD0, 0x3EAE147A, 0xC2CC0000, 0x42CC0000, 0x3F666666, 0x3F28F5C3, 0x42BE0000, 0x42A80000, 0x00230024, 0x00250000, 0xFFFFFF00, 0xFFFF0000, 0xFFF20000, 0x42E80000, 0x41F00000, 0x42080000, 0x43430000, 0x43870000, 0x434A0000, 0x41600000, 0x434C0000, 0x41AC0000, 0x3FC00000, 0x42400000, 0x42EA0000, 0x43260000, 0x437F0000, 0x41E80000, 0x19FF1900, 0x19FF1900, 0x19FF1900, 0xFFFF0000, 0x41D80000, 0x42800000, 0x43000000};
#pragma section code_type ".fzgxpool"
void fzgx_pool_prime_5b8(f32 *out);
#pragma section code_type ".text"
const u32 fn_3_2AAF4__fzgx_pool_table_5bc[29] = {0x43560000, 0x43420000, 0x43790000, 0x431D0000, 0x438D0000, 0x00000000, 0xC1A00000, 0x00000000, 0x42980000, 0x43650000, 0x43958000, 0x3FAAAAAB, 0x428A0000, 0x42AA0000, 0x439A8000, 0x00000000, 0xC1A00000, 0x00000000, 0x439A0000, 0x00020001, 0xFF000000, 0xFFFFFF00, 0xFFFFFF00, 0x00FF0000, 0xFFFFFF00, 0xC2C40000, 0x00000000, 0x40568000, 0x00000000};
const struct fn_3_2AAF4_Color fn_3_2AAF4__fzgx_pool_black = {0, 0, 0, 0};
#pragma section code_type ".fzgxpool"
void fzgx_pool_prime_634(f32 *out);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
void fzgx_pool_prime_638(f32 *out);
#pragma section code_type ".text"
void fn_3_2AAF4(void);
#undef FLT
#undef BYTE
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_prime5(void);

__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_prime7(void);

__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_prime9(void);

__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_keep10(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_prime11(void);

__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_keep12(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_prime13(void);

__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_keep14(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_prime15(void);

__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_keep16(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_prime17(void);

__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_keep18(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_prime19(void);

__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_keep20(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_prime21(void);

__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_keep22(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_prime23(void);

__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_keep24(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_prime25(void);

__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_keep26(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_prime27(void);

__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_keep28(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_prime29(void);

__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_keep30(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_prime31(void);

__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_keep32(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_prime33(void);

__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_keep34(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_prime35(void);

__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_keep36(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_prime37(void);

__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_keep38(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_prime39(void);

__declspec(section ".fzgxpool") void fn_3_2B268_fzgx_pool_keep40(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime41(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep42(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime43(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep44(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime45(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep46(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime47(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep48(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime49(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep50(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime51(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep52(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime53(void);
#pragma section code_type ".text"
struct fn_3_2B268_fn_3_2B268_lbl_1_bss_7F0C0 {
    u8 pad_0[0x48F8];
    u32 unk_48F8;
};
#define clamp(value, min, max) ((value) < (min) ? (min) : (value) > (max) ? (max) : (value))
void fn_3_2B268(void);
#undef clamp
uptr fn_3_2B750(s16 arg0, s16 arg1);
void fn_3_2B774(void);
struct fn_3_2B778_Color { u8 r, g, b, a; };
#pragma pool_data on
#pragma force_active on
#pragma section code_type ".fzgxpool"

f32 fzgx_pool_primer_28(void);

f32 fn_3_2B778_fzgx_pool_primer_98(s32 x);

f32 fn_3_2B778_fzgx_pool_primer_180(void);

f32 fzgx_pool_primer_18C(void);

f32 fzgx_pool_primer_1AC(f32 x);

f32 fzgx_pool_primer_1F8(u32 x);

f32 fzgx_pool_primer_360(void);

f32 fzgx_pool_primer_5AC(void);



f32 fzgx_pool_primer_6B4(void);
#pragma section code_type ".text"
#pragma force_active reset
struct fn_3_2B778_lbl_801A66A8 {
    u32 unk_0;
}; /* Pulsing colour channel: base + base * sin(phase of a 60-frame cycle). */
#define PULSE(base) \
    ((base) + ((base) * lbl_8006D188((16384.0f + 65536.0f * ((*(struct fn_3_2B778_lbl_801A66A8 *)&lbl_801A66A8).unk_0 % 60) / 60.0f))))
void fn_3_2B778(s32 x, s32 y, s16 z, s16 idx, s32 selected);
#undef PULSE
struct fn_3_2BFB4_lbl_3_data_3D50 {
    u8 pad_0[0x8F8];
    u8 unk_8F8[0x800];
};
void fn_3_2BFB4(void);
#include "types.h"
#include "font.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"
struct fn_3_2C164_Pool768 {
    u8 pad_0[0x22C];
    f32 unk_22C;
    u8 pad_230[0x1E8];
    f32 unk_418;
    u8 pad_41C[0x25C];
    f32 unk_678;
};
#ifndef TOOLKIT_B_POOL768_DEFINED
#define TOOLKIT_B_POOL768(p, m) (p)->m
#endif
#ifndef FZGX_TYPEDEF_fn_3_2C73C_Pool
#define FZGX_TYPEDEF_fn_3_2C73C_Pool
typedef struct { u32 a, b, c; } fn_3_2C73C_Word3;
struct fn_3_2C73C_Pool {
    u8 pad_0[0x188];
    f32 one;            /* 0x188 */
    u8 pad_18C[0x1D0 - 0x18C];
    f32 zero;           /* 0x1D0 */
    u8 pad_1D4[0x22C - 0x1D4];
    f32 ten;            /* 0x22C */
    u8 pad_230[0x578 - 0x230];
    f32 fourteen;       /* 0x578 */
    u8 pad_57C[0x6B8 - 0x57C];
    fn_3_2C73C_Word3 init; /* 0x6B8 */
    f32 base_y;         /* 0x6C4 */
    f32 scale_y;        /* 0x6C8 */
};
#endif
#ifdef __MWERKS__
extern const struct fn_3_2C73C_Pool lbl_3_rodata_768;
#else
extern const f32 lbl_3_rodata_768[1];
#endif
extern void fn_1_134AD4(void);
extern void fn_1_13ABA8(u32 arg0);
extern const FontDrawPacket lbl_1_rodata_26F8;
extern void fn_1_133DBC(s32);
extern void fn_1_138120(void *);
void fn_3_2C164(void);
#include "psvec.h"
#ifndef GAME_MAIN_REL_SHADOWMAP_TYPES_H
#define GAME_MAIN_REL_SHADOWMAP_TYPES_H
#endif  // GAME_MAIN_REL_SHADOWMAP_TYPES_H
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_prime5(void);

__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_prime7(void);

__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_prime9(void);

__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_keep10(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_prime11(void);

__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_keep12(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_prime13(void);

__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_keep14(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_prime15(void);

__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_keep16(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_prime17(void);

__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_keep18(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_prime19(void);

__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_keep20(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_prime21(void);

__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_keep22(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_prime23(void);

__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_keep24(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_prime25(void);

__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_keep26(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_prime27(void);

__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_keep28(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_2C290_fzgx_pool_prime29(void);
#pragma section code_type ".text"
inline void fn_3_2C290_place(fn_3_2C290_Vec *pos); /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_3_2C290__fzgx_obj_lbl_3_bss_A2460[2];
u32 fn_3_2C290__fzgx_obj_lbl_3_bss_A2468[9];
u32 fn_3_2C290__fzgx_obj_lbl_3_bss_A248C[2];
s16 fn_3_2C290__lbl_3_bss_A248C__fzgx_offset_8;
u16 fn_3_2C290__lbl_3_bss_A248C__fzgx_offset_A;
fn_3_2C290_Vec fn_3_2C290__lbl_3_bss_A248C__fzgx_offset_C;
fn_3_2C290_Vec fn_3_2C290__lbl_3_bss_A248C__fzgx_offset_18;
u32 fn_3_2C290__lbl_3_bss_A248C__fzgx_offset_24;
u16 fn_3_2C290__lbl_3_bss_A248C__fzgx_offset_28;
#else
FZGX_OWNER(lbl_3_bss_A2460);
#define fn_3_2C290__fzgx_obj_lbl_3_bss_A2460 (*(u32 (*)[2])(lbl_3_bss_A2460__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_A2468);
#define fn_3_2C290__fzgx_obj_lbl_3_bss_A2468 (*(u32 (*)[9])(lbl_3_bss_A2468__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_A248C);
#define fn_3_2C290__fzgx_obj_lbl_3_bss_A248C (*(u32 (*)[2])(lbl_3_bss_A248C__fzgx_owner + 0x0))
#define fn_3_2C290__lbl_3_bss_A248C__fzgx_offset_8 (*(s16 *)(lbl_3_bss_A248C__fzgx_owner + 0x8))
#define fn_3_2C290__lbl_3_bss_A248C__fzgx_offset_A (*(u16 *)(lbl_3_bss_A248C__fzgx_owner + 0xA))
#define fn_3_2C290__lbl_3_bss_A248C__fzgx_offset_C (*(fn_3_2C290_Vec *)(lbl_3_bss_A248C__fzgx_owner + 0xC))
#define fn_3_2C290__lbl_3_bss_A248C__fzgx_offset_18 (*(fn_3_2C290_Vec *)(lbl_3_bss_A248C__fzgx_owner + 0x18))
#define fn_3_2C290__lbl_3_bss_A248C__fzgx_offset_24 (*(u32 *)(lbl_3_bss_A248C__fzgx_owner + 0x24))
#define fn_3_2C290__lbl_3_bss_A248C__fzgx_offset_28 (*(u16 *)(lbl_3_bss_A248C__fzgx_owner + 0x28))
#endif
#pragma section code_type ".fzgxpool"
void fzgx_bss_layout(void);
#pragma section code_type ".text"
void fn_3_2C290(fn_3_2C290_Arg *arg0);
#define CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))
typedef struct { f32 x, y, z; } fn_3_2C73C_Vec;
typedef struct {
    s16 x, y, z;
} fn_3_2C73C_Src;
typedef struct {
    u8 pad_0[RACER_PAD_FLAGS];
    u32 flags;
} fn_3_2C73C_Obj;
#pragma force_active on
#ifdef __MWERKS__
Obj_3_bss_A2460 fn_3_2C73C__lbl_3_bss_A2460;
#else
FZGX_OWNER(lbl_3_bss_A2460);
#define fn_3_2C73C__lbl_3_bss_A2460 (*(Obj_3_bss_A2460 *)(lbl_3_bss_A2460__fzgx_owner + 0x0))
#endif
static u8 fn_3_2C73C__fzgx_bss_gap_8[0x2C];
s16 lbl_3_bss_A2494;
fn_3_2C73C_Vec lbl_3_bss_A2498;
fn_3_2C73C_Word3 lbl_3_bss_A24A4;
fn_3_2C73C_Src lbl_3_bss_A24B0;

#pragma section code_type ".fzgxpool"
void fzgx_pool_prime_188(volatile f32 *p); /* volatile: prototype of a function the USA TU defines */
#pragma section code_type ".text"

#pragma section code_type ".fzgxpool"
void fn_3_2C73C_fzgx_pool_prime_1d0(volatile f32 *p); /* volatile: prototype of a function the USA TU defines */
#pragma section code_type ".text"

#pragma section code_type ".fzgxpool"
void fn_3_2C73C_fzgx_pool_prime_22c(volatile f32 *p); /* volatile: prototype of a function the USA TU defines */
#pragma section code_type ".text"

#pragma section code_type ".fzgxpool"
void fzgx_pool_prime_578(volatile f32 *p); /* volatile: prototype of a function the USA TU defines */
#pragma section code_type ".text"


#pragma section code_type ".fzgxpool"
void fzgx_pool_prime_6c4(volatile f32 *p); /* volatile: prototype of a function the USA TU defines */
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
void fzgx_pool_prime_6c8(volatile f32 *p); /* volatile: prototype of a function the USA TU defines */
#pragma section code_type ".text"
#pragma force_active reset
#pragma force_active on
#ifdef __MWERKS__
Obj_3_bss_A2460 fn_3_2C73C__lbl_3_bss_A2460;
#else
FZGX_OWNER(lbl_3_bss_A2460);
#define fn_3_2C73C__lbl_3_bss_A2460 (*(Obj_3_bss_A2460 *)(lbl_3_bss_A2460__fzgx_owner + 0x0))
#endif
static u8 fn_3_2C73C__fzgx_bss_gap_8[0x2C];
s16 lbl_3_bss_A2494;
fn_3_2C73C_Vec lbl_3_bss_A2498;
fn_3_2C73C_Word3 lbl_3_bss_A24A4;
fn_3_2C73C_Src lbl_3_bss_A24B0;
#pragma section code_type ".fzgxpool"
void fzgx_bss_prime(void);
#pragma section code_type ".text"
#pragma force_active reset
inline void fn_3_2C73C_set(fn_3_2C73C_Vec *out, f32 z, f32 y, f32 x);
inline void fn_3_2C73C_lerp(fn_3_2C73C_Vec *a, fn_3_2C73C_Vec *b, fn_3_2C73C_Src * __restrict src, f32 inv, f32 ratio);
void fn_3_2C73C(uptr arg0, fn_3_2C73C_Obj **ctx, fn_3_2C73C_Vec *a, fn_3_2C73C_Vec *b, fn_3_2C73C_Src * __restrict src, f32 value, f32 max);
#undef CLAMP

/* fzgx:begin fn_3_2406C */
void fn_3_2406C(void) {
    fn_80074188((*(s16 (*)[4])&lbl_3_bss_A2460)[0], (*(s16 (*)[4])&lbl_3_bss_A2460)[1],
                (*(s16 (*)[4])&lbl_3_bss_A2460)[2], (*(s16 (*)[4])&lbl_3_bss_A2460)[3]);
}
/* fzgx:end fn_3_2406C */

/* fzgx:begin fn_3_240A4 */
void fn_3_240A4(void) {
    fn_80074188((*(s16 (*)[21])&lbl_3_bss_A248C)[0], (*(s16 (*)[21])&lbl_3_bss_A248C)[1],
                (*(s16 (*)[21])&lbl_3_bss_A248C)[2], (*(s16 (*)[21])&lbl_3_bss_A248C)[3]);
}
/* fzgx:end fn_3_240A4 */

/* fzgx:begin fn_3_240DC */
void fn_3_240DC(void *arg0, void *arg1) {
    fn_80074188((*(s16 (*)[4])&lbl_3_bss_A2460)[0],
                (*(s16 (*)[4])&lbl_3_bss_A2460)[1],
                (*(s16 (*)[4])&lbl_3_bss_A2460)[2],
                (*(s16 (*)[4])&lbl_3_bss_A2460)[3]);
    fn_1_5233C(arg0, arg1);
}
/* fzgx:end fn_3_240DC */
